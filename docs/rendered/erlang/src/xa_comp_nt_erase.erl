% [Alien pure view (erlang) | 69 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xa_nte_needed_p/1, xa_nte_name_code/2, xa_nte_opt/1, xa_nte_code/2, xa_nte_codes/3, xa_nte_union/2, xa_nte_dedupe/2, xa_nte_ftab/2, xa_nte_ftab_loop/3, xa_nte_st0/1, xa_nte_st0_loop/3, xa_nte_names/1, xa_nte_add_helpers/3, xa_nte_helpers/3, xa_nte_bind_names/2, xa_nte_known_p/3, xa_nte_kind_of/2, xa_nte_call_kind/3, xa_nte_guard_expr/4, xa_nte_call/3, xa_nte_expr/2, xa_nte_case_cls/3, xa_nte_cond_cls/3, xa_nte_cx_forget/2, xa_nte_forget_env/2, xa_nte_letstar_binds/3, xa_nte_cx_env_shad/3, xa_nte_let/2, xa_nte_let_binds/3, xa_nte_let_env/3, xa_nte_list/3, xa_nte_param_env/3, xa_nte_funs/6, xa_nte_unmark/1, xa_nte_unmark_list/2, xa_nte_cmod_with/3, xa_nte_syms/3, xa_nte_ref_syms/4, xa_nte_live_ord/5, xa_nte_live_ord_loop/5, xa_nte_drop_refined/2, xa_nte_drop_refined_loop/3, xa_nte_cmod/1, xa_nte_finish/1, xa_nte_finish_funs/2, xa_nte_code_left_p/1, xa_nte_ft_left/2, xa_nte_cast_left_p/2, xa_nte_fn_cast_left/2, xa_nte_assert_done/1, xa_nte_stage/5, xa_nte_valid_meta_p/1, xa_nte_lc_name_p/1, xa_nte_lc_names_p/1, xa_nte_clean_p/1, xa_nte_meta_names/2, xa_nte_strip_sigil/1, xa_nte_mentions_p/2, xa_nte_iface_t21_p/3, xa_nte_item_t21_p/2, xa_nte_item_names/2, xa_nte_chk_groups/5, xa_nte_has_units_p/1, xa_nte_items/1, xa_nte_has_t21_marker_p/1, xa_nte_user_spell/1, xa_nte_spell_list/2, xa_nte_rw_items/2, xa_nte_rw_items_loop/3]).

%% True when stypes `st` declares at least one newtype, so the module needs erasure.
xa_nte_needed_p(St) ->
    ((not (St =:= nil orelse St =:= [])) andalso (not al_null(xa_sb_get_val(" ?nt", St)))).

%% Erased base code of newtype `n`, following its resolved raw base (`any` when unknown).
xa_nte_name_code(N, St) ->
    Rep = xa_nt_rep(N, St),
    case (Rep =:= nil orelse Rep =:= []) of
        true -> 0;
        false -> xa_nte_code(xa_norm_type_in(al_car(Rep), St, true, nil, true), St)
    end.

%% Nullable form of an erased code, mirroring `xa-norm-opt-type-in`.
xa_nte_opt(C) ->
    case ((C =:= 0) orelse (C =:= "bool") orelse (C =:= "list")) of
        true -> C;
        false -> case (C =:= 1) of
            true -> "opt:i64";
            false -> case (is_list(C) andalso al_truthy(xa_typ_is_opt_p(C))) of
                true -> C;
                false -> case is_list(C) of
                    true -> ("opt:" ++ C);
                    false -> C
                end
            end
        end
    end.

%% Erases one code: nominal strings, their nullable strings and every member of compound descriptors.
xa_nte_code(C, St) ->
    case al_truthy(xa_nt_code_p(C)) of
        true -> xa_nte_name_code(xa_nt_code_name(C), St);
        false -> case (is_list(C) andalso (al_len(C) > 7) andalso al_truthy(string_eq_at(C, 0, "opt:nt:"))) of
            true -> xa_nte_opt(al_car(xa_nte_codes([al_sub(C, 4, al_len(C))], St, nil)));
            false -> case ((is_list(C) andalso C =/= []) andalso ((al_car(C) =:= 'or') orelse (al_car(C) =:= 'or-inf'))) of
                true -> xa_nte_union(al_car(C), xa_nte_codes(al_cdr(C), St, nil));
                false -> case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= opt)) of
                    true -> al_cons(opt, al_car(xa_nte_codes([al_cdr(C)], St, nil)));
                    false -> case (is_list(C) andalso C =/= []) of
                        true -> xa_nte_codes(C, St, nil);
                        false -> C
                    end
                end
            end
        end
    end.

%% Erases each code of a list, keeping an improper tail.
xa_nte_codes(Xs, St, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, xa_nte_code(Xs, St));
            false -> xa_nte_codes(al_cdr(Xs), St, al_cons(xa_nte_code(al_car(Xs), St), Acc))
        end
    end.

%% Re-normalizes an erased union: duplicates merge, an `any` member widens to `any`, one member stands alone.
xa_nte_union(Hd, Ms) ->
    U = xa_nte_dedupe(Ms, nil),
    case (not al_null(member(0, U))) of
        true -> 0;
        false -> case (U =:= nil orelse U =:= []) of
            true -> 0;
            false -> case al_null(al_cdr(U)) of
                true -> al_car(U);
                false -> al_cons(Hd, U)
            end
        end
    end.

