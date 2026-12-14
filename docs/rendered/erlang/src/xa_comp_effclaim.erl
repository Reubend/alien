% [Alien pure view (erlang) | 39 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtyp_eff_claim_neg_p/2, xa_gtyp_any_claim_push/3, xa_gtyp_any_claim_pair_bad_p/3, xa_gtyp_eff_cast_bad_at_p/3, xa_gtyp_claim_any_args_bad_p/6, xa_gtyp_inv_args_claim_ok_p/5, xa_gtyp_tvar_push_map/3, xa_gtyp_eff_claim_either_p/2, xa_gtyp_arg_skip_p/3, xa_gtyp_erase_neg_p/2, xa_gtyp_erase_neg_args_p/5, xa_gtyp_any_neg_p/2, xa_gtyp_join_keep_neg/4, xa_gtyp_join_top_keep_neg/3, xa_gtyp_vecref_neg_chk/5, xa_gtyp_nom_at_type/5, xa_gtyp_adt_held_slots/5, xa_gtyp_chk_apply_unk_callee/6, xa_gtyp_join_ea/3, xa_gtyp_join_any_claim/3, xa_gtyp_join_any_keep/2, xa_gtyp_fold_unk_join/3, xa_gtyp_tp_fn_neg_chk/4, xa_gtyp_or_refine_mem/3, xa_gtyp_gen_pred_call_p/3, xa_gtyp_chk_any_args/4, xa_gtyp_chk_any_args_loop/4, xa_gtyp_ea_p/1, xa_gtyp_ja_p/1, xa_gtyp_ja_add/2, xa_gtyp_ja_add_list/2, xa_gtyp_mk_ja/1, xa_gtyp_ja_deep_lim/0, xa_gtyp_sexp_n/3, xa_gtyp_drop_nil_loop/2, xa_gtyp_ja_strip_nil/1, xa_gtyp_join_ja/3, xa_gtyp_narrow_ja_pred/5]).

%% True when `t0` claims in the NEGATIVE reading: its holder must SUPPLY a value carrying a definite effect contract, so letting it flow into `any` or a bare `fn` hands that obligation to code nothing checks. A bare
%% nominal name claims through the negative table (`xa-gtyp-nom-negclaim-p`).
xa_gtyp_eff_claim_neg_p(T0, Subst) ->
    case is_list(T0) of
        true -> xa_gtyp_nom_negclaim_p(T0, Subst);
        false ->
            case (is_list(T0) andalso T0 =/= []) of
                true ->
                    xa_gtyp_eff_claim_pol_p([[T0]], Subst, 0);
                false -> nil
            end
    end.

%% Worklist step of `xa-gtyp-any-claim-pair-bad-p`: pushes the paired children of two same-shaped terms.
xa_gtyp_any_claim_push(A, B, Rem) ->
    case (al_null((is_list(A) andalso A =/= [])) orelse al_null((is_list(B) andalso B =/= []))) of
        true -> Rem;
        false -> case (al_truthy(xa_gtrec_term_p(A)) andalso al_truthy(xa_gtrec_term_p(B))) of
            true -> xa_gtrec_claim_pairs(A, B, Rem);
            false -> case ((al_car(A) =:= "fn") andalso
                (al_car(B) =:= "fn") andalso
                (xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, B)))) of
                true -> al_cons(al_cons(al_nth(2, A), al_nth(2, B)), xa_gtyp_push_pairs(al_nth(1, A), al_nth(1, B), Rem));
                false -> case (((al_car(A) =:= "g") orelse (al_car(A) =:= "m")) andalso
                    ((al_car(B) =:= "g") orelse (al_car(B) =:= "m")) andalso
                    (al_nth(1, A) =:= al_nth(1, B)) andalso
                    (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                    true -> xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), Rem);
                    false -> case ((al_car(A) =:= "?") andalso (al_car(B) =:= "?")) of
                        true -> al_cons(al_cons(al_nth(1, A), al_nth(1, B)), Rem);
                        false -> case ((al_car(A) =:= "vn") andalso (al_car(B) =:= "vn")) of
                            true -> al_cons(al_cons(al_nth(2, A), al_nth(2, B)), Rem);
                            false -> case ((al_car(A) =:= "u") andalso (al_car(B) =:= "u")) of
                                true -> [al_cons(al_nth(1, A), al_nth(1, B)) | al_cons(al_cons(al_nth(2, A), al_nth(2, B)), Rem)];
                                false -> Rem
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when some `(actual . expected)` pair in `stk` puts a gradual `any` against a claiming type ANYWHERE inside the two terms: `(Sink !e (list any))` versus `(Sink !e (list HO))` hides it one level below the top.
xa_gtyp_any_claim_pair_bad_p(Stk, Subst, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Pr = al_car(Stk),
            A = xa_gtyp_deref(al_car(Pr), Subst),
            B = xa_gtyp_deref(al_cdr(Pr), Subst),
            Rem = al_cdr(Stk),
            Effp = (((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "eff")) orelse
                ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "eff"))),
            case (N > (4 * xa_gtyp_size_lim())) of
                true -> true;
                false -> case al_truthy(Effp) of
                    true -> xa_gtyp_any_claim_pair_bad_p(Rem, Subst, (N + 1));
                    false -> case ((A =:= nil orelse A =:= []) andalso al_truthy(xa_gtyp_eff_cast_bad_at_p(strict, B, Subst))) of
                        true -> true;
                        false -> case ((B =:= nil orelse B =:= []) andalso al_truthy(xa_gtyp_eff_cast_bad_at_p(strict, A, Subst))) of
                            true -> true;
                            false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                                true -> xa_gtyp_any_claim_pair_bad_p(Rem, Subst, (N + 1));
                                false -> xa_gtyp_any_claim_pair_bad_p(xa_gtyp_any_claim_push(A, B, Rem), Subst, (N + 1))
                            end
                        end
                    end
                end
            end
    end.

