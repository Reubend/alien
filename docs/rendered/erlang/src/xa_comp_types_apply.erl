% [Alien pure view (erlang) | 73 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtyp_eval_ho_bi/7, xa_gtyp_eval_ho_bi_core/7, xa_gtyp_ho_het_chk/4, xa_gtyp_apply_call/7, xa_gtyp_collect_uvs_loop/2, xa_gtyp_erase_uvset_eval/3, xa_gtyp_erase_uvset_cont/3, xa_gtyp_occ_bot_loop/4, xa_gtyp_occ_unknown/2, xa_gtyp_bot_qs/4, xa_gtyp_marker_tmap/2, xa_gtyp_tmap_names/1, xa_gtyp_fn_tparam_tmap/4, xa_gtyp_probe_body/9, xa_gtyp_tmap_merge/3, xa_gtyp_pres_qs/12, xa_gtyp_flags_round/9, xa_gtyp_flags_fix/9, xa_gtyp_flags_clear/2, xa_gtyp_flags_seed/2, xa_gtyp_flag_cands/6, xa_gtyp_flag_cands_idx/7, xa_gtyp_call_ret_tmap/6, xa_gtyp_call_ret_bot/2, xa_gtyp_call_ret_pres/5, xa_gtyp_erase_call_uvs/2, xa_gtyp_par_vec_slots/3, xa_gtyp_vecset_strict_exps/3, xa_gtyp_gen_union_all_err_p/1, xa_gtyp_gen_union_has_vals_p/1, xa_gtyp_gen_union_join_vals/3, xa_gtyp_gen_union_fits_p/3, xa_gtyp_gen_union_eval/5, xa_gtyp_gen_union_try/4, xa_gtyp_chk_bot_sinks/5, xa_gtyp_apply_call_val/6, xa_gtyp_push_case_items/6, xa_gtyp_case_has_def_p/2, xa_typ_mut_bytes_arg_type/3, xa_gtyp_never_nil_p/1, xa_gtyp_never_nil_all_p/1, xa_gtyp_cond_local_never_nil_p/4, xa_gtyp_ja_wash_p/3, xa_gtyp_join_nonexh/2, xa_gtyp_eval_cond/8, xa_gtyp_join_cond_arms/7, xa_gtyp_push_pairs_env_loop/3, xa_gtyp_push_pairs_env/2, xa_gtyp_short_circuit_items/6, xa_gtyp_tail_lambda_p/1, xa_gtyp_last_elt/1, xa_gtyp_push_clause_tails/2, xa_gtyp_eval_discard_args/5, xa_gtyp_eval_escape/6, xa_gtyp_mfld_spec/1, xa_gtyp_eval_mfld/6, xa_gtyp_eval_uniq/5, xa_gtyp_try_atom_val/2]).

%% Higher-order builtin typing (`xa-gtyp-eval-ho-bi-core`) after `apply` through an unknown or bare `fn` callee checks
%% its arguments as `any` parameters would (`xa-gtyp-chk-apply-unk-callee`); returns `nil` if unhandled.
xa_gtyp_eval_ho_bi(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn) ->
    xa_gtyp_eval_ho_bi_core(
        Hn,
        Argc,
        ArgsOrig,
        ArgVals,
        Env,
        State,
        xa_gtyp_chk_apply_unk_callee(Hn, ArgVals, ArgsOrig, Env, State, Dyn)
    ).

%% Checks that every callable member of `ft` (a single `fn` or a union of functions) has an effect allowed in `state`.
% local
xa_gtyp_chk_fn_eff_list(Hn, Ms, State, Subst) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false ->
            _Ok = xa_gtyp_chk_fn_eff_val(Hn, al_car(Ms), State, Subst),
            xa_gtyp_chk_fn_eff_list(Hn, al_cdr(Ms), State, Subst)
    end.

%% Checks that `ft` (a function type or closed union containing function types) only uses effects allowed in `state`.
% local
xa_gtyp_chk_fn_eff_val(Hn, Ft, State, Subst) ->
    D = xa_gtyp_deref(Ft, Subst),
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "fn")) of
        true -> xa_gtyp_chk_call_eff_allowed(Hn, xa_gtyp_fn_eff(D), State);
        false -> case al_truthy(xa_gtyp_or_p(D)) of
            true -> xa_gtyp_chk_fn_eff_list(Hn, al_nth(1, D), State, Subst);
            false -> true
        end
    end.

%% Type-checks `(map-fold fn init m)`: unifies `m`'s key/value types into `fn`'s `(acc k v)` parameters,
%% enforces callback effect bounds and `--strict-types` pid/record soundness, checks the second fold step with
%% `fn`'s return type, and joins `init` with it via `xa-gtyp-strict-fold-acc-join`.
% local
xa_gtyp_apply_map_fold(Hn, ArgsOrig, ArgVals, Env, State, Dyn) ->
    Gid = al_cdr(Dyn),
    Uk = ["uv", Gid],
    Uv = ["uv", (Gid + 1)],
    Uacc = ["uv", (Gid + 2)],
    Uret = ["uv", (Gid + 3)],
    Fexp = ["fn", [Uacc, Uk, Uv], Uret],
    Dyn0 = al_cons(al_car(Dyn), (Gid + 4)),
    Tm = xa_gtyp_vn_unindex(xa_gtyp_deref(al_nth(2, ArgVals), al_car(Dyn0))),
    IsGmap = ((is_list(Tm) andalso Tm =/= []) andalso
        ((al_car(Tm) =:= "g") orelse (al_car(Tm) =:= "m")) andalso
        (al_nth(1, Tm) =:= "map")),
    IsRec = xa_gtrec_term_p(Tm),
    IsUnkM = ((Tm =:= nil orelse Tm =:= []) orelse
        (Tm =:= "map") orelse
        ((is_list(Tm) andalso Tm =/= []) andalso (al_car(Tm) =:= "uv"))),
    Dyn1 = case al_truthy(IsRec) of
        true -> Fv = xa_gtrec_flat(Tm, al_car(Dyn0)),
        Rr = xa_gtyp_rec_val_type(Tm, Dyn0, al_at(State, 10)),
        Rv = al_car(Rr),
        Rdyn = al_cdr(Rr),
        case (((Rv =:= open) orelse (Rv =:= het)) andalso
            al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(Fv), al_car(Rdyn)))) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ ": map-fold cannot widen a record whose fields make a negative effect claim to any")));
            false -> case (Rv =:= open) of
                true -> case al_truthy(al_at(State, 10)) of
                    true -> error(("Type error in " ++ (al_at(State, 0) ++ ": map-fold on an open record leaves extra keys untyped under --strict-types")));
                    false -> al_cons(xa_gtyp_absorb_unk_deep(Uv, xa_avl_put(xa_gtyp_uv_key(Gid), "sym", al_car(Rdyn))), al_cdr(Rdyn))
                end;
                false -> case (Rv =:= empty) of
                    true -> al_cons(xa_avl_put(xa_gtyp_uv_key(Gid), "sym", al_car(Rdyn)), al_cdr(Rdyn));
                    false -> case (Rv =:= het) of
                        true -> al_cons(xa_gtyp_absorb_unk_deep(Uv, xa_avl_put(xa_gtyp_uv_key(Gid), "sym", al_car(Rdyn))), al_cdr(Rdyn));
                        false -> al_cons(xa_avl_put(xa_gtyp_uv_key((Gid + 1)), Rv, xa_avl_put(xa_gtyp_uv_key(Gid), "sym", al_car(Rdyn))), al_cdr(Rdyn))
                    end
                end
            end
        end;
        false -> case al_truthy(IsUnkM) of
            true -> al_cons(xa_gtyp_absorb_unk_deep(Uv, xa_gtyp_absorb_unk_deep(Uk, al_car(Dyn0))), al_cdr(Dyn0));
            false -> case (al_truthy(IsGmap) orelse (Tm =:= "__err__")) of
                true -> Dyn0;
                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to map-fold expected map, got " ++ xa_gtyp_fmt_eval(Tm, al_car(Dyn0), nil)))))
            end
        end
    end,
    Mexp = case al_truthy(IsGmap) of
        true -> ["g", "map", [Uk, Uv]];
        false -> nil
    end,
    Exps = [Fexp, Uacc, Mexp],
    Dyn2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, Exps, State, Dyn1),
    _Pe = xa_gtyp_strict_pid_chk_erasure(Hn, ArgVals, Exps, State, Dyn2),
    _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, Exps, State, Dyn2),
    Dyn3 = xa_gtyp_refine_lambda_args(Hn, ArgsOrig, ArgVals, Exps, Env, State, Dyn2),
    Ft = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn3)),
    _Efok = xa_gtyp_chk_fn_eff_val(Hn, Ft, State, al_car(Dyn3)),
    Tinit = xa_gtyp_own_uv_or_nil(xa_gtyp_resolve_eval(Uacc, al_car(Dyn3), nil), (Gid + 2)),
    Tret = xa_gtyp_own_uv_or_nil(xa_gtyp_resolve_eval(Uret, al_car(Dyn3), nil), (Gid + 3)),
    Dyn4 = case ((not (Tret =:= nil orelse Tret =:= [])) andalso (not (Tret =:= "__err__"))) of
        true ->
            Gid4 = al_cdr(Dyn3),
            Uret2 = ["uv", Gid4],
            Rk = xa_gtyp_resolve_eval(Uk, al_car(Dyn3), nil),
            Rv_1 = xa_gtyp_resolve_eval(Uv, al_car(Dyn3), nil),
            Fexp2 = ["fn", [Tret, Rk, Rv_1], Uret2],
            F0 = al_nth(0, ArgsOrig),
            Dyn4a = al_cons(al_car(Dyn3), (Gid4 + 1)),
            case ((is_list(F0) andalso F0 =/= []) andalso
                is_atom(al_car(F0)) andalso
                (al_str(al_car(F0)) =:= "lambda")) of
                true -> xa_gtyp_refine_lambda_args(Hn, [F0], [al_nth(0, ArgVals)], [Fexp2], Env, State, Dyn4a);
                false -> xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals)], [Fexp2], State, Dyn4a)
            end;
        false -> Dyn3
    end,
    xa_gtyp_strict_fold_acc_join(Tinit, Tret, Dyn4, al_at(State, 10)).

%% Type inference and checking for higher-order builtins (`funcall`, `apply`, `spawn`, `xa-try`, `pmap-vec`, `pmap`,
%% `pfold`, `map-fold`); returns `nil` if unhandled. `apply` and `spawn` route through `xa-gtyp-eval-apply-like` in
%% every mode, so a spawned function's claiming parameters (a refined newtype, an effect contract) are checked as a
%% direct call checks them; `xa-try` erases its thunk's result into the `any` slot of its `#(ok val)` vector, so the
%% thunk is checked as an `any` argument (`xa-gtyp-chk-any-args`).
xa_gtyp_eval_ho_bi_core(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn) ->
    case ((Hn =:= "map-fold") andalso (Argc =:= 3)) of
        true -> xa_gtyp_apply_map_fold(Hn, ArgsOrig, ArgVals, Env, State, Dyn);
        false -> case ((Hn =:= "funcall") andalso (is_list(ArgVals) andalso ArgVals =/= [])) of
            true -> _Sl0 = case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                true -> xa_gtyp_chk_strict_lam_args([al_car(ArgsOrig)], nil, State, Dyn);
                false -> true
            end,
            xa_gtyp_call_fn_type(
                "funcall",
                al_car(ArgVals),
                al_cdr(ArgVals),
                case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                    true -> al_cdr(ArgsOrig);
                    false -> nil
                end,
                Env,
                State,
                Dyn
            );
            false -> case ((Hn =:= "apply") andalso
                (Argc =:= 2) andalso
                (not al_null(xa_gtyp_apply_vec_elem(ArgsOrig, ArgVals, Env, State, al_car(Dyn))))) of
                true -> al_cons(["g", "vec", [al_car(xa_gtyp_apply_vec_elem(ArgsOrig, ArgVals, Env, State, al_car(Dyn)))]], Dyn);
                false -> case ((Hn =:= "apply") andalso (is_list(ArgVals) andalso ArgVals =/= [])) of
                    true -> xa_gtyp_eval_apply_like("apply", ArgsOrig, ArgVals, Env, State, Dyn);
                    false -> case ((Hn =:= "spawn") andalso (Argc =:= 2) andalso (is_list(ArgVals) andalso ArgVals =/= [])) of
                        true -> xa_gtyp_eval_apply_like("spawn", ArgsOrig, ArgVals, Env, State, Dyn);
                        false -> case ((Hn =:= "xa-try") andalso (Argc =:= 1)) of
                            true -> _Tk = xa_gtyp_chk_xatry_thunk(al_car(ArgVals), State, al_car(Dyn)),
                            Dyn1 = xa_gtyp_chk_any_args(Hn, ArgVals, State, Dyn),
                            al_cons(xa_gtyp_xatry_ret(al_car(ArgVals), State, al_car(Dyn1)), Dyn1);
                            false -> case (((Hn =:= "pmap-vec") orelse (Hn =:= "pmap")) andalso (Argc =:= 2)) of
                                true -> Ctor = case (Hn =:= "pmap-vec") of
                                    true -> "vec";
                                    false -> "list"
                                end,
                                Gid = al_cdr(Dyn),
                                Ua = ["uv", Gid],
                                Ub = ["uv", (Gid + 1)],
                                Fexp = ["fn", [Ua], Ub],
                                Cexp = ["g", Ctor, [Ua]],
                                Dyn1_1 = xa_gtyp_ho_het_chk(Hn, al_nth(1, ArgVals), State, al_cons(al_car(Dyn), (Gid + 2))),
                                Dyn2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Fexp, Cexp], State, Dyn1_1),
                                _Pe = xa_gtyp_strict_pid_chk_erasure(Hn, ArgVals, [Fexp, Cexp], State, Dyn2),
                                _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, [Fexp, Cexp], State, Dyn2),
                                Dyn3 = xa_gtyp_refine_lambda_args(Hn, ArgsOrig, ArgVals, [Fexp, Cexp], Env, State, Dyn2),
                                _Wp = xa_gtyp_chk_worker_pure(Hn, al_car(ArgVals), State, Dyn3),
                                Rb = xa_gtyp_resolve_eval(Ub, al_car(Dyn3), nil),
                                case ((Rb =:= nil orelse Rb =:= []) orelse al_null(xa_gtyp_own_uv_or_nil(Rb, (Gid + 1)))) of
                                    true -> al_cons(Ctor, Dyn3);
                                    false -> al_cons(["g", Ctor, [Rb]], Dyn3)
                                end;
                                false -> case ((Hn =:= "pfold") andalso (Argc =:= 4)) of
                                    true -> Gid_1 = al_cdr(Dyn),
                                    Ua_1 = ["uv", Gid_1],
                                    Ub_1 = ["uv", (Gid_1 + 1)],
                                    Uacc = ["uv", (Gid_1 + 2)],
                                    Uret = ["uv", (Gid_1 + 3)],
                                    Fexp_1 = ["fn", [Ua_1], Ub_1],
                                    Cexp_1 = ["fn", [Uacc, Ub_1], Uret],
                                    Dyn0 = xa_gtyp_ho_het_chk(Hn, al_nth(3, ArgVals), State, al_cons(al_car(Dyn), (Gid_1 + 4))),
                                    Txs = xa_gtyp_vn_unindex(xa_gtyp_deref(al_nth(3, ArgVals), al_car(Dyn0))),
                                    Dyn1_2 = case ((Txs =:= "i64-vec") orelse (Txs =:= "i32-vec") orelse (Txs =:= "u8-vec")) of
                                        true -> xa_gtyp_chk_arg_pairs(Hn, ["i64"], [Ua_1], State, Dyn0);
                                        false -> case ((Txs =:= "f64-vec") orelse (Txs =:= "f32-vec")) of
                                            true -> xa_gtyp_chk_arg_pairs(Hn, ["f64"], [Ua_1], State, Dyn0);
                                            false -> case ((Txs =:= nil orelse Txs =:= []) orelse
                                                ((is_list(Txs) andalso Txs =/= []) andalso (al_car(Txs) =:= "uv"))) of
                                                true -> al_cons(xa_gtyp_absorb_unk_deep(Ua_1, al_car(Dyn0)), al_cdr(Dyn0));
                                                false -> Dyn0
                                            end
                                        end
                                    end,
                                    Xexp = case ((Txs =:= "vec") orelse
                                        ((is_list(Txs) andalso Txs =/= []) andalso
                                            (al_car(Txs) =:= "h") andalso
                                            (al_nth(1, Txs) =:= "vec")) orelse
                                        ((is_list(Txs) andalso Txs =/= []) andalso
                                            (al_car(Txs) =:= "g") andalso
                                            ((al_nth(1, Txs) =:= "vec") orelse (al_nth(1, Txs) =:= "tuple")))) of
                                        true -> ["g", "vec", [Ua_1]];
                                        false -> case ((Txs =:= "list") orelse
                                            (Txs =:= "pair") orelse
                                            (Txs =:= "nil") orelse
                                            ((is_list(Txs) andalso Txs =/= []) andalso
                                                (al_car(Txs) =:= "h") andalso
                                                (al_nth(1, Txs) =:= "list")) orelse
                                            ((is_list(Txs) andalso Txs =/= []) andalso
                                                (al_car(Txs) =:= "g") andalso
                                                ((al_nth(1, Txs) =:= "list") orelse (al_nth(1, Txs) =:= "pair")))) of
                                            true -> ["g", "list", [Ua_1]];
                                            false -> case (al_truthy(xa_gtyp_packed_vec_str_p(Txs)) orelse
                                                (Txs =:= nil orelse Txs =:= []) orelse
                                                (Txs =:= "__err__") orelse
                                                ((is_list(Txs) andalso Txs =/= []) andalso (al_car(Txs) =:= "uv"))) of
                                                true -> nil;
                                                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to pfold expected vec/list/packed-vec, got " ++ xa_gtyp_fmt_eval(Txs, al_car(Dyn1_2), nil)))))
                                            end
                                        end
                                    end,
                                    Exps = [Fexp_1, Cexp_1, Uacc, Xexp],
                                    Dyn2_1 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, Exps, State, Dyn1_2),
                                    _Pe_1 = xa_gtyp_strict_pid_chk_erasure(Hn, ArgVals, Exps, State, Dyn2_1),
                                    _Sl_1 = xa_gtyp_chk_strict_lam_args(ArgsOrig, Exps, State, Dyn2_1),
                                    Dyn3_1 = xa_gtyp_refine_lambda_args(Hn, ArgsOrig, ArgVals, Exps, Env, State, Dyn2_1),
                                    _Wp_1 = xa_gtyp_chk_workers_pure(Hn, [al_nth(0, ArgVals), al_nth(1, ArgVals)], State, Dyn3_1),
                                    Tinit0 = xa_gtyp_resolve_eval(Uacc, al_car(Dyn3_1), nil),
                                    Tinit = xa_gtyp_own_uv_or_nil(Tinit0, (Gid_1 + 2)),
                                    Tret0 = xa_gtyp_resolve_eval(Uret, al_car(Dyn3_1), nil),
                                    Tret = xa_gtyp_own_uv_or_nil(Tret0, (Gid_1 + 3)),
                                    Dyn4 = case ((not (Tret =:= nil orelse Tret =:= [])) andalso (not (Tret =:= "__err__"))) of
                                        true ->
                                            Gid4 = al_cdr(Dyn3_1),
                                            Uret2 = ["uv", Gid4],
                                            Cexp2 = ["fn", [Tret, xa_gtyp_resolve_eval(Ub_1, al_car(Dyn3_1), nil)], Uret2],
                                            C0 = al_nth(1, ArgsOrig),
                                            Dyn4a = al_cons(al_car(Dyn3_1), (Gid4 + 1)),
                                            case ((is_list(C0) andalso C0 =/= []) andalso
                                                is_atom(al_car(C0)) andalso
                                                (al_str(al_car(C0)) =:= "lambda")) of
                                                true -> xa_gtyp_refine_lambda_args(Hn, [C0], [al_nth(1, ArgVals)], [Cexp2], Env, State, Dyn4a);
                                                false -> xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], [Cexp2], State, Dyn4a)
                                            end;
                                        false -> Dyn3_1
                                    end,
                                    xa_gtyp_strict_fold_acc_join(Tinit, Tret, Dyn4, al_at(State, 10));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Refuses an element-less heterogeneous collection `tc` owing an effect obligation (slot 3), or outside