%% Members of `ms` without duplicates, in first-occurrence order.
xa_nte_dedupe(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(member(al_car(Ms), Acc)) of
            true -> xa_nte_dedupe(al_cdr(Ms), Acc);
            false -> xa_nte_dedupe(al_cdr(Ms), al_cons(al_car(Ms), Acc))
        end
    end.

%% Erases the codes of every function-type entry `(params . ret)` of a table.
xa_nte_ftab(Ft, St) ->
    case (Ft =:= nil orelse Ft =:= []) of
        true -> Ft;
        false -> xa_nte_ftab_loop(maps:keys(Ft), Ft, St)
    end.

%% Loop of `xa-nte-ftab` over the table's keys.
xa_nte_ftab_loop(Ks, Ft, St) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ft;
        false ->
            E = maps:get(al_car(Ks), Ft, nil),
            xa_nte_ftab_loop(
                al_cdr(Ks),
                case (is_list(E) andalso E =/= []) of
                    true -> al_put(Ft, al_car(Ks), xa_nte_code(E, St));
                    false -> Ft
                end,
                St
            )
    end.

%% Erases the struct and ADT field codes of stypes (`struct:<n>`, `data:<n>`) and marks the module erased.
xa_nte_st0(St) ->
    xa_sb_put(" ?nt_erased", true, xa_nte_st0_loop(maps:keys(St), St, St)).

%% Loop of `xa-nte-st0`; codes are read through the unerased table `st0`.
xa_nte_st0_loop(Ks, St, St0) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false ->
            K = al_car(Ks),
            xa_nte_st0_loop(
                al_cdr(Ks),
                case (is_list(K) andalso
                    (al_truthy(string_eq_at(K, 0, "struct:")) orelse al_truthy(string_eq_at(K, 0, "data:")))) of
                    true -> al_put(St, K, xa_nte_code(maps:get(K, St, nil), St0));
                    false -> St
                end,
                St0
            )
    end.

%% Newtype names recorded in stypes.
xa_nte_names(St) ->
    Ns = xa_sb_get_val(" ?nt_names", St),
    case (is_list(Ns) andalso Ns =/= []) of
        true -> Ns;
        false -> nil
    end.

%% Adds the four helpers of newtype `n` to helper map `hm` as `name -> (kind n code raw)`.
xa_nte_add_helpers(N, St, Hm) ->
    M = xa_sb_get_val((" ?ntmeta:" ++ N), St),
    Rep = xa_nt_rep(N, St),
    Fld = al_nth(4, M),
    Code = xa_nte_name_code(N, St),
    Raw = al_car(Rep),
    Mp = xa_split_mod_prefix(N),
    H1 = al_put(Hm, (al_car(Mp) ++ ("make-" ++ al_cdr(Mp))), [mk, N, Code, Raw]),
    H2 = al_put(H1, (N ++ ("-" ++ Fld)), [acc, N, Code, Raw]),
    H3 = al_put(H2, (N ++ ("-with-" ++ Fld)), [with, N, Code, Raw]),
    case al_truthy(al_nth(2, Rep)) of
        true -> H3;
        false -> al_put(H3, (N ++ "-p"), [pred, N, Code, Raw])
    end.

%% Helper map of every newtype in stypes.
xa_nte_helpers(Ns, St, Hm) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Hm;
        false -> xa_nte_helpers(al_cdr(Ns), St, xa_nte_add_helpers(al_car(Ns), St, Hm))
    end.

%% Adds the names a binding list or parameter list binds.
xa_nte_bind_names(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false -> case (is_atom(Bs) andalso (not (Bs =:= nil orelse Bs =:= []))) of
            true -> al_put(Acc, string:lowercase(al_str(Bs)), true);
            false -> case al_null((is_list(Bs) andalso Bs =/= [])) of
                true -> Acc;
                false -> case (is_atom(al_car(Bs)) andalso (not al_null(al_car(Bs)))) of
                    true -> xa_nte_bind_names(al_cdr(Bs), al_put(Acc, string:lowercase(al_str(al_car(Bs))), true));
                    false -> case (al_pairp(al_car(Bs)) andalso
                        is_atom(al_car(al_car(Bs))) andalso
                        (not al_null(al_car(al_car(Bs))))) of
                        true -> xa_nte_bind_names(al_cdr(Bs), al_put(Acc, string:lowercase(al_str(al_car(al_car(Bs)))), true));
                        false -> xa_nte_bind_names(al_cdr(Bs), Acc)
                    end
                end
            end
        end
    end.

%% True when expression `e` (already erased) statically has base kind `code` in context `cx`
%% (`(hm ft st pcodes lenv notc)`): literals, typed parameters, guard forms, known builtin and user results.
xa_nte_known_p(E, Code, Cx) ->
    ((Code =:= 0) orelse (xa_nte_kind_of(E, Cx) =:= Code)).

%% Statically known base kind of an erased expression, or nil: fixnum, f64 and string literals (a BigInt literal
%% is not a fixnum), variables of the kind environment, guard forms, and known builtin and user results.
xa_nte_kind_of(E, Cx) ->
    case is_float(E) of
        true -> "f64";
        false -> case is_number(E) of
            true -> case al_truthy(xa_fixnum_fits(E)) of
                true -> 1;
                false -> nil
            end;
            false -> case is_list(E) of
                true -> "str";
                false -> case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
                    true -> xa_sb_get_val(string:lowercase(al_str(E)), al_nth(4, Cx));
                    false -> case al_null((is_list(E) andalso E =/= [])) of
                        true -> nil;
                        false -> case al_null(is_atom(al_car(E))) of
                            true -> nil;
                            false -> case ((al_str(al_car(E)) =:= "quote") andalso
                                al_pairp(al_cdr(E)) andalso
                                (is_number(al_nth(1, E)) orelse is_float(al_nth(1, E)) orelse is_list(al_nth(1, E)))) of
                                true -> xa_nte_kind_of(al_nth(1, E), Cx);
                                false -> case (al_str(al_car(E)) =:= "quote") of
                                    true -> nil;
                                    false -> xa_nte_call_kind(string:lowercase(al_str(al_car(E))), E, Cx)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Call arm of `xa-nte-kind-of`: a guard identity, a user function or builtin result code.
xa_nte_call_kind(Hn, E, Cx) ->
    Fe = xa_sb_get_val(Hn, al_nth(1, Cx)),
    case (Hn =:= "__xa_ntguard") of
        true -> al_nth(1, E);
        false -> case al_truthy(xa_sb_has_p(Hn, al_nth(6, Cx))) of
            true -> nil;
            false -> case (is_list(Fe) andalso Fe =/= []) of
                true -> case (al_cdr(Fe) =:= 0) of
                    true -> nil;
                    false -> al_cdr(Fe)
                end;
                false -> case (not al_null(xa_sb_get_val(Hn, al_nth(0, Cx)))) of
                    true -> nil;
                    false -> Bt = xa_typ_builtin_ret(xa_bi_name(Hn), xa_list_len(al_cdr(E))),
                    case ((Bt =:= 0) orelse (is_list(Bt) andalso Bt =/= [])) of
                        true -> nil;
                        false -> Bt
                    end
                end
            end
        end
    end.

%% Guard identity for an erased helper operand: the operand itself when its kind is known, else a let-bound
%% representation test raising the AIR entry-guard error.
xa_nte_guard_expr(E, Code, Raw, Cx) ->
    case al_truthy(xa_nte_known_p(E, Code, Cx)) of
        true -> E;
        false ->
            G = al_sym("__xa_ntg"),
            [
                '__xa_ntguard',
                Code,
                [
                    'let',
                    [[G, E]],
                    ['if', xa_nt_rep_test(G, Raw, al_nth(2, Cx)), G, ['__xa_b_error', "Runtime type error\n"]]
                ]
            ]
    end.

%% Rewrites one helper call (exact arity) into its guard identity, or nil to keep the call.
xa_nte_call(H, Args, Cx) ->
    Kind = al_nth(0, H),
    Code = al_nth(2, H),
    Raw = al_nth(3, H),
    N = xa_list_len(Args),
    case ((Kind =:= mk) andalso (N =:= 1)) of
        true -> xa_nte_guard_expr(al_car(Args), Code, Raw, Cx);
        false -> case ((Kind =:= acc) andalso (N =:= 1)) of
            true -> xa_nte_guard_expr(al_car(Args), Code, Raw, Cx);
            false -> case ((Kind =:= with) andalso (N =:= 2)) of
                true -> U = xa_nte_guard_expr(al_car(Args), Code, Raw, Cx),
                V = xa_nte_guard_expr(al_nth(1, Args), Code, Raw, Cx),
                case (is_atom(U) orelse is_number(U) orelse is_list(U)) of
                    true -> V;
                    false -> ['let', [[al_sym("__xa_ntu0"), U]], V]
                end;
                false -> case ((Kind =:= pred) andalso (N =:= 1)) of
                    true -> A = al_car(Args),
                    case (is_atom(A) andalso (not (A =:= nil orelse A =:= []))) of
                        true -> xa_nt_rep_test(A, Raw, al_nth(2, Cx));
                        false -> ['let', [[al_sym("__xa_ntg"), A]], xa_nt_rep_test(al_sym("__xa_ntg"), Raw, al_nth(2, Cx))]
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Erases one expression: casts vanish, unshadowed helper calls become guard identities, quoted data, vector literals,
%% and `case` datum keys are kept verbatim, and `cond` clauses are erased element by element.
xa_nte_expr(E, Cx) ->
    case al_null((is_list(E) andalso E =/= [])) of
        true -> E;
        false -> case al_null(is_atom(al_car(E))) of
            true -> xa_nte_list(E, Cx, nil);
            false -> case al_null(al_car(E)) of
                true -> xa_nte_list(E, Cx, nil);
                false -> Hn = string:lowercase(al_str(al_car(E))),
                case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> E;
                    false -> case (al_truthy(xa_nt_cast_head_p(Hn)) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_pairp(al_cdr(al_cdr(E)))) of
                        true -> xa_nte_expr(al_nth(2, E), Cx);
                        false -> case ((Hn =:= "case") andalso al_pairp(al_cdr(E))) of
                            true -> [al_car(E) | al_cons(al_car(xa_nte_list([al_nth(1, E)], Cx, nil)), xa_nte_case_cls(al_cdr(al_cdr(E)), Cx, nil))];
                            false -> case (Hn =:= "cond") of
                                true -> al_cons(al_car(E), xa_nte_cond_cls(al_cdr(E), Cx, nil));
                                false -> case ((Hn =:= "let") andalso
                                    al_pairp(al_cdr(E)) andalso
                                    al_truthy(xa_asm_proper_list_p(al_nth(1, E)))) of
                                    true -> xa_nte_let(E, Cx);
                                    false -> case ((Hn =:= "let*") andalso
                                        al_pairp(al_cdr(E)) andalso
                                        al_truthy(xa_asm_proper_list_p(al_nth(1, E)))) of
                                        true -> R = xa_nte_letstar_binds(al_nth(1, E), Cx, nil),
                                        [al_car(E) | al_cons(al_car(R), xa_nte_list(al_cdr(al_cdr(E)), al_cdr(R), nil))];
                                        false -> case (al_truthy(xa_str_in(Hn, "lambda", "fn-lambda")) andalso al_pairp(al_cdr(E))) of
                                            true -> [al_car(E) | al_cons(al_nth(1, E), xa_nte_list(al_cdr(al_cdr(E)), xa_nte_cx_forget(Cx, al_nth(1, E)), nil))];
                                            false -> case (al_truthy(xa_str_in(Hn, "mv-let", "bind", "multiple-value-bind")) andalso
                                                al_pairp(al_cdr(E)) andalso
                                                al_pairp(al_cdr(al_cdr(E)))) of
                                                true -> [al_car(E) | [al_nth(1, E) | al_cons(al_car(xa_nte_list([al_nth(2, E)], Cx, nil)), xa_nte_list(al_cdr(al_cdr(al_cdr(E))), xa_nte_cx_forget(Cx, al_nth(1, E)), nil))]];
                                                false -> H = xa_sb_get_val(Hn, al_nth(0, Cx)),
                                                Args = xa_nte_list(al_cdr(E), Cx, nil),
                                                R_1 = case ((is_list(H) andalso H =/= []) andalso al_null(xa_sb_has_p(Hn, al_nth(6, Cx)))) of
                                                    true -> xa_nte_call(H, Args, Cx);
                                                    false -> nil
                                                end,
                                                case (R_1 =:= nil orelse R_1 =:= []) of
                                                    true -> al_cons(al_car(E), Args);
                                                    false -> R_1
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

%% Erases `case` clause bodies while keeping each clause's datum key head verbatim.
xa_nte_case_cls(Cls, Cx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xa_rev_prepend(Acc, Cls);
            false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xa_asm_proper_list_p(al_car(Cls)))) of
                true -> xa_nte_case_cls(
                    al_cdr(Cls),
                    Cx,
                    al_cons(al_cons(al_car(al_car(Cls)), xa_nte_list(al_cdr(al_car(Cls)), Cx, nil)), Acc)
                );
                false -> xa_nte_case_cls(al_cdr(Cls), Cx, al_cons(al_car(Cls), Acc))
            end
        end
    end.

%% Erases each test and body expression of `cond` clauses without treating the clause pair as a call.
xa_nte_cond_cls(Cls, Cx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xa_rev_prepend(Acc, Cls);
            false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xa_asm_proper_list_p(al_car(Cls)))) of
                true -> xa_nte_cond_cls(al_cdr(Cls), Cx, al_cons(xa_nte_list(al_car(Cls), Cx, nil), Acc));
                false -> xa_nte_cond_cls(al_cdr(Cls), Cx, al_cons(al_car(Cls), Acc))
            end
        end
    end.