%% `xa-gtyp-eff-cast-bad-p` for a type-argument position of variance `m`: an invariant or contravariant position reads both polarities, every other keeps the positive one; the bottom-slot half is unchanged.
xa_gtyp_eff_cast_bad_at_p(M, T2, Subst) ->
    case (not (T2 =:= nil orelse T2 =:= [])) of
        true ->
            case (not (T2 =:= "__err__")) of
                true ->
                    case xa_gtyp_eff_claim_p([T2], Subst, 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case ((M =:= strict) orelse (M =:= contra)) of
                                true ->
                                    xa_gtyp_eff_claim_neg_p(T2, Subst);
                                false -> nil
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol([T2], true, nil), Subst, 0, nil)
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when an invariant or contravariant argument position of two same-head generic applications pairs a gradual `any` with a claiming type, which let `(Sink !e any)` forge a `(Sink !e HO)`; a nominal `("eff" ...)` argument is exempt, as in `xa-gtyp-push-g-args`.
xa_gtyp_claim_any_args_bad_p(Name, Mode, As, Bs, Subst, Idx) ->
    case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
        true -> nil;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            A = xa_gtyp_deref(al_car(As), Subst),
            B = xa_gtyp_deref(al_car(Bs), Subst),
            Effp = (((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "eff")) orelse
                ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "eff"))),
            case (((M =:= strict) orelse (M =:= contra) orelse (M =:= inv)) andalso
                (Effp =:= nil orelse Effp =:= []) andalso
                al_truthy(xa_gtyp_any_claim_pair_bad_p([al_cons(A, B)], Subst, 0))) of
                true -> true;
                false -> xa_gtyp_claim_any_args_bad_p(Name, Mode, al_cdr(As), al_cdr(Bs), Subst, (Idx + 1))
            end
    end.

%% Per-position variance check of two same-head generic applications plus the guard above (the direct unification and its deferred re-check both apply them).
xa_gtyp_inv_args_claim_ok_p(Name, Mode, As, Bs, Subst) ->
    case al_truthy(xa_gtyp_inv_args_ok_p(Name, Mode, As, Bs, Subst, 0)) of
        true ->
            al_null(xa_gtyp_claim_any_args_bad_p(Name, Mode, As, Bs, Subst, 0));
        false -> nil
    end.

