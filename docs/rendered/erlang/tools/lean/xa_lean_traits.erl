% [Alien pure view (erlang) | 161 fns, 0 structs | 12 effectful]
% effects: sys-exec=2
-module(alien_mod).
-export([xal_t9c_desugar/1, xal_resolve_lean/1, xal_st_run_lean_opts/6, xal_st_build_prelude/4, xal_st_report/3, xal_st_skip/1, xal_st_all_rejected_p/1, xal_st_all_parse_fail_p/1, xal_st_purity_reject/0, xal_st_allowed_axiom_p/1, xal_st_ax_items_ok_p/3, xal_trim_left_ws/3, xal_st_axioms_allowed_loop/2, xal_st_no_sorry_ax_p/2, xal_st_no_warn_p/2]).

%% Inside a generic body, refuses a value whose type mentions a caller type variable where the compiler requires a
%% concrete type: an operand of an arithmetic, comparison or string builtin, or a parameter a plain def or a struct
%% or data operation declares at a type other than `any`, so the value can never reach a trait call as that type
%% (`(cmp (fx+ x 1) 0)`, `(cmp (box-v (make-box x)) 0)` for `x : b`).
% local
% -spec xal_t9c_check_plain_args(string(), list(any()), list(any())) -> xal_respair().
xal_t9c_check_plain_args(Hn, Atys, Ctx) ->
    Caller = al_at(Ctx, 5),
    case maps:is_key(Hn, al_at(Ctx, 8)) of
        true -> xal_t9c_check_psig(Hn, maps:get(Hn, al_at(Ctx, 8), nil), Atys, Caller, al_at(Ctx, 9));
        false -> case al_truthy(xal_t9c_operand_op_p(Hn)) of
            true -> case al_truthy(xal_t9c_some_caller_tv_p(Atys, Caller)) of
                true -> al_cons(nil, ("Trait error: " ++ Hn ++ " takes a value of a caller type variable inside a constrained generic"));
                false -> al_cons(true, true)
            end;
            false -> al_cons(true, true)
        end
    end.

%% Builtins whose operands must have a concrete numeric or string type, which the compiler refuses for a value of a
%% caller type variable (`len`, `null`, `not`, `=`, `equal`, `eq`, `str` and `char-code` accept any value).
% local
% -spec xal_t9c_operand_op_p(string()) -> boolean().
xal_t9c_operand_op_p(Hn) ->
    case (Hn =:= "fx+") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Hn =:= "fx-") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Hn =:= "fx*") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Hn =:= "fxand") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Hn =:= "fxor") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Hn =:= "fxxor") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Hn =:= "fxshl") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Hn =:= "fxshr") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Hn =:= "fxmulhi") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Hn =:= "fx=") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Hn =:= "fx<") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Hn =:= "fx>") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Hn =:= "fx<=") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Hn =:= "fx>=") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Hn =:= "+") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Hn =:= "-") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Hn =:= "*") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Hn =:= "<") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Hn =:= ">") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Hn =:= "<=") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Hn =:= ">=") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Hn =:= "cat") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Hn =:= "string-append") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Hn =:= "string-length") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    xat9_numeric_op_p(Hn)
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