%% Context `cx` with the names a binder list binds removed from the kind environment and added to lexical shadows.
xa_nte_cx_forget(Cx, Bs) ->
    Env = xa_nte_forget_env(maps:keys(xa_nte_bind_names(Bs, #{})), al_nth(4, Cx)),
    Shad = xa_nte_bind_names(Bs, al_nth(6, Cx)),
    [al_nth(0, Cx), al_nth(1, Cx), al_nth(2, Cx), al_nth(3, Cx), Env, al_nth(5, Cx), Shad].

%% Removes every name of `ns` from kind environment `env`.
xa_nte_forget_env(Ns, Env) ->
    case ((Ns =:= nil orelse Ns =:= []) orelse (Env =:= nil orelse Env =:= [])) of
        true -> Env;
        false -> xa_nte_forget_env(al_cdr(Ns), maps:remove(al_car(Ns), Env))
    end.

%% Erases `let*` bindings in order, each initializer seeing the kinds and shadows of earlier binders; returns
%% `(bindings . cx)` with the body context.
xa_nte_letstar_binds(Bs, Cx, Acc) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> al_cons(xa_rev_prepend(Acc, Bs), Cx);
        false -> case (al_pairp(al_car(Bs)) andalso al_truthy(xa_asm_proper_list_p(al_car(Bs)))) of
            true -> B = al_cons(al_car(al_car(Bs)), xa_nte_list(al_cdr(al_car(Bs)), Cx, nil)),
            Nenv = xa_nte_let_env([B], al_nth(4, Cx), Cx),
            Nshad = xa_nte_bind_names([B], al_nth(6, Cx)),
            xa_nte_letstar_binds(al_cdr(Bs), xa_nte_cx_env_shad(Cx, Nenv, Nshad), al_cons(B, Acc));
            false -> xa_nte_letstar_binds(al_cdr(Bs), Cx, al_cons(al_car(Bs), Acc))
        end
    end.

%% Context `cx` with updated kind environment `env` and lexical shadow set `shad`.
xa_nte_cx_env_shad(Cx, Env, Shad) ->
    [al_nth(0, Cx), al_nth(1, Cx), al_nth(2, Cx), al_nth(3, Cx), Env, al_nth(5, Cx), Shad].

%% Erases a `let`, recording each binder's known base kind and lexical shadow for the body.
xa_nte_let(E, Cx) ->
    Bs = xa_nte_let_binds(al_nth(1, E), Cx, nil),
    Lenv = xa_nte_let_env(Bs, al_nth(4, Cx), Cx),
    Shad = xa_nte_bind_names(Bs, al_nth(6, Cx)),
    Cx2 = [al_nth(0, Cx), al_nth(1, Cx), al_nth(2, Cx), al_nth(3, Cx), Lenv, al_nth(5, Cx), Shad],
    [al_car(E) | al_cons(Bs, xa_nte_list(al_cdr(al_cdr(E)), Cx2, nil))].

%% Erased binding list of a `let`.
xa_nte_let_binds(Bs, Cx, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Bs)) andalso al_truthy(xa_asm_proper_list_p(al_car(Bs)))) of
            true -> xa_nte_let_binds(
                al_cdr(Bs),
                Cx,
                al_cons(al_cons(al_car(al_car(Bs)), xa_nte_list(al_cdr(al_car(Bs)), Cx, nil)), Acc)
            );
            false -> xa_nte_let_binds(al_cdr(Bs), Cx, al_cons(al_car(Bs), Acc))
        end
    end.

%% Kind environment after a `let`: rebound names are forgotten, then two-element bindings whose erased initializer
%% has a statically known base kind (literal, guard, typed result) are recorded.
xa_nte_let_env(Bs, Env, Cx) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Env;
        false -> case (al_pairp(al_car(Bs)) andalso
            is_atom(al_car(al_car(Bs))) andalso
            (not al_null(al_car(al_car(Bs))))) of
            true -> Nm = string:lowercase(al_str(al_car(al_car(Bs)))),
            Init = case (al_pairp(al_cdr(al_car(Bs))) andalso al_null(al_cdr(al_cdr(al_car(Bs))))) of
                true -> al_nth(1, al_car(Bs));
                false -> nil
            end,
            K0 = case (al_pairp(al_cdr(al_car(Bs))) andalso al_null(al_cdr(al_cdr(al_car(Bs))))) of
                true -> xa_nte_kind_of(Init, Cx);
                false -> nil
            end,
            K = case (K0 =:= 0) of
                true -> nil;
                false -> K0
            end,
            xa_nte_let_env(
                al_cdr(Bs),
                case (K =:= nil orelse K =:= []) of
                    true ->
                        case (Env =:= nil orelse Env =:= []) of
                            true -> Env;
                            false -> maps:remove(Nm, Env)
                        end;
                    false ->
                        al_put(case (Env =:= nil orelse Env =:= []) of
                    true -> #{};
                    false -> Env
                end, Nm, K)
                end,
                Cx
            );
            false -> xa_nte_let_env(al_cdr(Bs), Env, Cx)
        end
    end.

%% Erases each element of a list, keeping an improper tail.
xa_nte_list(Xs, Cx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, Xs);
            false -> xa_nte_list(al_cdr(Xs), Cx, al_cons(xa_nte_expr(al_car(Xs), Cx), Acc))
        end
    end.

%% Parameter kind environment `name -> erased code` of one function from its parameter list and erased codes.
xa_nte_param_env(Ps, Codes, Acc) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_null((is_list(Codes) andalso Codes =/= []))) of
        true -> Acc;
        false -> P = al_car(Ps),
        Nm = case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
            true -> string:lowercase(al_str(P));
            false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                true -> string:lowercase(al_str(al_car(P)));
                false -> nil
            end
        end,
        xa_nte_param_env(
            al_cdr(Ps),
            al_cdr(Codes),
            case ((Nm =:= nil orelse Nm =:= []) orelse (al_car(Codes) =:= 0)) of
                true -> Acc;
                false -> al_put(Acc, Nm, al_car(Codes))
            end
        )
    end.

