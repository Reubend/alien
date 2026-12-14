% [Alien pure view (erlang) | 54 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xae_caps_all/0, xae_caps_dyn_bit/0, xae_cap_name_mask/1, xae_cap_sym_mask/2, xae_cap_list_mask/3, xae_caps_typed_params_p/1, xae_caps_spec_mask/3, xae_caps_clause/1, xae_caps_spec_effset/3, xae_caps_of_def/6, xae_caps_unbound_var_p/3, xae_caps_params_mention_p/2, xae_caps_concrete/2, xae_caps_concrete_list/3, xae_caps_eff_idxs/4, xae_caps_mentions_p/2, xae_caps_eff/1, xae_caps_narrow/2, xae_caps_keeps_p/2, xae_caps_resolve/3, xae_caps_resolve_idxs/5, xae_caps_val_ub/2, xae_caps_bi_ub/1, xae_caps_lam_ub/2, xae_caps_param_names/2, xae_caps_push_forms/3, xae_caps_local_p/3, xae_caps_plain_form_p/1, xae_caps_scan/5, xae_caps_scan_form/9, xae_caps_val_ub_flat/1, xae_caps_callee_ub/4, xae_caps_push_clauses/3, xae_caps_push_inits/3, xae_caps_push_letstar_inits/3, xae_bi_cap_name/1, xae_bi_cap_name_2/1, xae_bi_stdio_call_p/2, xae_caps_check/3, xae_t12c_clause_disp/1, xae_t12c_fail/3, xae_t12c_missing_part/2, xae_t12c_missing_loop/2, xae_t12c_head_cap/4, xae_t12c_shadow_binders/2, xae_t12c_push/3, xae_t12c_push_arms/4, xae_t12c_scan/5, xae_t12c_step/8, xae_t12c_inits/2, xae_t12c_push_letstar_inits/3, xae_t12c_chk_def/6, xae_t12c_chk_impl/2, xae_t12c_chk_impl_defs/3]).

%% Every capability, outside any `!dyn` region: the context of top-level code, `--call`, actors and jit units.
% -spec xae_caps_all() -> integer().
xae_caps_all() ->
    767.

%% Bit marking a `!dyn` trust region, in which calls keep the `!dyn` function's capabilities.
% -spec xae_caps_dyn_bit() -> integer().
xae_caps_dyn_bit() ->
    256.

%% Mask of one capability name without its `!` (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16, `actors`=32,
%% `jit`=64, `try`=128, `dyn`=256, `ffi`=512 and the composites), or -1 for a name it does not know.
% -spec xae_cap_name_mask(string()) -> integer().
xae_cap_name_mask(C) ->
    case (C =:= "io") of
        true -> 1;
        false -> case (C =:= "fs-ro") of
            true -> 2;
            false -> case (C =:= "fs-rw") of
                true -> 4;
                false -> case (C =:= "fs") of
                    true -> 6;
                    false -> case (C =:= "net") of
                        true -> 8;
                        false -> case (C =:= "exec") of
                            true -> 16;
                            false -> case (C =:= "actors") of
                                true -> 32;
                                false -> case (C =:= "jit") of
                                    true -> 64;
                                    false -> case (C =:= "try") of
                                        true -> 128;
                                        false -> case (C =:= "dyn") of
                                            true -> 256;
                                            false -> case (C =:= "ffi") of
                                                true -> 512;
                                                false -> case (C =:= "io+ffi") of
                                                    true -> 513;
                                                    false -> case (C =:= "io+fs-ro") of
                                                        true -> 3;
                                                        false -> case (C =:= "io+fs-rw") of
                                                            true -> 5;
                                                            false -> case (C =:= "pure") of
                                                                true -> 0;
                                                                false -> -1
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

%% Mask of one capability-clause symbol: a capability, or -1 for an effect variable, an unknown name or a non-symbol.
% -spec xae_cap_sym_mask(any(), any()) -> integer().
xae_cap_sym_mask(X, Effset) ->
    case (not (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso al_truthy(xae_sym_bang_p(X)))) of
        true -> -1;
        false ->
            S = string:lowercase(al_str(X)),
            case maps:is_key(S, Effset) of
                true -> -1;
                false -> xae_cap_name_mask(al_sub(S, 1, al_len(S)))
            end
    end.