%% Pushes a `map` field's type arguments onto the variance worklist: the key is invariant for type parameters (`'invt` keeps a nested effect parameter covariant, Wave-T11 Feature 2), the value keeps the enclosing polarity.
xa_gtyp_tvar_push_map(Args, Pol, Rem) ->
    R1 = case (is_list(Args) andalso Args =/= []) of
        true -> al_cons(al_cons(al_car(Args), invt), Rem);
        false -> Rem
    end,
    case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_cons(al_cons(al_car(al_cdr(Args)), Pol), R1);
        false -> R1
    end.

%% True when `a` makes a definite effect claim in either polarity.
xa_gtyp_eff_claim_either_p(A, Subst) ->
    case xa_gtyp_eff_claim_p([A], Subst, 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_gtyp_eff_claim_neg_p(A, Subst)
    end.

%% True when one call argument needs no unification: an expected `any` takes any actual that owes no effect obligation, and an unknown actual meets any expected type that claims nothing.
xa_gtyp_arg_skip_p(Ta, Tk, Dyn) ->
    case case ((Tk =:= nil orelse Tk =:= []) orelse
        al_truthy(xa_gtyp_ja_p(Tk)) orelse
        al_truthy(xa_gtyp_ea_p(Tk))) of
        true ->
            al_null(xa_gtyp_eff_claim_neg_p(Ta, al_car(Dyn)));
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Ta =:= nil orelse Ta =:= []) andalso
                al_null(xa_gtyp_eff_cast_bad_p(Tk, xa_gtyp_absorb_unk_deep(Tk, al_car(Dyn)))))
    end.

%% True when collapsing `t1` (`("g"/"m" name args)`) to a bare container or nominal name drops a negative effect
%% obligation that its readers would then see as `any`: one owed through a covariant argument or a literal slot
%% (`(list pure-g)` as `list`), or a user nominal's own fields. Invariant and contravariant arguments are left to the
%% either-polarity erasure rule (`xa-gtyp-eff-erase-args-bad-p`), so a typed pure-protocol pid still meets a bare pid.
xa_gtyp_erase_neg_p(T1, Subst) ->
    case (is_list(T1) andalso T1 =/= []) of
        true ->
            case ((al_car(T1) =:= "g") orelse (al_car(T1) =:= "m")) of
                true ->
                    case xa_gtyp_nom_negclaim_p(T1, Subst) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_gtyp_erase_neg_args_p(al_nth(1, T1), xa_gtyp_inv_mode(al_nth(1, T1)), al_nth(2, T1), 0, Subst) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_gtyp_any_neg_p(xa_nth_safe(3, T1), Subst)
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Worker of `xa-gtyp-erase-neg-p` over the type arguments `args` of `name` from position `idx`.
xa_gtyp_erase_neg_args_p(Name, Mode, Args, Idx, Subst) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            case ((not (M =:= strict)) andalso
                (not (M =:= contra)) andalso
                al_truthy(xa_gtyp_eff_claim_neg_p(al_car(Args), Subst))) of
                true -> true;
                false -> xa_gtyp_erase_neg_args_p(Name, Mode, al_cdr(Args), (Idx + 1), Subst)
            end
    end.

%% True when a type of the list `ts` (nil or not a list: none) owes a negative effect obligation.
xa_gtyp_any_neg_p(Ts, Subst) ->
    case al_null((is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_eff_claim_neg_p(al_car(Ts), Subst)) of
            true -> true;
            false -> xa_gtyp_any_neg_p(al_cdr(Ts), Subst)
        end
    end.

%% Join result `r` of two branch types, kept as their closed union when a side owes a negative effect obligation that
%% `r` no longer owes (the gradual join widened it to `any`, a bare `fn` or a bare container): `(if c 1 pure-g)` is no
%% `any` for `funcall` to feed, and `(if c (vec 1 2) (make-Box pure-g))` no bare `vec` for `at` to read. A result
%% demanding bottom where a side owed the obligation (a function meet taking `(Opt __err__)`) accepts nothing there,
%% so it stands. When two non-`any` sides widen to `nil`, preserves join-synthesized provenance `("ja" (d1 d2))` so
%% no enclosing join can later treat that widened `any` as an explicit `any` and wash it into a claiming member.
xa_gtyp_join_keep_neg(R, D1, D2, Subst) ->
    case ((al_truthy(xa_gtyp_eff_claim_neg_p(D1, Subst)) orelse
            al_truthy(xa_gtyp_eff_claim_neg_p(D2, Subst))) andalso
        al_null(xa_gtyp_eff_claim_neg_p(R, Subst)) andalso
        al_null(xa_gtyp_bot_pos_loop([[R]], Subst, 0, nil))) of
        true -> xa_gtyp_mk_or_in([D1, D2], Subst);
        false -> case ((R =:= nil orelse R =:= []) andalso
            (not (D1 =:= nil orelse D1 =:= [])) andalso
            (not (D2 =:= nil orelse D2 =:= []))) of
            true -> xa_gtyp_mk_ja([D1, D2]);
            false -> R
        end
    end.

%% `xa-gtyp-join-keep-neg` over a whole branch join of `t1` and `t2`, whose `(type . dyn)` answer is `res`, so every
%% arm of `xa-gtyp-join-eval` (`values`, fixed-length vectors, failed variable joins included) keeps the obligation.
xa_gtyp_join_top_keep_neg(T1, T2, Res) ->
    Subst = al_car(al_cdr(Res)),
    case (al_truthy(xa_gtyp_eff_claim_neg_p(T1, Subst)) orelse
        al_truthy(xa_gtyp_eff_claim_neg_p(T2, Subst))) of
        true ->
            al_cons(xa_gtyp_join_keep_neg(
    al_car(Res),
    xa_gtyp_resolve_eval(T1, Subst, nil),
    xa_gtyp_resolve_eval(T2, Subst, nil),
    Subst
), al_cdr(Res));
        false -> Res
    end.

%% Element type answer `res` (`(type . dyn)`) of `at`/`vec-ref` on `t0` at index form `idx`, refused when it is `any`
%% while `t0` owes a negative effect obligation: a dynamic index into a `(struct Box (f (fn ((fn (i64) i64 !pure))
%% i64)))`, or an index into a union holding one, would read `f` as `any` for `funcall` to feed an impure callback.
%% Slot 0 of a struct or ADT is its tag, which every generated predicate and accessor reads.
xa_gtyp_vecref_neg_chk(Hn, T0, Idx, State, Res) ->
    case (al_null(xa_gtyp_deref(al_car(Res), al_car(al_cdr(Res)))) andalso
        (not ((Idx =:= 0) andalso is_list(T0) andalso al_truthy(xa_typ_is_struct_p(T0)))) andalso
        al_truthy(xa_gtyp_eff_claim_neg_p(T0, al_car(al_cdr(Res))))) of
        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": " ++ (Hn ++ (" cannot type an element of " ++ (xa_gtyp_fmt_eval(T0, al_car(al_cdr(Res)), nil) ++ (", which holds a value owing an effect obligation (give it a precise type, or read a struct field" ++ " with a literal index or its accessor)"))))))));
        false -> Res
    end.

%% `(type . dyn1)` of `(at x idx)`, literal `idx >= 1`, on a struct or ADT `t0` the declared-field path does not type
%% (type metadata `tm`): a slot of an ADT owing a negative effect obligation is the closed union of that slot over
%% the variants holding it, so `(at (Live pure-g) 1)` keeps its callback contract; otherwise the slot's base type.
xa_gtyp_nom_at_type(T0, Idx, Tm, St0, Dyn1) ->
    Nt = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
        al_truthy(al_nth(3, Tm)) andalso
        al_truthy(xa_gtyp_nom_negclaim_p(T0, al_car(Dyn1)))) of
        true -> xa_gtyp_adt_held_slots(al_nth(2, Tm), Idx, xa_gtyp_tm_own_tmap(Tm), St0, nil);
        false -> nil
    end,
    al_cons(case (Nt =:= nil orelse Nt =:= []) of
    true -> xa_gtyp_norm_base(xa_typ_st_field(T0, Idx, St0));
    false -> xa_gtyp_mk_or(Nt)
end, Dyn1).

%% Declared types of slot `idx` over the variants `vars` of an ADT that hold it (nil when none does), its own
%% parameters read through `tmap`.
xa_gtyp_adt_held_slots(Vars, Idx, Tmap, St0, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_null(al_pairp(al_car(Vars))) orelse (xa_list_len(al_cdr(al_car(Vars))) < Idx)) of
            true -> xa_gtyp_adt_held_slots(al_cdr(Vars), Idx, Tmap, St0, Acc);
            false -> xa_gtyp_adt_held_slots(
                al_cdr(Vars),
                Idx,
                Tmap,
                St0,
                al_cons(xa_gtyp_raw_eval(al_nth((Idx - 1), al_cdr(al_car(Vars))), Tmap, St0, nil), Acc)
            )
        end
    end.

%% At `(apply f a1 ... an xs)` or `(spawn f xs)` with `f` of unknown or bare `fn` type, or a `functionp`-refined type
%% parameter, checks every argument and spread element as one filling an `any` parameter (`xa-gtyp-chk-apply-claims`):
%% nothing checks what such a callee does with a value owing a negative effect obligation, so `(apply f (list
%% pure-g))` is refused as `(id-untyped pure-g)` is.
xa_gtyp_chk_apply_unk_callee(Hn, ArgVals, ArgsOrig, Env, State, Dyn) ->
    case (((Hn =:= "apply") orelse ((Hn =:= "spawn") andalso (xa_list_len(ArgVals) =:= 2))) andalso
        (is_list(ArgVals) andalso ArgVals =/= []) andalso
        al_pairp(al_cdr(ArgVals)) andalso
        al_truthy(begin
            Ft0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
            ((Ft0 =:= nil orelse Ft0 =:= []) orelse
                (Ft0 =:= "fn") orelse
                (xa_gtyp_tp_ref_kind(Ft0) =:= "fn"))
        end)) of
        true ->
            Lo = case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                true -> al_car(lists:reverse(ArgsOrig));
                false -> nil
            end,
            N = (xa_list_len(ArgVals) + case ((is_list(Lo) andalso Lo =/= []) andalso al_truthy(xa_asm_proper_list_p(Lo))) of
    true -> xa_list_len(Lo);
    false -> 1
end),
            xa_gtyp_chk_apply_claims(
                Hn,
                al_cdr(ArgVals),
                case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                    true -> al_cdr(ArgsOrig);
                    false -> nil
                end,
                xa_mac_mk_nils(N, nil),
                Env,
                State,
                Dyn
            );
        false -> Dyn
    end.

%% Join of an explicit user-written `any` (`("ea")`) with the other branch's type: keeps the claiming side when it owes
%% a negative effect obligation (after message 18 and positive-claim checks in `xa-gtyp-join-any-keep`), else stays `("ea")`.
xa_gtyp_join_ea(D1, D2, Subst) ->
    case (al_truthy(xa_gtyp_ea_p(D1)) andalso al_truthy(xa_gtyp_eff_claim_neg_p(D2, Subst))) of
        true -> xa_gtyp_join_any_keep(D2, Subst);
        false -> case (al_truthy(xa_gtyp_ea_p(D2)) andalso al_truthy(xa_gtyp_eff_claim_neg_p(D1, Subst))) of
            true -> xa_gtyp_join_any_keep(D1, Subst);
            false -> ["ea"]
        end
    end.

%% Join of an inferred/eliminated gradual `any` (`nil`, not user-written `("ea")`) with the other branch's type: when
%% the other side owes a negative effect obligation, runs `xa-gtyp-join-any-keep`'s guards and materializes the closed
%% union with opaque `"__unk__"` instead of collapsing to the claiming member; otherwise stays `nil`.
xa_gtyp_join_any_claim(D1, D2, Subst) ->
    case ((D1 =:= nil orelse D1 =:= []) andalso al_truthy(xa_gtyp_eff_claim_neg_p(D2, Subst))) of
        true -> _K = xa_gtyp_join_any_keep(D2, Subst),
        xa_gtyp_mk_or_in(["__unk__", D2], Subst);
        false -> case ((D2 =:= nil orelse D2 =:= []) andalso al_truthy(xa_gtyp_eff_claim_neg_p(D1, Subst))) of
            true -> _K_1 = xa_gtyp_join_any_keep(D1, Subst),
            xa_gtyp_mk_or_in([D1, "__unk__"], Subst);
            false -> nil
        end
    end.

%% The claiming side `d` a join with `any` keeps, once message 18 admits the unknown side flowing into it
%% (`xa-nt-gchk-refined-in`): the joined value may be the unknown one, so `(if c x use2)`, with `use2` taking and
%% returning a `Port`, must not read `x`'s result as a `Port`. A `d` that also makes a positive effect claim or holds
%% bottom (`xa-gtyp-eff-cast-bad-p`, a `(Router !pure)` field beside a `Port`-taking one) is refused: keeping it would
%% cast the unknown side into that claim, and widening it to `any` would drop the obligation.
xa_gtyp_join_any_keep(D, Subst) ->
    _R = xa_nt_gchk_refined_in(nil, D, xa_sb_get_val(" ?st0", Subst), Subst),
    case al_truthy(xa_gtyp_eff_cast_bad_p(D, Subst)) of
        true -> error(("Type error: a value of type any cannot be joined with " ++ (xa_gtyp_fmt_eval(D, Subst, nil) ++ ", which owes an effect obligation and makes an effect claim (give the unknown side a precise type)")));
        false -> D
    end.

%% Result of a fold (`map-fold`, `pfold`) whose unknown side `u` (`("ea")`, `("ja" ...)`, or `nil`) meets concrete `d`:
%% an explicit `("ea")` keeps a negative-obligation `d` (`xa-gtyp-join-any-keep`), while `"ja"` or inferred `nil` closes
%% to an honest union instead of collapsing to `d`; a positive claim or bottom widens to `u`'s kind, else `d`.
xa_gtyp_fold_unk_join(U, D, Subst) ->
    case al_truthy(xa_gtyp_eff_claim_neg_p(D, Subst)) of
        true -> case al_truthy(xa_gtyp_ea_p(U)) of
            true -> xa_gtyp_join_any_keep(D, Subst);
            false -> case al_truthy(xa_gtyp_ja_p(U)) of
                true -> xa_gtyp_mk_or_in([U, D], Subst);
                false -> xa_gtyp_join_any_claim(nil, D, Subst)
            end
        end;
        false -> case al_truthy(xa_gtyp_claim_bot_p([D], Subst)) of
            true -> case al_truthy(xa_gtyp_ea_p(U)) of
                true -> ["ea"];
                false -> nil
            end;
            false -> D
        end
    end.

%% Refuses calling (`funcall`, `apply`, `spawn` or a direct call, named `hn`) the `functionp`-refined type parameter
%% `ft` once a generic re-check marks it as owing a negative effect obligation: its instance takes a refined newtype or
%% trusts a pure callback, while neither the arguments nor the result are typed here. Returns t otherwise.
xa_gtyp_tp_fn_neg_chk(Hn, Ft, State, Subst) ->
    case al_truthy(xa_gtyp_eff_claim_neg_p(Ft, Subst)) of
        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": " ++ (Hn ++ (" cannot call functionp-refined type parameter of type " ++ (xa_gtyp_fmt_eval(Ft, Subst, nil) ++ ", whose instance owes an effect obligation (give the parameter a precise function type)")))))));
        false -> true
    end.

%% Refines a surviving closed-union member under a predicate outcome, matching scalar narrowing: a held `fixnump` makes
%% `int`, `num`, or `"__unk__"` into `i64`; a held `integerp` / `numberp` makes `num` or `"__unk__"` into `int`; a held
%% `f64p` / `stringp` / `symbolp` refines `"__unk__"` (and `f64p` refines `num`) to its scalar type; and a failed `f64p`
%% or `integerp` / `numberp` narrows `num` to the remaining half.
xa_gtyp_or_refine_mem(Bn, M, Truth) ->
    case (al_truthy(Truth) andalso (M =:= "__unk__")) of
        true -> case (Bn =:= "fixnump") of
            true -> "i64";
            false -> case ((Bn =:= "integerp") orelse (Bn =:= "numberp")) of
                true -> "int";
                false -> case (Bn =:= "f64p") of
                    true -> "f64";
                    false -> case (Bn =:= "stringp") of
                        true -> "str";
                        false -> case (Bn =:= "symbolp") of
                            true -> "sym";
                            false -> M
                        end
                    end
                end
            end
        end;
        false -> case (al_truthy(Truth) andalso (Bn =:= "fixnump") andalso ((M =:= "int") orelse (M =:= "num"))) of
            true -> "i64";
            false -> case (not (M =:= "num")) of
                true -> M;
                false -> case (Bn =:= "f64p") of
                    true -> case al_truthy(Truth) of
                        true -> "f64";
                        false -> "int"
                    end;
                    false -> case ((Bn =:= "integerp") orelse (Bn =:= "numberp")) of
                        true -> case al_truthy(Truth) of
                            true -> "int";
                            false -> "f64"
                        end;
                        false -> M
                    end
                end
            end
        end
    end.

%% True when `hn` called with one argument is an unmodified compiler-generated struct or ADT predicate
%% (`xa-gtyp-gen-pred-p`): it only tests its argument's tag, so a value owing a negative effect obligation may
%% reach its `any` parameter without escaping, as `(Box-p u)` does when it narrows a `(or str Box)` union.
xa_gtyp_gen_pred_call_p(Hn, Argc, State) ->
    N = case is_list(Hn) of
        true -> al_len(Hn);
        false -> 0
    end,
    case (Argc =:= 1) of
        true ->
            case (N > 2) of
                true ->
                    case (al_at(Hn, al_wrap((N - 2))) =:= 45) of
                        true ->
                            case ((al_at(Hn, al_wrap((N - 1))) =:= 112) orelse (al_at(Hn, al_wrap((N - 1))) =:= 80)) of
                                true ->
                                    begin
                                        St0 = al_at(State, 3),
                                        Base = al_sub(string:lowercase(Hn), 0, al_wrap((N - 2))),
                                        case (al_truthy(xa_sb_has_p(("struct:" ++ Base), St0)) orelse
                                            al_truthy(xa_sb_has_p(("data:" ++ Base), St0))) of
                                            true ->
                                                xa_gtyp_gen_pred_p(Hn, Base, al_at(State, 1), St0);
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Checks call arguments passed to an all-`any` signature: every actual must owe no negative effect obligation (`xa-gtyp-eff-claim-neg-p`), matching `xa-gtyp-chk-arg-pairs` on expected `nil` slots, and no function taking a refined newtype may meet the `any` parameter (message 18, `xa-nt-gchk-refined-unk`); a generated struct or ADT predicate is exempt (`xa-gtyp-gen-pred-call-p`).
xa_gtyp_chk_any_args(Hn, Args, State, Dyn) ->
    case al_truthy(xa_gtyp_gen_pred_call_p(Hn, xa_list_len(Args), State)) of
        true -> Dyn;
        false ->
            _Nt = xa_nt_gchk_refined_unk(Args, State, Dyn),
            xa_gtyp_chk_any_args_loop(Hn, Args, State, Dyn)
    end.

%% Worker of `xa-gtyp-chk-any-args` raising the direct call's type error on the first obligated actual.
xa_gtyp_chk_any_args_loop(Hn, Args, State, Dyn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Dyn;
        false ->
            Ta = al_car(Args),
            case al_truthy(xa_gtyp_eff_claim_neg_p(Ta, al_car(Dyn))) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected any, got " ++ xa_gtyp_fmt_eval(Ta, al_car(Dyn), nil)))))));
                false -> xa_gtyp_chk_any_args_loop(Hn, al_cdr(Args), State, Dyn)
            end
    end.

%% True when `tp` is an explicit user-written gradual `any` term `("ea")`.
xa_gtyp_ea_p(Tp) ->
    ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "ea")).

%% True when `tp` is a join-synthesized gradual `any` term `("ja" ms)` carrying concrete source members (or `'over`).
xa_gtyp_ja_p(Tp) ->
    ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "ja")).