%% Erases the bodies of every function in `names` (the record's slot 3 holds its body forms).
xa_nte_funs(Names, Funs, Hm, Ft, St, Notc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Funs;
        false ->
            Frec = xa_sb_get_val(al_car(Names), Funs),
            case (al_null((is_list(Frec) andalso Frec =/= [])) orelse
                al_null(al_pairp(al_cdr(al_cdr(al_cdr(Frec)))))) of
                true -> xa_nte_funs(al_cdr(Names), Funs, Hm, Ft, St, Notc);
                false ->
                    Fe = xa_sb_get_val(al_car(Names), Ft),
                    Penv = xa_nte_param_env(
                        al_nth(2, Frec),
                        case (is_list(Fe) andalso Fe =/= []) of
                            true -> al_car(Fe);
                            false -> nil
                        end,
                        #{}
                    ),
                    Shad = xa_nte_bind_names(al_nth(2, Frec), #{}),
                    Cx = [Hm, Ft, St, nil, Penv, Notc, Shad],
                    Nbody = xa_nte_list(al_nth(3, Frec), Cx, nil),
                    Nrec = [al_nth(0, Frec) | [al_nth(1, Frec) | [al_nth(2, Frec) | al_cons(Nbody, al_cdr(al_cdr(al_cdr(al_cdr(Frec)))))]]],
                    xa_nte_funs(al_cdr(Names), al_put(Funs, al_car(Names), Nrec), Hm, Ft, St, Notc)
            end
    end.

%% Replaces the `__xa_ntguard` markers the rewriting left with their plain guard expressions.
xa_nte_unmark(E) ->
    case al_null((is_list(E) andalso E =/= [])) of
        true -> E;
        false -> case (is_atom(al_car(E)) andalso (al_str(al_car(E)) =:= "quote")) of
            true -> E;
            false -> case (is_atom(al_car(E)) andalso (al_str(al_car(E)) =:= "__xa_ntguard")) of
                true -> xa_nte_unmark(al_nth(2, E));
                false -> xa_nte_unmark_list(E, nil)
            end
        end
    end.

%% List loop of `xa-nte-unmark`.
xa_nte_unmark_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, Xs);
            false -> xa_nte_unmark_list(al_cdr(Xs), al_cons(xa_nte_unmark(al_car(Xs)), Acc))
        end
    end.

%% Erases a module whose stypes declare newtypes: tables, fixed-parameter codes, function bodies and top-level
%% forms; sets ` ?nt_erased`. `ft` and `st` are the tables to erase and store.
xa_nte_cmod_with(Mod, Ft, St) ->
    Hm = xa_nte_helpers(xa_nte_names(St), St, #{}),
    Notc = (not al_null(xa_nth_safe(6, xa_cmod_cflags(Mod)))),
    Keep = case al_truthy(xa_cmod_contracts_p(Mod)) of true -> true; false -> nil end,
    Hm2 = case al_truthy(Keep) of
        true -> xa_nte_drop_refined(Hm, St);
        false -> Hm
    end,
    Ft1 = xa_nte_ftab(Ft, St),
    Funs = xa_nte_funs(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), Hm2, Ft1, St, Notc),
    Tops = xa_cmod_xcmtops(Mod),
    Ntops = case (Tops =:= nil orelse Tops =:= []) of
        true -> Tops;
        false -> xa_nte_list(Tops, [Hm2, Ft1, St, nil, #{}, Notc, #{}], nil)
    end,
    Pfx = xa_cmod_xcmobjpfx(Mod),
    Ord = case (is_list(Pfx) andalso (al_len(Pfx) > 0)) of
        true -> xa_cmod_xcmfunord(Mod);
        false -> xa_nte_live_ord(xa_cmod_xcmfunord(Mod), Funs, Hm2, Ntops, xa_cmod_xcmexports(Mod))
    end,
    V = al_cdr(al_cdr(al_cdr(Mod))),
    Fix = xa_cmod_xcmfixparams(Mod),
    Mod1 = xa_cmod_with_v(
        Mod,
        al_put(al_put(al_put(al_put(V, 0, Funs), 1, Ord), 4, Ntops), 17, case (Fix =:= nil orelse Fix =:= []) of
            true -> Fix;
            false -> xa_nte_code(Fix, St)
        end)
    ),
    xa_cmod_set_typtbl(Mod1, [Ft1, xa_nte_st0(St)]).

%% Adds every symbol name occurring in the forms of proper list `cur` (quoted data skipped) to set `acc`, keeping
%% the pending list tails on `stk` so a nested list costs one cons instead of one per element.
xa_nte_syms(Cur, Stk, Acc) ->
    case (not (is_list(Cur) andalso Cur =/= [])) of
        true ->
            case (Stk =:= nil orelse Stk =:= []) of
                true -> Acc;
                false -> xa_nte_syms(al_car(Stk), al_cdr(Stk), Acc)
            end;
        false ->
            E = al_car(Cur),
            case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
                true -> xa_nte_syms(al_cdr(Cur), Stk, al_put(Acc, string:lowercase(al_str(E)), true));
                false -> case al_null((is_list(E) andalso E =/= [])) of
                    true -> xa_nte_syms(al_cdr(Cur), Stk, Acc);
                    false -> case (is_atom(al_car(E)) andalso (al_str(al_car(E)) =:= "quote")) of
                        true -> xa_nte_syms(al_cdr(Cur), Stk, Acc);
                        false -> case al_truthy(xa_asm_proper_list_p(E)) of
                            true -> xa_nte_syms(
                                E,
                                case al_null(al_cdr(Cur)) of
                                    true -> Stk;
                                    false -> al_cons(al_cdr(Cur), Stk)
                                end,
                                Acc
                            );
                            false -> xa_nte_syms(al_cdr(Cur), Stk, Acc)
                        end
                    end
                end
            end
    end.

%% Symbols referenced by the bodies of the non-helper functions of `names`.
xa_nte_ref_syms(Names, Funs, Hm, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Frec = xa_sb_get_val(al_car(Names), Funs),
            xa_nte_ref_syms(
                al_cdr(Names),
                Funs,
                Hm,
                case (al_truthy(xa_sb_has_p(al_car(Names), Hm)) orelse al_null((is_list(Frec) andalso Frec =/= []))) of
                    true -> Acc;
                    false -> xa_nte_syms([al_nth(3, Frec)], nil, Acc)
                end
            )
    end.

%% Function order without the erased helpers nothing references any more (exported helpers stay), so an erased
%% program carries no dead wrapper functions.
xa_nte_live_ord(Names, Funs, Hm, Tops, Exps) ->
    Refs = xa_nte_ref_syms(Names, Funs, Hm, xa_nte_syms([Tops], nil, #{})),
    xa_nte_live_ord_loop(Names, Hm, Refs, Exps, nil).

%% Filter loop of `xa-nte-live-ord`.
xa_nte_live_ord_loop(Names, Hm, Refs, Exps, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_sb_has_p(al_car(Names), Hm)) andalso
            al_null(xa_sb_has_p(al_car(Names), Refs)) andalso
            al_null(member(al_car(Names), Exps))) of
            true -> xa_nte_live_ord_loop(al_cdr(Names), Hm, Refs, Exps, Acc);
            false -> xa_nte_live_ord_loop(al_cdr(Names), Hm, Refs, Exps, al_cons(al_car(Names), Acc))
        end
    end.

%% Drops the helpers of refined newtypes from the rewrite map, so under `--check-contracts` they stay calls.
xa_nte_drop_refined(Hm, St) ->
    xa_nte_drop_refined_loop(maps:keys(Hm), Hm, St).

%% Loop of `xa-nte-drop-refined`.
xa_nte_drop_refined_loop(Ks, Hm, St) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Hm;
        false ->
            H = maps:get(al_car(Ks), Hm, nil),
            M = xa_sb_get_val((" ?ntmeta:" ++ al_nth(1, H)), St),
            xa_nte_drop_refined_loop(
                al_cdr(Ks),
                case ((is_list(M) andalso M =/= []) andalso
                    (not al_null(al_nth(5, M))) andalso
                    (not (al_nth(0, H) =:= pred))) of
                    true -> maps:remove(al_car(Ks), Hm);
                    false -> Hm
                end,
                St
            )
    end.

%% Erases `mod` once (idempotent through ` ?nt_erased`); a module without newtypes is returned unchanged.
xa_nte_cmod(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case (al_null(xa_nte_needed_p(St)) orelse al_truthy(xa_sb_has_p(" ?nt_erased", St))) of
        true -> Mod;
        false -> xa_nte_finish(xa_nte_cmod_with(Mod, al_car(Tt), St))
    end.

%% Removes the internal guard markers from the erased module's function bodies and top-level forms.
xa_nte_finish(Mod) ->
    Funs = xa_nte_finish_funs(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod)),
    Tops = xa_cmod_xcmtops(Mod),
    V = al_cdr(al_cdr(al_cdr(Mod))),
    xa_cmod_with_v(
        Mod,
        al_put(al_put(V, 0, Funs), 4, case (Tops =:= nil orelse Tops =:= []) of
            true -> Tops;
            false -> xa_nte_unmark_list(Tops, nil)
        end)
    ).

%% Loop of `xa-nte-finish` over function records.
xa_nte_finish_funs(Names, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Funs;
        false ->
            Frec = xa_sb_get_val(al_car(Names), Funs),
            xa_nte_finish_funs(
                al_cdr(Names),
                case ((is_list(Frec) andalso Frec =/= []) andalso al_pairp(al_cdr(al_cdr(al_cdr(Frec))))) of
                    true -> al_put(Funs, al_car(Names), [al_nth(0, Frec) | [al_nth(1, Frec) | [al_nth(2, Frec) | al_cons(xa_nte_unmark_list(al_nth(3, Frec), nil), al_cdr(al_cdr(al_cdr(al_cdr(Frec)))))]]]);
                    false -> Funs
                end
            )
    end.

%% True when a code tree still holds a nominal code.
xa_nte_code_left_p(C) ->
    xa_nt_code_has_nt_p(C).

%% First function-type entry of `ks` that still holds a nominal code, or nil.
xa_nte_ft_left(Ks, Ft) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xa_nte_code_left_p(maps:get(al_car(Ks), Ft, nil))) of
            true -> al_car(Ks);
            false -> xa_nte_ft_left(al_cdr(Ks), Ft)
        end
    end.

%% True when a form of proper list `cur` still holds a cast (quoted data skipped); pending list tails wait on `stk`,
%% so the walk conses once per nested list and converts each head symbol to a string once.
xa_nte_cast_left_p(Cur, Stk) ->
    case (not (is_list(Cur) andalso Cur =/= [])) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> nil;
            false -> xa_nte_cast_left_p(al_car(Stk), al_cdr(Stk))
        end;
        false -> case al_null(al_pairp(al_car(Cur))) of
            true -> xa_nte_cast_left_p(al_cdr(Cur), Stk);
            false -> E = al_car(Cur),
            Hs = case (is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> al_str(al_car(E));
                false -> nil
            end,
            case (Hs =:= "quote") of
                true -> xa_nte_cast_left_p(al_cdr(Cur), Stk);
                false -> case (al_truthy(Hs) andalso al_truthy(xa_nt_cast_head_p(Hs))) of
                    true -> true;
                    false -> case al_truthy(xa_asm_proper_list_p(E)) of
                        true -> xa_nte_cast_left_p(
                            E,
                            case al_null(al_cdr(Cur)) of
                                true -> Stk;
                                false -> al_cons(al_cdr(Cur), Stk)
                            end
                        );
                        false -> xa_nte_cast_left_p(al_cdr(Cur), Stk)
                    end
                end
            end
        end
    end.

%% First function of `names` whose body still holds a cast, or nil.
xa_nte_fn_cast_left(Names, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Frec = xa_sb_get_val(al_car(Names), Funs),
            case (is_list(Frec) andalso Frec =/= []) of
                true ->
                    xa_nte_cast_left_p([al_nth(3, Frec)], nil);
                false -> nil
            end
        end) of
            true -> al_car(Names);
            false -> xa_nte_fn_cast_left(al_cdr(Names), Funs)
        end
    end.

%% Fails the build when a module with newtypes reaches a representation consumer unerased, or when any nominal
%% code or cast survived erasure.
xa_nte_assert_done(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case al_null(xa_nte_needed_p(St)) of
        true -> Mod;
        false -> case al_null(xa_sb_has_p(" ?nt_erased", St)) of
            true -> error("Internal error: newtype erasure did not run");
            false -> Fl = case (Ft =:= nil orelse Ft =:= []) of
                true -> nil;
                false -> xa_nte_ft_left(maps:keys(Ft), Ft)
            end,
            Cl = xa_nte_fn_cast_left(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod)),
            case (not (Fl =:= nil orelse Fl =:= [])) of
                true -> error(("Internal error: newtype code nt:" ++ (Fl ++ " survived erasure")));
                false -> case (not (Cl =:= nil orelse Cl =:= [])) of
                    true -> error(("Internal error: newtype code nt:" ++ (Cl ++ " survived erasure")));
                    false -> Mod
                end
            end
        end
    end.

%% Shared frontend tail: with no newtype, today's `-O2` precheck, transforms and type pass byte for byte; with one,
%% nominal checks and erasure first, then a rebuilt `-O2` table, the `-O2` steps on the erased module and the
%% final type pass. Returns `(module . deferred-check)` like `xa-air-prep-cmod-tail`.
% !caps: (!jit !try)
xa_nte_stage(Mod1c, Mres0, O2, PreDone, DeferGtyp) ->
    Tt = xa_cmod_typtbl(Mod1c),
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case al_null(xa_nte_needed_p(St)) of
        true ->
            Mod1pre = case al_truthy(O2) of
                true -> xa_o2_precheck_mod_with(Mod1c, Mres0);
                false -> Mod1c
            end,
            Mod1t0 = case al_truthy(O2) of
                true -> al_nth(0, xa_o2_transform_mod_mres_opts(Mod1pre, Mres0, PreDone));
                false -> Mod1pre
            end,
            Mod1t = case (O2 =:= size) of
                true -> xa_cmod_set_o2(Mod1t0, al_cons(size, al_cdr(xa_cmod_xcmo2(Mod1t0))));
                false -> Mod1t0
            end,
            xa_infer_types_mod_core(Mod1t, (not al_truthy(PreDone)), true, DeferGtyp);
        false ->
            Notc = (not al_null(xa_nth_safe(6, xa_cmod_cflags(Mod1c)))),
            Mode = case al_truthy(Notc) of
                true -> xa_nte_cmod(Mod1c);
                false -> al_car(xa_infer_types_mod_core(Mod1c, (not al_truthy(PreDone)), nil, nil))
            end,
            _D = xa_nte_assert_done(Mode),
            Mres1 = case al_truthy(O2) of
                true -> xa_o2_mres_build(xa_cmod_xcmfunord(Mode), xa_cmod_xcmfuns(Mode), nil);
                false -> nil
            end,
            Mod1pre_1 = case al_truthy(O2) of
                true -> xa_o2_precheck_mod_with(Mode, Mres1);
                false -> Mode
            end,
            Mod1t0_1 = case al_truthy(O2) of
                true -> al_nth(0, xa_o2_transform_mod_mres_opts(Mod1pre_1, Mres1, true));
                false -> Mod1pre_1
            end,
            Mod1t_1 = case (O2 =:= size) of
                true -> xa_cmod_set_o2(Mod1t0_1, al_cons(size, al_cdr(xa_cmod_xcmo2(Mod1t0_1))));
                false -> Mod1t0_1
            end,
            Tr = xa_infer_types_mod_core(Mod1t_1, nil, true, nil),
            al_cons(xa_nte_assert_done(al_car(Tr)), al_cdr(Tr))
    end.

%% Validates a seven-element `(__xa_newtype_meta name ntparams tparams base field preds)` record.
xa_nte_valid_meta_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(M)) of
                true ->
                    case (xa_list_len(M) =:= 7) of
                        true ->
                            case al_truthy(xa_nte_lc_name_p(al_nth(1, M))) of
                                true ->
                                    case is_number(al_nth(2, M)) of
                                        true ->
                                            case (al_nth(2, M) >= 0) of
                                                true ->
                                                    case al_truthy(xa_asm_proper_list_p(al_nth(3, M))) of
                                                        true ->
                                                            case (xa_list_len(al_nth(3, M)) =:= al_nth(2, M)) of
                                                                true ->
                                                                    case al_truthy(xa_nte_lc_names_p(al_nth(3, M))) of
                                                                        true ->
                                                                            case (is_atom(al_nth(4, M)) orelse
                                                                                (al_pairp(al_nth(4, M)) andalso
                                                                                    al_truthy(xa_asm_proper_list_p(al_nth(4, M))) andalso
                                                                                    is_atom(al_car(al_nth(4, M))))) of
                                                                                true ->
                                                                                    case (not al_null(al_nth(4, M))) of
                                                                                        true ->
                                                                                            case al_truthy(xa_nte_clean_p([al_nth(4, M)])) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_nte_lc_name_p(al_nth(5, M))) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_asm_proper_list_p(al_nth(6, M))) of
                                                                                                                true ->
                                                                                                                    xa_nte_clean_p([al_nth(6, M)]);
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for a non-empty lowercase name string.
xa_nte_lc_name_p(S) ->
    (is_list(S) andalso (al_len(S) > 0) andalso (string:lowercase(S) =:= S)).

%% True when every element is a non-empty lowercase name string.
xa_nte_lc_names_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_nte_lc_name_p(al_car(Xs))) of
            true -> xa_nte_lc_names_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% True when a published form tree holds no internal `__xa_` symbol and no non-data atom.
xa_nte_clean_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_nte_clean_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_truthy(string_eq_at(string:lowercase(al_str(al_car(Stk))), 0, "__xa_"))) of
                true -> nil;
                false -> case (al_null(al_car(Stk)) orelse
                    is_atom(al_car(Stk)) orelse
                    is_number(al_car(Stk)) orelse
                    is_list(al_car(Stk))) of
                    true -> xa_nte_clean_p(al_cdr(Stk));
                    false -> nil
                end
            end
        end
    end.

%% Lowercased newtype names of the records among `metas` (raw meta forms).
xa_nte_meta_names(Metas, Acc) ->
    case al_null((is_list(Metas) andalso Metas =/= [])) of
        true -> Acc;
        false -> case al_truthy(xa_nt_meta_form_p(al_car(Metas))) of
            true -> xa_nte_meta_names(al_cdr(Metas), al_cons(al_nth(1, al_car(Metas)), Acc));
            false -> xa_nte_meta_names(al_cdr(Metas), Acc)
        end
    end.

%% Lowercased symbol name with one leading `!` (unique) or `&` (borrow) sigil stripped, matching the linker's
%% `xal-t21a-strip-sigil`, so `&Buf` and `!Buf` mention newtype `buf`.
xa_nte_strip_sigil(S) ->
    case ((al_len(S) > 1) andalso ((al_sub(S, 0, 1) =:= "!") orelse (al_sub(S, 0, 1) =:= "&"))) of
        true -> al_sub(S, 1, al_len(S));
        false -> S
    end.

%% True when a form tree mentions one of the newtype names `ns` as a symbol, bare or behind a `!` / `&` sigil (quoted
%% data included: signature stubs carry types only).
xa_nte_mentions_p(Stk, Ns) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso
            (not al_null(al_car(Stk))) andalso
            al_truthy(member(xa_nte_strip_sigil(string:lowercase(al_str(al_car(Stk)))), Ns))) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_nte_mentions_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Ns);
                false -> xa_nte_mentions_p(al_cdr(Stk), Ns)
            end
        end
    end.