%% OR of the masks of a capability list, or -1 when any element is not a known capability.
% -spec xae_cap_list_mask(any(), any(), integer()) -> integer().
xae_cap_list_mask(Xs, Effset, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> -1;
            false -> M = xae_cap_sym_mask(al_car(Xs), Effset),
            case (M < 0) of
                true -> -1;
                false -> xae_cap_list_mask(al_cdr(Xs), Effset, (Acc bor M))
            end
        end
    end.

%% True when some parameter of a parameter list carries a type annotation.
% -spec xae_caps_typed_params_p(any()) -> boolean().
xae_caps_typed_params_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> true;
            false -> xae_caps_typed_params_p(al_cdr(Ps))
        end
    end.

%% Capability mask of a capability clause (a `!cap` symbol or a list of them), or `typed`'s default when there is no
%% clause: 0 (pure) for typed code, -1 (keep the caller's context) for wholly untyped code. A clause naming an effect
%% variable or an unknown capability is -1.
% -spec xae_caps_spec_mask(any(), any(), boolean()) -> integer().
xae_caps_spec_mask(Spec, Effset, Typed) ->
    case (Spec =:= nil orelse Spec =:= []) of
        true -> case al_truthy(Typed) of
            true -> 0;
            false -> -1
        end;
        false -> case is_atom(Spec) of
            true -> xae_cap_sym_mask(Spec, Effset);
            false -> xae_cap_list_mask(Spec, Effset, 0)
        end
    end.

%% Capability clause at the head of a definition tail (after any `-> RetType`), or nil.
xae_caps_clause(After1) ->
    case ((is_list(After1) andalso After1 =/= []) andalso
        al_pairp(al_cdr(After1)) andalso
        (al_truthy(xae_sym_bang_p(al_car(After1))) orelse
            (al_pairp(al_car(After1)) andalso al_truthy(xae_sym_bang_p(al_car(al_car(After1))))))) of
        true -> al_car(After1);
        false -> nil
    end.

%% Subset of header effect variables `effset` that actually appear in capability clause list `xs`.
xae_caps_spec_effset(Xs, Effset, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> S = string:lowercase(al_str(al_car(Xs))),
            xae_caps_spec_effset(
                al_cdr(Xs),
                Effset,
                case maps:is_key(S, Effset) of
                    true -> al_put(Acc, S, true);
                    false -> Acc
                end
            );
            false -> xae_caps_spec_effset(al_cdr(Xs), Effset, Acc)
        end
    end.

%% Capability narrowing a `def` carries: its declared clause's mask, 0 (pure) for a typed or effect-polymorphic
%% definition without one, -1 (keep the caller's context) for a wholly untyped definition without one (gradual code,
%% which alien-eval runs without capability checks) or a clause naming an unknown capability. An effect-polymorphic
%% header yields `#(concrete-mask effect-param-indices)` restricted to the effect variables actually named in `spec`.
% -spec xae_caps_of_def(any(), any(), any(), boolean(), any(), any()) -> any().
xae_caps_of_def(After1, Effset, Eps, Typed, Params, Wcons) ->
    Spec = xae_caps_clause(After1),
    case (Eps =:= nil orelse Eps =:= []) of
        true -> xae_caps_spec_mask(Spec, #{}, Typed);
        false -> case (Spec =:= nil orelse Spec =:= []) of
            true -> 0;
            false -> Conc = xae_caps_concrete(Spec, Effset),
            Slist = case (is_list(Spec) andalso Spec =/= []) of
                true -> Spec;
                false -> [Spec]
            end,
            Seff = xae_caps_spec_effset(Slist, Effset, #{}),
            Idxs = xae_caps_eff_idxs(Params, Seff, 0, nil),
            case (Conc < 0) of
                true -> -1;
                false -> case al_truthy(xae_caps_unbound_var_p(Slist, Params, Seff)) of
                    true -> al_vec([Conc, Idxs, xae_t18b_caps_wspec(Wcons, Params, Seff, nil)]);
                    false -> case (Idxs =:= nil orelse Idxs =:= []) of
                        true -> Conc;
                        false -> al_vec([Conc, Idxs])
                    end
                end
            end
        end
    end.

%% True when a clause names an effect variable no parameter annotation mentions: one a Wave-T18 `:where` constraint
%% determines from the instance's effects (`(def (f a !e :where (Store a !e)) ...)`). The call then narrows to the
%% clause's concrete capabilities plus the effects of the instances the constraints select for the arguments
%% (`xae-t18b-caps-wspec-ub`), never to the caller's whole context.
% -spec xae_caps_unbound_var_p(any(), any(), any()) -> boolean().
xae_caps_unbound_var_p(Xs, Params, Effset) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            maps:is_key(string:lowercase(al_str(al_car(Xs))), Effset) andalso
            (not al_truthy(xae_caps_params_mention_p(Params, string:lowercase(al_str(al_car(Xs))))))) of
            true -> true;
            false -> xae_caps_unbound_var_p(al_cdr(Xs), Params, Effset)
        end
    end.

%% True when some parameter annotation mentions the effect variable named `v`.
% -spec xae_caps_params_mention_p(any(), string()) -> boolean().
xae_caps_params_mention_p(Ps, V) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_truthy(xae_caps_mentions_p([al_car(al_cdr(al_car(Ps)))], al_put(#{}, V, true)))) of
            true -> true;
            false -> xae_caps_params_mention_p(al_cdr(Ps), V)
        end
    end.

%% OR of the concrete capabilities of a clause, skipping its effect variables, or -1 for an unknown capability.
% -spec xae_caps_concrete(any(), any()) -> integer().
xae_caps_concrete(Spec, Effset) ->
    case (Spec =:= nil orelse Spec =:= []) of
        true -> 0;
        false -> case is_atom(Spec) of
            true -> case maps:is_key(string:lowercase(al_str(Spec)), Effset) of
                true -> 0;
                false -> xae_cap_sym_mask(Spec, Effset)
            end;
            false -> xae_caps_concrete_list(Spec, Effset, 0)
        end
    end.

%% Worker of `xae-caps-concrete` over a clause list.
% -spec xae_caps_concrete_list(any(), any(), integer()) -> integer().
xae_caps_concrete_list(Xs, Effset, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> -1;
            false -> case (is_atom(al_car(Xs)) andalso
                (not al_null(al_car(Xs))) andalso
                maps:is_key(string:lowercase(al_str(al_car(Xs))), Effset)) of
                true -> xae_caps_concrete_list(al_cdr(Xs), Effset, Acc);
                false -> M = xae_cap_sym_mask(al_car(Xs), Effset),
                case (M < 0) of
                    true -> -1;
                    false -> xae_caps_concrete_list(al_cdr(Xs), Effset, (Acc bor M))
                end
            end
        end
    end.

%% Indices of the parameters whose annotation mentions one of the header's effect variables.
% -spec xae_caps_eff_idxs(any(), any(), integer(), any()) -> any().
xae_caps_eff_idxs(Ps, Effset, I, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_truthy(xae_caps_mentions_p([al_car(al_cdr(al_car(Ps)))], Effset))) of
            true -> xae_caps_eff_idxs(al_cdr(Ps), Effset, al_wrap((I + 1)), al_cons(I, Acc));
            false -> xae_caps_eff_idxs(al_cdr(Ps), Effset, al_wrap((I + 1)), Acc)
        end
    end.

%% True when a type expression mentions a name of `effset`.
% -spec xae_caps_mentions_p(any(), any()) -> boolean().
xae_caps_mentions_p(Stk, Effset) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> nil;
        false -> case is_atom(al_car(Stk)) of
            true -> case ((not al_null(al_car(Stk))) andalso maps:is_key(string:lowercase(al_str(al_car(Stk))), Effset)) of
                true -> true;
                false -> xae_caps_mentions_p(al_cdr(Stk), Effset)
            end;
            false -> case al_pairp(al_car(Stk)) of
                true -> xae_caps_mentions_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Effset);
                false -> xae_caps_mentions_p(al_cdr(Stk), Effset)
            end
        end
    end.

%% Effective capabilities of a context: `!fs-rw` implies `!fs-ro`, as in the compiler's `xa-cap-allowed-p` and
%% `xa-air-cap-allowed-p`.
% -spec xae_caps_eff(integer()) -> integer().
xae_caps_eff(Ctx) ->
    case ((Ctx band 4) =:= 0) of
        true -> Ctx;
        false -> (Ctx bor 2)
    end.

%% Context a call runs in: unchanged for a callee that does not narrow (-1) and inside a `!dyn` region (whose dynamic
%% calls run with the `!dyn` function's own capabilities, the documented trust boundary), else the intersection of the
%% caller's effective context with the callee's capabilities, marked as a `!dyn` region when the callee declares
%% `!dyn`. A definition whose own body uses an undeclared capability is refused statically
%% (`xae-t12c-chk-direct`), so a `!dyn` region only runs what reaches it through first-class values.
% -spec xae_caps_narrow(integer(), integer()) -> integer().
xae_caps_narrow(Ctx, C) ->
    case (C < 0) of
        true -> Ctx;
        false -> case (not ((Ctx band xae_caps_dyn_bit()) =:= 0)) of
            true -> Ctx;
            false -> case (not ((C band xae_caps_dyn_bit()) =:= 0)) of
                true -> ((xae_caps_eff(Ctx) band C) bor xae_caps_dyn_bit());
                false -> (xae_caps_eff(Ctx) band C)
            end
        end
    end.

%% True when a callee's capability narrowing `c` (an int, or an effect-polymorphic record) certainly keeps `ctx`.
% -spec xae_caps_keeps_p(integer(), any()) -> boolean().
xae_caps_keeps_p(Ctx, C) ->
    ((not (is_tuple(C) andalso element(1, C) =:= al_vec)) andalso (xae_caps_narrow(Ctx, C) =:= Ctx)).

%% Narrowing of a call: an int stays itself; an effect-polymorphic record `#(concrete idxs)` becomes its concrete
%% capabilities plus the effect upper bounds of the arguments at `idxs`, or -1 when one of them is unknown.
% -spec xae_caps_resolve(any(), any(), any()) -> integer().
xae_caps_resolve(C, ArgVals, Genv) ->
    case (not (is_tuple(C) andalso element(1, C) =:= al_vec)) of
        true -> C;
        false -> case (al_len(C) > 2) of
            true -> U = xae_caps_resolve_idxs(al_at(C, 1), ArgVals, 0, Genv, al_at(C, 0)),
            case (U < 0) of
                true -> (al_at(C, 0) bor xae_t18b_caps_wspec_ub(al_at(C, 2), ArgVals, Genv));
                false -> (U bor xae_t18b_caps_wspec_ub(al_at(C, 2), ArgVals, Genv))
            end;
            false -> xae_caps_resolve_idxs(al_at(C, 1), ArgVals, 0, Genv, al_at(C, 0))
        end
    end.

%% Worker of `xae-caps-resolve` over the effect-parameter indices.
% -spec xae_caps_resolve_idxs(any(), any(), integer(), any(), integer()) -> integer().
xae_caps_resolve_idxs(Idxs, Args, I, Genv, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> Acc;
        false -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> -1;
            false -> case (I < al_car(Idxs)) of
                true -> xae_caps_resolve_idxs(Idxs, al_cdr(Args), al_wrap((I + 1)), Genv, Acc);
                false -> U = xae_caps_val_ub(al_car(Args), Genv),
                case (U < 0) of
                    true -> -1;
                    false -> xae_caps_resolve_idxs(al_cdr(Idxs), al_cdr(Args), al_wrap((I + 1)), Genv, (Acc bor U))
                end
            end
        end
    end.

%% Upper bound on the capabilities calling a function value can use, or -1 when unknown: a builtin's table entry, 0
%% for a constructor, a typed definition's declared capabilities, a lambda's direct effects (`xae-caps-lam-ub`).
% -spec xae_caps_val_ub(any(), any()) -> integer().
xae_caps_val_ub(V, Genv) ->
    case (not al_truthy(functionp(V))) of
        true -> -1;
        false ->
            Desc = V(),
            K = al_at(Desc, 0),
            case (K =:= 'xae-builtin') of
                true -> xae_caps_bi_ub(al_str(al_at(Desc, 1)));
                false -> case (K =:= 'xae-raw-ctor') of
                    true -> 0;
                    false -> case (not (K =:= 'xae-clo')) of
                        true -> -1;
                        false -> C = al_vec_get_or(Desc, 13, -1),
                        case (is_tuple(C) andalso element(1, C) =:= al_vec) of
                            true -> -1;
                            false -> case (C >= xae_caps_dyn_bit()) of
                                true -> case ((C band xae_caps_dyn_bit()) =:= 0) of
                                    true -> C;
                                    false -> -1
                                end;
                                false -> case (C >= 0) of
                                    true -> C;
                                    false -> case (al_at(Desc, 5) =:= "<lambda>") of
                                        true -> xae_caps_lam_ub(Desc, Genv);
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Capability mask a builtin's call needs, or -1 for `funcall` / `apply` (which run another function).
% -spec xae_caps_bi_ub(string()) -> integer().
xae_caps_bi_ub(Nm) ->
    case ((Nm =:= "funcall") orelse (Nm =:= "apply")) of
        true -> -1;
        false ->
            Cn = xae_bi_cap_name(Nm),
            case (Cn =:= nil orelse Cn =:= []) of
                true -> 0;
                false -> xae_cap_name_mask(Cn)
            end
    end.

%% Upper bound on the capabilities a lambda's body uses directly, or -1 when it calls anything this scan cannot bound
%% (a local or captured function, an unmodeled form) or is larger than the scan budget.
% -spec xae_caps_lam_ub(any(), any()) -> integer().
xae_caps_lam_ub(Desc, Genv) ->
    xae_caps_scan(
        xae_caps_push_forms(al_at(Desc, 2), xae_caps_param_names(al_at(Desc, 1), nil), nil),
        al_at(Desc, 3),
        Genv,
        0,
        0
    ).

%% Lowercase-insensitive names a parameter or binder list introduces.
xae_caps_param_names(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> case is_atom(al_car(Ps)) of
            true -> xae_caps_param_names(al_cdr(Ps), al_cons(al_car(Ps), Acc));
            false -> case (al_pairp(al_car(Ps)) andalso is_atom(al_car(al_car(Ps)))) of
                true -> xae_caps_param_names(al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
                false -> xae_caps_param_names(al_cdr(Ps), Acc)
            end
        end
    end.

%% Pushes each form of a body as a `(form . locals)` scan item.
xae_caps_push_forms(Fs, Locals, Rem) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Rem;
        false -> xae_caps_push_forms(al_cdr(Fs), Locals, al_cons(al_cons(al_car(Fs), Locals), Rem))
    end.

%% True when `h` names a local of the scan or a binding of the closure's captured environment.
% -spec xae_caps_local_p(any(), any(), any()) -> boolean().
xae_caps_local_p(H, Locals, Clenv) ->
    case xae_memq(H, Locals) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(xae_lenv_find(H, Clenv)))
    end.

%% Special forms the lambda scan reads through (their operands are expressions).
% -spec xae_caps_plain_form_p(string()) -> boolean().
xae_caps_plain_form_p(S) ->
    ((S =:= "if") orelse
        (S =:= "progn") orelse
        (S =:= "and") orelse
        (S =:= "or") orelse
        (S =:= "values") orelse
        (S =:= "with-arena") orelse
        (S =:= "catch-return") orelse
        (S =:= "return-val") orelse
        (S =:= "__xa_vec_lit") orelse
        (S =:= "future")).

%% Worklist scan of a lambda body for `xae-caps-lam-ub` (budget 64 compound forms).
% -spec xae_caps_scan(any(), any(), any(), integer(), integer()) -> integer().
xae_caps_scan(Stk, Clenv, Genv, N, Acc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Acc;
        false -> case (N > 64) of
            true -> -1;
            false -> E = al_car(al_car(Stk)),
            Locals = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xae_caps_scan(Rem, Clenv, Genv, N, Acc);
                false -> case (not (is_atom(al_car(E)) andalso (not al_null(al_car(E))))) of
                    true -> -1;
                    false -> case al_truthy(xae_caps_local_p(al_car(E), Locals, Clenv)) of
                        true -> -1;
                        false -> xae_caps_scan_form(
                            al_car(E),
                            string:lowercase(al_str(al_car(E))),
                            E,
                            Locals,
                            Rem,
                            Clenv,
                            Genv,
                            N,
                            Acc
                        )
                    end
                end
            end
        end
    end.

%% One compound form of the lambda scan, by head.
% -spec xae_caps_scan_form(any(), string(), any(), any(), any(), any(), any(), integer(), integer()) -> integer().
xae_caps_scan_form(H, S, E, Locals, Rem, Clenv, Genv, N, Acc) ->
    case (S =:= "quote") of
        true -> xae_caps_scan(Rem, Clenv, Genv, al_wrap((N + 1)), Acc);
        false -> case al_truthy(xae_caps_plain_form_p(S)) of
            true -> xae_caps_scan(xae_caps_push_forms(al_cdr(E), Locals, Rem), Clenv, Genv, al_wrap((N + 1)), Acc);
            false -> case (S =:= "cond") of
                true -> xae_caps_scan(xae_caps_push_clauses(al_cdr(E), Locals, Rem), Clenv, Genv, al_wrap((N + 1)), Acc);
                false -> case ((S =:= "lambda") andalso al_pairp(al_cdr(E))) of
                    true -> xae_caps_scan(
                        xae_caps_push_forms(
                            xae_t12s_body(al_cdr(al_cdr(E))),
                            xae_caps_param_names(al_car(al_cdr(E)), Locals),
                            Rem
                        ),
                        Clenv,
                        Genv,
                        al_wrap((N + 1)),
                        Acc
                    );
                    false -> case ((S =:= "let") andalso al_pairp(al_cdr(E))) of
                        true -> L2 = xae_caps_param_names(al_car(al_cdr(E)), Locals),
                        xae_caps_scan(
                            xae_caps_push_inits(al_car(al_cdr(E)), Locals, xae_caps_push_forms(al_cdr(al_cdr(E)), L2, Rem)),
                            Clenv,
                            Genv,
                            al_wrap((N + 1)),
                            Acc
                        );
                        false -> case ((S =:= "let*") andalso al_pairp(al_cdr(E))) of
                            true -> Pr = xae_caps_push_letstar_inits(al_car(al_cdr(E)), Locals, Rem),
                            xae_caps_scan(
                                xae_caps_push_forms(al_cdr(al_cdr(E)), al_car(Pr), al_cdr(Pr)),
                                Clenv,
                                Genv,
                                al_wrap((N + 1)),
                                Acc
                            );
                            false -> G = maps:get(H, xae_genv_bindings(Genv), nil),
                            U = case (G =:= nil orelse G =:= []) of
                                true -> -1;
                                false -> case (((S =:= "funcall") orelse (S =:= "apply")) andalso al_pairp(al_cdr(E))) of
                                    true -> xae_caps_callee_ub(al_car(al_cdr(E)), Locals, Clenv, Genv);
                                    false -> xae_caps_val_ub_flat(G)
                                end
                            end,
                            case (U < 0) of
                                true -> -1;
                                false ->
                                    xae_caps_scan(
                                        xae_caps_push_forms(
                                            case ((S =:= "funcall") orelse (S =:= "apply")) of
                                                true -> al_cdr(al_cdr(E));
                                                false -> al_cdr(E)
                                            end,
                                            Locals,
                                            Rem
                                        ),
                                        Clenv,
                                        Genv,
                                        al_wrap((N + 1)),
                                        (Acc bor U)
                                    )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Upper bound of a global function value without scanning further lambdas.
% -spec xae_caps_val_ub_flat(any()) -> integer().
xae_caps_val_ub_flat(G) ->
    case (al_truthy(functionp(G)) andalso
        (al_at(G(), 0) =:= 'xae-clo') andalso
        (al_vecp(al_vec_get_or(G(), 13, -1)) orelse (al_vec_get_or(G(), 13, -1) < 0))) of
        true -> -1;
        false -> xae_caps_val_ub(G, nil)
    end.

%% Upper bound of the callee operand of `funcall` / `apply` in a lambda scan: a global function name, else unknown.
% -spec xae_caps_callee_ub(any(), any(), any(), any()) -> integer().
xae_caps_callee_ub(F, Locals, Clenv, Genv) ->
    case (is_atom(F) andalso
        (not (F =:= nil orelse F =:= [])) andalso
        (not al_truthy(xae_caps_local_p(F, Locals, Clenv)))) of
        true ->
            G = maps:get(F, xae_genv_bindings(Genv), nil),
            case (G =:= nil orelse G =:= []) of
                true -> -1;
                false -> xae_caps_val_ub_flat(G)
            end;
        false -> -1
    end.

%% Pushes the elements of every `cond` clause.
xae_caps_push_clauses(Cls, Locals, Rem) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Rem;
        false ->
            xae_caps_push_clauses(
                al_cdr(Cls),
                Locals,
                case al_pairp(al_car(Cls)) of
                    true -> xae_caps_push_forms(al_car(Cls), Locals, Rem);
                    false -> Rem
                end
            )
    end.

%% Pushes every binding initializer of a `let` binding list.
xae_caps_push_inits(Bnds, Locals, Rem) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Rem;
        false ->
            xae_caps_push_inits(
                al_cdr(Bnds),
                Locals,
                case (al_pairp(al_car(Bnds)) andalso al_pairp(al_cdr(al_car(Bnds)))) of
                    true -> al_cons(al_cons(al_car(al_cdr(al_car(Bnds))), Locals), Rem);
                    false -> Rem
                end
            )
    end.

%% Pushes `let*` binding initializers sequentially, each seeing only earlier bindings, returning `(final-locals . stk)`.
xae_caps_push_letstar_inits(Bnds, Locals, Rem) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(Locals, Rem);
        false ->
            B = al_car(Bnds),
            Nrem = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_car(al_cdr(B)), Locals), Rem);
                false -> Rem
            end,
            Nl = xae_caps_param_names([B], Locals),
            xae_caps_push_letstar_inits(al_cdr(Bnds), Nl, Nrem)
    end.

%% Capability a builtin requires, mirroring `xa-op-required-cap` in src/xa_comp_traits_prepass.aln (keep in sync), or
%% nil for a pure builtin.
% -spec xae_bi_cap_name(string()) -> any().
xae_bi_cap_name(Nm) ->
    case (al_len(Nm) < 4) of
        true -> nil;
        false -> case ((Nm =:= "print") orelse
            (Nm =:= "print-err") orelse
            (Nm =:= "read-line") orelse
            (Nm =:= "cli-args") orelse
            (Nm =:= "sys-argv") orelse
            (Nm =:= "sys-time-ns") orelse
            (Nm =:= "sys-wall-seconds") orelse
            (Nm =:= "write-stdout")) of
            true -> "io";
            false -> case ((Nm =:= "read-file") orelse
                (Nm =:= "mmap-file") orelse
                (Nm =:= "sys-stat") orelse
                (Nm =:= "sys-readdir") orelse
                (Nm =:= "sys-lstat") orelse
                (Nm =:= "sys-readlink") orelse
                (Nm =:= "sys-getcwd") orelse
                (Nm =:= "sys-random-bytes")) of
                true -> "fs-ro";
                false -> case ((Nm =:= "write-file") orelse
                    (Nm =:= "append-file") orelse
                    (Nm =:= "bytes-write-file") orelse
                    (Nm =:= "sys-mkdir") orelse
                    (Nm =:= "sys-rename") orelse
                    (Nm =:= "sys-unlink") orelse
                    (Nm =:= "xa-write-elf-raw")) of
                    true -> "fs-rw";
                    false -> case ((Nm =:= "spawn") orelse
                        (Nm =:= "self") orelse
                        (Nm =:= "send") orelse
                        (Nm =:= "recv") orelse
                        (Nm =:= "recv-timeout") orelse
                        (Nm =:= "monitor") orelse
                        (Nm =:= "pmap")) of
                        true -> "actors";
                        false -> case ((Nm =:= "make-pid") orelse (Nm =:= "node-listen") orelse (Nm =:= "node-connect")) of
                            true -> "net";
                            false -> case ((Nm =:= "sys-exec") orelse
                                (Nm =:= "proc-spawn") orelse
                                (Nm =:= "proc-write") orelse
                                (Nm =:= "proc-read-line") orelse
                                (Nm =:= "proc-wait")) of
                                true -> "exec";
                                false -> case (Nm =:= "xa-try") of
                                    true -> "try";
                                    false -> case ((Nm =:= "xa-jit-call") orelse
                                        (Nm =:= "xa-jit-sandbox") orelse
                                        (Nm =:= "xa-jit-sandbox-stats") orelse
                                        (Nm =:= "xa-jit-sandbox-isolated")) of
                                        true -> "jit";
                                        false -> xae_bi_cap_name_2(Nm)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Second half of `xae-bi-cap-name`: the prefix families (`ffi-`, `fd-`, `unix-`, `uring-`, `shm-ring-`) and the
%% raw-fd builtins.
% -spec xae_bi_cap_name_2(string()) -> any().
xae_bi_cap_name_2(Nm) ->
    case (Nm =:= "sys-fd-read-bytes") of
        true -> "io+fs-ro";
        false -> case (Nm =:= "sys-fd-write-bytes") of
            true -> "io+fs-rw";
            false -> case ((Nm =:= "sys-fd-read-ptr") orelse
                (Nm =:= "sys-fd-read-exact-ptr") orelse
                (Nm =:= "sys-fd-write-ptr")) of
                true -> "io+ffi";
                false -> case (al_truthy(xae_str_pfx_p(Nm, "ffi-")) andalso
                    (not (Nm =:= "ffi-null-ptr")) andalso
                    (not (Nm =:= "ffi-ptr-null?")) andalso
                    (not (Nm =:= "ffi-callback"))) of
                    true -> "ffi";
                    false -> case ((Nm =:= "fd-pread") orelse
                        (Nm =:= "fd-pread-u8") orelse
                        (Nm =:= "fd-size") orelse
                        al_truthy(xae_str_pfx_p(Nm, "fd-mmap")) orelse
                        (Nm =:= "fd-munmap")) of
                        true -> "fs-ro";
                        false -> case al_truthy(xae_str_pfx_p(Nm, "fd-")) of
                            true -> "fs-rw";
                            false -> case (al_truthy(xae_str_pfx_p(Nm, "unix-")) orelse al_truthy(xae_str_pfx_p(Nm, "shm-ring-"))) of
                                true -> "net";
                                false -> case ((Nm =:= "uring-batch-pwrite-sync") orelse (Nm =:= "uring-ring-pwrite-sync")) of
                                    true -> "fs-rw";
                                    false -> case al_truthy(xae_str_pfx_p(Nm, "uring-")) of
                                        true -> "fs-ro";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True for a raw-fd byte builtin call on a literal stdio fd (0, 1 or 2), which needs only `io`, as the compiler's
%% `xa-op-call-required-cap` reads it.
% -spec xae_bi_stdio_call_p(string(), any()) -> boolean().
xae_bi_stdio_call_p(Nm, Args) ->
    (((Nm =:= "sys-fd-read-bytes") orelse (Nm =:= "sys-fd-write-bytes")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        is_number(al_car(Args)) andalso
        (not is_float(al_car(Args))) andalso
        (al_car(Args) >= 0) andalso
        (al_car(Args) =< 2)).

%% Raises the capability error when the running function's context does not allow builtin `bname`'s capability, so
%% the effect never runs; returns t otherwise. Pure builtins and an unrestricted context pass at once; `!fs-rw`
%% grants `!fs-ro` (`xae-caps-eff`).
xae_caps_check(Bname, Args, Genv) ->
    Ctx = xae_caps_eff(xae_genv_caps(Genv)),
    case (Ctx =:= xae_caps_all()) of
        true -> true;
        false ->
            Nm = al_str(Bname),
            Cn = case al_truthy(xae_bi_stdio_call_p(Nm, Args)) of
                true -> "io";
                false -> xae_bi_cap_name(Nm)
            end,
            M = case (Cn =:= nil orelse Cn =:= []) of
                true -> 0;
                false -> xae_cap_name_mask(Cn)
            end,
            case ((M =< 0) orelse ((Ctx band M) =:= M)) of
                true -> true;
                false -> xae_raise(("Capability error: " ++ Nm ++ " requires !" ++ Cn ++ ", which the running function does not declare (functions are pure by default; an effect" ++ " reached through a first-class value is charged to the function that runs it)"))
            end
    end.

%% Display of a capability clause as the compiler prints it (`!dyn`, `(!actors !try)`).
% -spec xae_t12c_clause_disp(any()) -> string().
xae_t12c_clause_disp(Spec) ->
    string:lowercase(xae_format_sexp(Spec)).

%% Raises the compiler's capability diagnostic for a definition whose own body needs capability `cn`.
% -spec xae_t12c_fail(string(), string(), any()) -> any().
xae_t12c_fail(Fname, Cn, Spec) ->
    xae_raise(
        case (Spec =:= nil orelse Spec =:= []) of
            true -> ("Capability error in " ++ Fname ++ ": requires !" ++ Cn ++ " (functions are pure by default; annotate !" ++ Cn ++ " if intended)");
            false -> ("Capability error in " ++ Fname ++ ": requires !" ++ Cn ++ " not in " ++ xae_t12c_clause_disp(Spec))
        end
    ).

%% First part of capability name `cn` (`io`, or the parts of a composite such as `io+fs-rw`) that effective mask
%% `m` does not grant, or nil when it grants every part.
% -spec xae_t12c_missing_part(string(), integer()) -> any().
xae_t12c_missing_part(Cn, M) ->
    Parts = xae_t12e_cap_parts(Cn, 0, 0, nil),
    xae_t12c_missing_loop(Parts, M).

%% Worker of `xae-t12c-missing-part` over `!`-prefixed part names.
% -spec xae_t12c_missing_loop(any(), integer()) -> any().
xae_t12c_missing_loop(Ps, M) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            Nm = al_sub(al_car(Ps), 1, al_len(al_car(Ps))),
            Pm = xae_cap_name_mask(Nm),
            case ((Pm >= 0) andalso ((M band Pm) =:= Pm)) of
                true -> xae_t12c_missing_loop(al_cdr(Ps), M);
                false -> Nm
            end
    end.

%% Capability an unshadowed call head needs (with the stdio raw-fd rule), or nil.
% -spec xae_t12c_head_cap(string(), any(), any(), any()) -> any().
xae_t12c_head_cap(Hn, Args, Shadow, Cx) ->
    case (maps:is_key(Hn, Shadow) orelse
        (al_map_get_or(xae_t12s_cx_counts(Cx), Hn, 0) > 0) orelse
        maps:is_key(Hn, xae_t12s_cx_sigs(Cx))) of
        true -> nil;
        false -> case al_truthy(xae_bi_stdio_call_p(Hn, Args)) of
            true -> "io";
            false -> case (((Hn =:= "funcall") orelse (Hn =:= "apply")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                is_atom(al_car(Args)) andalso
                (not al_null(al_car(Args)))) of
                true -> xae_t12c_head_cap(string:lowercase(al_str(al_car(Args))), nil, Shadow, Cx);
                false -> xae_bi_cap_name(Hn)
            end
        end
    end.

%% Scope extended with every name a binder list introduces.
xae_t12c_shadow_binders(Bs, Shadow) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Shadow;
        false -> case al_truthy(xae_t12s_nm(al_car(Bs))) of
            true -> xae_t12c_shadow_binders(al_cdr(Bs), al_put(Shadow, xae_t12s_nm(al_car(Bs)), true));
            false -> case al_pairp(al_car(Bs)) of
                true -> xae_t12c_shadow_binders(al_cdr(Bs), xae_t12s_bind_all_syms([al_car(al_car(Bs))], Shadow));
                false -> xae_t12c_shadow_binders(al_cdr(Bs), Shadow)
            end
        end
    end.

%% Pushes each form with scope `shadow` onto the direct-effect scan worklist.
xae_t12c_push(Fs, Shadow, Rem) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Rem;
        false -> xae_t12c_push(al_cdr(Fs), Shadow, al_cons(al_cons(al_car(Fs), Shadow), Rem))
    end.

%% Pushes the bodies of `case` / `match` clauses (never `case` keys); `pat` binds each clause's pattern symbols.
% -spec xae_t12c_push_arms(any(), any(), boolean(), any()) -> any().
xae_t12c_push_arms(Cls, Shadow, Pat, Rem) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Rem;
        false ->
            xae_t12c_push_arms(
                al_cdr(Cls),
                Shadow,
                Pat,
                case al_pairp(al_car(Cls)) of
                    true ->
                        xae_t12c_push(
                            al_cdr(al_car(Cls)),
                            case al_truthy(Pat) of
                                true -> xae_t12s_bind_all_syms([al_car(al_car(Cls))], Shadow);
                                false -> Shadow
                            end,
                            Rem
                        );
                    false -> Rem
                end
            )
    end.

%% Worklist scan of a definition body for the capabilities it needs directly (lambda bodies and `xa-try` thunks
%% included, as the compiler charges them to the enclosing definition); calls the checker `k` on each one.
% -spec xae_t12c_scan(any(), any(), string(), integer(), any()) -> any().
xae_t12c_scan(Stk, Cx, Fname, M, Spec) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false ->
            E = al_car(al_car(Stk)),
            Sh = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            Hn = xae_t12s_hd(E),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xae_t12c_scan(Rem, Cx, Fname, M, Spec);
                false -> case (Hn =:= nil orelse Hn =:= []) of
                    true -> xae_t12c_scan(xae_t12c_push(E, Sh, Rem), Cx, Fname, M, Spec);
                    false -> case maps:is_key(Hn, Sh) of
                        true -> xae_t12c_scan(xae_t12c_push(al_cdr(E), Sh, Rem), Cx, Fname, M, Spec);
                        false -> xae_t12c_scan(xae_t12c_step(Hn, E, Sh, Rem, Cx, Fname, M, Spec), Cx, Fname, M, Spec)
                    end
                end
            end
    end.

%% One form of `xae-t12c-scan`: returns the new worklist, raising on a capability the definition does not declare.
% -spec xae_t12c_step(string(), any(), any(), any(), any(), string(), integer(), any()) -> any().
xae_t12c_step(Hn, E, Sh, Rem, Cx, Fname, M, Spec) ->
    case (al_truthy(xae_t12s_opaque_p(Hn)) orelse
        al_truthy(xae_t12s_def_head_p(Hn)) orelse
        (Hn =:= "requires") orelse
        (Hn =:= "ensures") orelse
        (Hn =:= "decreases")) of
        true -> Rem;
        false -> case ((Hn =:= "lambda") andalso al_pairp(al_cdr(E))) of
            true -> xae_t12c_push(xae_t12s_body(al_cdr(al_cdr(E))), xae_t12c_shadow_binders(al_car(al_cdr(E)), Sh), Rem);
            false -> case (((Hn =:= "let") orelse (Hn =:= "par-let")) andalso al_pairp(al_cdr(E))) of
                true -> S2 = xae_t12c_shadow_binders(al_car(al_cdr(E)), Sh),
                xae_t12c_push(al_cdr(al_cdr(E)), S2, xae_t12c_push(xae_t12c_inits(al_car(al_cdr(E)), nil), Sh, Rem));
                false -> case ((Hn =:= "let*") andalso al_pairp(al_cdr(E))) of
                    true -> Pr = xae_t12c_push_letstar_inits(al_car(al_cdr(E)), Sh, Rem),
                    xae_t12c_push(al_cdr(al_cdr(E)), al_car(Pr), al_cdr(Pr));
                    false -> case (((Hn =:= "bind") orelse (Hn =:= "mv-let")) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_pairp(al_cdr(al_cdr(E)))) of
                        true -> al_cons(al_cons(al_nth(2, E), Sh), xae_t12c_push(al_cdr(al_cdr(al_cdr(E))), xae_t12c_shadow_binders(al_car(al_cdr(E)), Sh), Rem));
                        false -> case ((Hn =:= "case") andalso al_pairp(al_cdr(E))) of
                            true -> al_cons(al_cons(al_car(al_cdr(E)), Sh), xae_t12c_push_arms(al_cdr(al_cdr(E)), Sh, nil, Rem));
                            false -> case ((Hn =:= "match") andalso al_pairp(al_cdr(E))) of
                                true -> al_cons(al_cons(al_car(al_cdr(E)), Sh), xae_t12c_push_arms(al_cdr(al_cdr(E)), Sh, true, Rem));
                                false -> case (Hn =:= "recv-match") of
                                    true -> xae_t12c_push_arms(al_cdr(E), Sh, true, Rem);
                                    false -> Cn = xae_t12c_head_cap(Hn, al_cdr(E), Sh, Cx),
                                    Miss = case (Cn =:= nil orelse Cn =:= []) of
                                        true -> nil;
                                        false -> xae_t12c_missing_part(Cn, M)
                                    end,
                                    case (Miss =:= nil orelse Miss =:= []) of
                                        true -> xae_t12c_push(al_cdr(E), Sh, Rem);
                                        false -> xae_t12c_fail(Fname, Miss, Spec)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Initializer expressions of a binding list.
xae_t12c_inits(Bnds, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            xae_t12c_inits(
                al_cdr(Bnds),
                case (al_pairp(al_car(Bnds)) andalso al_pairp(al_cdr(al_car(Bnds)))) of
                    true -> al_cons(al_car(al_cdr(al_car(Bnds))), Acc);
                    false -> Acc
                end
            )
    end.

%% Pushes `let*` initializers sequentially so each initializer sees only earlier binders, returning `(final-sh . stk)`.
xae_t12c_push_letstar_inits(Bnds, Sh, Rem) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(Sh, Rem);
        false ->
            B = al_car(Bnds),
            Nrem = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_car(al_cdr(B)), Sh), Rem);
                false -> Rem
            end,
            Nsh = xae_t12c_shadow_binders([B], Sh),
            xae_t12c_push_letstar_inits(al_cdr(Bnds), Nsh, Nrem)
    end.

%% Static check of one definition's own body: a typed or capability-annotated definition that directly uses an
%% effectful builtin its clause does not grant (effect variables grant nothing concrete, `!dyn` grants no
%% capability, `!fs-rw` grants `!fs-ro`) is refused with the compiler's diagnostic. Wholly untyped definitions
%% without a clause (gradual code), names defined more than once and clauses naming unknown capabilities are skipped.
% -spec xae_t12c_chk_def(string(), any(), any(), any(), boolean(), any()) -> any().
xae_t12c_chk_def(Fname, Params, Tail, Effset, Typed, Cx) ->
    Rest = xae_t12s_body(Tail),
    Spec = xae_caps_clause(Rest),
    Conc = xae_caps_concrete(Spec, Effset),
    case (((Spec =:= nil orelse Spec =:= []) andalso (not al_truthy(Typed))) orelse
        (Conc < 0) orelse
        (al_map_get_or(xae_t12s_cx_counts(Cx), string:lowercase(Fname), 0) > 1)) of
        true -> true;
        false ->
            xae_t12c_scan(
                xae_t12c_push(
                    case (Spec =:= nil orelse Spec =:= []) of
                        true -> Rest;
                        false -> al_cdr(Rest)
                    end,
                    xae_t12c_shadow_binders(Params, #{}),
                    nil
                ),
                Cx,
                Fname,
                xae_caps_eff((Conc band (xae_caps_all() bxor xae_caps_dyn_bit()))),
                Spec
            )
    end.

%% Static check of a concrete single-type `(impl (Trait Type) (def m ...) ...)`: each method's own body, named as
%% the compiler names the lowered method (`__xat_impl_<trait>_<type>_<m>`).
xae_t12c_chk_impl(Args, Cx) ->
    Hdr = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xae_t12s_nm(al_car(Hdr))) andalso
        al_pairp(al_cdr(Hdr)) andalso
        al_truthy(xae_t12s_nm(al_car(al_cdr(Hdr)))) andalso
        al_null(al_cdr(al_cdr(Hdr)))) of
        true ->
            xae_t12c_chk_impl_defs(
                al_cdr(Args),
                ("__xat_impl_" ++ xae_t12s_nm(al_car(Hdr)) ++ "_" ++ xae_t12s_nm(al_car(al_cdr(Hdr))) ++ "_"),
                Cx
            );
        false -> true
    end.

%% Checks every `def` member of an impl body.
% -spec xae_t12c_chk_impl_defs(any(), string(), any()) -> any().
xae_t12c_chk_impl_defs(Ds, Pfx, Cx) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> true;
        false ->
            D = al_car(Ds),
            case (al_truthy(xae_t12s_def_head_p(xae_t12s_hd(D))) andalso
                al_pairp(al_cdr(D)) andalso
                al_truthy(xae_t12s_nm(al_car(al_cdr(D)))) andalso
                al_pairp(al_cdr(al_cdr(D)))) of
                true ->
                    xae_t12c_chk_def(
                        (Pfx ++ xae_t12s_nm(al_car(al_cdr(D)))),
                        al_nth(2, D),
                        al_cdr(al_cdr(al_cdr(D))),
                        #{},
                        true,
                        Cx
                    );
                false -> true
            end,
            xae_t12c_chk_impl_defs(al_cdr(Ds), Pfx, Cx)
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