%% Records `"nil"` in a join-synthesized `any` accumulator without charging the non-nil member budget.
% local
xa_gtyp_ja_add_nil(Acc) ->
    case ((Acc =:= ea) orelse (Acc =:= any) orelse (Acc =:= over)) of
        true -> Acc;
        false -> case al_truthy(xa_air_h2l_bce_mem_p("nil", al_car(Acc))) of
            true -> Acc;
            false -> al_cons(al_cons("nil", al_car(Acc)), al_cdr(Acc))
        end
    end.

%% Adds one member to a join-synthesized `any` accumulator `(rev-members . non-nil-count)` capped at `xa-gtyp-or-lim`;
%% explicit `("ea")` promotes to `'ea`, inferred `nil` poisons to `'any`, and exceeding the budget marks `'over`.
xa_gtyp_ja_add(M, Acc) ->
    case (Acc =:= ea) of
        true -> ea;
        false -> case al_truthy(xa_gtyp_ea_p(M)) of
            true -> ea;
            false -> case (Acc =:= any) of
                true -> any;
                false -> case (M =:= nil orelse M =:= []) of
                    true -> any;
                    false -> case (Acc =:= over) of
                        true -> over;
                        false -> case (M =:= "__err__") of
                            true -> Acc;
                            false -> case al_truthy(xa_gtyp_ja_p(M)) of
                                true -> case (al_nth(1, M) =:= over) of
                                    true -> over;
                                    false -> xa_gtyp_ja_add_list(al_nth(1, M), Acc)
                                end;
                                false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "?")) of
                                    true -> xa_gtyp_ja_add(al_nth(1, M), xa_gtyp_ja_add_nil(Acc));
                                    false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "or")) of
                                        true -> xa_gtyp_ja_add_list(al_nth(1, M), Acc);
                                        false -> case al_truthy(xa_air_h2l_bce_mem_p(M, al_car(Acc))) of
                                            true -> Acc;
                                            false -> case (M =:= "nil") of
                                                true -> al_cons(al_cons("nil", al_car(Acc)), al_cdr(Acc));
                                                false -> case (al_cdr(Acc) >= xa_gtyp_or_lim()) of
                                                    true -> over;
                                                    false -> al_cons(al_cons(M, al_car(Acc)), (al_cdr(Acc) + 1))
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