%% True when an interface needs the `(__xa_xif_feat "t21")` marker: it publishes a newtype record or a signature
%% that mentions a newtype (local or imported).
xa_nte_iface_t21_p(PubMetas, Defs, Ns) ->
    case (not al_null(xa_nte_meta_names(PubMetas, nil))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (Ns =:= nil orelse Ns =:= [])) of
                true ->
                    xa_nte_mentions_p([Defs, PubMetas], Ns);
                false -> nil
            end
    end.

%% True when one interface item is a Wave-T21 record: a newtype record, or a signature mentioning a newtype of `ns`.
xa_nte_item_t21_p(It, Ns) ->
    case al_truthy(xa_xif_item_kind_p(It, "xif-meta")) of
        true -> case xa_nt_meta_form_p(al_nth(1, It)) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (not (Ns =:= nil orelse Ns =:= [])) of
                    true ->
                        case al_pairp(al_nth(1, It)) of
                            true ->
                                xa_nte_mentions_p([al_cdr(al_nth(1, It))], Ns);
                            false -> nil
                        end;
                    false -> nil
                end
        end;
        false -> case al_truthy(xa_xif_item_kind_p(It, "xif-sig")) of
            true -> case (not (Ns =:= nil orelse Ns =:= [])) of
                true ->
                    xa_nte_mentions_p([al_nth(3, It)], Ns);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Newtype names published by the newtype records among interface items.