%% `--strict-types` (which keeps the elements opaque) a refined type parameter whose instance owes one, as the
%% collection of a higher-order builtin, whose callback would receive its elements as `any`
%% (`xa-gtyp-vecref-neg-chk`); returns `dyn`.
xa_gtyp_ho_het_chk(Hn, Tc, State, Dyn) ->
    D = xa_gtyp_deref(Tc, al_car(Dyn)),
    case (((is_list(D) andalso D =/= []) andalso
            (al_car(D) =:= "h") andalso
            al_null(xa_gtyp_het_elems(D))) orelse
        ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "tp") andalso al_null(al_at(State, 10)))) of
        true -> al_cdr(xa_gtyp_vecref_neg_chk(Hn, D, nil, State, al_cons(nil, Dyn)));
        false -> Dyn
    end.

%% Evaluates a call site in the generic typechecker and forwards its result to the same charged continuation.
xa_gtyp_apply_call(Hn, ArgsOrig, ArgVals, Env, Kstk, State, Dyn) ->
    Res = xa_gtyp_apply_call_val(Hn, ArgsOrig, ArgVals, Env, State, Dyn),
    case ((Kstk =:= nil orelse Kstk =:= []) andalso al_null(al_at(State, 8))) of
        true -> Res;
        false -> xa_gtyp_cont(al_car(Res), Env, Kstk, State, al_cdr(Res))
    end.

%% Collects unification variable ids present in a call's instantiated parameter types `iptypes` into an AVL set.
xa_gtyp_collect_uvs_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_gtyp_collect_uvs_loop(Rem, Acc);
                false -> case (al_car(X) =:= "uv") of
                    true -> xa_gtyp_collect_uvs_loop(Rem, xa_avl_put(al_str(al_nth(1, X)), true, Acc));
                    false -> xa_gtyp_collect_uvs_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Acc)
                end
            end
    end.

%% Replaces any unbound UV in `uvset` (introduced by an untyped `nil` call argument) with `nil` (`any`) in a resolved return type.
xa_gtyp_erase_uvset_eval(T0, Uvset, Kstk) ->
    case (not (is_list(T0) andalso T0 =/= [])) of
        true -> xa_gtyp_erase_uvset_cont(T0, Uvset, Kstk);
        false -> case (al_car(T0) =:= "uv") of
            true -> xa_gtyp_erase_uvset_cont(
                case al_truthy(xa_sb_has_p(al_str(al_nth(1, T0)), Uvset)) of
                    true -> nil;
                    false -> T0
                end,
                Uvset,
                Kstk
            );
            false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                true -> As = al_nth(2, T0),
                case (As =:= nil orelse As =:= []) of
                    true -> xa_gtyp_erase_uvset_cont(T0, Uvset, Kstk);
                    false ->
                        xa_gtyp_erase_uvset_eval(
                            al_car(As),
                            Uvset,
                            al_cons([0, al_car(T0), al_nth(1, T0), nil, al_cdr(As)], Kstk)
                        )
                end;
                false -> case (al_car(T0) =:= "fn") of
                    true -> Ps = al_nth(1, T0),
                    Rt = al_nth(2, T0),
                    Ef = xa_gtyp_fn_eff(T0),
                    case (Ps =:= nil orelse Ps =:= []) of
                        true -> xa_gtyp_erase_uvset_eval(Rt, Uvset, al_cons([2, nil, Ef], Kstk));
                        false -> xa_gtyp_erase_uvset_eval(al_car(Ps), Uvset, al_cons([1, nil, al_cdr(Ps), Rt, Ef], Kstk))
                    end;
                    false -> case (al_car(T0) =:= "values") of
                        true -> Ts = al_nth(1, T0),
                        case (Ts =:= nil orelse Ts =:= []) of
                            true -> xa_gtyp_erase_uvset_cont(T0, Uvset, Kstk);
                            false -> xa_gtyp_erase_uvset_eval(al_car(Ts), Uvset, al_cons([5, nil, al_cdr(Ts), xa_nth_safe(2, T0)], Kstk))
                        end;
                        false -> case (al_car(T0) =:= "?") of
                            true -> xa_gtyp_erase_uvset_eval(al_nth(1, T0), Uvset, al_cons([6], Kstk));
                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                true -> Ms = al_nth(1, T0),
                                xa_gtyp_erase_uvset_eval(al_car(Ms), Uvset, al_cons([9, nil, al_cdr(Ms), xa_nth_safe(2, T0)], Kstk));
                                false -> case (al_car(T0) =:= "u") of
                                    true -> xa_gtyp_erase_uvset_eval(al_nth(1, T0), Uvset, al_cons([3, al_nth(2, T0)], Kstk));
                                    false -> case (al_car(T0) =:= "vn") of
                                        true -> Len0 = case al_truthy(xa_vlu_len_has_uv_in_p(al_nth(3, T0), Uvset)) of
                                            true -> nil;
                                            false -> al_nth(3, T0)
                                        end,
                                        xa_gtyp_erase_uvset_eval(
                                            al_nth(2, T0),
                                            Uvset,
                                            al_cons([10, al_nth(1, T0), Len0, xa_nth_safe(4, T0)], Kstk)
                                        );
                                        false -> xa_gtyp_erase_uvset_cont(T0, Uvset, Kstk)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation dispatcher for `xa-gtyp-erase-uvset-eval`.
xa_gtyp_erase_uvset_cont(Val, Uvset, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                Rest = al_nth(4, Fr),
                case (Rest =:= nil orelse Rest =:= []) of
                    true -> xa_gtyp_erase_uvset_cont([al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone)], Uvset, Rem);
                    false ->
                        xa_gtyp_erase_uvset_eval(
                            al_car(Rest),
                            Uvset,
                            al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(Rest)], Rem)
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Rest_1 = al_nth(2, Fr),
                    case (Rest_1 =:= nil orelse Rest_1 =:= []) of
                        true ->
                            xa_gtyp_erase_uvset_eval(
                                al_nth(3, Fr),
                                Uvset,
                                al_cons([2, lists:reverse(Ndone_1), al_nth(4, Fr)], Rem)
                            );
                        false ->
                            xa_gtyp_erase_uvset_eval(
                                al_car(Rest_1),
                                Uvset,
                                al_cons([1, Ndone_1, al_cdr(Rest_1), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_erase_uvset_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Uvset, Rem);
                        false -> case (Kind =:= 3) of
                            true -> xa_gtyp_erase_uvset_eval(al_nth(1, Fr), Uvset, al_cons([4, Val], Rem));
                            false -> case (Kind =:= 4) of
                                true -> xa_gtyp_erase_uvset_cont(["u", al_nth(1, Fr), Val], Uvset, Rem);
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                    Rest_2 = al_nth(2, Fr),
                                    Expl = al_nth(3, Fr),
                                    case (Rest_2 =:= nil orelse Rest_2 =:= []) of
                                        true ->
                                            xa_gtyp_erase_uvset_cont(
                                                case al_truthy(Expl) of
                                                    true -> ["values", lists:reverse(Ndone_2), true];
                                                    false -> ["values", lists:reverse(Ndone_2)]
                                                end,
                                                Uvset,
                                                Rem
                                            );
                                        false -> xa_gtyp_erase_uvset_eval(al_car(Rest_2), Uvset, al_cons([5, Ndone_2, al_cdr(Rest_2), Expl], Rem))
                                    end;
                                    false -> case (Kind =:= 9) of
                                        true -> Ndone_3 = al_cons(Val, al_nth(1, Fr)),
                                        Rest_3 = al_nth(2, Fr),
                                        Inf = al_nth(3, Fr),
                                        case (Rest_3 =:= nil orelse Rest_3 =:= []) of
                                            true -> xa_gtyp_erase_uvset_cont(xa_gtyp_mk_or_k(lists:reverse(Ndone_3), Inf), Uvset, Rem);
                                            false -> xa_gtyp_erase_uvset_eval(al_car(Rest_3), Uvset, al_cons([9, Ndone_3, al_cdr(Rest_3), Inf], Rem))
                                        end;
                                        false -> case (Kind =:= 10) of
                                            true -> xa_gtyp_erase_uvset_cont(
                                                case al_null(al_nth(2, Fr)) of
                                                    true ->
                                                        case (al_nth(1, Fr) =:= "vec") of
                                                            true -> ["g", "vec", [Val]];
                                                            false -> al_nth(1, Fr)
                                                        end;
                                                    false -> xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr))
                                                end,
                                                Uvset,
                                                Rem
                                            );
                                            false -> xa_gtyp_erase_uvset_cont(xa_gtyp_mk_opt(Val), Uvset, Rem)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Explicit-stack walk pairing an instantiated type `pt` with an actual type, classifying the occurrences of the
%% unification variable `uid` in `pt`: 0 none, 1 every occurrence meets bottom ("__err__"), 2 some may hold a value.
%% Occurrences under constructors other than `"g"` (functions, maps, unions, ...) conservatively count as values.
xa_gtyp_occ_bot_loop(Stk, Uid, Subst, St) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (St =:= 2)) of
        true -> St;
        false ->
            Pt = al_car(al_car(Stk)),
            At = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= "uv")) of
                true -> case (al_nth(1, Pt) =:= Uid) of
                    true ->
                        xa_gtyp_occ_bot_loop(
                            Rem,
                            Uid,
                            Subst,
                            case (xa_gtyp_deref(At, Subst) =:= "__err__") of
                                true ->
                                    case (St =:= 0) of
                                        true -> 1;
                                        false -> St
                                    end;
                                false -> 2
                            end
                        );
                    false -> xa_gtyp_occ_bot_loop(Rem, Uid, Subst, St)
                end;
                false -> case ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= "?")) of
                    true -> D = xa_gtyp_deref(At, Subst),
                    case ((D =:= "__err__") orelse (D =:= "nil")) of
                        true -> xa_gtyp_occ_bot_loop(al_cons(al_cons(al_nth(1, Pt), "__err__"), Rem), Uid, Subst, St);
                        false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
                            true -> xa_gtyp_occ_bot_loop(al_cons(al_cons(al_nth(1, Pt), al_nth(1, D)), Rem), Uid, Subst, St);
                            false -> xa_gtyp_occ_bot_loop(al_cons(al_cons(al_nth(1, Pt), D), Rem), Uid, Subst, St)
                        end
                    end;
                    false -> case ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= "g")) of
                        true -> D_1 = xa_gtyp_deref(At, Subst),
                        Pargs = al_nth(2, Pt),
                        case (D_1 =:= "__err__") of
                            true -> xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(Pargs, Pargs, Rem), Uid, Subst, St);
                            false -> case ((is_list(D_1) andalso D_1 =/= []) andalso
                                (al_car(D_1) =:= "g") andalso
                                (al_nth(1, D_1) =:= al_nth(1, Pt)) andalso
                                (xa_list_len(al_nth(2, D_1)) =:= xa_list_len(Pargs))) of
                                true -> xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(Pargs, al_nth(2, D_1), Rem), Uid, Subst, St);
                                false -> xa_gtyp_occ_bot_loop(xa_gtyp_occ_unknown(Pargs, Rem), Uid, Subst, St)
                            end
                        end;
                        false -> case ((is_list(Pt) andalso Pt =/= []) andalso al_truthy(xa_gtyp_occurs_p(Uid, [Pt], nil))) of
                            true -> 2;
                            false -> xa_gtyp_occ_bot_loop(Rem, Uid, Subst, St)
                        end
                    end
                end
            end
    end.

%% Pairs every sub-type with `nil` (an unknown actual) for `xa-gtyp-occ-bot-loop`.
xa_gtyp_occ_unknown(Pts, Stk) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> Stk;
        false -> xa_gtyp_occ_unknown(al_cdr(Pts), al_cons([al_car(Pts)], Stk))
    end.

%% Lists the names in `qs` whose marker variables ("p:<q>") in a return template meet bottom at every occurrence
%% of an inferred body type.
xa_gtyp_bot_qs(Qs, Template, Inf, Acc) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_bot_qs(
                al_cdr(Qs),
                Template,
                Inf,
                case (xa_gtyp_occ_bot_loop([al_cons(Template, Inf)], ("p:" ++ al_car(Qs)), nil, 0) =:= 1) of
                    true -> al_cons(al_car(Qs), Acc);
                    false -> Acc
                end
            )
    end.

%% Maps every type parameter name of a return type to its marker variable ("uv" "p:<q>") for return templates.
xa_gtyp_marker_tmap(Qs, Tmap) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Tmap;
        false -> xa_gtyp_marker_tmap(al_cdr(Qs), xa_avl_put(al_car(Qs), ["uv", ("p:" ++ al_car(Qs))], Tmap))
    end.

%% Lists the type parameter names bound in a (possibly empty) type-parameter map.
xa_gtyp_tmap_names(Tmap) ->
    case (Tmap =:= nil orelse Tmap =:= []) of
        true -> nil;
        false -> maps:keys(Tmap)
    end.