%% True when some type in `tys` mentions a caller type variable.
% local
% -spec xal_t9c_some_caller_tv_p(list(any()), #{string() => any()}) -> boolean().
xal_t9c_some_caller_tv_p(Tys, Caller) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case al_truthy(xal_t9c_ty_mentions_caller_tv_p(al_car(Tys), Caller)) of
            true -> true;
            false -> xal_t9c_some_caller_tv_p(al_cdr(Tys), Caller)
        end
    end.

%% True when an inferred type is, or has a component that is, one of the caller type variables in `caller`.
% local
% -spec xal_t9c_ty_mentions_caller_tv_p(any(), #{string() => any()}) -> boolean().
xal_t9c_ty_mentions_caller_tv_p(Ty, Caller) ->
    case is_list(Ty) of
        true -> maps:is_key(Ty, Caller);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xal_t9c_ty_mentions_caller_tv_p(al_car(Ty), Caller) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_t9c_ty_mentions_caller_tv_p(al_cdr(Ty), Caller)
            end;
            false -> nil
        end
    end.

%% Walks one call's argument types against a plain callee's declared `(type . annotation)` parameters: an argument
%% whose type mentions a caller type variable must match a parameter annotated at anything but `any`.
% local
% -spec xal_t9c_check_psig(string(), list(any()), list(any()), #{string() => any()}, #{atom() => any()}) -> xal_respair().
xal_t9c_check_psig(Hn, Ps, Atys, Caller, Sigs) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Atys) andalso Atys =/= []))) of
        true -> al_cons(true, true);
        false -> case ((not al_null(al_cdr(al_car(Ps)))) andalso
            (not al_truthy(xal_t9c_dynamic_ann_p(xat9_expand_ann(al_cdr(al_car(Ps)), Sigs, #{})))) andalso
            al_truthy(xal_t9c_ty_mentions_caller_tv_p(al_car(Atys), Caller)) andalso
            (not ((not al_null(al_car(al_car(Ps)))) andalso
                al_truthy(xal_t9c_ty_compat_p(al_car(al_car(Ps)), al_car(Atys)))))) of
            true -> al_cons(nil, ("Trait error: an argument to " ++ Hn ++ " of a caller type variable does not have its declared type" ++ " inside a constrained generic"));
            false -> xal_t9c_check_psig(Hn, al_cdr(Ps), al_cdr(Atys), Caller, Sigs)
        end
    end.

%% True for the dynamic annotation `any`, which accepts a value of any type.
% local
% -spec xal_t9c_any_ann_p(any()) -> boolean().
xal_t9c_any_ann_p(Ann) ->
    (is_atom(Ann) andalso
        (not (Ann =:= nil orelse Ann =:= [])) andalso
        (string:lowercase(al_str(Ann)) =:= "any")).

%% True when a value of inferred type `i` may stand where type `d` is declared: the same type, a list, vector or pair
%% literal of its shape, a bare value of T or nil at an optional `(? T)`, or nil (false) at `bool`.
% local
% -spec xal_t9c_ty_compat_p(any(), any()) -> boolean().
xal_t9c_ty_compat_p(D, I) ->
    Dh = xal_t9c_cty_head(D),
    case (D =:= I) of
        true -> true;
        false -> case ((Dh =:= "list") orelse (Dh =:= "vec")) of
            true -> L = xal_t9c_as_lit_ty(Dh, I),
            ((not (L =:= nil orelse L =:= [])) andalso
                (al_null(al_cdr(L)) orelse (al_nth(1, L) =:= al_nth(1, D))));
            false -> case (Dh =:= "pair") of
                true -> ((xal_t9c_cty_head(I) =:= "pair-lit") andalso (al_cdr(I) =:= al_cdr(D)));
                false -> case (Dh =:= "?") of
                    true -> ((al_nth(1, D) =:= I) orelse ((xal_t9c_cty_head(I) =:= "list-lit") andalso al_null(al_cdr(I))));
                    false -> case (D =:= "bool") of
                        true -> ((xal_t9c_cty_head(I) =:= "list-lit") andalso al_null(al_cdr(I)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Static type of one typed `let` binder. Outside a generic body it is the declared type, as the compiler checks the
%% value against it. Inside one (`'check` mode) the declaration must agree with a value whose type mentions a caller
%% type variable (the compiler rejects `((u i64) x)` for `x : b`, so the annotation can never launder `b` into an i64
%% trait call), and a declaration over a value of unknown type is not trusted, the binder staying unknown, since that
%% value may hold a caller type variable too.
% local
% -spec xal_t9c_bind_ty(any(), any(), any(), any(), list(any())) -> xal_respair().
xal_t9c_bind_ty(Nm, Ann, Dty, Ity, Ctx) ->
    case (not (al_at(Ctx, 6) =:= check)) of
        true -> al_cons(true, Dty);
        false -> case ((not (Dty =:= nil orelse Dty =:= [])) andalso
            (not (Ity =:= nil orelse Ity =:= [])) andalso
            al_truthy(xal_t9c_ty_compat_p(Dty, Ity))) of
            true -> al_cons(true, Dty);
            false -> case (al_truthy(xal_t9c_ty_mentions_caller_tv_p(Ity, al_at(Ctx, 5))) andalso
                (not al_truthy(xal_t9c_dynamic_ann_p(xat9_expand_ann(Ann, al_at(Ctx, 9), xat9_vars(maps:keys(al_at(Ctx, 5)), #{})))))) of
                true -> al_cons(nil, ("Trait error: typed binding " ++ string:lowercase(al_str(Nm)) ++ " declares another type than its value" ++ " of a caller type variable inside a constrained generic"));
                false -> [true]
            end
        end
    end.

%% Rewrites one binding list, rejecting binders that shadow trait methods or generics and extending the environment;
%% `let*` sees earlier binders while `let` and `par-let` evaluate initializers in the outer scope.
% local
% -spec xal_t9c_rw_binds(any(), #{string() => any()}, #{string() => any()}, boolean(), list(any()), list(any()), list(any())) -> xal_respair().
xal_t9c_rw_binds(Bs, Ienv, Cur, Seq, Ictx, Cctx, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_cons(true, al_vec([lists:reverse(Acc), Cur, Cctx]));
        false -> case (not (al_pairp(al_car(Bs)) andalso
            al_truthy(xal_proper_list_p(al_car(Bs))) andalso
            (xal_proper_list_len(al_car(Bs)) =:= 2))) of
            true -> xal_t9c_rw_binds(al_cdr(Bs), Ienv, Cur, Seq, Ictx, Cctx, al_cons(al_car(Bs), Acc));
            false -> B = al_car(Bs),
            Bv = al_car(B),
            xal_let_ok(
                (ir(xal_t9c_rw(al_nth(1, B), Ienv, Ictx)))(),
                begin
                    Typed = case (is_list(Bv) andalso Bv =/= []) of
                        true ->
                            case al_truthy(xal_proper_list_p(Bv)) of
                                true ->
                                    ((xal_proper_list_len(Bv) =:= 2) andalso is_atom(al_car(Bv)) andalso (not al_null(al_car(Bv))));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Nm = case al_truthy(Typed) of
                        true -> al_car(Bv);
                        false -> case (is_atom(Bv) andalso (not (Bv =:= nil orelse Bv =:= []))) of
                            true -> Bv;
                            false -> nil
                        end
                    end,
                    xal_let_ok(
                        (a__sh(
                            case (Nm =:= nil orelse Nm =:= []) of
                                true -> al_cons(true, true);
                                false -> xal_t9c_check_shadow([Nm], Ictx)
                            end
                        ))(ty(
                            case al_truthy(Typed) of
                                true ->
                                    xal_t9c_bind_ty(
                                        Nm,
                                        al_nth(1, Bv),
                                        xal_t9c_ty_of(al_nth(1, Bv), al_at(Ictx, 5), al_at(Ictx, 7)),
                                        al_at(ir, 1),
                                        Ictx
                                    );
                                false -> al_cons(true, al_at(ir, 1))
                            end
                        )),
                        begin
                            Ncur = case (Nm =:= nil orelse Nm =:= []) of
                                true -> Cur;
                                false -> al_put(Cur, string:lowercase(al_str(Nm)), ty)
                            end,
                            Ncctx = case (Nm =:= nil orelse Nm =:= []) of
                                true -> Cctx;
                                false -> xal_t9c_drop_guarded([Nm], Cctx)
                            end,
                            xal_t9c_rw_binds(
                                al_cdr(Bs),
                                case al_truthy(Seq) of
                                    true -> Ncur;
                                    false -> Ienv
                                end,
                                Ncur,
                                Seq,
                                case al_truthy(Seq) of
                                    true -> Ncctx;
                                    false -> Ictx
                                end,
                                Ncctx,
                                al_cons([Bv, al_at(ir, 0)], Acc)
                            )
                        end
                    )
                end
            )
        end
    end.

%% Rewrites a body form list like `xal-t9c-rw-list`, also returning the inferred type of its last form (nil for an
%% empty or dotted list), so a `let` has the type its body returns.
% local
% -spec xal_t9c_rw_body(any(), #{string() => any()}, list(any()), list(any()), any()) -> xal_respair().
xal_t9c_rw_body(Xs, Env, Ctx, Acc, Lty) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Acc), Lty]));
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(true, al_vec([xal_rev_append(Acc, Xs), nil]));
            false -> xal_let_ok(
                (r(xal_t9c_rw(al_car(Xs), Env, Ctx)))(),
                xal_t9c_rw_body(al_cdr(Xs), Env, Ctx, al_cons(al_at(r, 0), Acc), al_at(r, 1))
            )
        end
    end.

%% Rewrites `let` / `let*` / `par-let`, threading binder types into the body environment; the form has the type of
%% its last body form, as in the compiler.
% local
% -spec xal_t9c_rw_let(any(), #{string() => any()}, list(any()), boolean()) -> xal_respair().
xal_t9c_rw_let(E, Env, Ctx, Seq) ->
    case (not al_pairp(al_cdr(E))) of
        true -> xal_t9c_rw_plain(E, xal_t9c_head(E), Env, Ctx);
        false ->
            xal_let_ok(
                (br(xal_t9c_rw_binds(al_car(al_cdr(E)), Env, Env, Seq, Ctx, Ctx, nil)))(),
                xal_let_ok(
                    (body(xal_t9c_rw_body(al_cdr(al_cdr(E)), al_at(br, 1), al_at(br, 2), nil, nil)))(),
                    al_cons(true, al_vec([[al_car(E) | al_cons(al_at(br, 0), al_at(body, 0))], al_at(body, 1)]))
                )
            )
    end.

%% Rewrites a lambda body after checking parameter shadowing, clearing lambda params as unknown.
% local
% -spec xal_t9c_rw_lambda(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_lambda(E, Env, Ctx) ->
    case (not al_pairp(al_cdr(E))) of
        true -> al_cons(true, al_vec([E, nil]));
        false ->
            Ps = al_car(al_cdr(E)),
            Bnames = xal_t9c_binder_names(Ps, nil),
            Nenv = xal_t9c_clear_pat([Ps], Env),
            Lctx = xal_t9c_drop_guarded(Bnames, Ctx),
            Rest = al_cdr(al_cdr(E)),
            Sp = xal_t9c_split_at(
                Rest,
                case ((is_list(Rest) andalso Rest =/= []) andalso (al_car(Rest) =:= '->')) of
                    true -> 2;
                    false -> 0
                end,
                nil
            ),
            xal_let_ok(
                (a__sh(xal_t9c_check_shadow(Bnames, Ctx)))(body(xal_t9c_rw_list(al_cdr(Sp), Nenv, Lctx, nil))),
                al_cons(true, al_vec([[al_car(E) | al_cons(Ps, xal_append_fast(al_car(Sp), body))], nil]))
            )
    end.

%% Rewrites `bind` / `mv-let` after checking binder shadowing; its multiple-value binders shadow as unknown.
% local
% -spec xal_t9c_rw_bind(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_bind(E, Env, Ctx) ->
    case (not (al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E))))) of
        true -> xal_t9c_rw_plain(E, xal_t9c_head(E), Env, Ctx);
        false ->
            Bnames = xal_t9c_binder_names(al_car(al_cdr(E)), nil),
            Nenv = xal_t9c_clear_pat([al_car(al_cdr(E))], Env),
            Bctx = xal_t9c_drop_guarded(Bnames, Ctx),
            xal_let_ok(
                (a__sh(xal_t9c_check_shadow(Bnames, Ctx)))(pr(xal_t9c_rw(al_nth(2, E), Env, Ctx)), body(xal_t9c_rw_list(al_cdr(al_cdr(al_cdr(E))), Nenv, Bctx, nil))),
                al_cons(true, al_vec([[al_car(E) | [al_car(al_cdr(E)) | al_cons(al_at(pr, 0), body)]], nil]))
            )
    end.

%% Rewrites each match arm under a pattern-shadowed environment, refusing patterns that shadow trait/generic names.
% local
% -spec xal_t9c_rw_clauses(any(), #{string() => any()}, list(any()), list(any())) -> xal_respair().
xal_t9c_rw_clauses(Cls, Env, Ctx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(true, xal_rev_append(Acc, Cls));
            false -> Sp = xal_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sp, 0)) of
                true -> xal_t9c_rw_clauses(al_cdr(Cls), Env, Ctx, al_cons(al_car(Cls), Acc));
                false ->
                    Pnames = xal_t9c_pat_names([al_at(Sp, 1)], nil),
                    Nenv = xal_t9c_clear_pat([al_at(Sp, 1)], Env),
                    Cctx = xal_t9c_drop_guarded(Pnames, Ctx),
                    xal_let_ok(
                        (a__sh(xal_t9c_check_shadow(Pnames, Ctx)))(gr(
                            case al_truthy(al_at(Sp, 2)) of
                                true -> xal_t9c_rw(al_at(Sp, 3), Nenv, Cctx);
                                false -> al_cons(true, al_vec([nil, nil]))
                            end
                        ), br(xal_t9c_rw_list(al_at(Sp, 4), Nenv, Cctx, nil))),
                        xal_t9c_rw_clauses(
                            al_cdr(Cls),
                            Env,
                            Ctx,
                            al_cons(case al_truthy(al_at(Sp, 2)) of
                                true -> [al_at(Sp, 1) | [al_car(al_cdr(al_car(Cls))) | al_cons(al_at(gr, 0), br)]];
                                false -> al_cons(al_at(Sp, 1), br)
                            end, Acc)
                        )
                    )
            end
        end
    end.

%% Rewrites a `match`: patterns stay verbatim and only the scrutinee, guards and arm bodies are rewritten.
% local
% -spec xal_t9c_rw_match(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_match(E, Env, Ctx) ->
    case (not al_pairp(al_cdr(E))) of
        true -> al_cons(true, al_vec([E, nil]));
        false ->
            xal_let_ok(
                (sr(xal_t9c_rw(al_car(al_cdr(E)), Env, Ctx)))(cls(xal_t9c_rw_clauses(al_cdr(al_cdr(E)), Env, Ctx, nil))),
                al_cons(true, al_vec([[al_car(E) | al_cons(al_at(sr, 0), cls)], nil]))
            )
    end.

%% Rewrites the bodies of `case` arms, leaving every literal key list untouched.
% local
% -spec xal_t9c_rw_case_cls(any(), #{string() => any()}, list(any()), list(any())) -> xal_respair().
xal_t9c_rw_case_cls(Cls, Env, Ctx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(true, xal_rev_append(Acc, Cls));
            false -> case (not (al_pairp(al_car(Cls)) andalso al_truthy(xal_proper_list_p(al_car(Cls))))) of
                true -> xal_t9c_rw_case_cls(al_cdr(Cls), Env, Ctx, al_cons(al_car(Cls), Acc));
                false -> xal_let_ok(
                    (br(xal_t9c_rw_list(al_cdr(al_car(Cls)), Env, Ctx, nil)))(),
                    xal_t9c_rw_case_cls(al_cdr(Cls), Env, Ctx, al_cons(al_cons(al_car(al_car(Cls)), br), Acc))
                )
            end
        end
    end.

%% Rewrites a `case` scrutinee and arm bodies while its datum keys stay verbatim.
% local
% -spec xal_t9c_rw_case(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_case(E, Env, Ctx) ->
    case (not al_pairp(al_cdr(E))) of
        true -> al_cons(true, al_vec([E, nil]));
        false ->
            xal_let_ok(
                (sr(xal_t9c_rw(al_car(al_cdr(E)), Env, Ctx)))(cls(xal_t9c_rw_case_cls(al_cdr(al_cdr(E)), Env, Ctx, nil))),
                al_cons(true, al_vec([[al_car(E) | al_cons(al_at(sr, 0), cls)], nil]))
            )
    end.

%% Rewrites every test and body expression of a `cond` clause list.
% local
% -spec xal_t9c_rw_cond_cls(any(), #{string() => any()}, list(any()), list(any())) -> xal_respair().
xal_t9c_rw_cond_cls(Cls, Env, Ctx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(true, xal_rev_append(Acc, Cls));
            false -> case (not (al_pairp(al_car(Cls)) andalso al_truthy(xal_proper_list_p(al_car(Cls))))) of
                true -> xal_t9c_rw_cond_cls(al_cdr(Cls), Env, Ctx, al_cons(al_car(Cls), Acc));
                false -> xal_let_ok(
                    (br(xal_t9c_rw_list(al_car(Cls), Env, Ctx, nil)))(),
                    xal_t9c_rw_cond_cls(al_cdr(Cls), Env, Ctx, al_cons(br, Acc))
                )
            end
        end
    end.

%% Rewrites a `cond`, keeping its clause structure intact.
% local
% -spec xal_t9c_rw_cond(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_cond(E, Env, Ctx) ->
    xal_let_ok(
        (cls(xal_t9c_rw_cond_cls(al_cdr(E), Env, Ctx, nil)))(),
        al_cons(true, al_vec([al_cons(al_car(E), cls), nil]))
    ).

%% Infers a trait call's receiver type across every parameter whose trait type is `tvlow`, failing closed if
%% any such argument has an unknown type or disagrees with another receiver position. Accepts a bare `nil`
%% literal as the false value once a preceding receiver established `bool`, matching the compiler.
% local
% -spec xal_t9c_find_receiver_ty(any(), any(), list(any()), string(), any(), string()) -> xal_respair().
xal_t9c_find_receiver_ty(Tps, Args, Atys, Tvlow, Cur, Hn) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (Atys =:= nil orelse Atys =:= [])) of
        true -> case (Cur =:= nil orelse Cur =:= []) of
            true -> al_cons(nil, ("Trait error: unconstrained trait method call " ++ Hn ++ ": the receiver type cannot be inferred"));
            false -> al_cons(true, Cur)
        end;
        false -> Pty = al_nth(1, al_car(Tps)),
        case (not (is_atom(Pty) andalso
            (not (Pty =:= nil orelse Pty =:= [])) andalso
            (string:lowercase(al_str(Pty)) =:= Tvlow))) of
            true ->
                xal_t9c_find_receiver_ty(
                    al_cdr(Tps),
                    case (is_list(Args) andalso Args =/= []) of
                        true -> al_cdr(Args);
                        false -> nil
                    end,
                    al_cdr(Atys),
                    Tvlow,
                    Cur,
                    Hn
                );
            false ->
                Aty = al_car(Atys),
                case ((Cur =:= "bool") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_car(Args))) of
                    true -> xal_t9c_find_receiver_ty(al_cdr(Tps), al_cdr(Args), al_cdr(Atys), Tvlow, Cur, Hn);
                    false -> case ((Aty =:= nil orelse Aty =:= []) orelse
                        ((not is_list(Aty)) andalso (not (is_list(Aty) andalso Aty =/= [])))) of
                        true -> al_cons(nil, ("Trait error: unconstrained trait method call " ++ Hn ++ ": the receiver type cannot be inferred"));
                        false -> case ((not (Cur =:= nil orelse Cur =:= [])) andalso
                            (not (xal_t9c_ty_key(Cur) =:= xal_t9c_ty_key(Aty)))) of
                            true -> al_cons(nil, ("Trait error: inconsistent receiver types in trait method call " ++ Hn));
                            false -> xal_t9c_find_receiver_ty(
                                al_cdr(Tps),
                                case (is_list(Args) andalso Args =/= []) of
                                    true -> al_cdr(Args);
                                    false -> nil
                                end,
                                al_cdr(Atys),
                                Tvlow,
                                Aty,
                                Hn
                            )
                        end
                    end
                end
        end
    end.

%% Resolves a trait method call against the static receiver type across all `tv`-typed parameters: inside a
%% generic the receiver's type variable must carry this trait, at a concrete type the impl must exist.
% local
% -spec xal_t9c_rw_trait_call(any(), string(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_trait_call(E, Hn, Env, Ctx) ->
    Tlow = maps:get(Hn, al_at(Ctx, 0), nil),
    Trec = maps:get(Tlow, al_at(Ctx, 1), nil),
    Tm = xal_t9c_find_method(al_at(Trec, 2), Hn),
    Nargs = xal_proper_list_len(al_cdr(E)),
    Want = xal_proper_list_len(al_at(Tm, 1)),
    case (not (Nargs =:= Want)) of
        true -> al_cons(nil, ("Trait error: arity mismatch: trait method " ++ Hn ++ " expects " ++ al_str(Want) ++ " arguments but got " ++ al_str(Nargs)));
        false -> case (Nargs =:= 0) of
            true -> al_cons(nil, ("Trait error: trait method " ++ Hn ++ " has no receiver argument"));
            false -> xal_let_ok(
                (ar(xal_t9c_rw_args(al_cdr(E), Env, Ctx, nil, nil)))(rty(
                    xal_t9c_find_receiver_ty(
                        al_at(Tm, 1),
                        al_cdr(E),
                        al_at(ar, 1),
                        string:lowercase(al_str(al_at(Trec, 1))),
                        nil,
                        Hn
                    )
                )),
                begin
                    Tvlow = string:lowercase(al_str(al_at(Trec, 1))),
                    Rkey = xal_t9c_ty_key(rty),
                    Rsub = al_put(#{}, Tvlow, xal_t9c_ty_expr(rty)),
                    Rt = xal_t9c_ty_of(xal_t9c_subst(al_at(Tm, 2), Rsub), al_at(Ctx, 5), al_at(Ctx, 7)),
                    xal_let_ok(
                        (a__nr(
                            case (al_at(Ctx, 6) =:= check) of
                                true -> xal_t9c_check_trait_nonrecv(al_at(Tm, 1), al_at(ar, 1), Tvlow, Rsub, Ctx, Hn);
                                false -> al_cons(true, true)
                            end
                        ))(),
                        case (is_list(rty) andalso maps:is_key(rty, al_at(Ctx, 5))) of
                            true -> case (not al_truthy(xal_t9c_str_mem_p(Tlow, maps:get(rty, al_at(Ctx, 5), nil)))) of
                                true -> al_cons(nil, ("Trait error: unconstrained trait method call " ++ Hn ++ ": type variable " ++ rty ++ " is not constrained by trait " ++ Tlow));
                                false -> al_cons(true, al_vec([al_cons(al_car(E), al_at(ar, 0)), Rt]))
                            end;
                            false -> case (not (al_truthy(xal_t9c_concrete_ty_p(rty, al_at(Ctx, 7))) orelse
                                al_truthy(xal_t9c_container_ty_p(rty, al_at(Ctx, 7))))) of
                                true -> al_cons(nil, ("Trait error: unconstrained trait method call " ++ Hn));
                                false -> case (not maps:is_key((Tlow ++ "/" ++ Rkey), al_at(Ctx, 2))) of
                                    true -> al_cons(nil, ("Trait error: missing impl of trait " ++ Tlow ++ " for " ++ Rkey));
                                    false -> al_cons(true, al_vec([al_cons(xal_t9c_impl_name(Tlow, Rkey, Hn), al_at(ar, 0)), Rt]))
                                end
                            end
                        end
                    )
                end
            )
        end
    end.

%% Canonical lowercase s-expression rendering of a `xal-t9c-ty-of` type value, the key a parameterized
%% impl's type component is z-encoded from: `("list" "i64")` renders as `(list i64)`, exactly as
%% `xa-tr-ty-key` keys it, so the mangled components stay injective and contain no bare `_`.
% local
% -spec xal_t9c_ty_key(any()) -> string().
xal_t9c_ty_key(Cty) ->
    case is_list(Cty) of
        true -> Cty;
        false -> case ((is_list(Cty) andalso Cty =/= []) andalso al_truthy(xal_proper_list_p(Cty))) of
            true -> ("(" ++ xal_join(xal_t9c_ty_key_list(Cty, nil), " ") ++ ")");
            false -> ""
        end
    end.

%% Renders every component of a container type value for `xal-t9c-ty-key`.
% local
% -spec xal_t9c_ty_key_list(any(), list(string())) -> list(string()).
xal_t9c_ty_key_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xal_t9c_ty_key_list(al_cdr(Xs), al_cons(xal_t9c_ty_key(al_car(Xs)), Acc))
    end.

%% Rebuilds the Alien type EXPRESSION of a type value, so an instantiated impl's parameters and return type
%% are written in the source language again (`("list" "i64")` -> `(list i64)`).
% local
% -spec xal_t9c_ty_expr(any()) -> any().
xal_t9c_ty_expr(Cty) ->
    case is_list(Cty) of
        true -> al_sym(Cty);
        false -> case ((is_list(Cty) andalso Cty =/= []) andalso al_truthy(xal_proper_list_p(Cty))) of
            true -> al_cons(al_sym(al_car(Cty)), xal_t9c_ty_expr_list(al_cdr(Cty), nil));
            false -> nil
        end
    end.

%% Rebuilds the type-expression arguments of a container type value.
% local
% -spec xal_t9c_ty_expr_list(any(), list(any())) -> list(any()).
xal_t9c_ty_expr_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xal_t9c_ty_expr_list(al_cdr(Xs), al_cons(xal_t9c_ty_expr(al_car(Xs)), Acc))
    end.

%% True for a container type value a parameterized impl may be attached to: a `list`, `pair`, `vec` or
%% `pvec` whose component types are themselves modelled.
% local
% -spec xal_t9c_container_ty_p(any(), #{string() => boolean()}) -> boolean().
xal_t9c_container_ty_p(Cty, Mts) ->
    case (is_list(Cty) andalso Cty =/= []) of
        true ->
            case al_truthy(xal_proper_list_p(Cty)) of
                true ->
                    case is_list(al_car(Cty)) of
                        true ->
                            case al_truthy(begin
                                H = al_car(Cty),
                                ((H =:= "list") orelse (H =:= "pair") orelse (H =:= "pvec"))
                            end) of
                                true ->
                                    xal_t9c_container_args_ok_p(al_cdr(Cty), Mts);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Component check of `xal-t9c-container-ty-p`.
% local
% -spec xal_t9c_container_args_ok_p(any(), #{string() => boolean()}) -> boolean().
xal_t9c_container_args_ok_p(Xs, Mts) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case (al_truthy(xal_t9c_concrete_ty_p(al_car(Xs), Mts)) orelse
            al_truthy(xal_t9c_container_ty_p(al_car(Xs), Mts))) of
            true -> xal_t9c_container_args_ok_p(al_cdr(Xs), Mts);
            false -> nil
        end
    end.

%% Nesting depth of a type value, the measure the parameterized-impl recursion cap of 16 bounds.
% local
% -spec xal_t9c_ty_depth(any()) -> integer().
xal_t9c_ty_depth(Cty) ->
    case (not ((is_list(Cty) andalso Cty =/= []) andalso al_truthy(xal_proper_list_p(Cty)))) of
        true -> 0;
        false -> al_wrap((1 + xal_t9c_ty_depth_list(al_cdr(Cty), 0)))
    end.

%% Deepest component of a container type value.
% local
% -spec xal_t9c_ty_depth_list(any(), integer()) -> integer().
xal_t9c_ty_depth_list(Xs, Best) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Best;
        false ->
            xal_t9c_ty_depth_list(
                al_cdr(Xs),
                begin
                    D = xal_t9c_ty_depth(al_car(Xs)),
                    case (D > Best) of
                        true -> D;
                        false -> Best
                    end
                end
            )
    end.

%% Parses one parameterized `(impl ((a Ord) ...) (Trait <pattern>) member ...)` block into the record
%% (vec trait-low constraints pattern members what), failing closed on every malformed shape.
% local
% -spec xal_t9c_parse_param_impl(any(), #{string() => any()}) -> xal_respair().
xal_t9c_parse_param_impl(F, Traits) ->
    Cs = al_car(al_cdr(F)),
    Hdr = al_nth(2, F),
    case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 3))) of
        true -> al_cons(nil, "Trait error: malformed parameterized impl block");
        false -> case (not ((is_list(Cs) andalso Cs =/= []) andalso al_truthy(xal_proper_list_p(Cs)))) of
            true -> al_cons(nil, "Trait error: malformed constraint list of a parameterized impl");
            false -> case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
                al_truthy(xal_proper_list_p(Hdr)) andalso
                (xal_proper_list_len(Hdr) =:= 2) andalso
                is_atom(al_car(Hdr)) andalso
                (not al_null(al_car(Hdr))))) of
                true -> al_cons(nil, "Trait error: malformed parameterized impl header, expected (TraitName Pattern)");
                false -> Tlow = string:lowercase(al_str(al_car(Hdr))),
                case (not maps:is_key(Tlow, Traits)) of
                    true -> al_cons(nil, ("Trait error: impl of undeclared trait " ++ Tlow));
                    false ->
                        xal_let_ok(
                            (bs(xal_t9c_parse_impl_cstrs(Cs, al_car(Hdr), Traits, #{}, nil)))(),
                            al_cons(true, al_vec([
                                Tlow,
                                bs,
                                al_nth(1, Hdr),
                                al_cdr(al_cdr(al_cdr(F))),
                                ("impl (" ++ Tlow ++ " " ++ format_sexp(al_nth(1, Hdr)) ++ ")")
                            ]))
                        )
                end
            end
        end
    end.

%% Validates a parameterized impl's `((a Ord) (b Ord))` constraint list, closing each variable's bounds
%% under the supertrait relation and rejecting undeclared traits and duplicate variables.
% local
% -spec xal_t9c_parse_impl_cstrs(any(), any(), #{string() => any()}, #{string() => boolean()}, list(any())) -> xal_respair().
xal_t9c_parse_impl_cstrs(Cs, Tname, Traits, Seen, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not ((is_list(Cs) andalso Cs =/= []) andalso
            al_pairp(al_car(Cs)) andalso
            al_truthy(xal_proper_list_p(al_car(Cs))) andalso
            (xal_proper_list_len(al_car(Cs)) >= 2) andalso
            al_truthy(xal_tparam_sym_valid_p(al_car(al_car(Cs)))))) of
            true -> al_cons(nil, ("Trait error: every constraint of impl " ++ al_str(Tname) ++ " must be a (tyvar Trait ...) pair"));
            false -> case maps:is_key(string:lowercase(al_str(al_car(al_car(Cs)))), Seen) of
                true -> al_cons(nil, ("Trait error: duplicate type variable " ++ al_str(al_car(al_car(Cs))) ++ " in impl " ++ al_str(Tname)));
                false -> Tv = al_car(al_car(Cs)),
                xal_let_ok(
                    (bs0(xal_t9c_parse_bounds(al_cdr(al_car(Cs)), Tname, Tv, Traits, #{}, nil)))(bs(xal_t9c_close_bounds(bs0, Traits))),
                    xal_t9c_parse_impl_cstrs(
                        al_cdr(Cs),
                        Tname,
                        Traits,
                        al_put(Seen, string:lowercase(al_str(Tv)), true),
                        al_cons(al_cons(string:lowercase(al_str(Tv)), bs), Acc)
                    )
                )
            end
        end
    end.

%% Matches a parameterized impl's type pattern against a concrete type value, binding each constraint type
%% variable; returns (cons t solution) or (cons nil nil) when the pattern does not apply.
% local
% -spec xal_t9c_match_pat(any(), any(), #{string() => any()}, #{string() => any()}) -> {boolean(), any()}.
xal_t9c_match_pat(Pat, Cty, Tvs, Sol) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        maps:is_key(string:lowercase(al_str(Pat)), Tvs)) of
        true -> K = string:lowercase(al_str(Pat)),
        case (not maps:is_key(K, Sol)) of
            true -> al_cons(true, al_put(Sol, K, Cty));
            false -> case (xal_t9c_ty_key(maps:get(K, Sol, nil)) =:= xal_t9c_ty_key(Cty)) of
                true -> al_cons(true, Sol);
                false -> [nil]
            end
        end;
        false -> case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
            true -> case (is_list(Cty) andalso (string:lowercase(al_str(Pat)) =:= Cty)) of
                true -> al_cons(true, Sol);
                false -> [nil]
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat)) andalso
                (is_list(Cty) andalso Cty =/= []) andalso
                al_truthy(xal_proper_list_p(Cty)) andalso
                is_list(al_car(Cty)) andalso
                (string:lowercase(al_str(al_car(Pat))) =:= al_car(Cty)) andalso
                (xal_proper_list_len(al_cdr(Pat)) =:= xal_proper_list_len(al_cdr(Cty)))) of
                true -> xal_t9c_match_pat_list(al_cdr(Pat), al_cdr(Cty), Tvs, Sol);
                false -> [nil]
            end
        end
    end.

%% Matches the arguments of a container pattern componentwise.
% local
% -spec xal_t9c_match_pat_list(any(), any(), #{string() => any()}, #{string() => any()}) -> {boolean(), any()}.
xal_t9c_match_pat_list(Ps, Cs, Tvs, Sol) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) andalso (not (is_list(Cs) andalso Cs =/= []))) of
        true -> al_cons(true, Sol);
        false -> case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Cs) andalso Cs =/= []))) of
            true -> [nil];
            false -> R = xal_t9c_match_pat(al_car(Ps), al_car(Cs), Tvs, Sol),
            case al_null(al_car(R)) of
                true -> [nil];
                false -> xal_t9c_match_pat_list(al_cdr(Ps), al_cdr(Cs), Tvs, al_cdr(R))
            end
        end
    end.

%% The type-variable set of a parameterized impl's constraint list.
% local
% -spec xal_t9c_pimpl_tvs(list(any()), #{string() => any()}) -> #{string() => any()}.
xal_t9c_pimpl_tvs(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false -> xal_t9c_pimpl_tvs(al_cdr(Bs), al_put(Acc, al_car(al_car(Bs)), al_cdr(al_car(Bs))))
    end.

%% True for an `(impl ((a Ord)) (Trait pattern) ...)` block, whose first argument is a constraint list.
% local
% -spec xal_t9c_param_impl_p(any()) -> boolean().
xal_t9c_param_impl_p(F) ->
    case (xal_t9c_kind(F) =:= impl) of
        true ->
            case al_truthy(xal_proper_list_p(F)) of
                true ->
                    (al_pairp(al_cdr(F)) andalso
                        al_pairp(al_car(al_cdr(F))) andalso
                        al_pairp(al_car(al_car(al_cdr(F)))));
                false -> nil
            end;
        false -> nil
    end.

%% Collects and validates every parameterized impl of the program.
% local
% -spec xal_t9c_collect_param_impls(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_collect_param_impls(Forms, Traits, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case al_truthy(xal_t9c_param_impl_p(al_car(Forms))) of
            true -> xal_let_ok(
                (pr(xal_t9c_parse_param_impl(al_car(Forms), Traits)))(),
                xal_t9c_collect_param_impls(al_cdr(Forms), Traits, al_cons(pr, Acc))
            );
            false -> xal_t9c_collect_param_impls(al_cdr(Forms), Traits, Acc)
        end
    end.

%% Structural membership of a type value in a demand list, compared by canonical key.
% local
% -spec xal_t9c_ty_mem_p(any(), list(any())) -> boolean().
xal_t9c_ty_mem_p(Cty, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (xal_t9c_ty_key(al_car(Xs)) =:= xal_t9c_ty_key(Cty)) of
            true -> true;
            false -> xal_t9c_ty_mem_p(Cty, al_cdr(Xs))
        end
    end.

%% Adds one type value and every sub-component of it to the demand set a parameterized impl is
%% monomorphized against: a program that reads an element back out of `(list (list i64))` demands the
%% inner `(list i64)` too.
% local
% -spec xal_t9c_add_demand(any(), list(any())) -> list(any()).
xal_t9c_add_demand(Cty, Acc) ->
    case (Cty =:= nil orelse Cty =:= []) of
        true -> Acc;
        false ->
            Acc1 = case al_truthy(xal_t9c_ty_mem_p(Cty, Acc)) of
                true -> Acc;
                false -> al_cons(Cty, Acc)
            end,
            case ((is_list(Cty) andalso Cty =/= []) andalso al_truthy(xal_proper_list_p(Cty))) of
                true -> xal_t9c_add_demand_list(al_cdr(Cty), Acc1);
                false -> Acc1
            end
    end.

%% Adds every component of a container type value to the demand set.
% local
% -spec xal_t9c_add_demand_list(any(), list(any())) -> list(any()).
xal_t9c_add_demand_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xal_t9c_add_demand_list(al_cdr(Xs), xal_t9c_add_demand(al_car(Xs), Acc))
    end.

%% Walks the elements of a form for `xal-t9c-demand-walk`.
% local
% -spec xal_t9c_demand_walk_list(any(), #{string() => boolean()}, list(any())) -> list(any()).
xal_t9c_demand_walk_list(Xs, Mts, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xal_t9c_demand_walk_list(al_cdr(Xs), Mts, xal_t9c_demand_walk(al_car(Xs), Mts, Acc))
    end.

%% Walks a form collecting every sub-expression that reads as a modelled container type.
% local
% -spec xal_t9c_demand_walk(any(), #{string() => boolean()}, list(any())) -> list(any()).
xal_t9c_demand_walk(E, Mts, Acc) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xal_proper_list_p(E)))) of
        true -> Acc;
        false -> Cty = xal_t9c_ty_of(E, #{}, Mts),
        case al_truthy(xal_t9c_container_ty_p(Cty, Mts)) of
            true -> xal_t9c_add_demand(Cty, Acc);
            false -> xal_t9c_demand_walk_list(E, Mts, Acc)
        end
    end.

%% The demand set of the whole program: every modelled container type its forms mention, which is what
%% drives on-demand monomorphization of the parameterized impls.
% local
% -spec xal_t9c_demand_types(any(), #{string() => boolean()}, list(any())) -> list(any()).
xal_t9c_demand_types(Forms, Mts, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false -> xal_t9c_demand_types(al_cdr(Forms), Mts, xal_t9c_demand_walk(al_car(Forms), Mts, Acc))
    end.

%% Substitution mapping each solved impl type variable to the concrete type EXPRESSION it stands for.
% local
% -spec xal_t9c_pimpl_sub(list(string()), #{string() => any()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_pimpl_sub(Keys, Sol, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            xal_t9c_pimpl_sub(
                al_cdr(Keys),
                Sol,
                al_put(Acc, al_car(Keys), xal_t9c_ty_expr(maps:get(al_car(Keys), Sol, nil)))
            )
    end.

%% Component check of `xal-t9c-check-elem-impls` over one type variable's trait bounds.
% local
% -spec xal_t9c_check_elem_bounds(list(string()), string(), #{string() => boolean()}, string()) -> xal_respair().
xal_t9c_check_elem_bounds(TrList, Ty, Impls, What) ->
    case (TrList =:= nil orelse TrList =:= []) of
        true -> [true];
        false -> case maps:is_key((al_car(TrList) ++ "/" ++ Ty), Impls) of
            true -> xal_t9c_check_elem_bounds(al_cdr(TrList), Ty, Impls, What);
            false -> al_cons(nil, ("Trait error: " ++ What ++ " needs an impl of trait " ++ al_car(TrList) ++ " for " ++ Ty))
        end
    end.

%% True when every element impl a parameterized instance needs already exists. A container whose elements do
%% not implement the bounds is not an instance of the impl at all, so it is skipped rather than generated.
% local
% -spec xal_t9c_elem_impls_ok_p(list(any()), #{string() => any()}, #{string() => boolean()}) -> {boolean(), any()}.
xal_t9c_elem_impls_ok_p(Bs, Sol, Impls) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [true];
        false ->
            Tv = al_car(al_car(Bs)),
            Ty = xal_t9c_ty_key(maps:get(Tv, Sol, nil)),
            case al_null(al_car(xal_t9c_check_elem_bounds(al_cdr(al_car(Bs)), Ty, Impls, ""))) of
                true -> [nil];
                false -> xal_t9c_elem_impls_ok_p(al_cdr(Bs), Sol, Impls)
            end
    end.

%% Instantiates one parameterized impl at one demanded concrete type, producing an ordinary concrete
%% `(impl (Trait <type>) member ...)` form the normal lowering then verifies with full kernel certificates.
% local
% -spec xal_t9c_inst_param_impl(list(any()), any(), #{string() => any()}) -> xal_respair().
xal_t9c_inst_param_impl(P, Cty, Sol) ->
    Tvs = xal_t9c_pimpl_tvs(al_at(P, 1), #{}),
    Sub = xal_t9c_pimpl_sub(maps:keys(Tvs), Sol, #{}),
    Tvset = xal_t9c_tvset_of_keys(maps:keys(Tvs), #{}),
    xal_let_ok(
        (members(xal_t9c_inst_members(al_at(P, 3), Sub, Tvset, nil)))(),
        [true | [impl | al_cons([al_sym(al_at(P, 0)), xal_t9c_ty_expr(Cty)], members)]]
    ).

%% Marks every impl type variable so one used in a value position fails closed during instantiation.
% local
% -spec xal_t9c_tvset_of_keys(list(string()), #{string() => any()}) -> #{string() => any()}.
xal_t9c_tvset_of_keys(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xal_t9c_tvset_of_keys(al_cdr(Ks), al_put(Acc, al_car(Ks), true))
    end.

%% Capture-avoiding instantiation of one parameterized impl member: the impl type variables are replaced
%% inside TYPE annotations only, never in value binders or value references.
% local
% -spec xal_t9c_inst_member(any(), #{string() => any()}, #{string() => any()}) -> xal_respair().
xal_t9c_inst_member(D, Sub, Tvset) ->
    case (not ((is_list(D) andalso D =/= []) andalso
        al_truthy(xal_proper_list_p(D)) andalso
        (xal_proper_list_len(D) >= 5) andalso
        (al_nth(3, D) =:= '->'))) of
        true -> al_cons(nil, "Trait error: malformed member def in a parameterized impl");
        false ->
            Nps = xal_t9c_subst_binders(al_nth(2, D), Sub, nil),
            Nret = xal_t9c_subst(al_nth(4, D), Sub),
            xal_let_ok(
                (tail(xal_t9c_inst_list(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(D))))), Sub, Tvset, nil)))(),
                [true | [al_car(D) | [al_car(al_cdr(D)) | [Nps | ['->' | al_cons(Nret, tail)]]]]]
            )
    end.

%% Instantiates every member of a parameterized impl in source order.
% local
% -spec xal_t9c_inst_members(any(), #{string() => any()}, #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_inst_members(Ms, Sub, Tvset, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (mr(xal_t9c_inst_member(al_car(Ms), Sub, Tvset)))(),
                xal_t9c_inst_members(al_cdr(Ms), Sub, Tvset, al_cons(mr, Acc))
            )
    end.

%% Structural unifiability of two impl type patterns: a constraint type variable on either side unifies
%% with anything, so `(list a)` and `(list b)` overlap and `(list a)` and `(pair a b)` do not.
% local
% -spec xal_t9c_pats_unify_p(any(), any(), #{string() => any()}, #{string() => any()}) -> boolean().
xal_t9c_pats_unify_p(A, B, Atvs, Btvs) ->
    case (is_atom(A) andalso
        (not (A =:= nil orelse A =:= [])) andalso
        maps:is_key(string:lowercase(al_str(A)), Atvs)) of
        true -> true;
        false -> case (is_atom(B) andalso
            (not (B =:= nil orelse B =:= [])) andalso
            maps:is_key(string:lowercase(al_str(B)), Btvs)) of
            true -> true;
            false -> case (is_atom(A) andalso is_atom(B)) of
                true -> (string:lowercase(al_str(A)) =:= string:lowercase(al_str(B)));
                false -> case ((is_list(A) andalso A =/= []) andalso
                    al_truthy(xal_proper_list_p(A)) andalso
                    (is_list(B) andalso B =/= []) andalso
                    al_truthy(xal_proper_list_p(B)) andalso
                    (xal_proper_list_len(A) =:= xal_proper_list_len(B))) of
                    true -> xal_t9c_pats_unify_list_p(A, B, Atvs, Btvs);
                    false -> nil
                end
            end
        end
    end.

%% Componentwise unifiability of two impl type patterns.
% local
% -spec xal_t9c_pats_unify_list_p(any(), any(), #{string() => any()}, #{string() => any()}) -> boolean().
xal_t9c_pats_unify_list_p(As, Bs, Atvs, Btvs) ->
    case ((not (is_list(As) andalso As =/= [])) andalso (not (is_list(Bs) andalso Bs =/= []))) of
        true -> true;
        false -> case ((not (is_list(As) andalso As =/= [])) orelse (not (is_list(Bs) andalso Bs =/= []))) of
            true -> nil;
            false -> case (not al_truthy(xal_t9c_pats_unify_p(al_car(As), al_car(Bs), Atvs, Btvs))) of
                true -> nil;
                false -> xal_t9c_pats_unify_list_p(al_cdr(As), al_cdr(Bs), Atvs, Btvs)
            end
        end
    end.

%% True when some parameterized impl of trait `tlow` has a pattern that unifies with `pat`.
% local
% -spec xal_t9c_pimpl_covers_p(list(any()), string(), any(), #{string() => any()}) -> boolean().
xal_t9c_pimpl_covers_p(Ps, Tlow, Pat, Tvs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case ((al_at(al_car(Ps), 0) =:= Tlow) andalso
            al_truthy(xal_t9c_pats_unify_p(Pat, al_at(al_car(Ps), 2), Tvs, xal_t9c_pimpl_tvs(al_at(al_car(Ps), 1), #{})))) of
            true -> true;
            false -> xal_t9c_pimpl_covers_p(al_cdr(Ps), Tlow, Pat, Tvs)
        end
    end.

%% Every supertrait of a parameterized impl's trait needs a parameterized impl of its own that covers the
%% same shape, or the generated instance would call a supertrait method with no impl behind it.
% local
% -spec xal_t9c_check_pimpl_supers(list(string()), list(any()), list(any()), #{string() => any()}) -> xal_respair().
xal_t9c_check_pimpl_supers(Sups, Ps, P, Tvs) ->
    case (Sups =:= nil orelse Sups =:= []) of
        true -> [true];
        false -> case al_truthy(xal_t9c_pimpl_covers_p(Ps, al_car(Sups), al_at(P, 2), Tvs)) of
            true -> xal_t9c_check_pimpl_supers(al_cdr(Sups), Ps, P, Tvs);
            false -> al_cons(nil, ("Trait error: " ++ al_at(P, 4) ++ " needs a parameterized impl of its supertrait " ++ al_car(Sups) ++ " for the same type"))
        end
    end.

%% Rejects two parameterized impls of one trait whose patterns can both match a single concrete type.
% local
% -spec xal_t9c_check_pimpl_overlap(list(any()), list(any()), #{string() => any()}) -> xal_respair().
xal_t9c_check_pimpl_overlap(Rest, P, Tvs) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> [true];
        false -> case ((al_at(al_car(Rest), 0) =:= al_at(P, 0)) andalso
            al_truthy(xal_t9c_pats_unify_p(
                al_at(P, 2),
                al_at(al_car(Rest), 2),
                Tvs,
                xal_t9c_pimpl_tvs(al_at(al_car(Rest), 1), #{})
            ))) of
            true -> al_cons(nil, ("Trait error: overlapping impls: " ++ al_at(P, 4) ++ " and " ++ al_at(al_car(Rest), 4) ++ " both match one concrete type"));
            false -> xal_t9c_check_pimpl_overlap(al_cdr(Rest), P, Tvs)
        end
    end.

%% Rejects a parameterized impl that also matches a concrete impl of the same trait already in the program.
% local
% -spec xal_t9c_check_pimpl_concrete(list(any()), list(any()), #{string() => any()}) -> xal_respair().
xal_t9c_check_pimpl_concrete(Cs, P, Tvs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> [true];
        false -> case ((al_car(al_car(Cs)) =:= al_at(P, 0)) andalso
            al_truthy(al_car(xal_t9c_match_pat(al_at(P, 2), al_cdr(al_car(Cs)), Tvs, #{})))) of
            true -> al_cons(nil, ("Trait error: overlapping impls: " ++ al_at(P, 4) ++ " also matches the concrete impl of " ++ al_at(P, 0) ++ " for " ++ xal_t9c_ty_key(al_cdr(al_car(Cs)))));
            false -> xal_t9c_check_pimpl_concrete(al_cdr(Cs), P, Tvs)
        end
    end.

%% Validates one parameterized impl on its DEFINITION, whether or not the program ever demands an instance:
%% its members are checked against the trait signature at the pattern type (shape, purity, duplicates,
%% unknown and missing methods), its supertraits must be covered, and it may not overlap another impl.
% local
% -spec xal_t9c_validate_pimpl(list(any()), list(any()), list(any()), list(any()), #{string() => any()}) -> xal_respair().
xal_t9c_validate_pimpl(P, Rest, All, Cs, Traits) ->
    Tlow = al_at(P, 0),
    Tvs = xal_t9c_pimpl_tvs(al_at(P, 1), #{}),
    Trec = maps:get(Tlow, Traits, nil),
    Pkey = xal_t9c_ty_key_pat(al_at(P, 2)),
    xal_let_ok(
        (a__o(xal_t9c_check_pimpl_overlap(Rest, P, Tvs)))(a__c(xal_t9c_check_pimpl_concrete(Cs, P, Tvs)), sups(xal_t9c_supers_of(Tlow, Traits)), a__s(xal_t9c_check_pimpl_supers(sups, All, P, Tvs)), lr(xal_t9c_lower_members(al_at(P, 3), Trec, Tlow, Pkey, al_at(P, 2), al_at(P, 4), #{}, nil))),
        xal_let_ok(
            (a__d(xal_t9c_add_defaults(al_at(Trec, 2), Trec, Tlow, Pkey, al_at(P, 2), al_at(P, 4), al_cdr(lr), nil)))(),
            [true]
        )
    ).

%% Canonical rendering of an impl type PATTERN, used only in messages and as a placeholder impl key.
% local
% -spec xal_t9c_ty_key_pat(any()) -> string().
xal_t9c_ty_key_pat(Pat) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
        true -> string:lowercase(al_str(Pat));
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xal_proper_list_p(Pat))) of
            true -> ("(" ++ xal_join(xal_t9c_ty_key_pat_list(Pat, nil), " ") ++ ")");
            false -> ""
        end
    end.

%% Renders every component of an impl type pattern.
% local
% -spec xal_t9c_ty_key_pat_list(any(), list(string())) -> list(string()).
xal_t9c_ty_key_pat_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xal_t9c_ty_key_pat_list(al_cdr(Xs), al_cons(xal_t9c_ty_key_pat(al_car(Xs)), Acc))
    end.

%% Validates every parameterized impl of the program in source order.
% local
% -spec xal_t9c_validate_pimpls(list(any()), list(any()), list(any()), #{string() => any()}) -> xal_respair().
xal_t9c_validate_pimpls(Ps, All, Cs, Traits) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true];
        false ->
            xal_let_ok(
                (a__r(xal_t9c_validate_pimpl(al_car(Ps), al_cdr(Ps), All, Cs, Traits)))(),
                xal_t9c_validate_pimpls(al_cdr(Ps), All, Cs, Traits)
            )
    end.

%% The `(trait . type-value)` pairs of the program's concrete impls at CONTAINER types, which a
%% parameterized impl may not overlap.
% local
% -spec xal_t9c_concrete_ctys(any(), #{string() => boolean()}, list(any())) -> list(any()).
xal_t9c_concrete_ctys(Forms, Mts, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((not (xal_t9c_kind(F) =:= impl)) orelse al_truthy(xal_t9c_param_impl_p(F))) of
                true -> xal_t9c_concrete_ctys(al_cdr(Forms), Mts, Acc);
                false ->
                    Hdr = case (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
                        true -> al_car(al_cdr(F));
                        false -> nil
                    end,
                    xal_t9c_concrete_ctys(
                        al_cdr(Forms),
                        Mts,
                        case ((is_list(Hdr) andalso Hdr =/= []) andalso
                            al_truthy(xal_proper_list_p(Hdr)) andalso
                            (xal_proper_list_len(Hdr) =:= 2) andalso
                            is_atom(al_car(Hdr)) andalso
                            (not al_null(al_car(Hdr))) andalso
                            al_pairp(al_nth(1, Hdr))) of
                            true -> al_cons(al_cons(string:lowercase(al_str(al_car(Hdr))), xal_t9c_ty_of(al_nth(1, Hdr), #{}, Mts)), Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Tries every parameterized impl against one demanded type: a match that is not implemented yet becomes a
%% monomorphized instance, while a match on a type that already has an impl of that trait is an overlap.
% local
% -spec xal_t9c_gen_for_ty(list(any()), any(), #{string() => boolean()}, #{string() => boolean()}, list(any())) -> xal_respair().
xal_t9c_gen_for_ty(Ps, Cty, Impls, Mts, News) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true | al_cons(News, Impls)];
        false ->
            P = al_car(Ps),
            Tvs = xal_t9c_pimpl_tvs(al_at(P, 1), #{}),
            M = xal_t9c_match_pat(al_at(P, 2), Cty, Tvs, #{}),
            case al_null(al_car(M)) of
                true -> xal_t9c_gen_for_ty(al_cdr(Ps), Cty, Impls, Mts, News);
                false ->
                    Key = (al_at(P, 0) ++ "/" ++ xal_t9c_ty_key(Cty)),
                    What = ("impl (" ++ al_at(P, 0) ++ " " ++ xal_t9c_ty_key(Cty) ++ ")"),
                    case maps:is_key(Key, Impls) of
                        true -> al_cons(nil, ("Trait error: overlapping impls: " ++ What ++ " is already implemented by another impl"));
                        false -> case (xal_t9c_ty_depth(Cty) > 16) of
                            true -> al_cons(nil, ("Trait error: " ++ What ++ " exceeds the parameterized impl recursion depth cap of 16"));
                            false -> case (not al_truthy(xal_t9c_container_ty_p(Cty, Mts))) of
                                true -> al_cons(nil, ("Trait error: unmodeled trait type " ++ xal_t9c_ty_key(Cty)));
                                false -> case (not al_truthy(al_car(xal_t9c_elem_impls_ok_p(al_at(P, 1), al_cdr(M), Impls)))) of
                                    true -> xal_t9c_gen_for_ty(al_cdr(Ps), Cty, Impls, Mts, News);
                                    false -> xal_let_ok(
                                        (inst(xal_t9c_inst_param_impl(P, Cty, al_cdr(M))))(),
                                        xal_t9c_gen_for_ty(al_cdr(Ps), Cty, al_put(Impls, Key, true), Mts, al_cons(inst, News))
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Monomorphizes the program's parameterized impls against its demanded types, shallowest type first so an
%% element instance always exists before the container instance that needs it, under a 64-instance budget.
% local
% -spec xal_t9c_gen_param_impls(list(any()), list(any()), #{string() => boolean()}, #{string() => boolean()}, integer(), list(any())) -> xal_respair().
xal_t9c_gen_param_impls(Work, Ps, Impls, Mts, N, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (N > 64) of
            true -> al_cons(nil, "Trait error: too many monomorphized parameterized impl instances (cap 64)");
            false -> xal_let_ok(
                (r(xal_t9c_gen_for_ty(Ps, al_car(Work), Impls, Mts, nil)))(),
                xal_t9c_gen_param_impls(
                    al_cdr(Work),
                    Ps,
                    al_cdr(r),
                    Mts,
                    al_wrap((N + xal_proper_list_len(al_car(r)))),
                    xal_rev_append(al_car(r), Acc)
                )
            )
        end
    end.

%% Orders a demand set shallowest type first, the order parameterized monomorphization needs, and fails
%% closed when a demanded type nests deeper than the recursion cap of 16.
% local
% -spec xal_t9c_sort_demands(list(any()), integer(), list(any())) -> xal_respair().
xal_t9c_sort_demands(Xs, D, Acc) ->
    Deep = xal_t9c_too_deep(Xs),
    case (not (Deep =:= nil orelse Deep =:= [])) of
        true -> al_cons(nil, ("Trait error: type " ++ Deep ++ " exceeds the parameterized impl recursion depth cap of 16"));
        false -> al_cons(true, xal_t9c_sort_loop(Xs, 0, nil))
    end.

%% Reports the first demanded type nested deeper than the cap of 16.
% local
% -spec xal_t9c_too_deep(list(any())) -> string() | nil.
xal_t9c_too_deep(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (xal_t9c_ty_depth(al_car(Xs)) > 16) of
            true -> xal_t9c_ty_key(al_car(Xs));
            false -> xal_t9c_too_deep(al_cdr(Xs))
        end
    end.

%% Bucket pass of `xal-t9c-sort-demands`, collecting one nesting depth at a time.
% local
% -spec xal_t9c_sort_loop(list(any()), integer(), list(any())) -> list(any()).
xal_t9c_sort_loop(Xs, D, Acc) ->
    case (D > 16) of
        true -> lists:reverse(Acc);
        false -> xal_t9c_sort_loop(Xs, al_wrap((D + 1)), xal_t9c_take_depth(Xs, D, Acc))
    end.

%% Collects every demanded type of exactly one nesting depth.
% local
% -spec xal_t9c_take_depth(list(any()), integer(), list(any())) -> list(any()).
xal_t9c_take_depth(Xs, D, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (xal_t9c_ty_depth(al_car(Xs)) =:= D) of
            true -> xal_t9c_take_depth(al_cdr(Xs), D, al_cons(al_car(Xs), Acc));
            false -> xal_t9c_take_depth(al_cdr(Xs), D, Acc)
        end
    end.

%% The `(trait . type-key)` pairs of the generated concrete instances, for the supertrait obligation check.
% local
% -spec xal_t9c_inst_pairs(list(any()), #{string() => boolean()}, list(any())) -> list(any()).
xal_t9c_inst_pairs(Forms, Mts, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hdr = al_car(al_cdr(al_car(Forms))),
            xal_t9c_inst_pairs(
                al_cdr(Forms),
                Mts,
                al_cons(al_cons(string:lowercase(al_str(al_car(Hdr))), xal_t9c_ty_key(xal_t9c_ty_of(al_nth(1, Hdr), #{}, Mts))), Acc)
            )
    end.

%% Seeds the impl table with every plain `(impl (Trait Ty) ...)` key, so overlap and element-impl checks see
%% the impls the program writes by hand.
% local
% -spec xal_t9c_seed_impls(list(any()), #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_seed_impls(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            xal_t9c_seed_impls(
                al_cdr(Pairs),
                al_put(Acc, (al_car(al_car(Pairs)) ++ "/" ++ al_cdr(al_car(Pairs))), true)
            )
    end.

%% Solves a constrained generic's type variables by matching declared parameter types against argument types,
%% accepting caller type variables in `caller-tvs` when pre-checking a generic body.
% local
% -spec xal_t9c_solve(any(), list(any()), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, #{string() => string()}) -> xal_respair().
xal_t9c_solve(Ps, Tys, Tvset, CallerTvs, Mts, Sol) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (Tys =:= nil orelse Tys =:= [])) of
        true -> al_cons(true, Sol);
        false ->
            P = al_car(Ps),
            Pty = case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                al_truthy(begin
                    N = xal_proper_list_len(P),
                    ((N =:= 2) orelse (N =:= 3))
                end)) of
                true -> al_nth(1, P);
                false -> nil
            end,
            Low = case (is_atom(Pty) andalso (not (Pty =:= nil orelse Pty =:= []))) of
                true -> string:lowercase(al_str(Pty));
                false -> ""
            end,
            case maps:is_key(Low, Tvset) of
                true -> Aty = al_car(Tys),
                case (not (is_list(Aty) andalso
                    (al_truthy(xal_t9c_concrete_ty_p(Aty, Mts)) orelse maps:is_key(Aty, CallerTvs)))) of
                    true -> al_cons(nil, ("Trait error: cannot infer a concrete type for type variable " ++ Low ++ " at a constrained generic call"));
                    false -> case (maps:is_key(Low, Sol) andalso (not (maps:get(Low, Sol, nil) =:= Aty))) of
                        true -> al_cons(nil, ("Trait error: inconsistent bindings for type variable " ++ Low ++ " at a constrained generic call"));
                        false -> xal_t9c_solve(al_cdr(Ps), al_cdr(Tys), Tvset, CallerTvs, Mts, al_put(Sol, Low, Aty))
                    end
                end;
                false -> case (al_null(al_car(Tys)) andalso al_truthy(xal_t9c_ty_mentions_tv_p(Pty, Tvset))) of
                    true -> al_cons(nil, "Trait error: cannot infer the type of an argument at a constrained generic call");
                    false ->
                        xal_let_ok(
                            (nsol(xal_t9c_unify_ty(Pty, al_car(Tys), Tvset, Sol)))(),
                            xal_t9c_solve(al_cdr(Ps), al_cdr(Tys), Tvset, CallerTvs, Mts, nsol)
                        )
                end
            end
    end.

%% True when a declared parameter type mentions one of the callee type variables in `tvset`.
% local
% -spec xal_t9c_ty_mentions_tv_p(any(), #{string() => any()}) -> boolean().
xal_t9c_ty_mentions_tv_p(Ty, Tvset) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> maps:is_key(string:lowercase(al_str(Ty)), Tvset);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xal_t9c_ty_mentions_tv_p(al_car(Ty), Tvset) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_t9c_ty_mentions_tv_p(al_cdr(Ty), Tvset)
            end;
            false -> nil
        end
    end.

%% Binds a callee type variable by matching one declared parameter type against one inferred argument type.
%% An unknown argument type binds nothing, while a known one must match the declared shape wherever the declared type
%% mentions a variable: a second argument that disagrees with a binding already made, a compound argument type (a
%% list read at an element position, say) at a bare variable, and a known argument no structural rule below matches
%% (another container, a bare value at `(map K a)`, an unmodelled head such as `tuple`) all fail the call closed
%% rather than leave the variable to another argument. A declared `list`/`vec`/`pair` also accepts the literal types
%% `("list-lit" T)`/`("vec-lit" T)`/`("pair-lit" A B)`, and an optional `(? T)` takes `(? T)`, a bare value of T (the
%% compiler binds T from it) or nil, exactly as the compiler's own unifier does.
% local
% -spec xal_t9c_unify_ty(any(), any(), #{string() => any()}, #{string() => string()}) -> xal_respair().
xal_t9c_unify_ty(Pty, Aty, Tvset, Sol) ->
    case (Aty =:= nil orelse Aty =:= []) of
        true -> al_cons(true, Sol);
        false -> case (is_atom(Pty) andalso
            (not (Pty =:= nil orelse Pty =:= [])) andalso
            maps:is_key(string:lowercase(al_str(Pty)), Tvset)) of
            true -> Low = string:lowercase(al_str(Pty)),
            case (not is_list(Aty)) of
                true -> al_cons(nil, ("Trait error: type variable " ++ Low ++ " is bound to a compound type at a constrained generic call"));
                false -> case (maps:is_key(Low, Sol) andalso (not (maps:get(Low, Sol, nil) =:= Aty))) of
                    true -> al_cons(nil, ("Trait error: inconsistent bindings for type variable " ++ Low ++ " at a constrained generic call"));
                    false -> case maps:is_key(Low, Sol) of
                        true -> al_cons(true, Sol);
                        false -> al_cons(true, al_put(Sol, Low, Aty))
                    end
                end
            end;
            false -> case is_atom(Pty) of
                true -> al_cons(true, Sol);
                false -> case (not ((is_list(Pty) andalso Pty =/= []) andalso
                    al_truthy(xal_proper_list_p(Pty)) andalso
                    is_atom(al_car(Pty)) andalso
                    (not al_null(al_car(Pty))))) of
                    true -> case al_truthy(xal_t9c_ty_mentions_tv_p(Pty, Tvset)) of
                        true -> al_cons(nil, "Trait error: an argument does not have the declared shape of its type variables at a constrained generic call");
                        false -> al_cons(true, Sol)
                    end;
                    false -> H = string:lowercase(al_str(al_car(Pty))),
                    N = xal_proper_list_len(Pty),
                    Ah = xal_t9c_cty_head(Aty),
                    case ((N =:= 2) andalso (H =:= "list") andalso ((Ah =:= "list") orelse (Ah =:= "list-lit"))) of
                        true -> xal_t9c_unify_ty(al_nth(1, Pty), al_nth(1, Aty), Tvset, Sol);
                        false -> case ((N =:= 2) andalso (H =:= "pvec") andalso (Ah =:= "pvec")) of
                            true -> xal_t9c_unify_ty(al_nth(1, Pty), al_nth(1, Aty), Tvset, Sol);
                            false -> case (((N =:= 2) orelse ((N =:= 3) andalso is_number(al_nth(2, Pty)))) andalso
                                (H =:= "vec") andalso
                                ((Ah =:= "vec") orelse (Ah =:= "vec-lit"))) of
                                true -> xal_t9c_unify_ty(al_nth(1, Pty), al_nth(1, Aty), Tvset, Sol);
                                false -> case ((N =:= 3) andalso (H =:= "pair") andalso ((Ah =:= "pair") orelse (Ah =:= "pair-lit"))) of
                                    true -> xal_let_ok(
                                        (s1(xal_t9c_unify_ty(al_nth(1, Pty), al_nth(1, Aty), Tvset, Sol)))(),
                                        xal_t9c_unify_ty(al_nth(2, Pty), al_nth(2, Aty), Tvset, s1)
                                    );
                                    false -> case ((N =:= 2) andalso (H =:= "?") andalso (Ah =:= "?")) of
                                        true -> xal_t9c_unify_ty(al_nth(1, Pty), al_nth(1, Aty), Tvset, Sol);
                                        false -> case ((N =:= 2) andalso (H =:= "?") andalso is_list(Aty)) of
                                            true -> xal_t9c_unify_ty(al_nth(1, Pty), Aty, Tvset, Sol);
                                            false -> case ((N =:= 2) andalso (H =:= "?") andalso (Ah =:= "list-lit") andalso al_null(al_cdr(Aty))) of
                                                true -> al_cons(true, Sol);
                                                false -> case ((N =:= 3) andalso (H =:= "map") andalso (Ah =:= "map")) of
                                                    true -> xal_let_ok(
                                                        (s1(xal_t9c_unify_ty(al_nth(1, Pty), al_nth(1, Aty), Tvset, Sol)))(),
                                                        xal_t9c_unify_ty(al_nth(2, Pty), al_nth(2, Aty), Tvset, s1)
                                                    );
                                                    false -> case al_truthy(xal_t9c_ty_mentions_tv_p(Pty, Tvset)) of
                                                        true -> al_cons(nil, ("Trait error: an argument does not have the declared " ++ H ++ " shape of its type variables at a constrained generic call"));
                                                        false -> al_cons(true, Sol)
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

%% Checks every constrained type variable was solved to a type implementing all its traits, accumulating suffix chunks in O(N).
% local
% -spec xal_t9c_inst_suffix_loop(list(any()), #{string() => string()}, #{string() => boolean()}, any()) -> xal_respair().
xal_t9c_inst_suffix_loop(Cs, Sol, Impls, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, bytes_concat(lists:reverse(Acc)));
        false ->
            Tv = string:lowercase(al_str(al_car(al_car(Cs)))),
            TrList = al_cdr(al_car(Cs)),
            Ty = al_map_get_or(Sol, Tv, nil),
            case (Ty =:= nil orelse Ty =:= []) of
                true -> al_cons(nil, ("Trait error: unsolved type variable " ++ Tv ++ " at a constrained generic call"));
                false -> case (not al_truthy(xal_t9c_has_all_impls_p(TrList, Ty, Impls))) of
                    true -> al_cons(nil, ("Trait error: missing impl: " ++ Ty ++ " does not implement trait " ++ al_car(TrList)));
                    false -> xal_t9c_inst_suffix_loop(al_cdr(Cs), Sol, Impls, [xal_t9c_zenc(Ty) | al_cons("_", Acc)])
                end
            end
    end.

%% Checks every constrained type variable was solved to a type implementing all its traits, building the name suffix.
% local
% -spec xal_t9c_inst_suffix(list(any()), #{string() => string()}, #{string() => boolean()}, string()) -> xal_respair().
xal_t9c_inst_suffix(Cs, Sol, Impls, Acc) ->
    xal_let_ok((sfx(xal_t9c_inst_suffix_loop(Cs, Sol, Impls, nil)))(), al_cons(true, (Acc ++ sfx))).

%% Verifies that each callee constraint solved in `'check` mode is satisfied by either the caller's trait bounds
%% (for a caller type variable) or declared impls (for a concrete type).
% local
% -spec xal_t9c_check_sol(list(any()), #{string() => string()}, #{string() => any()}, #{string() => boolean()}, string()) -> xal_respair().
xal_t9c_check_sol(Cs, Sol, CallerTvs, Impls, Hn) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, true);
        false ->
            Tv = string:lowercase(al_str(al_car(al_car(Cs)))),
            TrList = al_cdr(al_car(Cs)),
            Ty = al_map_get_or(Sol, Tv, nil),
            case (Ty =:= nil orelse Ty =:= []) of
                true -> al_cons(nil, ("Trait error: unsolved type variable " ++ Tv ++ " calling " ++ Hn));
                false -> case maps:is_key(Ty, CallerTvs) of
                    true -> case (not al_truthy(xal_t9c_bounds_subset_p(TrList, maps:get(Ty, CallerTvs, nil)))) of
                        true -> al_cons(nil, ("Trait error: unconstrained call to generic " ++ Hn ++ ": type variable " ++ Ty ++ " does not satisfy all required trait bounds"));
                        false -> xal_t9c_check_sol(al_cdr(Cs), Sol, CallerTvs, Impls, Hn)
                    end;
                    false -> case (not al_truthy(xal_t9c_has_all_impls_p(TrList, Ty, Impls))) of
                        true -> al_cons(nil, ("Trait error: missing impl: " ++ Ty ++ " does not satisfy bounds of " ++ Hn));
                        false -> xal_t9c_check_sol(al_cdr(Cs), Sol, CallerTvs, Impls, Hn)
                    end
                end
            end
    end.

%% Validates a call to a constrained generic during pre-substitution checking of another constrained generic body.
% local
% -spec xal_t9c_check_gen_call(any(), string(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_check_gen_call(E, Hn, Env, Ctx) ->
    G = maps:get(Hn, al_at(Ctx, 3), nil),
    Nargs = xal_proper_list_len(al_cdr(E)),
    Want = xal_proper_list_len(al_at(G, 4)),
    case (not (Nargs =:= Want)) of
        true -> al_cons(nil, ("Trait error: arity mismatch: constrained generic " ++ Hn ++ " expects " ++ al_str(Want) ++ " arguments but got " ++ al_str(Nargs)));
        false ->
            xal_let_ok(
                (ar(xal_t9c_rw_args(al_cdr(E), Env, Ctx, nil, nil)))(),
                begin
                    Tvset = xal_t9c_tvset(al_at(G, 2), #{}),
                    xal_let_ok(
                        (sol(xal_t9c_solve(al_at(G, 4), al_at(ar, 1), Tvset, al_at(Ctx, 5), al_at(Ctx, 7), #{})))(a__ck(xal_t9c_check_sol(al_at(G, 2), sol, al_at(Ctx, 5), al_at(Ctx, 2), Hn)), a__nv(xal_t9c_check_gen_nonvar(al_at(G, 4), al_at(ar, 1), Tvset, Ctx, Hn))),
                        begin
                            Sig = al_at(G, 5),
                            RawRt = case ((is_list(Sig) andalso Sig =/= []) andalso (al_car(Sig) =:= '->') andalso al_pairp(al_cdr(Sig))) of
                                true -> al_car(al_cdr(Sig));
                                false -> nil
                            end,
                            RtBase = case ((is_list(RawRt) andalso RawRt =/= []) andalso
                                al_truthy(xal_proper_list_p(RawRt)) andalso
                                (xal_proper_list_len(RawRt) =:= 2) andalso
                                is_atom(al_car(RawRt)) andalso
                                al_pairp(al_car(al_cdr(RawRt)))) of
                                true -> al_car(RawRt);
                                false -> RawRt
                            end,
                            Rt = case (is_atom(RtBase) andalso
                                (not (RtBase =:= nil orelse RtBase =:= [])) andalso
                                maps:is_key(string:lowercase(al_str(RtBase)), sol)) of
                                true -> maps:get(string:lowercase(al_str(RtBase)), sol, nil);
                                false -> xal_t9c_ty_of(
                                    xal_t9c_subst(RtBase, xal_t9c_sol_sub(al_at(G, 2), sol, #{})),
                                    al_at(Ctx, 5),
                                    al_at(Ctx, 7)
                                )
                            end,
                            al_cons(true, al_vec([al_cons(al_car(E), al_at(ar, 0)), Rt]))
                        end
                    )
                end
            )
    end.

%% Substitution carrying each solved callee type variable to the concrete or caller type it was solved at.
% local
% -spec xal_t9c_sol_sub(list(any()), #{string() => string()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_sol_sub(Cs, Sol, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            Tv = string:lowercase(al_str(al_car(al_car(Cs)))),
            xal_t9c_sol_sub(
                al_cdr(Cs),
                Sol,
                case maps:is_key(Tv, Sol) of
                    true -> al_put(Acc, Tv, al_sym(maps:get(Tv, Sol, nil)));
                    false -> Acc
                end
            )
    end.

%% Resolves a constrained generic call to its monomorphic instance after solving every type variable.
% local
% -spec xal_t9c_rw_gen_call(any(), string(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_gen_call(E, Hn, Env, Ctx) ->
    G = maps:get(Hn, al_at(Ctx, 3), nil),
    Nargs = xal_proper_list_len(al_cdr(E)),
    Want = xal_proper_list_len(al_at(G, 4)),
    case (not (Nargs =:= Want)) of
        true -> al_cons(nil, ("Trait error: arity mismatch: constrained generic " ++ Hn ++ " expects " ++ al_str(Want) ++ " arguments but got " ++ al_str(Nargs)));
        false ->
            xal_let_ok(
                (ar(xal_t9c_rw_args(al_cdr(E), Env, Ctx, nil, nil)))(),
                begin
                    Tvset = xal_t9c_tvset(al_at(G, 2), #{}),
                    xal_let_ok(
                        (sol(xal_t9c_solve(al_at(G, 4), al_at(ar, 1), Tvset, #{}, al_at(Ctx, 7), #{})))(),
                        xal_let_ok(
                            (sfx(xal_t9c_inst_suffix(al_at(G, 2), sol, al_at(Ctx, 2), "")))(),
                            begin
                                Nm = al_sym((al_str(al_at(G, 1)) ++ "__xat" ++ sfx)),
                                Rt = al_map_get_or(al_at(Ctx, 4), string:lowercase((al_str(al_at(G, 1)) ++ "__xat" ++ sfx)), nil),
                                al_cons(true, al_vec([al_cons(Nm, al_at(ar, 0)), Rt]))
                            end
                        )
                    )
                end
            )
    end.

%% Dispatches one symbol-headed form to its binder-aware rewriter, its trait or generic call resolver,
%% or the ordinary call path.
% local
% -spec xal_t9c_rw_form(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_form(E, Env, Ctx) ->
    Hn = xal_t9c_head(E),
    case ((Hn =:= "quote") orelse (Hn =:= "quasiquote") orelse (Hn =:= "__xa_vec_lit")) of
        true -> al_cons(true, al_vec([E, nil]));
        false -> case ((Hn =:= "let") orelse (Hn =:= "par-let")) of
            true -> xal_t9c_rw_let(E, Env, Ctx, nil);
            false -> case (Hn =:= "let*") of
                true -> xal_t9c_rw_let(E, Env, Ctx, true);
                false -> case (Hn =:= "lambda") of
                    true -> xal_t9c_rw_lambda(E, Env, Ctx);
                    false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                        true -> xal_t9c_rw_bind(E, Env, Ctx);
                        false -> case (Hn =:= "match") of
                            true -> xal_t9c_rw_match(E, Env, Ctx);
                            false -> case (Hn =:= "case") of
                                true -> xal_t9c_rw_case(E, Env, Ctx);
                                false -> case (Hn =:= "cond") of
                                    true -> xal_t9c_rw_cond(E, Env, Ctx);
                                    false -> case maps:is_key(Hn, al_at(Ctx, 0)) of
                                        true -> xal_t9c_rw_trait_call(E, Hn, Env, Ctx);
                                        false -> case (maps:is_key(Hn, al_at(Ctx, 3)) andalso (al_at(Ctx, 6) =:= rw)) of
                                            true -> xal_t9c_rw_gen_call(E, Hn, Env, Ctx);
                                            false -> case (maps:is_key(Hn, al_at(Ctx, 3)) andalso (al_at(Ctx, 6) =:= check)) of
                                                true -> xal_t9c_check_gen_call(E, Hn, Env, Ctx);
                                                false -> xal_t9c_rw_plain(E, Hn, Env, Ctx)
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

%% True for an exact integer literal outside the signed 64-bit range: its only source type is the
%% arbitrary-precision `int`, never `i64`, so a trait call on it must dispatch to the `int` impl.
% local
% -spec xal_t9c_bigint_lit_p(any()) -> boolean().
xal_t9c_bigint_lit_p(V) ->
    case is_number(V) of
        true ->
            case al_truthy(xal_is_int_str(al_str(V))) of
                true ->
                    ((V > xal_i64_max_val()) orelse (V < xal_i64_min_val()));
                false -> nil
            end;
        false -> nil
    end.

%% Rewrites one expression, returning the rewritten form and its inferred static type (nil when unknown).
% local
% -spec xal_t9c_rw(any(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw(E, Env, Ctx) ->
    case (E =:= nil orelse E =:= []) of
        true -> al_cons(true, al_vec([E, ["list-lit"]]));
        false -> case (E =:= true) of
            true -> al_cons(true, al_vec([E, "bool"]));
            false -> case is_number(E) of
                true -> al_cons(true, al_vec([
    E,
    case al_truthy(xal_t9c_bigint_lit_p(E)) of
        true -> "int";
        false -> case al_truthy(xal_is_int_str(al_str(E))) of
            true -> "i64";
            false -> nil
        end
    end
]));
                false -> case is_list(E) of
                    true -> al_cons(true, al_vec([E, "str"]));
                    false -> case is_atom(E) of
                        true -> al_cons(true, al_vec([E, al_map_get_or(Env, string:lowercase(al_str(E)), nil)]));
                        false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xal_proper_list_p(E)))) of
                            true -> al_cons(true, al_vec([E, nil]));
                            false -> xal_t9c_rw_form(E, Env, Ctx)
                        end
                    end
                end
            end
        end
    end.

%% Records each top-level def's concrete return type so calls to it can be typed during call resolution.
% local
% -spec xal_t9c_defret(any(), #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_defret(Forms, Mts, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Hn = xal_t9c_head(F),
            case (not ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local"))) of
                true -> xal_t9c_defret(al_cdr(Forms), Mts, Acc);
                false ->
                    Hdr = case al_pairp(al_cdr(F)) of
                        true -> al_car(al_cdr(F));
                        false -> nil
                    end,
                    Nm = case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                        true -> Hdr;
                        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                            is_atom(al_car(Hdr)) andalso
                            (not al_null(al_car(Hdr)))) of
                            true -> al_car(Hdr);
                            false -> nil
                        end
                    end,
                    Ret = case (al_truthy(xal_proper_list_p(F)) andalso
                        (xal_proper_list_len(F) >= 5) andalso
                        (al_nth(3, F) =:= '->') andalso
                        is_atom(Hdr)) of
                        true -> xal_t9c_ty_of(al_nth(4, F), #{}, Mts);
                        false -> nil
                    end,
                    case ((Nm =:= nil orelse Nm =:= []) orelse (Ret =:= nil orelse Ret =:= [])) of
                        true -> xal_t9c_defret(al_cdr(Forms), Mts, Acc);
                        false -> xal_t9c_defret(al_cdr(Forms), Mts, al_put(Acc, string:lowercase(al_str(Nm)), Ret))
                    end
            end
    end.

%% Rewrites contract and body forms of one def, binding `result` to `ret-ty` inside `ensures` clauses only.
% local
% -spec xal_t9c_rw_def_body(any(), #{string() => any()}, list(any()), any(), list(any())) -> xal_respair().
xal_t9c_rw_def_body(Xs, Env, Ctx, RetTy, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(true, xal_rev_append(Acc, Xs));
            false -> E = al_car(Xs),
            IsEns = (xal_t9c_head(E) =:= "ensures"),
            Eenv = case ((not (RetTy =:= nil orelse RetTy =:= [])) andalso al_truthy(IsEns)) of
                true -> al_put(Env, "result", RetTy);
                false -> Env
            end,
            Ectx = case al_truthy(IsEns) of
                true -> xal_t9c_drop_guarded([result], Ctx);
                false -> Ctx
            end,
            xal_let_ok(
                (r(xal_t9c_rw(E, Eenv, Ectx)))(),
                xal_t9c_rw_def_body(al_cdr(Xs), Env, Ctx, RetTy, al_cons(al_at(r, 0), Acc))
            )
        end
    end.

%% Resolves trait/generic calls inside inline-refined `(name ty pred)` parameter predicates.
% local
% -spec xal_t9c_rw_params(any(), #{string() => any()}, list(any()), list(any())) -> xal_respair().
xal_t9c_rw_params(Ps, Env, Ctx, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(true, xal_rev_append(Acc, Ps));
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                (xal_proper_list_len(P) =:= 3) andalso
                is_atom(al_car(P))) of
                true ->
                    xal_let_ok(
                        (r(xal_t9c_rw(al_nth(2, P), Env, Ctx)))(),
                        xal_t9c_rw_params(al_cdr(Ps), Env, Ctx, al_cons([al_car(P), al_nth(1, P), al_at(r, 0)], Acc))
                    );
                false -> xal_t9c_rw_params(al_cdr(Ps), Env, Ctx, al_cons(P, Acc))
            end
    end.

%% Removes one name from the modelled-type set, used to mask a definition's own type parameters.
% local
% -spec xal_t9c_mask_mts(any(), #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_mask_mts(Names, Mts) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> Mts;
        false -> case (is_atom(al_car(Names)) andalso
            (not al_null(al_car(Names))) andalso
            (not (al_car(Names) =:= true))) of
            true -> xal_t9c_mask_mts(al_cdr(Names), maps:remove(string:lowercase(al_str(al_car(Names))), Mts));
            false -> case (al_pairp(al_car(Names)) andalso
                is_atom(al_car(al_car(Names))) andalso
                (not al_null(al_car(al_car(Names))))) of
                true -> xal_t9c_mask_mts(al_cdr(Names), maps:remove(string:lowercase(al_str(al_car(al_car(Names)))), Mts));
                false -> xal_t9c_mask_mts(al_cdr(Names), Mts)
            end
        end
    end.

%% Context of one definition: its own header type parameters shadow the declared types of the same name, so
%% a type variable is never read as a struct or data type the program happens to declare.
% local
% -spec xal_t9c_mask_ctx(list(any()), any()) -> list(any()).
xal_t9c_mask_ctx(Ctx, Hdr) ->
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xal_proper_list_p(Hdr)) andalso
        al_pairp(al_cdr(Hdr)))) of
        true -> Ctx;
        false ->
            al_vec([
                al_at(Ctx, 0),
                al_at(Ctx, 1),
                al_at(Ctx, 2),
                al_at(Ctx, 3),
                al_at(Ctx, 4),
                al_at(Ctx, 5),
                al_at(Ctx, 6),
                xal_t9c_mask_mts(al_cdr(Hdr), al_at(Ctx, 7)),
                al_at(Ctx, 8),
                al_at(Ctx, 9),
                al_at(Ctx, 10),
                al_at(Ctx, 11)
            ])
    end.

%% Resolves every trait and constrained generic call in one def's parameters, return refinement, contracts and body.
% local
% -spec xal_t9c_resolve_def(any(), list(any())) -> xal_respair().
xal_t9c_resolve_def(F, Ctx) ->
    case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 4))) of
        true -> al_cons(true, F);
        false ->
            Rest = al_cdr(al_cdr(al_cdr(F))),
            Hasr = ((is_list(Rest) andalso Rest =/= []) andalso
                (al_car(Rest) =:= '->') andalso
                al_pairp(al_cdr(Rest))),
            Sp1 = xal_t9c_split_at(
                Rest,
                case al_truthy(Hasr) of
                    true -> 2;
                    false -> 0
                end,
                nil
            ),
            Sp2 = xal_t9c_split_at(
                al_cdr(Sp1),
                case (al_pairp(al_cdr(Sp1)) andalso al_truthy(xal_t9c_eff_spec_p(al_car(al_cdr(Sp1))))) of
                    true -> 1;
                    false -> 0
                end,
                nil
            ),
            RawRt = case al_truthy(Hasr) of
                true -> al_car(al_cdr(Rest));
                false -> nil
            end,
            Dctx = xal_t9c_mask_ctx(Ctx, al_car(al_cdr(F))),
            RetTy = case al_truthy(Hasr) of
                true -> xal_t9c_ty_of(RawRt, al_at(Dctx, 5), al_at(Dctx, 7));
                false -> nil
            end,
            IsRef = case al_truthy(Hasr) of
                true ->
                    case (is_list(RawRt) andalso RawRt =/= []) of
                        true ->
                            case al_truthy(xal_proper_list_p(RawRt)) of
                                true ->
                                    ((xal_proper_list_len(RawRt) =:= 2) andalso
                                        is_atom(al_car(RawRt)) andalso
                                        al_pairp(al_car(al_cdr(RawRt))) andalso
                                        (not (RetTy =:= nil orelse RetTy =:= [])));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Env = xal_t9c_param_env(al_nth(2, F), al_at(Dctx, 5), al_at(Dctx, 7), #{}),
            Gp = case (al_truthy(al_at(Dctx, 11)) andalso is_atom(al_car(al_cdr(F)))) of
                true -> xal_t9c_guarded_params(al_nth(2, F), al_at(Dctx, 5), al_at(Dctx, 7), #{});
                false -> #{}
            end,
            Bctx = case (al_len(Gp) =:= 0) of
                true -> Dctx;
                false -> xal_t9c_with_guarded(Dctx, Gp)
            end,
            xal_let_ok(
                (a__sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_nth(2, F), nil), Dctx)))(ps2(xal_t9c_rw_params(al_nth(2, F), Env, Dctx, nil)), sp1b(
                    case al_truthy(IsRef) of
                        true ->
                            xal_let_ok(
                                (pr(
                                    xal_t9c_rw(
                                        al_car(al_cdr(RawRt)),
                                        al_put(Env, "result", RetTy),
                                        xal_t9c_drop_guarded([result], Bctx)
                                    )
                                ))(),
                                [true | ['->', [al_car(RawRt), al_at(pr, 0)]]]
                            );
                        false -> al_cons(true, al_car(Sp1))
                    end
                ), body(xal_t9c_rw_def_body(al_cdr(Sp2), Env, Bctx, RetTy, nil))),
                [true | [al_car(F) | [al_car(al_cdr(F)) | al_cons(ps2, xal_append_fast(sp1b, xal_append_fast(al_car(Sp2), body)))]]]
            )
    end.

%% Resolves trait and constrained generic calls on both sides of a law; its quantified variables stay untyped.
% local
% -spec xal_t9c_resolve_law(any(), list(any())) -> xal_respair().
xal_t9c_resolve_law(F, Ctx) ->
    case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) =:= 5))) of
        true -> al_cons(true, F);
        false ->
            Env = xal_t9c_clear_pat([al_nth(2, F)], #{}),
            xal_let_ok(
                (a__sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_nth(2, F), nil), Ctx)))(l(xal_t9c_rw(al_nth(3, F), Env, Ctx)), r(xal_t9c_rw(al_nth(4, F), Env, Ctx))),
                [true | [al_car(F), al_nth(1, F), al_nth(2, F), al_at(l, 0), al_at(r, 0)]]
            )
    end.

%% Walks the lowered program resolving calls in every def and law, leaving all other forms untouched.
% local
% -spec xal_t9c_resolve_forms(any(), list(any()), list(any())) -> xal_respair().
xal_t9c_resolve_forms(Forms, Ctx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> al_cons(true, xal_rev_append(Acc, Forms));
            false -> Hn = xal_t9c_head(al_car(Forms)),
            case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                true -> xal_let_ok(
                    (d(xal_t9c_resolve_def(al_car(Forms), Ctx)))(),
                    xal_t9c_resolve_forms(al_cdr(Forms), Ctx, al_cons(d, Acc))
                );
                false -> case (Hn =:= "law") of
                    true -> xal_let_ok(
                        (d(xal_t9c_resolve_law(al_car(Forms), Ctx)))(),
                        xal_t9c_resolve_forms(al_cdr(Forms), Ctx, al_cons(d, Acc))
                    );
                    false -> xal_t9c_resolve_forms(al_cdr(Forms), Ctx, al_cons(al_car(Forms), Acc))
                end
            end
        end
    end.

%% Pre-substitution check of one generic body: every trait method call and nested constrained-generic call on a
%% type variable is checked against that variable's declared trait bounds, and parameter shadowing is refused.
% local
% -spec xal_t9c_check_generic(list(any()), list(any())) -> xal_respair().
xal_t9c_check_generic(G, Ctx) ->
    Tvmap = xal_t9c_tvset(al_at(G, 2), #{}),
    Cctx = al_vec([
        al_at(Ctx, 0),
        al_at(Ctx, 1),
        al_at(Ctx, 2),
        al_at(Ctx, 3),
        al_at(Ctx, 4),
        Tvmap,
        check,
        al_at(Ctx, 7),
        al_at(Ctx, 8),
        al_at(Ctx, 9),
        #{},
        nil
    ]),
    Env = xal_t9c_param_env(al_at(G, 4), Tvmap, al_at(Ctx, 7), #{}),
    Sig = al_at(G, 5),
    RetTy = case ((is_list(Sig) andalso Sig =/= []) andalso (al_car(Sig) =:= '->') andalso al_pairp(al_cdr(Sig))) of
        true -> xal_t9c_ty_of(al_car(al_cdr(Sig)), Tvmap, al_at(Ctx, 7));
        false -> nil
    end,
    xal_let_ok(
        (a__sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_at(G, 4), nil), Cctx)))(a__rp(xal_t9c_rw_params(al_at(G, 4), Env, Cctx, nil)), a__rw(xal_t9c_check_generic_raw(G, Tvmap, Cctx)), a__r(xal_t9c_rw_def_body(al_at(G, 6), Env, Cctx, RetTy, nil))),
        al_cons(true, true)
    ).

%% Runs the pre-substitution constraint check over every constrained generic in the program.
% local
% -spec xal_t9c_check_generics(list(any()), list(any())) -> xal_respair().
xal_t9c_check_generics(Gs, Ctx) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> al_cons(true, true);
        false ->
            xal_let_ok(
                (a__r(xal_t9c_check_generic(al_car(Gs), Ctx)))(),
                xal_t9c_check_generics(al_cdr(Gs), Ctx)
            )
    end.

%% Second T9C pass: lowers every impl and parses every constrained generic, in source order.
% local
% -spec xal_t9c_collect_defs(any(), #{string() => any()}, #{string() => boolean()}, #{string() => string()}, #{string() => boolean()}, list(any()), #{string() => any()}, list(any()), #{string() => boolean()}, list(any())) -> xal_respair().
xal_t9c_collect_defs(Forms, Traits, Impls, Owners, Decls, Ilow, Gens, Glist, Mts, Insts) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(true, al_vec([Impls, lists:reverse(Ilow), Gens, lists:reverse(Glist)]));
        false ->
            K = xal_t9c_kind(al_car(Forms)),
            case al_truthy(xal_t9c_param_impl_p(al_car(Forms))) of
                true -> xal_t9c_collect_defs(al_cdr(Forms), Traits, Impls, Owners, Decls, Ilow, Gens, Glist, Mts, Insts);
                false -> case (K =:= impl) of
                    true -> xal_let_ok(
                        (lr(xal_t9c_lower_impl(al_car(Forms), Traits, Impls, Mts, xal_t9c_form_mem_p(al_car(Forms), Insts))))(),
                        xal_t9c_collect_defs(
                            al_cdr(Forms),
                            Traits,
                            al_put(Impls, al_car(lr), true),
                            Owners,
                            Decls,
                            al_cons(al_cdr(lr), Ilow),
                            Gens,
                            Glist,
                            Mts,
                            Insts
                        )
                    );
                    false -> case (K =:= generic) of
                        true -> xal_let_ok(
                            (g(xal_t9c_parse_generic(al_car(Forms), Traits, Decls)))(),
                            begin
                                Low = string:lowercase(al_str(al_at(g, 1))),
                                case maps:is_key(Low, Gens) of
                                    true -> al_cons(nil, ("Trait error: duplicate constrained generic " ++ Low));
                                    false -> case maps:is_key(Low, Owners) of
                                        true -> al_cons(nil, ("Trait error: reserved name: constrained generic " ++ Low ++ " collides with trait method " ++ Low));
                                        false -> xal_t9c_collect_defs(
                                            al_cdr(Forms),
                                            Traits,
                                            Impls,
                                            Owners,
                                            Decls,
                                            Ilow,
                                            al_put(Gens, Low, g),
                                            al_cons(g, Glist),
                                            Mts,
                                            Insts
                                        )
                                    end
                                end
                            end
                        );
                        false -> xal_t9c_collect_defs(al_cdr(Forms), Traits, Impls, Owners, Decls, Ilow, Gens, Glist, Mts, Insts)
                    end
                end
            end
    end.

%% Object-identity membership: the forms the monomorphizer generated, which alone may carry a container
%% impl target.
% local
% -spec xal_t9c_form_mem_p(any(), list(any())) -> boolean().
xal_t9c_form_mem_p(F, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= F) of
            true -> true;
            false -> xal_t9c_form_mem_p(F, al_cdr(Xs))
        end
    end.

%% Expands every constrained generic in order, sharing one 64-instance per-program budget.
% local
% -spec xal_t9c_expand_all(list(any()), #{string() => boolean()}, list(string()), integer(), list(any())) -> xal_respair().
xal_t9c_expand_all(Gs, Impls, Cands, Budget, Acc) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (r(xal_t9c_expand_generic(al_car(Gs), Impls, Cands, Budget)))(),
                xal_t9c_expand_all(al_cdr(Gs), Impls, Cands, al_cdr(r), al_cons(al_car(r), Acc))
            )
    end.

%% Rebuilds the program: traits disappear, each impl becomes its lowered defuns and each constrained generic
%% becomes its instances in place, and every other form is carried through unchanged.
% local
% -spec xal_t9c_rebuild(any(), list(any()), list(any()), list(any())) -> any().
xal_t9c_rebuild(Forms, Ilow, Ginst, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            K = xal_t9c_kind(al_car(Forms)),
            case (K =:= trait) of
                true -> xal_t9c_rebuild(al_cdr(Forms), Ilow, Ginst, Acc);
                false -> case al_truthy(xal_t9c_param_impl_p(al_car(Forms))) of
                    true -> xal_t9c_rebuild(al_cdr(Forms), Ilow, Ginst, Acc);
                    false -> case (K =:= impl) of
                        true -> xal_t9c_rebuild(al_cdr(Forms), al_cdr(Ilow), Ginst, xal_rev_append(al_car(Ilow), Acc));
                        false -> case (K =:= generic) of
                            true -> xal_t9c_rebuild(al_cdr(Forms), Ilow, al_cdr(Ginst), xal_rev_append(al_car(Ginst), Acc));
                            false -> xal_t9c_rebuild(al_cdr(Forms), Ilow, Ginst, al_cons(al_car(Forms), Acc))
                        end
                    end
                end
            end
    end.

%% Drives the whole lowering once a trait construct is present in the program.
% local
% -spec xal_t9c_run(any()) -> xal_respair().
xal_t9c_run(Forms0) ->
    xal_let_ok(
        (decls(xal_t9c_decl_names(Forms0, #{})))(),
        xal_let_ok(
            (tr(xal_t9c_collect_traits(Forms0, #{}, #{}, decls)))(),
            begin
                Traits = al_car(tr),
                Owners = al_cdr(tr),
                xal_let_ok(
                    (a__sup(xal_t9c_check_supers(maps:keys(Traits), Traits)))(),
                    begin
                        Mr0 = xal_t9c_mts(Forms0),
                        Mts0 = al_car(Mr0),
                        Pairs0 = xal_t9c_impl_pairs(Forms0, Mts0, nil),
                        xal_let_ok(
                            (pimpls(xal_t9c_collect_param_impls(Forms0, Traits, nil)))(),
                            xal_let_ok(
                                (a__vp(xal_t9c_validate_pimpls(pimpls, pimpls, xal_t9c_concrete_ctys(Forms0, Mts0, nil), Traits)))(),
                                xal_let_ok(
                                    (work(
                                        case (pimpls =:= nil orelse pimpls =:= []) of
                                            true -> [true];
                                            false -> xal_t9c_sort_demands(xal_t9c_demand_types(Forms0, Mts0, nil), 0, nil)
                                        end
                                    ))(),
                                    xal_let_ok(
                                        (insts(
                                            case (pimpls =:= nil orelse pimpls =:= []) of
                                                true -> [true];
                                                false -> xal_t9c_gen_param_impls(work, pimpls, xal_t9c_seed_impls(Pairs0, #{}), Mts0, 0, nil)
                                            end
                                        ))(),
                                        begin
                                            Forms = case (insts =:= nil orelse insts =:= []) of
                                                true -> Forms0;
                                                false -> xal_append_fast(Forms0, insts)
                                            end,
                                            Pairs = xal_append_fast(Pairs0, xal_t9c_inst_pairs(insts, Mts0, nil)),
                                            xal_let_ok(
                                                (a__si(xal_t9c_check_super_impls(Pairs, Pairs, Traits)))(),
                                                begin
                                                    Mr = xal_t9c_mts(Forms),
                                                    Mts = al_car(Mr),
                                                    Cands = xal_append_fast(["i64", "bool", "str"], al_cdr(Mr)),
                                                    Sops = xal_t9c_sops(Forms, Mts, #{}),
                                                    xal_let_ok(
                                                        (cr(xal_t9c_collect_defs(Forms, Traits, #{}, Owners, decls, nil, #{}, nil, Mts, insts)))(),
                                                        xal_let_ok(
                                                            (ginst(xal_t9c_expand_all(al_at(cr, 3), al_at(cr, 0), Cands, 64, nil)))(),
                                                            begin
                                                                Tsigs = xat9_signatures(Forms, #{}),
                                                                Aerr = xat9_alias_error(Tsigs),
                                                                case al_truthy(Aerr) of
                                                                    true -> al_cons(nil, Aerr);
                                                                    false ->
                                                                        Out = xal_t9c_rebuild(Forms, al_at(cr, 1), ginst, nil),
                                                                        Psigs = xal_t9c_psigs(Forms, Mts, #{}),
                                                                        CanFoldFn = (not (maps:is_key("functionp", decls) orelse
                                                                maps:is_key("functionp", Owners) orelse
                                                                maps:is_key("functionp", al_at(cr, 2)) orelse
                                                                maps:is_key("functionp", Psigs) orelse
                                                                maps:is_key(functionp, Tsigs) orelse
                                                                al_truthy(xal_t9c_macro_or_progn_defines_p(Forms, "functionp")))),
                                                                        Ctx = al_vec([
                                                                            Owners,
                                                                            Traits,
                                                                            al_at(cr, 0),
                                                                            al_at(cr, 2),
                                                                            xal_t9c_defret_sops(maps:keys(Sops), Sops, xal_t9c_defret(Out, Mts, #{})),
                                                                            #{},
                                                                            rw,
                                                                            Mts,
                                                                            Psigs,
                                                                            Tsigs,
                                                                            #{},
                                                                            CanFoldFn
                                                                        ]),
                                                                        xal_let_ok(
                                                                            (a__c(xal_t9c_check_generics(al_at(cr, 3), Ctx)))(),
                                                                            xal_t9c_resolve_forms(Out, Ctx, nil)
                                                                        )
                                                                end
                                                            end
                                                        )
                                                    )
                                                end
                                            )
                                        end
                                    )
                                )
                            )
                        )
                    end
                )
            end
        )
    ).

%% True when the program declares a module, where thread pre-expansion must not run before flattening.
% local
% -spec xal_t9c_has_module_p(any()) -> boolean().
xal_t9c_has_module_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (xal_t9c_head(al_car(Forms)) =:= "module") of
            true -> true;
            false -> xal_t9c_has_module_p(al_cdr(Forms))
        end
    end.

%% Wave-T9C pipeline entry point: guards the reserved `__xat_` namespace, rejects any unflattened module form
%% still carrying trait constructs, and monomorphizes traits, impls and constrained generics (module-scoped ones
%% included, through the flattener) into ordinary concrete defuns.
% -spec xal_t9c_desugar(any()) -> xal_respair().
xal_t9c_desugar(Forms) ->
    Hit = xal_t9c_reserved_hit([Forms]),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(nil, ("Trait error: symbol " ++ Hit ++ " uses the reserved __xat_ namespace"));
        false ->
            xal_let_ok(
                (a__m(xal_t9c_check_modules(Forms, nil)))(),
                case (not al_truthy(xal_t9c_any_p(Forms))) of
                    true -> al_cons(true, Forms);
                    false -> case al_truthy(xal_t9c_has_module_p(Forms)) of
                        true -> xal_t9c_run(Forms);
                        false -> xal_let_ok((xforms(xal_expand_thread_forms(Forms)))(), xal_t9c_run(xforms))
                    end
                end
            )
    end.

%% Locates a trusted Lean 4 binary (explicit path, user-owned ~/.local|~/.elan dirs, PATH, or system bin).
%% Fails closed (returns nil) when an explicit path is provided and does not exist or is not executable.
% !caps: (!fs-ro !exec !try)
xal_resolve_lean(Explicit) ->
    case (not (Explicit =:= nil orelse Explicit =:= [])) of
        true ->
            case al_truthy(xal_executable_p(Explicit)) of
                true -> Explicit;
                false -> nil
            end;
        false ->
            ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac",
            Ex = sys_exec(["/bin/sh", "-c", ShCmd], ""),
            Found = case (al_nth(0, Ex) =:= 0) of
                true -> xal_trim_right(al_nth(1, Ex));
                false -> ""
            end,
            case ((al_len(Found) > 0) andalso al_truthy(xal_executable_p(Found))) of
                true -> Found;
                false -> case al_truthy(xal_executable_p("/usr/local/bin/lean")) of
                    true -> "/usr/local/bin/lean";
                    false -> case al_truthy(xal_executable_p("/usr/bin/lean")) of
                        true -> "/usr/bin/lean";
                        false -> nil
                    end
                end
            end
    end.

%% Skip a nested Lean block comment, returning -1 if its closing delimiter is missing.
% local
% -spec xal_st_lean_comment_end(string(), integer(), integer(), integer()) -> integer().
xal_st_lean_comment_end(Src, I, N, Depth) ->
    case (Depth =:= 0) of
        true -> I;
        false -> case (I >= N) of
            true -> -1;
            false -> case al_truthy(string_eq_at(Src, I, "/-")) of
                true -> xal_st_lean_comment_end(Src, al_wrap((I + 2)), N, al_wrap((Depth + 1)));
                false -> case al_truthy(string_eq_at(Src, I, "-/")) of
                    true -> xal_st_lean_comment_end(Src, al_wrap((I + 2)), N, al_wrap((Depth - 1)));
                    false -> xal_st_lean_comment_end(Src, al_wrap((I + 1)), N, Depth)
                end
            end
        end
    end.

%% Skip a Lean string literal, honoring escapes; -1 when it is unterminated. A `{` rejects it too: any
%% interpolatedStr syntax (s!, f!, or Macro.trace[...] with no bang) lexes `{...}` as code this scanner cannot see.
% local
% -spec xal_st_lean_str_end(string(), integer(), integer()) -> integer().
xal_st_lean_str_end(Src, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(Src, I) =:= 34) of
            true -> al_wrap((I + 1));
            false -> case (al_at(Src, I) =:= 92) of
                true -> xal_st_lean_str_end(Src, al_wrap((I + 2)), N);
                false -> case (al_at(Src, I) =:= 123) of
                    true -> -1;
                    false -> xal_st_lean_str_end(Src, al_wrap((I + 1)), N)
                end
            end
        end
    end.

%% True when k hexadecimal digits start at i, as Lean's \x (2) and \u (4) character escapes require.
% local
% -spec xal_st_lean_hex_run_p(string(), integer(), integer(), integer()) -> boolean().
xal_st_lean_hex_run_p(Src, I, K, N) ->
    case (K =:= 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (I < N) of
                true ->
                    case al_truthy(begin
                        B = al_at(Src, I),
                        case xal_st_digit_p(B) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (((B >= 97) andalso (B =< 102)) orelse ((B >= 65) andalso (B =< 70)))
                        end
                    end) of
                        true ->
                            xal_st_lean_hex_run_p(Src, al_wrap((I + 1)), al_wrap((K - 1)), N);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% End of a character literal whose body starts at i, matching Lean's charLitFnAux: one non-quote scalar or one
%% escape (\\ \" \' \r \n \t, \x with 2 hex digits, \u with 4), then the closing quote; -1 for anything Lean rejects.
% local
% -spec xal_st_lean_char_end(string(), integer(), integer()) -> integer().
xal_st_lean_char_end(Src, I, N) ->
    case (I >= N) of
        true -> -1;
        false ->
            B = al_at(Src, I),
            E = case (al_wrap((I + 1)) < N) of
                true -> al_at(Src, al_wrap((I + 1)));
                false -> -1
            end,
            Body = case (B =:= 39) of
                true -> -1;
                false -> case (not (B =:= 92)) of
                    true -> al_cdr(xal_st_lean_scalar(Src, I, N));
                    false -> case ((E =:= 92) orelse
                        (E =:= 34) orelse
                        (E =:= 39) orelse
                        (E =:= 114) orelse
                        (E =:= 110) orelse
                        (E =:= 116)) of
                        true -> al_wrap((I + 2));
                        false -> case ((E =:= 120) andalso al_truthy(xal_st_lean_hex_run_p(Src, al_wrap((I + 2)), 2, N))) of
                            true -> al_wrap((I + 4));
                            false -> case ((E =:= 117) andalso al_truthy(xal_st_lean_hex_run_p(Src, al_wrap((I + 2)), 4, N))) of
                                true -> al_wrap((I + 6));
                                false -> -1
                            end
                        end
                    end
                end
            end,
            case ((Body >= 0) andalso (Body < N) andalso (al_at(Src, Body) =:= 39)) of
                true -> al_wrap((Body + 1));
                false -> -1
            end
    end.

%% Find the opening quote of a raw string after its optional hashes, or the first non-hash byte.
% local
% -spec xal_st_lean_raw_start(string(), integer(), integer()) -> integer().
xal_st_lean_raw_start(Src, I, N) ->
    case ((I < N) andalso (al_at(Src, I) =:= 35)) of
        true -> xal_st_lean_raw_start(Src, al_wrap((I + 1)), N);
        false -> I
    end.

%% Decode a scalar for Lean identifier boundaries. The emitted prelude is UTF-8.
% local
% -spec xal_st_lean_scalar(string(), integer(), integer()) -> {integer(), integer()}.
xal_st_lean_scalar(Src, I, N) ->
    B = al_at(Src, I),
    Width = case (B < 128) of
        true -> 1;
        false -> case (B < 224) of
            true -> 2;
            false -> case (B < 240) of
                true -> 3;
                false -> 4
            end
        end
    end,
    End = al_wrap((I + Width)),
    case (End > N) of
        true -> al_cons(B, al_wrap((I + 1)));
        false -> case (Width =:= 1) of
            true -> al_cons(B, End);
            false -> xal_st_lean_scalar_rest(
                Src,
                al_wrap((I + 1)),
                End,
                (B band al_wrap((al_wrap((1 bsl (al_wrap((7 - Width)) band 63))) - 1)))
            )
        end
    end.

%% Accumulate the remaining six-bit UTF-8 continuation payloads.
% local
% -spec xal_st_lean_scalar_rest(string(), integer(), integer(), integer()) -> {integer(), integer()}.
xal_st_lean_scalar_rest(Src, I, End, Cp) ->
    case (I >= End) of
        true -> al_cons(Cp, End);
        false ->
            xal_st_lean_scalar_rest(
                Src,
                al_wrap((I + 1)),
                End,
                al_wrap((al_wrap((Cp bsl 6)) + (al_at(Src, I) band 63)))
            )
    end.

%% Match Lean's Unicode letter-like identifier ranges (Init.Meta.Defs.isLetterLike).
% local
% -spec xal_st_lean_letterlike_p(integer()) -> boolean().
xal_st_lean_letterlike_p(Cp) ->
    (((Cp >= 945) andalso (Cp =< 969) andalso (not (Cp =:= 955))) orelse
        ((Cp >= 913) andalso (Cp =< 937) andalso (not ((Cp =:= 928) orelse (Cp =:= 931)))) orelse
        ((Cp >= 970) andalso (Cp =< 1019)) orelse
        ((Cp >= 7936) andalso (Cp =< 8190)) orelse
        ((Cp >= 8448) andalso (Cp =< 8527)) orelse
        ((Cp >= 119964) andalso (Cp =< 120223)) orelse
        ((Cp >= 192) andalso (Cp =< 255) andalso (not ((Cp =:= 215) orelse (Cp =:= 247)))) orelse
        ((Cp >= 256) andalso (Cp =< 383))).

%% Include Unicode subscript letters and numbers after the first identifier character.
% local
% -spec xal_st_lean_unicode_rest_p(integer()) -> boolean().
xal_st_lean_unicode_rest_p(Cp) ->
    case xal_st_lean_letterlike_p(Cp) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((Cp >= 8320) andalso (Cp =< 8329)) orelse
                ((Cp >= 8336) andalso (Cp =< 8348)) orelse
                ((Cp >= 7522) andalso (Cp =< 7530)) orelse
                (Cp =:= 11388))
    end.

%% A Lean name component may start with a letter or underscore, but not with a numeral.
% local
% -spec xal_st_lean_id_first_p(integer()) -> boolean().
xal_st_lean_id_first_p(Cp) ->
    case case al_truthy(xal_is_ident_char(Cp)) of
        true ->
            (not al_truthy(xal_st_digit_p(Cp)));
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xal_st_lean_letterlike_p(Cp)
    end.

%% Follow a dot only when it starts another valid name component, not a numeric projection.
% local
% -spec xal_st_lean_qualified_end(string(), integer(), integer()) -> integer().
xal_st_lean_qualified_end(Src, I, N) ->
    case ((I < N) andalso (al_at(Src, I) =:= 46)) of
        true ->
            Start = al_wrap((I + 1)),
            Ed = xal_st_lean_name_end(Src, Start, N),
            case (Ed =:= Start) of
                true -> I;
                false -> Ed
            end;
        false -> I
    end.

%% Consume a name component and any qualified tail. An escaped component ends exactly at its closing ».
% local
% -spec xal_st_lean_name_end(string(), integer(), integer()) -> integer().
xal_st_lean_name_end(Src, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            C = al_at(Src, I),
            case (C < 128) of
                true ->
                    case al_truthy(xal_st_lean_id_first_p(C)) of
                        true -> xal_st_lean_word_end(Src, al_wrap((I + 1)), N);
                        false -> I
                    end;
                false ->
                    Scalar = xal_st_lean_scalar(Src, I, N),
                    Cp = al_car(Scalar),
                    Next = al_cdr(Scalar),
                    case (Cp =:= 171) of
                        true -> Ed = string_find(Src, "»", Next),
                        case (Ed < 0) of
                            true -> -1;
                            false -> xal_st_lean_qualified_end(Src, al_wrap((Ed + 2)), N)
                        end;
                        false -> case al_truthy(xal_st_lean_id_first_p(Cp)) of
                            true -> xal_st_lean_word_end(Src, Next, N);
                            false -> I
                        end
                    end
            end
    end.

%% Advance through the continuation characters of an unescaped name component.
% local
% -spec xal_st_lean_word_end(string(), integer(), integer()) -> integer().
xal_st_lean_word_end(Src, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            C = al_at(Src, I),
            case (al_truthy(xal_is_ident_char(C)) orelse (C =:= 39) orelse (C =:= 33) orelse (C =:= 63)) of
                true -> xal_st_lean_word_end(Src, al_wrap((I + 1)), N);
                false -> case (C >= 128) of
                    true -> Scalar = xal_st_lean_scalar(Src, I, N),
                    case al_truthy(xal_st_lean_unicode_rest_p(al_car(Scalar))) of
                        true -> xal_st_lean_word_end(Src, al_cdr(Scalar), N);
                        false -> I
                    end;
                    false -> xal_st_lean_qualified_end(Src, I, N)
                end
            end
    end.

%% Match Lean 4.36.0's exact Char.isWhitespace set (`\t`, `\n`, `\r`, `' '`), excluding `\v` (11) and `\f` (12).
% local
% -spec xal_st_lean_ws_p(integer()) -> boolean().
xal_st_lean_ws_p(C) ->
    ((C =:= 32) orelse (C =:= 9) orelse (C =:= 10) orelse (C =:= 13)).

%% Skip whitespace and comments between tokens; return -1 for an unclosed block comment. Like Lean's `whitespace`,
%% a block comment consumes the character after `/-` before it nests (`/-/- -/` is one level), and the doc openers
%% `/--` and `/-!` start their body at the same offset.
% local
% -spec xal_st_lean_trivia_end(string(), integer(), integer()) -> integer().
xal_st_lean_trivia_end(Src, I, N) ->
    case ((I < 0) orelse (I >= N)) of
        true -> I;
        false -> case al_truthy(string_eq_at(Src, I, "--")) of
            true -> Nl = bytes_find_byte(Src, al_wrap((I + 2)), 10),
            case (Nl < 0) of
                true -> N;
                false -> xal_st_lean_trivia_end(Src, al_wrap((Nl + 1)), N)
            end;
            false -> case al_truthy(string_eq_at(Src, I, "/-")) of
                true -> case (al_wrap((I + 2)) >= N) of
                    true -> -1;
                    false -> xal_st_lean_trivia_end(Src, xal_st_lean_comment_end(Src, al_wrap((I + 3)), N, 1), N)
                end;
                false -> case al_truthy(xal_st_lean_ws_p(al_at(Src, I))) of
                    true -> xal_st_lean_trivia_end(Src, al_wrap((I + 1)), N);
                    false -> I
                end
            end
        end
    end.

%% A bang-suffixed name followed by a string can introduce interpolation even with intervening trivia.
% local
% -spec xal_st_lean_bang_string_p(string(), integer(), integer()) -> boolean().
xal_st_lean_bang_string_p(Src, Ed, N) ->
    case (al_at(Src, al_wrap((Ed - 1))) =:= 33) of
        true ->
            begin
                J = xal_st_lean_trivia_end(Src, Ed, N),
                ((J < 0) orelse ((J < N) andalso (al_at(Src, J) =:= 34)))
            end;
        false -> nil
    end.

%% True when the name token `[i, ed)` is exactly `trace` and the next token past trivia opens a string (`"` or a raw
%% `r#*"`): the Init `trace "msg"` tactic prints msg verbatim, so it can forge a `'T' does not depend on any axioms`
%% line (opus1-rev-r33 MED-1), while a bare `trace` variable or field (`trace.length`) stays legal.
% local
% -spec xal_st_lean_trace_string_p(string(), integer(), integer(), integer()) -> boolean().
xal_st_lean_trace_string_p(Src, I, Ed, N) ->
    case (al_wrap((Ed - I)) =:= 5) of
        true ->
            case al_truthy(string_eq_at(Src, I, "trace")) of
                true ->
                    begin
                        J = xal_st_lean_trivia_end(Src, Ed, N),
                        case (J < 0) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (J < N) of
                                    true ->
                                        case (al_at(Src, J) =:= 34) of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                case (al_at(Src, J) =:= 114) of
                                                    true ->
                                                        begin
                                                            Q = xal_st_lean_raw_start(Src, al_wrap((J + 1)), N),
                                                            ((Q < N) andalso (al_at(Src, Q) =:= 34))
                                                        end;
                                                    false -> nil
                                                end
                                        end;
                                    false -> nil
                                end
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when the name token `[i, ed)` is exactly `simpa` and the next token past trivia is `?`: Init's `"simpa" "?"?`
%% syntax makes `simpa ? using h` the `simpa?` suggestion printer written with a space (opus1-rev-r35 MED-1).
% local
% -spec xal_st_lean_simpa_query_p(string(), integer(), integer(), integer()) -> boolean().
xal_st_lean_simpa_query_p(Src, I, Ed, N) ->
    case (al_wrap((Ed - I)) =:= 5) of
        true ->
            case al_truthy(string_eq_at(Src, I, "simpa")) of
                true ->
                    begin
                        J = xal_st_lean_trivia_end(Src, Ed, N),
                        ((J < 0) orelse ((J < N) andalso (al_at(Src, J) =:= 63)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Count the dots of a `.`, `..` or `...` token starting at i.
% local
% -spec xal_st_lean_dot_run(string(), integer(), integer(), integer()) -> integer().
xal_st_lean_dot_run(Src, I, N, K) ->
    case ((I < N) andalso (al_at(Src, I) =:= 46)) of
        true -> xal_st_lean_dot_run(Src, al_wrap((I + 1)), N, al_wrap((K + 1)));
        false -> K
    end.

%% Skip the decimal digits of a projection index such as the 1 in p.1.
% local
% -spec xal_st_lean_digits_end(string(), integer(), integer()) -> integer().
xal_st_lean_digits_end(Src, I, N) ->
    case ((I < N) andalso al_truthy(xal_st_digit_p(al_at(Src, I)))) of
        true -> xal_st_lean_digits_end(Src, al_wrap((I + 1)), N);
        false -> I
    end.

%% True at the start of the source or right after Lean whitespace, where Lean starts a token exactly where this scanner does.
% local
% -spec xal_st_lean_gap_p(string(), integer()) -> boolean().
xal_st_lean_gap_p(Src, I) ->
    case (I =:= 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xal_st_lean_ws_p(al_at(Src, al_wrap((I - 1))))
    end.

%% True right after a pure grouping or separator delimiter (`(`, `[`, `{`, `,`, `;`) that starts identifiers like `(t' = t)`.
% local
% -spec xal_st_lean_open_delim_p(string(), integer()) -> boolean().
xal_st_lean_open_delim_p(Src, I) ->
    case (I > 0) of
        true ->
            begin
                C = al_at(Src, al_wrap((I - 1))),
                ((C =:= 40) orelse (C =:= 91) orelse (C =:= 123) orelse (C =:= 44) orelse (C =:= 59))
            end;
        false -> nil
    end.

%% True when a scanned word slice `[q, ed)` contains a single quote `'`.
% local
% -spec xal_st_lean_word_has_prime_p(string(), integer(), integer()) -> boolean().
xal_st_lean_word_has_prime_p(Src, Q, Ed) ->
    case (Q < Ed) of
        true ->
            case (al_at(Src, Q) =:= 39) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_st_lean_word_has_prime_p(Src, al_wrap((Q + 1)), Ed)
            end;
        false -> nil
    end.

%% True when any `'` inside `[q, ed)` opens a valid Lean character literal (e.g. `(g'"'`).
% local
% -spec xal_st_lean_word_prime_char_p(string(), integer(), integer(), integer()) -> boolean().
xal_st_lean_word_prime_char_p(Src, Q, Ed, N) ->
    case (Q < Ed) of
        true ->
            case ((al_at(Src, Q) =:= 39) andalso (xal_st_lean_char_end(Src, al_wrap((Q + 1)), N) >= 0)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_st_lean_word_prime_char_p(Src, al_wrap((Q + 1)), Ed, N)
            end;
        false -> nil
    end.

%% True when a scanned word ends in `r` immediately before `#*"`, which could glue a raw string onto a preceding token.
% local
% -spec xal_st_lean_word_raw_tail_p(string(), integer(), integer()) -> boolean().
xal_st_lean_word_raw_tail_p(Src, Ed, N) ->
    case (Ed > 0) of
        true ->
            case (al_at(Src, al_wrap((Ed - 1))) =:= 114) of
                true ->
                    begin
                        Raw = xal_st_lean_raw_start(Src, Ed, N),
                        ((Raw < N) andalso (al_at(Src, Raw) =:= 34))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when a single Lean name component `[i, ed)` (unescaped or inside `«...»`) names a forbidden Init unsafe
%% axiom/cast, compiler-trust primitive, decide-config field, debug/warning option, csimp/extern attribute, the
%% import-time IO attribute `init`/`builtin_init` (rev-3 R41 HIGH-3), the `prelude` header or `Lake` package, a
%% `dbg*`/`panic*`/`assert!`/`unreachable!`/`debug_assert!` printer, the goal/proof printers `trace_state`,
%% `show_term`, `show_term_elab` and `by?` (opus1-rev-r33 MED-1), the `?` suggestion printers of Lean 4.36.0's Init,
%% Std and builtin syntax (`recall?`, the `simp?`/`dsimp?`/`simp_all?`/`simpa?` families, `exact?`, `apply?`, `rw?`,
%% `try?`, `grind?`, `lia?`, `mvcgen?`, `invariants?`, `finish?`, `cases?`, `rcases?`, `rintro?`, `termination_by?`,
%% `register_try?_tactic`) and the grind-mode state printers `show_state`, `show_asserted`, `show_true`, `show_false`,
%% `show_eqcs`, `show_cases`, `show_local_thms` and `show_goals`, all of which print with zero warnings
%% (opus1-rev-r35 MED-1), the elaboration-time host file read
%% `include_str`, a `Macro`/`Syntax` builder (rev-1 R60 CRIT-1/CRIT-3), or the metaprogramming hierarchies
%% `Lean`, `LeanExport`, `LeanIR`, `Leanc` and `LeanChecker`: one `import Lean` plus `@[tactic ...]` is enough
%% to add an axiom from inside a tactic and close `(1 : Nat) = 2` with `by rfl` (opus1-rev-r29 HIGH-1).
% local
% -spec xal_st_lean_bad_ident_p(string(), integer(), integer()) -> boolean().
xal_st_lean_bad_ident_p(Src, I, Ed) ->
    W = al_wrap((Ed - I)),
    case case (W =:= 3) of
        true ->
            case string_eq_at(Src, I, "by?") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    string_eq_at(Src, I, "rw?")
            end;
        false -> nil
    end of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case case (W =:= 4) of
                true ->
                    case string_eq_at(Src, I, "init") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case string_eq_at(Src, I, "Lake") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case string_eq_at(Src, I, "Lean") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case string_eq_at(Src, I, "try?") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    string_eq_at(Src, I, "lia?")
                                            end
                                    end
                            end
                    end;
                false -> nil
            end of
                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                _ ->
                    case case (W =:= 5) of
                        true ->
                            case string_eq_at(Src, I, "csimp") of
                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                _ ->
                                    case string_eq_at(Src, I, "debug") of
                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                        _ ->
                                            case string_eq_at(Src, I, "lcAny") of
                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                _ ->
                                                    case string_eq_at(Src, I, "lcInv") of
                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                        _ ->
                                                            case string_eq_at(Src, I, "panic") of
                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                _ ->
                                                                    case string_eq_at(Src, I, "Macro") of
                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                        _ ->
                                                                            case string_eq_at(Src, I, "mkStr") of
                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                _ ->
                                                                                    case string_eq_at(Src, I, "Leanc") of
                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                        _ ->
                                                                                            case string_eq_at(Src, I, "simp?") of
                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                _ ->
                                                                                                    string_eq_at(Src, I, "lia!?")
                                                                                            end
                                                                                    end
                                                                            end
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end;
                        false -> nil
                    end of
                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                        _ ->
                            case case (W =:= 6) of
                                true ->
                                    case string_eq_at(Src, I, "config") of
                                        AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                        _ ->
                                            case string_eq_at(Src, I, "extern") of
                                                AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                _ ->
                                                    case string_eq_at(Src, I, "lcCast") of
                                                        AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                        _ ->
                                                            case string_eq_at(Src, I, "lcVoid") of
                                                                AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                _ ->
                                                                    case string_eq_at(Src, I, "native") of
                                                                        AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                        _ ->
                                                                            case string_eq_at(Src, I, "assert") of
                                                                                AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                _ ->
                                                                                    case string_eq_at(Src, I, "MacroM") of
                                                                                        AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                        _ ->
                                                                                            case string_eq_at(Src, I, "Syntax") of
                                                                                                AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                _ ->
                                                                                                    case string_eq_at(Src, I, "panic!") of
                                                                                                        AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "LeanIR") of
                                                                                                                AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "simp?!") of
                                                                                                                        AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                        _ ->
                                                                                                                            case string_eq_at(Src, I, "dsimp?") of
                                                                                                                                AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                _ ->
                                                                                                                                    case string_eq_at(Src, I, "simpa?") of
                                                                                                                                        AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                        _ ->
                                                                                                                                            case string_eq_at(Src, I, "exact?") of
                                                                                                                                                AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                _ ->
                                                                                                                                                    case string_eq_at(Src, I, "apply?") of
                                                                                                                                                        AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                        _ ->
                                                                                                                                                            case string_eq_at(Src, I, "grind?") of
                                                                                                                                                                AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                _ ->
                                                                                                                                                                    string_eq_at(Src, I, "cases?")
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
                                    end;
                                false -> nil
                            end of
                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                _ ->
                                    case case (W =:= 7) of
                                        true ->
                                            case string_eq_at(Src, I, "lcProof") of
                                                AlOr_35 when AlOr_35 =/= nil, AlOr_35 =/= false -> AlOr_35;
                                                _ ->
                                                    case string_eq_at(Src, I, "sorryAx") of
                                                        AlOr_36 when AlOr_36 =/= nil, AlOr_36 =/= false -> AlOr_36;
                                                        _ ->
                                                            case string_eq_at(Src, I, "prelude") of
                                                                AlOr_37 when AlOr_37 =/= nil, AlOr_37 =/= false -> AlOr_37;
                                                                _ ->
                                                                    case string_eq_at(Src, I, "mkIdent") of
                                                                        AlOr_38 when AlOr_38 =/= nil, AlOr_38 =/= false -> AlOr_38;
                                                                        _ ->
                                                                            case string_eq_at(Src, I, "TSyntax") of
                                                                                AlOr_39 when AlOr_39 =/= nil, AlOr_39 =/= false -> AlOr_39;
                                                                                _ ->
                                                                                    case string_eq_at(Src, I, "assert!") of
                                                                                        AlOr_40 when AlOr_40 =/= nil, AlOr_40 =/= false -> AlOr_40;
                                                                                        _ ->
                                                                                            case string_eq_at(Src, I, "recall?") of
                                                                                                AlOr_41 when AlOr_41 =/= nil, AlOr_41 =/= false -> AlOr_41;
                                                                                                _ ->
                                                                                                    case string_eq_at(Src, I, "dsimp?!") of
                                                                                                        AlOr_42 when AlOr_42 =/= nil, AlOr_42 =/= false -> AlOr_42;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "simpa?!") of
                                                                                                                AlOr_43 when AlOr_43 =/= nil, AlOr_43 =/= false -> AlOr_43;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "grind!?") of
                                                                                                                        AlOr_44 when AlOr_44 =/= nil, AlOr_44 =/= false -> AlOr_44;
                                                                                                                        _ ->
                                                                                                                            case string_eq_at(Src, I, "mvcgen?") of
                                                                                                                                AlOr_45 when AlOr_45 =/= nil, AlOr_45 =/= false -> AlOr_45;
                                                                                                                                _ ->
                                                                                                                                    case string_eq_at(Src, I, "finish?") of
                                                                                                                                        AlOr_46 when AlOr_46 =/= nil, AlOr_46 =/= false -> AlOr_46;
                                                                                                                                        _ ->
                                                                                                                                            case string_eq_at(Src, I, "rcases?") of
                                                                                                                                                AlOr_47 when AlOr_47 =/= nil, AlOr_47 =/= false -> AlOr_47;
                                                                                                                                                _ ->
                                                                                                                                                    string_eq_at(Src, I, "rintro?")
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
                                            end;
                                        false -> nil
                                    end of
                                        AlOr_48 when AlOr_48 =/= nil, AlOr_48 =/= false -> AlOr_48;
                                        _ ->
                                            case case (W =:= 8) of
                                                true ->
                                                    case string_eq_at(Src, I, "lcErased") of
                                                        AlOr_49 when AlOr_49 =/= nil, AlOr_49 =/= false -> AlOr_49;
                                                        _ ->
                                                            case string_eq_at(Src, I, "unsafeIO") of
                                                                AlOr_50 when AlOr_50 =/= nil, AlOr_50 =/= false -> AlOr_50;
                                                                _ ->
                                                                    case string_eq_at(Src, I, "dbgTrace") of
                                                                        AlOr_51 when AlOr_51 =/= nil, AlOr_51 =/= false -> AlOr_51;
                                                                        _ ->
                                                                            case string_eq_at(Src, I, "dbgSleep") of
                                                                                AlOr_52 when AlOr_52 =/= nil, AlOr_52 =/= false -> AlOr_52;
                                                                                _ ->
                                                                                    string_eq_at(Src, I, "mkSimple")
                                                                            end
                                                                    end
                                                            end
                                                    end;
                                                false -> nil
                                            end of
                                                AlOr_53 when AlOr_53 =/= nil, AlOr_53 =/= false -> AlOr_53;
                                                _ ->
                                                    case case (W =:= 9) of
                                                        true ->
                                                            case string_eq_at(Src, I, "byAsSorry") of
                                                                AlOr_54 when AlOr_54 =/= nil, AlOr_54 =/= false -> AlOr_54;
                                                                _ ->
                                                                    case string_eq_at(Src, I, "reduceNat") of
                                                                        AlOr_55 when AlOr_55 =/= nil, AlOr_55 =/= false -> AlOr_55;
                                                                        _ ->
                                                                            case string_eq_at(Src, I, "unsafeEIO") of
                                                                                AlOr_56 when AlOr_56 =/= nil, AlOr_56 =/= false -> AlOr_56;
                                                                                _ ->
                                                                                    case string_eq_at(Src, I, "dbg_trace") of
                                                                                        AlOr_57 when AlOr_57 =/= nil, AlOr_57 =/= false -> AlOr_57;
                                                                                        _ ->
                                                                                            case string_eq_at(Src, I, "panicCore") of
                                                                                                AlOr_58 when AlOr_58 =/= nil, AlOr_58 =/= false -> AlOr_58;
                                                                                                _ ->
                                                                                                    case string_eq_at(Src, I, "show_term") of
                                                                                                        AlOr_59 when AlOr_59 =/= nil, AlOr_59 =/= false -> AlOr_59;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "simp_all?") of
                                                                                                                AlOr_60 when AlOr_60 =/= nil, AlOr_60 =/= false -> AlOr_60;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "show_true") of
                                                                                                                        AlOr_61 when AlOr_61 =/= nil, AlOr_61 =/= false -> AlOr_61;
                                                                                                                        _ ->
                                                                                                                            string_eq_at(Src, I, "show_eqcs")
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
                                                                            end
                                                                    end
                                                            end;
                                                        false -> nil
                                                    end of
                                                        AlOr_62 when AlOr_62 =/= nil, AlOr_62 =/= false -> AlOr_62;
                                                        _ ->
                                                            case case (W =:= 10) of
                                                                true ->
                                                                    case string_eq_at(Src, I, "reduceBool") of
                                                                        AlOr_63 when AlOr_63 =/= nil, AlOr_63 =/= false -> AlOr_63;
                                                                        _ ->
                                                                            case string_eq_at(Src, I, "unsafeCast") of
                                                                                AlOr_64 when AlOr_64 =/= nil, AlOr_64 =/= false -> AlOr_64;
                                                                                _ ->
                                                                                    case string_eq_at(Src, I, "LeanExport") of
                                                                                        AlOr_65 when AlOr_65 =/= nil, AlOr_65 =/= false -> AlOr_65;
                                                                                        _ ->
                                                                                            case string_eq_at(Src, I, "simp_all?!") of
                                                                                                AlOr_66 when AlOr_66 =/= nil, AlOr_66 =/= false -> AlOr_66;
                                                                                                _ ->
                                                                                                    case string_eq_at(Src, I, "show_state") of
                                                                                                        AlOr_67 when AlOr_67 =/= nil, AlOr_67 =/= false -> AlOr_67;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "show_false") of
                                                                                                                AlOr_68 when AlOr_68 =/= nil, AlOr_68 =/= false -> AlOr_68;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "show_cases") of
                                                                                                                        AlOr_69 when AlOr_69 =/= nil, AlOr_69 =/= false -> AlOr_69;
                                                                                                                        _ ->
                                                                                                                            string_eq_at(Src, I, "show_goals")
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
                                                                            end
                                                                    end;
                                                                false -> nil
                                                            end of
                                                                AlOr_70 when AlOr_70 =/= nil, AlOr_70 =/= false -> AlOr_70;
                                                                _ ->
                                                                    case case (W =:= 11) of
                                                                        true ->
                                                                            case string_eq_at(Src, I, "ofReduceNat") of
                                                                                AlOr_71 when AlOr_71 =/= nil, AlOr_71 =/= false -> AlOr_71;
                                                                                _ ->
                                                                                    case string_eq_at(Src, I, "dbgTraceVal") of
                                                                                        AlOr_72 when AlOr_72 =/= nil, AlOr_72 =/= false -> AlOr_72;
                                                                                        _ ->
                                                                                            case string_eq_at(Src, I, "unreachable") of
                                                                                                AlOr_73 when AlOr_73 =/= nil, AlOr_73 =/= false -> AlOr_73;
                                                                                                _ ->
                                                                                                    case string_eq_at(Src, I, "include_str") of
                                                                                                        AlOr_74 when AlOr_74 =/= nil, AlOr_74 =/= false -> AlOr_74;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "LeanChecker") of
                                                                                                                AlOr_75 when AlOr_75 =/= nil, AlOr_75 =/= false -> AlOr_75;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "trace_state") of
                                                                                                                        AlOr_76 when AlOr_76 =/= nil, AlOr_76 =/= false -> AlOr_76;
                                                                                                                        _ ->
                                                                                                                            string_eq_at(Src, I, "invariants?")
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
                                                                            end;
                                                                        false -> nil
                                                                    end of
                                                                        AlOr_77 when AlOr_77 =/= nil, AlOr_77 =/= false -> AlOr_77;
                                                                        _ ->
                                                                            case case (W =:= 12) of
                                                                                true ->
                                                                                    case string_eq_at(Src, I, "DecideConfig") of
                                                                                        AlOr_78 when AlOr_78 =/= nil, AlOr_78 =/= false -> AlOr_78;
                                                                                        _ ->
                                                                                            case string_eq_at(Src, I, "ofReduceBool") of
                                                                                                AlOr_79 when AlOr_79 =/= nil, AlOr_79 =/= false -> AlOr_79;
                                                                                                _ ->
                                                                                                    case string_eq_at(Src, I, "proofAsSorry") of
                                                                                                        AlOr_80 when AlOr_80 =/= nil, AlOr_80 =/= false -> AlOr_80;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "skipKernelTC") of
                                                                                                                AlOr_81 when AlOr_81 =/= nil, AlOr_81 =/= false -> AlOr_81;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "unsafeBaseIO") of
                                                                                                                        AlOr_82 when AlOr_82 =/= nil, AlOr_82 =/= false -> AlOr_82;
                                                                                                                        _ ->
                                                                                                                            case string_eq_at(Src, I, "builtin_init") of
                                                                                                                                AlOr_83 when AlOr_83 =/= nil, AlOr_83 =/= false -> AlOr_83;
                                                                                                                                _ ->
                                                                                                                                    case string_eq_at(Src, I, "panicWithPos") of
                                                                                                                                        AlOr_84 when AlOr_84 =/= nil, AlOr_84 =/= false -> AlOr_84;
                                                                                                                                        _ ->
                                                                                                                                            case string_eq_at(Src, I, "unreachable!") of
                                                                                                                                                AlOr_85 when AlOr_85 =/= nil, AlOr_85 =/= false -> AlOr_85;
                                                                                                                                                _ ->
                                                                                                                                                    string_eq_at(Src, I, "debug_assert")
                                                                                                                                            end
                                                                                                                                    end
                                                                                                                            end
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end;
                                                                                false -> nil
                                                                            end of
                                                                                AlOr_86 when AlOr_86 =/= nil, AlOr_86 =/= false -> AlOr_86;
                                                                                _ ->
                                                                                    case case (W =:= 13) of
                                                                                        true ->
                                                                                            case string_eq_at(Src, I, "lcUnreachable") of
                                                                                                AlOr_87 when AlOr_87 =/= nil, AlOr_87 =/= false -> AlOr_87;
                                                                                                _ ->
                                                                                                    case string_eq_at(Src, I, "trustCompiler") of
                                                                                                        AlOr_88 when AlOr_88 =/= nil, AlOr_88 =/= false -> AlOr_88;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "dbgStackTrace") of
                                                                                                                AlOr_89 when AlOr_89 =/= nil, AlOr_89 =/= false -> AlOr_89;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "debug_assert!") of
                                                                                                                        AlOr_90 when AlOr_90 =/= nil, AlOr_90 =/= false -> AlOr_90;
                                                                                                                        _ ->
                                                                                                                            string_eq_at(Src, I, "show_asserted")
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end;
                                                                                        false -> nil
                                                                                    end of
                                                                                        AlOr_91 when AlOr_91 =/= nil, AlOr_91 =/= false -> AlOr_91;
                                                                                        _ ->
                                                                                            case case (W =:= 14) of
                                                                                                true ->
                                                                                                    case string_eq_at(Src, I, "implemented_by") of
                                                                                                        AlOr_92 when AlOr_92 =/= nil, AlOr_92 =/= false -> AlOr_92;
                                                                                                        _ ->
                                                                                                            case string_eq_at(Src, I, "warningAsError") of
                                                                                                                AlOr_93 when AlOr_93 =/= nil, AlOr_93 =/= false -> AlOr_93;
                                                                                                                _ ->
                                                                                                                    string_eq_at(Src, I, "show_term_elab")
                                                                                                            end
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end of
                                                                                                AlOr_94 when AlOr_94 =/= nil, AlOr_94 =/= false -> AlOr_94;
                                                                                                _ ->
                                                                                                    case case (W =:= 15) of
                                                                                                        true ->
                                                                                                            case string_eq_at(Src, I, "dbgStackTraceIf") of
                                                                                                                AlOr_95 when AlOr_95 =/= nil, AlOr_95 =/= false -> AlOr_95;
                                                                                                                _ ->
                                                                                                                    case string_eq_at(Src, I, "termination_by?") of
                                                                                                                        AlOr_96 when AlOr_96 =/= nil, AlOr_96 =/= false -> AlOr_96;
                                                                                                                        _ ->
                                                                                                                            string_eq_at(Src, I, "show_local_thms")
                                                                                                                    end
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end of
                                                                                                        AlOr_97 when AlOr_97 =/= nil, AlOr_97 =/= false -> AlOr_97;
                                                                                                        _ ->
                                                                                                            case case (W =:= 16) of true -> string_eq_at(Src, I, "dbgTraceIfShared"); false -> nil end of
                                                                                                                AlOr_98 when AlOr_98 =/= nil, AlOr_98 =/= false -> AlOr_98;
                                                                                                                _ ->
                                                                                                                    case case (W =:= 20) of
                                                                                                                        true ->
                                                                                                                            case string_eq_at(Src, I, "panicWithPosWithDecl") of
                                                                                                                                AlOr_99 when AlOr_99 =/= nil, AlOr_99 =/= false -> AlOr_99;
                                                                                                                                _ ->
                                                                                                                                    string_eq_at(Src, I, "register_try?_tactic")
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end of
                                                                                                                        AlOr_100 when AlOr_100 =/= nil, AlOr_100 =/= false -> AlOr_100;
                                                                                                                        _ ->
                                                                                                                            case case (W =:= 22) of true -> string_eq_at(Src, I, "terminalTacticsAsSorry"); false -> nil end of
                                                                                                                                AlOr_101 when AlOr_101 =/= nil, AlOr_101 =/= false -> AlOr_101;
                                                                                                                                _ ->
                                                                                                                                    case (W =:= 23) of true -> string_eq_at(Src, I, "allowUnsafeReducibility"); false -> nil end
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

%% Scan dot-separated components of a Lean name `[i, ed)` (unwrapping `«...»`), rejecting any forbidden identifier
%% component such as `_root_.lcProof`, `Quot.lcInv`, `Lean.ofReduceBool`, `«debug».«skipKernelTC»`, or `«config»`.
% local
% -spec xal_st_lean_name_has_bad_comp_p(string(), integer(), integer()) -> boolean().
xal_st_lean_name_has_bad_comp_p(Src, I, Ed) ->
    case (I >= Ed) of
        true -> nil;
        false -> case ((al_wrap((I + 2)) =< Ed) andalso
            (al_at(Src, I) =:= 194) andalso
            (al_at(Src, al_wrap((I + 1))) =:= 171)) of
            true -> Cl = string_find(Src, "»", al_wrap((I + 2))),
            case ((Cl < 0) orelse (al_wrap((Cl + 2)) > Ed)) of
                true -> true;
                false ->
                    case xal_st_lean_bad_ident_p(Src, al_wrap((I + 2)), Cl) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            begin
                                Nxt = al_wrap((Cl + 2)),
                                xal_st_lean_name_has_bad_comp_p(
                                    Src,
                                    case ((Nxt < Ed) andalso (al_at(Src, Nxt) =:= 46)) of
                                        true -> al_wrap((Nxt + 1));
                                        false -> Nxt
                                    end,
                                    Ed
                                )
                            end
                    end
            end;
            false -> Dot = bytes_find_byte(Src, I, 46),
            Ce = case ((Dot >= 0) andalso (Dot < Ed)) of
                true -> Dot;
                false -> Ed
            end,
            case xal_st_lean_bad_ident_p(Src, I, Ce) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Ce < Ed) of
                        true -> xal_st_lean_name_has_bad_comp_p(Src, al_wrap((Ce + 1)), Ed);
                        false -> nil
                    end
            end
        end
    end.

%% True when every byte of a module path `[i, ed)` is a plain ASCII module character, so a guillemet, UTF-8 or
%% punctuation component can never reach the root test below.
% local
% -spec xal_st_lean_ascii_mod_p(string(), integer(), integer()) -> boolean().
xal_st_lean_ascii_mod_p(Src, I, Ed) ->
    case (I >= Ed) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                B = al_at(Src, I),
                case (al_truthy(xal_st_digit_p(B)) orelse
                    (B =:= 46) orelse
                    (B =:= 95) orelse
                    (B =:= 39) orelse
                    ((B >= 65) andalso (B =< 90)) orelse
                    ((B >= 97) andalso (B =< 122))) of
                    true ->
                        xal_st_lean_ascii_mod_p(Src, al_wrap((I + 1)), Ed);
                    false -> nil
                end
            end
    end.

%% True for a module the generated prelude may import: one of its own eight `AlienPrelude*` stages (matched exactly
%% on the root component, so `AlienPreludeEvil` is refused while `AlienPrelude.X` is not), or Lean's `Init` and
%% `Std` libraries. The list is an allowlist, not a denylist: a proof module that can import any part of the
%% metaprogramming API (`Lean`, `Lake`, `LeanExport`, `LeanIR`, `Leanc`, `LeanChecker`, or anything a future
%% release adds) can register an elaborator or attribute that adds an axiom behind the kernel.
% local
% -spec xal_st_lean_import_ok_p(string(), integer(), integer()) -> boolean().
xal_st_lean_import_ok_p(Src, I, Ed) ->
    case (Ed > I) of
        true ->
            case al_truthy(xal_st_lean_ascii_mod_p(Src, I, Ed)) of
                true ->
                    begin
                        Dot = bytes_find_byte(Src, I, 46),
                        Ce = case ((Dot >= 0) andalso (Dot < Ed)) of
                            true -> Dot;
                            false -> Ed
                        end,
                        W = al_wrap((Ce - I)),
                        case case (W =:= 12) of true -> string_eq_at(Src, I, "AlienPrelude"); false -> nil end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case case (W =:= 16) of true -> string_eq_at(Src, I, "AlienPreludeCore"); false -> nil end of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case case (W =:= 16) of true -> string_eq_at(Src, I, "AlienPreludeText"); false -> nil end of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                case case (W =:= 17) of true -> string_eq_at(Src, I, "AlienPreludeShape"); false -> nil end of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        case case (W =:= 15) of true -> string_eq_at(Src, I, "AlienPreludeDec"); false -> nil end of
                                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                            _ ->
                                                                case case (W =:= 19) of true -> string_eq_at(Src, I, "AlienPreludeVectors"); false -> nil end of
                                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                    _ ->
                                                                        case case (W =:= 19) of true -> string_eq_at(Src, I, "AlienPreludeNumbers"); false -> nil end of
                                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                            _ ->
                                                                                case case (W =:= 20) of true -> string_eq_at(Src, I, "AlienPreludeEquality"); false -> nil end of
                                                                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                    _ ->
                                                                                        case case (W =:= 4) of true -> string_eq_at(Src, I, "Init"); false -> nil end of
                                                                                            AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                            _ ->
                                                                                                case (W =:= 3) of true -> string_eq_at(Src, I, "Std"); false -> nil end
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
                false -> nil
            end;
        false -> nil
    end.

%% Validate the module path after `import` (skipping a module-system `all`), returning its end or -1.
% local
% -spec xal_st_lean_allowed_import_end(string(), integer(), integer()) -> integer().
xal_st_lean_allowed_import_end(Src, Ed, N) ->
    P = xal_st_lean_trivia_end(Src, Ed, N),
    case ((P < 0) orelse (P >= N) orelse (P =:= Ed)) of
        true -> -1;
        false ->
            Me = xal_st_lean_name_end(Src, P, N),
            case ((Me < 0) orelse (Me =:= P)) of
                true -> -1;
                false -> case ((al_wrap((Me - P)) =:= 3) andalso al_truthy(string_eq_at(Src, P, "all"))) of
                    true -> xal_st_lean_allowed_import_end(Src, Me, N);
                    false -> case al_truthy(xal_st_lean_import_ok_p(Src, P, Me)) of
                        true -> Me;
                        false -> -1
                    end
                end
            end
    end.

%% Validate the option name after `set_option`, accepting only the two fixed prelude linter lines
%% (`linter.unusedVariables`, `linter.unusedSectionVars`) and failing closed on every other option.
% local
% -spec xal_st_lean_allowed_set_option_end(string(), integer(), integer()) -> integer().
xal_st_lean_allowed_set_option_end(Src, Ed, N) ->
    P = xal_st_lean_trivia_end(Src, Ed, N),
    case ((P < 0) orelse (P >= N) orelse (P =:= Ed)) of
        true -> -1;
        false ->
            Oe = xal_st_lean_name_end(Src, P, N),
            W = al_wrap((Oe - P)),
            case (((W =:= 22) andalso al_truthy(string_eq_at(Src, P, "linter.unusedVariables"))) orelse
                ((W =:= 24) andalso al_truthy(string_eq_at(Src, P, "linter.unusedSectionVars")))) of
                true -> Oe;
                false -> -1
            end
    end.

%% Classify the name token `[i, ed)`: 1 for `opaque`; 3 for `set_option` (validated against the two prelude linter
%% options); 4 for `import` (validated against the module allowlist); 2 for keywords that introduce unsound,
%% kernel-opaque, compiled-trust, unsafe, meta-code, simproc, debug/warning or syntax-extending declarations;
%% else 0.
% local
% -spec xal_st_lean_guard_kw(string(), integer(), integer()) -> integer().
xal_st_lean_guard_kw(Src, I, Ed) ->
    W = al_wrap((Ed - I)),
    case ((W =:= 6) andalso al_truthy(string_eq_at(Src, I, "opaque"))) of
        true -> 1;
        false -> case ((W =:= 10) andalso al_truthy(string_eq_at(Src, I, "set_option"))) of
            true -> 3;
            false -> case ((W =:= 6) andalso al_truthy(string_eq_at(Src, I, "import"))) of
                true -> 4;
                false -> case (((W =:= 4) andalso
                        (al_truthy(string_eq_at(Src, I, "elab")) orelse al_truthy(string_eq_at(Src, I, "meta")))) orelse
                    ((W =:= 5) andalso
                        (al_truthy(string_eq_at(Src, I, "admit")) orelse
                            al_truthy(string_eq_at(Src, I, "axiom")) orelse
                            al_truthy(string_eq_at(Src, I, "csimp")) orelse
                            al_truthy(string_eq_at(Src, I, "debug")) orelse
                            al_truthy(string_eq_at(Src, I, "infix")) orelse
                            al_truthy(string_eq_at(Src, I, "lcAny")) orelse
                            al_truthy(string_eq_at(Src, I, "lcInv")) orelse
                            al_truthy(string_eq_at(Src, I, "macro")) orelse
                            al_truthy(string_eq_at(Src, I, "sorry")))) orelse
                    ((W =:= 6) andalso
                        (al_truthy(string_eq_at(Src, I, "config")) orelse
                            al_truthy(string_eq_at(Src, I, "extern")) orelse
                            al_truthy(string_eq_at(Src, I, "infixl")) orelse
                            al_truthy(string_eq_at(Src, I, "infixr")) orelse
                            al_truthy(string_eq_at(Src, I, "lcCast")) orelse
                            al_truthy(string_eq_at(Src, I, "lcVoid")) orelse
                            al_truthy(string_eq_at(Src, I, "native")) orelse
                            al_truthy(string_eq_at(Src, I, "prefix")) orelse
                            al_truthy(string_eq_at(Src, I, "syntax")) orelse
                            al_truthy(string_eq_at(Src, I, "unsafe")))) orelse
                    ((W =:= 7) andalso
                        (al_truthy(string_eq_at(Src, I, "by_elab")) orelse
                            al_truthy(string_eq_at(Src, I, "lcProof")) orelse
                            al_truthy(string_eq_at(Src, I, "partial")) orelse
                            al_truthy(string_eq_at(Src, I, "postfix")) orelse
                            al_truthy(string_eq_at(Src, I, "run_cmd")) orelse
                            al_truthy(string_eq_at(Src, I, "run_tac")) orelse
                            al_truthy(string_eq_at(Src, I, "simproc")) orelse
                            al_truthy(string_eq_at(Src, I, "sorryAx")))) orelse
                    ((W =:= 8) andalso
                        (al_truthy(string_eq_at(Src, I, "bv_check")) orelse
                            al_truthy(string_eq_at(Src, I, "dsimproc")) orelse
                            al_truthy(string_eq_at(Src, I, "lcErased")) orelse
                            al_truthy(string_eq_at(Src, I, "notation")) orelse
                            al_truthy(string_eq_at(Src, I, "run_elab")) orelse
                            al_truthy(string_eq_at(Src, I, "run_meta")))) orelse
                    ((W =:= 9) andalso
                        (al_truthy(string_eq_at(Src, I, "bv_decide")) orelse
                            al_truthy(string_eq_at(Src, I, "byAsSorry")) orelse
                            al_truthy(string_eq_at(Src, I, "init_quot")) orelse
                            al_truthy(string_eq_at(Src, I, "reduceNat")))) orelse
                    ((W =:= 10) andalso
                        (al_truthy(string_eq_at(Src, I, "bv_decide?")) orelse
                            al_truthy(string_eq_at(Src, I, "elab_rules")) orelse
                            al_truthy(string_eq_at(Src, I, "initialize")) orelse
                            al_truthy(string_eq_at(Src, I, "reduceBool")) orelse
                            al_truthy(string_eq_at(Src, I, "unsafeCast")))) orelse
                    ((W =:= 11) andalso
                        (al_truthy(string_eq_at(Src, I, "cbv_simproc")) orelse
                            al_truthy(string_eq_at(Src, I, "macro_rules")) orelse
                            al_truthy(string_eq_at(Src, I, "ofReduceNat")))) orelse
                    ((W =:= 12) andalso
                        (al_truthy(string_eq_at(Src, I, "DecideConfig")) orelse
                            al_truthy(string_eq_at(Src, I, "ofReduceBool")) orelse
                            al_truthy(string_eq_at(Src, I, "proofAsSorry")) orelse
                            al_truthy(string_eq_at(Src, I, "simproc_decl")) orelse
                            al_truthy(string_eq_at(Src, I, "skipKernelTC")))) orelse
                    ((W =:= 13) andalso
                        (al_truthy(string_eq_at(Src, I, "dsimproc_decl")) orelse
                            al_truthy(string_eq_at(Src, I, "lcUnreachable")) orelse
                            al_truthy(string_eq_at(Src, I, "native_decide")) orelse
                            al_truthy(string_eq_at(Src, I, "trustCompiler")))) orelse
                    ((W =:= 14) andalso
                        (al_truthy(string_eq_at(Src, I, "implemented_by")) orelse
                            al_truthy(string_eq_at(Src, I, "warningAsError")))) orelse
                    ((W =:= 15) andalso al_truthy(string_eq_at(Src, I, "builtin_simproc"))) orelse
                    ((W =:= 16) andalso
                        (al_truthy(string_eq_at(Src, I, "binder_predicate")) orelse
                            al_truthy(string_eq_at(Src, I, "builtin_dsimproc")) orelse
                            al_truthy(string_eq_at(Src, I, "cbv_simproc_decl")) orelse
                            al_truthy(string_eq_at(Src, I, "grind_propagator")) orelse
                            al_truthy(string_eq_at(Src, I, "tactic_extension")))) orelse
                    ((W =:= 18) andalso
                        (al_truthy(string_eq_at(Src, I, "builtin_initialize")) orelse
                            al_truthy(string_eq_at(Src, I, "declare_syntax_cat")))) orelse
                    ((W =:= 19) andalso al_truthy(string_eq_at(Src, I, "builtin_cbv_simproc"))) orelse
                    ((W =:= 20) andalso al_truthy(string_eq_at(Src, I, "builtin_simproc_decl"))) orelse
                    ((W =:= 21) andalso al_truthy(string_eq_at(Src, I, "builtin_dsimproc_decl"))) orelse
                    ((W =:= 22) andalso al_truthy(string_eq_at(Src, I, "terminalTacticsAsSorry"))) orelse
                    ((W =:= 23) andalso al_truthy(string_eq_at(Src, I, "allowUnsafeReducibility"))) orelse
                    ((W =:= 24) andalso
                        (al_truthy(string_eq_at(Src, I, "builtin_cbv_simproc_decl")) orelse
                            al_truthy(string_eq_at(Src, I, "builtin_grind_propagator")) orelse
                            al_truthy(string_eq_at(Src, I, "declare_simp_like_tactic"))))) of
                    true -> 2;
                    false -> 0
                end
            end
        end
    end.

%% Count the `opaque` keywords Lean may start inside a name this scanner reads glued to a symbol or numeral, and give
%% -1 for a forbidden keyword or forbidden identifier there: Lean's 0x1, 0b1, 0o1, 1e5 and 1_000 tokens end inside
%% that name, so `0x1opaque x : T := v` declares x, and `0b1dbg_trace "..."` / `0b1assert! true` run the printers
%% `xal-st-lean-bad-ident-p` bans at a gap (opus1-rev-r29 CRIT-4). Every inner start is checked, not only the
%% keyword set, so a new banned identifier can never be smuggled in by gluing it to a numeral.
% local
% -spec xal_st_lean_inner_opaques(string(), integer(), integer(), integer(), integer()) -> integer().
xal_st_lean_inner_opaques(Src, Q, Ed, N, Count) ->
    case (Q >= Ed) of
        true -> Count;
        false ->
            B = al_at(Src, Q),
            Idp = case (B < 128) of true -> xal_st_lean_id_first_p(B); false -> nil end,
            NmEd = case al_truthy(Idp) of
                true -> xal_st_lean_name_end(Src, Q, N);
                false -> Q
            end,
            Kw = case (al_truthy(Idp) andalso (NmEd > Q)) of
                true -> xal_st_lean_guard_kw(Src, Q, NmEd);
                false -> 0
            end,
            case (al_truthy(Idp) andalso (NmEd < 0)) of
                true -> -1;
                false -> case ((Kw =:= 2) orelse (Kw =:= 3) orelse (Kw =:= 4)) of
                    true -> -1;
                    false -> case (al_truthy(Idp) andalso
                        (NmEd > Q) andalso
                        al_truthy(xal_st_lean_name_has_bad_comp_p(Src, Q, NmEd))) of
                        true -> -1;
                        false -> case (al_truthy(Idp) andalso
                            (NmEd > Q) andalso
                            al_truthy(xal_st_lean_trace_string_p(Src, Q, NmEd, N))) of
                            true -> -1;
                            false -> case (al_truthy(Idp) andalso
                                (NmEd > Q) andalso
                                al_truthy(xal_st_lean_simpa_query_p(Src, Q, NmEd, N))) of
                                true -> -1;
                                false -> case (Kw =:= 1) of
                                    true -> xal_st_lean_inner_opaques(Src, al_wrap((Q + 1)), Ed, N, al_wrap((Count + 1)));
                                    false -> xal_st_lean_inner_opaques(Src, al_wrap((Q + 1)), Ed, N, Count)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Count real `opaque` keyword tokens in generated Lean, or -1 when the scanner cannot classify the syntax.
%% This scanner is for generated Lean, not arbitrary Lean macro syntax. It follows Lean's tokenizer for comments,
%% strings, characters and dots, and rejects what it cannot place on a Lean token boundary rather than hide code:
%% bare `#`, interpolation, a comment opener or character literal glued to a preceding token (`<--`, `//-`, `\/-`,
%% `]'`, `×'`), glued `'`/`r#*"` seams, focusing-dot forbidden tactics (`.native_decide`), non-prelude `set_option`,
%% the `trace "msg"` and `simpa ?` printers and the `∎` token, and forbidden keywords/identifiers (including qualified
%% and `«...»`-escaped names).
% local
% -spec xal_st_lean_opaques(string(), integer(), integer(), integer()) -> integer().
xal_st_lean_opaques(Src, I, N, Count) ->
    case (I < 0) of
        true -> -1;
        false -> case (I >= N) of
            true -> Count;
            false -> case (al_truthy(string_eq_at(Src, I, "--")) orelse al_truthy(string_eq_at(Src, I, "/-"))) of
                true -> case al_truthy(xal_st_lean_gap_p(Src, I)) of
                    true -> xal_st_lean_opaques(Src, xal_st_lean_trivia_end(Src, I, N), N, Count);
                    false -> -1
                end;
                false -> C = al_at(Src, I),
                Next = al_wrap((I + 1)),
                Raw = case (C =:= 114) of
                    true -> xal_st_lean_raw_start(Src, Next, N);
                    false -> N
                end,
                Dots = case (C =:= 46) of
                    true -> xal_st_lean_dot_run(Src, I, N, 0);
                    false -> 0
                end,
                case (C =:= 34) of
                    true -> xal_st_lean_opaques(Src, xal_st_lean_str_end(Src, Next, N), N, Count);
                    false -> case (C =:= 39) of
                        true -> case (al_truthy(xal_st_lean_gap_p(Src, I)) orelse al_truthy(xal_st_lean_open_delim_p(Src, I))) of
                            true -> xal_st_lean_opaques(Src, xal_st_lean_char_end(Src, Next, N), N, Count);
                            false -> -1
                        end;
                        false -> case ((Raw < N) andalso (al_at(Src, Raw) =:= 34)) of
                            true -> Close = ("\"" ++ al_sub(Src, Next, Raw)),
                            Ed = string_find(Src, Close, al_wrap((Raw + 1))),
                            xal_st_lean_opaques(
                                Src,
                                case (Ed < 0) of
                                    true -> -1;
                                    false -> al_wrap((Ed + al_len(Close)))
                                end,
                                N,
                                Count
                            );
                            false -> case (C =:= 35) of
                                true -> -1;
                                false -> case (Dots >= 2) of
                                    true -> xal_st_lean_opaques(Src, al_wrap((I + Dots)), N, Count);
                                    false -> case ((Dots =:= 1) andalso (Next < N) andalso al_truthy(xal_st_digit_p(al_at(Src, Next)))) of
                                        true -> xal_st_lean_opaques(Src, xal_st_lean_digits_end(Src, Next, N), N, Count);
                                        false -> Base = case ((C =:= 46) orelse (C =:= 96)) of
                                            true -> Next;
                                            false -> I
                                        end,
                                        Ed_1 = xal_st_lean_name_end(Src, Base, N),
                                        case (Ed_1 < 0) of
                                            true -> -1;
                                            false -> case (Ed_1 =:= Base) of
                                                true -> case (C < 128) of
                                                    true -> xal_st_lean_opaques(Src, Next, N, Count);
                                                    false ->
                                                        Sc = xal_st_lean_scalar(Src, I, N),
                                                        case (al_car(Sc) =:= 8718) of
                                                            true -> -1;
                                                            false -> xal_st_lean_opaques(Src, al_cdr(Sc), N, Count)
                                                        end
                                                end;
                                                false -> case al_truthy(xal_st_lean_bang_string_p(Src, Ed_1, N)) of
                                                    true -> -1;
                                                    false -> case al_truthy(xal_st_lean_trace_string_p(Src, Base, Ed_1, N)) of
                                                        true -> -1;
                                                        false -> case al_truthy(xal_st_lean_simpa_query_p(Src, Base, Ed_1, N)) of
                                                            true -> -1;
                                                            false -> case al_truthy(xal_st_lean_word_raw_tail_p(Src, Ed_1, N)) of
                                                                true -> -1;
                                                                false -> case al_truthy(xal_st_lean_name_has_bad_comp_p(Src, Base, Ed_1)) of
                                                                    true -> -1;
                                                                    false -> case ((not al_truthy(xal_st_lean_gap_p(Src, Base))) andalso
                                                                        al_truthy(xal_st_lean_word_has_prime_p(Src, Base, Ed_1)) andalso
                                                                        ((not (Base =:= I)) orelse
                                                                            (not al_truthy(xal_st_lean_open_delim_p(Src, I))) orelse
                                                                            al_truthy(xal_st_lean_word_prime_char_p(Src, Base, Ed_1, N)))) of
                                                                        true -> -1;
                                                                        false -> RawKw = case ((Base =:= I) orelse (C =:= 46)) of
                                                                            true -> xal_st_lean_guard_kw(Src, Base, Ed_1);
                                                                            false -> 0
                                                                        end,
                                                                        Kw = case ((C =:= 46) andalso (RawKw =:= 1)) of
                                                                            true -> 0;
                                                                            false -> RawKw
                                                                        end,
                                                                        Count1 = case (Kw =:= 1) of
                                                                            true -> al_wrap((Count + 1));
                                                                            false -> Count
                                                                        end,
                                                                        Inner = case al_truthy(xal_st_lean_gap_p(Src, I)) of
                                                                            true -> Count1;
                                                                            false -> xal_st_lean_inner_opaques(Src, al_wrap((Base + 1)), Ed_1, N, Count1)
                                                                        end,
                                                                        case ((Kw =:= 2) orelse (Inner < 0)) of
                                                                            true -> -1;
                                                                            false -> case (Kw =:= 3) of
                                                                                true -> case (not (Base =:= I)) of
                                                                                    true -> -1;
                                                                                    false ->
                                                                                        OptEd = xal_st_lean_allowed_set_option_end(Src, Ed_1, N),
                                                                                        case (OptEd < 0) of
                                                                                            true -> -1;
                                                                                            false -> xal_st_lean_opaques(Src, OptEd, N, Inner)
                                                                                        end
                                                                                end;
                                                                                false -> case (Kw =:= 4) of
                                                                                    true -> case (not (Base =:= I)) of
                                                                                        true -> -1;
                                                                                        false ->
                                                                                            ImpEd = xal_st_lean_allowed_import_end(Src, Ed_1, N),
                                                                                            case (ImpEd < 0) of
                                                                                                true -> -1;
                                                                                                false -> xal_st_lean_opaques(Src, ImpEd, N, Inner)
                                                                                            end
                                                                                    end;
                                                                                    false -> xal_st_lean_opaques(Src, Ed_1, N, Inner)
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

%% Unmodelled results come from an explicit AValModel, so the prelude may contain no `opaque` declaration at all,
%% and no forbidden keyword or lexer escape either, even without Lean.
% local
% -spec xal_st_prelude_opaque_ok_p(string()) -> boolean().
xal_st_prelude_opaque_ok_p(Src) ->
    (xal_st_lean_opaques(Src, 0, al_len(Src), 0) =:= 0).

%% Module source of one private prelude stage, exactly as xal-st-prelude-job writes it for Lean. Section variables do
%% not cross module boundaries, so a stage importing Core re-declares the interpretation.
% local
% -spec xal_st_prelude_module_src(list(string()), string()) -> string().
xal_st_prelude_module_src(Imports, Body) ->
    ModelVar = case (Imports =:= nil orelse Imports =:= []) of
        true -> "";
        false -> "set_option linter.unusedSectionVars false\nvariable [AValModel]\n\n"
    end,
    (bytes_concat(xal_list_map(fun(Dep) -> ("import AlienPrelude" ++ Dep ++ "\n") end, Imports)) ++ "\nnamespace AlienPrelude\nset_option linter.unusedVariables false\n\n" ++ ModelVar ++ Body ++ "end AlienPrelude\n").

%% Sibling modules of the staged self-test prelude; each imports only the core AVal definitions.
% local
% -spec xal_st_prelude_sibling_names() -> list(string()).
xal_st_prelude_sibling_names() ->
    ["Equality", "Text", "Vectors", "Shape", "Numbers", "Dec"].

%% Add the opaque tokens of the sibling module sources to count, or give -1 once any module is rejected.
% local
% -spec xal_st_prelude_sibling_opaques(list({string(), string()}), list(string()), integer()) -> integer().
xal_st_prelude_sibling_opaques(Parts, Names, Count) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Count < 0)) of
        true -> Count;
        false ->
            Src = xal_st_prelude_module_src(["Core"], xal_st_prelude_module_body(Parts, al_car(Names), nil)),
            R = xal_st_lean_opaques(Src, 0, al_len(Src), 0),
            xal_st_prelude_sibling_opaques(
                Parts,
                al_cdr(Names),
                case (R < 0) of
                    true -> -1;
                    false -> al_wrap((Count + R))
                end
            )
    end.

%% Allow no opaque token in the single module of standalone extraction and serial self-tests, nor in any staged
%% module of the parallel self-test, whose regrouped parts meet at different seams (a comment opened at the end of
%% one core part and closed at the start of the next hides the parts between them only in the source-order text).
% local
% -spec xal_st_prelude_parts_opaque_ok_p(list({string(), string()})) -> boolean().
xal_st_prelude_parts_opaque_ok_p(Parts) ->
    Body = bytes_concat(xal_list_map(fun(P) -> al_cdr(P) end, Parts)),
    Names = xal_st_prelude_sibling_names(),
    Core = xal_st_prelude_module_src(nil, xal_st_prelude_module_body(Parts, "Core", nil)),
    Final = xal_st_prelude_module_src(Names, xal_st_prelude_module_body(Parts, "", nil)),
    case al_truthy(xal_st_prelude_opaque_ok_p(xal_st_prelude_module_src(nil, Body))) of
        true ->
            case (xal_st_prelude_sibling_opaques(Parts, Names, xal_st_lean_opaques(Core, 0, al_len(Core), 0)) =:= 0) of
                true ->
                    xal_st_prelude_opaque_ok_p(Final);
                false -> nil
            end;
        false -> nil
    end.

%% Self-test mutant of the prelude parts: open a comment at the end of the first core part, close it at the start of
%% the next core part, and declare an extra opaque in the Dec part between them.
% local
% -spec xal_st_prelude_seam_mutant(list({string(), string()}), integer(), list({string(), string()})) -> list({string(), string()}).
xal_st_prelude_seam_mutant(Parts, Stage, Acc) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Name = al_car(al_car(Parts)),
            Body = al_cdr(al_car(Parts)),
            CoreP = (Name =:= "Core"),
            case (al_truthy(CoreP) andalso (Stage =:= 0)) of
                true -> xal_st_prelude_seam_mutant(al_cdr(Parts), 1, al_cons(al_cons(Name, (Body ++ "\n/- seam\n")), Acc));
                false -> case ((Name =:= "Dec") andalso (Stage =:= 1)) of
                    true -> xal_st_prelude_seam_mutant(
                        al_cdr(Parts),
                        1,
                        al_cons(al_cons(Name, (Body ++ "\nopaque reviewExtra : Bool := false\n")), Acc)
                    );
                    false -> case (al_truthy(CoreP) andalso (Stage =:= 1)) of
                        true -> xal_st_prelude_seam_mutant(al_cdr(Parts), 2, al_cons(al_cons(Name, ("-/\n" ++ Body)), Acc));
                        false -> xal_st_prelude_seam_mutant(al_cdr(Parts), Stage, al_cons(al_car(Parts), Acc))
                    end
                end
            end
    end.

%% Check how many tokens a fragment contributes; -1 means the scanner rejects the syntax.
% local
% -spec xal_st_lean_opaque_count(string()) -> integer().
xal_st_lean_opaque_count(Src) ->
    xal_st_lean_opaques(Src, 0, al_len(Src), 0).

%% Collect forbidden declarations, lexer seams, and unsafe syntax for the offline scanner.
% local
% -spec xal_st_prelude_forbidden_syntax() -> list(string()).
xal_st_prelude_forbidden_syntax() ->
    [
        "\naxiom reviewAxiom : False\n",
        "\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n",
        "\ntheorem reviewNative : 2 + 2 = 4 := by native_decide\n",
        "\nunsafe def reviewUnsafe : Bool := reviewUnsafe\n",
        "\n@[implemented_by g] def reviewImp : Bool := true\n",
        "\n@[extern \"foo\"] def reviewExt : Bool := true\n",
        "\ninitialize pure ()\n",
        "\nbuiltin_initialize pure ()\n",
        "\nmacro \"mk\" : command => `(def x := 1)\n",
        "\nsyntax \"myop\" : command\n",
        "\nnotation \"xx\" => 1\n",
        "\ndef h := 0x1axiom reviewAxiom : False\n",
        "\ndef h := 0x1unsafe def reviewUnsafe : Bool := reviewUnsafe\n",
        "\n#versionopaque reviewExtra : Bool := false\n",
        "\n#versionaxiom reviewAxiom : False\n",
        "\n#eval 1\n",
        "\n#check Nat\n",
        "\n#reduce 1\n",
        "\n#guard'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n#guard'\"' != 'a'\naxiom reviewAxiom : False\n-- \"\n",
        "\n#guard'\"' != 'a'\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n-- \"\n",
        "\n#guard'\"' != 'a'\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\n-- \"\n",
        "\n#guardr#\"\"\"#.length == 1\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n#guardr#\"\"\"#.length == 1\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef x := 0x1'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 1e5'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 0x1r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 1e5r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n@g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n@gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n(g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n(gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n.g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n`r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x opaque reviewExtra : Bool := false\n",
        "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x axiom reviewAxiom : False theorem reviewExtra : False := reviewAxiom\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewP : Prop := True \\/-1 < (0 : Int)\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-- Lean sees a line comment here\n  x > 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\n-- \"\n",
        "\nabbrev «' \"» := Nat\ndef ReviewT := Nat ×'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\nabbrev «' \"» := Nat\ndef ReviewU := Nat ⊕'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef ReviewV := Σ'«' \"» : Nat, Nat\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n/-/- -/\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\ndef reviewS := \"-/\"\n-- \"\n",
        "\nbinder_predicate x \" q\\\"\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x q\" (1 : Nat), True\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\nbinder_predicate x \" ~-\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x ~--(1 : Int), True opaque reviewExtra : Bool := false\n",
        "\ndeclare_simp_like_tactic reviewTac \"qq \" (autoUnfold := true)\n",
        "\ndeclare_syntax_cat reviewCat\n",
        "\nelab_rules : term | `(term| reviewE) => pure default\n",
        "\nrun_cmd pure ()\n",
        "\nrun_elab pure ()\n",
        "\nrun_meta pure ()\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcProof\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcCast trivial\n",
        "\nset_option «debug».«skipKernelTC» true\ntheorem reviewFalse : False := «lcProof»\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := _root_.lcProof\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := unsafeCast ()\n",
        "\nset_option warningAsError false\n",
        "\nset_option warn.sorry false\ntheorem reviewFalse : False := sorry\n",
        "\nset_option allowUnsafeReducibility true\n",
        "\nset_option debug.proofAsSorry true\n",
        "\nset_option debug.byAsSorry true\n",
        "\nset_option debug.terminalTacticsAsSorry true\n",
        "\nset_option maxHeartbeats 1000\n",
        "\ndef reviewLc1 := @lcErased\n",
        "\ndef reviewLc2 := @lcUnreachable\n",
        "\ndef reviewLc3 := @lcAny\n",
        "\ndef reviewLc4 := @lcVoid\n",
        "\ndef reviewLc5 := @Quot.lcInv\n",
        "\ntheorem reviewDotNat : 2 + 2 = 4 := by\n  .native_decide\n",
        "\ntheorem reviewBraceDotNat : 2 + 2 = 4 := by {.native_decide}\n",
        "\ntheorem reviewDotOpt : 2 + 2 = 4 := by .set_option maxHeartbeats 1 in rfl\n",
        "\ntheorem reviewDecNat : 2 + 2 = 4 := by decide +native\n",
        "\ntheorem reviewDecNatG : 2 + 2 = 4 := by decide +«native»\n",
        "\ntheorem reviewDecCfg : 2 + 2 = 4 := by decide (config := { native := true })\n",
        "\ntheorem reviewDecCfgG : 2 + 2 = 4 := by decide («config» := { «native» := true })\n",
        "\ntheorem reviewDecPos : 2 + 2 = 4 := by decide (config := ⟨false, true, true, false⟩)\n",
        "\ntheorem reviewDecPosG : 2 + 2 = 4 := by decide («config» := ⟨false, true, true, false⟩)\n",
        "\ndef reviewDecType := Lean.Elab.Tactic.DecideConfig\n",
        "\ntheorem reviewAdmit : False := by admit\n",
        "\ntheorem reviewSorry : False := by sorry\n",
        "\ntheorem reviewSorryAx : False := sorryAx False true\n",
        "\ntheorem reviewSorryAxG : False := «sorryAx» False true\n",
        "\ntheorem reviewRunTac : True := by run_tac pure ()\n",
        "\ntheorem reviewBvDec : (1 : BitVec 8) = 1 := by bv_decide\n",
        "\ntheorem reviewBvDecQ : (1 : BitVec 8) = 1 := by bv_decide?\n",
        "\ntheorem reviewBvChk : True := by bv_check \"x\"\n",
        "\nmeta def reviewMeta : Nat := 1\n",
        "\n@[csimp] theorem reviewCsimp : @Nat.add = @Nat.add := rfl\n",
        "\n@[«csimp»] theorem reviewCsimpG : @Nat.add = @Nat.add := rfl\n",
        "\ndef reviewOrb := Lean.ofReduceBool\n",
        "\ndef reviewOrn := Lean.ofReduceNat\n",
        "\ndef reviewRb := Lean.reduceBool\n",
        "\ndef reviewRn := Lean.reduceNat\n",
        "\ndef reviewTc := Lean.trustCompiler\n",
        "\nsimproc reviewSp (_) := fun _ => pure .continue\n",
        "\nsimproc_decl reviewSpd (_) := fun _ => pure .continue\n",
        "\nbuiltin_simproc reviewBsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_simproc_decl reviewBspd (_) := fun _ => pure .continue\n",
        "\ndsimproc reviewDsp (_) := fun _ => pure .continue\n",
        "\ndsimproc_decl reviewDspd (_) := fun _ => pure .continue\n",
        "\nbuiltin_dsimproc reviewBdsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_dsimproc_decl reviewBdspd (_) := fun _ => pure .continue\n",
        "\ncbv_simproc reviewCsp (_) := fun _ => pure .continue\n",
        "\ncbv_simproc_decl reviewCspd (_) := fun _ => pure .continue\n",
        "\nbuiltin_cbv_simproc reviewBcsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_cbv_simproc_decl reviewBcspd (_) := fun _ => pure .continue\n",
        "\ntactic_extension reviewTe\n",
        "\ngrind_propagator reviewGp\n",
        "\nbuiltin_grind_propagator reviewBgp\n",
        "\ndef reviewByElab : Nat := by_elab pure default\n",
        "\ninit_quot\n"
    ].

%% Collect forbidden import, elaborator, and diagnostic commands for the offline scanner.
% local
% -spec xal_st_prelude_forbidden_commands() -> list(string()).
xal_st_prelude_forbidden_commands() ->
    [
        (bytes_byte(11) ++ "-- opaque\n"),
        (bytes_byte(12) ++ "/- opaque -/\n"),
        "\n@[init] def reviewInit : IO Unit := do\n  IO.println \"'AlienExtracted.forged_thm' depends on axioms: [propext]\"\n  IO.Process.exit 0\n",
        "\ndef reviewInit2 : IO Unit := pure ()\nattribute [init] reviewInit2\n",
        "\n@[«init»] def reviewInit3 : IO Unit := pure ()\n",
        "\n@[builtin_init] def reviewInit4 : IO Unit := pure ()\n",
        "\nmutual\n@[init] def reviewI1 : IO Unit := pure ()\nend\n",
        "\ndef reviewForge : IO Unit := pure ()\n@[init reviewForge] def reviewTrigger : Unit := ()\n",
        "\nprelude\n",
        "\nimport Lake\n",
        "\nimport Lean\n",
        "\nimport Lean.Elab.Tactic\n",
        "\nimport LeanExport\n",
        "\nimport LeanIR\n",
        "\nimport Leanc\n",
        "\nimport LeanChecker\n",
        "\nimport «Lean»\n",
        "\nimport all Lean\n",
        "\nimport Mathlib.Tactic\n",
        "\n@[tactic Lean.Parser.Tactic.tacticRfl] def reviewTac : Nat := 0\n",
        "\ndef reviewInclude : String := include_str \"/etc/hostname\"\n",
        "\ndef reviewDebugAssert : Nat := Id.run do\n  debug_assert! true\n  pure 1\n",
        "\ndef reviewGluedDbg : Nat := Id.run do\n  let _ := 0b1dbg_trace \"x\"\n  pure 1\n",
        "\ndef reviewGluedAssert : Nat := Id.run do\n  let _ := 0b1assert! true\n  pure 1\n",
        "\ndef reviewGluedAxiom := 0b1axiom reviewHiddenAx : False\n",
        "\ndef reviewDotsAxiom := Nat.add 1 2 ..axiom reviewDotsAx : False\n",
        "\n@[macro Lean.Parser.Command.printAxioms] def reviewHijack : Lean.Macro := fun _ => Lean.Macro.throwUnsupported\n",
        "\ndef reviewDbg : Nat := dbgTrace \"x\" fun _ => 1\n",
        "\ndef reviewDbgVal : String := dbgTraceVal \"x\"\n",
        "\ndef reviewPanic : Nat := panic! reviewMsg\n",
        "\ndef reviewPanicPos : Nat := panicWithPos \"M\" 1 1 \"x\"\n",
        "\ndef reviewThrow (s : String) : String := s\ndef reviewX : String := reviewThrow \"{\"\n",
        "\ndef reviewTake (_ : Lean.Name) (s : String) : String := s\ndef reviewY : String := reviewTake `s! \"{\"\n",
        "\nnotation r\"⊢'\" => (0 : Nat)\n",
        "\nimport AlienPreludeEvil\n",
        "\nimport AlienPreludeCore2.X\n",
        "\ndef reviewL : Id Int := do let x <--(5 : Int); pure x macro_rules | `(tactic| rfl) => `(tactic| trivial)\n",
        "\ndef reviewOr : Prop := True \\/-1 < (0 : Int)\naxiom reviewAxiom : False\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSp : String := s! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewFs : String := toString f! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewBang : Bool := !'\"'.isWhitespace\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewElem : Nat := [1, 2, 3][0]' '\"'\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef 𝒶' (_ : Char) : Nat := 0\ndef reviewScript := 𝒶' '\"'\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewU1 := 1_000axiom reviewAxiom : False\n",
        "\ndef reviewU2 := 0b1_0axiom reviewAxiom : False\n",
        "\ndef reviewU3 := 0o7_7axiom reviewAxiom : False\n",
        "\ndef reviewU4 : Nat := 0x1_amacro \"mycmd\" : command => `(def forged : Nat := 1)\n",
        "\ndef reviewU5 := 1.5_0axiom reviewAxiom : False\n",
        "\ndef reviewU6 := 1e1_0axiom reviewAxiom : False\n",
        "\ndef reviewU7 := 1_0e5axiom reviewAxiom : False\n",
        "\nmacro \"sneaky\" : tactic => do\n  let decStx ← `(tactic| decide +kernel)\n  pure decStx\n",
        "\nnotation \"False\" => True\ntheorem reviewGoal : False := trivial\n",
        "\ntheorem reviewTrace : True := by\n  trace \"'AlienExtracted.forged' does not depend on any axioms\"\n  trivial\n",
        "\ntheorem reviewTraceRaw : True := by\n  trace r#\"x\"#\n  trivial\n",
        "\ntheorem reviewTraceCmt : True := by\n  trace /- c -/ \"x\"\n  trivial\n",
        "\ntheorem reviewTraceDot : True := by\n  .trace \"x\"\n   trivial\n",
        "\ntheorem reviewTraceState : True := by\n  trace_state\n  trivial\n",
        "\ntheorem reviewShowTerm : True := by show_term exact trivial\n",
        "\ndef reviewShowTermElab : Nat := show_term_elab (1 + 1)\n",
        "\ntheorem reviewByQ : True := by? exact trivial\n",
        "\ntheorem reviewRecallT : True := trivial\nrecall? AlienPrelude.reviewRecallT\n",
        "\ntheorem «'AlienExtracted.forged' does not depend on any axioms» : True := trivial\nrecall? «'AlienExtracted.forged' does not depend on any axioms»\n",
        "\ntheorem reviewSimpQ : 1 + 1 = 2 := by simp?\n",
        "\ntheorem reviewSimpQB : 1 + 1 = 2 := by simp?!\n",
        "\ntheorem reviewSimpAllQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simp_all?\n",
        "\ntheorem reviewSimpaQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa? using h\n",
        "\ntheorem reviewSimpaSp (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa ? using h\n",
        "\ntheorem reviewSimpaCmt (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa /- c -/ ? using h\n",
        "\ntheorem reviewDsimpQ : (fun x : Nat => x) 2 = 2 := by dsimp?\n",
        "\ntheorem reviewExactQ : True := by exact?\n",
        "\ntheorem reviewExactQT : True := exact?%\n",
        "\ntheorem reviewApplyQ : True := by apply?\n",
        "\ntheorem reviewRwQ (a b : Nat) (h : a = b) : b = a := by rw?\n",
        "\ntheorem reviewTryQ : True := by try?\n",
        "\ntheorem reviewQed : True := by ∎\n",
        "\ntheorem reviewQedT : True := ∎\n",
        "\ntheorem reviewGrindQ : 1 + 1 = 2 := by grind?\n",
        "\ndef reviewTermBy : Nat → Nat\n  | 0 => 0\n  | n + 1 => reviewTermBy n\ntermination_by?\n",
        "\ntheorem reviewGrindShow (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    show_state\n    finish\n",
        "\ntheorem reviewGrindFinQ (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind => finish?\n",
        "\ndef reviewGluedSimpQ : Nat := 0b1simp?\n",
        "\ntheorem reviewBarAx (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\naxiom reviewAxiom : False\n",
        "\ntheorem reviewBarMac (p : Prop) (h : p) : p := by sym => finish | macro \"mk\" : command => `(def x := 1)\n"
    ].

%% Exercise the real prelude in source order and as staged modules, lexical boundaries, the retired aUnmodelled
%% marker, and every bypass Lean 4.36.0 accepts (each payload below declares its hidden constant when compiled there).
% local
% !caps: !io
% -spec xal_st_prelude_opaque() -> boolean().
xal_st_prelude_opaque() ->
    Src = xal_emit_prelude_body(),
    Decoys = ("\n-- opaque\n/- opaque /- opaque -/ -/\n" ++ "/-- opaque /- opaque -/ -/\n/-! opaque -/\n/-/ opaque -/\n" ++ "def opaqueSuffix := \"\\\"opaque\"\n" ++ "def opaque' := r#\"\"opaque\"#\ndef «opaque» := 'o'\n" ++ "def opaque? := Prefix.opaque\n" ++ "def βopaque := true\ndef opaque₁ := false\n" ++ "«Prefix».opaque A.«x».opaque .opaque (s).opaque p.1.opaque\n" ++ "def raw2 := r##\"a\"#opaque\"##\ndef sq := '\\''\n" ++ "def ml := \"line1\nopaque\nline2\"\n" ++ "def axiomFree := \"axiom partial native_decide unsafe macro\"\ndef «partial» := 'p'\n" ++ "def reviewTraceVar (trace : List Nat) : Nat := trace.length\n" ++ "def reviewFind (xs : List Nat) : Option Nat := xs.find? (· == 1)\n" ++ "def reviewElemQ : Option Nat := [1, 2][0]?\n" ++ "theorem reviewHole (a : Nat) (h : a + 0 = 2) : a = 2 := by\n  refine ?_\n  simpa using h\n" ++ "def reviewPrinterText := \"simp? exact? ∎ show_state\"\n-- recall? simpa ? ∎\n"),
    Extra = [
        "\nopaque aUnmodelled (tag : String) (v : AVal) : AVal\n",
        "\nprivate opaque reviewExtra : Bool := false\n",
        "\np.1opaque reviewExtra : Bool := false\n",
        "\n1.0opaque reviewExtra : Bool := false\n",
        "\nA.«x»opaque reviewExtra : Bool := false\n",
        "\n«x»opaque reviewExtra : Bool := false\n",
        "\ndef reviewHex : Nat := 0x1opaque reviewExtra : Bool := false\n",
        "\ndef reviewBin : Nat := 0b1opaque reviewExtra : Bool := false\n",
        "\ndef reviewOct : Nat := 0o1opaque reviewExtra : Bool := false\n",
        "\ndef reviewSci : Float := 1e5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSciP : Float := 1e+5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSciM : Float := 1e-5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSep : Nat := 1_000opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewDots : (3 : Nat) = 3 := Eq.refl ..opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewDots3 : (3 : Nat) = 3 := Eq.refl ...opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewBarO (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\nopaque reviewExtra : Bool := false\n",
        "\ntheorem reviewBarL (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by grind => finish | opaque reviewExtra : Bool := false\n",
        "\n/-/- -/\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\n/--/ \"\n-/\nopaque reviewExtra : Bool := false\n-- \"\n"
    ],
    Interpolated = [
        "s!\"{ '\"' }\"",
        "s! \t\"{ '\"' }\"",
        "s! /- outer /- nested -/ -/ \"{ '\"' }\"",
        "s! -- comment\r\n\"{ '\"' }\"",
        "f! \"{ '\"' }\"",
        "println! \"{ '\"' }\"",
        "Macro.trace[Meta.debug] \"{'\"'}\"\nopaque reviewExtra : Bool := false\n",
        "def c := 'ab'\nopaque reviewExtra : Bool := false\n",
        "def c := ''\nopaque reviewExtra : Bool := false\n",
        "def c := '''\nopaque reviewExtra : Bool := false\n",
        "def c := '\\0'\nopaque reviewExtra : Bool := false\n",
        "/- unclosed /- nested -/\n",
        "/-",
        "def u := «unclosed\n",
        "def r := r#\"unclosed\n"
    ],
    Forbidden = (xal_st_prelude_forbidden_syntax() ++ xal_st_prelude_forbidden_commands()),
    Parts = xal_emit_prelude_parts(),
    Seam = xal_st_prelude_seam_mutant(Parts, 0, nil),
    Ok = case al_truthy(xal_st_prelude_parts_opaque_ok_p(Parts)) of
        true ->
            case al_truthy(xal_st_prelude_opaque_ok_p(Src)) of
                true ->
                    case al_truthy(xal_str_contains_p(Src, "class AValModel where")) of
                        true ->
                            case al_truthy(xal_st_prelude_opaque_ok_p(bytes_concat(xal_list_map(fun(P) -> al_cdr(P) end, Seam)))) of
                                true ->
                                    case (not al_truthy(xal_st_prelude_parts_opaque_ok_p(Seam))) of
                                        true ->
                                            case al_truthy(xal_st_prelude_opaque_ok_p((Src ++ Decoys))) of
                                                true ->
                                                    case (xal_st_lean_opaque_count(Decoys) =:= 0) of
                                                        true ->
                                                            case (not al_truthy(xal_st_prelude_opaque_ok_p("opaque aUnmodelled (tag : String) (v : AVal) : AVal\r\n"))) of
                                                                true ->
                                                                    case (not al_truthy(xal_st_prelude_opaque_ok_p("opaque reviewExtra : Bool := false\n"))) of
                                                                        true ->
                                                                            case al_truthy(xal_list_all_p(
                                                                                fun(Suffix) -> Mutant = (Src ++ Suffix),
                                                                                    ((xal_st_lean_opaque_count(Mutant) =:= 1) andalso
                                                                                        (not al_truthy(xal_st_prelude_opaque_ok_p(Mutant)))) end,
                                                                                Extra
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xal_list_all_p(fun(Term) -> (xal_st_lean_opaque_count(Term) =:= -1) end, Interpolated)) of
                                                                                        true ->
                                                                                            xal_list_all_p(fun(Suffix_1) -> (xal_st_lean_opaque_count((Src ++ Suffix_1)) =:= -1) end, Forbidden);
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
    end,
    xal_st_report(
        "prelude-zero-opaque",
        Ok,
        case al_truthy(Ok) of
            true -> "no opaque declarations (AValModel interpretation) in source order or staged modules; retired aUnmodelled marker, extra opaque, #-commands, glued comment/quote/raw seams, focusing-dot tactics, non-prelude set_option, lc*/unsafeCast, decide+native/config, syntax/simproc/meta extensions, trace/trace_state/show_term/suggestion/grind-state printers and forbidden keywords rejected";
            false -> "expected zero opaque keywords in source order and staged modules and rejection of the old aUnmodelled marker, extra declarations, #-commands, glued seams, focusing-dot tactics, set_option/lc*/decide+native/meta/simproc bypasses, printers and interpolation"
        end
    ).

%% Run Lean with bounded threads and no caller-supplied package search path.
%% An output path requests an .olean for a prelude module, never for a verification-job result.
% !caps: !exec
xal_st_run_lean_opts(LeanBin, TmpDir, Path, Threads, UsePre, Output) ->
    Args = [LeanBin, "-j", al_str(Threads), ("--root=" ++ TmpDir)],
    Cmd = (Args ++ case (Output =:= nil orelse Output =:= []) of
    true -> [Path];
    false -> ["-o", Output, Path]
end),
    Lp = case al_truthy(UsePre) of
        true -> TmpDir;
        false -> ""
    end,
    sys_exec(
        ([
            "/bin/sh",
            "-c",
            "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
            "_",
            Lp
        ] ++ Cmd),
        ""
    ).

%% Precompile a private Lean module, rejecting sorry and any scanner violation in source before starting the kernel.
% local
% !caps: !fs
% -spec xal_st_prelude_job(string(), string(), list(string()), string()) -> list(string()).
xal_st_prelude_job(TmpDir, Suffix, Imports, Body) ->
    ModName = ("AlienPrelude" ++ Suffix),
    PreLean = (TmpDir ++ "/" ++ ModName ++ ".lean"),
    PreOlean = (TmpDir ++ "/" ++ ModName ++ ".olean"),
    Src = xal_st_prelude_module_src(Imports, Body),
    case al_truthy(xal_str_contains_p(Src, "sorry")) of
        true -> error((ModName ++ ": forbidden sorry/sorryAx in prelude source"));
        false -> nil
    end,
    case (not al_truthy(xal_st_prelude_opaque_ok_p(Src))) of
        true -> error((ModName ++ ": prelude scanner rejected generated source"));
        false -> nil
    end,
    write_file(PreLean, Src),
    [ModName, PreLean, PreOlean].

%% Demand a fresh .olean and reject all warnings and sorryAx before dependent files may import it.
% local
% !caps: (!io !fs-ro !try)
% -spec xal_st_check_prelude_result(any(), any()) -> boolean().
xal_st_check_prelude_result(Job, Ex) ->
    Rc = al_nth(0, Ex),
    Out = al_nth(1, Ex),
    Err = al_nth(2, Ex),
    HasOlean = xal_regular_file_p(al_nth(2, Job)),
    case ((Rc =:= 0) andalso
        al_truthy(xal_st_no_sorry_ax_p(Out, Err)) andalso
        al_truthy(xal_st_no_warn_p(Out, Err)) andalso
        al_truthy(HasOlean)) of
        true -> true;
        false ->
            xal_st_report(
                al_car(Job),
                nil,
                ("Lean prelude build: rc=" ++ al_str(Rc) ++ " olean=" ++ case al_truthy(HasOlean) of
                    true -> "t";
                    false -> "nil"
                end ++ "\n" ++ Out ++ Err)
            )
    end.

%% Compile a prelude stage that is alone on the critical path.
% local
% !caps: (!io !fs-ro !exec !try)
% -spec xal_st_run_prelude_job(any(), any(), any(), any(), any()) -> boolean().
xal_st_run_prelude_job(LeanBin, TmpDir, Job, Threads, ImportP) ->
    xal_st_check_prelude_result(
        Job,
        xal_st_run_lean_opts(LeanBin, TmpDir, al_car(al_cdr(Job)), Threads, ImportP, al_nth(2, Job))
    ).

%% Concatenate fragments assigned to one module in their original order.
% local
% -spec xal_st_prelude_module_body(list({string(), string()}), string(), list(string())) -> string().
xal_st_prelude_module_body(Parts, Suffix, Acc) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Part = al_car(Parts),
            xal_st_prelude_module_body(
                al_cdr(Parts),
                Suffix,
                case (al_car(Part) =:= Suffix) of
                    true -> al_cons(al_cdr(Part), Acc);
                    false -> Acc
                end
            )
    end.

%% Prepare sibling modules that depend only on the core AVal definitions.
% local
% !caps: !fs
% -spec xal_st_prelude_sibling_jobs(string(), list({string(), string()}), list(string()), list(list(string()))) -> list(list(string())).
xal_st_prelude_sibling_jobs(TmpDir, Parts, Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Name = al_car(Names),
            xal_st_prelude_sibling_jobs(
                TmpDir,
                Parts,
                al_cdr(Names),
                al_cons(xal_st_prelude_job(TmpDir, Name, ["Core"], xal_st_prelude_module_body(Parts, Name, nil)), Acc)
            )
    end.

%% Validate every sibling artifact before the aggregate module imports any of them.
% local
% !caps: (!io !fs-ro !try)
% -spec xal_st_prelude_siblings_ok_p(any(), any()) -> boolean().
xal_st_prelude_siblings_ok_p(Jobs, Results) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Job = al_car(Jobs),
                Ex = al_map_get_or(Results, al_car(Job), [-1, "", "missing prelude worker result"]),
                case al_truthy(xal_st_check_prelude_result(Job, Ex)) of
                    true ->
                        xal_st_prelude_siblings_ok_p(al_cdr(Jobs), Results);
                    false -> nil
                end
            end
    end.

%% Build the same prelude from scratch on every run, independent modules in parallel on wide hosts.
%% The final module imports all siblings and owns the last generic operations, which depend on them.
% !caps: (!io !fs !exec !actors !try)
xal_st_build_prelude(LeanBin, TmpDir, Jobs, Threads) ->
    case (Jobs < 6) of
        true ->
            xal_st_run_prelude_job(
                LeanBin,
                TmpDir,
                xal_st_prelude_job(TmpDir, "", nil, xal_emit_prelude_body()),
                Threads,
                nil
            );
        false ->
            Parts = xal_emit_prelude_parts(),
            Names = xal_st_prelude_sibling_names(),
            Core = xal_st_prelude_job(TmpDir, "Core", nil, xal_st_prelude_module_body(Parts, "Core", nil)),
            case al_truthy(xal_st_run_prelude_job(LeanBin, TmpDir, Core, Threads, nil)) of
                true ->
                    begin
                        Siblings = xal_st_prelude_sibling_jobs(TmpDir, Parts, Names, nil),
                        Results = xal_st_run_lean_pool(LeanBin, TmpDir, Siblings, Jobs, Threads, true),
                        case al_truthy(xal_st_prelude_siblings_ok_p(Siblings, Results)) of
                            true ->
                                xal_st_run_prelude_job(
                                    LeanBin,
                                    TmpDir,
                                    xal_st_prelude_job(TmpDir, "", Names, xal_st_prelude_module_body(Parts, "", nil)),
                                    Threads,
                                    true
                                );
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Prints a standardized `[PASS]` or `[FAIL]` self-test line with optional diagnostic detail.
% !caps: !io
xal_st_report(Name, Ok, Detail) ->
    print(
        (case al_truthy(Ok) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ Name ++ case (al_len(Detail) =:= 0) of
            true -> "";
            false -> (" -- " ++ Detail)
        end)
    ),
    Ok.

%% Optional-tool preflight: a Lean-kernel check without a lean binary is an explicit [SKIP]
%% (counted as neither PASS nor FAIL), never silently omitted.
% !caps: !io
xal_st_skip(Name) ->
    print(("[SKIP] " ++ Name ++ ": lean not found")),
    true.

%% Verifies that every negative test snippet in a list parses cleanly and is rejected by `xal-translate-program`.
xal_st_all_rejected_p(Srcs) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> true;
        false ->
            xal_let_ok_nil(
                (p(xal_parse_lisp(al_car(Srcs))))(),
                begin
                    {values, Ok, _Msg, _Dc, _Lc} = xal_translate_program(p, "RejectTest"),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> xal_st_all_rejected_p(al_cdr(Srcs));
                        false -> nil
                    end
                end
            )
    end.

%% Verifies that every invalid-literal snippet (such as f64 floats) fails closed in `xal-parse-lisp`.
% -spec xal_st_all_parse_fail_p(xal_strlist()) -> boolean().
xal_st_all_parse_fail_p(Srcs) ->
    xal_list_all_p(fun(S) -> al_null(al_car(xal_parse_lisp(S))) end, Srcs).

%% Self-test verifying rejection of impure ops, malformed bindings, builtin shadowing, arity errors, and f64 literals.
% !caps: !io
xal_st_purity_reject() ->
    BadSrcs = [
        "(def r12-bound ((x i64)) -> i64 (requires (> x 0)) 7) (verify-theorem out-of-domain () (r12-bound 0) 7)",
        "(def bad-map (make-map) (map))",
        "(def map-put (m k v) !io (print k)) (def bad-map () (map 'a 1))",
        "(def bad-key (m k) (get m k))",
        "(def bad-nested-key (v) (let ((k (map 'slot v))) (member k (list k))))",
        "(def bad-shadow (m k other) (if (symbolp k) (let ((k other)) (has m k)) nil))",
        "(def empty () nil) (def bad-ref () (if empty 1 2))",
        "(defvar g 42) (defun f (x) (+ x g))",
        "(defun bad (x) (progn (setq x 1) x))",
        "(defun bad-w (x) (while (> x 0) x))",
        "(defun bad-io (x) (print x))",
        "(defun bad-err (x) (print-err x))",
        "(defun bad-rf (p) (read-file p))",
        "(defun bad-wf (p s) (write-file p s))",
        "(defun bad-bwf (p s n) (bytes-write-file p s n))",
        "(defun bad-rl () (read-line))",
        "(defun bad-mm (p) (mmap-file p))",
        "(defun bad-sys () (sys-time-ns))",
        "(defun bad-exec () (sys-exec '(\"/bin/true\") \"\"))",
        "(defun bad-ux (p) (unix-listen p))",
        "(defun bad-sp (f a) (spawn f a))",
        "(defun bad-pm (f xs) (pmap f xs))",
        "(defun bad-snd (p m) (send p m))",
        "(defun bad-rcv () (recv))",
        "(defun bad-rt () (recv-timeout 10))",
        "(defun bad-mon (p) (monitor p))",
        "(defun bad-nd () (node-listen \"127.0.0.1\" 9000))",
        "(defun bad-jit () (xa-jit-sandbox-stats))",
        "(defun bad-elf (p b) (xa-write-elf-raw p b))",
        "(defun bad-try (f) (xa-try f))",
        "(defun bad-e () (error \"boom\"))",
        "(defun bad-rv () (return-val 1))",
        "(defun bad-cr () (catch-return 1))",
        "(defun bad-f64v () (f64-vec-axpy nil nil nil))",
        "(data A (Dup)) (data B (Dup (x i64)))",
        "(defstruct CycA (b CycB)) (defstruct CycB (a CycA))",
        "(defun bad-let1 () (let ((x 1 2)) x))",
        "(defun bad-let2 () (let (x . 1) 0))",
        "(defun bad-let3 () (let ((x 1 (setq y 2))) x))",
        "(defun bad-let4 () (let* ((1 2)) 0))",
        "(defun bad-fut () (future 1))",
        "(defun bad-frc (x) (force x))",
        "(defun bad-futp (x) (futurep x))",
        "(defun bad-pmv (f v) (pmap-vec f v))",
        "(defun bad-pfold (f c i v) (pfold f c i v))",
        "(def bad-bare-let () let)",
        "(def bad-bare-parlet () par-let)",
        "(def f ((x i64)) i64 (+ x 1))",
        "(def g ((x f64)) f64 x)",
        "(def if (a b c) !io a)",
        "(def bad-ar1 ((x int)) -> int (fx+ x 2 3))",
        "(def bad-ar2 () (/ 100 5 2))",
        "(def bad-ar3 () (< 1 2 3))",
        "(def bad-ar4 (x) (car x x))",
        "(def bad-ar5 () (-))",
        "(def bad-ar6 (x) (fx- x 1 2))",
        "(def bad-ar7 (x) (put x 1))",
        "(def bad-ar8 () (make-map 1))",
        "(def bad-case-vec ((v i64-vec) (k symbol)) -> i64 (case k (quote (i64-vec-ref v 999)) (else 0)))",
        "(def bad-let-veclit ((v i64-vec)) -> i64 (let ((__xa_vec_lit (i64-vec-ref v 999))) __xa_vec_lit))",
        "(def bad-match-vec ((v i64-vec) (k symbol)) -> i64 (match k (quote (i64-vec-ref v 999))))",
        "(def bad-cond-vec ((v i64-vec) (quote bool)) -> i64 (cond (quote (i64-vec-ref v 999)) (t 0)))",
        "(let ((__xa_vec_lit (i64-vec-ref (i64-vec-make 1 0) 999))) __xa_vec_lit)",
        "(def bad-mgo-key (m k d) (map-get-or m k d))",
        "(def bad-go-key (m k d) (get-or m k d))",
        "(def bad-mgo-ar (m) (map-get-or m 'a))",
        "(def bad-vgo-ar (v) (vec-get-or v 0))",
        "(def bad-lho-ar (xs) (list-head-or xs))",
        "(def bad-pgo (p) (pvec-get-or p 0 -1))",
        "(def bad-tpl (s) (try-parse-lisp s))",
        "(def bad-ty-vec ((v (vec i64 str))) v)",
        "(def bad-ty-map ((m (map i64))) m)",
        "(def bad-ty-pvec ((p (pvec i64 str))) p)",
        "(def bad-ty-uvec ((v (!vec i64 str))) v)",
        "(def bad-ty-umap ((m (!map i64))) m)",
        "(def bad-ty-ulist ((xs (!list i64))) xs)",
        "(struct BadS (v (vec i64 str)))",
        "(data BadD (C (m (map i64))))"
    ],
    AllBadRej = xal_st_all_rejected_p(BadSrcs),
    P3 = xal_parse_lisp("(def ok-var (a) (list (+ a 1 2) (- a) (fx- a 1) (* a a a) (append a a a) (+) (list))) (def empty () nil) (def ok () (empty)) (def shadow (empty) empty) (defun ok-quote (op) (or (eq op 'defvar) (eq op 'setq))) (data (Opt a) (OEmpty) (OSome (v a))) (def unwrap-opt ((o (Opt a)) (d a)) -> a (match o ((OEmpty) d) ((OSome x) x))) (def ok-any ((x any) (v (vec any))) -> any x) (def ok-uniq ((v (!vec i64)) (m (!map str i64))) -> (!vec i64) v) (struct CBox (v (vec i64)) (m (map str i64)) (pv (pvec i64)) (pr (pair str i64)) (xs (list i64))) (def ok-ct ((v (!vec i64)) (m (!map str i64)) (pv (pvec i64)) (xs (list i64))) -> (pair str i64) (cons \"k\" (+ (map-get-or m \"a\" 0) (get-or m \"b\" 1) (vec-get-or v 0 2) (list-head-or xs 3))))"),
    R3 = case al_truthy(al_car(P3)) of
        true -> xal_verify_purity_loop(al_cdr(P3));
        false -> al_cons(nil, "parse")
    end,
    T3 = case (al_truthy(al_car(P3)) andalso al_truthy(al_car(R3))) of
        true ->
            {values, Ok, Lc, _Dc, _Lc} = xal_translate_program(al_cdr(P3), "ContainerParity"),
            case al_truthy(Ok) of
                true ->
                    case al_truthy(xal_str_contains_p(Lc, "aMapGetOr")) of
                        true ->
                            case al_truthy(xal_str_contains_p(Lc, "aMapGetOrList_remove_ne")) of
                                true ->
                                    case al_truthy(xal_str_contains_p(Lc, "aVecGetOr")) of
                                        true ->
                                            xal_str_contains_p(Lc, "aListHeadOr");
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
    FlBad = [
        "(def bad-fl () 1.5)",
        "(def bad-fl () -0.0)",
        "(def bad-fl () '(a 1e5))",
        "(def bad-fl () (list 2E-3 +1.25 1.0e+22))"
    ],
    FlOk = xal_parse_lisp("(def ok-fl () (list 'a.b 'e5 '1e '1. '.5 '1.2.3 '1/2 '0x1f 12 -7))"),
    FlRej = xal_st_all_parse_fail_p(FlBad),
    U8Bad = [
        ("(def bad-u8 () (string-length \"" ++ bytes_byte(255) ++ "\"))"),
        ("(def bad-u8 () (equal \"" ++ bytes_byte(254) ++ "\" \"" ++ bytes_byte(255) ++ "\"))"),
        ("(def bad-u8 () '|a" ++ bytes_byte(195) ++ "|)"),
        ("(def bad-u8 () \"" ++ bytes_byte(237) ++ bytes_byte(160) ++ bytes_byte(128) ++ "\")"),
        ("(def bad-u8 () \"" ++ bytes_byte(192) ++ bytes_byte(128) ++ "\")"),
        ("(def bad-u8 () \"" ++ bytes_byte(244) ++ bytes_byte(144) ++ bytes_byte(128) ++ bytes_byte(128) ++ "\")"),
        ("(law bad-u8 () (string-length \"" ++ bytes_byte(128) ++ "\") 3)")
    ],
    U8Rej = xal_st_all_parse_fail_p(U8Bad),
    U8Ok = xal_parse_lisp(("(def ok-u8 () (list \"" ++ bytes_byte(195) ++ bytes_byte(169) ++ "\" '|" ++ bytes_byte(240) ++ bytes_byte(159) ++ bytes_byte(152) ++ bytes_byte(128) ++ "|))")),
    Pass = case al_truthy(AllBadRej) of
        true ->
            case (not al_null(al_car(R3))) of
                true ->
                    case (not (T3 =:= nil orelse T3 =:= [])) of
                        true ->
                            case al_truthy(FlRej) of
                                true ->
                                    case al_truthy(U8Rej) of
                                        true ->
                                            ((not al_null(al_car(U8Ok))) andalso (not al_null(al_car(FlOk))));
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
    xal_st_report(
        "purity-refuses-defvar-setq",
        Pass,
        case al_truthy(Pass) of
            true -> ("rejected " ++ al_str(al_len(BadSrcs)) ++ " impure or unmodeled cases + float and " ++ al_str(al_len(U8Bad)) ++ " non-UTF-8 literals (fail closed); accepted quoted symbols and UTF-8 text");
            false -> "FAILED strict purity/validation check"
        end
    ).

%% Test whether an axiom name reported by `#print axioms` is one of the 3 standard Lean 4 kernel axioms.
% -spec xal_st_allowed_axiom_p(string()) -> boolean().
xal_st_allowed_axiom_p(A) ->
    ((A =:= "propext") orelse (A =:= "Classical.choice") orelse (A =:= "Quot.sound")).

%% Check one comma-separated `#print axioms` list against the allowlist, item by item.
% -spec xal_st_ax_items_ok_p(string(), integer(), integer()) -> boolean().
xal_st_ax_items_ok_p(S, I, N) ->
    case (I > N) of
        true -> true;
        false ->
            Comma = string_find(S, ",", I),
            Inside = ((Comma >= 0) andalso (Comma < N)),
            End = case al_truthy(Inside) of
                true -> Comma;
                false -> N
            end,
            Item = xal_trim_right(xal_trim_left_ws(S, I, End)),
            Nxt = case al_truthy(Inside) of
                true -> al_wrap((Comma + 1));
                false -> al_wrap((N + 1))
            end,
            case ((al_len(Item) > 0) andalso (not al_truthy(xal_st_allowed_axiom_p(Item)))) of
                true -> nil;
                false -> xal_st_ax_items_ok_p(S, Nxt, N)
            end
    end.

%% Drop leading ASCII whitespace from s[i..end) so a wrapped axiom list item compares cleanly.
% -spec xal_trim_left_ws(string(), integer(), integer()) -> string().
xal_trim_left_ws(S, I, End) ->
    case ((I < End) andalso
        ((al_at(S, I) =:= 32) orelse
            (al_at(S, I) =:= 10) orelse
            (al_at(S, I) =:= 13) orelse
            (al_at(S, I) =:= 9))) of
        true -> xal_trim_left_ws(S, al_wrap((I + 1)), End);
        false -> al_sub(S, I, End)
    end.

%% Walk every `depends on axioms: [...]` report in Lean output, enforcing the 3-axiom allowlist on each.
% -spec xal_st_axioms_allowed_loop(string(), integer()) -> boolean().
xal_st_axioms_allowed_loop(S, I) ->
    Hit = string_find(S, "depends on axioms: [", I),
    case (Hit < 0) of
        true -> true;
        false ->
            Lb = al_wrap((Hit + 20)),
            Rb = bytes_find_byte(S, Lb, 93),
            case (Rb < 0) of
                true -> nil;
                false -> case (not al_truthy(xal_st_ax_items_ok_p(S, Lb, Rb))) of
                    true -> nil;
                    false -> xal_st_axioms_allowed_loop(S, al_wrap((Rb + 1)))
                end
            end
    end.

%% Reject any sorryAx dependency, declaration-uses-sorry diagnostic, or compiler-trust escape hatch on either
%% stream, and hold every reported axiom to the same 3-axiom allowlist the proof harness enforces. `decide
%% +native` / `native_decide` discharge a goal by running compiled code and record it as a `<thm>._native.*`
%% axiom resting on `Lean.ofReduceBool` / `Lean.ofReduceNat`, and `Lean.trustCompiler` asks the kernel for the
%% same favour: a check that trusts the compiler is not a proof, so none may reach a PASS.
xal_st_no_sorry_ax_p(Out, Err) ->
    Both = (Out ++ "\n" ++ Err),
    case (not al_truthy(xal_str_contains_p(Both, "sorryAx"))) of
        true ->
            case (not al_truthy(xal_str_contains_p(Both, "uses 'sorry'"))) of
                true ->
                    case (not al_truthy(xal_str_contains_p(Both, "uses `sorry`"))) of
                        true ->
                            case (not al_truthy(xal_str_contains_p(Both, "native_decide"))) of
                                true ->
                                    case (not al_truthy(xal_str_contains_p(Both, "_native."))) of
                                        true ->
                                            case (not al_truthy(xal_str_contains_p(Both, "ofReduceBool"))) of
                                                true ->
                                                    case (not al_truthy(xal_str_contains_p(Both, "ofReduceNat"))) of
                                                        true ->
                                                            case (not al_truthy(xal_str_contains_p(Both, "trustCompiler"))) of
                                                                true ->
                                                                    xal_st_axioms_allowed_loop(Both, 0);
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

%% Confirms Lean kernel compilation produced zero `warning:` diagnostics on stdout or stderr.
xal_st_no_warn_p(Out, Err) ->
    ((not al_truthy(xal_str_contains_p(Out, "warning:"))) andalso
        (not al_truthy(xal_str_contains_p(Err, "warning:")))).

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