xa_nte_item_names(Items, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xa_xif_item_kind_p(al_car(Items), "xif-meta")) andalso
            al_truthy(xa_nt_meta_form_p(al_nth(1, al_car(Items))))) of
            true -> xa_nte_item_names(al_cdr(Items), al_cons(al_nth(1, al_nth(1, al_car(Items))), Acc));
            false -> xa_nte_item_names(al_cdr(Items), Acc)
        end
    end.

%% Group check over interface items: a Wave-T21 record outside any producer group, or inside a group whose
%% `(xif-unit <idx> <t21-p>)` boundary says nil, is rejected. Returns the items with the boundaries dropped.
xa_nte_chk_groups(Items, Ns, Cur, Ok, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_xif_item_kind_p(al_car(Items), "xif-unit")) of
            true -> B = al_car(Items),
            xa_nte_chk_groups(
                al_cdr(Items),
                Ns,
                case al_pairp(al_cdr(B)) of
                    true -> al_nth(1, B);
                    false -> "?"
                end,
                (al_pairp(al_cdr(B)) andalso al_pairp(al_cdr(al_cdr(B))) andalso (not al_null(al_nth(2, B)))),
                Acc
            );
            false -> case ((Ok =:= nil orelse Ok =:= []) andalso al_truthy(xa_nte_item_t21_p(al_car(Items), Ns))) of
                true -> error(("cross-unit interface of " ++ (case is_number(Cur) of
    true -> al_str(Cur);
    false -> al_str(Cur)
end ++ " uses Wave-T21 records without the t21 marker")));
                false -> xa_nte_chk_groups(al_cdr(Items), Ns, Cur, Ok, al_cons(al_car(Items), Acc))
            end
        end
    end.