%% Folds a member list into a join-synthesized `any` accumulator.
xa_gtyp_ja_add_list(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xa_gtyp_ja_add_list(al_cdr(Ms), xa_gtyp_ja_add(al_car(Ms), Acc))
    end.

%% Builds a join-synthesized gradual `any` term `("ja" ms)` (or `("ja" 'over)` past the union or deep-size budget,
%% `("ea")` when poisoned by explicit `any`, or `nil` when poisoned by inferred `nil` or empty).
xa_gtyp_mk_ja(Ms) ->
    Acc = xa_gtyp_ja_add_list(Ms, al_cons(nil, 0)),
    case (Acc =:= ea) of
        true -> ["ea"];
        false -> case (Acc =:= any) of
            true -> nil;
            false -> case (Acc =:= over) of
                true -> ["ja", over];
                false -> case al_null(al_car(Acc)) of
                    true -> nil;
                    false -> Rs = lists:reverse(al_car(Acc)),
                    case (xa_gtyp_sexp_n([Rs], 0, xa_gtyp_ja_deep_lim()) > xa_gtyp_ja_deep_lim()) of
                        true -> ["ja", over];
                        false -> ["ja", Rs]
                    end
                end
            end
        end
    end.

%% Deep-size cap (cons cells, nested join provenance included) of the member list one `("ja" ms)` may carry; a larger
%% list collapses to the fail-closed `("ja" 'over)`, so `"ja"` (one node in the size budget) never hides growth.
xa_gtyp_ja_deep_lim() ->
    256.

%% Counts the cons cells of the trees on worklist `stk`, stopping once the count passes `lim`.
xa_gtyp_sexp_n(Stk, N, Lim) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> N;
        false -> case (N > Lim) of
            true -> N;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_gtyp_sexp_n([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], (N + 1), Lim);
                false -> xa_gtyp_sexp_n(al_cdr(Stk), N, Lim)
            end
        end
    end.

%% Drops `"nil"` entries from a member list tail-recursively.
xa_gtyp_drop_nil_loop(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ms) =:= "nil") of
            true -> xa_gtyp_drop_nil_loop(al_cdr(Ms), Acc);
            false -> xa_gtyp_drop_nil_loop(al_cdr(Ms), al_cons(al_car(Ms), Acc))
        end
    end.