%% Fresh variables for the type parameters a polymorphic function's signature `(rawps rawret)` mentions: its own
%% explicit `(def (name tp ...) ...)` parameters, then the module-wide data/struct parameters no declared nullary type
%% shadows (or that it uses as a length or row variable).
xa_gtyp_fn_tparam_tmap(Fn, Rawps, Rawret, St0) ->
    Sig = [Rawps, Rawret],
    Fr = xa_gtyp_fresh_tmap_loop(
        Sig,
        xa_str_list_to_avl(xa_sb_get_val((" ?gfntp:" ++ Fn), St0), nil),
        nil,
        0,
        nil
    ),
    al_car(xa_gtyp_fresh_tmap_loop(Sig, xa_sb_get_val(" ?all_tparams", St0), al_car(Fr), al_cdr(Fr), St0)).

%% Probes a polymorphic body's result with selected parameters overridden to bottom, reusing its mutability facts. The
%% probe's substitution carries `" ?probe"`: it only computes bottom flags, so bottom sink checks stay off there.
xa_gtyp_probe_body(Fn, Funs, Ft2, St0, Msets, Grtbl, Tmap, Wlim, W) ->
    Frec = xa_sb_get_val(Fn, Funs),
    Rawps = al_car(xa_sb_get_val((" ?gfn:" ++ Fn), St0)),
    Body = al_nth(3, Frec),
    Sktmap = xa_gtyp_skolem_tmap(xa_sb_get_val((" ?gfntp:" ++ Fn), St0), nil),
    Ptmap = xa_gtyp_tmap_merge(xa_gtyp_tmap_names(Tmap), Tmap, Sktmap),
    Ptypes = xa_gtyp_raw_list(Rawps, Ptmap, St0, nil),
    Env0 = xa_gtyp_env_bind_params(al_nth(2, Frec), Ptypes, [nil]),
    State = xa_gtyp_make_state(Fn, Funs, Ft2, St0, maps:get(Fn, Msets, nil), Grtbl, true, Sktmap, Wlim),
    D0 = xa_gtyp_with_fn(Fn, xa_gtyp_init_dyn(St0, Wlim, W)),
    Er = xa_gtyp_eval(
        xa_typ_last_expr(Body),
        Env0,
        nil,
        State,
        al_cons(xa_avl_put(" ?probe", true, al_car(D0)), al_cdr(D0))
    ),
    al_cons(xa_gtyp_resolve_eval(al_car(Er), al_car(al_cdr(Er)), nil), case (Wlim =:= nil orelse Wlim =:= []) of
    true -> W;
    false -> al_cdr(al_cdr(Er))
end).

%% Copies the entries named in `ks` from `src` over `dst`.
xa_gtyp_tmap_merge(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            xa_gtyp_tmap_merge(
                al_cdr(Ks),
                Src,
                xa_avl_put(al_car(Ks), al_cdr(xa_avl_get(al_car(Ks), Src)), Dst)
            )
    end.

%% Keeps parameters whose result slots stay bottom when every corresponding input slot is bottom.
xa_gtyp_pres_qs(Qs, Bot, Template, Fn, Funs, Ft2, St0, Msets, Grtbl, Acc, Wlim, W) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> al_cons(lists:reverse(Acc), W);
        false -> case al_truthy(member(al_car(Qs), Bot)) of
            true -> xa_gtyp_pres_qs(
                al_cdr(Qs),
                Bot,
                Template,
                Fn,
                Funs,
                Ft2,
                St0,
                Msets,
                Grtbl,
                al_cons(al_car(Qs), Acc),
                Wlim,
                W
            );
            false -> Pr = xa_gtyp_probe_body(
                Fn,
                Funs,
                Ft2,
                St0,
                Msets,
                Grtbl,
                xa_avl_put(al_car(Qs), "__err__", nil),
                Wlim,
                W
            ),
            Inf = al_car(Pr),
            xa_gtyp_pres_qs(
                al_cdr(Qs),
                Bot,
                Template,
                Fn,
                Funs,
                Ft2,
                St0,
                Msets,
                Grtbl,
                case (xa_gtyp_occ_bot_loop([al_cons(Template, Inf)], ("p:" ++ al_car(Qs)), nil, 0) =:= 1) of
                    true -> al_cons(al_car(Qs), Acc);
                    false -> Acc
                end,
                Wlim,
                al_cdr(Pr)
            )
        end
    end.

%% Re-probes each function with surviving bottom flags, in order, without rewriting unchanged entries.
xa_gtyp_flags_round(Cands, Funs, Ft2, St0, Msets, Grtbl, Changed, Wlim, W) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> [Grtbl, Changed, W];
        false ->
            C = al_car(Cands),
            Fn = al_nth(0, C),
            Template = al_nth(1, C),
            Bkey = al_nth(3, C),
            Pkey = al_nth(4, C),
            Bot0 = xa_sb_get_val(Bkey, Grtbl),
            Pres0 = xa_sb_get_val(Pkey, Grtbl),
            case ((Bot0 =:= nil orelse Bot0 =:= []) andalso (Pres0 =:= nil orelse Pres0 =:= [])) of
                true -> xa_gtyp_flags_round(al_cdr(Cands), Funs, Ft2, St0, Msets, Grtbl, Changed, Wlim, W);
                false ->
                    Bp = case (Bot0 =:= nil orelse Bot0 =:= []) of
                        true -> al_cons(nil, W);
                        false -> xa_gtyp_probe_body(Fn, Funs, Ft2, St0, Msets, Grtbl, nil, Wlim, W)
                    end,
                    Bot1 = case (Bot0 =:= nil orelse Bot0 =:= []) of
                        true -> nil;
                        false -> xa_gtyp_bot_qs(Bot0, Template, al_car(Bp), nil)
                    end,
                    Pr = xa_gtyp_pres_qs(Pres0, Bot1, Template, Fn, Funs, Ft2, St0, Msets, Grtbl, nil, Wlim, al_cdr(Bp)),
                    Pres1 = al_car(Pr),
                    Bchg = (not (Bot0 =:= Bot1)),
                    Pchg = (not (Pres0 =:= Pres1)),
                    Gr1 = case al_truthy(Bchg) of
                        true -> xa_sb_put(Bkey, Bot1, Grtbl);
                        false -> Grtbl
                    end,
                    Gr2 = case al_truthy(Pchg) of
                        true -> xa_sb_put(Pkey, Pres1, Gr1);
                        false -> Gr1
                    end,
                    xa_gtyp_flags_round(
                        al_cdr(Cands),
                        Funs,
                        Ft2,
                        St0,
                        Msets,
                        Gr2,
                        case Changed of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case Bchg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Pchg end
                        end,
                        Wlim,
                        al_cdr(Pr)
                    )
            end
    end.

%% Iterates optimistic bottom flags to convergence, or drops all flags at the round cap.
xa_gtyp_flags_fix(Cands, Funs, Ft2, St0, Msets, Grtbl, Rounds, Wlim, W) ->
    case (Rounds > 64) of
        true -> al_cons(xa_gtyp_flags_clear(Cands, Grtbl), W);
        false ->
            R = xa_gtyp_flags_round(Cands, Funs, Ft2, St0, Msets, Grtbl, nil, Wlim, W),
            case al_truthy(al_nth(1, R)) of
                true -> xa_gtyp_flags_fix(Cands, Funs, Ft2, St0, Msets, al_nth(0, R), (Rounds + 1), Wlim, al_nth(2, R));
                false -> al_cons(al_nth(0, R), al_nth(2, R))
            end
    end.

%% Drops the bottom flags of every candidate when the fixpoint fails to converge.
xa_gtyp_flags_clear(Cands, Grtbl) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Grtbl;
        false ->
            C = al_car(Cands),
            xa_gtyp_flags_clear(
                al_cdr(Cands),
                xa_sb_put(al_nth(4, C), nil, xa_sb_put(al_nth(3, C), nil, Grtbl))
            )
    end.

%% Seeds the optimistic fixpoint: every return-template parameter starts flagged both bottom and bottom-preserving.
xa_gtyp_flags_seed(Cands, Grtbl) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Grtbl;
        false ->
            C = al_car(Cands),
            xa_gtyp_flags_seed(
                al_cdr(Cands),
                xa_sb_put(al_nth(4, C), al_nth(2, C), xa_sb_put(al_nth(3, C), al_nth(2, C), Grtbl))
            )
    end.

%% Collects polymorphic return templates and their flag keys in declaration order.
xa_gtyp_flag_cands(Names, Funs, St0, Grtbl, Decl, Acc) ->
    xa_gtyp_flag_cands_idx(Names, Funs, St0, xa_sb_get_val(" ?gfn-index", St0), Grtbl, Decl, Acc).

%% Indexed inner loop for `xa-gtyp-flag-cands` reusing `" ?gfn-index"` to avoid per-function key concatenation.
xa_gtyp_flag_cands_idx(Names, Funs, St0, Gidx, Grtbl, Decl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Names),
            Ghit = case (Gidx =:= nil orelse Gidx =:= []) of
                true -> xa_sb_get_val((" ?gfn:" ++ Fn), St0);
                false -> maps:get(Fn, Gidx, nil)
            end,
            Rawret = case (Ghit =:= nil orelse Ghit =:= []) of
                true -> nil;
                false -> al_cdr(Ghit)
            end,
            Inf = case (al_truthy(Decl) orelse al_truthy(Rawret)) of
                true -> nil;
                false -> xa_sb_get_val(Fn, Grtbl)
            end,
            Raw = case al_truthy(Decl) of
                true -> Rawret;
                false -> case al_truthy(Inf) of
                    true -> al_car(Ghit);
                    false -> nil
                end
            end,
            case ((Ghit =:= nil orelse Ghit =:= []) orelse
                (Raw =:= nil orelse Raw =:= []) orelse
                al_null(al_nth(3, maps:get(Fn, Funs, nil)))) of
                true -> xa_gtyp_flag_cands_idx(al_cdr(Names), Funs, St0, Gidx, Grtbl, Decl, Acc);
                false ->
                    Qs = xa_gtyp_tmap_names(
                        xa_gtyp_fn_tparam_tmap(
                            Fn,
                            case al_truthy(Decl) of
                                true -> nil;
                                false -> Raw
                            end,
                            case al_truthy(Decl) of
                                true -> Raw;
                                false -> nil
                            end,
                            St0
                        )
                    ),
                    C = case (Qs =:= nil orelse Qs =:= []) of
                        true -> nil;
                        false ->
                            Tm = xa_gtyp_marker_tmap(Qs, nil),
                            Tpl = case al_truthy(Decl) of
                                true -> xa_gtyp_raw_eval(Raw, Tm, St0, nil);
                                false -> al_nth(0, xa_gtyp_fresh_uvs_eval(Inf, Tm, nil, nil, 0))
                            end,
                            [Fn, Tpl, Qs, (" ?bot:" ++ Fn), (" ?pres:" ++ Fn)]
                    end,
                    xa_gtyp_flag_cands_idx(
                        al_cdr(Names),
                        Funs,
                        St0,
                        Gidx,
                        Grtbl,
                        Decl,
                        case (C =:= nil orelse C =:= []) of
                            true -> Acc;
                            false -> al_cons(C, Acc)
                        end
                    )
            end
    end.

%% Instantiates a polymorphic callee's result: a parameter whose result slots its body proves empty becomes bottom,
%% and so does a bottom-preserving parameter whose every argument slot is bottom; the rest keep their variables.
xa_gtyp_call_ret_tmap(Hn, Tmap, Iptypes, ArgVals, Subst, Grtbl) ->
    case (Tmap =:= nil orelse Tmap =:= []) of
        true -> nil;
        false ->
            Bot = xa_sb_get_val((" ?bot:" ++ Hn), Grtbl),
            Pres = xa_sb_get_val((" ?pres:" ++ Hn), Grtbl),
            xa_gtyp_call_ret_pres(Pres, Iptypes, ArgVals, Subst, xa_gtyp_call_ret_bot(Bot, Tmap))
    end.

%% Binds every body-proven bottom parameter to "__err__".
xa_gtyp_call_ret_bot(Qs, Tmap) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Tmap;
        false -> xa_gtyp_call_ret_bot(al_cdr(Qs), xa_avl_put(al_car(Qs), "__err__", Tmap))
    end.

%% Binds a bottom-preserving parameter to "__err__" when its variable is still unbound and all of its argument slots
%% are bottom.
xa_gtyp_call_ret_pres(Qs, Iptypes, ArgVals, Subst, Tmap) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Tmap;
        false ->
            Hit = xa_avl_get(al_car(Qs), Tmap),
            U = case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> al_cdr(Hit)
            end,
            D = case ((is_list(U) andalso U =/= []) andalso (al_car(U) =:= "uv")) of
                true -> xa_gtyp_deref(U, Subst);
                false -> nil
            end,
            Allbot = ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= "uv") andalso
                (xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(Iptypes, ArgVals, nil), al_nth(1, U), Subst, 0) =:= 1)),
            xa_gtyp_call_ret_pres(
                al_cdr(Qs),
                Iptypes,
                ArgVals,
                Subst,
                case al_truthy(Allbot) of
                    true -> xa_avl_put(al_car(Qs), "__err__", Tmap);
                    false -> Tmap
                end
            )
    end.

%% Erases the call's own unbound type variables in its result (`uvset` built from `terms`) to `any`, so a parameter
%% the arguments do not determine and the body does not prove empty never acts as bottom in a later join.
xa_gtyp_erase_call_uvs(R0, Terms) ->
    case (not (is_list(R0) andalso R0 =/= [])) of
        true -> R0;
        false ->
            Uvset = xa_gtyp_collect_uvs_loop(Terms, nil),
            case (Uvset =:= nil orelse Uvset =:= []) of
                true -> R0;
                false -> xa_gtyp_erase_uvset_eval(R0, Uvset, nil)
            end
    end.

%% Extracts each thunk's primary return type for `__xa_par_vec` so `par-let` bindings preserve static types as a tuple.
xa_gtyp_par_vec_slots(ArgVals, Subst, Acc) ->
    case (ArgVals =:= nil orelse ArgVals =:= []) of
        true -> ["g", "tuple", lists:reverse(Acc)];
        false ->
            Da = xa_gtyp_deref(al_car(ArgVals), Subst),
            xa_gtyp_par_vec_slots(
                al_cdr(ArgVals),
                Subst,
                al_cons(case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "fn")) of
                    true -> xa_gtyp_primary_type(al_nth(2, Da), Subst);
                    false -> nil
                end, Acc)
            )
    end.

%% Computes optional expected argument types for `vec-set`/`put` so `--strict-types` checks untyped lambda values against concrete container slots.
xa_gtyp_vecset_strict_exps(ArgsOrig, ArgVals, Subst) ->
    T0 = xa_gtyp_deref(al_nth(0, ArgVals), Subst),
    case ((is_list(T0) andalso T0 =/= []) andalso
        (al_car(T0) =:= "g") andalso
        (al_nth(1, T0) =:= "vec") andalso
        (xa_list_len(al_nth(2, T0)) =:= 1)) of
        true -> [nil, nil, al_car(al_nth(2, T0))];
        false -> case ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "g") andalso
            (al_nth(1, T0) =:= "map") andalso
            (xa_list_len(al_nth(2, T0)) =:= 2)) of
            true -> [nil, al_nth(0, al_nth(2, T0)), al_nth(1, al_nth(2, T0))];
            false -> case ((is_list(T0) andalso T0 =/= []) andalso
                (al_car(T0) =:= "g") andalso
                (al_nth(1, T0) =:= "tuple")) of
                true -> Idx = al_nth(1, ArgsOrig),
                Ts = al_nth(2, T0),
                N = xa_list_len(Ts),
                case (is_number(Idx) andalso (not is_float(Idx))) of
                    true ->
                        Ridx = case (Idx < 0) of
                            true -> (N + Idx);
                            false -> Idx
                        end,
                        case ((Ridx >= 0) andalso (Ridx < N)) of
                            true -> [nil, nil, al_nth(Ridx, Ts)];
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% True when every return type in `xs` is bottom (`"__err__"`).
xa_gtyp_gen_union_all_err_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_car(Xs) =:= "__err__") of
            true -> xa_gtyp_gen_union_all_err_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% True when any return type in `xs` is a multi-value `("values" ...)` term.
xa_gtyp_gen_union_has_vals_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= "values")) of
            true -> true;
            false -> xa_gtyp_gen_union_has_vals_p(al_cdr(Xs))
        end
    end.