%% True when interface items carry at least one producer boundary.
xa_nte_has_units_p(Items) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_xif_item_kind_p(al_car(Items), "xif-unit")) of
            true -> true;
            false -> xa_nte_has_units_p(al_cdr(Items))
        end
    end.

%% Validates and flattens linker-provided interface items: without boundaries a list must hold no Wave-T21 record
%% unless it carries the t21 marker of a direct (single-producer) import; with boundaries every group is checked.
xa_nte_items(Items) ->
    Ns = xa_nte_item_names(Items, nil),
    case al_truthy(xa_nte_has_units_p(Items)) of
        true -> xa_nte_chk_groups(Items, Ns, "?", nil, nil);
        false -> case (Ns =:= nil orelse Ns =:= []) of
            true -> Items;
            false -> case al_truthy(xa_nte_has_t21_marker_p(Items)) of
                true -> Items;
                false -> xa_nte_chk_groups(Items, Ns, "?", nil, nil)
            end
        end
    end.

%% True when interface items include the `(__xa_xif_feat "t21")` marker.
xa_nte_has_t21_marker_p(Items) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> nil;
        false -> case (al_truthy(xa_xif_item_kind_p(al_car(Items), "xif-meta")) andalso
            al_pairp(al_nth(1, al_car(Items))) andalso
            is_atom(al_car(al_nth(1, al_car(Items)))) andalso
            (al_str(al_car(al_nth(1, al_car(Items)))) =:= "__xa_xif_feat") andalso
            (al_cdr(al_nth(1, al_car(Items))) =:= ["t21"])) of
            true -> true;
            false -> xa_nte_has_t21_marker_p(al_cdr(Items))
        end
    end.