%% Removes `"nil"` from a join-synthesized `("ja" ms)` term for truthy short-circuit positions (`or` non-last operands
%% and non-default test-only `cond` clauses), collapsing a lone survivor to itself and an all-`nil` set to `"__err__"`.
xa_gtyp_ja_strip_nil(Tp) ->
    case (not al_truthy(xa_gtyp_ja_p(Tp))) of
        true -> Tp;
        false ->
            Ms = al_nth(1, Tp),
            case (Ms =:= over) of
                true -> Tp;
                false ->
                    Rs = xa_gtyp_drop_nil_loop(Ms, nil),
                    case (Rs =:= nil orelse Rs =:= []) of
                        true -> "__err__";
                        false -> case al_null(al_cdr(Rs)) of
                            true -> al_car(Rs);
                            false -> ["ja", Rs]
                        end
                    end
            end
    end.

%% Joins two dereferenced branch/slot types when at least one is join-synthesized `("ja" ...)` and neither is explicit
%% `any` (`("ea")`) or inferred `nil`: materializes the honest closed union when the other side owes a negative effect
%% obligation, otherwise extends the join-synthesized provenance.
xa_gtyp_join_ja(D1, D2, Subst) ->
    case (al_truthy(xa_gtyp_ja_p(D1)) andalso al_truthy(xa_gtyp_ja_p(D2))) of
        true -> xa_gtyp_mk_ja([D1, D2]);
        false -> case (al_truthy(xa_gtyp_eff_claim_neg_p(D1, Subst)) orelse
            al_truthy(xa_gtyp_eff_claim_neg_p(D2, Subst))) of
            true -> xa_gtyp_mk_or_in([D1, D2], Subst);
            false -> xa_gtyp_mk_ja([D1, D2])
        end
    end.