%% Joins a list of multi-value return types with `xa-gtyp-join2-strict`.
xa_gtyp_gen_union_join_vals(Xs, Acc, Dyn) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Dyn);
        false ->
            Jr = xa_gtyp_join2_strict(Acc, al_car(Xs), Dyn, true),
            xa_gtyp_gen_union_join_vals(al_cdr(Xs), al_car(Jr), al_cdr(Jr))
    end.

%% Pre-checks that every closed-union member in `ms` is concrete (not `any` or an open `uv`) and fits a fresh
%% instantiation of the 1-arg generic callee described by `spec`, without side effects on failure.
xa_gtyp_gen_union_fits_p(Ms, Spec, Dyn) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false ->
            Dm = xa_gtyp_deref(al_car(Ms), al_car(Dyn)),
            case ((Dm =:= nil orelse Dm =:= []) orelse
                ((is_list(Dm) andalso Dm =/= []) andalso (al_car(Dm) =:= "uv"))) of
                true -> nil;
                false ->
                    Rawps = al_at(Spec, 1),
                    Rawret = al_at(Spec, 2),
                    Fntps = al_at(Spec, 4),
                    Fneff = al_at(Spec, 5),
                    Alltp = al_at(Spec, 6),
                    St0 = al_at(Spec, 11),
                    Fr0 = xa_gtyp_fresh_from_list(Fntps, nil, al_cdr(Dyn)),
                    Fr = xa_gtyp_fresh_tmap_loop([Rawps, Rawret], Alltp, al_car(Fr0), al_cdr(Fr0), St0),
                    Tmap1 = al_car(Fr),
                    Dyn1 = al_cons(al_car(Dyn), al_cdr(Fr)),
                    Iptypes0 = xa_gtyp_raw_list(Rawps, Tmap1, St0, nil),
                    Iptypes = case (Fneff =:= nil orelse Fneff =:= []) of
                        true -> Iptypes0;
                        false -> xa_gtyp_inst_eff_ptypes(Iptypes0, Fneff, nil)
                    end,
                    Fit = xa_gtyp_arg_pairs_fit([Dm], Iptypes, Dyn1, 0),
                    case (al_car(Fit) < 0) of
                        true -> xa_gtyp_gen_union_fits_p(al_cdr(Ms), Spec, al_cdr(Fit));
                        false -> nil
                    end
            end
    end.

%% Evaluates a 1-arg generic call over every member of a closed union `ms` (already proven by
%% `xa-gtyp-gen-union-fits-p`), checking effects and generic recheck refs per member and combining all member
%% return types into a canonical closed union (or strict join for multi-value returns).
xa_gtyp_gen_union_eval(Ms, Spec, State, Dyn, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true ->
            Rets = lists:reverse(Acc),
            case (Rets =:= nil orelse Rets =:= []) of
                true -> al_cons(nil, Dyn);
                false -> case al_truthy(xa_gtyp_gen_union_has_vals_p(Rets)) of
                    true -> xa_gtyp_gen_union_join_vals(al_cdr(Rets), al_car(Rets), Dyn);
                    false -> case al_truthy(xa_gtyp_gen_union_all_err_p(Rets)) of
                        true -> al_cons("__err__", Dyn);
                        false -> al_cons(xa_gtyp_mk_or(Rets), Dyn)
                    end
                end
            end;
        false ->
            Hn = al_at(Spec, 0),
            Rawps = al_at(Spec, 1),
            Rawret = al_at(Spec, 2),
            Fhit = al_at(Spec, 3),
            Fntps = al_at(Spec, 4),
            Fneff = al_at(Spec, 5),
            Alltp = al_at(Spec, 6),
            Grhit = al_at(Spec, 7),
            Isinf = al_at(Spec, 8),
            Curfn = al_at(Spec, 9),
            Ft2 = al_at(Spec, 10),
            St0 = al_at(Spec, 11),
            Grtbl = al_at(Spec, 12),
            Dm = xa_gtyp_deref(al_car(Ms), al_car(Dyn)),
            Av = [Dm],
            Fr0 = xa_gtyp_fresh_from_list(Fntps, nil, al_cdr(Dyn)),
            Fr = xa_gtyp_fresh_tmap_loop([Rawps, Rawret], Alltp, al_car(Fr0), al_cdr(Fr0), St0),
            Tmap1 = al_car(Fr),
            Dyn1 = al_cons(al_car(Dyn), al_cdr(Fr)),
            Iptypes0 = xa_gtyp_raw_list(Rawps, Tmap1, St0, nil),
            Iptypes = case (Fneff =:= nil orelse Fneff =:= []) of
                true -> Iptypes0;
                false -> xa_gtyp_inst_eff_ptypes(Iptypes0, Fneff, nil)
            end,
            Dyn2a = xa_gtyp_strict_pid_fix(Hn, Av, Iptypes, State, al_cdr(xa_gtyp_arg_pairs_fit(Av, Iptypes, Dyn1, 0))),
            _Pe = xa_gtyp_strict_pid_chk_erasure(Hn, Av, Iptypes, State, Dyn2a),
            Dyn2 = xa_gtyp_eff_tp_note_ref(Hn, xa_gtyp_tmap_names(Tmap1), Tmap1, State, Dyn2a),
            Emap = case (Fneff =:= nil orelse Fneff =:= []) of
                true -> nil;
                false ->
                    xa_gtyp_bind_ret_only(
                        Hn,
                        Rawps,
                        Fneff,
                        St0,
                        xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(Iptypes0, Av, nil, nil), Fneff, al_car(Dyn2), nil, nil)
                    )
            end,
            _Effok = case (Fneff =:= nil orelse Fneff =:= []) of
                true -> true;
                false ->
                    xa_gtyp_chk_call_eff_allowed(
                        Hn,
                        xa_gtyp_eff_subst_one(xa_gtyp_fn_cap_eff(Hn, St0), Fneff, Emap, subst, nil),
                        State
                    )
            end,
            Rr = case (not (Rawret =:= nil orelse Rawret =:= [])) of
                true -> Rtmap = xa_gtyp_call_ret_tmap(Hn, Tmap1, Iptypes, Av, al_car(Dyn2), Grtbl),
                Iret0 = xa_gtyp_raw_eval(Rawret, Rtmap, St0, nil),
                Iret = case (Fneff =:= nil orelse Fneff =:= []) of
                    true -> Iret0;
                    false -> xa_gtyp_rw_eff_eval(Iret0, Fneff, Emap, substt, nil)
                end,
                R0 = xa_gtyp_resolve_eval(Iret, al_car(Dyn2), nil),
                al_cons(xa_gtyp_erase_call_uvs(R0, al_cons(Iret, Iptypes)), Dyn2);
                false -> case al_truthy(xa_gtyp_widened_p(Grhit)) of
                    true -> al_cons(nil, Dyn2);
                    false -> case (not (Grhit =:= nil orelse Grhit =:= [])) of
                        true -> Rtmap_1 = xa_gtyp_call_ret_tmap(Hn, Tmap1, Iptypes, Av, al_car(Dyn2), Grtbl),
                        Ufr = xa_gtyp_fresh_uvs_eval(Grhit, Rtmap_1, nil, nil, al_cdr(Dyn2)),
                        Dyn3 = al_cons(al_car(Dyn2), al_nth(2, Ufr)),
                        Iret_1 = case (Fneff =:= nil orelse Fneff =:= []) of
                            true -> al_nth(0, Ufr);
                            false -> xa_gtyp_rw_eff_eval(al_nth(0, Ufr), Fneff, Emap, substt, nil)
                        end,
                        R0_1 = xa_gtyp_resolve_eval(Iret_1, al_car(Dyn3), nil),
                        al_cons(xa_gtyp_erase_call_uvs(R0_1, [Iret_1]), Dyn3);
                        false -> case (al_truthy(Isinf) andalso (Hn =:= Curfn)) of
                            true -> al_cons("__err__", Dyn2);
                            false -> Rbase = case (Fhit =:= nil orelse Fhit =:= []) of
                                true -> nil;
                                false -> xa_gtyp_norm_base(al_cdr(Fhit))
                            end,
                            Iret_2 = case al_truthy(xa_typ_stypes_generic_p(Rbase, St0)) of
                                true -> nil;
                                false -> Rbase
                            end,
                            al_cons(xa_gtyp_resolve_eval(Iret_2, al_car(Dyn2), nil), Dyn2)
                        end
                    end
                end
            end,
            xa_gtyp_gen_union_eval(al_cdr(Ms), Spec, State, al_cdr(Rr), al_cons(al_car(Rr), Acc))
    end.

%% Attempts per-member checking of a 1-arg generic call on closed-union members `ms`, returning `(ret . dyn)`
%% when every member fits or `nil` to fall back to the normal raising path.
xa_gtyp_gen_union_try(Ms, Spec, State, Dyn) ->
    case al_truthy(xa_gtyp_gen_union_fits_p(Ms, Spec, Dyn)) of
        true -> xa_gtyp_gen_union_eval(Ms, Spec, State, Dyn, nil);
        false -> nil
    end.

%% Rejects a call through a function VALUE that would put an argument value into a bottom slot of the function's
%% parameter type (`xa-gtyp-bot-sink-bad-p`): the function was checked or joined assuming that slot empty, as for the
%% `(fn ((Opt __err__)) i64)` join of `(mk (None))` and a `pf` trusting `(Opt (Router !pure))`.
xa_gtyp_chk_bot_sinks(Callee, Args, Fps, State, Dyn) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null((is_list(Fps) andalso Fps =/= []))) of
        true -> true;
        false -> case al_truthy(xa_gtyp_bot_sink_bad_p(al_car(Args), al_car(Fps), al_car(Dyn))) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Callee ++ (" expected " ++ (xa_gtyp_fmt_eval(al_car(Fps), al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(al_car(Args), al_car(Dyn), nil)))))))));
            false -> xa_gtyp_chk_bot_sinks(Callee, al_cdr(Args), al_cdr(Fps), State, Dyn)
        end
    end.

%% Core generic call-site type inference/checking handling polymorphic user functions, higher-order calls,
%% `(future T)` thunks, generic structs/ADTs, tuples, and builtins.
xa_gtyp_apply_call_val(Hn, ArgsOrig, ArgVals0, Env, State, Dyn) ->
    ArgVals = xa_gtyp_primary_list(ArgVals0, al_car(Dyn), nil),
    Hlen = al_len(Hn),
    Hc0 = case (Hlen > 0) of
        true -> al_at(Hn, 0);
        false -> 0
    end,
    case (Hlen =:= 0) of
        true -> case (is_list(ArgVals) andalso ArgVals =/= []) of
            true ->
                xa_gtyp_call_fn_type(
                    "<expr>",
                    al_car(ArgVals),
                    al_cdr(ArgVals),
                    case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                        true -> al_cdr(ArgsOrig);
                        false -> nil
                    end,
                    Env,
                    State,
                    Dyn
                );
            false -> al_cons(nil, Dyn)
        end;
        false -> case ((Hc0 =:= 95) andalso al_truthy(xa_gtyp_apcv_sys_head_p(Hn, ArgVals, Env, State, Dyn))) of
            true -> xa_gtyp_apply_call_val_sys(Hn, ArgsOrig, ArgVals, State, Dyn);
            false -> case ((Hc0 =:= 120) andalso
                (Hn =:= "xa-try") andalso
                (is_list(ArgVals) andalso ArgVals =/= []) andalso
                al_null(al_cdr(ArgVals)) andalso
                al_truthy(xa_gtyp_builtin_head_p(Hn, Env, State)) andalso
                al_truthy(xa_gtyp_fn_arity_pos_p(al_car(ArgVals), Dyn))) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": xa-try expects a 0-argument thunk, got " ++ (al_str(xa_list_len(al_nth(1, xa_gtyp_deref(al_car(ArgVals), al_car(Dyn))))) ++ "-arg function")))));
                false -> Ebh = xa_avl_get(Hn, al_car(Env)),
                case (not (Ebh =:= nil orelse Ebh =:= [])) of
                    true ->
                        Ir = xa_gtyp_env_lookup_inst(al_cdr(Ebh), Dyn),
                        xa_gtyp_call_fn_type(Hn, al_car(Ir), ArgVals, ArgsOrig, Env, State, al_cdr(Ir));
                    false ->
                        Argc = al_len(ArgVals),
                        Curfn = al_at(State, 0),
                        Funs = al_at(State, 1),
                        Ft2 = al_at(State, 2),
                        St0 = al_at(State, 3),
                        Isinf = al_at(State, 6),
                        Ghit = xa_gtyp_raw_signature(Hn, State),
                        IsSp = xa_gtyp_std_poly_p(Hn),
                        Ustd = case al_truthy(IsSp) of
                            true ->
                                ((not al_null(al_at(State, 13))) andalso
                                    (not al_null(xa_sb_get_val((" ?user_std:" ++ Hn), St0))));
                            false -> nil
                        end,
                        IsUfn = case al_truthy(IsSp) of
                            true -> nil;
                            false ->
                                case (not (Ghit =:= nil orelse Ghit =:= [])) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_sb_has_p(Hn, Funs)
                                end
                        end,
                        case al_truthy(xa_gtrec_op_site_p(
                            Hn,
                            Argc,
                            ArgsOrig,
                            ArgVals,
                            case al_truthy(IsSp) of
                                true -> Ustd;
                                false -> IsUfn
                            end,
                            al_car(Dyn)
                        )) of
                            true -> _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                            xa_gtyp_rec_upd_keep_neg(Hn, ArgVals, xa_gtrec_op(Hn, ArgsOrig, ArgVals, State, Dyn), State);
                            false -> case (al_truthy(IsSp) andalso
                                (not al_truthy(Ustd)) andalso
                                al_truthy(xa_gtyp_rawsig_untyped_p(Ghit))) of
                                true -> _Sl_1 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                                xa_gtyp_eval_std_poly(Hn, Argc, ArgsOrig, ArgVals, State, Dyn);
                                false -> case (al_truthy(IsUfn) orelse
                                    (al_truthy(IsSp) andalso
                                        ((not (Ghit =:= nil orelse Ghit =:= [])) orelse al_truthy(xa_sb_has_p(Hn, Funs))))) of
                                    true -> xa_gtyp_apcv_user(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Ghit, Curfn, Ft2, St0, Isinf);
                                    false -> xa_gtyp_apcv_bi(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc)
                                end
                            end
                        end
                end
            end
        end
    end.

%% Tests whether `hn` is one of the privileged `__xa_*` system builtins that `apply-call-val` handles directly: parallel
%% splits (`__xa_par_vec`, `__xa_par_run`, `__xa_par_ref`), bare `__xa_future`, and the 0-arg `__xa_b_xa-try` thunk check.
% local
xa_gtyp_apcv_sys_head_p(Hn, ArgVals, Env, State, Dyn) ->
    case (Hn =:= "__xa_par_vec") of
        true -> true;
        false -> case (Hn =:= "__xa_par_run") of
            true -> true;
            false -> case (Hn =:= "__xa_par_ref") of
                true -> true;
                false -> case (Hn =:= "__xa_future") of
                    true -> true;
                    false -> case ((Hn =:= "__xa_b_xa-try") andalso
                        (is_list(ArgVals) andalso ArgVals =/= []) andalso
                        al_null(al_cdr(ArgVals)) andalso
                        al_truthy(xa_gtyp_builtin_head_p(Hn, Env, State)) andalso
                        al_truthy(xa_gtyp_fn_arity_pos_p(al_car(ArgVals), Dyn))) of
                        true -> true;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Types a privileged `__xa_*` system call: `par-vec` threads worker purity and tuple shape, `par-run` carries the