%% User spelling of a published signature: internal `(__xa_ntu N B)` prints as the bare affine `N` and
%% `(__xa_ntb N B)` as `&N`, so XIF1 text never carries internal heads.
xa_nte_user_spell(E) ->
    case al_null((is_list(E) andalso E =/= [])) of
        true -> E;
        false -> case al_truthy(xa_nt_ntu_p(E)) of
            true -> al_nth(1, E);
            false -> case al_truthy(xa_nt_ntb_p(E)) of
                true -> R = al_nth(1, E),
                case (is_list(R) andalso R =/= []) of
                    true -> al_cons(al_sym(("&" ++ al_str(al_car(R)))), al_cdr(R));
                    false -> al_sym(("&" ++ al_str(R)))
                end;
                false -> xa_nte_spell_list(E, nil)
            end
        end
    end.

%% List loop of `xa-nte-user-spell`, keeping an improper tail.
xa_nte_spell_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, Xs);
            false -> xa_nte_spell_list(al_cdr(Xs), al_cons(xa_nte_user_spell(al_car(Xs)), Acc))
        end
    end.

%% Ownership reconstruction for imported signatures: every `(xif-sig name arity stub)` stub has its `!N`, `&N` and
%% bare affine `N` types rewritten from the imported newtype records before slot extraction (no-op without one).
xa_nte_rw_items(Items, Ifm) ->
    case al_null(xa_nte_meta_names(Ifm, nil)) of
        true -> Items;
        false -> xa_nte_rw_items_loop(Items, xa_nt_collect_bases(Ifm, #{}), nil)
    end.

%% Loop of `xa-nte-rw-items`.
xa_nte_rw_items_loop(Items, Tbl, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_xif_item_kind_p(al_car(Items), "xif-sig")) andalso
            al_pairp(al_cdr(al_cdr(al_cdr(al_car(Items)))))) of
            true -> It = al_car(Items),
            xa_nte_rw_items_loop(
                al_cdr(Items),
                Tbl,
                al_cons([al_car(It), al_nth(1, It), al_nth(2, It), xa_nt_rw_expr(al_nth(3, It), Tbl)], Acc)
            );
            false -> xa_nte_rw_items_loop(al_cdr(Items), Tbl, al_cons(al_car(Items), Acc))
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