%% Narrows a join-synthesized `("ja" ms)` local through 1-arg builtin predicate `bn`: container/callable/`pidp` tests
%% filter `ms` member by member (keeping `"ja"` provenance instead of widening to bare `"pair"`/`"vec"`/`"fn"`, and
%% leaving `'over` un-widened), while scalar tests narrow like `nil`.
xa_gtyp_narrow_ja_pred(Bn, Inner, Isopt, Truth, St0) ->
    case al_truthy(xa_str_in(Bn, "pairp", "vecp", "__xa_plain_vec_p", "mapp", "pvecp", "functionp", "futurep", "pidp")) of
        true ->
            Ms = al_nth(1, Inner),
            case al_null((is_list(Ms) andalso Ms =/= [])) of
                true -> nil;
                false -> case al_truthy(Truth) of
                    true -> Sel = xa_gtyp_or_filter_may(Bn, Ms, St0, nil),
                    case (Sel =:= nil orelse Sel =:= []) of
                        true -> nil;
                        false -> [true | ["ja", Sel]]
                    end;
                    false -> Sel_1 = xa_gtyp_or_filter_keep(Bn, Ms, St0, nil),
                    case (Sel_1 =:= Ms) of
                        true -> nil;
                        false -> case ((Sel_1 =:= nil orelse Sel_1 =:= []) andalso (Isopt =:= nil orelse Isopt =:= [])) of
                            true -> nil;
                            false -> [true | [
    "ja",
    case al_truthy(Isopt) of
        true -> al_cons("nil", Sel_1);
        false -> Sel_1
    end
]]
                        end
                    end
                end
            end;
        false -> xa_gtyp_narrow_pred_type(Bn, nil, Truth, St0)
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