%% thunk's return, `par-ref` indexes a tuple literal, `__xa_future` wraps a pure lambda's return, and `__xa_b_xa-try`
%% without a 0-arg thunk raises.
% local
xa_gtyp_apply_call_val_sys(Hn, ArgsOrig, ArgVals, State, Dyn) ->
    case (Hn =:= "__xa_par_vec") of
        true -> _Wp = xa_gtyp_chk_workers_pure("par-let", ArgVals, State, Dyn),
        al_cons(xa_gtyp_par_vec_slots(ArgVals, al_car(Dyn), nil), Dyn);
        false -> case (Hn =:= "__xa_par_run") of
            true -> al_cons(case (is_list(ArgVals) andalso ArgVals =/= []) of
    true -> xa_gtyp_deref(al_car(ArgVals), al_car(Dyn));
    false -> "vec"
end, Dyn);
            false -> case (Hn =:= "__xa_par_ref") of
                true -> case ((xa_list_len(ArgVals) =:= 2) andalso
                    is_number(al_nth(1, ArgsOrig)) andalso
                    (not is_float(al_nth(1, ArgsOrig)))) of
                    true ->
                        Pv = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                        Idx = al_nth(1, ArgsOrig),
                        case ((is_list(Pv) andalso Pv =/= []) andalso
                            (al_car(Pv) =:= "g") andalso
                            (al_nth(1, Pv) =:= "tuple") andalso
                            (Idx >= 0) andalso
                            (Idx < xa_list_len(al_nth(2, Pv)))) of
                            true -> al_cons(xa_gtyp_resolve_eval(al_nth(Idx, al_nth(2, Pv)), al_car(Dyn), nil), Dyn);
                            false -> al_cons(nil, Dyn)
                        end;
                    false -> al_cons(nil, Dyn)
                end;
                false -> case (Hn =:= "__xa_future") of
                    true -> T0 = case (is_list(ArgVals) andalso ArgVals =/= []) of
                        true -> xa_gtyp_deref(al_car(ArgVals), al_car(Dyn));
                        false -> nil
                    end,
                    _Wp_1 = xa_gtyp_chk_worker_pure("future", T0, State, Dyn),
                    case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                        true -> al_cons(["g", "future", [xa_gtyp_primary_type(al_nth(2, T0), al_car(Dyn))]], Dyn);
                        false -> al_cons("future", Dyn)
                    end;
                    false -> error(("Type error in " ++ (al_at(State, 0) ++ (": xa-try expects a 0-argument thunk, got " ++ (al_str(xa_list_len(al_nth(1, xa_gtyp_deref(al_car(ArgVals), al_car(Dyn))))) ++ "-arg function")))))
                end
            end
        end
    end.

%% `apply-call-val` user/generic/mono function arm: splits into three sub-cases by whether `midx` holds a mono entry,
%% `ghit` is absent (plain concrete signature), or the generic raw-signature path with fresh tmap, lit args, and effect
%% polymorphism.
% local
xa_gtyp_apcv_user(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Ghit, Curfn, Ft2, St0, Isinf) ->
    Grhit = xa_sb_get_val(Hn, al_at(State, 5)),
    _Ph = xa_gtyp_chk_pure_ho_args(Hn, ArgVals, State, Dyn),
    Midx = al_at(State, 11),
    Mono = case (al_truthy(Ghit) andalso al_truthy(Midx)) of
        true -> maps:get(Hn, Midx, nil);
        false -> nil
    end,
    case (not (Mono =:= nil orelse Mono =:= [])) of
        true -> xa_gtyp_apcv_mono(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Grhit, Curfn, Ft2, St0, Isinf, Mono);
        false -> case (Ghit =:= nil orelse Ghit =:= []) of
            true -> xa_gtyp_apcv_plain(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Grhit, Curfn, Ft2, St0, Isinf);
            false -> xa_gtyp_apcv_gen(
                Hn,
                ArgsOrig,
                ArgVals,
                Env,
                State,
                Dyn,
                Argc,
                Ghit,
                Grhit,
                Curfn,
                Ft2,
                St0,
                Isinf,
                al_at(State, 5)
            )
        end
    end.

%% `apcv-user` sub-case: a monomorphized generic entry `(mono ...)` was precomputed for `(hn, argc)`; checks arg
%% counts/types/strictness and, when the mono carries an exact return, returns it, else falls through to the generic or
%% concrete signature's result.
% local
xa_gtyp_apcv_mono(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Grhit, Curfn, Ft2, St0, Isinf, Mono) ->
    case (not (Argc =:= al_at(Mono, 0))) of
        true -> al_cons(nil, Dyn);
        false ->
            Iptypes = al_at(Mono, 1),
            Dyn2 = case al_truthy(al_at(Mono, 5)) of
                true ->
                    Dyn2a = xa_gtyp_chk_any_args(Hn, ArgVals, State, Dyn),
                    _Sl = case al_truthy(al_at(State, 10)) of
                        true -> xa_gtyp_chk_strict_lam_args(ArgsOrig, Iptypes, State, Dyn2a);
                        false -> true
                    end,
                    Dyn2a;
                false ->
                    Hasc = al_at(Mono, 4),
                    La = case al_truthy(Hasc) of
                        true -> xa_gtyp_lit_args(ArgsOrig, ArgVals, Iptypes, Env, State, Dyn, nil);
                        false -> al_cons(ArgVals, Dyn)
                    end,
                    Dyn2a_1 = xa_gtyp_chk_arg_pairs(Hn, al_car(La), Iptypes, State, al_cdr(La)),
                    _Pe = xa_gtyp_strict_pid_chk_erasure(Hn, al_car(La), Iptypes, State, Dyn2a_1),
                    _Sl_1 = case al_truthy(al_at(State, 10)) of
                        true -> xa_gtyp_chk_strict_lam_args(ArgsOrig, Iptypes, State, Dyn2a_1);
                        false -> true
                    end,
                    case al_truthy(Hasc) of
                        true -> xa_gtyp_refine_lambda_args(Hn, ArgsOrig, ArgVals, Iptypes, Env, State, Dyn2a_1);
                        false -> Dyn2a_1
                    end
            end,
            case al_truthy(al_at(Mono, 2)) of
                true -> al_cons(al_at(Mono, 3), Dyn2);
                false -> case al_truthy(xa_gtyp_widened_p(Grhit)) of
                    true -> al_cons(nil, Dyn2);
                    false -> case (not (Grhit =:= nil orelse Grhit =:= [])) of
                        true -> Ufr = xa_gtyp_fresh_uvs_eval(Grhit, nil, nil, nil, al_cdr(Dyn2)),
                        Dyn3 = al_cons(al_car(Dyn2), al_nth(2, Ufr)),
                        R0 = xa_gtyp_resolve_eval(al_nth(0, Ufr), al_car(Dyn3), nil),
                        al_cons(xa_gtyp_erase_call_uvs(R0, [al_nth(0, Ufr)]), Dyn3);
                        false -> case (al_truthy(Isinf) andalso (Hn =:= Curfn)) of
                            true -> al_cons("__err__", Dyn2);
                            false -> Fhit = xa_sb_get_val(Hn, Ft2),
                            Rbase = case (Fhit =:= nil orelse Fhit =:= []) of
                                true -> nil;
                                false -> xa_gtyp_norm_base(al_cdr(Fhit))
                            end,
                            Iret = case al_truthy(xa_typ_stypes_generic_p(Rbase, St0)) of
                                true -> nil;
                                false -> Rbase
                            end,
                            al_cons(xa_gtyp_resolve_eval(Iret, al_car(Dyn2), nil), Dyn2)
                        end
                    end
                end
            end
    end.

%% `apcv-user` sub-case: no raw-signature for `hn` (`ghit` absent); uses the pre-indexed `fnent` or the `ft2`
%% concrete signature, checks args against `ptypes`, and threads the inferred return (or the generic `grhit` fresh
%% uvar) back.
% local
xa_gtyp_apcv_plain(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Grhit, Curfn, Ft2, St0, Isinf) ->
    Fnidx = al_at(State, 12),
    Fnent = case (Fnidx =:= nil orelse Fnidx =:= []) of
        true -> nil;
        false -> maps:get(Hn, Fnidx, nil)
    end,
    Fhit = case (not (Fnent =:= nil orelse Fnent =:= [])) of
        true -> nil;
        false -> xa_sb_get_val(Hn, Ft2)
    end,
    Ptypes = case (not (Fnent =:= nil orelse Fnent =:= [])) of
        true -> al_at(Fnent, 1);
        false -> case (Fhit =:= nil orelse Fhit =:= []) of
            true -> nil;
            false -> xa_gtyp_norm_list(al_car(Fhit), nil)
        end
    end,
    Hasf = ((not (Fnent =:= nil orelse Fnent =:= [])) orelse (not (Fhit =:= nil orelse Fhit =:= []))),
    Par = case (not (Fnent =:= nil orelse Fnent =:= [])) of
        true -> al_at(Fnent, 0);
        false -> xa_list_len(Ptypes)
    end,
    _Sl = case al_truthy(al_at(State, 10)) of
        true -> xa_gtyp_chk_strict_lam_args(ArgsOrig, Ptypes, State, Dyn);
        false -> true
    end,
    _Nt = xa_nt_gchk_call(Hn, Argc, ArgVals, State, Dyn),
    Dyn1 = case al_truthy(xa_gtyp_gen_pred_call_p(Hn, Argc, State)) of
        true -> Dyn;
        false -> case (al_truthy(Hasf) andalso
            (Argc =:= Par) andalso
            ((Fnent =:= nil orelse Fnent =:= []) orelse al_null(al_at(Fnent, 4)))) of
            true -> La = case ((Fnent =:= nil orelse Fnent =:= []) orelse al_truthy(al_at(Fnent, 3))) of
                true -> xa_gtyp_lit_args(ArgsOrig, ArgVals, Ptypes, Env, State, Dyn, nil);
                false -> al_cons(ArgVals, Dyn)
            end,
            Dn = xa_gtyp_chk_arg_pairs(Hn, al_car(La), Ptypes, State, al_cdr(La)),
            _Pe = xa_gtyp_strict_pid_chk_erasure(Hn, al_car(La), Ptypes, State, Dn),
            Dn;
            false -> case ((Hasf =:= nil orelse Hasf =:= []) orelse (Argc =:= Par)) of
                true -> xa_gtyp_chk_any_args(Hn, ArgVals, State, Dyn);
                false -> Dyn
            end
        end
    end,
    case al_truthy(xa_gtyp_widened_p(Grhit)) of
        true -> al_cons(nil, Dyn1);
        false -> case (not (Grhit =:= nil orelse Grhit =:= [])) of
            true -> Fr = xa_gtyp_fresh_uvs_eval(Grhit, nil, nil, nil, al_cdr(Dyn1)),
            Rt = xa_gtyp_resolve_eval(al_nth(0, Fr), al_car(Dyn1), nil),
            [Rt | al_cons(al_car(Dyn1), al_nth(2, Fr))];
            false -> case (al_truthy(Isinf) andalso (Hn =:= Curfn)) of
                true -> al_cons("__err__", Dyn1);
                false -> case (not (Fnent =:= nil orelse Fnent =:= [])) of
                    true -> al_cons(al_at(Fnent, 2), Dyn1);
                    false -> Rbase = case (Fhit =:= nil orelse Fhit =:= []) of
                        true -> nil;
                        false -> xa_gtyp_norm_base(al_cdr(Fhit))
                    end,
                    Rt_1 = case al_truthy(xa_typ_stypes_generic_p(Rbase, St0)) of
                        true -> nil;
                        false -> Rbase
                    end,
                    al_cons(Rt_1, Dyn1)
                end
            end
        end
    end.

%% `apcv-user` sub-case: full generic raw-signature path. Builds a fresh tmap, maps raw params and return through it,
%% threads effect-polymorphic `fneff` substitution, tries a union-fanout when `argc` is 1, and otherwise checks args
%% before computing the return value.
% local
xa_gtyp_apcv_gen(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Ghit, Grhit, Curfn, Ft2, St0, Isinf, Grtbl) ->
    Rawps = al_car(Ghit),
    Rawret = al_cdr(Ghit),
    case (not (Argc =:= xa_list_len(Rawps))) of
        true -> al_cons(nil, Dyn);
        false ->
            Fhit = xa_sb_get_val(Hn, Ft2),
            Fntps = xa_sb_get_val((" ?gfntp:" ++ Hn), St0),
            Fneff = xa_sb_get_val((" ?gfneff:" ++ Hn), St0),
            Fr0 = xa_gtyp_fresh_from_list(Fntps, nil, al_cdr(Dyn)),
            Alltp = xa_sb_get_val(" ?all_tparams", St0),
            Fr = xa_gtyp_fresh_tmap_loop([Rawps, Rawret], Alltp, al_car(Fr0), al_cdr(Fr0), St0),
            Tmap1 = al_car(Fr),
            Dyn1 = al_cons(al_car(Dyn), al_cdr(Fr)),
            Iptypes0 = xa_gtyp_raw_list(Rawps, Tmap1, St0, nil),
            Iptypes = case (Fneff =:= nil orelse Fneff =:= []) of
                true -> Iptypes0;
                false -> xa_gtyp_inst_eff_ptypes(Iptypes0, Fneff, nil)
            end,
            La = xa_gtyp_lit_args(ArgsOrig, ArgVals, Iptypes, Env, State, Dyn1, nil),
            D0 = case (Argc =:= 1) of
                true -> xa_gtyp_deref(al_car(al_car(La)), al_car(al_cdr(La)));
                false -> nil
            end,
            Ucheck = case ((Argc =:= 1) andalso
                al_truthy(xa_gtyp_or_p(D0)) andalso
                al_pairp(al_nth(1, D0)) andalso
                al_pairp(al_cdr(al_nth(1, D0))) andalso
                (xa_list_len(al_nth(1, D0)) =< xa_gtyp_or_lim()) andalso
                (al_car(xa_gtyp_arg_pairs_fit(al_car(La), Iptypes, al_cdr(La), 0)) >= 0)) of
                true ->
                    xa_gtyp_gen_union_try(
                        al_nth(1, D0),
                        al_vec([Hn, Rawps, Rawret, Fhit, Fntps, Fneff, Alltp, Grhit, Isinf, Curfn, Ft2, St0, Grtbl]),
                        State,
                        Dyn
                    );
                false -> nil
            end,
            case (not (Ucheck =:= nil orelse Ucheck =:= [])) of
                true -> Ucheck;
                false ->
                    xa_gtyp_apcv_gen_check(
                        Hn,
                        ArgsOrig,
                        ArgVals,
                        Env,
                        State,
                        Dyn,
                        Argc,
                        Rawps,
                        Rawret,
                        Fhit,
                        Fneff,
                        Tmap1,
                        Iptypes0,
                        Iptypes,
                        La,
                        Grhit,
                        Curfn,
                        Ft2,
                        St0,
                        Isinf,
                        Grtbl
                    )
            end
    end.

%% Finalizes `apcv-gen`: checks args, applies strict-lam/arg refinements, substitutes `fneff` into the return type and
%% through the capability check, and returns either the raw-return projection, a fresh-uvar generic return, or the
%% concrete fn-type return.
% local
xa_gtyp_apcv_gen_check(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc, Rawps, Rawret, Fhit, Fneff, Tmap1, Iptypes0, Iptypes, La, Grhit, Curfn, Ft2, St0, Isinf, Grtbl) ->
    Dyn2a = xa_vlu_chk_arg_pairs_tmap(Hn, al_car(La), Iptypes, Tmap1, State, al_cdr(La)),
    _Pe = xa_gtyp_strict_pid_chk_erasure(Hn, al_car(La), Iptypes, State, Dyn2a),
    _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, Iptypes, State, Dyn2a),
    Dyn2b = xa_gtyp_refine_lambda_args(Hn, ArgsOrig, ArgVals, Iptypes, Env, State, Dyn2a),
    Dyn2 = xa_gtyp_eff_tp_note_ref(Hn, xa_gtyp_tmap_names(Tmap1), Tmap1, State, Dyn2b),
    Emap = case (Fneff =:= nil orelse Fneff =:= []) of
        true -> nil;
        false ->
            xa_gtyp_bind_ret_only(
                Hn,
                Rawps,
                Fneff,
                St0,
                xa_gtyp_bind_eff_work(
                    xa_gtyp_push_eff_pairs(Iptypes0, ArgVals, nil, nil),
                    Fneff,
                    al_car(Dyn2),
                    nil,
                    nil
                )
            )
    end,
    _Effok = case (Fneff =:= nil orelse Fneff =:= []) of
        true -> true;
        false ->
            xa_gtyp_chk_call_eff_allowed(
                Hn,
                xa_gtyp_eff_subst_one(xa_gtyp_fn_cap_eff(Hn, St0), Fneff, Emap, subst, nil),
                State
            )
    end,
    case (not (Rawret =:= nil orelse Rawret =:= [])) of
        true -> Rtmap = xa_gtyp_call_ret_tmap(Hn, Tmap1, Iptypes, ArgVals, al_car(Dyn2), Grtbl),
        Iret0 = xa_gtyp_raw_eval(Rawret, Rtmap, St0, nil),
        Iret = case (Fneff =:= nil orelse Fneff =:= []) of
            true -> Iret0;
            false -> xa_gtyp_rw_eff_eval(Iret0, Fneff, Emap, substt, nil)
        end,
        R0 = xa_gtyp_resolve_eval(Iret, al_car(Dyn2), nil),
        al_cons(xa_gtyp_erase_call_uvs(R0, al_cons(Iret, Iptypes)), Dyn2);
        false -> case al_truthy(xa_gtyp_widened_p(Grhit)) of
            true -> al_cons(nil, Dyn2);
            false -> case (not (Grhit =:= nil orelse Grhit =:= [])) of
                true -> Rtmap_1 = xa_gtyp_call_ret_tmap(Hn, Tmap1, Iptypes, ArgVals, al_car(Dyn2), Grtbl),
                Ufr = xa_gtyp_fresh_uvs_eval(Grhit, Rtmap_1, nil, nil, al_cdr(Dyn2)),
                Dyn3 = al_cons(al_car(Dyn2), al_nth(2, Ufr)),
                Iret_1 = case (Fneff =:= nil orelse Fneff =:= []) of
                    true -> al_nth(0, Ufr);
                    false -> xa_gtyp_rw_eff_eval(al_nth(0, Ufr), Fneff, Emap, substt, nil)
                end,
                R0_1 = xa_gtyp_resolve_eval(Iret_1, al_car(Dyn3), nil),
                al_cons(xa_gtyp_erase_call_uvs(R0_1, [Iret_1]), Dyn3);
                false -> case (al_truthy(Isinf) andalso (Hn =:= Curfn)) of
                    true -> al_cons("__err__", Dyn2);
                    false -> Rbase = case (Fhit =:= nil orelse Fhit =:= []) of
                        true -> nil;
                        false -> xa_gtyp_norm_base(al_cdr(Fhit))
                    end,
                    Iret_2 = case al_truthy(xa_typ_stypes_generic_p(Rbase, St0)) of
                        true -> nil;
                        false -> Rbase
                    end,
                    al_cons(xa_gtyp_resolve_eval(Iret_2, al_car(Dyn2), nil), Dyn2)
                end
            end
        end
    end.

%% `apply-call-val` builtin arm: fast monomorphic bi-switch on `(at hn 0)`, then slow-path for `error`, `vec`, `at`,
%% `put`, `vec-make`, packed vectors, higher-order (`map`/`filter`/...), and `eval-bi-poly`-dispatched ops.
% local
xa_gtyp_apcv_bi(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc) ->
    Hn_1 = xa_bi_name(Hn),
    _Dop = xa_trdyn_bi_opaque(Hn_1, ArgVals, State, Dyn),
    _Nte = xa_nt_gchk_call(Hn_1, Argc, ArgVals, State, Dyn),
    FastBi = case al_truthy(xa_nt_cast_head_p(Hn_1)) of
        true -> slow;
        false -> xa_gtyp_apcv_fast_bi(Hn_1, Argc, ArgVals, State)
    end,
    case al_truthy(xa_nt_cast_head_p(Hn_1)) of
        true -> al_cons(xa_nt_gcast_term(ArgsOrig, State), Dyn);
        false -> case (not (FastBi =:= slow)) of
            true -> al_cons(FastBi, Dyn);
            false -> case ((Hn_1 =:= "error") orelse (Hn_1 =:= "__xa_contract_fail")) of
                true -> _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                al_cons("__err__", Dyn);
                false -> case (Hn_1 =:= "not") of
                    true -> _Sl_1 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                    al_cons("bool", Dyn);
                    false -> case ((Hn_1 =:= "vec") orelse
                        (Hn_1 =:= "__xa_raw_f64_struct") orelse
                        (Hn_1 =:= "__xa_raw_i64_struct")) of
                        true -> _Sl_2 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                        xa_gtyp_eval_vec(Hn_1, ArgsOrig, ArgVals, State, Dyn);
                        false -> case (Hn_1 =:= "__xa_raw_f64_ref") of
                            true -> al_cons("f64", Dyn);
                            false -> case (Hn_1 =:= "__xa_raw_i64_ref") of
                                true -> al_cons("i64", Dyn);
                                false -> case ((Hn_1 =:= "__xa_plain_vec_p") orelse
                                    (Hn_1 =:= "__xa_raw_f64_struct_p") orelse
                                    (Hn_1 =:= "__xa_raw_i64_struct_p")) of
                                    true -> al_cons("bool", Dyn);
                                    false -> case (((Hn_1 =:= "vec-ref") orelse (Hn_1 =:= "at")) andalso (Argc =:= 2)) of
                                        true -> _Sl_3 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                                        Dyn1 = case (Hn_1 =:= "at") of
                                            true -> xa_gtyp_chk_bi_args(Hn_1, Argc, ArgVals, 0, State, Dyn);
                                            false -> Dyn
                                        end,
                                        xa_gtyp_eval_vecref(Hn_1, ArgsOrig, ArgVals, Env, State, Dyn1);
                                        false -> case (((Hn_1 =:= "vec-set") orelse (Hn_1 =:= "put")) andalso (Argc =:= 3)) of
                                            true -> _Sl_4 = xa_gtyp_chk_strict_lam_args(
                                                ArgsOrig,
                                                xa_gtyp_vecset_strict_exps(ArgsOrig, ArgVals, al_car(Dyn)),
                                                State,
                                                Dyn
                                            ),
                                            xa_gtyp_upd_keep_neg(
                                                Hn_1,
                                                al_cdr(ArgVals),
                                                xa_gtyp_eval_vecset(Hn_1, ArgsOrig, ArgVals, State, Dyn),
                                                State
                                            );
                                            false -> case ((Hn_1 =:= "vec-make") andalso (Argc =:= 2)) of
                                                true -> _Sl_5 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                                                xa_gtyp_eval_vec_make(ArgsOrig, ArgVals, Env, State, Dyn);
                                                false -> case al_truthy(xa_vlu_bi_p(Hn_1, Argc)) of
                                                    true -> _Sl_6 = case (Hn_1 =:= "vec-push") of
                                                        true -> true;
                                                        false -> xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn)
                                                    end,
                                                    xa_vlu_eval_bi(Hn_1, Argc, ArgsOrig, ArgVals, Env, State, Dyn);
                                                    false -> case al_truthy(xa_gtyp_packed_bi_p(Hn_1, Argc)) of
                                                        true -> _Sl_7 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                                                        Pres = xa_gtyp_eval_packed_vecn(Hn_1, Argc, ArgsOrig, ArgVals, Env, State, Dyn),
                                                        case (not (Pres =:= nil orelse Pres =:= [])) of
                                                            true -> Pres;
                                                            false ->
                                                                Dyn1_1 = xa_gtyp_chk_bi_args(Hn_1, Argc, ArgVals, 0, State, Dyn),
                                                                al_cons(xa_gtyp_norm_base(xa_typ_builtin_ret(Hn_1, Argc)), Dyn1_1)
                                                        end;
                                                        false -> xa_gtyp_apcv_bi_slow(Hn_1, ArgsOrig, ArgVals, Env, State, Dyn, Argc)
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

%% Fast monomorphic typing lookup for a handful of builtins keyed by `(at hn 0)`; returns the result base type or
%% `'slow` to fall through.
% local
xa_gtyp_apcv_fast_bi(Hn, Argc, ArgVals, State) ->
    case (al_null(al_at(State, 10)) andalso (al_len(Hn) > 0)) of
        true ->
            case al_at(Hn, 0) of
                98 -> case ((Argc =:= 2) andalso (Hn =:= "byte")) of
                    true ->
                        T0 = al_nth(0, ArgVals),
                        T1 = al_nth(1, ArgVals),
                        case (((T0 =:= nil orelse T0 =:= []) orelse (T0 =:= "str")) andalso
                            ((T1 =:= nil orelse T1 =:= []) orelse (T1 =:= "i64"))) of
                            true -> "i64";
                            false -> slow
                        end;
                    false -> slow
                end;
                99 -> case ((Argc =:= 2) andalso (Hn =:= "cat")) of
                    true ->
                        T0_1 = al_nth(0, ArgVals),
                        T1_1 = al_nth(1, ArgVals),
                        case (((T0_1 =:= nil orelse T0_1 =:= []) orelse (T0_1 =:= "str")) andalso
                            ((T1_1 =:= nil orelse T1_1 =:= []) orelse (T1_1 =:= "str"))) of
                            true -> "str";
                            false -> slow
                        end;
                    false -> slow
                end;
                101 -> case ((Argc =:= 2) andalso ((Hn =:= "eq") orelse (Hn =:= "equal"))) of
                    true -> xa_trdyn_eq_chk(ArgVals, State, "bool");
                    false -> slow
                end;
                102 -> case ((Argc =:= 1) andalso (Hn =:= "f64p")) of
                    true -> "bool";
                    false -> case ((Argc =:= 2) andalso (al_len(Hn) >= 3) andalso (al_at(Hn, 1) =:= 120)) of
                        true -> T0_2 = al_nth(0, ArgVals),
                        T1_2 = al_nth(1, ArgVals),
                        case (((T0_2 =:= nil orelse T0_2 =:= []) orelse (T0_2 =:= "i64")) andalso
                            ((T1_2 =:= nil orelse T1_2 =:= []) orelse (T1_2 =:= "i64"))) of
                            true ->
                                case al_truthy(xa_str_in(
                                    Hn,
                                    "fx+",
                                    "fx-",
                                    "fx*",
                                    "fx/",
                                    "fxmod",
                                    "fxand",
                                    "fxor",
                                    "fxxor",
                                    "fxshl",
                                    "fxshr",
                                    "fxmulhi"
                                )) of
                                    true -> "i64";
                                    false -> case al_truthy(xa_str_in(Hn, "fx=", "fx<", "fx>", "fx<=", "fx>=")) of
                                        true -> "bool";
                                        false -> slow
                                    end
                                end;
                            false -> slow
                        end;
                        false -> slow
                    end
                end;
                109 -> case ((Argc =:= 1) andalso (Hn =:= "mapp")) of
                    true -> "bool";
                    false -> slow
                end;
                110 -> case ((Argc =:= 1) andalso ((Hn =:= "null") orelse (Hn =:= "not") orelse (Hn =:= "numberp"))) of
                    true -> "bool";
                    false -> slow
                end;
                112 -> case ((Argc =:= 1) andalso (Hn =:= "pairp")) of
                    true -> "bool";
                    false -> slow
                end;
                115 -> case ((Argc =:= 1) andalso (Hn =:= "str")) of
                    true -> "str";
                    false -> case ((Argc =:= 1) andalso ((Hn =:= "symbolp") orelse (Hn =:= "stringp"))) of
                        true -> "bool";
                        false -> slow
                    end
                end;
                118 -> case ((Argc =:= 1) andalso (Hn =:= "vecp")) of
                    true -> "bool";
                    false -> slow
                end;
                _ -> slow
            end;
        false -> slow
    end.

%% `apcv-bi` slow-path fallback: higher-order builtin override, then `eval-bi-poly`-handled polymorphic ops, and
%% finally the generic numeric/comparison/`int` bi result or the declared builtin return.
% local
xa_gtyp_apcv_bi_slow(Hn, ArgsOrig, ArgVals, Env, State, Dyn, Argc) ->
    Hores = xa_gtyp_eval_ho_bi(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn),
    case (not (Hores =:= nil orelse Hores =:= [])) of
        true -> Hores;
        false ->
            _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
            Pres = xa_gtyp_eval_bi_poly(Hn, Argc, ArgsOrig, ArgVals, State, Dyn),
            case (not (Pres =:= nil orelse Pres =:= [])) of
                true -> Pres;
                false ->
                    Dyn1 = xa_gtyp_chk_bi_args(Hn, Argc, ArgVals, 0, State, Dyn),
                    case ((Hn =:= "int") andalso (Argc =:= 1)) of
                        true -> T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn1)),
                        al_cons(case ((T0 =:= "f64") orelse (T0 =:= "i64")) of
    true -> "i64";
    false -> case ((T0 =:= "int") orelse (T0 =:= "num")) of
        true -> "int";
        false -> nil
    end
end, Dyn1);
                        false -> case al_truthy(xa_str_in(Hn, "+", "-", "*", "/")) of
                            true -> Dyn2 = xa_gtyp_chk_num_ops(Hn, ArgVals, State, Dyn1),
                            al_cons(case (Argc > 0) of
    true -> xa_gtyp_num_res_type(ArgVals, al_car(Dyn2), "i64");
    false -> "i64"
end, Dyn2);
                            false -> case ((Hn =:= "mod") andalso (Argc =:= 2)) of
                                true -> al_cons(xa_gtyp_num_res_type(al_cdr(ArgVals), al_car(Dyn1), "i64"), Dyn1);
                                false -> case al_truthy(xa_str_in(Hn, "<", "<=", ">", ">=", "=")) of
                                    true -> Dyn2_1 = xa_gtyp_chk_num_ops(Hn, ArgVals, State, Dyn1),
                                    al_cons("bool", Dyn2_1);
                                    false -> case al_truthy(xa_str_in(Hn, "assoc", "member")) of
                                        true -> xa_gtyp_upd_keep_neg(
                                            Hn,
                                            ArgVals,
                                            al_cons(xa_gtyp_norm_base(xa_typ_builtin_ret(Hn, Argc)), Dyn1),
                                            State
                                        );
                                        false -> al_cons(xa_gtyp_bi_ret_type(Hn, Argc), Dyn1)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Builds `(arm-progn . refined-arm-env)` work items for every `case` clause using `xa-gtyp-case-arm-env`.
xa_gtyp_push_case_items(Scrut, Cls, Env, State, Dyn, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> xa_gtyp_push_case_items(Scrut, al_cdr(Cls), Env, State, Dyn, Acc);
                false ->
                    Aenv = xa_gtyp_case_arm_env(Scrut, Cl, Env, State, Dyn),
                    xa_gtyp_push_case_items(
                        Scrut,
                        al_cdr(Cls),
                        Env,
                        State,
                        Dyn,
                        al_cons(al_cons(xa_mac_mk_progn(al_cdr(Cl)), Aenv), Acc)
                    )
            end
    end.

%% Checks whether a `case` form has an `else`/`t` default arm (required to avoid widening its join type to `nil`).
xa_gtyp_case_has_def_p(Cls, Hasdef) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Hasdef;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    xa_gtyp_case_has_def_p(
                        al_cdr(Cls),
                        case Hasdef of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_case_is_def_head_p(al_car(Cl))
                        end
                    )
            end
    end.

%% Expected argument type for `mut-bytes-*` builtins at `(argc, idx)`, or `0` (any).
xa_typ_mut_bytes_arg_type(Hn, Argc, Idx) ->
    case (not al_truthy(string_eq_at(Hn, 0, "mut-bytes-"))) of
        true -> 0;
        false -> case ((Argc =:= 1) andalso (Hn =:= "mut-bytes-len")) of
            true -> "mut-bytes";
            false -> case ((Argc =:= 2) andalso
                al_truthy(xa_str_in(Hn, "mut-bytes-u8-at", "mut-bytes-u16-at", "mut-bytes-u32-at", "mut-bytes-i64-at"))) of
                true -> case (Idx =:= 0) of
                    true -> "mut-bytes";
                    false -> 1
                end;
                false -> case ((Argc =:= 3) andalso
                    al_truthy(xa_str_in(Hn, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!"))) of
                    true -> case (Idx =:= 0) of
                        true -> "mut-bytes";
                        false -> 1
                    end;
                    false -> case ((Argc =:= 3) andalso (Hn =:= "mut-bytes-set-i64!")) of
                        true -> case (Idx =:= 0) of
                            true -> "mut-bytes";
                            false -> case (Idx =:= 1) of
                                true -> 1;
                                false -> "int"
                            end
                        end;
                        false -> case ((Argc =:= 4) andalso (Hn =:= "mut-bytes-fill!")) of
                            true -> case (Idx =:= 0) of
                                true -> "mut-bytes";
                                false -> 1
                            end;
                            false -> case ((Argc =:= 5) andalso (Hn =:= "mut-bytes-copy-from!")) of
                                true -> case (Idx =:= 0) of
                                    true -> "mut-bytes";
                                    false -> case (Idx =:= 2) of
                                        true -> 0;
                                        false -> 1
                                    end
                                end;
                                false -> case ((Argc =:= 6) andalso (Hn =:= "mut-bytes-swizzle4!")) of
                                    true -> case (Idx =:= 0) of
                                        true -> "mut-bytes";
                                        false -> case (Idx =:= 2) of
                                            true -> 0;
                                            false -> 1
                                        end
                                    end;
                                    false -> case ((Argc =:= 9) andalso
                                        al_truthy(xa_str_in(Hn, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!"))) of
                                        true -> case (Idx =:= 2) of
                                            true -> "mut-bytes";
                                            false -> case ((Idx =:= 4) orelse (Idx =:= 6)) of
                                                true -> 0;
                                                false -> 1
                                            end
                                        end;
                                        false -> case ((Argc =:= 9) andalso (Hn =:= "mut-bytes-yuv420-to-rgba!")) of
                                            true -> case (Idx =:= 0) of
                                                true -> "mut-bytes";
                                                false -> case ((Idx =:= 2) orelse (Idx =:= 3) orelse (Idx =:= 4)) of
                                                    true -> 0;
                                                    false -> 1
                                                end
                                            end;
                                            false -> 0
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

%% Tests whether a resolved generic type never holds `nil` at runtime: scalar, string, symbol, slice, pid, packed
%% vector, struct/ADT, function and non-`list` container types; `any`, `bool`, `list`, `(? T)` and variables may.
xa_gtyp_never_nil_p(Tp) ->
    case is_list(Tp) of
        true -> case xa_typ_is_struct_p(Tp) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case xa_sym_lit_p(Tp) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_str_in(
                            Tp,
                            "i64",
                            "f64",
                            "str",
                            "sym",
                            "slice",
                            "strbuf",
                            "ext-bytes",
                            "mut-bytes",
                            "pid",
                            "vec",
                            "pvec",
                            "map",
                            "pair",
                            "fn",
                            "future",
                            "i64-vec",
                            "f64-vec",
                            "f32-vec",
                            "i32-vec",
                            "u8-vec"
                        )
                end
        end;
        false -> case al_null((is_list(Tp) andalso Tp =/= [])) of
            true -> nil;
            false -> case (al_car(Tp) =:= "fn") of
                true -> true;
                false -> case ((al_car(Tp) =:= "g") orelse (al_car(Tp) =:= "m")) of
                    true -> (is_list(al_nth(1, Tp)) andalso (not (al_nth(1, Tp) =:= "list")));
                    false -> case (al_car(Tp) =:= "h") of
                        true -> (al_nth(1, Tp) =:= "vec");
                        false -> case (al_car(Tp) =:= "vn") of
                            true -> true;
                            false -> case (al_car(Tp) =:= "or") of
                                true -> xa_gtyp_never_nil_all_p(al_nth(1, Tp));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tests whether every member of a closed union never holds `nil` at runtime.
xa_gtyp_never_nil_all_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xa_gtyp_never_nil_p(al_car(Ms))) of
            true -> xa_gtyp_never_nil_all_p(al_cdr(Ms));
            false -> nil
        end
    end.

%% Recognizes a `cond` test naming an unmutated local whose flow-refined generic type never holds `nil`, so the clause
%% always runs (a nullable, `bool` or untyped local keeps the fallthrough).
xa_gtyp_cond_local_never_nil_p(Test, Env, State, Subst) ->
    case ((Test =:= nil orelse Test =:= []) orelse al_null(is_atom(Test))) of
        true -> nil;
        false ->
            Nm = al_str(Test),
            Hit = xa_avl_get(Nm, al_car(Env)),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    case al_null(xa_sb_has_p(Nm, al_at(State, 4))) of
                        true ->
                            xa_gtyp_never_nil_p(xa_gtyp_deref(al_cdr(Hit), Subst));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Pushes the paired structural children of `a` and `b` so `xa-gtyp-ja-wash-loop` detects any join-synthesized `"ja"`
%% paired against a negative-obligation member at top level or inside a compound type (including het-vec vs tuple).
% local
xa_gtyp_ja_wash_push(A, B, Rem, Subst) ->
    case ((is_list(A) andalso A =/= []) andalso
        (al_car(A) =:= "?") andalso
        (is_list(B) andalso B =/= []) andalso
        (al_car(B) =:= "?")) of
        true -> al_cons(al_cons(al_nth(1, A), al_nth(1, B)), Rem);
        false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "?")) of
            true -> al_cons(al_cons(al_nth(1, A), B), Rem);
            false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "?")) of
                true -> al_cons(al_cons(A, al_nth(1, B)), Rem);
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "u")) of
                    true -> [al_cons(al_nth(1, A), B) | al_cons(al_cons(al_nth(2, A), B), Rem)];
                    false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "u")) of
                        true -> [al_cons(A, al_nth(1, B)) | al_cons(al_cons(A, al_nth(2, B)), Rem)];
                        false -> case (al_null((is_list(A) andalso A =/= [])) orelse al_null((is_list(B) andalso B =/= []))) of
                            true -> Rem;
                            false -> case (al_truthy(xa_gtrec_term_p(A)) andalso al_truthy(xa_gtrec_term_p(B))) of
                                true -> xa_gtrec_claim_pairs(A, B, Rem);
                                false -> case ((al_car(A) =:= "values") andalso
                                    (al_car(B) =:= "values") andalso
                                    (xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, B)))) of
                                    true -> xa_gtyp_push_pairs(al_nth(1, A), al_nth(1, B), Rem);
                                    false -> case (((al_car(A) =:= "g") orelse (al_car(A) =:= "m")) andalso
                                        ((al_car(B) =:= "g") orelse (al_car(B) =:= "m")) andalso
                                        (al_nth(1, A) =:= al_nth(1, B)) andalso
                                        (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                                        true -> xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), Rem);
                                        false -> case ((al_car(A) =:= "g") andalso
                                            (al_car(B) =:= "g") andalso
                                            (al_nth(1, A) =:= "list") andalso
                                            (xa_list_len(al_nth(2, A)) =:= 1) andalso
                                            (al_nth(1, B) =:= "pair") andalso
                                            (xa_list_len(al_nth(2, B)) =:= 2)) of
                                            true -> R1 = al_cons(al_cons(al_car(al_nth(2, A)), al_car(al_nth(2, B))), Rem),
                                            case (xa_gtyp_deref(al_nth(1, al_nth(2, B)), Subst) =:= "nil") of
                                                true -> R1;
                                                false -> al_cons(al_cons(A, al_nth(1, al_nth(2, B))), R1)
                                            end;
                                            false -> case ((al_car(A) =:= "g") andalso
                                                (al_car(B) =:= "g") andalso
                                                (al_nth(1, A) =:= "pair") andalso
                                                (xa_list_len(al_nth(2, A)) =:= 2) andalso
                                                (al_nth(1, B) =:= "list") andalso
                                                (xa_list_len(al_nth(2, B)) =:= 1)) of
                                                true -> R1_1 = al_cons(al_cons(al_car(al_nth(2, A)), al_car(al_nth(2, B))), Rem),
                                                case (xa_gtyp_deref(al_nth(1, al_nth(2, A)), Subst) =:= "nil") of
                                                    true -> R1_1;
                                                    false -> al_cons(al_cons(al_nth(1, al_nth(2, A)), B), R1_1)
                                                end;
                                                false -> case ((al_car(A) =:= "fn") andalso
                                                    (al_car(B) =:= "fn") andalso
                                                    (xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, B)))) of
                                                    true -> al_cons(al_cons(al_nth(2, A), al_nth(2, B)), Rem);
                                                    false -> case (al_truthy(xa_gtyp_het_vec_slots_p(A)) andalso
                                                        al_truthy(xa_gtyp_het_vec_slots_p(B)) andalso
                                                        (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                                                        true -> xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), Rem);
                                                        false -> case (al_truthy(xa_gtyp_het_vec_slots_p(A)) andalso
                                                            (al_car(B) =:= "g") andalso
                                                            (al_nth(1, B) =:= "tuple") andalso
                                                            (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                                                            true -> xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), Rem);
                                                            false -> case (al_truthy(xa_gtyp_het_vec_slots_p(B)) andalso
                                                                (al_car(A) =:= "g") andalso
                                                                (al_nth(1, A) =:= "tuple") andalso
                                                                (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                                                                true -> xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), Rem);
                                                                false -> case ((al_car(A) =:= "g") andalso
                                                                    (al_nth(1, A) =:= "vec") andalso
                                                                    al_pairp(xa_nth_safe(3, A)) andalso
                                                                    (al_car(B) =:= "g") andalso
                                                                    (al_nth(1, B) =:= "tuple") andalso
                                                                    (xa_list_len(al_nth(3, A)) =:= xa_list_len(al_nth(2, B)))) of
                                                                    true -> xa_gtyp_push_pairs(al_nth(3, A), al_nth(2, B), Rem);
                                                                    false -> case ((al_car(B) =:= "g") andalso
                                                                        (al_nth(1, B) =:= "vec") andalso
                                                                        al_pairp(xa_nth_safe(3, B)) andalso
                                                                        (al_car(A) =:= "g") andalso
                                                                        (al_nth(1, A) =:= "tuple") andalso
                                                                        (xa_list_len(al_nth(3, B)) =:= xa_list_len(al_nth(2, A)))) of
                                                                        true -> xa_gtyp_push_pairs(al_nth(2, A), al_nth(3, B), Rem);
                                                                        false -> Rem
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

%% Worklist worker of `xa-gtyp-ja-wash-p`: true when some paired slot puts a non-explicit `any` (`nil` or `("ja" ...)`)
%% against a type owing a negative effect obligation, so unification must not silently wash that slot; fails closed on overflow.
% local
xa_gtyp_ja_wash_loop(Stk, Subst, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Pr = al_car(Stk),
            A = xa_gtyp_deref_raw(al_car(Pr), Subst),
            B = xa_gtyp_deref_raw(al_cdr(Pr), Subst),
            Rem = al_cdr(Stk),
            case (N > (4 * xa_gtyp_size_lim())) of
                true -> true;
                false -> case (al_truthy(xa_gtyp_ea_p(A)) orelse
                    al_truthy(xa_gtyp_ea_p(B)) orelse
                    (A =:= "__err__") orelse
                    (B =:= "__err__")) of
                    true -> xa_gtyp_ja_wash_loop(Rem, Subst, (N + 1));
                    false -> case (((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "eff")) orelse
                        ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "eff"))) of
                        true -> xa_gtyp_ja_wash_loop(Rem, Subst, (N + 1));
                        false -> case (((A =:= nil orelse A =:= []) orelse al_truthy(xa_gtyp_ja_p(A))) andalso
                            al_truthy(xa_gtyp_eff_claim_neg_p(B, Subst))) of
                            true -> true;
                            false -> case (((B =:= nil orelse B =:= []) orelse al_truthy(xa_gtyp_ja_p(B))) andalso
                                al_truthy(xa_gtyp_eff_claim_neg_p(A, Subst))) of
                                true -> true;
                                false -> case ((A =:= nil orelse A =:= []) orelse
                                    (B =:= nil orelse B =:= []) orelse
                                    al_truthy(xa_gtyp_ja_p(A)) orelse
                                    al_truthy(xa_gtyp_ja_p(B))) of
                                    true -> xa_gtyp_ja_wash_loop(Rem, Subst, (N + 1));
                                    false -> xa_gtyp_ja_wash_loop(xa_gtyp_ja_wash_push(A, B, Rem, Subst), Subst, (N + 1))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when unifying `t1` and `t2` would silently wash a non-explicit `any` (`nil` or `("ja" ...)`) slot into a
%% negative-obligation member at top level or inside a compound type.
xa_gtyp_ja_wash_p(T1, T2, Subst) ->
    case ((is_list(T1) andalso T1 =/= []) orelse
        (is_list(T2) andalso T2 =/= []) orelse
        (is_list(T1) andalso al_truthy(xa_typ_is_struct_p(T1))) orelse
        (is_list(T2) andalso al_truthy(xa_typ_is_struct_p(T2)))) of
        true ->
            xa_gtyp_ja_wash_loop([al_cons(T1, T2)], Subst, 0);
        false -> nil
    end.

%% Finalizes a non-exhaustive `cond`/`case` join `acc`: keeps `(? acc)` when `acc` owes a negative effect obligation so
%% the implicit `nil` fallthrough never widens the obligation away, preserves explicit `("ea")` and join-synthesized
%% provenance `("ja" ...)` for concrete or `"ja"` accumulators, and keeps inferred `nil` for `nil`/`"__err__"`.
xa_gtyp_join_nonexh(Acc, Subst) ->
    D = xa_gtyp_deref_raw(Acc, Subst),
    case al_truthy(xa_gtyp_ea_p(D)) of
        true -> ["ea"];
        false -> case ((D =:= nil orelse D =:= []) orelse (D =:= "__err__")) of
            true -> nil;
            false -> case al_truthy(xa_gtyp_eff_claim_neg_p(D, Subst)) of
                true -> xa_gtyp_join_nil_with(D, true);
                false -> xa_gtyp_mk_ja([D, "nil"])
            end
        end
    end.

%% Evaluates each reachable `cond` test before refining the environments for its body and fallthrough; `exh` records
%% that a never-`nil` local test already closed the fallthrough, and `tacc` holds pre-joined test-only clause types.
xa_gtyp_eval_cond(Cls, Env, Arms, Tacc, Kstk, State, Dyn, Exh) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_gtyp_join_cond_arms(Arms, Tacc, Exh, Env, Kstk, State, Dyn);
        false -> case al_pairp(al_car(Cls)) of
            true -> xa_gtyp_eval(
                al_car(al_car(Cls)),
                Env,
                al_cons(al_vec([7, Cls, Env, Arms, Exh, Tacc]), Kstk),
                State,
                Dyn
            );
            false -> xa_gtyp_eval_cond(al_cdr(Cls), Env, Arms, Tacc, Kstk, State, Dyn, Exh)
        end
    end.

%% Joins the reachable `cond` bodies after the last reachable test, seeding the accumulator with pre-joined
%% test-only clause types `tacc`; a non-exhaustive `cond` finalizes via `xa-gtyp-join-nonexh`.
xa_gtyp_join_cond_arms(Arms, Tacc, Exhaustive, Env, Kstk, State, Dyn) ->
    Items = lists:reverse(Arms),
    case (Items =:= nil orelse Items =:= []) of
        true ->
            xa_gtyp_cont(
                case (Tacc =:= "__err__") of
                    true -> nil;
                    false -> case al_truthy(Exhaustive) of
                        true -> Tacc;
                        false -> xa_gtyp_join_nonexh(Tacc, al_car(Dyn))
                    end
                end,
                Env,
                Kstk,
                State,
                Dyn
            );
        false ->
            xa_gtyp_eval(
                al_car(al_car(Items)),
                al_cdr(al_car(Items)),
                al_cons(al_vec([1, Tacc, al_cdr(Items), Exhaustive]), Kstk),
                State,
                Dyn
            )
    end.

%% Tail-recursive helper pairing each expression in a list with its active generic type environment.
% -spec xa_gtyp_push_pairs_env_loop(list(A), B, xa_comp_ana_pair_list(A, B)) -> xa_comp_ana_pair_list(A, B).
xa_gtyp_push_pairs_env_loop(Xs, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtyp_push_pairs_env_loop(al_cdr(Xs), Env, al_cons(al_cons(al_car(Xs), Env), Acc))
    end.

%% Pairs a list of expressions with `env` for sequential generic type evaluation.
% -spec xa_gtyp_push_pairs_env(list(A), B) -> xa_comp_ana_pair_list(A, B).
xa_gtyp_push_pairs_env(Xs, Env) ->
    xa_gtyp_push_pairs_env_loop(Xs, Env, nil).

%% Pairs reachable short-circuit operands with flow-sensitive `then` (for `and`) or `else` (for `or`) refinements.
xa_gtyp_short_circuit_items(Args, Truth, Env, State, Dyn, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Val = al_car(Args),
            Done = al_cons(al_cons(Val, Env), Acc),
            Next = xa_gtyp_f64_test_env(Val, Truth, Env, State, al_car(Dyn)),
            case al_truthy(Next) of
                true ->
                    Nenv = case al_truthy(Truth) of
                        true -> xa_gtyp_if_then_env(Val, al_cdr(Next), State, Dyn);
                        false -> xa_gtyp_if_else_env(Val, al_cdr(Next), State, Dyn)
                    end,
                    xa_gtyp_short_circuit_items(al_cdr(Args), Truth, Nenv, State, Dyn, Done);
                false -> lists:reverse(Done)
            end
    end.

%% Explicit-stack scan of tail positions (`if`/`cond`/`case` arms, `let`/`let*`/`progn` bodies) for a literal
%% `lambda`, so a typed `fn` let binding checks such branch lambdas bidirectionally instead of only by unification.
xa_gtyp_tail_lambda_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(E) andalso E =/= []) andalso
                is_atom(al_car(E)) andalso
                al_truthy(xa_proper_list_p(E))) of
                true ->
                    Hn = al_str(al_car(E)),
                    Args = al_cdr(E),
                    case (Hn =:= "lambda") of
                        true -> true;
                        false -> case (Hn =:= "if") of
                            true -> xa_gtyp_tail_lambda_p(
                                case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_rev_prepend(al_cdr(Args), Rem);
                                    false -> Rem
                                end
                            );
                            false -> case ((Hn =:= "progn") orelse (Hn =:= "let") orelse (Hn =:= "let*")) of
                                true -> Body = case (Hn =:= "progn") of
                                    true -> Args;
                                    false -> case (is_list(Args) andalso Args =/= []) of
                                        true -> al_cdr(Args);
                                        false -> nil
                                    end
                                end,
                                xa_gtyp_tail_lambda_p(
                                    case (is_list(Body) andalso Body =/= []) of
                                        true -> al_cons(xa_gtyp_last_elt(Body), Rem);
                                        false -> Rem
                                    end
                                );
                                false -> case ((Hn =:= "cond") orelse (Hn =:= "case")) of
                                    true -> xa_gtyp_tail_lambda_p(
                                        xa_gtyp_push_clause_tails(
                                            case (Hn =:= "case") of
                                                true ->
                                                    case (is_list(Args) andalso Args =/= []) of
                                                        true -> al_cdr(Args);
                                                        false -> nil
                                                    end;
                                                false -> Args
                                            end,
                                            Rem
                                        )
                                    );
                                    false -> case (Hn =:= "or") of
                                        true -> xa_gtyp_tail_lambda_p(xa_rev_prepend(Args, Rem));
                                        false -> case (Hn =:= "and") of
                                            true -> xa_gtyp_tail_lambda_p(
                                                case (is_list(Args) andalso Args =/= []) of
                                                    true -> al_cons(xa_gtyp_last_elt(Args), Rem);
                                                    false -> Rem
                                                end
                                            );
                                            false -> xa_gtyp_tail_lambda_p(Rem)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_gtyp_tail_lambda_p(Rem)
            end
    end.

%% Returns the last element of a non-empty proper list.
xa_gtyp_last_elt(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xa_gtyp_last_elt(al_cdr(Xs))
    end.

%% Pushes the final body expression of every well-formed `cond`/`case` clause onto worklist `rem`.
xa_gtyp_push_clause_tails(Cls, Rem) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Rem;
        false -> case (al_pairp(al_car(Cls)) andalso
            al_truthy(xa_proper_list_p(al_car(Cls))) andalso
            al_pairp(al_cdr(al_car(Cls)))) of
            true -> xa_gtyp_push_clause_tails(al_cdr(Cls), al_cons(xa_gtyp_last_elt(al_cdr(al_car(Cls))), Rem));
            false -> xa_gtyp_push_clause_tails(al_cdr(Cls), Rem)
        end
    end.

%% Evaluates sequence operands without propagating their final type, retaining each work charge.
xa_gtyp_eval_discard_args(Args, Env, Kstk, State, Dyn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
        false ->
            xa_gtyp_eval(
                al_car(Args),
                Env,
                al_cons(al_vec([4, xa_gtyp_push_pairs_env(al_cdr(Args), Env), nil, nil]), Kstk),
                State,
                Dyn
            )
    end.

%% Types `(catch-return body...)` and `(return-val e)` (`hn`): in gradual mode both return `any`, while under
%% `--strict-types` `return-val` returns bottom `"__err__"` (never returns normally) and `catch-return` returns opaque
%% `"__unk__"` so a dynamic `return-val` cannot forge a nominal, typed pid, or scalar return. The escaped value is
%% always checked as an `any` argument (`xa-gtyp-chk-any-args`).
xa_gtyp_eval_escape(Hn, Args, Env, Kstk, State, Dyn) ->
    Ret = case al_truthy(al_at(State, 10)) of
        true ->
            case (Hn =:= "return-val") of
                true -> "__err__";
                false -> "__unk__"
            end;
        false -> nil
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_gtyp_cont(Ret, Env, Kstk, State, Dyn);
        false ->
            xa_gtyp_eval(
                al_car(Args),
                Env,
                al_cons(al_vec([4, xa_gtyp_push_pairs_env(al_cdr(Args), Env), true, al_vec([12, Ret, Env, Hn])]), Kstk),
                State,
                Dyn
            )
    end.

%% `(accessor type)` spec of an ADT `match` field-read marker `(__xa_uniq nil (vec-ref v i) nil (quote spec))`
%% emitted by `xa-mac-adt-fld-proj`, or nil for any other `__xa_uniq` form (Wave-T18 `__xa_` specs included).
xa_gtyp_mfld_spec(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_null(xa_mty_marker_spec(Args)) andalso
        al_null(al_car(Args)) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_nth(2, Args)) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Args)))) andalso
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(Args)))))) of
        true ->
            Q = al_nth(3, Args),
            case ((is_list(Q) andalso Q =/= []) andalso
                (al_car(Q) =:= quote) andalso
                al_pairp(al_cdr(Q)) andalso
                al_pairp(al_nth(1, Q)) andalso
                is_atom(al_car(al_nth(1, Q))) andalso
                al_pairp(al_cdr(al_nth(1, Q))) andalso
                is_list(al_nth(1, al_nth(1, Q))) andalso
                al_null(xa_trdyn_mspec(Args))) of
                true -> al_nth(1, Q);
                false -> nil
            end;
        false -> nil
    end.

%% Types an ADT `match` field binder directly against the generated accessor's module signature (`xa-gtyp-apcv-user`),
%% bypassing local lexical shadowing of `acc` because runtime projection lowers to `__xa_b_vec-ref` and never calls
%% the shadowed local. Under `--strict-types`, rigid type parameters evaluate `rhs` directly, while a non-ADT scrutinee
%% or missing accessor binds a fresh opaque rigid type instead of `any`. A matched union holding a newtype over the
%% ADT is refused (`xa-mty-chk-nom-member`): the variant test passes the newtype's erased values too.
xa_gtyp_eval_mfld(Rhs, Spec, Env, Kstk, State, Dyn) ->
    Vs = case ((is_list(Rhs) andalso Rhs =/= []) andalso
        al_pairp(al_cdr(Rhs)) andalso
        is_atom(al_nth(1, Rhs)) andalso
        (not al_null(al_nth(1, Rhs)))) of
        true -> al_nth(1, Rhs);
        false -> nil
    end,
    Acc = al_str(al_car(Spec)),
    Tname = al_nth(1, Spec),
    Av = case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> xa_gtyp_try_atom_val(Vs, al_car(Env))
    end,
    Vt = case (Av =:= nil orelse Av =:= []) of
        true -> nil;
        false -> xa_gtyp_deref(al_cdr(Av), al_car(Dyn))
    end,
    AdtP = ((is_list(Vt) andalso (Vt =:= ("struct:" ++ Tname))) orelse
        ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "g") andalso (al_nth(1, Vt) =:= Tname))),
    StrictP = al_at(State, 10),
    _Nt = case (al_truthy(AdtP) orelse (Vt =:= nil orelse Vt =:= [])) of
        true -> true;
        false -> xa_mty_chk_nom_member(Vt, Tname, xa_mty_cx(State, Dyn))
    end,
    case (al_truthy(StrictP) andalso (is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "tp")) of
        true -> xa_gtyp_eval(Rhs, Env, Kstk, State, Dyn);
        false -> case (al_truthy(StrictP) andalso (not (Vt =:= nil orelse Vt =:= [])) andalso (not al_truthy(AdtP))) of
            true -> Gid = al_cdr(Dyn),
            xa_gtyp_cont(
                ["tp", al_cons(nil, ("#mf:" ++ al_str(Gid)))],
                Env,
                Kstk,
                State,
                al_cons(al_car(Dyn), (Gid + 1))
            );
            false -> case (Vs =:= nil orelse Vs =:= []) of
                true -> case al_truthy(StrictP) of
                    true ->
                        Gid_1 = al_cdr(Dyn),
                        xa_gtyp_cont(
                            ["tp", al_cons(nil, ("#mf:" ++ al_str(Gid_1)))],
                            Env,
                            Kstk,
                            State,
                            al_cons(al_car(Dyn), (Gid_1 + 1))
                        );
                    false -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn)
                end;
                false -> Ghit = xa_gtyp_raw_signature(Acc, State),
                Res = xa_gtyp_apcv_user(
                    Acc,
                    [Vs],
                    [
                        case al_truthy(AdtP) of
                            true -> Vt;
                            false -> nil
                        end
                    ],
                    Env,
                    State,
                    Dyn,
                    1,
                    Ghit,
                    al_at(State, 0),
                    al_at(State, 2),
                    al_at(State, 3),
                    al_at(State, 6)
                ),
                case ((Kstk =:= nil orelse Kstk =:= []) andalso al_null(al_at(State, 8))) of
                    true -> Res;
                    false -> xa_gtyp_cont(al_car(Res), Env, Kstk, State, al_cdr(Res))
                end
            end
        end
    end.

%% Checks a typed uniqueness/let-annotation wrapper (including bidirectional typed-lambda, effect, and branch checks),
%% preserving parameter static types across contract snapshot wrappers.
xa_gtyp_eval_uniq(Args, Env, Kstk, State, Dyn) ->
    case al_truthy(xa_mty_marker_spec(Args)) of
        true -> xa_mty_eval(xa_mty_marker_spec(Args), Args, Env, Kstk, State, Dyn);
        false -> case al_truthy(xa_trdyn_mspec(Args)) of
            true -> xa_trdyn_eval_marker(Args, Env, Kstk, State, Dyn);
            false -> case al_truthy(xa_gtyp_mfld_spec(Args)) of
                true -> xa_gtyp_eval_mfld(al_nth(1, Args), xa_gtyp_mfld_spec(Args), Env, Kstk, State, Dyn);
                false -> case (al_pairp(al_cdr(Args)) andalso
                    al_pairp(al_cdr(al_cdr(Args))) andalso
                    al_truthy(xa_cc_copy_tag_p(al_nth(2, Args)))) of
                    true -> xa_gtyp_eval(al_nth(1, al_nth(2, Args)), Env, Kstk, State, Dyn);
                    false -> case (al_pairp(al_cdr(Args)) andalso
                        al_pairp(al_cdr(al_cdr(Args))) andalso
                        al_pairp(al_nth(2, Args)) andalso
                        (al_car(al_nth(2, Args)) =:= quote) andalso
                        al_pairp(al_cdr(al_nth(2, Args)))) of
                        true -> Rawt = al_nth(1, al_nth(2, Args)),
                        Declt = xa_gtyp_raw_eval(Rawt, al_at(State, 7), al_at(State, 3), nil),
                        Rhs = al_nth(1, Args),
                        case ((is_list(Declt) andalso Declt =/= []) andalso
                            (al_car(Declt) =:= "fn") andalso
                            (is_list(Rhs) andalso Rhs =/= []) andalso
                            is_atom(al_car(Rhs)) andalso
                            (al_str(al_car(Rhs)) =:= "lambda") andalso
                            al_pairp(al_cdr(Rhs))) of
                            true -> Lh = xa_parse_lambda_hdr(al_cdr(Rhs)),
                            Rawps = al_nth(0, Lh),
                            Hasret = al_nth(2, Lh),
                            Rawret = al_nth(3, Lh),
                            Lbody = al_nth(4, Lh),
                            Fps = al_nth(1, Declt),
                            Fret = al_nth(2, Declt),
                            Deff = xa_gtyp_fn_eff(Declt),
                            case (not (xa_list_len(Rawps) =:= xa_list_len(Fps))) of
                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": let binding expected " ++ (xa_gtyp_fmt_eval(Declt, al_car(Dyn), nil) ++ (", got " ++ (al_str(xa_list_len(Rawps)) ++ "-arg lambda")))))));
                                false ->
                                    Br = xa_gtyp_bind_lam_expected(Rawps, Fps, Env, State, Dyn),
                                    Nenv = al_car(Br),
                                    Dyn0 = al_cdr(Br),
                                    Leff = xa_gtyp_lam_eff_body(Lbody, Nenv, State, al_car(Dyn0)),
                                    _Efchk = case ((not (Deff =:= nil orelse Deff =:= [])) andalso (not al_truthy(xa_gtyp_eff_sub_p(Leff, Deff)))) of
                                        true -> error(("Capability error in " ++ (al_at(State, 0) ++ (": function effect " ++ (xa_gtyp_fmt_eff(Leff) ++ (" exceeds expected " ++ xa_gtyp_fmt_eff(Deff)))))));
                                        false -> true
                                    end,
                                    Dyn1 = case al_truthy(Hasret) of
                                        true ->
                                            _Rv = xa_gtyp_validate_body_type(Rawret, State),
                                            Dret = xa_gtyp_raw_eval(Rawret, al_at(State, 7), al_at(State, 3), nil),
                                            D1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Dret, nil), State, Dyn0),
                                            Ur = xa_gtyp_unify_one(Dret, Fret, D1),
                                            case al_truthy(al_car(Ur)) of
                                                true -> al_cdr(Ur);
                                                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": let binding expected return " ++ (xa_gtyp_fmt_eval(Fret, al_car(D1), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Dret, al_car(D1), nil)))))))
                                            end;
                                        false -> xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Fret, nil), State, Dyn0)
                                    end,
                                    xa_gtyp_cont(xa_gtyp_resolve_eval(Declt, al_car(Dyn1), nil), Env, Kstk, State, Dyn1)
                            end;
                            false -> case ((is_list(Declt) andalso Declt =/= []) andalso
                                (al_car(Declt) =:= "fn") andalso
                                al_truthy(xa_gtyp_tail_lambda_p([Rhs]))) of
                                true -> Dyn1_1 = xa_gtyp_chk_loop([[Rhs, Env, Declt]], State, Dyn),
                                xa_gtyp_cont(xa_gtyp_resolve_eval(Declt, al_car(Dyn1_1), nil), Env, Kstk, State, Dyn1_1);
                                false -> case ((not (Declt =:= nil orelse Declt =:= [])) andalso
                                    (is_list(Rhs) andalso Rhs =/= []) andalso
                                    is_atom(al_car(Rhs)) andalso
                                    al_null(xa_gtrec_top_rec_p(Declt, al_car(Dyn))) andalso
                                    (al_truthy(xa_str_in(al_str(al_car(Rhs)), "if", "cond", "case", "progn", "let", "let*", "mv-let")) orelse
                                        ((al_str(al_car(Rhs)) =:= "lambda") andalso
                                            al_truthy(begin
                                                U = xa_gtyp_unwrap_opt(Declt, al_car(Dyn)),
                                                ((is_list(U) andalso U =/= []) andalso (al_car(U) =:= "fn"))
                                            end)) orelse
                                        ((al_str(al_car(Rhs)) =:= "vec") andalso
                                            al_truthy(begin
                                                U_1 = xa_gtyp_unwrap_opt(Declt, al_car(Dyn)),
                                                ((is_list(U_1) andalso U_1 =/= []) andalso
                                                    (al_car(U_1) =:= "g") andalso
                                                    (al_nth(1, U_1) =:= "tuple"))
                                            end)) orelse
                                        ((al_str(al_car(Rhs)) =:= "values") andalso
                                            (is_list(Declt) andalso Declt =/= []) andalso
                                            (al_car(Declt) =:= "values")))) of
                                    true -> Dyn1_2 = xa_gtyp_chk_loop([[Rhs, Env, Declt]], State, Dyn),
                                    xa_gtyp_cont(xa_gtyp_resolve_eval(Declt, al_car(Dyn1_2), nil), Env, Kstk, State, Dyn1_2);
                                    false -> xa_gtyp_eval(Rhs, Env, al_cons(al_vec([11, Declt, Env, Rhs]), Kstk), State, Dyn)
                                end
                            end
                        end;
                        false -> case al_pairp(al_cdr(Args)) of
                            true -> xa_gtyp_eval(al_nth(1, Args), Env, Kstk, State, Dyn);
                            false -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn)
                        end
                    end
                end
            end
        end
    end.

%% Fast zero-frame evaluator for atomic arguments (literals and non-scheme local variables); returns `('ok . typ)` or `nil`.
xa_gtyp_try_atom_val(E, Lex) ->
    case (E =:= nil orelse E =:= []) of
        true -> [ok | "nil"];
        false -> case is_float(E) of
            true -> [ok | "f64"];
            false -> case is_number(E) of
                true -> case al_truthy(xa_fixnum_fits(E)) of
                    true -> [ok | "i64"];
                    false -> case ((E >= -9223372036854775808) andalso (E =< 9223372036854775807)) of
                        true -> [ok | "i64b"];
                        false -> [ok | "int"]
                    end
                end;
                false -> case is_list(E) of
                    true -> [ok | "str"];
                    false -> case is_atom(E) of
                        true -> Nm = al_str(E),
                        Bh = xa_avl_get(Nm, Lex),
                        case (not (Bh =:= nil orelse Bh =:= [])) of
                            true -> Typ = al_cdr(Bh),
                            case ((is_list(Typ) andalso Typ =/= []) andalso (al_car(Typ) =:= "poly")) of
                                true -> nil;
                                false -> case (Typ =:= nil orelse Typ =:= []) of
                                    true -> [ok];
                                    false -> al_cons(ok, Typ)
                                end
                            end;
                            false -> case (E =:= true) of
                                true -> [ok | "bool"];
                                false -> nil
                            end
                        end;
                        false -> case al_null((is_list(E) andalso E =/= [])) of
                            true -> [ok];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

