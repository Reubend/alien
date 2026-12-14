% [Alien pure view (erlang) | 193 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_a64_csp_origin/3, xav_a64_sa_alloc_clo_arity/4, xav_a64_sa_ind_call_arity/3, xav_a64_sa_cstin_for/3, xav_a64_sa_ataken_put/3, xav_a64_sa_find_k48/4, xav_a64_sa_t5_pred_kind/1, xav_a64_t5_pred_arg_reg/4, xav_a64_load_reads_hi_p/2, xav_a64_word_merge/5, xav_a64_elig_merge/2, xav_a64_word_mark_loop/10, xav_a64_fp_store_op_p/1, xav_a64_step_words/5, xav_a64_sa_acc_ret/11, xav_a64_sa_resolve_tgt/7, xav_a64_del_disc_consts/1, xav_a64_merge_disc_consts/7, xav_a64_inval_disc_consts/5, xav_a64_st_drop_sa_mask/3, xav_a64_sa_disc_fwd/6, xav_a64_sa_disc_clear/5, xav_a64_st_drop_slot_from_ld/5, xav_a64_consts_slot_inval/3, xav_a64_step_consts_extra/7, xav_a64_sa_ins_blk/2, xav_a64_tcm_nt5_p/2, xav_a64_tcm_set_nt5/3, xav_a64_tcm_join/2, xav_a64_sa_movk_spoff/3, xav_a64_sa_csel_tcm/11, xav_a64_sa_alu1_tcm/7, xav_a64_sa_alu1_spoff/6, xav_a64_step_us/3, xav_a64_sa_ldp_spoff/4, xav_a64_sa_ld_spoff/8, xav_a64_sa_ldp_tcm/7, xav_a64_sa_find_x1_spill/3, xav_a64_sa_call_effect/11, xav_a64_spoff_del/2, xav_a64_spoff_inval_slot/4, xav_a64_spoff_del_mask/2, xav_a64_spoff_join/2, xav_a64_sa_tsink_mask/1, xav_a64_sa_generic_spoff/10, xav_a64_sa_eq_small_clear/5, xav_a64_sa_in_nt5_p/8, xav_a64_sa_merge_x1d/5, xav_a64_st_drop_hi/2, xav_a64_tag_test_info/3, xav_a64_step_sa_ldp/7]).

%% Key of AIR position `(bid, idx)`.
% local
% -spec xav_a64_csp_pk(integer(), integer()) -> integer().
xav_a64_csp_pk(Bid, Idx) ->
    al_wrap((al_wrap((al_wrap((Bid + 1)) * 65536)) + al_wrap((Idx + 1)))).

%% True when `call.clo` instruction `pi` (val-ty `vt`) takes the two-path lowering of xa-be-a64-emit-call-clo-ex: at
%% most 8 arguments after the closure, at most one destination and only GPR arguments.
% local
% -spec xav_a64_csp_clo_two_p(list(), map()) -> boolean().
xav_a64_csp_clo_two_p(Pi, Vt) ->
    Args = case al_pairp(al_nth(2, Pi)) of
        true -> al_cdr(al_nth(2, Pi));
        false -> nil
    end,
    case (xav_list_len(Args) =< 8) of
        true ->
            case (xav_list_len(al_nth(0, Pi)) =< 1) of
                true ->
                    xav_list_fold(
                        fun(Ok, A) -> case al_truthy(Ok) of
                                true ->
                                    begin
                                        Ty = case is_atom(A) of
                                            true -> al_map_get_or(Vt, al_str(A), "val");
                                            false -> "val"
                                        end,
                                        (not al_truthy(member(Ty, ["f64", "f32", "vec"])))
                                    end;
                                false -> nil
                            end end,
                        true,
                        Args
                    );
                false -> nil
            end;
        false -> nil
    end.

%% Expected hot path of AIR instruction `pi`: "fast" for a two-path `call.clo`, else "main".
% local
% -spec xav_a64_csp_hot_path(any(), map()) -> string().
xav_a64_csp_hot_path(Pi, Vt) ->
    case ((is_list(Pi) andalso Pi =/= []) andalso
        (al_nth(1, Pi) =:= "call.clo") andalso
        al_truthy(xav_a64_csp_clo_two_p(Pi, Vt))) of
        true -> "fast";
        false -> "main"
    end.

%% Total number of AIR positions (instructions and terminators) of `af`.
% local
% -spec xav_a64_csp_npos(list()) -> integer().
xav_a64_csp_npos(Af) ->
    xav_list_fold(
        fun(Acc, B) -> al_wrap((Acc + al_wrap((al_len(al_at(B, 6)) + 1)))) end,
        0,
        al_at(Af, 1)
    ).

%% Walk of A-CSP-0 over the imap entries `es` in order: `(values err S0 hot-map cold-map)`. The ranges are contiguous from
%% the first start to `n` (hot, cold and duplicate ranges may interleave: a pass can place out-of-line code between hot
%% blocks or copy a block's code elsewhere); each AIR position has one hot range on its lowering's hot path, each
%% block's hot ranges come in instruction order from 0 to its terminator as one group among the hot ranges, each cold
%% range has an owner with a hot range (or the prologue, `(-1 -1)`), at most one per owner, on `slow` exactly for a
%% two-path `call.clo`, and any number of duplicate ranges may name a hot position (xav-a64-csp-dup-ent-err; `dg` maps
%% `(bid . K)` to the next position of copy `K`). `cur` is
%% `(bid . next-idx)` of the open hot block, `seen` the finished blocks; the duplicate ranges are kept in the cold map
%% under xav-a64-csp-dup-key.
% local
% -spec xav_a64_csp_imap_walk(list(), list(), integer(), any(), map(), integer(), integer(), map(), map(), integer(), map()) -> {string() | nil, integer(), map(), map()}.
xav_a64_csp_imap_walk(Es, Af, N, Cur, Seen, S0, Pe, Hm, Cm, K, Dg) ->
    case (Es =:= nil orelse Es =:= []) of
        true ->
            case (not (Pe =:= N)) of
                true -> {values, "imap ranges do not reach the end of the function", S0, Hm, Cm};
                false -> case (not (K =:= xav_a64_csp_npos(Af))) of
                    true -> {values, "imap does not hold one hot range per AIR instruction", S0, Hm, Cm};
                    false -> case ((is_list(Cur) andalso Cur =/= []) andalso
                        (not (al_cdr(Cur) =:= al_wrap((al_len(al_at(al_at(al_at(Af, 10), al_car(Cur)), 6)) + 1))))) of
                        true -> {values, ("imap block " ++ al_str(al_car(Cur)) ++ " ends before its terminator"), S0, Hm, Cm};
                        false -> xav_a64_csp_cold_owners_err(Af, Hm, Cm, S0)
                    end
                end
            end;
        false ->
            E = al_car(Es),
            Path = xav_a64_csp_path(al_nth(2, E)),
            Cold = ((Path =:= "slow") orelse (Path =:= "rt-cold")),
            Dup = (Path =:= "dup"),
            Pro = (Path =:= "pro"),
            Err = case (not ((al_nth(3, E) =< al_nth(4, E)) andalso (al_nth(4, E) =< N))) of
                true -> ("imap range out of order: " ++ al_str(E));
                false -> case ((Pe >= 0) andalso (not (al_nth(3, E) =:= Pe))) of
                    true -> ("imap ranges leave a gap or overlap at " ++ al_str(E));
                    false -> case al_truthy(Cold) of
                        true -> xav_a64_csp_cold_ent_err(Af, E, Cm);
                        false -> case al_truthy(Dup) of
                            true -> xav_a64_csp_dup_ent_err(Af, E, Dg);
                            false -> case al_truthy(Pro) of
                                true -> case ((al_nth(0, E) =:= -1) andalso (al_nth(1, E) =:= -1) andalso (al_nth(3, E) < al_nth(4, E))) of
                                    true -> nil;
                                    false -> ("malformed imap prologue range: " ++ al_str(E))
                                end;
                                false -> xav_a64_csp_hot_ent_err(Af, E, Cur, Seen)
                            end
                        end
                    end
                end
            end,
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> {values, Err, S0, Hm, Cm};
                false -> case al_truthy(Pro) of
                    true -> xav_a64_csp_imap_walk(
                        al_cdr(Es),
                        Af,
                        N,
                        Cur,
                        Seen,
                        case (S0 < 0) of
                            true -> al_nth(3, E);
                            false -> S0
                        end,
                        al_nth(4, E),
                        Hm,
                        al_put(Cm, al_wrap((-1099511627776 - al_nth(3, E))), [al_nth(3, E), al_nth(4, E)]),
                        K,
                        Dg
                    );
                    false -> case al_truthy(Cold) of
                        true -> xav_a64_csp_imap_walk(
                            al_cdr(Es),
                            Af,
                            N,
                            Cur,
                            Seen,
                            case (S0 < 0) of
                                true -> al_nth(3, E);
                                false -> S0
                            end,
                            al_nth(4, E),
                            Hm,
                            begin
                                Ck = case ((al_nth(0, E) =:= -1) andalso (al_nth(1, E) =:= -1)) of
                                    true -> al_wrap((-2199023255552 - al_nth(3, E)));
                                    false -> xav_a64_csp_pk(al_nth(0, E), al_nth(1, E))
                                end,
                                al_put(Cm, Ck, [al_nth(3, E), al_nth(4, E), al_nth(2, E)])
                            end,
                            K,
                            Dg
                        );
                        false -> case al_truthy(Dup) of
                            true -> xav_a64_csp_imap_walk(
                                al_cdr(Es),
                                Af,
                                N,
                                Cur,
                                Seen,
                                case (S0 < 0) of
                                    true -> al_nth(3, E);
                                    false -> S0
                                end,
                                al_nth(4, E),
                                Hm,
                                begin
                                    Dk = xav_a64_csp_dup_key(al_nth(0, E), al_nth(1, E)),
                                    al_put(Cm, Dk, al_cons([al_nth(3, E), al_nth(4, E), al_nth(1, al_nth(2, E))], al_map_get_or(Cm, Dk, nil)))
                                end,
                                K,
                                al_put(Dg, al_cons(al_nth(0, E), al_nth(1, al_nth(2, E))), al_wrap((al_nth(1, E) + 1)))
                            );
                            false -> Newb = ((Cur =:= nil orelse Cur =:= []) orelse (not (al_car(Cur) =:= al_nth(0, E)))),
                            xav_a64_csp_imap_walk(
                                al_cdr(Es),
                                Af,
                                N,
                                al_cons(al_nth(0, E), al_wrap((al_nth(1, E) + 1))),
                                case (al_truthy(Newb) andalso (is_list(Cur) andalso Cur =/= [])) of
                                    true -> al_put(Seen, al_car(Cur), true);
                                    false -> Seen
                                end,
                                case (S0 < 0) of
                                    true -> al_nth(3, E);
                                    false -> S0
                                end,
                                al_nth(4, E),
                                al_put(Hm, xav_a64_csp_pk(al_nth(0, E), al_nth(1, E)), [al_nth(3, E), al_nth(4, E), al_nth(2, E)]),
                                Cm,
                                al_wrap((K + 1)),
                                Dg
                            )
                        end
                    end
                end
            end
    end.

%% Cold-map key of the duplicate ranges `((s e K) ...)` of AIR position `(bid, idx)` (negative: no cold range key).
% local
% -spec xav_a64_csp_dup_key(integer(), integer()) -> integer().
xav_a64_csp_dup_key(Bid, Idx) ->
    al_wrap((-1 - xav_a64_csp_pk(Bid, Idx))).

%% Diagnostic for the duplicate imap entry `e` = `(bid idx (dup K) s e)`, or nil: an AIR position on the lowering's
%% `main` hot path (no two-path `call.clo`). A duplicate carries no call (xav-a64-csp-dup-call-err) and no def anchor
%% (its owner path `dup` matches none), so its code only moves and computes words; the edges leaving it rename like its
%% position's (xav-a64-csp-edge-ren).
% local
% -spec xav_a64_csp_dup_ent_err(list(), list(), map()) -> string() | nil.
xav_a64_csp_dup_ent_err(Af, E, Dg) ->
    Pi = xav_a64_csp_air_ins(Af, al_nth(0, E), al_nth(1, E)),
    case (Pi =:= nil orelse Pi =:= []) of
        true -> ("imap names no AIR instruction: " ++ al_str(E));
        false -> case (not (xav_a64_csp_hot_path(Pi, al_at(Af, 3)) =:= "main")) of
            true -> ("imap duplicate of a two-path instruction: " ++ al_str(E));
            false -> nil
        end
    end.

%% Diagnostic for the hot imap entry `e` under the open block `cur` and the finished blocks `seen`, or nil.
% local
% -spec xav_a64_csp_hot_ent_err(list(), list(), any(), map()) -> string() | nil.
xav_a64_csp_hot_ent_err(Af, E, Cur, Seen) ->
    Bid = al_nth(0, E),
    Idx = al_nth(1, E),
    Pi = xav_a64_csp_air_ins(Af, Bid, Idx),
    Newb = ((Cur =:= nil orelse Cur =:= []) orelse (not (al_car(Cur) =:= Bid))),
    case (Pi =:= nil orelse Pi =:= []) of
        true -> ("imap names no AIR instruction: " ++ al_str(E));
        false -> case (not (xav_a64_csp_path(al_nth(2, E)) =:= xav_a64_csp_hot_path(Pi, al_at(Af, 3)))) of
            true -> ("imap hot path of " ++ al_str(E) ++ " is not the lowering path of " ++ al_nth(1, Pi));
            false -> case (al_truthy(Newb) andalso
                (is_list(Cur) andalso Cur =/= []) andalso
                (not (al_cdr(Cur) =:= al_wrap((al_len(al_at(al_at(al_at(Af, 10), al_car(Cur)), 6)) + 1))))) of
                true -> ("imap block " ++ al_str(al_car(Cur)) ++ " ends before its terminator");
                false -> case (al_truthy(Newb) andalso maps:is_key(Bid, Seen)) of
                    true -> ("imap block " ++ al_str(Bid) ++ " is not contiguous");
                    false -> case (not (Idx =:= case al_truthy(Newb) of
                        true -> 0;
                        false -> al_cdr(Cur)
                    end)) of
                        true -> ("imap ranges of block " ++ al_str(Bid) ++ " are not in AIR order at " ++ al_str(E));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Diagnostic for the cold imap entry `e` (cold ranges so far `cm`), or nil: a non-empty range, at most one per owner, on
%% the `slow` path exactly for a two-path `call.clo`.
% local
% -spec xav_a64_csp_cold_ent_err(list(), list(), map()) -> string() | nil.
xav_a64_csp_cold_ent_err(Af, E, Cm) ->
    Pi = xav_a64_csp_air_ins(Af, al_nth(0, E), al_nth(1, E)),
    Two = case (is_list(Pi) andalso Pi =/= []) of
        true ->
            case (al_nth(1, Pi) =:= "call.clo") of
                true ->
                    xav_a64_csp_clo_two_p(Pi, al_at(Af, 3));
                false -> nil
            end;
        false -> nil
    end,
    case (not (al_nth(3, E) < al_nth(4, E))) of
        true -> ("imap cold range is empty: " ++ al_str(E));
        false -> case ((not ((al_nth(0, E) =:= -1) andalso (al_nth(1, E) =:= -1))) andalso
            maps:is_key(xav_a64_csp_pk(al_nth(0, E), al_nth(1, E)), Cm)) of
            true -> ("imap owner has two cold ranges: " ++ al_str(E));
            false -> case (not ((xav_a64_csp_path(al_nth(2, E)) =:= "slow") =:= Two)) of
                true -> ("imap cold path of " ++ al_str(E) ++ " does not match its lowering");
                false -> nil
            end
        end
    end.

%% Final A-CSP-0 walk result: every cold range's owner has a hot range (or is the prologue).
% local
% -spec xav_a64_csp_cold_owners_err(list(), map(), map(), integer()) -> {string() | nil, integer(), map(), map()}.
xav_a64_csp_cold_owners_err(Af, Hm, Cm, S0) ->
    Bad = al_map_fold(fun(Acc, Key, R) -> case ((not (Acc =:= nil orelse Acc =:= [])) orelse
        (Key < 0) orelse
        maps:is_key(Key, Hm) orelse
        (Key =:= xav_a64_csp_pk(-1, -1))) of
        true -> Acc;
        false -> ("imap cold range has no owner: " ++ al_str(R))
    end end, nil, Cm),
    {values, Bad, S0, Hm, Cm}.

%% Map `label -> defining index` of `v`.
% local
% -spec xav_a64_csp_lbl_map(list(), integer(), integer(), map()) -> map().
xav_a64_csp_lbl_map(V, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> case (al_car(al_at(V, I)) =:= lbl) of
            true -> xav_a64_csp_lbl_map(V, al_wrap((I + 1)), N, al_put(M, xav_i1(al_at(V, I)), I));
            false -> xav_a64_csp_lbl_map(V, al_wrap((I + 1)), N, M)
        end
    end.

%% Diagnostic for a cold range `(s e)` of owner hot range `(hs he)`: its first instruction is a label targeted from the
%% owner's hot range and from nowhere outside the two ranges, and it ends in `b` back into the owner's hot range (or a
%% direct AIR successor block of its owner when jump-threading folded a trivial jump), or in a noreturn trap (`brk #0`),
%% or (`falls-p`) falls through into a duplicate of code after its owner.
%% True when v[j, e) contains only straight-line non-branching non-label ops (and calls only to noreturn traps).
% local
% -spec xav_a64_csp_pure_trap_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_pure_trap_p(V, J, E) ->
    case (J >= E) of
        true -> true;
        false -> Ins = al_at(V, J),
        case ((al_car(Ins) =:= lbl) orelse
            (al_car(Ins) =:= ret) orelse
            (al_car(Ins) =:= br) orelse
            (al_car(Ins) =:= blr) orelse
            al_truthy(xav_a64_csp_br_p(Ins))) of
            true -> nil;
            false -> case ((al_car(Ins) =:= bl) andalso (not al_truthy(xav_a64_trap_lbl_p(xav_i1(Ins))))) of
                true -> nil;
                false -> xav_a64_csp_pure_trap_p(V, al_wrap((J + 1)), E)
            end
        end
    end.

% local
% -spec xav_a64_csp_cold_shape_err(list(), list(), integer(), integer(), integer(), integer(), map(), boolean(), integer(), map()) -> string() | nil.
xav_a64_csp_cold_shape_err(Af, V, S, E, Hs, He, Lm, FallsP, Ok, Hm) ->
    L0 = al_at(V, S),
    Lbl = case (al_car(L0) =:= lbl) of
        true -> xav_i1(L0);
        false -> nil
    end,
    Last = al_at(V, al_wrap((E - 1))),
    Tgt = xav_a64_csp_br_tgt(Last),
    Ti = case (Tgt =:= nil orelse Tgt =:= []) of
        true -> -1;
        false -> al_map_get_or(Lm, Tgt, -1)
    end,
    Refs = xav_a64_csp_lbl_refs(V, 0, al_len(V), Lbl, nil),
    case (Lbl =:= nil orelse Lbl =:= []) of
        true -> ("@" ++ al_str(S) ++ ": cold range does not begin with a label");
        false -> case (not al_truthy(xav_list_fold(
            fun(Acc, J) -> case Acc of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((J >= Hs) andalso (J < He))
                end end,
            nil,
            Refs
        ))) of
            true -> ("@" ++ al_str(S) ++ ": cold range is not entered from its owner's hot range");
            false -> case ((not ((al_car(Last) =:= brk) andalso
                    (al_wrap((E - S)) =< 7) andalso
                    al_truthy(xav_a64_csp_pure_trap_p(V, al_wrap((S + 1)), al_wrap((E - 1)))))) andalso
                (not al_truthy(xav_list_fold(
                    fun(Ok2, J_1) -> case al_truthy(Ok2) of
                            true ->
                                (((J_1 >= Hs) andalso (J_1 < He)) orelse ((J_1 >= S) andalso (J_1 < E)));
                            false -> nil
                        end end,
                    true,
                    Refs
                )))) of
                true -> ("@" ++ al_str(S) ++ ": cold range is entered from outside its owner");
                false -> case (al_car(Last) =:= brk) of
                    true -> nil;
                    false -> case (al_truthy(member(al_car(Last), [b, 'b-far'])) andalso (Ti >= Hs) andalso (Ti < He)) of
                        true -> nil;
                        false -> case (al_truthy(member(al_car(Last), [b, 'b-far'])) andalso
                            (Ti >= 0) andalso
                            al_truthy(xav_a64_csp_cold_rejoin_succ_p(Af, V, Hm, Ti, Ok))) of
                            true -> nil;
                            false -> case (al_truthy(FallsP) andalso (not al_truthy(xav_a64_csp_br_p(Last)))) of
                                true -> nil;
                                false -> ("@" ++ al_str(al_wrap((E - 1))) ++ ": cold range neither rejoins its owner's hot range nor ends in a noreturn trap")
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when branch target index `ti` is at the start (ignoring leading labels) of a direct AIR successor block of the
%% owner block encoded in `ok`.
% local
% -spec xav_a64_csp_cold_rejoin_succ_p(list(), list(), map(), integer(), integer()) -> boolean().
xav_a64_csp_cold_rejoin_succ_p(Af, V, Hm, Ti, Ok) ->
    Ob = al_wrap(((Ok bsr 16) - 1)),
    case ((Ob < 0) orelse (Ob >= al_at(Af, 6))) of
        true -> nil;
        false ->
            xav_list_fold(
                fun(Hit, E) -> case al_truthy(Hit) of
                        true -> true;
                        false ->
                            H = al_map_get_or(Hm, xav_a64_csp_pk(al_car(E), 0), nil),
                            case (is_list(H) andalso H =/= []) of
                                true ->
                                    case (Ti >= al_nth(0, H)) of
                                        true ->
                                            case (Ti =< al_nth(1, H)) of true -> xav_a64_csp_nocode_p(V, al_nth(0, H), Ti); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end end,
                nil,
                al_at(al_at(Af, 7), Ob)
            )
    end.

%% Diagnostic for a prologue-owned cold range v[s, e) (stack-guard, fuel and shrink-wrap stub code), or nil: it holds
%% no call other than a noreturn trap.
% local
% -spec xav_a64_csp_stub_err(list(), integer(), integer()) -> string() | nil.
xav_a64_csp_stub_err(V, S, E) ->
    case (S >= E) of
        true -> nil;
        false -> case (al_truthy(member(al_car(al_at(V, S)), [bl, blr])) andalso
            (not (al_truthy(xav_a64_csp_noreturn_p(xav_i1(al_at(V, S)))) andalso
                (al_wrap((S + 1)) < E) andalso
                (al_car(al_at(V, al_wrap((S + 1)))) =:= brk)))) of
            true -> ("@" ++ al_str(S) ++ ": call in a prologue-owned cold range");
            false -> xav_a64_csp_stub_err(V, al_wrap((S + 1)), E)
        end
    end.

%% Indices of the branches of v[i, n) targeting `lbl`, on `acc`.
% local
% -spec xav_a64_csp_lbl_refs(list(), integer(), integer(), any(), list()) -> list().
xav_a64_csp_lbl_refs(V, I, N, Lbl, Acc) ->
    case ((I >= N) orelse (Lbl =:= nil orelse Lbl =:= [])) of
        true -> Acc;
        false -> case (xav_a64_csp_br_tgt(al_at(V, I)) =:= Lbl) of
            true -> xav_a64_csp_lbl_refs(V, al_wrap((I + 1)), N, Lbl, al_cons(I, Acc));
            false -> xav_a64_csp_lbl_refs(V, al_wrap((I + 1)), N, Lbl, Acc)
        end
    end.

%% Owner vector of `n` instructions: `(vec bid idx path cold-p)` for every index of a hot, cold or duplicate range, nil in
%% the prologue region and a `(pro)` range.
% local
% -spec xav_a64_csp_owners(list(), integer()) -> list().
xav_a64_csp_owners(Es, N) ->
    xav_a64_csp_range_vec(
        lists:reverse(xav_list_fold(
            fun(A, E) -> al_cons([
                al_nth(3, E),
                al_nth(4, E),
                case (xav_a64_csp_path(al_nth(2, E)) =:= "pro") of
                    true -> nil;
                    false ->
                        al_vec([
                            al_nth(0, E),
                            al_nth(1, E),
                            xav_a64_csp_path(al_nth(2, E)),
                            member(xav_a64_csp_path(al_nth(2, E)), ["slow", "rt-cold"])
                        ])
                end
            ], A) end,
            nil,
            Es
        )),
        N
    ).

%% `k` nils on `acc`.
% local
% -spec xav_a64_csp_nils(integer(), list()) -> list().
xav_a64_csp_nils(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xav_a64_csp_nils(al_wrap((K - 1)), al_cons(nil, Acc))
    end.

%% Vector of `n` entries holding `o` at every index of each `(s e o)` of the ascending disjoint ranges `rs`, nil
%% elsewhere (built as one list, linear in `n`).
% local
% -spec xav_a64_csp_range_vec(list(), integer()) -> list().
xav_a64_csp_range_vec(Rs, N) ->
    al_apply(vec, xav_a64_csp_range_list(lists:reverse(Rs), N, nil)).

%% Entries [0, p) of xav-a64-csp-range-vec for the descending ranges `rs`, onto `acc`.
% local
% -spec xav_a64_csp_range_list(list(), integer(), list()) -> list().
xav_a64_csp_range_list(Rs, P, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> xav_a64_csp_reps(al_wrap((P - 0)), nil, Acc);
        false ->
            R = al_car(Rs),
            S = al_nth(0, R),
            E = case (al_nth(1, R) < P) of
                true -> al_nth(1, R);
                false -> P
            end,
            xav_a64_csp_range_list(
                al_cdr(Rs),
                case (S < P) of
                    true -> S;
                    false -> P
                end,
                xav_a64_csp_reps(
                    al_wrap((E - case (S < E) of
                        true -> S;
                        false -> E
                    end)),
                    al_nth(2, R),
                    xav_a64_csp_reps(al_wrap((P - E)), nil, Acc)
                )
            )
    end.

%% `k` copies of `x` on `acc`.
% local
% -spec xav_a64_csp_reps(integer(), any(), list()) -> list().
xav_a64_csp_reps(K, X, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xav_a64_csp_reps(al_wrap((K - 1)), X, al_cons(X, Acc))
    end.

%% A-CSP-0 imap check of entry ranges `es` against `af`: `(values err bind)` with
%% `bind = (vec owners hot-map cold-map S0 H)` (S0 the body start, H the hot end).
% local
% -spec xav_a64_csp_imap_check(list(), list(), list()) -> {string() | nil, any()}.
xav_a64_csp_imap_check(Es, Af, V) ->
    N = al_len(V),
    {values, E1, S0, Hm, Cm0} = xav_a64_csp_imap_walk(Es, Af, N, nil, #{}, -1, -1, #{}, #{}, 0, #{}),
    case (not (E1 =:= nil orelse E1 =:= [])) of
        true -> {values, E1, nil};
        false ->
            Cm = al_map_fold(fun(M, K, R) -> case ((K < 0) andalso (K > -2199023255552)) of
        true -> M;
        false -> al_put(M, K, R)
    end end, #{}, Cm0),
            Dm = al_map_fold(fun(M_1, K_1, R_1) -> case ((K_1 < 0) andalso (K_1 > -1099511627776)) of
        true -> al_put(M_1, al_wrap((-1 - K_1)), R_1);
        false -> M_1
    end end, #{}, Cm0),
            Pm = xav_a64_csp_pro_map(V, 0, N, nil, -1, -1),
            E5 = al_map_fold(fun(Acc, K_2, R_2) -> case ((not (Acc =:= nil orelse Acc =:= [])) orelse
        (K_2 > -1099511627776) orelse
        (K_2 =< -2199023255552)) of
        true -> Acc;
        false -> xav_a64_csp_pro_rng_err(V, Pm, al_nth(0, R_2), al_nth(1, R_2))
    end end, nil, Cm0),
            Ds = al_map_fold(fun(M_2, K_3, Rs) -> xav_list_fold(fun(M2, R_3) -> al_put(M2, al_nth(0, R_3), K_3) end, M_2, Rs) end, #{}, Dm),
            Lm = xav_a64_csp_lbl_map(V, 0, N, #{}),
            E3 = al_map_fold(fun(Acc_1, K_4, R_4) -> case (not (Acc_1 =:= nil orelse Acc_1 =:= [])) of
        true -> Acc_1;
        false -> case ((K_4 =< -2199023255552) orelse (K_4 =:= xav_a64_csp_pk(-1, -1))) of
            true -> xav_a64_csp_stub_err(V, al_nth(0, R_4), al_nth(1, R_4));
            false -> Hr = al_map_get_or(Hm, K_4, [0, S0, "main"]),
            xav_a64_csp_cold_shape_err(
                Af,
                V,
                al_nth(0, R_4),
                al_nth(1, R_4),
                al_nth(0, Hr),
                al_nth(1, Hr),
                Lm,
                xav_a64_csp_dup_falls_p(Af, Ds, al_nth(1, R_4), K_4),
                K_4,
                Hm
            )
        end
    end end, nil, Cm),
            E4 = al_map_fold(fun(Acc_2, K_5, Rs_1) -> case (Acc_2 =:= nil orelse Acc_2 =:= []) of
        true ->
            xav_list_fold(
                fun(A, R_5) -> case (not (A =:= nil orelse A =:= [])) of
                        true -> A;
                        false -> case al_truthy(xav_a64_csp_dup_call_err(V, al_nth(0, R_5), al_nth(1, R_5))) of
                            true -> xav_a64_csp_dup_call_err(V, al_nth(0, R_5), al_nth(1, R_5));
                            false -> xav_a64_csp_dup_shape_err(V, al_nth(0, R_5), al_nth(1, R_5), al_map_get_or(Hm, K_5, nil))
                        end
                    end end,
                nil,
                Rs_1
            );
        false -> Acc_2
    end end, nil, Dm),
            case (not (E5 =:= nil orelse E5 =:= [])) of
                true -> {values, E5, nil};
                false -> case (not (E3 =:= nil orelse E3 =:= [])) of
                    true -> {values, E3, nil};
                    false -> case (not (E4 =:= nil orelse E4 =:= [])) of
                        true -> {values, E4, nil};
                        false -> case al_truthy(al_map_fold(fun(Acc_3, K_6, R_6) -> case Acc_3 of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    ((xav_a64_csp_path(al_nth(2, R_6)) =:= "fast") andalso (not maps:is_key(K_6, Cm)))
                            end end, nil, Hm)) of
                            true -> {values, "imap: a two-path call.clo has no slow cold range", nil};
                            false -> {values, nil, al_vec([xav_a64_csp_owners(Es, N), Hm, Cm, S0, N, Dm])}
                        end
                    end
                end
            end
    end.

%% Diagnostic for a `(pro)` range v[s, e), or nil: code of no AIR owner (the frame push of a shrink-wrapped path into
%% the body, glue a pass placed in a shrink-wrapped prefix) holding no call. It binds no def anchor and renames on no
%% edge (its values are fresh words), while every token rule (stores, clobbers, frame words) still checks it.
% local
% -spec xav_a64_csp_pro_rng_err(list(), list(), integer(), integer()) -> string() | nil.
xav_a64_csp_pro_rng_err(V, Pm, S, E) ->
    case al_truthy(xav_a64_csp_pro_rng_ok_p(V, S, E)) of
        true -> nil;
        false -> ("@" ++ al_str(S) ++ ": imap prologue range holds a call")
    end.

%% True when v[j, e) holds no call.
% local
% -spec xav_a64_csp_pro_rng_ok_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_pro_rng_ok_p(V, J, E) ->
    case (J >= E) of
        true -> true;
        false -> case al_truthy(member(al_car(al_at(V, J)), [bl, blr])) of
            true -> nil;
            false -> xav_a64_csp_pro_rng_ok_p(V, al_wrap((J + 1)), E)
        end
    end.

%% True when index `e` (the end of a cold range of owner key `ok`) starts a duplicate range (`ds`: start -> position key)
%% of a later position of the owner's block or of a direct AIR successor block of the owner's block.
% local
% -spec xav_a64_csp_dup_falls_p(list(), map(), integer(), integer()) -> boolean().
xav_a64_csp_dup_falls_p(Af, Ds, E, Ok) ->
    Dk = al_map_get_or(Ds, E, -1),
    case (Dk < 0) of
        true -> nil;
        false ->
            Ob = al_wrap(((Ok bsr 16) - 1)),
            Db = al_wrap(((Dk bsr 16) - 1)),
            (((Db =:= Ob) andalso ((Dk band 65535) > (Ok band 65535))) orelse
                ((Ob >= 0) andalso
                    (Ob < al_at(Af, 6)) andalso
                    al_pairp(xav_a64_csp_alist(Db, al_at(al_at(Af, 7), Ob)))))
    end.

%% Diagnostic for the duplicate range v[s, e) of a position with hot range `h` = `(hs he path)`, or nil: its
%% instructions but labels, branches and register moves have, in order, the opcodes of the first ones of the hot range
%% (a copy of the start of the position's code: registers may be renamed and moved, branches retargeted, inverted or
%% added), and a duplicate holding a branch copies some computation (its edges are its position's).
% local
% -spec xav_a64_csp_dup_shape_err(list(), integer(), integer(), any()) -> string() | nil.
xav_a64_csp_dup_shape_err(V, S, E, H) ->
    D = lists:reverse(xav_a64_csp_ops_of(V, S, E, nil)),
    M = case (is_list(H) andalso H =/= []) of
        true -> lists:reverse(xav_a64_csp_ops_of(V, al_nth(0, H), al_nth(1, H), nil));
        false -> nil
    end,
    case ((is_list(H) andalso H =/= []) andalso
        al_truthy(xav_a64_csp_prefix_p(D, M)) andalso
        ((is_list(D) andalso D =/= []) orelse (not al_truthy(xav_a64_csp_has_br_p(V, S, E))))) of
        true -> nil;
        false -> ("@" ++ al_str(S) ++ ": duplicate range is no copy of its instruction's hot range")
    end.

%% True when list `a` is a prefix of list `b` (`equal` elements).
% local
% -spec xav_a64_csp_prefix_p(list(), list()) -> boolean().
xav_a64_csp_prefix_p(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> true;
        false -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> case (al_car(A) =:= al_car(B)) of
                true -> xav_a64_csp_prefix_p(al_cdr(A), al_cdr(B));
                false -> nil
            end
        end
    end.

%% True when v[s, e) holds a branch.
% local
% -spec xav_a64_csp_has_br_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_has_br_p(V, S, E) ->
    case (S >= E) of
        true -> nil;
        false -> case al_truthy(xav_a64_csp_br_p(al_at(V, S))) of
            true -> true;
            false -> xav_a64_csp_has_br_p(V, al_wrap((S + 1)), E)
        end
    end.

%% Opcodes of v[s, e) but labels, branches and register moves, in order (reversed on `acc`).
% local
% -spec xav_a64_csp_ops_of(list(), integer(), integer(), list()) -> list().
xav_a64_csp_ops_of(V, S, E, Acc) ->
    case (S >= E) of
        true -> Acc;
        false -> case (al_truthy(member(al_car(al_at(V, S)), [lbl, 'mov-rr', 'fmov-dd', 'v-mov'])) orelse
            al_truthy(xav_a64_csp_br_p(al_at(V, S)))) of
            true -> xav_a64_csp_ops_of(V, al_wrap((S + 1)), E, Acc);
            false -> xav_a64_csp_ops_of(V, al_wrap((S + 1)), E, al_cons(al_car(al_at(V, S)), Acc))
        end
    end.

%% Diagnostic for a call in the duplicate range v[s, e), or nil (a copy of a call would break the call bijection).
% local
% -spec xav_a64_csp_dup_call_err(list(), integer(), integer()) -> string() | nil.
xav_a64_csp_dup_call_err(V, S, E) ->
    case (S >= E) of
        true -> nil;
        false -> case al_truthy(member(al_car(al_at(V, S)), [bl, blr])) of
            true -> ("@" ++ al_str(S) ++ ": call in a duplicate range");
            false -> xav_a64_csp_dup_call_err(V, al_wrap((S + 1)), E)
        end
    end.

%% Index after the stage-slot scrub that follows `bl rt_b_error` at `k - 1`: `movz x16, #7`, X stores of x16 to frame
%% words (single, pair, or the far-offset `sub x17, x29, #k` address and its store).
% local
% -spec xav_a64_csp_scrub_end(list(), integer(), integer()) -> integer().
xav_a64_csp_scrub_end(V, K, N) ->
    case (K >= N) of
        true -> K;
        false ->
            Ins = al_at(V, K),
            case (Ins =:= [movz, 16, 7, 0]) of
                true -> xav_a64_csp_scrub_end(V, al_wrap((K + 1)), N);
                false -> case (al_truthy(member(al_car(Ins), ['stur-x', 'str-x'])) andalso
                    (xav_i1(Ins) =:= 16) andalso
                    (xav_i2(Ins) =:= 29)) of
                    true -> xav_a64_csp_scrub_end(V, al_wrap((K + 1)), N);
                    false -> case ((al_car(Ins) =:= 'stp-off') andalso
                        (xav_i1(Ins) =:= 16) andalso
                        (xav_i2(Ins) =:= 16) andalso
                        (xav_i3(Ins) =:= 29)) of
                        true -> xav_a64_csp_scrub_end(V, al_wrap((K + 1)), N);
                        false -> case (al_truthy(member(al_car(Ins), ['sub-i', 'sub-i12'])) andalso
                            (xav_i1(Ins) =:= 17) andalso
                            (xav_i2(Ins) =:= 29) andalso
                            (al_wrap((K + 1)) < N) andalso
                            al_truthy(begin
                                Nx = al_at(V, al_wrap((K + 1))),
                                case al_truthy(member(al_car(Nx), ['stur-x', 'str-x'])) of
                                    true ->
                                        ((xav_i1(Nx) =:= 16) andalso (xav_i2(Nx) =:= 17));
                                    false -> nil
                                end
                            end)) of
                            true -> xav_a64_csp_scrub_end(V, al_wrap((K + 2)), N);
                            false -> K
                        end
                    end
                end
            end
    end.

%% True when the instructions after a `bl rt_b_error` at `k - 1` are the stage scrub and the exact forwarding epilogue
%% of xa-be-a64-emit-mv-fwd-epilogue: `ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker forward
%% `ldr x16, [x29]` / `str x16, [x28, #224]`, `L:` and straight-line code to `ret` (no call, trap, branch or label).
% local
% -spec xav_a64_csp_fwd_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_fwd_p(V, K, N) ->
    J = xav_a64_csp_scrub_end(V, K, N),
    case (al_wrap((J + 5)) < N) of
        true ->
            case (al_at(V, J) =:= ['ldr-x', 16, 28, 224]) of
                true ->
                    case (al_at(V, al_wrap((J + 1))) =:= ['cmp-r', 16, 29]) of
                        true ->
                            case (al_car(al_at(V, al_wrap((J + 2)))) =:= bcond) of
                                true ->
                                    case (xav_i1(al_at(V, al_wrap((J + 2)))) =:= "ne") of
                                        true ->
                                            case (al_at(V, al_wrap((J + 3))) =:= ['ldr-x', 16, 29, 0]) of
                                                true ->
                                                    case (al_at(V, al_wrap((J + 4))) =:= ['str-x', 16, 28, 224]) of
                                                        true ->
                                                            case (al_at(V, al_wrap((J + 5))) =:= [lbl, xav_i2(al_at(V, al_wrap((J + 2))))]) of
                                                                true ->
                                                                    xav_a64_csp_ret_ahead_p(V, al_wrap((J + 6)), N);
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

%% True when v[i, ...) reaches `ret` through straight-line code with no call, trap, branch or label.
% local
% -spec xav_a64_csp_ret_ahead_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_ret_ahead_p(V, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_car(al_at(V, I)) =:= ret) of
            true -> true;
            false -> case al_truthy(xav_a64_csp_cut_p(al_at(V, I))) of
                true -> nil;
                false -> xav_a64_csp_ret_ahead_p(V, al_wrap((I + 1)), N)
            end
        end
    end.

%% Expected `(origin-text . sp)` of the call at `k`, re-derived from its machine shape.
% -spec xav_a64_csp_origin(list(), integer(), integer()) -> any().
xav_a64_csp_origin(V, K, N) ->
    Ins = al_at(V, K),
    Tgt = xav_i1(Ins),
    case (al_car(Ins) =:= blr) of
        true -> al_cons("(icall)", 1);
        false -> case (al_truthy(xav_a64_csp_noreturn_p(Tgt)) andalso
            (al_wrap((K + 1)) < N) andalso
            (al_car(al_at(V, al_wrap((K + 1)))) =:= brk)) of
            true -> al_cons("(rt trap)", 0);
            false -> case ((Tgt =:= "rt_b_error") andalso al_truthy(xav_a64_csp_fwd_p(V, al_wrap((K + 1)), N))) of
                true -> al_cons("(rt trap-user)", 0);
                false -> case (Tgt =:= "rt_alloc") of
                    true -> al_cons("(rt alloc)", 1);
                    false -> case is_list(Tgt) of
                        true -> al_cons(("(call \"" ++ Tgt ++ "\")"), 1);
                        false -> al_cons("(icall)", 1)
                    end
                end
            end
        end
    end.

%% Canonical text of a parsed origin form.
% local
% -spec xav_a64_csp_origin_text(any()) -> string().
xav_a64_csp_origin_text(O) ->
    H = xav_a64_csp_head(O),
    case ((H =:= "call") andalso (xav_list_len(O) =:= 2) andalso is_list(al_nth(1, O))) of
        true -> ("(call \"" ++ al_nth(1, O) ++ "\")");
        false -> case ((H =:= "rt") andalso (xav_list_len(O) =:= 2)) of
            true -> ("(rt " ++ xav_a64_csp_atom(al_nth(1, O)) ++ ")");
            false -> case ((H =:= "icall") andalso (xav_list_len(O) =:= 1)) of
                true -> "(icall)";
                false -> ("?" ++ al_str(O))
            end
        end
    end.

%% Map `idx -> record` of call records, or a diagnostic for a duplicate index.
% local
% -spec xav_a64_csp_calls_map(any(), map()) -> any().
xav_a64_csp_calls_map(Recs, M) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> M;
        false -> case maps:is_key(al_nth(0, al_car(Recs)), M) of
            true -> ("duplicate call record at " ++ al_str(al_nth(0, al_car(Recs))));
            false -> xav_a64_csp_calls_map(al_cdr(Recs), al_put(M, al_nth(0, al_car(Recs)), al_car(Recs)))
        end
    end.

%% Diagnostic for the machine call `m` at `j` claimed as path `path` of AIR call `pi`, or nil: `call` / `call.u` is a
%% `bl` to the callee's entry label, `call.rt` a `bl` to its runtime routine, `call.clo` `bl rt_call_clo` on its slow
%% path and a `blr` or `bl rt_call_clo` on its hot path, `call.ext*` any `bl` / `blr`.
% local
% -spec xav_a64_csp_air_tgt_err(list(), list(), list(), string(), integer()) -> string() | nil.
xav_a64_csp_air_tgt_err(Prep, Pi, M, Path, J) ->
    Op = al_nth(1, Pi),
    C = xav_a64_csp_callee(al_nth(2, Pi)),
    Lbl = al_map_get_or(al_at(Prep, 5), C, nil),
    Ok = case al_truthy(member(Op, ["call", "call.u"])) of
        true -> ((al_car(M) =:= bl) andalso
            is_list(xav_i1(M)) andalso
            ((Lbl =:= nil orelse Lbl =:= []) orelse (xav_i1(M) =:= Lbl)) andalso
            (not al_truthy(xav_str_starts_with_p(xav_i1(M), "rt_"))));
        false -> case (Op =:= "call.rt") of
            true -> ((al_car(M) =:= bl) andalso (xav_i1(M) =:= C));
            false -> case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
                true -> case (Path =:= "slow") of
                    true -> ((al_car(M) =:= bl) andalso (xav_i1(M) =:= "rt_call_clo"));
                    false -> ((al_car(M) =:= blr) orelse ((al_car(M) =:= bl) andalso (xav_i1(M) =:= "rt_call_clo")))
                end;
                false -> case al_truthy(member(Op, ["call.ext", "call.ext.raw"])) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end,
    case al_truthy(Ok) of
        true -> nil;
        false -> ("@" ++ al_str(J) ++ ": " ++ al_str(al_car(M)) ++ " " ++ al_str(xav_i1(M)) ++ " is not the " ++ Path ++ " call of AIR " ++ Op ++ " " ++ C)
    end.

%% Diagnostic for an `(air BLK IDX PATH)` record `rec` of the call at `j` (owner vector `ov`), or nil.
% local
% -spec xav_a64_csp_air_rec_err(list(), any(), list(), integer(), list(), list()) -> string() | nil.
xav_a64_csp_air_rec_err(Prep, Af, V, J, Rec, Ov) ->
    O = al_nth(1, Rec),
    OkShape = case (xav_list_len(O) =:= 4) of
        true ->
            case al_truthy(fixnump(al_nth(1, O))) of
                true ->
                    case al_truthy(fixnump(al_nth(2, O))) of
                        true ->
                            (not (xav_a64_csp_path(al_nth(3, O)) =:= ""));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Path = case al_truthy(OkShape) of
        true -> xav_a64_csp_path(al_nth(3, O));
        false -> ""
    end,
    Pi = case (al_truthy(OkShape) andalso (is_tuple(Af) andalso element(1, Af) =:= al_vec)) of
        true -> xav_a64_csp_air_ins(Af, al_nth(1, O), al_nth(2, O));
        false -> nil
    end,
    Ow = al_at(Ov, J),
    case (not (is_tuple(Af) andalso element(1, Af) =:= al_vec)) of
        true -> ("@" ++ al_str(J) ++ ": (air ...) call origin in a dump without AIR-L");
        false -> case (not al_truthy(OkShape)) of
            true -> ("@" ++ al_str(J) ++ ": malformed (air BLK IDX PATH) origin");
            false -> case (Pi =:= nil orelse Pi =:= []) of
                true -> ("@" ++ al_str(J) ++ ": call origin names no AIR instruction");
                false -> case (not al_truthy(xav_a64_csp_call_op_p(al_nth(1, Pi)))) of
                    true -> ("@" ++ al_str(J) ++ ": call origin names AIR " ++ al_nth(1, Pi) ++ ", which is no call");
                    false -> case ((not (Ow =:= any)) andalso
                        (not ((is_tuple(Ow) andalso element(1, Ow) =:= al_vec) andalso
                            (al_at(Ow, 0) =:= al_nth(1, O)) andalso
                            (al_at(Ow, 1) =:= al_nth(2, O)) andalso
                            (al_at(Ow, 2) =:= Path)))) of
                        true -> ("@" ++ al_str(J) ++ ": call lies outside the " ++ Path ++ " range of its AIR call");
                        false -> case (not al_null(xav_a64_csp_air_tgt_err(Prep, Pi, al_at(V, J), Path, J))) of
                            true -> xav_a64_csp_air_tgt_err(Prep, Pi, al_at(V, J), Path, J);
                            false -> case (not (al_nth(2, Rec) =:= xav_a64_csp_air_sp(Prep, Pi))) of
                                true -> ("@" ++ al_str(J) ++ ": recorded safepoint bit " ++ al_str(al_nth(2, Rec)) ++ " differs from the recomputed " ++ al_str(xav_a64_csp_air_sp(Prep, Pi)));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `v[j+1, min(j+8, n))` holds `(bl "rt_tail_guard_chk")` (the slow path of a guarded `tailcall.clo`).
% local
% -spec xav_a64_csp_tail_guard_chk_p(list(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_tail_guard_chk_p(V, J, N, K) ->
    case ((J >= N) orelse (K =< 0)) of
        true -> nil;
        false -> case ((al_car(al_at(V, J)) =:= bl) andalso (xav_i1(al_at(V, J)) =:= "rt_tail_guard_chk")) of
            true -> true;
            false -> xav_a64_csp_tail_guard_chk_p(V, al_wrap((J + 1)), N, al_wrap((K - 1)))
        end
    end.

%% Diagnostic for a backend-origin record `rec` of the call at `j`, or nil: its origin and safepoint bit are the ones
%% its machine shape re-derives; with AIR-L, `(rt trap-user)` belongs to the hot range of a `trap user` terminator and
%% the machine call of an AIR call may not carry a backend origin.
% local
% -spec xav_a64_csp_rt_rec_err(list(), any(), list(), integer(), integer(), list(), list()) -> string() | nil.
xav_a64_csp_rt_rec_err(Prep, Af, V, J, N, Rec, Ov) ->
    Exp = xav_a64_csp_origin(V, J, N),
    Txt = xav_a64_csp_origin_text(al_nth(1, Rec)),
    Ow = case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
        true -> al_at(Ov, J);
        false -> nil
    end,
    Pi = case (is_tuple(Ow) andalso element(1, Ow) =:= al_vec) of
        true -> xav_a64_csp_air_ins(Af, al_at(Ow, 0), al_at(Ow, 1));
        false -> nil
    end,
    Op = case (is_list(Pi) andalso Pi =/= []) of
        true -> al_nth(1, Pi);
        false -> ""
    end,
    case (not (Txt =:= al_car(Exp))) of
        true -> ("@" ++ al_str(J) ++ ": call origin " ++ Txt ++ " does not match its machine shape " ++ al_car(Exp));
        false -> case (not (al_nth(2, Rec) =:= al_cdr(Exp))) of
            true -> ("@" ++ al_str(J) ++ ": recorded safepoint bit " ++ al_str(al_nth(2, Rec)) ++ " differs from the recomputed " ++ al_str(al_cdr(Exp)));
            false -> case (not (is_tuple(Af) andalso element(1, Af) =:= al_vec)) of
                true -> nil;
                false -> case ((Txt =:= "(rt trap-user)") andalso
                    (is_tuple(Ow) andalso element(1, Ow) =:= al_vec) andalso
                    (not ((Op =:= "trap") andalso
                        (xav_a64_csp_callee(al_nth(2, Pi)) =:= "user") andalso
                        (not al_truthy(al_at(Ow, 3)))))) of
                    true -> ("@" ++ al_str(J) ++ ": (rt trap-user) call outside the hot range of a trap user terminator");
                    false -> case ((is_list(Pi) andalso Pi =/= []) andalso
                        al_truthy(xav_a64_csp_call_op_p(Op)) andalso
                        al_null(xav_a64_csp_air_tgt_err(Prep, Pi, al_at(V, J), al_at(Ow, 2), J)) andalso
                        (not ((Txt =:= "(call \"rt_call_clo\")") andalso
                            al_truthy(xav_a64_csp_tail_guard_chk_p(V, al_wrap((J + 1)), N, 8))))) of
                        true -> ("@" ++ al_str(J) ++ ": the machine call of AIR " ++ Op ++ " carries the backend origin " ++ Txt);
                        false -> case (al_truthy(xav_str_starts_with_p(Txt, "(call ")) andalso
                            (not al_truthy(xav_str_starts_with_p(Txt, "(call \"rt_"))) andalso
                            (is_tuple(Ow) andalso element(1, Ow) =:= al_vec)) of
                            true -> ("@" ++ al_str(J) ++ ": direct call " ++ Txt ++ " has no AIR origin");
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% A-CSP-1 over v[i, n): every `bl`/`blr` has its record (AIR or backend origin checked) and no record names any other
%% instruction; returns `(values err bound)` with `bound` mapping an AIR position key to its `(j . path)` calls.
% local
% -spec xav_a64_csp_calls_loop(list(), any(), list(), integer(), integer(), map(), list(), integer(), map()) -> {string() | nil, map()}.
xav_a64_csp_calls_loop(Prep, Af, V, I, N, Cm, Ov, K, Bound) ->
    case (I >= N) of
        true ->
            {values, case (K =:= al_len(Cm)) of
    true -> nil;
    false -> "call record names an instruction that is no bl or blr"
end, Bound};
        false ->
            Op = al_car(al_at(V, I)),
            case (not ((Op =:= bl) orelse (Op =:= blr))) of
                true -> xav_a64_csp_calls_loop(Prep, Af, V, al_wrap((I + 1)), N, Cm, Ov, K, Bound);
                false ->
                    Rec = al_map_get_or(Cm, I, nil),
                    AirP = ((is_list(Rec) andalso Rec =/= []) andalso (xav_a64_csp_head(al_nth(1, Rec)) =:= "air")),
                    Err = case (Rec =:= nil orelse Rec =:= []) of
                        true -> ("@" ++ al_str(I) ++ ": " ++ al_str(Op) ++ " has no call record (expected " ++ al_car(xav_a64_csp_origin(V, I, N)) ++ ")");
                        false -> case al_truthy(AirP) of
                            true -> xav_a64_csp_air_rec_err(Prep, Af, V, I, Rec, Ov);
                            false -> xav_a64_csp_rt_rec_err(Prep, Af, V, I, N, Rec, Ov)
                        end
                    end,
                    Key = case al_truthy(AirP) of
                        true -> xav_a64_csp_pk(al_nth(1, al_nth(1, Rec)), al_nth(2, al_nth(1, Rec)));
                        false -> 0
                    end,
                    Path = case al_truthy(AirP) of
                        true -> xav_a64_csp_path(al_nth(3, al_nth(1, Rec)));
                        false -> ""
                    end,
                    Prev = al_map_get_or(Bound, Key, nil),
                    case (not (Err =:= nil orelse Err =:= [])) of
                        true -> {values, Err, Bound};
                        false -> case (al_truthy(AirP) andalso al_pairp(xav_a64_csp_alist_v(Path, Prev))) of
                            true -> {values, ("@" ++ al_str(I) ++ ": second " ++ Path ++ " call record of one AIR call"), Bound};
                            false -> xav_a64_csp_calls_loop(
                                Prep,
                                Af,
                                V,
                                al_wrap((I + 1)),
                                N,
                                Cm,
                                Ov,
                                al_wrap((K + 1)),
                                case al_truthy(AirP) of
                                    true -> al_put(Bound, Key, al_cons(al_cons(I, Path), Prev));
                                    false -> Bound
                                end
                            )
                        end
                    end
            end
    end.

%% Entry of `(j . path)` list `xs` whose path is `p`, or nil.
% local
% -spec xav_a64_csp_alist_v(string(), any()) -> any().
xav_a64_csp_alist_v(P, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Xs)) =:= P) of
            true -> al_car(Xs);
            false -> xav_a64_csp_alist_v(P, al_cdr(Xs))
        end
    end.

%% End of block `bi`'s terminator hot range (its last position `ni`), or `dflt`.
% local
% -spec xav_a64_csp_blk_end(map(), integer(), integer(), integer()) -> integer().
xav_a64_csp_blk_end(Hm, Bi, Ni, Dflt) ->
    H = al_map_get_or(Hm, xav_a64_csp_pk(Bi, Ni), nil),
    case (is_list(H) andalso H =/= []) of
        true -> al_nth(1, H);
        false -> Dflt
    end.

%% True when the hot range `(s e)` holds a sibling tail call (`b` / `b-far` to a function label).
% local
% -spec xav_a64_csp_tail_in_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_tail_in_p(V, S, E) ->
    case (S >= E) of
        true -> nil;
        false -> case (al_truthy(member(al_car(al_at(V, S)), [b, 'b-far'])) andalso
            is_list(xav_i1(al_at(V, S))) andalso
            (not al_truthy(xav_str_starts_with_p(xav_i1(al_at(V, S)), ".L")))) of
            true -> true;
            false -> xav_a64_csp_tail_in_p(V, al_wrap((S + 1)), E)
        end
    end.

%% Bijection rest of A-CSP-1: every eligible AIR call with a non-empty hot range has its machine call on every path its
%% lowering requires (a sibling tail call excused), from block `bi`.
% local
% -spec xav_a64_csp_missing_calls(list(), list(), list(), map(), map(), map(), integer()) -> string() | nil.
xav_a64_csp_missing_calls(Prep, Af, V, Hm, CmCold, Bound, Bi) ->
    case (Bi >= al_at(Af, 6)) of
        true -> nil;
        false ->
            B = al_at(al_at(Af, 10), Bi),
            Err = xav_a64_csp_missing_blk(Prep, Af, V, Hm, CmCold, Bound, Bi, al_at(B, 6), 0),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> Err;
                false -> xav_a64_csp_missing_calls(Prep, Af, V, Hm, CmCold, Bound, al_wrap((Bi + 1)))
            end
    end.

%% xav-a64-csp-missing-calls over the instructions iv[i, ...) of block `bi`.
% local
% -spec xav_a64_csp_missing_blk(list(), list(), list(), map(), map(), map(), integer(), list(), integer()) -> string() | nil.
xav_a64_csp_missing_blk(Prep, Af, V, Hm, CmCold, Bound, Bi, Iv, I) ->
    case (I >= al_len(Iv)) of
        true -> nil;
        false ->
            Pi = al_at(Iv, I),
            Key = xav_a64_csp_pk(Bi, I),
            Hr = al_map_get_or(Hm, Key, nil),
            Bs = al_map_get_or(Bound, Key, nil),
            Hp = xav_a64_csp_hot_path(Pi, al_at(Af, 3)),
            Miss = case (not al_truthy(xav_a64_csp_eligible_p(Prep, Af, Bi, I))) of
                true -> nil;
                false -> case ((Hr =:= nil orelse Hr =:= []) orelse (al_nth(0, Hr) >= al_nth(1, Hr))) of
                    true -> nil;
                    false -> case (al_null(xav_a64_csp_alist_v(Hp, Bs)) andalso
                        (not al_truthy(xav_a64_csp_tail_in_p(V, al_nth(0, Hr), xav_a64_csp_blk_end(Hm, Bi, al_len(Iv), al_nth(1, Hr)))))) of
                        true -> Hp;
                        false -> case ((Hp =:= "fast") andalso al_null(xav_a64_csp_alist_v("slow", Bs))) of
                            true -> "slow";
                            false -> nil
                        end
                    end
                end
            end,
            case (Miss =:= nil orelse Miss =:= []) of
                true -> xav_a64_csp_missing_blk(Prep, Af, V, Hm, CmCold, Bound, Bi, Iv, al_wrap((I + 1)));
                false -> ("AIR " ++ al_nth(1, Pi) ++ " at (" ++ al_str(Bi) ++ " " ++ al_str(I) ++ ") has no " ++ Miss ++ " call record")
            end
    end.

%% True when `x` is a proven tag-000 word (`tag0`, `(f0 . ns)`, fixnum constant with low 3 bits clear, `csel` of two
%% tag-000 words, or a value token whose names all map to `tag0` in `gcs`).
% local
% -spec xav_a64_csp_tag0_p(any(), map()) -> boolean().
xav_a64_csp_tag0_p(X, Gcs) ->
    case (X =:= tag0) of
        true -> true;
        false -> case (not (is_list(X) andalso X =/= [])) of
            true -> nil;
            false -> case (al_car(X) =:= f0) of
                true -> true;
                false -> case (al_car(X) =:= k) of
                    true -> ((al_cdr(X) band 7) =:= 0);
                    false -> case (al_car(X) =:= csel) of
                        true -> case al_truthy(xav_a64_csp_tag0_p(al_nth(1, X), Gcs)) of
                            true ->
                                xav_a64_csp_tag0_p(al_nth(2, X), Gcs);
                            false -> nil
                        end;
                        false -> case al_truthy(member(al_car(X), [v, w])) of
                            true -> Ns = xav_a64_csp_tnames(X),
                            case (is_list(Ns) andalso Ns =/= []) of
                                true ->
                                    case al_truthy(xav_list_fold(
                                        fun(Acc, Nm) -> case Acc of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    (al_map_get_or(Gcs, Nm, nil) =:= tag0)
                                            end end,
                                        nil,
                                        Ns
                                    )) of
                                        true ->
                                            xav_list_fold(
                                                fun(Acc_1, Nm_1) -> case al_truthy(Acc_1) of
                                                        true ->
                                                            (not al_truthy(member(al_map_get_or(Gcs, Nm_1, nil), [true, b1])));
                                                        false -> nil
                                                    end end,
                                                true,
                                                Ns
                                            );
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Step pure tag-000-preserving bitwise/multiply-add ops (`orr-r`, `eor-r`, `and-r`, `madd`, `msub`, `neg-r`, `lslv`)
%% into `tag0` when operands mathematically guarantee low 3 bits == 000 and none holds a pointer-bearing token, else nil.
% local
% -spec xav_a64_csp_step_tag0(list(), list(), any(), any(), map()) -> any().
xav_a64_csp_step_tag0(St, Ins, D, Vt, Gcs) ->
    Op = al_car(Ins),
    A = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
    B = case (Op =:= 'neg-r') of
        true -> al_cons(k, 0);
        false -> xav_a64_csp_gtok(St, xav_i3(Ins), nil)
    end,
    case (al_truthy(xav_a64_csp_frame_tok_p(A)) orelse
        al_truthy(xav_a64_csp_frame_tok_p(B)) orelse
        al_truthy(xav_a64_csp_tc_tok_p(A)) orelse
        al_truthy(xav_a64_csp_tc_tok_p(B)) orelse
        al_truthy(xav_a64_csp_ptr_src_p(A, Vt, Gcs)) orelse
        al_truthy(xav_a64_csp_ptr_src_p(B, Vt, Gcs))) of
        true -> nil;
        false -> case al_truthy(member(Op, ['orr-r', 'eor-r'])) of
            true -> case (al_truthy(xav_a64_csp_tag0_p(A, Gcs)) andalso al_truthy(xav_a64_csp_tag0_p(B, Gcs))) of
                true -> xav_a64_csp_gset(St, D, tag0);
                false -> nil
            end;
            false -> case (Op =:= 'and-r') of
                true -> case (al_truthy(xav_a64_csp_tag0_p(A, Gcs)) orelse al_truthy(xav_a64_csp_tag0_p(B, Gcs))) of
                    true -> xav_a64_csp_gset(St, D, tag0);
                    false -> nil
                end;
                false -> case al_truthy(member(Op, ['neg-r', lslv])) of
                    true -> case al_truthy(xav_a64_csp_tag0_p(A, Gcs)) of
                        true -> xav_a64_csp_gset(St, D, tag0);
                        false -> nil
                    end;
                    false -> case al_truthy(member(Op, [madd, msub])) of
                        true -> C = xav_a64_csp_gtok(St, xav_i4(Ins), nil),
                        case ((not al_truthy(xav_a64_csp_frame_tok_p(C))) andalso
                            (not al_truthy(xav_a64_csp_tc_tok_p(C))) andalso
                            (not al_truthy(xav_a64_csp_ptr_src_p(C, Vt, Gcs))) andalso
                            al_truthy(xav_a64_csp_tag0_p(C, Gcs)) andalso
                            (al_truthy(xav_a64_csp_tag0_p(A, Gcs)) orelse al_truthy(xav_a64_csp_tag0_p(B, Gcs)))) of
                            true -> xav_a64_csp_gset(St, D, tag0);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Propagate edge-renamed SSA names from `dst` back to `src` when predecessor block `p` ends with `(mov-rr dst src)`
%% (right before fallthrough or branch): both registers hold the exact same machine word on exit from `p`.
% local
% -spec xav_a64_csp_edge_mov_sync(list(), list(), list(), integer()) -> list().
xav_a64_csp_edge_mov_sync(St, V, Cfg, P) ->
    Ps = al_at(al_at(Cfg, 0), P),
    Pe = al_at(al_at(Cfg, 1), P),
    K = case ((Pe > Ps) andalso al_truthy(xav_a64_csp_br_p(al_at(V, al_wrap((Pe - 1)))))) of
        true -> al_wrap((Pe - 2));
        false -> al_wrap((Pe - 1))
    end,
    Ins = case (K >= Ps) of
        true -> al_at(V, K);
        false -> nil
    end,
    case ((is_list(Ins) andalso Ins =/= []) andalso
        (al_car(Ins) =:= 'mov-rr') andalso
        al_truthy(fixnump(xav_i1(Ins))) andalso
        al_truthy(fixnump(xav_i2(Ins)))) of
        true ->
            Dst = xav_i1(Ins),
            Src = xav_i2(Ins),
            case ((Dst >= 0) andalso
                (Dst < 31) andalso
                (Src >= 0) andalso
                (Src < 31) andalso
                (not (Dst =:= Src))) of
                true ->
                    Dt = al_at(St, Dst),
                    Srct = al_at(St, Src),
                    case (al_pairp(xav_a64_csp_tnames(Dt)) andalso
                        (not (al_truthy(xav_a64_csp_frame_tok_p(Srct)) orelse (Srct =:= clob) orelse (Srct =:= stale)))) of
                        true -> al_put(St, Src, xav_list_fold(fun(T1, Nm) -> xav_a64_csp_tok_add(T1, Nm) end, Srct, xav_a64_csp_tnames(Dt)));
                        false -> St
                    end;
                false -> St
            end;
        false -> St
    end.

%% Refine GPR `r` in `st` to a proven tag-000 word: named tokens upgrade losslessly to `(f0 . ns)` across every GPR
%% and stack slot holding the exact same token, unnamed non-frame non-clob/stale tokens become `tag0`.
% local
% -spec xav_a64_csp_refine_tag0(list(), integer(), map()) -> list().
xav_a64_csp_refine_tag0(St, R, Gcs) ->
    case ((R < 0) orelse (R >= 31)) of
        true -> St;
        false ->
            Cur = al_at(St, R),
            case (al_truthy(xav_a64_csp_frame_tok_p(Cur)) orelse (Cur =:= clob) orelse (Cur =:= stale)) of
                true -> St;
                false -> case al_pairp(xav_a64_csp_tnames(Cur)) of
                    true -> Nw = al_cons(f0, al_cdr(Cur)),
                    S1 = xav_a64_csp_st_map_regs(
                        St,
                        0,
                        fun(X) -> case (X =:= Cur) of
                                true -> Nw;
                                false -> X
                            end end
                    ),
                    Sm = al_at(S1, 64),
                    Sm1 = al_map_fold(fun(M, K, V) -> case (V =:= Cur) of
        true -> al_put(M, K, Nw);
        false -> M
    end end, Sm, Sm),
                    al_put(S1, 64, Sm1);
                    false -> case al_truthy(xav_a64_csp_tag0_p(Cur, Gcs)) of
                        true -> St;
                        false -> al_put(St, R, tag0)
                    end
                end
            end
    end.

%% True when none of the SSA names in `cur` are live-in to AIR block `bid` (checked via `ax` slot 10 `li` and slot 3 `eqv`).
% local
% -spec xav_a64_csp_tok_dead_at_p(any(), list(), integer()) -> boolean().
xav_a64_csp_tok_dead_at_p(Cur, Ax, Bid) ->
    Li = al_at(Ax, 10),
    Eqv = al_at(Ax, 3),
    Ns = xav_a64_csp_tnames(Cur),
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case ((Li =:= nil orelse Li =:= []) orelse (Bid < 0) orelse (Bid >= al_len(Li))) of
            true -> nil;
            false -> Lv = al_at(Li, Bid),
            (not al_truthy(al_map_fold(fun(Hit, Nm, _V) -> case Hit of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(member(xav_a64_csp_root(Eqv, Nm, 16), Ns)))
    end end, nil, Lv)))
        end
    end.

%% Add in-block post-call availability watches for block `bid` instructions `iv[p, ni)` after call at `(j, idx)`:
%% for every operand whose canonical root `rt` is in `want`, watch `rt` at `xav-a64-csp-use-point`.
% local
% -spec xav_a64_csp_blk_watches(list(), integer(), integer(), map(), integer(), integer(), integer(), map(), map(), map()) -> map().
xav_a64_csp_blk_watches(Iv, P, Ni, Hm, Bid, Idx, J, Al, Want, M) ->
    case (P >= Ni) of
        true -> M;
        false ->
            Hr = al_map_get_or(Hm, xav_a64_csp_pk(Bid, P), nil),
            Wp = case (is_list(Hr) andalso Hr =/= []) of
                true -> xav_a64_csp_use_point(Hm, Bid, P, Idx, J, al_nth(0, Hr));
                false -> -1
            end,
            M1 = case ((is_list(Hr) andalso Hr =/= []) andalso (Wp > J)) of
                true ->
                    xav_list_fold(
                        fun(M2, Nm) -> Rt = xav_a64_csp_root(Al, Nm, 16),
                            case maps:is_key(Rt, Want) of
                                true -> al_put(M2, Wp, al_cons([avail, Rt], al_map_get_or(M2, Wp, nil)));
                                false -> M2
                            end end,
                        M,
                        xav_a64_csp_uses(al_at(Iv, P), nil)
                    );
                false -> M
            end,
            xav_a64_csp_blk_watches(Iv, al_wrap((P + 1)), Ni, Hm, Bid, Idx, J, Al, Want, M1)
    end.

%% Slot of a parameter location name: register `0..63` via xav-a64-csp-loc-slot, or GC frame slot `"g-OFF"` (`OFF >= 16`,
%% 8-byte aligned) returning `-OFF`, else `-1`.
% local
% -spec xav_a64_csp_param_loc_slot(string()) -> integer().
xav_a64_csp_param_loc_slot(S) ->
    R = xav_a64_csp_loc_slot(S),
    case (R >= 0) of
        true -> R;
        false -> case ((al_len(S) >= 4) andalso (al_sub(S, 0, 2) =:= "g-")) of
            true -> Ds = al_sub(S, 2, al_len(S)),
            case al_truthy(xav_a64_csp_digits_p(Ds, 0)) of
                true ->
                    Off = al_int(Ds),
                    case ((Off >= 16) andalso ((Off band 7) =:= 0)) of
                        true -> al_wrap((0 - Off));
                        false -> -1
                    end;
                false -> -1
            end;
            false -> -1
        end
    end.

%% True when `ins` is a closure-env capture load `(ldur-x 16 base off)` from the entry closure pointer `(e . 9)` at a
%% valid GC-traced closure-env slot offset (`off >= 36` and `(off - 36) % 8 == 0`).
% local
% -spec xav_a64_csp_clo_env_load_p(list(), list()) -> boolean().
xav_a64_csp_clo_env_load_p(St, Ins) ->
    case (al_car(Ins) =:= 'ldur-x') of
        true ->
            case (xav_i1(Ins) =:= 16) of
                true ->
                    case al_truthy(fixnump(xav_i2(Ins))) of
                        true ->
                            case al_truthy(fixnump(xav_i3(Ins))) of
                                true ->
                                    ((xav_i3(Ins) >= 36) andalso
                                        ((al_wrap((xav_i3(Ins) - 36)) band 7) =:= 0) andalso
                                        (xav_a64_csp_gtok(St, xav_i2(Ins), nil) =:= [e | 9]));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when runtime helper `sym` is in the exact allowlist of routines whose declared return type in `src/xa_air_rt*.aln`
%% is `(val)` in `x0` (excludes raw `i64`/`f64`/`ptr`/`void` helpers such as `rt_b_i64_bit_raw`, `rt_b_f64_vec_sum_u`,
%% `rt_b_f64_vec_dot_u`, `rt_b_error`, and `rt_alloc`).
% local
% -spec xav_a64_csp_rt_val_ret_p(any()) -> boolean().
xav_a64_csp_rt_val_ret_p(Sym) ->
    (is_list(Sym) andalso
        (not al_null(member(
            Sym,
            [
                "rt_add2",
                "rt_alloc_clo",
                "rt_b_add",
                "rt_b_adler32_combine",
                "rt_b_adler32_update",
                "rt_b_append",
                "rt_b_append_file",
                "rt_b_apply",
                "rt_b_assoc",
                "rt_b_at",
                "rt_b_bits_to_f64",
                "rt_b_bytes_aes128_cbc_mac",
                "rt_b_bytes_aes128_ctr32be",
                "rt_b_bytes_aes128_ecb_block",
                "rt_b_bytes_aes128_ecb_decrypt_block",
                "rt_b_bytes_aes128_gcm_open",
                "rt_b_bytes_aes128_gcm_seal",
                "rt_b_bytes_aes256_ecb_block",
                "rt_b_bytes_aes256_ecb_decrypt_block",
                "rt_b_bytes_aes256_gcm_open",
                "rt_b_bytes_aes256_gcm_seal",
                "rt_b_bytes_ascii_downcase",
                "rt_b_bytes_ascii_upcase",
                "rt_b_bytes_byte",
                "rt_b_bytes_chacha20_poly1305_open",
                "rt_b_bytes_chacha20_poly1305_seal",
                "rt_b_bytes_concat",
                "rt_b_bytes_crc32c",
                "rt_b_bytes_f32_at",
                "rt_b_bytes_f64_at",
                "rt_b_bytes_f64be_at",
                "rt_b_bytes_find_byte",
                "rt_b_bytes_find_byte_in",
                "rt_b_bytes_find_html_special",
                "rt_b_bytes_find_json_special",
                "rt_b_bytes_find_non_ascii",
                "rt_b_bytes_from_tvec",
                "rt_b_bytes_i64_at",
                "rt_b_bytes_keccak_absorb",
                "rt_b_bytes_keccak_f1600",
                "rt_b_bytes_keccak_f1600_4x",
                "rt_b_bytes_keccak_sponge",
                "rt_b_bytes_keccak_xof4x",
                "rt_b_bytes_patch_u32",
                "rt_b_bytes_scan_atom",
                "rt_b_bytes_sha256_from_midstate",
                "rt_b_bytes_sha256_midstate",
                "rt_b_bytes_sha256_slice",
                "rt_b_bytes_sha384",
                "rt_b_bytes_sha512",
                "rt_b_bytes_skip_json_ws",
                "rt_b_bytes_skip_ws",
                "rt_b_bytes_to_f32_vec",
                "rt_b_bytes_to_f64_vec",
                "rt_b_bytes_to_i32_vec",
                "rt_b_bytes_to_i64_vec",
                "rt_b_bytes_u16_at",
                "rt_b_bytes_u16be_at",
                "rt_b_bytes_u32",
                "rt_b_bytes_u32_at",
                "rt_b_bytes_u32be_at",
                "rt_b_bytes_u56_at",
                "rt_b_bytes_u64",
                "rt_b_bytes_u64_at",
                "rt_b_bytes_write_file",
                "rt_b_bytes_xxh32",
                "rt_b_bytes_xxh64",
                "rt_b_bytes_xxh64_low",
                "rt_b_caar",
                "rt_b_cadr",
                "rt_b_car",
                "rt_b_cdar",
                "rt_b_cddr",
                "rt_b_cdr",
                "rt_b_char_code",
                "rt_b_char_code_at",
                "rt_b_cli_args",
                "rt_b_cons",
                "rt_b_crc32_ieee_str",
                "rt_b_crc32_ieee_u8_vec",
                "rt_b_crc32c_str",
                "rt_b_crc32c_u8_vec",
                "rt_b_elt",
                "rt_b_eq",
                "rt_b_equal",
                "rt_b_f32_beam_search",
                "rt_b_f32_beam_step",
                "rt_b_f32_vec_add",
                "rt_b_f32_vec_dot",
                "rt_b_f32_vec_dot_at",
                "rt_b_f32_vec_dot_batch",
                "rt_b_f32_vec_dot_rows",
                "rt_b_f32_vec_from_list",
                "rt_b_f32_vec_len",
                "rt_b_f32_vec_make",
                "rt_b_f32_vec_ref",
                "rt_b_f32_vec_rng_select",
                "rt_b_f32_vec_scale",
                "rt_b_f32_vec_set",
                "rt_b_f32_vec_sum",
                "rt_b_f32_vecp",
                "rt_b_f64",
                "rt_b_f64_i64",
                "rt_b_f64_add",
                "rt_b_f64_beam_merge",
                "rt_b_f64_beam_pop",
                "rt_b_f64_beam_reset",
                "rt_b_f64_beam_sort",
                "rt_b_f64_div",
                "rt_b_f64_eq",
                "rt_b_f64_gt",
                "rt_b_f64_lt",
                "rt_b_f64_mul",
                "rt_b_f64_sqrt",
                "rt_b_f64_floor",
                "rt_b_f64_ceil",
                "rt_b_f64_trunc",
                "rt_b_f64_sub",
                "rt_b_f64_to_bits",
                "rt_b_f64_to_int",
                "rt_b_f64_to_str",
                "rt_b_f64_vec_add",
                "rt_b_f64_vec_axpy",
                "rt_b_f64_vec_axpy_u",
                "rt_b_f64_vec_dot",
                "rt_b_f64_vec_dot_sel",
                "rt_b_f64_vec_filter_sel",
                "rt_b_f64_vec_from_list",
                "rt_b_f64_vec_len",
                "rt_b_f64_vec_make",
                "rt_b_f64_vec_mask_dot",
                "rt_b_f64_vec_mask_filter",
                "rt_b_f64_vec_mul",
                "rt_b_f64_vec_mul_add1",
                "rt_b_f64_vec_ref",
                "rt_b_f64_vec_scale",
                "rt_b_f64_vec_scale_u",
                "rt_b_f64_vec_scatter_add",
                "rt_b_f64_vec_scatter_add2",
                "rt_b_f64_vec_set",
                "rt_b_f64_vec_sum",
                "rt_b_f64_vecp",
                "rt_b_f64p",
                "rt_b_fd_close",
                "rt_b_fd_fallocate",
                "rt_b_fd_fallocate_keep_size",
                "rt_b_fd_fdatasync",
                "rt_b_fd_flock",
                "rt_b_fd_fsync_dir",
                "rt_b_fd_ftruncate",
                "rt_b_fd_mmap_len",
                "rt_b_fd_mmap_read_f32_vec",
                "rt_b_fd_mmap_read_f64_vec",
                "rt_b_fd_mmap_read_i32_vec",
                "rt_b_fd_mmap_read_i64",
                "rt_b_fd_mmap_read_i64_vec",
                "rt_b_fd_mmap_read_u8",
                "rt_b_fd_mmap_ro",
                "rt_b_fd_munmap",
                "rt_b_fd_open",
                "rt_b_fd_pread",
                "rt_b_fd_pread_u8",
                "rt_b_fd_pwrite",
                "rt_b_fd_pwrite_u8",
                "rt_b_fd_size",
                "rt_b_fd_write_append",
                "rt_b_force",
                "rt_b_format_program",
                "rt_b_format_sexp",
                "rt_b_funcall",
                "rt_b_functionp",
                "rt_b_future",
                "rt_b_futurep",
                "rt_b_fx_add",
                "rt_b_fx_div",
                "rt_b_fx_eq",
                "rt_b_fx_ge",
                "rt_b_fx_gt",
                "rt_b_fx_le",
                "rt_b_fx_lt",
                "rt_b_fx_mod",
                "rt_b_fx_mul",
                "rt_b_fx_sub",
                "rt_b_fx_sub_v",
                "rt_b_fxand",
                "rt_b_fxmulhi",
                "rt_b_fxor",
                "rt_b_fxshl",
                "rt_b_fxshr",
                "rt_b_fxxor",
                "rt_b_ge",
                "rt_b_gt",
                "rt_b_hmac_sha256",
                "rt_b_i32_vec_add",
                "rt_b_i32_vec_dot",
                "rt_b_i32_vec_filter_range",
                "rt_b_i32_vec_filter_sel",
                "rt_b_i32_vec_from_list",
                "rt_b_i32_vec_hist",
                "rt_b_i32_vec_len",
                "rt_b_i32_vec_make",
                "rt_b_i32_vec_mask_range",
                "rt_b_i32_vec_pack_cond",
                "rt_b_i32_vec_ref",
                "rt_b_i32_vec_set",
                "rt_b_i32_vec_sum",
                "rt_b_i32_vecp",
                "rt_b_i64_clz",
                "rt_b_i64_ctz",
                "rt_b_i64_popcnt",
                "rt_b_i64_vec_count_distinct_sel",
                "rt_b_i64_vec_ecc",
                "rt_b_i64_vec_from_list",
                "rt_b_i64_vec_hash_sum",
                "rt_b_i64_vec_len",
                "rt_b_i64_vec_make",
                "rt_b_i64_vec_ntt",
                "rt_b_i64_vec_pqmul",
                "rt_b_i64_vec_radix_part8",
                "rt_b_i64_vec_ref",
                "rt_b_i64_vec_set",
                "rt_b_i64_vec_sum",
                "rt_b_i64_vecp",
                "rt_b_int",
                "rt_b_le",
                "rt_b_len",
                "rt_b_length",
                "rt_b_list",
                "rt_b_list_to_vec",
                "rt_b_lt",
                "rt_b_make_map",
                "rt_b_make_pid",
                "rt_b_map_del",
                "rt_b_map_fold",
                "rt_b_map_from_pairs",
                "rt_b_map_get",
                "rt_b_map_get_id_sub",
                "rt_b_map_get_raw",
                "rt_b_map_get_str_sub",
                "rt_b_map_get_sym_raw",
                "rt_b_map_has",
                "rt_b_map_has_raw",
                "rt_b_map_has_sym_raw",
                "rt_b_map_keys",
                "rt_b_map_len",
                "rt_b_map_merge",
                "rt_b_map_new",
                "rt_b_map_put",
                "rt_b_mapp",
                "rt_b_member",
                "rt_b_mmap_file",
                "rt_b_monitor",
                "rt_b_mul",
                "rt_b_node_connect",
                "rt_b_node_listen",
                "rt_b_not",
                "rt_b_nth",
                "rt_b_null",
                "rt_b_num_eq",
                "rt_b_number_to_string",
                "rt_b_numberp",
                "rt_b_pairp",
                "rt_b_par_run",
                "rt_b_parse_lisp",
                "rt_b_pfold",
                "rt_b_pidp",
                "rt_b_pmap",
                "rt_b_pmap_vec",
                "rt_b_print",
                "rt_b_print_err",
                "rt_b_print_str",
                "rt_b_print_err_str",
                "rt_b_proc_read_line",
                "rt_b_proc_spawn",
                "rt_b_proc_wait",
                "rt_b_proc_write",
                "rt_b_put",
                "rt_b_read_file",
                "rt_b_read_line",
                "rt_b_recv",
                "rt_b_recv_deadline",
                "rt_b_recv_mbox_raw",
                "rt_b_recv_stash_put",
                "rt_b_recv_stash_take",
                "rt_b_recv_timeout",
                "rt_b_reverse",
                "rt_b_secret_slot_tls13_open",
                "rt_b_secret_slot_tls13_seal",
                "rt_b_self",
                "rt_b_send",
                "rt_b_sha256",
                "rt_b_shm_ring_attach",
                "rt_b_shm_ring_call",
                "rt_b_shm_ring_close",
                "rt_b_slice",
                "rt_b_slice_eq",
                "rt_b_slice_len",
                "rt_b_slice_ref",
                "rt_b_slice_to_string",
                "rt_b_slice_to_symbol",
                "rt_b_slicep",
                "rt_b_spawn",
                "rt_b_str",
                "rt_b_strbuf_clear",
                "rt_b_strbuf_len",
                "rt_b_strbuf_new",
                "rt_b_strbuf_push_backref",
                "rt_b_strbuf_push_byte",
                "rt_b_strbuf_push_f32",
                "rt_b_strbuf_push_f64",
                "rt_b_strbuf_push_i64",
                "rt_b_strbuf_push_slice",
                "rt_b_strbuf_push_str",
                "rt_b_strbuf_push_u16",
                "rt_b_strbuf_push_u32",
                "rt_b_strbuf_push_u56",
                "rt_b_strbuf_push_u64",
                "rt_b_strbuf_to_str",
                "rt_b_strbufp",
                "rt_b_string_append",
                "rt_b_string_downcase",
                "rt_b_string_eq_at",
                "rt_b_string_find",
                "rt_b_string_join",
                "rt_b_string_length",
                "rt_b_string_ref",
                "rt_b_string_to_number",
                "rt_b_string_to_symbol",
                "rt_b_stringp",
                "rt_b_sub",
                "rt_b_substring",
                "rt_b_sym",
                "rt_b_symbol_to_string",
                "rt_b_symbolp",
                "rt_b_sys_argv",
                "rt_b_sys_exec",
                "rt_b_sys_fd_read_bytes",
                "rt_b_sys_fd_read_exact_ptr",
                "rt_b_sys_fd_read_ptr",
                "rt_b_sys_fd_write_bytes",
                "rt_b_sys_fd_write_ptr",
                "rt_b_sys_getcwd",
                "rt_b_sys_lstat",
                "rt_b_sys_mkdir",
                "rt_b_sys_random_bytes",
                "rt_b_sys_readdir",
                "rt_b_sys_readlink",
                "rt_b_sys_rename",
                "rt_b_sys_stat",
                "rt_b_sys_time_ns",
                "rt_b_sys_unlink",
                "rt_b_sys_wall_seconds",
                "rt_b_u64",
                "rt_b_u64_to_i64",
                "rt_b_u64_not",
                "rt_b_u64_bswap",
                "rt_b_u64_add",
                "rt_b_u64_sub",
                "rt_b_u64_mul",
                "rt_b_u64_mulhi",
                "rt_b_u64_div",
                "rt_b_u64_rem",
                "rt_b_u64_add_carry",
                "rt_b_u64_sub_borrow",
                "rt_b_u64_and",
                "rt_b_u64_or",
                "rt_b_u64_xor",
                "rt_b_u64_shl",
                "rt_b_u64_shr",
                "rt_b_u64_sar",
                "rt_b_u64_rotl",
                "rt_b_u64_rotr",
                "rt_b_u64_eq",
                "rt_b_u64_lt",
                "rt_b_u64_le",
                "rt_b_u64_gt",
                "rt_b_u64_ge",
                "rt_w1d_u64_to_val",
                "rt_w1d_i64_to_val",
                "rt_b_u8_vec_adc_rows",
                "rt_b_u8_vec_copy_str",
                "rt_b_u8_vec_find",
                "rt_b_u8_vec_from_list",
                "rt_b_u8_vec_hamming_rows",
                "rt_b_u8_vec_len",
                "rt_b_u8_vec_make",
                "rt_b_u8_vec_ref",
                "rt_b_u8_vec_set",
                "rt_b_u8_vec_sum",
                "rt_b_u8_vec_u16_at",
                "rt_b_u8_vec_u32_at",
                "rt_b_u8_vec_u56_at",
                "rt_b_u8_vecp",
                "rt_b_unix_accept",
                "rt_b_unix_close",
                "rt_b_unix_connect",
                "rt_b_unix_listen",
                "rt_b_unix_read_line",
                "rt_b_unix_read_line_bounded",
                "rt_b_unix_write",
                "rt_b_unix_write_bounded",
                "rt_b_uring_batch_pread_u8",
                "rt_b_uring_batch_pwrite_sync",
                "rt_b_uring_close",
                "rt_b_uring_open",
                "rt_b_uring_probe",
                "rt_b_uring_ring_pread_u8",
                "rt_b_uring_ring_pwrite_sync",
                "rt_b_vec",
                "rt_b_vec_len",
                "rt_b_vec_make",
                "rt_b_vec_ref",
                "rt_b_vec_set",
                "rt_b_vecp",
                "rt_b_vecx_append",
                "rt_b_vecx_drop",
                "rt_b_vecx_push",
                "rt_b_vecx_sub",
                "rt_b_vecx_tail",
                "rt_b_vecx_take",
                "rt_b_write_elf_raw",
                "rt_b_write_file",
                "rt_b_write_stdout",
                "rt_b_xa_jit_call",
                "rt_b_xa_jit_sandbox",
                "rt_b_xa_jit_sandbox_isolated",
                "rt_b_xa_jit_sandbox_stats",
                "rt_b_xa_try",
                "rt_call_clo",
                "rt_div2",
                "rt_ext_bytes_cmp_str_range",
                "rt_ext_bytes_crc32c",
                "rt_ext_bytes_eq",
                "rt_ext_bytes_eq_str_at",
                "rt_ext_bytes_len",
                "rt_ext_bytes_u16_at",
                "rt_ext_bytes_u32_at",
                "rt_ext_bytes_u8_at",
                "rt_i64_to_val",
                "rt_mod2",
                "rt_mul2",
                "rt_mut_bytes_color_conv",
                "rt_mut_bytes_copy_from",
                "rt_mut_bytes_fill",
                "rt_mut_bytes_len",
                "rt_mut_bytes_png_unfilter",
                "rt_mut_bytes_set_i64",
                "rt_mut_bytes_set_u16",
                "rt_mut_bytes_set_u32",
                "rt_mut_bytes_set_u8",
                "rt_mut_bytes_swizzle4",
                "rt_mut_bytes_u16_at",
                "rt_mut_bytes_u32_at",
                "rt_mut_bytes_u8_at",
                "rt_mut_bytes_yuv420_to_rgba",
                "rt_neg",
                "rt_sub2"
            ]
        )))).

%% True when `r` is caller-saved (`< 19`) and every SSA name in `ns` is also held in a root register (`x19..x22`) of `st`
%% (so refining `r` to constant nil/t cannot lose any live root).
% local
% -spec xav_a64_csp_held_elsewhere_p(list(), integer(), list()) -> boolean().
xav_a64_csp_held_elsewhere_p(St, R, Ns) ->
    case (R < 19) of
        true ->
            xav_list_fold(
                fun(Ok, Nm) -> case al_truthy(Ok) of true -> xav_a64_csp_reg_has_other_p(St, 19, 23, -1, Nm); false -> nil end end,
                true,
                Ns
            );
        false -> nil
    end.

%% True when any GPR in `[i, e)` other than `skip` holds SSA name `nm`.
% local
% -spec xav_a64_csp_reg_has_other_p(list(), integer(), integer(), integer(), any()) -> boolean().
xav_a64_csp_reg_has_other_p(St, I, E, Skip, Nm) ->
    case (I >= E) of
        true -> nil;
        false -> case ((not (I =:= Skip)) andalso al_truthy(xav_a64_csp_tok_has_p(al_at(St, I), Nm))) of
            true -> true;
            false -> xav_a64_csp_reg_has_other_p(St, al_wrap((I + 1)), E, Skip, Nm)
        end
    end.

%% True when machine block `b` is a short edge-store/trampoline block (`<= 3` instructions ending in unconditional `b`).
% local
% -spec xav_a64_csp_edge_blk_p(list(), list(), integer()) -> boolean().
xav_a64_csp_edge_blk_p(V, Cfg, B) ->
    Bs = al_at(al_at(Cfg, 0), B),
    Be = al_at(al_at(Cfg, 1), B),
    ((Be > Bs) andalso
        (al_wrap((Be - Bs)) =< 3) andalso
        (al_car(al_at(V, al_wrap((Be - 1)))) =:= b)).

%% Refine GPR `r` in `st` to constant `(k . k)` along a proven equality edge when `r` is not a frame address or
%% clobbered/stale, and either `r` is unnamed/non-GC-safe or (`edge-p` and `r < 19`) `k` is nil/t (`7`/`15`) and
%% `r`'s SSA names are dead at `bid` or still held in a root register.
% local
% -spec xav_a64_csp_refine_const(list(), integer(), integer(), list(), integer(), boolean()) -> list().
xav_a64_csp_refine_const(St, R, K, Ax, Bid, EdgeP) ->
    case ((R < 0) orelse (R >= 31)) of
        true -> St;
        false ->
            Cur = al_at(St, R),
            Gcs = al_at(Ax, 8),
            case (al_truthy(xav_a64_csp_frame_tok_p(Cur)) orelse (Cur =:= clob) orelse (Cur =:= stale)) of
                true -> St;
                false -> case (not al_truthy(xav_a64_csp_gc_safe_p(Cur, Gcs))) of
                    true -> al_put(St, R, al_cons(k, K));
                    false -> case (al_truthy(EdgeP) andalso
                        (R < 19) andalso
                        ((K =:= 7) orelse (K =:= 15)) andalso
                        (al_truthy(xav_a64_csp_tok_dead_at_p(Cur, Ax, Bid)) orelse
                            al_truthy(xav_a64_csp_held_elsewhere_p(St, R, xav_a64_csp_tnames(Cur))))) of
                        true -> al_put(St, R, al_cons(k, K));
                        false -> St
                    end
                end
            end
    end.

%% Refine a register (and both inputs of a preceding `orr-r`, skipping pure stores) on a proven zero-tag (`(r & 7) == 0`) edge.
% local
% -spec xav_a64_csp_refine_tag0_pair(list(), list(), integer(), integer(), integer(), map()) -> list().
xav_a64_csp_refine_tag0_pair(St, V, Ps, Idx, R, Gcs) ->
    S1 = xav_a64_csp_refine_tag0(St, R, Gcs),
    J0 = case ((Idx > al_wrap((Ps + 1))) andalso
        al_truthy(member(al_car(al_at(V, al_wrap((Idx - 1)))), ['stur-x', 'str-x', 'stp-off']))) of
        true -> al_wrap((Idx - 2));
        false -> al_wrap((Idx - 1))
    end,
    case (J0 >= Ps) of
        true ->
            P2 = al_at(V, J0),
            case ((al_car(P2) =:= 'orr-r') andalso
                (xav_i1(P2) =:= R) andalso
                al_truthy(fixnump(xav_i2(P2))) andalso
                al_truthy(fixnump(xav_i3(P2)))) of
                true -> xav_a64_csp_refine_tag0(xav_a64_csp_refine_tag0(S1, xav_i2(P2), Gcs), xav_i3(P2), Gcs);
                false -> S1
            end;
        false -> S1
    end.

%% Target AIR block id of `b` (or of its single unconditional `(b L)` target when `b` is a 1-instruction trampoline).
% local
% -spec xav_a64_csp_tramp_bid(list(), list(), list(), integer(), integer()) -> integer().
xav_a64_csp_tramp_bid(V, Cfg, Ax, B, Bid) ->
    Bs = al_at(al_at(Cfg, 0), B),
    Be = al_at(al_at(Cfg, 1), B),
    Su = al_at(al_at(Cfg, 3), B),
    case ((al_wrap((Be - Bs)) =:= 1) andalso
        (al_car(al_at(V, Bs)) =:= b) andalso
        (is_list(Su) andalso Su =/= []) andalso
        al_null(al_cdr(Su))) of
        true ->
            S2 = al_at(al_at(Cfg, 0), al_car(Su)),
            Tw = al_at(al_at(Ax, 2), S2),
            case (is_tuple(Tw) andalso element(1, Tw) =:= al_vec) of
                true -> al_at(Tw, 0);
                false -> Bid
            end;
        false -> Bid
    end.

%% Path-sensitive constant and tag-000 refinement on CFG edge `p -> b` from predecessor `p`'s terminating branch:
%% `cbz`/`cbnz` proves `r == 0` on the zero edge (and `(src & 7) == 0` after `and-bm r src 0 2`); `cmp-i r K` +
%% `bcond eq/ne` proves `r == K` on the equal edge; `tst-bm r 0 2` + `bcond eq/ne` proves `(r & 7) == 0` on the
%% zero-tag edge (and both inputs of a preceding `orr-r`).
% local
% -spec xav_a64_csp_edge_refine(list(), list(), list(), integer(), integer(), list(), integer()) -> list().
xav_a64_csp_edge_refine(St, V, Cfg, P, B, Ax, Bid) ->
    Ps = al_at(al_at(Cfg, 0), P),
    Pe = al_at(al_at(Cfg, 1), P),
    Bs = al_at(al_at(Cfg, 0), B),
    Li = case (Pe > Ps) of
        true -> al_at(V, al_wrap((Pe - 1)));
        false -> nil
    end,
    Op = case (is_list(Li) andalso Li =/= []) of
        true -> al_car(Li);
        false -> nil
    end,
    Tgt = case (is_list(Li) andalso Li =/= []) of
        true -> xav_a64_csp_br_tgt(Li);
        false -> nil
    end,
    Blbl = case (al_car(al_at(V, Bs)) =:= lbl) of
        true -> xav_i1(al_at(V, Bs));
        false -> nil
    end,
    Taken = ((not (Tgt =:= nil orelse Tgt =:= [])) andalso
        (not (Blbl =:= nil orelse Blbl =:= [])) andalso
        (Tgt =:= Blbl)),
    Fall = (B =:= al_wrap((P + 1))),
    Bid2 = xav_a64_csp_tramp_bid(V, Cfg, Ax, B, Bid),
    Gcs = al_at(Ax, 8),
    case ((Li =:= nil orelse Li =:= []) orelse (al_truthy(Taken) andalso al_truthy(Fall))) of
        true -> St;
        false -> case ((((Op =:= cbz) andalso al_truthy(Taken)) orelse ((Op =:= cbnz) andalso al_truthy(Fall))) andalso
            al_truthy(fixnump(xav_i1(Li)))) of
            true -> R = xav_i1(Li),
            S1 = xav_a64_csp_refine_const(St, R, 0, Ax, Bid2, xav_a64_csp_edge_blk_p(V, Cfg, B)),
            case (al_wrap((Pe - 1)) > Ps) of
                true ->
                    Prev = al_at(V, al_wrap((Pe - 2))),
                    case ((al_car(Prev) =:= 'and-bm') andalso
                        (xav_i1(Prev) =:= R) andalso
                        al_truthy(fixnump(xav_i2(Prev))) andalso
                        (xav_i3(Prev) =:= 0) andalso
                        (xav_i4(Prev) =:= 2)) of
                        true -> xav_a64_csp_refine_tag0_pair(S1, V, Ps, al_wrap((Pe - 2)), xav_i2(Prev), Gcs);
                        false -> S1
                    end;
                false -> S1
            end;
            false -> case ((Op =:= bcond) andalso (al_wrap((Pe - 1)) > Ps)) of
                true -> Prev_1 = al_at(V, al_wrap((Pe - 2))),
                Cc = xav_i1(Li),
                case ((al_car(Prev_1) =:= 'cmp-i') andalso
                    al_truthy(fixnump(xav_i1(Prev_1))) andalso
                    al_truthy(fixnump(xav_i2(Prev_1))) andalso
                    ((al_truthy(Taken) andalso (Cc =:= "eq")) orelse (al_truthy(Fall) andalso (Cc =:= "ne")))) of
                    true -> R_1 = xav_i1(Prev_1),
                    K = xav_i2(Prev_1),
                    S1_1 = xav_a64_csp_refine_const(St, R_1, K, Ax, Bid2, xav_a64_csp_edge_blk_p(V, Cfg, B)),
                    case ((K =:= 0) andalso (al_wrap((Pe - 2)) > Ps)) of
                        true ->
                            P2 = al_at(V, al_wrap((Pe - 3))),
                            case ((al_car(P2) =:= 'and-bm') andalso
                                (xav_i1(P2) =:= R_1) andalso
                                al_truthy(fixnump(xav_i2(P2))) andalso
                                (xav_i3(P2) =:= 0) andalso
                                (xav_i4(P2) =:= 2)) of
                                true -> xav_a64_csp_refine_tag0_pair(S1_1, V, Ps, al_wrap((Pe - 3)), xav_i2(P2), Gcs);
                                false -> S1_1
                            end;
                        false -> S1_1
                    end;
                    false -> case ((al_car(Prev_1) =:= 'tst-bm') andalso
                        al_truthy(fixnump(xav_i1(Prev_1))) andalso
                        (xav_i2(Prev_1) =:= 0) andalso
                        (xav_i3(Prev_1) =:= 2) andalso
                        ((al_truthy(Taken) andalso (Cc =:= "eq")) orelse (al_truthy(Fall) andalso (Cc =:= "ne")))) of
                        true -> xav_a64_csp_refine_tag0_pair(St, V, Ps, al_wrap((Pe - 2)), xav_i1(Prev_1), Gcs);
                        false -> St
                    end
                end;
                false -> St
            end
        end
    end.

%% True when AIR block `bid` is a pure trap block (terminator is `trap`).
% local
% -spec xav_a64_csp_trap_blk_p(list(), integer()) -> boolean().
xav_a64_csp_trap_blk_p(Af, Bid) ->
    B = al_at(al_at(Af, 10), Bid),
    Term = al_at(B, 4),
    ((is_list(Term) andalso Term =/= []) andalso (al_nth(1, Term) =:= "trap")).

%% Find the single source variable of `(l.eq (l.and (l.val.bits X) (i 7)) (i 0))` defining `cond-nm` in block `b`, or nil.
% local
% -spec xav_a64_csp_fix_guard_var(list(), string(), string()) -> any().
xav_a64_csp_fix_guard_var(B, CondNm, WantOp) ->
    Defs = xav_list_fold(
        fun(M, Pi) -> case (al_pairp(al_nth(0, Pi)) andalso al_pairp(al_car(al_nth(0, Pi)))) of
                true -> al_put(M, al_car(al_car(al_nth(0, Pi))), Pi);
                false -> M
            end end,
        #{},
        al_at(B, 3)
    ),
    P1 = al_map_get_or(Defs, CondNm, nil),
    case ((is_list(P1) andalso P1 =/= []) andalso
        (al_nth(1, P1) =:= WantOp) andalso
        (xav_list_len(al_nth(2, P1)) =:= 2) andalso
        is_atom(al_nth(0, al_nth(2, P1))) andalso
        (al_nth(1, al_nth(2, P1)) =:= [i, 0])) of
        true ->
            P2 = al_map_get_or(Defs, al_str(al_nth(0, al_nth(2, P1))), nil),
            case ((is_list(P2) andalso P2 =/= []) andalso
                (al_nth(1, P2) =:= "l.and") andalso
                (xav_list_len(al_nth(2, P2)) =:= 2) andalso
                is_atom(al_nth(0, al_nth(2, P2))) andalso
                (al_nth(1, al_nth(2, P2)) =:= [i, 7])) of
                true ->
                    P3 = al_map_get_or(Defs, al_str(al_nth(0, al_nth(2, P2))), nil),
                    case ((is_list(P3) andalso P3 =/= []) andalso
                        (al_nth(1, P3) =:= "l.val.bits") andalso
                        (xav_list_len(al_nth(2, P3)) =:= 1) andalso
                        is_atom(al_nth(0, al_nth(2, P3)))) of
                        true -> al_str(al_nth(0, al_nth(2, P3)));
                        false -> al_str(al_nth(0, al_nth(2, P2)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Walk the straight-line dominator guard chain from block `bid` (at most `fuel` steps) and mark every value proven
%% `(X & 7) == 0` by a trap guard as `b1` (pointer-free fixnum) in `m`.
% local
% -spec xav_a64_csp_entry_fix_names(list(), map(), integer(), integer(), map()) -> map().
xav_a64_csp_entry_fix_names(Af, Eqv, Bid, Fuel, M) ->
    case ((Fuel =< 0) orelse (Bid < 0) orelse (Bid >= al_at(Af, 6))) of
        true -> M;
        false ->
            B = al_at(al_at(Af, 10), Bid),
            Term = al_at(B, 4),
            Es = al_at(al_at(Af, 7), Bid),
            case ((is_list(Term) andalso Term =/= []) andalso
                (al_nth(1, Term) =:= "br") andalso
                (xav_list_len(Es) =:= 2) andalso
                al_pairp(al_nth(2, Term)) andalso
                is_atom(al_nth(0, al_nth(2, Term)))) of
                true ->
                    T0 = al_car(al_nth(0, Es)),
                    T1 = al_car(al_nth(1, Es)),
                    Cn = al_str(al_nth(0, al_nth(2, Term))),
                    case (al_truthy(xav_a64_csp_trap_blk_p(Af, T1)) andalso
                        (not al_truthy(xav_a64_csp_trap_blk_p(Af, T0)))) of
                        true -> V = xav_a64_csp_fix_guard_var(B, Cn, "l.eq"),
                        xav_a64_csp_entry_fix_names(
                            Af,
                            Eqv,
                            T0,
                            al_wrap((Fuel - 1)),
                            case is_list(V) of
                                true -> al_put(M, xav_a64_csp_root(Eqv, V, 16), tag0);
                                false -> M
                            end
                        );
                        false -> case (al_truthy(xav_a64_csp_trap_blk_p(Af, T0)) andalso
                            (not al_truthy(xav_a64_csp_trap_blk_p(Af, T1)))) of
                            true -> V_1 = xav_a64_csp_fix_guard_var(B, Cn, "l.ne"),
                            xav_a64_csp_entry_fix_names(
                                Af,
                                Eqv,
                                T1,
                                al_wrap((Fuel - 1)),
                                case is_list(V_1) of
                                    true -> al_put(M, xav_a64_csp_root(Eqv, V_1, 16), tag0);
                                    false -> M
                                end
                            );
                            false -> M
                        end
                    end;
                false -> M
            end
    end.

%% Token of `(csel rd rn rm cc)` from operand tokens `a` and `b` (depth-1 `csel` token only when at least one operand
%% carries a value name, else `tjoin` so loop fixpoints cannot oscillate).
% local
% -spec xav_a64_csp_csel_tok(any(), any(), map()) -> any().
xav_a64_csp_csel_tok(A, B, Gcs) ->
    case (al_truthy(xav_a64_csp_frame_tok_p(A)) orelse al_truthy(xav_a64_csp_frame_tok_p(B))) of
        true -> fpu;
        false -> case (al_truthy(xav_a64_csp_tc_tok_p(A)) orelse al_truthy(xav_a64_csp_tc_tok_p(B))) of
            true -> tcu;
            false -> case ((A =:= clob) orelse (B =:= clob)) of
                true -> clob;
                false -> case ((A =:= stale) orelse (B =:= stale)) of
                    true -> stale;
                    false -> case (A =:= B) of
                        true -> A;
                        false -> case (((is_list(A) andalso A =/= []) andalso (al_car(A) =:= csel)) orelse
                            ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= csel))) of
                            true -> xav_a64_csp_tjoin(A, B, Gcs);
                            false -> case (al_pairp(xav_a64_csp_tnames(A)) orelse al_pairp(xav_a64_csp_tnames(B))) of
                                true -> [csel, A, B];
                                false -> xav_a64_csp_tjoin(A, B, Gcs)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Def-map entries for `dup` ranges (and shrink-wrapped loop-header copies of `[4, pp)`) that copy a single-result
%% `l.load (type val)` instruction: the copied `ldur-x`/`ldr-x` defines a weak token of the AIR load's destination so
%% joins with the hot path preserve GC-safety.
% local
% -spec xav_a64_csp_dup_val_defs(list(), list(), list(), map(), map(), integer(), integer()) -> map().
xav_a64_csp_dup_val_defs(Af, V, Ov, Eqv, Dm, J, N) ->
    Dm1 = xav_a64_csp_dup_val_defs_loop(Af, V, Ov, Eqv, Dm, J, N),
    xav_a64_csp_sw_val_defs(Af, V, Dm1, N).

%% Loop of xav-a64-csp-dup-val-defs over `dup` ranges in v[j, n).
% local
% -spec xav_a64_csp_dup_val_defs_loop(list(), list(), list(), map(), map(), integer(), integer()) -> map().
xav_a64_csp_dup_val_defs_loop(Af, V, Ov, Eqv, Dm, J, N) ->
    case (J >= N) of
        true -> Dm;
        false ->
            Ow = al_at(Ov, J),
            Ins = al_at(V, J),
            Pi = case ((is_tuple(Ow) andalso element(1, Ow) =:= al_vec) andalso
                (al_at(Ow, 2) =:= "dup") andalso
                al_truthy(member(al_car(Ins), ['ldur-x', 'ldr-x']))) of
                true -> xav_a64_csp_air_ins(Af, al_at(Ow, 0), al_at(Ow, 1));
                false -> nil
            end,
            xav_a64_csp_dup_val_defs_loop(
                Af,
                V,
                Ov,
                Eqv,
                case ((is_list(Pi) andalso Pi =/= []) andalso
                    (al_nth(1, Pi) =:= "l.load") andalso
                    al_pairp(al_nth(0, Pi)) andalso
                    al_null(al_cdr(al_nth(0, Pi))) andalso
                    (al_cdr(al_car(al_nth(0, Pi))) =:= "val") andalso
                    al_truthy(fixnump(xav_i1(Ins))) andalso
                    (xav_i1(Ins) >= 0) andalso
                    (xav_i1(Ins) < 31) andalso
                    (not maps:is_key(J, Dm))) of
                    true ->
                        Rt = xav_a64_csp_root(Eqv, al_car(al_car(al_nth(0, Pi))), 16),
                        al_put(Dm, J, [[al_cons(w, Rt) | [xav_i1(Ins)]]]);
                    false -> Dm
                end,
                al_wrap((J + 1)),
                N
            )
    end.

%% Index of the first `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
% local
% -spec xav_a64_csp_find_push(list(), integer(), integer()) -> integer().
xav_a64_csp_find_push(V, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(V, I) =:= ['stp-pre', 29, 30, 31, -2]) of
            true -> I;
            false -> xav_a64_csp_find_push(V, al_wrap((I + 1)), N)
        end
    end.

%% Index of the first unconditional `(b L)` in v[i, hi), or -1.
% local
% -spec xav_a64_csp_find_b(list(), integer(), integer()) -> integer().
xav_a64_csp_find_b(V, I, Hi) ->
    case (I >= Hi) of
        true -> -1;
        false -> case (al_car(al_at(V, I)) =:= b) of
            true -> I;
            false -> xav_a64_csp_find_b(V, al_wrap((I + 1)), Hi)
        end
    end.

%% Index of `(lbl L)` in v[i, n), or -1.
% local
% -spec xav_a64_csp_find_lbl(list(), integer(), integer(), any()) -> integer().
xav_a64_csp_find_lbl(V, I, N, Lbl) ->
    case (I >= N) of
        true -> -1;
        false -> case ((al_car(al_at(V, I)) =:= lbl) andalso (xav_i1(al_at(V, I)) =:= Lbl)) of
            true -> I;
            false -> xav_a64_csp_find_lbl(V, al_wrap((I + 1)), N, Lbl)
        end
    end.

%% Map `offset -> val-root-name` for every `val`-anchored `(ldur-x r base off)` in the shrink-wrap prefix v[i, pp).
% local
% -spec xav_a64_csp_sw_prefix_loads(list(), list(), map(), integer(), integer(), map()) -> map().
xav_a64_csp_sw_prefix_loads(Af, V, Dm, I, Pp, M) ->
    case (I >= Pp) of
        true -> M;
        false ->
            Ins = al_at(V, I),
            Ws = al_map_get_or(Dm, I, nil),
            Vt = al_at(Af, 3),
            xav_a64_csp_sw_prefix_loads(
                Af,
                V,
                Dm,
                al_wrap((I + 1)),
                Pp,
                case ((al_car(Ins) =:= 'ldur-x') andalso
                    al_truthy(fixnump(xav_i3(Ins))) andalso
                    (is_list(Ws) andalso Ws =/= []) andalso
                    al_pairp(al_car(al_car(Ws))) andalso
                    (al_map_get_or(Vt, al_cdr(al_car(al_car(Ws))), "") =:= "val")) of
                    true -> al_put(M, xav_i3(Ins), al_cdr(al_car(al_car(Ws))));
                    false -> M
                end
            )
    end.

%% Bind unanchored `(ldur-x r base off)` instructions in a shrink-wrapped loop header v[i, ji) whose offset matches a
%% `val`-anchored load in `[4, pp)` (the loop header is a shrink-wrap copy of `[4, pp)` jumping into `join_lbl`).
% local
% -spec xav_a64_csp_sw_hdr_loads(list(), map(), map(), integer(), integer()) -> map().
xav_a64_csp_sw_hdr_loads(V, Om, Dm, I, Ji) ->
    case (I >= Ji) of
        true -> Dm;
        false ->
            Ins = al_at(V, I),
            Rt = case ((al_car(Ins) =:= 'ldur-x') andalso
                al_truthy(fixnump(xav_i3(Ins))) andalso
                (not maps:is_key(I, Dm)) andalso
                al_truthy(fixnump(xav_i1(Ins))) andalso
                (xav_i1(Ins) >= 0) andalso
                (xav_i1(Ins) < 31)) of
                true -> al_map_get_or(Om, xav_i3(Ins), nil);
                false -> nil
            end,
            xav_a64_csp_sw_hdr_loads(
                V,
                Om,
                case is_list(Rt) of
                    true -> al_put(Dm, I, [[al_cons(w, Rt) | [xav_i1(Ins)]]]);
                    false -> Dm
                end,
                al_wrap((I + 1)),
                Ji
            )
    end.

%% Add weak `val` defs symmetrically between the shrink-wrap prefix `[4, pp)` and loop-header copy `[bi+1, ji)`.
% local
% -spec xav_a64_csp_sw_val_defs(list(), list(), map(), integer()) -> map().
xav_a64_csp_sw_val_defs(Af, V, Dm, N) ->
    Pp = xav_a64_csp_find_push(V, 0, N),
    case (Pp =< 4) of
        true -> Dm;
        false ->
            Bi = xav_a64_csp_find_b(
                V,
                Pp,
                case (al_wrap((Pp + 100)) < N) of
                    true -> al_wrap((Pp + 100));
                    false -> N
                end
            ),
            Ji = case (Bi >= 0) of
                true -> xav_a64_csp_find_lbl(V, al_wrap((Bi + 1)), N, xav_i1(al_at(V, Bi)));
                false -> -1
            end,
            case ((Bi >= 0) andalso (Ji > al_wrap((Bi + 1))) andalso (al_wrap((Ji - Bi)) < 256)) of
                true ->
                    Om1 = xav_a64_csp_sw_prefix_loads(Af, V, Dm, 4, Pp, #{}),
                    Om2 = xav_a64_csp_sw_prefix_loads(Af, V, Dm, al_wrap((Bi + 1)), Ji, #{}),
                    Dm1 = case (al_len(Om1) > 0) of
                        true -> xav_a64_csp_sw_hdr_loads(V, Om1, Dm, al_wrap((Bi + 1)), Ji);
                        false -> Dm
                    end,
                    case (al_len(Om2) > 0) of
                        true -> xav_a64_csp_sw_hdr_loads(V, Om2, Dm1, 4, Pp);
                        false -> Dm1
                    end;
                false -> Dm
            end
    end.

%% Collect all rename chains from block `x` to `bid` (both direct edges and paths through codeless/0-inst blocks):
%% fast path when `x` has a direct edge to `bid` (instant `nil` when `bid` has no params; 1-hop codeless check else),
%% else BFS up to 16 visits.
% local
% -spec xav_a64_csp_edge_paths(list(), integer(), integer()) -> any().
xav_a64_csp_edge_paths(Ax, X, Bid) ->
    Af = al_at(Ax, 0),
    Es = al_at(al_at(Af, 7), X),
    Hit = xav_a64_csp_alist(Bid, Es),
    Bps = al_at(al_at(al_at(Af, 10), Bid), 2),
    case ((is_list(Hit) andalso Hit =/= []) andalso (Bps =:= nil orelse Bps =:= [])) of
        true -> [nil];
        false -> case (is_list(Hit) andalso Hit =/= []) of
            true -> D1 = [xav_a64_csp_edges_ren(Ax, Es, Bid)],
            Found = xav_list_fold(
                fun(Acc, E2) -> U = al_car(E2),
                    case ((U =:= Bid) orelse
                        (not (al_truthy(xav_a64_csp_codeless_p(Ax, U, 0)) orelse
                            (al_len(al_at(al_at(al_at(Af, 10), U), 6)) =:= 0)))) of
                        true -> Acc;
                        false ->
                            Es2 = al_at(al_at(Af, 7), U),
                            case al_pairp(xav_a64_csp_alist(Bid, Es2)) of
                                true -> al_cons([xav_a64_csp_edges_ren(Ax, Es, U), xav_a64_csp_edges_ren(Ax, Es2, Bid)], Acc);
                                false -> Acc
                            end
                    end end,
                [D1],
                Es
            ),
            case al_null(al_cdr(Found)) of
                true -> D1;
                false -> [xav_a64_csp_merge_ren_chains(Found, nil)]
            end;
            false -> Found0 = xav_a64_csp_edge_bfs_all(Ax, Bid, [X], nil, al_put(#{}, X, [-1]), 0, nil, nil),
            Found_1 = case (Found0 =:= nil orelse Found0 =:= []) of
                true -> xav_a64_csp_edge_bfs_all(Ax, Bid, [X], nil, al_put(#{}, X, [-1]), 0, nil, true);
                false -> Found0
            end,
            case (Found_1 =:= nil orelse Found_1 =:= []) of
                true -> none;
                false -> case al_null(al_cdr(Found_1)) of
                    true -> al_car(Found_1);
                    false -> [xav_a64_csp_merge_ren_chains(Found_1, nil)]
                end
            end
        end
    end.

%% True when AIR block `u` is a pure branch-only block (only pure comparison/bit-test/const ops and `br`/`jump`
%% terminator) that jump-threading can legally skip on an edge.
% local
% -spec xav_a64_csp_pure_br_blk_p(list(), integer()) -> boolean().
xav_a64_csp_pure_br_blk_p(Af, U) ->
    B = al_at(al_at(Af, 10), U),
    Term = al_at(B, 4),
    case (is_list(Term) andalso Term =/= []) of
        true ->
            case al_truthy(member(al_nth(1, Term), ["br", "jump"])) of
                true ->
                    xav_list_fold(
                        fun(Ok, Pi) -> case al_truthy(Ok) of
                                true ->
                                    member(
                                        al_nth(1, Pi),
                                        [
                                            "l.val.bits",
                                            "l.fix.word",
                                            "l.and",
                                            "l.or",
                                            "l.xor",
                                            "l.eq",
                                            "l.ne",
                                            "l.lt",
                                            "l.le",
                                            "l.gt",
                                            "l.ge",
                                            "l.ult",
                                            "l.ule",
                                            "l.ugt",
                                            "l.uge",
                                            "h.is",
                                            "h.const"
                                        ]
                                    );
                                false -> nil
                            end end,
                        true,
                        al_at(B, 3)
                    );
                false -> nil
            end;
        false -> nil
    end.

%% BFS collecting all paths from `cur` to `bid` through codeless (or when `br-ok`, pure branch-only) blocks onto `acc`.
% local
% -spec xav_a64_csp_edge_bfs_all(list(), integer(), list(), list(), map(), integer(), list(), boolean()) -> list().
xav_a64_csp_edge_bfs_all(Ax, Bid, Cur, Nxt, Par, K, Acc, BrOk) ->
    case ((Cur =:= nil orelse Cur =:= []) andalso (Nxt =:= nil orelse Nxt =:= [])) of
        true -> Acc;
        false -> case (Cur =:= nil orelse Cur =:= []) of
            true -> xav_a64_csp_edge_bfs_all(Ax, Bid, lists:reverse(Nxt), nil, Par, K, Acc, BrOk);
            false -> case (K > case al_truthy(BrOk) of
                true -> 8;
                false -> 16
            end) of
                true -> Acc;
                false -> Af = al_at(Ax, 0),
                U = al_car(Cur),
                Es = al_at(al_at(Af, 7), U),
                Hit = xav_a64_csp_alist(Bid, Es),
                Acc1 = case (is_list(Hit) andalso Hit =/= []) of
                    true -> al_cons(xav_a64_csp_edge_chain(Ax, Par, U, [xav_a64_csp_edges_ren(Ax, Es, Bid)]), Acc);
                    false -> Acc
                end,
                R = xav_list_fold(
                    fun(A, E2) -> V2 = al_car(E2),
                        case ((V2 =:= Bid) orelse
                            maps:is_key(V2, al_car(A)) orelse
                            (not (al_truthy(xav_a64_csp_codeless_p(Ax, V2, 0)) orelse
                                (al_len(al_at(al_at(al_at(Af, 10), V2), 6)) =:= 0) orelse
                                (al_truthy(BrOk) andalso
                                    al_pairp(al_at(al_at(al_at(Af, 10), V2), 2)) andalso
                                    al_truthy(xav_a64_csp_pure_br_blk_p(Af, V2)))))) of
                            true -> A;
                            false -> [al_put(al_car(A), V2, al_cons(U, al_cdr(E2))) | al_cons(V2, al_cdr(A))]
                        end end,
                    al_cons(Par, Nxt),
                    Es
                ),
                xav_a64_csp_edge_bfs_all(Ax, Bid, al_cdr(Cur), al_cdr(R), al_car(R), al_wrap((K + 1)), Acc1, BrOk)
            end
        end
    end.

%% Merge multiple rename chains into one rename alist (keeping both slot-specific and spilled-param pairs, plus
%% `(slot (sel . specs) . to)` carrying the exact edge-argument specs for each slot-bound parameter).
% local
% -spec xav_a64_csp_merge_ren_chains(list(), list()) -> list().
xav_a64_csp_merge_ren_chains(Chains, Acc) ->
    case (Chains =:= nil orelse Chains =:= []) of
        true -> xav_a64_csp_add_sel_pairs(Acc);
        false ->
            LastAl = al_car(lists:reverse(al_car(Chains))),
            xav_a64_csp_merge_ren_chains(al_cdr(Chains), (LastAl ++ Acc))
    end.

%% Attach `(slot (sel . specs) . (w . tp))` to rename alist `al` for each `(slot . tp)` with slot-bound incoming edge
%% arguments, where `specs` lists only the exact `(v . fa)` names and `(k . kw)` constants passed to `tp` across `al`.
% local
% -spec xav_a64_csp_add_sel_pairs(list()) -> list().
xav_a64_csp_add_sel_pairs(Al) ->
    Km = xav_list_fold(
        fun(M, Pr) -> case ((not al_truthy(fixnump(al_car(Pr)))) andalso
                al_pairp(al_car(Pr)) andalso
                (al_car(al_car(Pr)) =:= k) andalso
                al_pairp(al_cdr(Pr))) of
                true ->
                    Tp = al_cdr(al_cdr(Pr)),
                    al_put(M, Tp, al_cons(al_car(Pr), al_map_get_or(M, Tp, nil)));
                false -> M
            end end,
        #{},
        Al
    ),
    Sm = xav_list_fold(
        fun(M_1, Pr_1) -> case (al_truthy(fixnump(al_car(Pr_1))) andalso
                al_pairp(al_car(al_cdr(Pr_1))) andalso
                (al_car(al_car(al_cdr(Pr_1))) =:= v) andalso
                al_pairp(al_cdr(al_cdr(Pr_1)))) of
                true ->
                    K = (al_str(al_car(Pr_1)) ++ ":" ++ al_cdr(al_cdr(al_cdr(Pr_1)))),
                    Cur = al_map_get_or(M_1, K, [al_car(Pr_1), al_cdr(al_cdr(al_cdr(Pr_1))), nil]),
                    al_put(M_1, K, [al_nth(0, Cur), al_nth(1, Cur), al_cons(al_car(al_cdr(Pr_1)), al_nth(2, Cur))]);
                false -> M_1
            end end,
        #{},
        Al
    ),
    al_map_fold(fun(Acc, _K, Ent) -> Specs = (al_nth(2, Ent) ++ al_map_get_or(Km, al_nth(1, Ent), nil)),
    case (is_list(Specs) andalso Specs =/= []) of
        true -> al_cons([al_nth(0, Ent) | [al_cons(sel, Specs) | al_cons(w, al_nth(1, Ent))]], Acc);
        false -> Acc
    end end, Al, Sm).

%% True when `x` is a `(csel op1 op2)` whose two operands each match an edge argument spec in `specs`
%% (`(v . nm)` by token name or `(k . kw)` by exact constant).
% local
% -spec xav_a64_csp_sel_match_p(any(), list(), map()) -> boolean().
xav_a64_csp_sel_match_p(X, Specs, Gcs) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case (al_car(X) =:= csel) of
                true ->
                    case al_truthy(xav_a64_csp_sel_op_ok_p(al_nth(1, X), Specs, Gcs)) of
                        true ->
                            xav_a64_csp_sel_op_ok_p(al_nth(2, X), Specs, Gcs);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when operand token `op` matches some `(v . nm)` or `(k . kw)` spec in `specs` (`tag0` matches only `tag0` specs).
% local
% -spec xav_a64_csp_sel_op_ok_p(any(), list(), map()) -> boolean().
xav_a64_csp_sel_op_ok_p(Op, Specs, Gcs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Specs)) =:= v) andalso
            (al_truthy(xav_a64_csp_tok_has_p(Op, al_cdr(al_car(Specs)))) orelse
                ((Op =:= tag0) andalso (al_map_get_or(Gcs, al_cdr(al_car(Specs)), nil) =:= tag0)))) of
            true -> true;
            false -> case ((al_car(al_car(Specs)) =:= k) andalso (Op =:= al_car(Specs))) of
                true -> true;
                false -> xav_a64_csp_sel_op_ok_p(Op, al_cdr(Specs), Gcs)
            end
        end
    end.

%% True when token `x` is a derived-pointer token (`dp` or `(dp . N)`).
% local
% -spec xav_a64_csp_dp_tok_p(any()) -> boolean().
xav_a64_csp_dp_tok_p(X) ->
    ((X =:= dp) orelse ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= dp))).

%% True when token `x` can hold a GC-managed heap pointer (or a pointer derived from one).
% local
% -spec xav_a64_csp_ptr_src_p(any(), any(), map()) -> boolean().
xav_a64_csp_ptr_src_p(X, Vt, Gcs) ->
    case ((X =:= gcok) orelse (X =:= eroot) orelse al_truthy(xav_a64_csp_dp_tok_p(X))) of
        true -> true;
        false -> case ((is_list(X) andalso X =/= []) andalso
            (al_car(X) =:= e) andalso
            (al_cdr(X) >= 19) andalso
            (al_cdr(X) =< 22)) of
            true -> true;
            false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= csel)) of
                true -> case xav_a64_csp_ptr_src_p(al_nth(1, X), Vt, Gcs) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xav_a64_csp_ptr_src_p(al_nth(2, X), Vt, Gcs)
                end;
                false -> case (al_pairp(xav_a64_csp_tnames(X)) andalso (not (al_car(X) =:= f0))) of
                    true -> case is_map(Vt) of
                        true ->
                            xav_list_fold(
                                fun(Acc, Nm) -> G = al_map_get_or(Gcs, Nm, nil),
                                    case Acc of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            ((G =:= true) orelse
                                                ((al_map_get_or(Vt, Nm, "val") =:= "val") andalso (not al_truthy(member(G, [b1, tag0])))))
                                    end end,
                                nil,
                                xav_a64_csp_tnames(X)
                            );
                        false -> (not al_truthy(xav_a64_csp_fxk_p(X, Gcs)))
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when joining `x` with an unknown/non-GC-safe token must preserve pointer staleness as `dp`.
% local
% -spec xav_a64_csp_dp_join_p(any(), map()) -> boolean().
xav_a64_csp_dp_join_p(X, Gcs) ->
    case ((X =:= gcok) orelse (X =:= eroot) orelse al_truthy(xav_a64_csp_dp_tok_p(X))) of
        true -> true;
        false -> case ((is_list(X) andalso X =/= []) andalso
            (al_car(X) =:= e) andalso
            (al_cdr(X) >= 19) andalso
            (al_cdr(X) =< 22)) of
            true -> true;
            false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= csel)) of
                true -> case xav_a64_csp_dp_join_p(al_nth(1, X), Gcs) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xav_a64_csp_dp_join_p(al_nth(2, X), Gcs)
                end;
                false -> case al_pairp(xav_a64_csp_tnames(X)) of
                    true -> case (not (al_car(X) =:= f0)) of
                        true ->
                            xav_list_fold(
                                fun(Acc, Nm) -> case Acc of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            (al_map_get_or(Gcs, Nm, nil) =:= true)
                                    end end,
                                nil,
                                xav_a64_csp_tnames(X)
                            );
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when any GPR in bitmask `m` (from `r`) holds a pointer-bearing token in `st`.
% local
% -spec xav_a64_csp_mask_ptr_p(list(), integer(), integer(), any(), map()) -> boolean().
xav_a64_csp_mask_ptr_p(St, M, R, Vt, Gcs) ->
    case ((R >= 31) orelse (M =:= 0)) of
        true -> nil;
        false -> case ((not ((M band xav_bit(R)) =:= 0)) andalso
            al_truthy(xav_a64_csp_ptr_src_p(al_at(St, R), Vt, Gcs))) of
            true -> true;
            false -> xav_a64_csp_mask_ptr_p(St, M, al_wrap((R + 1)), Vt, Gcs)
        end
    end.

%% True when any FP/SIMD register in bitmask `m` (from `r`) holds a pointer-bearing or stale token in `st`.
% local
% -spec xav_a64_csp_fp_mask_ptr_p(list(), integer(), integer(), any(), map()) -> boolean().
xav_a64_csp_fp_mask_ptr_p(St, M, R, Vt, Gcs) ->
    case ((R >= 32) orelse (M =:= 0)) of
        true -> nil;
        false -> case ((not ((M band xav_bit(R)) =:= 0)) andalso
            al_truthy(begin
                T1 = al_at(St, al_wrap((32 + R))),
                case (T1 =:= stale) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xav_a64_csp_ptr_src_p(T1, Vt, Gcs)
                end
            end)) of
            true -> true;
            false -> xav_a64_csp_fp_mask_ptr_p(St, M, al_wrap((R + 1)), Vt, Gcs)
        end
    end.

%% Token a Q store writes into each word: a vector constant keeps it, stale stays stale, pointer-bearing words become
%% derived pointers `(dp . N)`, else fresh.
% local
% -spec xav_a64_csp_qtok(any(), any(), any(), map()) -> any().
xav_a64_csp_qtok(Q, Fr, Vt, Gcs) ->
    case ((is_list(Q) andalso Q =/= []) andalso (al_car(Q) =:= k)) of
        true -> Q;
        false -> case (Q =:= stale) of
            true -> stale;
            false -> case al_truthy(xav_a64_csp_ptr_src_p(Q, Vt, Gcs)) of
                true -> al_cons(dp, al_cdr(Fr));
                false -> Fr
            end
        end
    end.

%% Token kind (`stale`, `dp`, or nil) for a non-8B frame load of bytes [lo, hi) overlapping tracked 8B words in `fm`.
% local
% -spec xav_a64_csp_load_ov_tok(map(), integer(), integer(), any(), map()) -> any().
xav_a64_csp_load_ov_tok(Fm, Lo, Hi, Vt, Gcs) ->
    al_map_fold(fun(Acc, K, T1) -> case (Acc =:= stale) of
        true -> stale;
        false -> case ((K < Hi) andalso (al_wrap((K + 8)) > Lo)) of
            true -> case (T1 =:= stale) of
                true -> stale;
                false -> case al_truthy(xav_a64_csp_ptr_src_p(T1, Vt, Gcs)) of
                    true -> dp;
                    false -> Acc
                end
            end;
            false -> Acc
        end
    end end, nil, Fm).

%% State after load `ins` at `j` through a frame base of offset `o`: 8-byte X and D loads copy their word's token;
%% non-8B frame loads overlapping a stale or pointer-bearing tracked frame word propagate `stale` or `(dp . j)`, else fresh.
% local
% -spec xav_a64_csp_step_load(list(), list(), integer(), integer(), list()) -> list().
xav_a64_csp_step_load(St, Ins, J, O, Cx) ->
    Op = al_car(Ins),
    Ls = xav_a64_csp_load_span(Ins),
    W = al_wrap((O + al_car(al_cdr(Ls)))),
    Wt = fun(K) -> al_map_get_or(al_at(St, 64), K, case (K >= 16) of
    true -> [f, J, 0];
    false -> al_at(St, 65)
end) end,
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x' -> xav_a64_csp_gset(St, xav_i1(Ins), Wt(W));
        AlCase_2 when AlCase_2 =:= 'ldur-d'; AlCase_2 =:= 'ldr-d' -> al_put(St, al_wrap((32 + xav_i1(Ins))), Wt(W));
        'ldp-off' -> xav_a64_csp_gset(xav_a64_csp_gset(St, xav_i1(Ins), Wt(W)), xav_i2(Ins), Wt(al_wrap((W + 8))));
        'ldp-d-off' -> al_put(al_put(St, al_wrap((32 + xav_i1(Ins))), Wt(W)), al_wrap((32 + xav_i2(Ins))), Wt(al_wrap((W + 8))));
        _ -> Wm = xav_a64_gpr_write_mask(Ins),
        Fm = xav_a64_fp_dest_mask(Ins),
        Ov = xav_a64_csp_load_ov_tok(
            al_at(St, 64),
            W,
            al_wrap((W + al_cdr(al_cdr(Ls)))),
            al_at(Cx, 2),
            al_at(Cx, 6)
        ),
        case (Ov =:= stale) of
            true -> xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(St, Wm, 0, 31, 0, stale), Fm, 0, 32, 32, stale);
            false -> xav_a64_csp_write_fresh(St, Wm, Fm, J, 0, (Ov =:= dp))
        end
    end.

%% True when `ins` provably extracts only small non-pointer scalar bits (low <=8-bit mask/bitfield, `clz`, or `crc32c*`).
% local
% -spec xav_a64_csp_non_ptr_op_p(list()) -> boolean().
xav_a64_csp_non_ptr_op_p(Ins) ->
    Op = al_car(Ins),
    case al_truthy(member(Op, [clz, crc32cb, crc32ch, crc32cw, crc32cx])) of
        true -> true;
        false -> case al_truthy(member(Op, ['and-bm', 'and-bm0'])) of
            true -> case (xav_i3(Ins) =:= 0) of
                true ->
                    case al_truthy(fixnump(xav_i4(Ins))) of
                        true ->
                            ((xav_i4(Ins) >= 0) andalso (xav_i4(Ins) =< 7));
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case al_truthy(member(Op, [ubfm, sbfm])) of
                true -> case al_truthy(fixnump(xav_i3(Ins))) of
                    true ->
                        case al_truthy(fixnump(xav_i4(Ins))) of
                            true ->
                                ((xav_i3(Ins) =< xav_i4(Ins)) andalso (al_wrap((xav_i4(Ins) - xav_i3(Ins))) =< 7));
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Stale any explicit ALU-derived pointer `(dp . N)` in root registers `[r, e)` at a safepoint.
% local
% -spec xav_a64_csp_stale_dp_regs(list(), integer(), integer()) -> list().
xav_a64_csp_stale_dp_regs(St, R, E) ->
    case (R >= E) of
        true -> St;
        false -> case (al_pairp(al_at(St, R)) andalso (al_car(al_at(St, R)) =:= dp)) of
            true -> xav_a64_csp_stale_dp_regs(al_put(St, R, stale), al_wrap((R + 1)), E);
            false -> xav_a64_csp_stale_dp_regs(St, al_wrap((R + 1)), E)
        end
    end.

%% True when token `x` can hold a GC-managed heap pointer that becomes stale if kept outside roots/GC slots across a
%% safepoint (`gcok`, entry root `(e . 19..22)`, a derived pointer `dp`/`(dp . N)`, a `val` token, or a `csel` with any
%% such operand).
% local
% -spec xav_a64_csp_stale_tok_p(any(), map(), map()) -> boolean().
xav_a64_csp_stale_tok_p(X, Vt, Raw) ->
    case ((X =:= gcok) orelse (X =:= eroot) orelse al_truthy(xav_a64_csp_dp_tok_p(X))) of
        true -> true;
        false -> case ((is_list(X) andalso X =/= []) andalso
            (al_car(X) =:= e) andalso
            (al_cdr(X) >= 19) andalso
            (al_cdr(X) =< 22)) of
            true -> true;
            false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= csel)) of
                true -> case xav_a64_csp_stale_tok_p(al_nth(1, X), Vt, Raw) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xav_a64_csp_stale_tok_p(al_nth(2, X), Vt, Raw)
                end;
                false -> xav_a64_csp_val_tok_p(X, Vt, Raw)
            end
        end
    end.

%% Map of label ids defined inside `v[k, ce)` to their instruction index, so cold-tail exit reachability resolves
%% internal forward and backward branches.
% local
% -spec xav_a64_csp_cold_lbls(list(), integer(), integer(), map()) -> map().
xav_a64_csp_cold_lbls(V, K, Ce, M) ->
    case (K >= Ce) of
        true -> M;
        false -> case (al_car(al_at(V, K)) =:= lbl) of
            true -> xav_a64_csp_cold_lbls(V, al_wrap((K + 1)), Ce, al_put(M, xav_i1(al_at(V, K)), K));
            false -> xav_a64_csp_cold_lbls(V, al_wrap((K + 1)), Ce, M)
        end
    end.

%% Worklist reachability over cold tail `v[j+1, ce)` after a cold safepoint: attaches an `avail` watch for `res-live`
%% at every reachable exiting branch (`b`/`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` outside `[j+1, ce)`), `ret`, `br`, and on
%% fallthrough past `ce - 1`, following internal branches in `il` in either direction.
% local
% -spec xav_a64_csp_cold_exits(list(), integer(), map(), list(), map(), list(), map()) -> map().
xav_a64_csp_cold_exits(V, Ce, Il, Wl, Vis, ResLive, W) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> W;
        false ->
            K = al_car(Wl),
            Rest = al_cdr(Wl),
            case (K >= Ce) of
                true -> Wk = al_wrap((-2 - al_wrap((Ce - 1)))),
                xav_a64_csp_cold_exits(
                    V,
                    Ce,
                    Il,
                    Rest,
                    al_put(Vis, Ce, true),
                    ResLive,
                    case maps:is_key(Ce, Vis) of
                        true -> W;
                        false -> al_put(W, Wk, al_cons(al_cons(avail, ResLive), al_map_get_or(W, Wk, nil)))
                    end
                );
                false -> case maps:is_key(K, Vis) of
                    true -> xav_a64_csp_cold_exits(V, Ce, Il, Rest, Vis, ResLive, W);
                    false -> Ins = al_at(V, K),
                    Op = al_car(Ins),
                    Vis1 = al_put(Vis, K, true),
                    case (Op =:= brk) of
                        true -> xav_a64_csp_cold_exits(V, Ce, Il, Rest, Vis1, ResLive, W);
                        false -> case al_truthy(member(Op, [ret, br])) of
                            true -> xav_a64_csp_cold_exits(
                                V,
                                Ce,
                                Il,
                                Rest,
                                Vis1,
                                ResLive,
                                al_put(W, K, al_cons(al_cons(avail, ResLive), al_map_get_or(W, K, nil)))
                            );
                            false -> case al_truthy(xav_a64_csp_br_p(Ins)) of
                                true -> Tgt = xav_a64_csp_br_tgt(Ins),
                                IntP = ((not (Tgt =:= nil orelse Tgt =:= [])) andalso maps:is_key(Tgt, Il)),
                                Wl1 = case al_truthy(IntP) of
                                    true -> al_cons(maps:get(Tgt, Il, nil), Rest);
                                    false -> Rest
                                end,
                                Wl2 = case al_truthy(xav_a64_csp_uncond_p(Ins)) of
                                    true -> Wl1;
                                    false -> al_cons(al_wrap((K + 1)), Wl1)
                                end,
                                W1 = case al_truthy(IntP) of
                                    true -> W;
                                    false -> al_put(W, K, al_cons(al_cons(avail, ResLive), al_map_get_or(W, K, nil)))
                                end,
                                xav_a64_csp_cold_exits(V, Ce, Il, Wl2, Vis1, ResLive, W1);
                                false -> xav_a64_csp_cold_exits(V, Ce, Il, al_cons(al_wrap((K + 1)), Rest), Vis1, ResLive, W)
                            end
                        end
                    end
                end
            end
    end.

%% Add cold-tail rejoin `avail` watches when safepoint `j` lies inside cold range `(cs ce)` of `(bid, idx)`: every live
%% value in `lc` (plus any live result of `res`) must still be held at every exit/rejoin reachable from `j` in `(j, ce)`.
% local
% -spec xav_a64_csp_cold_watch(list(), map(), integer(), integer(), integer(), list(), list(), list(), list(), integer(), map(), map()) -> map().
xav_a64_csp_cold_watch(V, CmCold, Bid, Idx, J, Lc, Res, Lco, Iv, Ni, Al, W) ->
    Cr = al_map_get_or(CmCold, xav_a64_csp_pk(Bid, Idx), nil),
    case (not ((is_list(Cr) andalso Cr =/= []) andalso (J >= al_nth(0, Cr)) andalso (J < al_nth(1, Cr)))) of
        true -> W;
        false ->
            Ce = al_nth(1, Cr),
            ResLive = xav_list_fold(
                fun(Acc, R) -> case (al_truthy(member(R, Lco)) orelse
                        al_truthy(xav_a64_csp_used_in_blk_p(Iv, al_wrap((Idx + 1)), Ni, Al, R))) of
                        true -> al_cons(R, Acc);
                        false -> Acc
                    end end,
                Lc,
                Res
            ),
            case (ResLive =:= nil orelse ResLive =:= []) of
                true -> W;
                false ->
                    xav_a64_csp_cold_exits(
                        V,
                        Ce,
                        xav_a64_csp_cold_lbls(V, al_wrap((J + 1)), Ce, #{}),
                        [al_wrap((J + 1))],
                        #{},
                        ResLive,
                        W
                    )
            end
    end.

%% True when canonical root `rt` is read by some AIR instruction in `iv[p, ni)`.
% local
% -spec xav_a64_csp_used_in_blk_p(list(), integer(), integer(), map(), string()) -> boolean().
xav_a64_csp_used_in_blk_p(Iv, P, Ni, Al, Rt) ->
    case (P >= Ni) of
        true -> nil;
        false -> case al_truthy(xav_list_fold(
            fun(Hit, Nm) -> case Hit of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (xav_a64_csp_root(Al, Nm, 16) =:= Rt)
                end end,
            nil,
            xav_a64_csp_uses(al_at(Iv, P), nil)
        )) of
            true -> true;
            false -> xav_a64_csp_used_in_blk_p(Iv, al_wrap((P + 1)), Ni, Al, Rt)
        end
    end.

%% True when `specs` contains any `(k . _)` constant edge-argument spec.
% local
% -spec xav_a64_csp_specs_has_k_p(list()) -> boolean().
xav_a64_csp_specs_has_k_p(Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Specs)) andalso (al_car(al_car(Specs)) =:= k)) of
            true -> true;
            false -> xav_a64_csp_specs_has_k_p(al_cdr(Specs))
        end
    end.

%% True when `csel` operand `op` is a definite wrong operand for `specs`: a constant `(k . _)` or a non-`tag0` GC `val`
%% token that does not match any spec in `specs` (ignores imprecise join tokens and `i64`/`tag0` shrink-wrap aliases).
% local
% -spec xav_a64_csp_def_wrong_sel_op_p(any(), list(), map()) -> boolean().
xav_a64_csp_def_wrong_sel_op_p(Op, Specs, Gcs) ->
    case (((is_list(Op) andalso Op =/= []) andalso (al_car(Op) =:= k)) orelse
        (al_pairp(xav_a64_csp_tnames(Op)) andalso
            al_truthy(xav_a64_csp_gc_safe_p(Op, Gcs)) andalso
            (not al_truthy(xav_a64_csp_tag0_p(Op, Gcs))))) of
        true ->
            (not al_truthy(xav_a64_csp_sel_op_ok_p(Op, Specs, Gcs)));
        false -> nil
    end.

%% True when some pure-variable `(sl (sel . specs) . _)` entry in `ch` proves `tok` = `(csel op1 op2)` has a definite
%% wrong operand (constant or non-`tag0` `val` not in `specs`).
% local
% -spec xav_a64_csp_chain_wrong_sel_p(integer(), any(), list(), map()) -> boolean().
xav_a64_csp_chain_wrong_sel_p(Sl, Tok, Ch, Gcs) ->
    case (Ch =:= nil orelse Ch =:= []) of
        true -> nil;
        false -> case al_truthy(xav_a64_csp_pairs_wrong_sel_p(Sl, Tok, al_car(Ch), Gcs)) of
            true -> true;
            false -> xav_a64_csp_chain_wrong_sel_p(Sl, Tok, al_cdr(Ch), Gcs)
        end
    end.

%% True when `pairs` has a pure-variable `(sl (sel . specs) . (w . tp))` entry (where `tp` is a heap-pointer `val` in
%% `gcs`, not `tag0`/`b1`, and `specs` has no `(k . _)`) that proves `tok` = `(csel op1 op2)` has a definite wrong operand.
% local
% -spec xav_a64_csp_pairs_wrong_sel_p(integer(), any(), list(), map()) -> boolean().
xav_a64_csp_pairs_wrong_sel_p(Sl, Tok, Pairs, Gcs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false -> case (al_truthy(fixnump(al_car(al_car(Pairs)))) andalso
            (al_car(al_car(Pairs)) =:= Sl) andalso
            al_pairp(al_car(al_cdr(al_car(Pairs)))) andalso
            (al_car(al_car(al_cdr(al_car(Pairs)))) =:= sel) andalso
            al_pairp(al_cdr(al_cdr(al_car(Pairs)))) andalso
            (al_map_get_or(Gcs, al_cdr(al_cdr(al_cdr(al_car(Pairs)))), nil) =:= true) andalso
            al_truthy(begin
                Specs = al_cdr(al_car(al_cdr(al_car(Pairs)))),
                case (not al_truthy(xav_a64_csp_specs_has_k_p(Specs))) of
                    true ->
                        case (not al_truthy(xav_a64_csp_sel_match_p(Tok, Specs, Gcs))) of
                            true ->
                                case xav_a64_csp_def_wrong_sel_op_p(al_nth(1, Tok), Specs, Gcs) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xav_a64_csp_def_wrong_sel_op_p(al_nth(2, Tok), Specs, Gcs)
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end)) of
            true -> true;
            false -> xav_a64_csp_pairs_wrong_sel_p(Sl, Tok, al_cdr(Pairs), Gcs)
        end
    end.

%% Clobber register `sl` in `r0` when `ins` is `(csel sl ...)` for a pure-variable heap-`val` `(sl (sel . specs) . (w . tp))`
%% merge edge in `ch` and pre-rename `o1[sl]` holds a `(csel ...)` with a definite wrong operand.
% local
% -spec xav_a64_csp_bad_sel_clob_ins(list(), list(), any(), list(), map()) -> list().
xav_a64_csp_bad_sel_clob_ins(O1, R0, Ins, Ch, Gcs) ->
    case ((is_list(Ins) andalso Ins =/= []) andalso
        (al_car(Ins) =:= csel) andalso
        al_truthy(fixnump(xav_i1(Ins))) andalso
        (xav_i1(Ins) >= 0) andalso
        (xav_i1(Ins) < 31)) of
        true ->
            Sl = xav_i1(Ins),
            Tok = al_at(O1, Sl),
            case ((is_list(Tok) andalso Tok =/= []) andalso
                (al_car(Tok) =:= csel) andalso
                al_truthy(xav_a64_csp_chain_wrong_sel_p(Sl, Tok, Ch, Gcs))) of
                true -> al_put(R0, Sl, clob);
                false -> R0
            end;
        false -> R0
    end.

%% Clobber register `sl` in `r0` if predecessor `p`'s last non-branch instruction is a wrong-operand `(csel sl ...)` for
%% a pure-variable heap-`val` merge edge in `ch`.
% local
% -spec xav_a64_csp_bad_sel_clob(list(), list(), list(), list(), integer(), list(), map()) -> list().
xav_a64_csp_bad_sel_clob(O1, R0, V, Cfg, P, Ch, Gcs) ->
    Ps = al_at(al_at(Cfg, 0), P),
    Pe = al_at(al_at(Cfg, 1), P),
    K = case ((Pe > Ps) andalso al_truthy(xav_a64_csp_br_p(al_at(V, al_wrap((Pe - 1)))))) of
        true -> al_wrap((Pe - 2));
        false -> al_wrap((Pe - 1))
    end,
    case (K >= Ps) of
        true -> xav_a64_csp_bad_sel_clob_ins(O1, R0, al_at(V, K), Ch, Gcs);
        false -> R0
    end.

%% Propagate known constant machine words from `cm` to block parameters whose incoming edge arguments all resolve to the
%% exact same fixnum constant `K` (2 sweeps via prebuilt incoming-edge map).
% local
% -spec xav_a64_csp_const_phis(list(), map()) -> map().
xav_a64_csp_const_phis(Af, Cm) ->
    Pm = xav_a64_csp_in_edges_map(al_at(Af, 7), 0, al_at(Af, 6), #{}),
    xav_a64_csp_const_phis_sweep(
        Af,
        Pm,
        xav_a64_csp_const_phis_sweep(Af, Pm, Cm, 0, al_at(Af, 6)),
        0,
        al_at(Af, 6)
    ).

%% One sweep of xav-a64-csp-const-phis over blocks `[bi, nb)`.
% local
% -spec xav_a64_csp_const_phis_sweep(list(), map(), map(), integer(), integer()) -> map().
xav_a64_csp_const_phis_sweep(Af, Pm, Cm, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> Cm;
        false ->
            Ps = al_at(al_at(al_at(Af, 10), Bi), 2),
            Ies = al_map_get_or(Pm, Bi, nil),
            xav_a64_csp_const_phis_sweep(
                Af,
                Pm,
                case ((Ps =:= nil orelse Ps =:= []) orelse (Ies =:= nil orelse Ies =:= [])) of
                    true -> Cm;
                    false -> xav_a64_csp_const_blk_phis(Ies, Cm, Ps, 0)
                end,
                al_wrap((Bi + 1)),
                Nb
            )
    end.

%% Check each block parameter of `ps` at index `pi` against incoming edge-arg lists `ies`: if all non-self incoming args
%% map to the same fixnum constant `K` in `cm`, bind the parameter to `K` in `cm`.
% local
% -spec xav_a64_csp_const_blk_phis(list(), map(), list(), integer()) -> map().
xav_a64_csp_const_blk_phis(Ies, Cm, Ps, Pi) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cm;
        false ->
            Pnm = al_car(al_car(Ps)),
            Cm1 = case maps:is_key(Pnm, Cm) of
                true -> Cm;
                false ->
                    Kw = xav_list_fold(
                        fun(Acc, As) -> case (Acc =:= bad) of
                                true -> bad;
                                false ->
                                    A = case ((is_list(As) andalso As =/= []) andalso (Pi < xav_list_len(As))) of
                                        true -> al_nth(Pi, As);
                                        false -> nil
                                    end,
                                    An = case is_atom(A) of
                                        true -> al_str(A);
                                        false -> ""
                                    end,
                                    V = case is_atom(A) of
                                        true -> al_map_get_or(Cm, An, nil);
                                        false -> nil
                                    end,
                                    case (An =:= Pnm) of
                                        true -> Acc;
                                        false -> case (not al_truthy(fixnump(V))) of
                                            true -> bad;
                                            false -> case (Acc =:= none) of
                                                true -> V;
                                                false -> case (Acc =:= V) of
                                                    true -> Acc;
                                                    false -> bad
                                                end
                                            end
                                        end
                                    end
                            end end,
                        none,
                        Ies
                    ),
                    case al_truthy(fixnump(Kw)) of
                        true -> al_put(Cm, Pnm, Kw);
                        false -> Cm
                    end
            end,
            xav_a64_csp_const_blk_phis(Ies, Cm1, al_cdr(Ps), al_wrap((Pi + 1)))
    end.

%% Exact tagged machine word of a constant AIR instruction `pi` (`(h.const (i N))` -> `N << 3`, `nil` -> `7`, `t` ->
%% `15`), or `t` for any other constant.
% local
% -spec xav_a64_csp_const_word(list()) -> any().
xav_a64_csp_const_word(Pi) ->
    case ((al_nth(1, Pi) =:= "h.const") andalso al_pairp(al_nth(2, Pi))) of
        true ->
            Arg = al_nth(0, al_nth(2, Pi)),
            case ((is_list(Arg) andalso Arg =/= []) andalso
                (xav_a64_csp_head(Arg) =:= "i") andalso
                al_truthy(fixnump(al_nth(1, Arg)))) of
                true -> al_wrap((al_nth(1, Arg) bsl 3));
                false -> case (Arg =:= nil orelse Arg =:= []) of
                    true -> 7;
                    false -> case (Arg =:= true) of
                        true -> 15;
                        false -> true
                    end
                end
            end;
        false -> true
    end.

%% True when AIR instruction `pi` produces a tag-000 word (`(l.shl _ (i k))` with `k >= 3`, or `(l.and _ (i -8))`).
% local
% -spec xav_a64_csp_air_tag0_p(list()) -> boolean().
xav_a64_csp_air_tag0_p(Pi) ->
    Op = al_nth(1, Pi),
    Args = al_nth(2, Pi),
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case (xav_list_len(Args) =:= 2) of
                true ->
                    case al_pairp(al_nth(1, Args)) of
                        true ->
                            case (xav_a64_csp_head(al_nth(1, Args)) =:= "i") of
                                true ->
                                    case al_truthy(fixnump(al_nth(1, al_nth(1, Args)))) of
                                        true ->
                                            (((Op =:= "l.shl") andalso (al_nth(1, al_nth(1, Args)) >= 3)) orelse
                                                ((Op =:= "l.and") andalso ((al_nth(1, al_nth(1, Args)) band 7) =:= 0)));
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

%% Propagate tag-000 (`b1`) through pure integer arithmetic and block parameters (phis whose non-self incoming args are
%% all tag-000) in `af`, `rounds` sweeps.
% local
% -spec xav_a64_csp_tag0_prop(list(), map(), map(), integer()) -> map().
xav_a64_csp_tag0_prop(Af, Eqv, M, Rounds) ->
    Pm = xav_a64_csp_in_edges_map(al_at(Af, 7), 0, al_at(Af, 6), #{}),
    xav_a64_csp_tag0_prop_loop(Af, Eqv, Pm, M, Rounds).

%% Build map `target-bid -> list of incoming edge-arg lists` in O(nb + E).
% local
% -spec xav_a64_csp_in_edges_map(list(), integer(), integer(), map()) -> map().
xav_a64_csp_in_edges_map(Succs, U, Nb, Pm) ->
    case (U >= Nb) of
        true -> Pm;
        false ->
            xav_a64_csp_in_edges_map(
                Succs,
                al_wrap((U + 1)),
                Nb,
                xav_list_fold(
                    fun(M, E) -> al_put(M, al_car(E), al_cons(al_cdr(E), al_map_get_or(M, al_car(E), nil))) end,
                    Pm,
                    al_at(Succs, U)
                )
            )
    end.

%% Sweep loop of xav-a64-csp-tag0-prop with prebuilt incoming-edge map `pm`.
% local
% -spec xav_a64_csp_tag0_prop_loop(list(), map(), map(), map(), integer()) -> map().
xav_a64_csp_tag0_prop_loop(Af, Eqv, Pm, M, Rounds) ->
    case (Rounds =< 0) of
        true -> M;
        false ->
            M1 = xav_list_fold(
                fun(Acc, B) -> xav_list_fold(
                        fun(M2, Pi) -> case (al_pairp(al_nth(0, Pi)) andalso
                                al_pairp(al_car(al_nth(0, Pi))) andalso
                                al_truthy(xav_a64_csp_air_tag0_op_p(Pi, Eqv, M2))) of
                                true -> al_put(M2, xav_a64_csp_root(Eqv, al_car(al_car(al_nth(0, Pi))), 16), tag0);
                                false -> M2
                            end end,
                        Acc,
                        al_at(B, 3)
                    ) end,
                M,
                al_at(Af, 1)
            ),
            M2_1 = xav_a64_csp_tag0_phis(Af, Eqv, Pm, M1, 0, al_at(Af, 6)),
            xav_a64_csp_tag0_prop_loop(Af, Eqv, Pm, M2_1, al_wrap((Rounds - 1)))
    end.

%% Mark every block parameter of blocks `[bi, nb)` in `af` whose incoming edge arguments (ignoring self-edges) are all
%% proven tag-000 under `eqv` and `m` as `b1`.
% local
% -spec xav_a64_csp_tag0_phis(list(), map(), map(), map(), integer(), integer()) -> map().
xav_a64_csp_tag0_phis(Af, Eqv, Pm, M, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> M;
        false ->
            Ps = al_at(al_at(al_at(Af, 10), Bi), 2),
            Ies = al_map_get_or(Pm, Bi, nil),
            xav_a64_csp_tag0_phis(
                Af,
                Eqv,
                Pm,
                case ((Ps =:= nil orelse Ps =:= []) orelse (Ies =:= nil orelse Ies =:= [])) of
                    true -> M;
                    false -> xav_a64_csp_tag0_blk_phis(Eqv, Ies, M, Ps, 0)
                end,
                al_wrap((Bi + 1)),
                Nb
            )
    end.

%% Check each block parameter at index `pi` against incoming edge-arg lists `ies` and mark its canonical root as `b1`
%% when all non-self incoming args are tag-000.
% local
% -spec xav_a64_csp_tag0_blk_phis(map(), list(), map(), list(), integer()) -> map().
xav_a64_csp_tag0_blk_phis(Eqv, Ies, M, Ps, Pi) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            Pnm = xav_a64_csp_root(Eqv, al_car(al_car(Ps)), 16),
            M1 = case (al_map_get_or(M, Pnm, nil) =:= tag0) of
                true -> M;
                false ->
                    Ok = xav_list_fold(
                        fun(Acc, As) -> case (not al_truthy(Acc)) of
                                true -> nil;
                                false ->
                                    A = case ((is_list(As) andalso As =/= []) andalso (Pi < xav_list_len(As))) of
                                        true -> al_nth(Pi, As);
                                        false -> nil
                                    end,
                                    Ar = case is_atom(A) of
                                        true -> xav_a64_csp_root(Eqv, al_str(A), 16);
                                        false -> ""
                                    end,
                                    case (is_atom(A) andalso (Ar =:= Pnm)) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xav_a64_csp_arg_tag0_p(A, Eqv, M)
                                    end
                            end end,
                        true,
                        Ies
                    ),
                    case al_truthy(Ok) of
                        true -> al_put(M, Pnm, tag0);
                        false -> M
                    end
            end,
            xav_a64_csp_tag0_blk_phis(Eqv, Ies, M1, al_cdr(Ps), al_wrap((Pi + 1)))
    end.

%% True when AIR operand `a` is proven tag-000 under `eqv` and `m` (an `(i k)` multiple of 8, or a `tag0`-marked var).
% local
% -spec xav_a64_csp_arg_tag0_p(any(), map(), map()) -> boolean().
xav_a64_csp_arg_tag0_p(A, Eqv, M) ->
    case ((is_list(A) andalso A =/= []) andalso
        (xav_a64_csp_head(A) =:= "i") andalso
        al_truthy(fixnump(al_nth(1, A)))) of
        true -> ((al_nth(1, A) band 7) =:= 0);
        false -> case is_atom(A) of
            true -> (al_map_get_or(M, xav_a64_csp_root(Eqv, al_str(A), 16), nil) =:= tag0);
            false -> nil
        end
    end.

%% True when AIR instruction `pi` produces a tag-000 word given known tag-000 map `m`.
% local
% -spec xav_a64_csp_air_tag0_op_p(list(), map(), map()) -> boolean().
xav_a64_csp_air_tag0_op_p(Pi, Eqv, M) ->
    Op = al_nth(1, Pi),
    Args = al_nth(2, Pi),
    case al_truthy(xav_a64_csp_air_tag0_p(Pi)) of
        true -> true;
        false -> case (not ((is_list(Args) andalso Args =/= []) andalso (xav_list_len(Args) =:= 2))) of
            true -> nil;
            false -> case al_truthy(member(Op, ["l.add", "l.sub", "l.add.ovf", "l.sub.ovf", "l.or", "l.xor"])) of
                true -> case al_truthy(xav_a64_csp_arg_tag0_p(al_nth(0, Args), Eqv, M)) of
                    true ->
                        xav_a64_csp_arg_tag0_p(al_nth(1, Args), Eqv, M);
                    false -> nil
                end;
                false -> case (Op =:= "l.mul") of
                    true -> case xav_a64_csp_arg_tag0_p(al_nth(0, Args), Eqv, M) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xav_a64_csp_arg_tag0_p(al_nth(1, Args), Eqv, M)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% If block `b` has a single AIR predecessor `p` (from `af[7]`) that has a direct edge to `bid`, return `p -> bid`'s
%% rename chain, else nil (handles a peephole hoisting an instruction from `b` ahead of `p`'s branch to `bid`).
% local
% -spec xav_a64_csp_pred_edge_ren(list(), integer(), integer()) -> list().
xav_a64_csp_pred_edge_ren(Ax, B, Bid) ->
    case (B =:= Bid) of
        true -> nil;
        false ->
            Af = al_at(Ax, 0),
            Nb = al_at(Af, 6),
            Ps = xav_a64_csp_air_preds(al_at(Af, 7), B, 0, Nb, nil),
            case ((is_list(Ps) andalso Ps =/= []) andalso al_null(al_cdr(Ps))) of
                true ->
                    Es = al_at(al_at(Af, 7), al_car(Ps)),
                    case al_pairp(xav_a64_csp_alist(Bid, Es)) of
                        true -> [xav_a64_csp_edges_ren(Ax, Es, Bid)];
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% AIR predecessor block ids of `target` in `succs[i, nb)`, onto `acc`.
% local
% -spec xav_a64_csp_air_preds(list(), integer(), integer(), integer(), list()) -> list().
xav_a64_csp_air_preds(Succs, Target, I, Nb, Acc) ->
    case (I >= Nb) of
        true -> Acc;
        false -> case al_pairp(xav_a64_csp_alist(Target, al_at(Succs, I))) of
            true -> xav_a64_csp_air_preds(Succs, Target, al_wrap((I + 1)), Nb, al_cons(I, Acc));
            false -> xav_a64_csp_air_preds(Succs, Target, al_wrap((I + 1)), Nb, Acc)
        end
    end.

%% True when `(str-x 16 31 0)` at `j` is the backend's 6-instruction far-offset scratch-save sequence
%% `(sub-i 31 31 16); (str-x 16 31 0); (sub-i/sub-i12 16 29 ...); (str-x _ 16 0); (ldr-x 16 31 0); (add-i 31 31 16)`.
% local
% -spec xav_a64_csp_far_x16_save_p(list(), integer()) -> boolean().
xav_a64_csp_far_x16_save_p(V, J) ->
    N = al_len(V),
    case (J > 0) of
        true ->
            case (al_wrap((J + 4)) < N) of
                true ->
                    case (al_at(V, al_wrap((J - 1))) =:= ['sub-i', 31, 31, 16]) of
                        true ->
                            case (al_at(V, J) =:= ['str-x', 16, 31, 0]) of
                                true ->
                                    case al_truthy(member(al_car(al_at(V, al_wrap((J + 1)))), ['sub-i', 'sub-i12'])) of
                                        true ->
                                            case (xav_i1(al_at(V, al_wrap((J + 1)))) =:= 16) of
                                                true ->
                                                    case (xav_i2(al_at(V, al_wrap((J + 1)))) =:= 29) of
                                                        true ->
                                                            case al_truthy(member(
                                                                al_car(al_at(V, al_wrap((J + 2)))),
                                                                ['str-x', 'stur-x', 'str-d', 'stur-d', 'str-w', 'stur-w', 'str-b', 'stur-b', 'str-h', 'stur-h']
                                                            )) of
                                                                true ->
                                                                    ((xav_i2(al_at(V, al_wrap((J + 2)))) =:= 16) andalso
                                                                        (al_at(V, al_wrap((J + 3))) =:= ['ldr-x', 16, 31, 0]) andalso
                                                                        (al_at(V, al_wrap((J + 4))) =:= ['add-i', 31, 31, 16]));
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

%% True when `(ldr-x 16 31 0)` at `j` is the matching scratch reload of xav-a64-csp-far-x16-save-p.
% local
% -spec xav_a64_csp_far_x16_reload_p(list(), integer()) -> boolean().
xav_a64_csp_far_x16_reload_p(V, J) ->
    case (J >= 3) of true -> xav_a64_csp_far_x16_save_p(V, al_wrap((J - 3))); false -> nil end.

%% State after a load `ins` at `j` through an unknown-offset frame base `fpu`: never propagates `fpu` to the loaded
%% word; propagates `stale` if any tracked frame slot (< 1000000) is stale, `(dp . j)` if any is pointer-bearing, else fresh.
% local
% -spec xav_a64_csp_step_fpu_load(list(), list(), integer(), list()) -> list().
xav_a64_csp_step_fpu_load(St, Ins, J, Cx) ->
    Wm = xav_a64_gpr_write_mask(Ins),
    FmD = xav_a64_fp_dest_mask(Ins),
    Ov = al_map_fold(fun(Acc, K, T1) -> case ((Acc =:= stale) orelse (K >= 1000000)) of
        true -> Acc;
        false -> case (T1 =:= stale) of
            true -> stale;
            false -> case al_truthy(xav_a64_csp_ptr_src_p(T1, al_at(Cx, 2), al_at(Cx, 6))) of
                true -> dp;
                false -> Acc
            end
        end
    end end, nil, al_at(St, 64)),
    case (Ov =:= stale) of
        true -> xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(St, Wm, 0, 31, 0, stale), FmD, 0, 32, 32, stale);
        false -> xav_a64_csp_write_fresh(St, Wm, FmD, J, 0, (Ov =:= dp))
    end.

%% `'clob` or `'stale` if any 8-byte TC extra-argument word overlapping `[lo, hi)` holds it, else nil.
% local
% -spec xav_a64_csp_tc_ov_tok(map(), integer(), integer(), any()) -> any().
xav_a64_csp_tc_ov_tok(Fm, Lo, Hi, Def) ->
    case (Lo >= Hi) of
        true -> nil;
        false ->
            K = xav_a64_csp_tc_key((Lo band -8)),
            T1 = case (K >= 0) of
                true -> al_map_get_or(Fm, K, Def);
                false -> nil
            end,
            Rest = xav_a64_csp_tc_ov_tok(Fm, al_wrap(((Lo band -8) + 8)), Hi, Def),
            case ((T1 =:= clob) orelse (Rest =:= clob)) of
                true -> clob;
                false -> case ((T1 =:= stale) orelse (Rest =:= stale)) of
                    true -> stale;
                    false -> nil
                end
            end
    end.

%% State after a load `ins` at `j` from the thread-context extra-argument area `[x28 + 512 .. 8704)`: reads tracked TC
%% words or the post-call TC default at key 1000000 (`stale` / `clob` after a call, `unk` before).
% local
% -spec xav_a64_csp_step_tc_load(list(), list(), integer(), integer(), integer()) -> list().
xav_a64_csp_step_tc_load(St, Ins, J, Lo, Hi) ->
    Op = al_car(Ins),
    Fm = al_at(St, 64),
    Def = al_map_get_or(Fm, 1000000, unk),
    K = xav_a64_csp_tc_key(Lo),
    case (al_truthy(member(Op, ['ldr-x', 'ldur-x', 'ldar-x', 'ldaxr-x'])) andalso (K >= 0)) of
        true -> xav_a64_csp_gset(St, xav_i1(Ins), al_map_get_or(Fm, K, Def));
        false -> case (al_truthy(member(Op, ['ldr-d', 'ldur-d'])) andalso (K >= 0)) of
            true -> al_put(St, al_wrap((32 + xav_i1(Ins))), al_map_get_or(Fm, K, Def));
            false -> case ((Op =:= 'ldp-off') andalso (K >= 0)) of
                true -> xav_a64_csp_gset(
                    xav_a64_csp_gset(St, xav_i1(Ins), al_map_get_or(Fm, K, Def)),
                    xav_i2(Ins),
                    al_map_get_or(Fm, al_wrap((K + 8)), Def)
                );
                false -> case ((Op =:= 'ldp-d-off') andalso (K >= 0)) of
                    true -> al_put(al_put(St, al_wrap((32 + xav_i1(Ins))), al_map_get_or(Fm, K, Def)), al_wrap((32 + xav_i2(Ins))), al_map_get_or(Fm, al_wrap((K + 8)), Def));
                    false -> Wm = xav_a64_gpr_write_mask(Ins),
                    FmD = xav_a64_fp_dest_mask(Ins),
                    Ov = xav_a64_csp_tc_ov_tok(Fm, Lo, Hi, Def),
                    case al_truthy(member(Ov, [clob, stale])) of
                        true -> xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(St, Wm, 0, 31, 0, Ov), FmD, 0, 32, 32, Ov);
                        false -> xav_a64_csp_write_fresh(St, Wm, FmD, J, 0, nil)
                    end
                end
            end
        end
    end.

%% True for a thread-context address token `(tc . OFF)` or `tcu`.
% local
% -spec xav_a64_csp_tc_tok_p(any()) -> boolean().
xav_a64_csp_tc_tok_p(X) ->
    ((X =:= tcu) orelse ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= tc))).

%% True when a GPR of mask `m` (from `r`) holds a thread-context address token.
% local
% -spec xav_a64_csp_mask_tc_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_mask_tc_p(St, M, R) ->
    case (R >= 31) of
        true -> nil;
        false -> case ((not ((M band xav_bit(R)) =:= 0)) andalso al_truthy(xav_a64_csp_tc_tok_p(al_at(St, R)))) of
            true -> true;
            false -> xav_a64_csp_mask_tc_p(St, M, al_wrap((R + 1)))
        end
    end.

%% True when register `r` (`sp-p`: 31 is sp, else xzr) or its token in `st` is a frame, stack, or TC address.
% local
% -spec xav_a64_csp_addr_reg_p(list(), any(), boolean()) -> boolean().
xav_a64_csp_addr_reg_p(St, R, SpP) ->
    case al_truthy(fixnump(R)) of
        true ->
            case (R =:= 29) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (R =:= 28) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case al_truthy(SpP) of true -> (R =:= 31); false -> nil end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    begin
                                        T1 = xav_a64_csp_gtok(St, R, SpP),
                                        case xav_a64_csp_frame_tok_p(T1) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                xav_a64_csp_tc_tok_p(T1)
                                        end
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Diagnostic when a register-offset (`ldr-r*`/`str-r*`) or atomic store (`stlr-*`/`stlxr-*`/LSE) instruction uses a
%% frame, stack, or thread-context address register, or nil.
% local
% -spec xav_a64_csp_dyn_addr_err(list(), list(), integer()) -> string() | nil.
xav_a64_csp_dyn_addr_err(St, Ins, J) ->
    Di = xav_a64_dyn_index(Ins),
    Dsb = xav_a64_dyn_store_base(Ins),
    case ((Di >= 0) andalso
        (al_truthy(xav_a64_csp_addr_reg_p(St, xav_i2(Ins), true)) orelse
            al_truthy(xav_a64_csp_addr_reg_p(St, Di, nil)))) of
        true -> ("@" ++ al_str(J) ++ ": register-offset memory access through frame/stack/TC");
        false -> case ((Dsb >= 0) andalso (Di < 0) andalso al_truthy(xav_a64_csp_addr_reg_p(St, Dsb, true))) of
            true -> ("@" ++ al_str(J) ++ ": atomic store through frame/stack/TC");
            false -> nil
        end
    end.

%% Drop tracked TC extra-argument keys in `[512, 8704)` whose 8-byte word overlaps `[lo, hi)`.
% local
% -spec xav_a64_csp_tc_drop_ov(map(), integer(), integer()) -> map().
xav_a64_csp_tc_drop_ov(Fm, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> Fm;
        false ->
            K = xav_a64_csp_tc_key((Lo band -8)),
            xav_a64_csp_tc_drop_ov(
                case ((K >= 0) andalso maps:is_key(K, Fm)) of
                    true -> maps:remove(K, Fm);
                    false -> Fm
                end,
                al_wrap(((Lo band -8) + 8)),
                Hi
            )
    end.

%% State after a store `ins` to the thread-context extra-argument area `[x28 + lo .. hi)` overlapping `[512, 8704)`:
%% tracks 8-byte X/D words (single and pair) and drops overlapped TC keys on partial or other stores.
% local
% -spec xav_a64_csp_step_tc_store(list(), list(), integer(), integer()) -> list().
xav_a64_csp_step_tc_store(St, Ins, Lo, Hi) ->
    Op = al_car(Ins),
    Fm = al_at(St, 64),
    K = xav_a64_csp_tc_key(Lo),
    K2 = xav_a64_csp_tc_key(al_wrap((Lo + 8))),
    al_put(St, 64, case (al_truthy(member(Op, ['str-x', 'stur-x'])) andalso (K >= 0)) of
    true -> al_put(Fm, K, xav_a64_csp_gtok(St, xav_i1(Ins), nil));
    false -> case (al_truthy(member(Op, ['str-d', 'stur-d'])) andalso (K >= 0)) of
        true -> al_put(Fm, K, al_at(St, al_wrap((32 + xav_i1(Ins)))));
        false -> case ((Op =:= 'stp-off') andalso (K >= 0)) of
            true -> M1 = al_put(Fm, K, xav_a64_csp_gtok(St, xav_i1(Ins), nil)),
            case (K2 >= 0) of
                true -> al_put(M1, K2, xav_a64_csp_gtok(St, xav_i2(Ins), nil));
                false -> M1
            end;
            false -> case ((Op =:= 'stp-d-off') andalso (K >= 0)) of
                true -> M1_1 = al_put(Fm, K, al_at(St, al_wrap((32 + xav_i1(Ins))))),
                case (K2 >= 0) of
                    true -> al_put(M1_1, K2, al_at(St, al_wrap((32 + xav_i2(Ins)))));
                    false -> M1_1
                end;
                false -> xav_a64_csp_tc_drop_ov(Fm, Lo, Hi)
            end
        end
    end
end).

%% State after a load `ins` at `j` through an unknown-offset TC base `tcu`: propagates `clob`/`stale` if the post-call
%% TC default or any tracked TC word (`>= 1000000`) holds it, else fresh.
% local
% -spec xav_a64_csp_step_tcu_load(list(), list(), integer()) -> list().
xav_a64_csp_step_tcu_load(St, Ins, J) ->
    Wm = xav_a64_gpr_write_mask(Ins),
    FmD = xav_a64_fp_dest_mask(Ins),
    Ov = al_map_fold(fun(Acc, K, T1) -> case ((Acc =:= clob) orelse (K < 1000000)) of
        true -> Acc;
        false -> case (T1 =:= clob) of
            true -> clob;
            false -> case (T1 =:= stale) of
                true -> stale;
                false -> Acc
            end
        end
    end end, nil, al_at(St, 64)),
    case al_truthy(member(Ov, [clob, stale])) of
        true -> xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(St, Wm, 0, 31, 0, Ov), FmD, 0, 32, 32, Ov);
        false -> xav_a64_csp_write_fresh(St, Wm, FmD, J, 0, nil)
    end.

%% Memory and generic instructions of xav-a64-csp-step-raw: frame stores and loads through a frame address base, the
%% 8-byte words of the thread-context extra-argument area (`[x28 + 512 ..]`, kept in the frame map under
%% xav-a64-csp-tc-key until a call), register-offset and unknown-base frame/TC accesses, any other write fresh.
% local
% -spec xav_a64_csp_step_mem(list(), list(), integer(), list()) -> list().
xav_a64_csp_step_mem(St, Ins, J, Cx) ->
    Ss = xav_a64_csp_store_span(Ins),
    Ls = case (is_list(Ss) andalso Ss =/= []) of
        true -> nil;
        false -> xav_a64_csp_load_span(Ins)
    end,
    Bt = case (is_list(Ss) andalso Ss =/= []) of
        true -> xav_a64_csp_gtok(St, al_car(Ss), true);
        false -> case (is_list(Ls) andalso Ls =/= []) of
            true -> xav_a64_csp_gtok(St, al_car(Ls), true);
            false -> nil
        end
    end,
    Fo = case ((is_list(Bt) andalso Bt =/= []) andalso (al_car(Bt) =:= f)) of
        true -> al_cdr(Bt);
        false -> nil
    end,
    Tco = case ((is_list(Bt) andalso Bt =/= []) andalso (al_car(Bt) =:= tc)) of
        true -> al_cdr(Bt);
        false -> case (((is_list(Ss) andalso Ss =/= []) andalso (al_car(Ss) =:= 28)) orelse
            ((is_list(Ls) andalso Ls =/= []) andalso (al_car(Ls) =:= 28))) of
            true -> 0;
            false -> nil
        end
    end,
    Di = xav_a64_dyn_index(Ins),
    case ((Di >= 0) andalso
        (al_truthy(xav_a64_csp_addr_reg_p(St, xav_i2(Ins), true)) orelse
            al_truthy(xav_a64_csp_addr_reg_p(St, Di, nil)))) of
        true -> xav_a64_csp_fresh_loop(
            xav_a64_csp_fresh_loop(St, xav_a64_gpr_write_mask(Ins), 0, 31, 0, stale),
            xav_a64_fp_dest_mask(Ins),
            0,
            32,
            32,
            stale
        );
        false -> case ((is_list(Ss) andalso Ss =/= []) andalso al_truthy(fixnump(Fo))) of
            true -> xav_a64_csp_step_store(St, Ins, J, Fo, Cx);
            false -> case ((is_list(Ss) andalso Ss =/= []) andalso
                al_truthy(fixnump(Tco)) andalso
                (al_wrap((Tco + al_car(al_cdr(Ss)))) < 8704) andalso
                (al_wrap((Tco + al_cdr(al_cdr(Ss)))) > 512)) of
                true -> xav_a64_csp_step_tc_store(
                    St,
                    Ins,
                    al_wrap((Tco + al_car(al_cdr(Ss)))),
                    al_wrap((Tco + al_cdr(al_cdr(Ss))))
                );
                false -> case ((is_list(Ls) andalso Ls =/= []) andalso
                    al_truthy(fixnump(Tco)) andalso
                    (al_wrap((Tco + al_car(al_cdr(Ls)))) < 8704) andalso
                    (al_wrap((Tco + al_wrap((al_car(al_cdr(Ls)) + al_cdr(al_cdr(Ls)))))) > 512)) of
                    true -> xav_a64_csp_step_tc_load(
                        St,
                        Ins,
                        J,
                        al_wrap((Tco + al_car(al_cdr(Ls)))),
                        al_wrap((Tco + al_wrap((al_car(al_cdr(Ls)) + al_cdr(al_cdr(Ls))))))
                    );
                    false -> case (is_list(Ss) andalso Ss =/= []) of
                        true -> case ((Bt =:= fpu) andalso (not (Ins =:= ['str-x', 16, 31, 0]))) of
                            true -> al_put(St, 64, #{});
                            false -> St
                        end;
                        false -> case ((is_list(Ls) andalso Ls =/= []) andalso al_truthy(fixnump(Fo))) of
                            true -> xav_a64_csp_step_load(St, Ins, J, Fo, Cx);
                            false -> case ((is_list(Ls) andalso Ls =/= []) andalso (Bt =:= fpu)) of
                                true -> xav_a64_csp_step_fpu_load(St, Ins, J, Cx);
                                false -> case ((is_list(Ls) andalso Ls =/= []) andalso (Bt =:= tcu)) of
                                    true -> xav_a64_csp_step_tcu_load(St, Ins, J);
                                    false -> case al_truthy(xav_a64_csp_clo_env_load_p(St, Ins)) of
                                        true -> xav_a64_csp_gset(St, xav_i1(Ins), gcok);
                                        false -> Src = xav_a64_gpr_val_read_mask(Ins),
                                        Fsrc = xav_a64_fp_src_mask(Ins),
                                        xav_a64_csp_write_fresh(
                                            St,
                                            xav_a64_gpr_write_mask(Ins),
                                            xav_a64_fp_dest_mask(Ins),
                                            J,
                                            case (is_list(Ls) andalso Ls =/= []) of
                                                true -> 0;
                                                false -> Src
                                            end,
                                            case (not al_truthy(xav_a64_csp_non_ptr_op_p(Ins))) of
                                                true ->
                                                    case xav_a64_csp_mask_ptr_p(St, Src, 0, al_at(Cx, 2), al_at(Cx, 6)) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xav_a64_csp_fp_mask_ptr_p(St, Fsrc, 0, al_at(Cx, 2), al_at(Cx, 6))
                                                    end;
                                                false -> nil
                                            end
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

%% State after `stp-pre rt1 rt2 base imm`: canonical frame prologue `(stp-pre 29 30 31 -2)` resets the frame map,
%% keeping TC words; any other `stp-pre` computes `new-base = tadd(base, imm*8)`, records the stored pair into the
%% frame map (for `(f . o)`), drops the frame map on `fpu`, or tracks TC extra-arg words for `(tc . o)` / `x28`, then
%% writes `new-base` back into `base`.
% local
% -spec xav_a64_csp_step_stp_pre(list(), list()) -> list().
xav_a64_csp_step_stp_pre(St, Ins) ->
    case (Ins =:= ['stp-pre', 29, 30, 31, -2]) of
        true -> al_put(al_put(al_put(St, 31, unk), 64, xav_a64_csp_tc_words(al_at(St, 64))), 65, undef);
        false ->
            Base = xav_i3(Ins),
            Off = al_wrap((8 * xav_i4(Ins))),
            Nb = xav_a64_csp_tadd(xav_a64_csp_gtok(St, Base, true), Off, unk),
            T1 = xav_a64_csp_gtok(St, xav_i1(Ins), nil),
            T2 = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
            Tco = case ((is_list(Nb) andalso Nb =/= []) andalso (al_car(Nb) =:= tc)) of
                true -> al_cdr(Nb);
                false -> case (Base =:= 28) of
                    true -> Off;
                    false -> nil
                end
            end,
            S1 = case ((is_list(Nb) andalso Nb =/= []) andalso (al_car(Nb) =:= f)) of
                true -> Lo = al_cdr(Nb),
                al_put(St, 64, xav_a64_csp_fm_store(
    al_at(St, 64),
    Lo,
    al_wrap((Lo + 16)),
    [al_cons(Lo, T1), al_cons(al_wrap((Lo + 8)), T2)]
));
                false -> case (Nb =:= fpu) of
                    true -> al_put(St, 64, #{});
                    false -> case (al_truthy(fixnump(Tco)) andalso (Tco < 8704) andalso (al_wrap((Tco + 16)) > 512)) of
                        true -> Fm = al_at(St, 64),
                        K1 = xav_a64_csp_tc_key(Tco),
                        K2 = xav_a64_csp_tc_key(al_wrap((Tco + 8))),
                        M1 = case (K1 >= 0) of
                            true -> al_put(Fm, K1, T1);
                            false -> Fm
                        end,
                        al_put(St, 64, case (K2 >= 0) of
    true -> al_put(M1, K2, T2);
    false -> M1
end);
                        false -> St
                    end
                end
            end,
            case (Base =:= 31) of
                true -> al_put(S1, 31, Nb);
                false -> case (al_truthy(fixnump(Base)) andalso (Base >= 0) andalso (Base < 31)) of
                    true -> xav_a64_csp_gset(S1, Base, Nb);
                    false -> S1
                end
            end
    end.

%% State after `ldp-post rt1 rt2 base imm`: canonical epilogue `(ldp-post 29 30 31 2)` resets the frame map, keeping TC
%% words; any other `ldp-post` reads `base` before writeback, loads `rt1`/`rt2` from the tracked frame/TC words (or via
%% `fpu`/`tcu` load semantics so post-safepoint pops propagate `stale`/`clob`), and writes `tadd(base, imm*8)` to `base`.
% local
% -spec xav_a64_csp_step_ldp_post(list(), list(), integer(), list()) -> list().
xav_a64_csp_step_ldp_post(St, Ins, J, Cx) ->
    case (Ins =:= ['ldp-post', 29, 30, 31, 2]) of
        true -> al_put(al_put(al_put(al_put(al_put(St, 29, al_cons(f, 0)), 30, al_cons(i, J)), 31, unk), 64, xav_a64_csp_tc_words(al_at(St, 64))), 65, unk);
        false ->
            Base = xav_i3(Ins),
            Off = al_wrap((8 * xav_i4(Ins))),
            B = xav_a64_csp_gtok(St, Base, true),
            Nb = xav_a64_csp_tadd(B, Off, unk),
            R1 = xav_i1(Ins),
            R2 = xav_i2(Ins),
            Tco = case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= tc)) of
                true -> al_cdr(B);
                false -> case (Base =:= 28) of
                    true -> 0;
                    false -> nil
                end
            end,
            S1 = case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= f)) of
                true -> W = al_cdr(B),
                Fm = al_at(St, 64),
                Def = al_at(St, 65),
                xav_a64_csp_gset(
                    xav_a64_csp_gset(St, R1, al_map_get_or(Fm, W, Def)),
                    R2,
                    al_map_get_or(Fm, al_wrap((W + 8)), Def)
                );
                false -> case (B =:= fpu) of
                    true -> xav_a64_csp_step_fpu_load(St, Ins, J, Cx);
                    false -> case (al_truthy(fixnump(Tco)) andalso (Tco < 8704) andalso (al_wrap((Tco + 16)) > 512)) of
                        true -> Fm_1 = al_at(St, 64),
                        Def_1 = al_map_get_or(Fm_1, 1000000, unk),
                        K1 = xav_a64_csp_tc_key(Tco),
                        K2 = xav_a64_csp_tc_key(al_wrap((Tco + 8))),
                        xav_a64_csp_gset(
                            xav_a64_csp_gset(
                                St,
                                R1,
                                case (K1 >= 0) of
                                    true -> al_map_get_or(Fm_1, K1, Def_1);
                                    false -> al_cons(i, J)
                                end
                            ),
                            R2,
                            case (K2 >= 0) of
                                true -> al_map_get_or(Fm_1, K2, Def_1);
                                false -> al_cons(i, J)
                            end
                        );
                        false -> case (B =:= tcu) of
                            true -> xav_a64_csp_step_tcu_load(St, Ins, J);
                            false -> case (Base =:= 31) of
                                true -> xav_a64_csp_step_fpu_load(St, Ins, J, Cx);
                                false -> xav_a64_csp_write_fresh(St, xav_a64_gpr_write_mask(Ins), 0, J, 0, nil)
                            end
                        end
                    end
                end
            end,
            case (Base =:= 31) of
                true -> al_put(S1, 31, Nb);
                false -> case (al_truthy(fixnump(Base)) andalso (Base >= 0) andalso (Base < 31)) of
                    true -> xav_a64_csp_gset(S1, Base, Nb);
                    false -> S1
                end
            end
    end.

%% Diagnostic for non-canonical `stp-pre` / `ldp-post` through an unknown-offset frame (`fpu`) or TC (`tcu`) base, or
%% a non-canonical `ldp-post` reading an uninitialized frame slot below `x29`, or nil.
% local
% -spec xav_a64_csp_pp_err(list(), list(), integer(), integer()) -> string() | nil.
xav_a64_csp_pp_err(St, Ins, J, Nn) ->
    Op = al_car(Ins),
    case ((Op =:= 'stp-pre') andalso (not (Ins =:= ['stp-pre', 29, 30, 31, -2]))) of
        true -> Nb = xav_a64_csp_tadd(xav_a64_csp_gtok(St, xav_i3(Ins), true), al_wrap((8 * xav_i4(Ins))), unk),
        case (Nb =:= fpu) of
            true -> ("@" ++ al_str(J) ++ ": store through an x29-derived register of unknown offset");
            false -> case (Nb =:= tcu) of
                true -> ("@" ++ al_str(J) ++ ": store through a thread-context register of unknown offset");
                false -> nil
            end
        end;
        false -> case ((Op =:= 'ldp-post') andalso (not (Ins =:= ['ldp-post', 29, 30, 31, 2]))) of
            true -> B = xav_a64_csp_gtok(St, xav_i3(Ins), true),
            case ((B =:= fpu) andalso (not (Ins =:= ['ldp-post', 9, 30, 31, 2]))) of
                true -> ("@" ++ al_str(J) ++ ": load through an x29-derived register of unknown offset");
                false -> case (B =:= tcu) of
                    true -> ("@" ++ al_str(J) ++ ": load through a thread-context register of unknown offset");
                    false -> case ((is_list(B) andalso B =/= []) andalso
                        (al_car(B) =:= f) andalso
                        (al_cdr(B) < 0) andalso
                        ((al_map_get_or(al_at(St, 64), al_cdr(B), al_at(St, 65)) =:= undef) orelse
                            ((al_wrap((al_cdr(B) + 8)) < 0) andalso
                                (al_map_get_or(al_at(St, 64), al_wrap((al_cdr(B) + 8)), al_at(St, 65)) =:= undef)))) of
                        true -> ("@" ++ al_str(J) ++ ": load of " ++ case al_truthy(xav_a64_csp_in_fp_p(al_cdr(B), Nn)) of
    true -> "a GC";
    false -> "a raw"
end ++ " frame slot [x29 - " ++ al_str(al_wrap((0 - al_cdr(B)))) ++ "] that no store on some path to it writes");
                        false -> nil
                    end
                end
            end;
            false -> nil
        end
    end.

%% Scan `imap[i+1..min(n,i+6))` for `(movz 1 K 0) ... (bl "rt_alloc_clo")` with no intervening write to `x0`/`x1`;
%% returns exact closure arity `K >= 0`, or `-1` (wildcard) if the allocation arity is not statically known.
% -spec xav_a64_sa_alloc_clo_arity(list(), integer(), integer(), integer()) -> integer().
xav_a64_sa_alloc_clo_arity(Imap, I, N, Ar) ->
    case (I >= N) of
        true -> -1;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= bl) andalso (xav_i1(Ins) =:= "rt_alloc_clo")) of
                true -> Ar;
                false -> case ((Op =:= movz) andalso
                    (xav_i1(Ins) =:= 1) andalso
                    (xav_i3(Ins) =:= 0) andalso
                    al_truthy(fixnump(xav_i2(Ins)))) of
                    true -> xav_a64_sa_alloc_clo_arity(Imap, al_wrap((I + 1)), N, xav_i2(Ins));
                    false -> case ((Op =:= bl) orelse
                        (Op =:= blr) orelse
                        (Op =:= b) orelse
                        (Op =:= bcond) orelse
                        (Op =:= cbz) orelse
                        (Op =:= cbnz) orelse
                        (Op =:= ret) orelse
                        (not ((xav_a64_gpr_write_mask(Ins) band 3) =:= 0))) of
                        true -> -1;
                        false -> xav_a64_sa_alloc_clo_arity(Imap, al_wrap((I + 1)), N, Ar)
                    end
                end
            end
    end.

%% Scan backward up to 16 instructions before an indirect call (`blr`, closure tail `br`, or closure `rt_tail_guard`)
%% for the compiler's arity guard `(ldur-x 17 _ 12) (cmp-i 17 K) (bcond "ne" _)` (stopping on any label or call);
%% returns exact arity `K >= 0`, or `-1` (unknown -> full `clo-stin` union).
% -spec xav_a64_sa_ind_call_arity(list(), integer(), integer()) -> integer().
xav_a64_sa_ind_call_arity(Imap, J, Lim) ->
    case (J < al_wrap((Lim + 2))) of
        true -> -1;
        false ->
            Ins = al_at(Imap, J),
            case ((al_car(Ins) =:= bcond) andalso (xav_i1(Ins) =:= "ne")) of
                true -> P1 = al_at(Imap, al_wrap((J - 1))),
                P2 = al_at(Imap, al_wrap((J - 2))),
                case ((al_car(P1) =:= 'cmp-i') andalso
                    (xav_i1(P1) =:= 17) andalso
                    al_truthy(fixnump(xav_i2(P1))) andalso
                    (xav_i2(P1) >= 0) andalso
                    (al_car(P2) =:= 'ldur-x') andalso
                    (xav_i1(P2) =:= 17) andalso
                    (xav_i3(P2) =:= 12)) of
                    true -> xav_i2(P1);
                    false -> xav_a64_sa_ind_call_arity(Imap, al_wrap((J - 1)), Lim)
                end;
                false -> case ((al_car(Ins) =:= lbl) orelse (al_car(Ins) =:= bl) orelse (al_car(Ins) =:= blr)) of
                    true -> -1;
                    false -> xav_a64_sa_ind_call_arity(Imap, al_wrap((J - 1)), Lim)
                end
            end
    end.

%% Return the effective `clo-stin` mask for an indirect call of proven arity `ar` (`>= 0`: exact arity `ar` plus wildcard
%% `-1` closures; `< 0`: fail-closed union `clo-stin` across all arities).
% -spec xav_a64_sa_cstin_for(integer(), xai_int_int_map(), integer()) -> integer().
xav_a64_sa_cstin_for(CloStin, CloAstin, Ar) ->
    case (Ar < 0) of
        true -> CloStin;
        false -> (al_map_get_or(CloAstin, Ar, 0) bor al_map_get_or(CloAstin, -1, 0))
    end.

%% Merge closure arity `ar` into `ataken[fn]` (`-1` on conflict / wildcard).
% -spec xav_a64_sa_ataken_put(map(), string(), integer()) -> map().
xav_a64_sa_ataken_put(Ataken, Fn, Ar) ->
    case (not maps:is_key(Fn, Ataken)) of
        true -> al_put(Ataken, Fn, Ar);
        false -> case (maps:get(Fn, Ataken, nil) =:= Ar) of
            true -> Ataken;
            false -> al_put(Ataken, Fn, -1)
        end
    end.

%% Return 2 if block `b` traps (`brk` / `rt_err_*` / `rt_b_error`), 1 if it returns constant `7` (`nil`), else 0.
% local
% -spec xav_a64_sa_blk_ret7_kind(list(), integer(), integer(), boolean()) -> integer().
xav_a64_sa_blk_ret7_kind(Imap, I, E, Has7) ->
    case (I >= E) of
        true -> 0;
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case (Op =:= ret) of
                true -> case al_truthy(Has7) of
                    true -> 1;
                    false -> 0
                end;
                false -> case ((Op =:= brk) orelse
                    ((Op =:= bl) andalso is_list(xav_i1(Ins)) andalso al_truthy(xav_a64_trap_lbl_p(xav_i1(Ins))))) of
                    true -> 2;
                    false -> case ((Op =:= movz) andalso
                        (xav_i1(Ins) =:= 0) andalso
                        (xav_i2(Ins) =:= 7) andalso
                        (xav_i3(Ins) =:= 0)) of
                        true -> xav_a64_sa_blk_ret7_kind(Imap, al_wrap((I + 1)), E, true);
                        false -> case ((Op =:= bl) orelse
                            (Op =:= blr) orelse
                            (Op =:= b) orelse
                            (Op =:= bcond) orelse
                            (Op =:= cbz) orelse
                            (Op =:= cbnz)) of
                            true -> 0;
                            false -> xav_a64_sa_blk_ret7_kind(
                                Imap,
                                al_wrap((I + 1)),
                                E,
                                case ((xav_a64_gpr_write_mask(Ins) band 1) =:= 0) of
                                    true -> Has7;
                                    false -> nil
                                end
                            )
                        end
                    end
                end
            end
    end.

%% Scan `imap[j..lim]` backward for `(movz sr lo 0)` / `(movz sr lo 0) + (movk sr hi 1)` defining register `sr` with no
%% intervening write to `sr` or call; returns the exact 48-bit constant or `-281474976710657`.
% -spec xav_a64_sa_find_k48(list(), integer(), integer(), integer()) -> integer().
xav_a64_sa_find_k48(Imap, J, Lim, Sr) ->
    case (J < Lim) of
        true -> -281474976710657;
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= movz) andalso (xav_i1(Ins) =:= Sr) andalso (xav_i3(Ins) =< 2)) of
                true -> al_wrap((xav_i2(Ins) bsl (al_wrap((xav_i3(Ins) * 16)) band 63)));
                false -> case ((Op =:= movk) andalso (xav_i1(Ins) =:= Sr) andalso (xav_i3(Ins) =< 2) andalso (J > Lim)) of
                    true -> P = al_at(Imap, al_wrap((J - 1))),
                    case ((al_car(P) =:= movz) andalso (xav_i1(P) =:= Sr) andalso (xav_i3(P) =< 2)) of
                        true ->
                            Lo = al_wrap((xav_i2(P) bsl (al_wrap((xav_i3(P) * 16)) band 63))),
                            Hw = xav_i3(Ins),
                            ((Lo band (al_wrap((65535 bsl (al_wrap((Hw * 16)) band 63))) bxor 281474976710655)) bor al_wrap((xav_i2(Ins) bsl (al_wrap((Hw * 16)) band 63))));
                        false -> -281474976710657
                    end;
                    false -> case ((Op =:= lbl) orelse
                        (Op =:= bl) orelse
                        (Op =:= blr) orelse
                        (not ((xav_a64_gpr_write_mask(Ins) band xav_a64_reg_bit(Sr, nil)) =:= 0))) of
                        true -> -281474976710657;
                        false -> xav_a64_sa_find_k48(Imap, al_wrap((J - 1)), Lim, Sr)
                    end
                end
            end
    end.

%% Return 2 if block `b` traps on `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
% local
% -spec xav_a64_sa_t5_pred_blk_kind(list(), list(), map(), integer()) -> integer().
xav_a64_sa_t5_pred_blk_kind(Imap, Bmap, L2b, B) ->
    Br = al_at(Bmap, B),
    S = al_car(Br),
    E = al_cdr(Br),
    I0 = al_wrap((E - 1)),
    case (I0 < al_wrap((S + 2))) of
        true -> 0;
        false ->
            B0 = al_at(Imap, I0),
            P1 = al_at(Imap, al_wrap((I0 - 1))),
            P2 = al_at(Imap, al_wrap((I0 - 2))),
            case ((al_car(B0) =:= bcond) andalso
                (xav_i1(B0) =:= "ne") andalso
                (al_car(P1) =:= 'cmp-i') andalso
                (xav_i2(P1) =:= 5) andalso
                (al_car(P2) =:= 'and-bm') andalso
                (xav_i1(P2) =:= xav_i1(P1)) andalso
                (xav_i2(P2) =:= 0) andalso
                (xav_i3(P2) =:= 0) andalso
                (xav_i4(P2) =:= 2) andalso
                al_truthy(xav_a64_sa_no_x0_wr_p(Imap, S, al_wrap((I0 - 2))))) of
                true ->
                    K = xav_lbl_key(xav_i2(B0)),
                    case maps:is_key(K, L2b) of
                        true ->
                            Nbr = al_at(Bmap, maps:get(K, L2b, nil)),
                            xav_a64_sa_blk_ret7_kind(Imap, al_car(Nbr), al_cdr(Nbr), nil);
                        false -> 0
                    end;
                false -> 0
            end
    end.

%% Return 2 if `cfg` unconditionally traps when `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
% -spec xav_a64_sa_t5_pred_kind(list()) -> integer().
xav_a64_sa_t5_pred_kind(Cfg) ->
    case ((not (is_list(Cfg) andalso Cfg =/= [])) orelse (al_nth(2, Cfg) < 2)) of
        true -> 0;
        false ->
            Imap = al_nth(0, Cfg),
            Bmap = al_nth(1, Cfg),
            L2b = al_nth(3, Cfg),
            K0 = xav_a64_sa_t5_pred_blk_kind(Imap, Bmap, L2b, 0),
            case (not (K0 =:= 0)) of
                true -> K0;
                false ->
                    Br0 = al_at(Bmap, 0),
                    E0 = al_cdr(Br0),
                    L0 = al_at(Imap, al_wrap((E0 - 1))),
                    case ((al_nth(2, Cfg) >= 3) andalso
                        (al_car(L0) =:= bcond) andalso
                        (xav_i2(L0) =:= "rt_sb_stack_err") andalso
                        al_truthy(xav_a64_sa_no_x0_wr_p(Imap, al_car(Br0), E0))) of
                        true -> xav_a64_sa_t5_pred_blk_kind(Imap, Bmap, L2b, 1);
                        false -> 0
                    end
            end
    end.

%% True when `imap[i..e)` contains no write to `x0` and no call.
% local
% -spec xav_a64_sa_no_x0_wr_p(list(), integer(), integer()) -> boolean().
xav_a64_sa_no_x0_wr_p(Imap, I, E) ->
    case (I >= E) of
        true -> true;
        false ->
            Ins = al_at(Imap, I),
            case ((al_car(Ins) =:= bl) orelse
                (al_car(Ins) =:= blr) orelse
                (not ((xav_a64_gpr_write_mask(Ins) band 1) =:= 0))) of
                true -> nil;
                false -> xav_a64_sa_no_x0_wr_p(Imap, al_wrap((I + 1)), E)
            end
    end.

%% Scan `imap[j..lim]` backward before `(bl pred)` to find the register `r` copied into `x0` (`mov-rr 0 r`) or from
%% `x0` (`mov-rr r 0`) with no intervening write to `x0` or `r`, or `-1`.
% -spec xav_a64_t5_pred_arg_reg(list(), integer(), integer(), integer()) -> integer().
xav_a64_t5_pred_arg_reg(Imap, J, Lim, WrM) ->
    case (J < Lim) of
        true -> -1;
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= 'mov-rr') andalso
                (xav_i1(Ins) =:= 0) andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                (xav_i2(Ins) >= 0) andalso
                (xav_i2(Ins) < 30) andalso
                ((WrM band xav_bit(xav_i2(Ins))) =:= 0)) of
                true -> xav_i2(Ins);
                false -> case ((Op =:= 'mov-rr') andalso
                    (xav_i2(Ins) =:= 0) andalso
                    al_truthy(fixnump(xav_i1(Ins))) andalso
                    (xav_i1(Ins) >= 0) andalso
                    (xav_i1(Ins) < 30) andalso
                    ((WrM band xav_bit(xav_i1(Ins))) =:= 0)) of
                    true -> xav_i1(Ins);
                    false -> case ((Op =:= bl) orelse (Op =:= blr) orelse (not ((xav_a64_gpr_write_mask(Ins) band 1) =:= 0))) of
                        true -> -1;
                        false -> xav_a64_t5_pred_arg_reg(
                            Imap,
                            al_wrap((J - 1)),
                            Lim,
                            (WrM bor (xav_a64_gpr_write_mask(Ins) band 1073741823))
                        )
                    end
                end
            end
    end.

%% True when a stack load `ins` overlaps a stack word carrying `hi`-only static taint (`eslots` bit 16).
% -spec xav_a64_load_reads_hi_p(list(), list()) -> boolean().
xav_a64_load_reads_hi_p(Ins, St) ->
    Op = al_car(Ins),
    W = xav_a64_load_width(Op),
    case ((W =:= 0) orelse (al_len(al_at(St, 23)) =:= 0) orelse (xav_a64_dyn_index(Ins) >= 0)) of
        true -> nil;
        false ->
            B = case ((Op =:= 'ldp-off') orelse
                (Op =:= 'ldp-post') orelse
                (Op =:= 'ldp-d-off') orelse
                (Op =:= 'ldp-q-off')) of
                true -> xav_i3(Ins);
                false -> xav_i2(Ins)
            end,
            {values, IsStk, Boff} = xav_a64_stk_base_off(B, St),
            case al_truthy(IsStk) of
                true ->
                    begin
                        Lo = al_wrap((Boff + xav_a64_load_off(Ins))),
                        xav_a64_word_bit_overlap_p(al_at(St, 23), Lo, al_wrap((Lo + W)), 16)
                    end;
                false -> nil
            end
    end.

%% Fold the keys of word map `src` (one of `a`/`b`) into `acc` at a CFG join: a bit in `and-m` holds only when it holds
%% on both edges (a missing key reads 0), every other bit when it holds on either edge; zero values are dropped. Each
%% key's result depends on that key alone, so the unordered zero-allocation map-fold replaces a sorted key list.
% -spec xav_a64_word_merge(xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), integer(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_word_merge(Src, A, B, AndM, Acc) ->
    al_map_fold(fun(M, K, _V) -> Va = al_map_get_or(A, K, 0),
    Vb = al_map_get_or(B, K, 0),
    V = (((Va band Vb) band AndM) bor ((Va bor Vb) band (AndM bxor 31))),
    case (V =:= 0) of
        true -> case maps:is_key(K, M) of
            true -> maps:remove(K, M);
            false -> M
        end;
        false -> case (al_map_get_or(M, K, -1) =:= V) of
            true -> M;
            false -> al_put(M, K, V)
        end
    end end, Acc, Src).

%% Merge closure provenance at a CFG join: eligible registers and eligible stack words must hold on both edges, while a
%% forged or static-address-tainted word on either edge stays so.
% -spec xav_a64_elig_merge(list(), list()) -> {integer(), xai_int_int_map(), xai_int_int_map()}.
xav_a64_elig_merge(A, B) ->
    Ea = al_at(A, 23),
    Eb = al_at(B, 23),
    Ta = al_at(A, 24),
    Tb = al_at(B, 24),
    {values, (al_at(A, 22) band al_at(B, 22)), case (Ea =:= Eb) of
    true -> Ea;
    false -> xav_a64_word_merge(Eb, Ea, Eb, 1, xav_a64_word_merge(Ea, Ea, Eb, 1, Ea))
end, case (Ta =:= Tb) of
    true -> Ta;
    false -> xav_a64_word_merge(Tb, Ta, Tb, 16, xav_a64_word_merge(Ta, Ta, Tb, 16, Ta))
end}.

%% Re-mark each 8-byte word in `[w, ehi)` overwritten by a store spanning `[elo, ehi)` (`m` has the overlapped keys
%% removed, `old` is the map before the store, `dsa` whether the stored data is tainted): a whole word written by GPR
%% `src` takes its eligibility and taint (preserving `hi`-only taint in bit 16 on `es-p` stack words), a whole FP/SIMD
%% word only `dsa`, and a partial write keeps old taint + `dsa` + old stack-word bits 4,8,16.
% -spec xav_a64_word_mark_loop(list(), xai_int_int_map(), xai_int_int_map(), integer(), integer(), integer(), integer(), integer(), boolean(), boolean()) -> xai_int_int_map().
xav_a64_word_mark_loop(Ins, M, Old, W, Elo, Ehi, Em, SaRaw, Dsa, EsP) ->
    case (W >= Ehi) of
        true -> M;
        false ->
            Whole = ((Elo =< W) andalso (Ehi >= al_wrap((W + 8)))),
            Src = case al_truthy(Whole) of
                true -> xav_a64_word_src(Ins, W, Elo);
                false -> -1
            end,
            Fpw = case al_truthy(Whole) of true -> xav_a64_fp_store_op_p(al_car(Ins)); false -> nil end,
            E = xav_a64_elig_reg_p(Src, Em),
            SaLo = (SaRaw band 1073741823),
            SaHi = (SaRaw bsr 30),
            SaAll = (SaLo bor SaHi),
            SLo = case (Src >= 0) of
                true -> ((Src < 30) andalso
                    (not ((case al_truthy(EsP) of
                        true -> SaLo;
                        false -> SaAll
                    end band xav_bit(Src)) =:= 0)));
                false -> case al_truthy(Fpw) of
                    true -> Dsa;
                    false -> case ((al_map_get_or(Old, W, 0) band 2) =:= 2) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            Dsa
                    end
                end
            end,
            SHi = case al_truthy(EsP) of
                true ->
                    case (Src >= 0) of
                        true -> ((Src < 30) andalso (not ((SaHi band xav_bit(Src)) =:= 0)));
                        false -> case al_truthy(Fpw) of
                            true -> nil;
                            false -> (not ((al_map_get_or(Old, W, 0) band 16) =:= 0))
                        end
                    end;
                false -> nil
            end,
            V = ((case (E =:= EsP) of
    true -> 1;
    false -> 0
end bor (case al_truthy(SLo) of
    true -> 2;
    false -> 0
end bor case al_truthy(SHi) of
    true -> 16;
    false -> 0
end)) bor case al_truthy(Whole) of
    true -> 0;
    false -> (al_map_get_or(Old, W, 0) band 12)
end),
            xav_a64_word_mark_loop(
                Ins,
                case (V =:= 0) of
                    true -> M;
                    false -> al_put(M, W, V)
                end,
                Old,
                al_wrap((W + 8)),
                Elo,
                Ehi,
                Em,
                SaRaw,
                Dsa,
                EsP
            )
    end.

%% True when `op` stores an FP/SIMD register (its words are never eligible; their taint comes from `fsa-m`).
% -spec xav_a64_fp_store_op_p(any()) -> boolean().
xav_a64_fp_store_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off' -> true;
        _ -> nil
    end.

%% Advance the eligible stack-slot set `eslots` and the forged TC-word set `tcf` across one store, call or sp change:
%% stores re-mark every word they overlap (xav-a64-word-mark-loop), while a call (the callee's frame) and raising sp
%% release the stack words below sp (xav-a64-del-below: no longer eligible, still tainted); a call with `csa` bit 40
%% (`tc-out`) marks sentinel `-16` in `tcf` so subsequent reloads from TC extra-arg words stay static-address tainted.
% -spec xav_a64_step_words(list(), list(), integer(), integer(), boolean()) -> {xai_int_int_map(), xai_int_int_map()}.
xav_a64_step_words(Ins, St, Nsp, Csa, TcoP) ->
    Op = al_car(Ins),
    Es = al_at(St, 23),
    Tcf = al_at(St, 24),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= lbl; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= cset; AlCase_1 =:= movk; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm -> case ((Nsp > al_at(St, 0)) andalso (al_len(Es) > 0)) of
            true -> {values, xav_a64_del_below(Es, Nsp), Tcf};
            false -> {values, Es, Tcf}
        end;
        _ -> Em = al_at(St, 22),
        {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
        {values, IsStk, Boff} = case al_truthy(IsSt) of
            true -> xav_a64_stk_base_off(Base, St);
            false -> {values, nil, 0}
        end,
        {values, IsTc, Toff} = case (al_truthy(IsSt) andalso (not al_truthy(IsStk))) of
            true -> xav_a64_tc_base_off(Base, al_at(St, 14));
            false -> {values, nil, 0}
        end,
        SaRaw = al_at(St, 25),
        Sa = ((SaRaw band 1073741823) bor (SaRaw bsr 30)),
        Dsa = case al_truthy(xav_a64_fp_store_op_p(Op)) of
            true ->
                (not ((al_at(St, 28) band (xav_a64_vbit(xav_i1(Ins)) bor case ((Op =:= 'stp-d-off') orelse (Op =:= 'stp-q-off')) of
    true -> xav_a64_vbit(xav_i2(Ins));
    false -> 0
end)) =:= 0));
            false -> xav_a64_store_data_sa_p(Ins, Sa)
        end,
        Es1 = case al_truthy(IsStk) of
            true ->
                Elo = al_wrap((Boff + Lo)),
                Ehi = al_wrap((Boff + Hi)),
                xav_a64_word_mark_loop(
                    Ins,
                    xav_a64_del_overlap(Es, Elo, Ehi),
                    Es,
                    (Elo band -8),
                    Elo,
                    Ehi,
                    Em,
                    SaRaw,
                    Dsa,
                    true
                );
            false -> Es
        end,
        Tcf0 = case al_truthy(IsTc) of
            true ->
                Elo_1 = al_wrap((Toff + Lo)),
                Ehi_1 = al_wrap((Toff + Hi)),
                M0 = xav_a64_word_mark_loop(
                    Ins,
                    xav_a64_del_overlap(Tcf, Elo_1, Ehi_1),
                    Tcf,
                    (Elo_1 band -8),
                    Elo_1,
                    Ehi_1,
                    Em,
                    SaRaw,
                    Dsa,
                    nil
                ),
                case (al_truthy(TcoP) andalso
                    (not al_truthy(Dsa)) andalso
                    (Elo_1 >= 512) andalso
                    (Elo_1 < 768) andalso
                    ((Elo_1 band 7) =:= 0) andalso
                    (Ehi_1 =:= al_wrap((Elo_1 + 8)))) of
                    true -> al_put(M0, Elo_1, (al_map_get_or(M0, Elo_1, 0) bor 16));
                    false -> M0
                end;
            false -> Tcf
        end,
        Tcf1 = case (((Op =:= bl) orelse (Op =:= blr)) andalso (not ((Csa band 1099511627776) =:= 0))) of
            true -> al_put(xav_a64_tcf_clr_ovr(Tcf0), -16, 2);
            false -> Tcf0
        end,
        Lim = case ((Op =:= bl) orelse (Op =:= blr)) of
            true -> al_at(St, 0);
            false -> case (Nsp > al_at(St, 0)) of
                true -> Nsp;
                false -> 1
            end
        end,
        {values, case ((Lim > 0) orelse (al_len(Es1) =:= 0)) of
    true -> Es1;
    false -> xav_a64_del_below(Es1, Lim)
end, Tcf1}
    end.

%% Accumulate return summary at `ret` from `(p0, p1, fp0, fp1, fph, tc, x0k, x0-nt5, x1-nt5)` for GPR lanes in `ret-m`
%% into 8-vec `acc`; sets `gen` bit 41 (`may-t5`) / bit 42 (`x1-may-t5`) when `x0`/`x1` carries generated static taint
%% not proven `(x & 7) != 5`.
% -spec xav_a64_sa_acc_ret(integer(), integer(), integer(), integer(), integer(), any(), integer(), boolean(), boolean(), integer(), list()) -> list().
xav_a64_sa_acc_ret(P0, P1, Fp0, Fp1, Fph, Tc, X0k, X0Nt5, X1Nt5, RetM, Acc) ->
    Gen0a = al_at(Acc, 0),
    Gen0b = case ((not ((RetM band 1) =:= 0)) andalso
        (not ((P0 band 1024) =:= 0)) andalso
        (not al_truthy(X0Nt5))) of
        true -> (Gen0a bor 2199023255552);
        false -> Gen0a
    end,
    Gen0 = case ((not ((RetM band 2) =:= 0)) andalso
        (not (((P0 bsr 12) band 1024) =:= 0)) andalso
        (not al_truthy(X1Nt5))) of
        true -> (Gen0b bor 4398046511104);
        false -> Gen0b
    end,
    G00 = al_at(Acc, 1),
    G10 = al_at(Acc, 2),
    F00 = al_at(Acc, 3),
    F10 = al_at(Acc, 4),
    Meta0 = al_at(Acc, 5),
    Ek0 = al_at(Acc, 6),
    Tco = xav_a64_sa_tc_out(Tc),
    MvUsed = ((not ((Tco band 2048) =:= 0)) orelse
        (not ((P0 band 576601524159907840) =:= 0)) orelse
        (not ((P1 band 34368129024) =:= 0)) orelse
        (not ((Fp0 band 576601524159907840) =:= 0)) orelse
        (not ((Fp1 band 140771856484352) =:= 0))),
    Tcr0 = case al_truthy(MvUsed) of
        true -> (al_at(Acc, 7) bor 4294967296);
        false -> al_at(Acc, 7)
    end,
    Ek1 = case ((not ((RetM band 2) =:= 0)) andalso (not (((P0 bsr 12) band 1024) =:= 0))) of
        true -> xav_a64_sa_errk_join(Ek0, X0k);
        false -> Ek0
    end,
    {values, Gn1, G01, G11} = case ((RetM band 1) =:= 0) of
        true -> {values, Gen0, G00, G10};
        false -> xav_a64_sa_acc_gpr(0, (P0 band 4095), Gen0, G00, G10)
    end,
    {values, Gn2, G02, G12} = case ((RetM band 2) =:= 0) of
        true -> {values, Gn1, G01, G11};
        false -> xav_a64_sa_acc_gpr(1, ((P0 bsr 12) band 4095), Gn1, G01, G11)
    end,
    {values, Gn3, G03, G13} = case ((RetM band 4) =:= 0) of
        true -> {values, Gn2, G02, G12};
        false -> xav_a64_sa_acc_gpr(2, ((P0 bsr 24) band 4095), Gn2, G02, G12)
    end,
    {values, Gn4, G04, G14} = case ((RetM band 8) =:= 0) of
        true -> {values, Gn3, G03, G13};
        false -> xav_a64_sa_acc_gpr(3, ((P0 bsr 36) band 4095), Gn3, G03, G13)
    end,
    {values, Gn5, G05, G15} = case ((RetM band 16) =:= 0) of
        true -> {values, Gn4, G04, G14};
        false -> xav_a64_sa_acc_gpr(4, ((P0 bsr 48) band 4095), Gn4, G04, G14)
    end,
    {values, Gn6, G06, G16} = case ((RetM band 32) =:= 0) of
        true -> {values, Gn5, G05, G15};
        false -> xav_a64_sa_acc_gpr(5, (P1 band 4095), Gn5, G05, G15)
    end,
    {values, Gn7, G07, G17} = case ((RetM band 64) =:= 0) of
        true -> {values, Gn6, G06, G16};
        false -> xav_a64_sa_acc_gpr(6, ((P1 bsr 12) band 4095), Gn6, G06, G16)
    end,
    {values, Gn8, G08, G18} = case ((RetM band 128) =:= 0) of
        true -> {values, Gn7, G07, G17};
        false -> xav_a64_sa_acc_gpr(7, ((P1 bsr 24) band 4095), Gn7, G07, G17)
    end,
    case ((Fp0 =:= 0) andalso (Fp1 =:= 0) andalso (Fph =:= 0)) of
        true ->
            Gn18 = case ((Tco band 1024) =:= 0) of
                true -> Gn8;
                false -> (Gn8 bor 1099511627776)
            end,
            Meta1 = case ((Tco band 1023) =:= 0) of
                true -> Meta0;
                false -> (Meta0 bor al_wrap(((Tco band 1023) bsl 10)))
            end,
            al_vec([Gn18, G08, G18, F00, F10, Meta1, Ek1, Tcr0]);
        false ->
            {values, Gn9, F01, F11} = xav_a64_sa_acc_fp(0, (Fp0 band 4095), Gn8, F00, F10),
            {values, Gn10, F02, F12} = xav_a64_sa_acc_fp(1, ((Fp0 bsr 12) band 4095), Gn9, F01, F11),
            {values, Gn11, F03, F13} = xav_a64_sa_acc_fp(2, ((Fp0 bsr 24) band 4095), Gn10, F02, F12),
            {values, Gn12, F04, F14} = xav_a64_sa_acc_fp(3, ((Fp0 bsr 36) band 4095), Gn11, F03, F13),
            {values, Gn13, F05, F15} = xav_a64_sa_acc_fp(4, ((Fp0 bsr 48) band 4095), Gn12, F04, F14),
            {values, Gn14, F06, F16} = xav_a64_sa_acc_fp(5, (Fp1 band 4095), Gn13, F05, F15),
            {values, Gn15, F07, F17} = xav_a64_sa_acc_fp(6, ((Fp1 bsr 12) band 4095), Gn14, F06, F16),
            {values, Gn16, F08, F18} = xav_a64_sa_acc_fp(7, ((Fp1 bsr 24) band 4095), Gn15, F07, F17),
            Fg = (Fph band 65535),
            Fi = (Fph bsr 16),
            Up = ((Fp1 bsr 36) band 4095),
            Gn17 = case ((not (Fg =:= 0)) andalso (not ((Up band 1024) =:= 0))) of
                true -> (Gn16 bor al_wrap((Fg bsl 24)));
                false -> Gn16
            end,
            Gn18_1 = case ((Tco band 1024) =:= 0) of
                true -> Gn17;
                false -> (Gn17 bor 1099511627776)
            end,
            FhiPt = (case (Fg =:= 0) of
    true -> 0;
    false -> (Up band 1023)
end bor case (Fi =:= 0) of
    true -> 0;
    false -> 256
end),
            FhiM = (case ((Up band 1023) =:= 0) of
    true -> 0;
    false -> Fg
end bor Fi),
            Meta1_1 = (Meta0 bor (al_wrap(((Tco band 1023) bsl 10)) bor (al_wrap((FhiPt bsl 20)) bor al_wrap((FhiM bsl 30))))),
            al_vec([Gn18_1, G08, G18, F08, F18, Meta1_1, Ek1, Tcr0])
    end.

%% Resolve summary `(values is-user sv rt-pm)` for direct target `tgt` (handling `rt_tail_guard`, `rt_*`, and arity-scoped
%% `clo-gen`/`clo-stin`).
% -spec xav_a64_sa_resolve_tgt(any(), map(), integer(), integer(), xai_int_int_map(), any(), integer()) -> {boolean(), any(), integer()}.
xav_a64_sa_resolve_tgt(Tgt, Sums, CloGen, CloStin, CloAstin, Imap, Idx) ->
    Ar = case ((is_tuple(Imap) andalso element(1, Imap) =:= al_vec) andalso (Tgt =:= "rt_call_clo")) of
        true -> K = xav_a64_sa_find_movz(
            Imap,
            al_wrap((Idx - 1)),
            case (al_wrap((Idx - 8)) > 0) of
                true -> al_wrap((Idx - 8));
                false -> 0
            end,
            1
        ),
        case (K >= 0) of
            true -> K;
            false -> -1
        end;
        false -> case ((is_tuple(Imap) andalso element(1, Imap) =:= al_vec) andalso (Tgt =:= "rt_b_funcall")) of
            true -> K_1 = xav_a64_sa_find_movz(
                Imap,
                al_wrap((Idx - 1)),
                case (al_wrap((Idx - 8)) > 0) of
                    true -> al_wrap((Idx - 8));
                    false -> 0
                end,
                0
            ),
            case (K_1 >= 1) of
                true -> al_wrap((K_1 - 1));
                false -> -1
            end;
            false -> case ((is_tuple(Imap) andalso element(1, Imap) =:= al_vec) andalso (Tgt =:= "rt_tail_guard")) of
                true -> xav_a64_sa_ind_call_arity(
                    Imap,
                    al_wrap((Idx - 1)),
                    case (al_wrap((Idx - 16)) > 0) of
                        true -> al_wrap((Idx - 16));
                        false -> 0
                    end
                );
                false -> -1
            end
        end
    end,
    Cs = xav_a64_sa_cstin_for(CloStin, CloAstin, Ar),
    IndSv = al_vec([
        CloGen,
        0,
        0,
        0,
        0,
        Cs,
        -281474976710657,
        case ((Cs band 512) =:= 0) of
            true -> 0;
            false -> 8589934591
        end
    ]),
    case (not is_list(Tgt)) of
        true -> {values, nil, IndSv, 0};
        false -> case ((Tgt =:= "rt_call_clo") orelse (Tgt =:= "rt_b_funcall") orelse (Tgt =:= "rt_b_apply")) of
            true -> {values, nil, IndSv, 0};
            false -> case (Tgt =:= "rt_tail_guard") of
                true -> Tg = case ((is_tuple(Imap) andalso element(1, Imap) =:= al_vec) andalso (Idx > 0)) of
                    true -> xav_a64_blk_reg_src(Imap, al_wrap((Idx - 1)), 10, 256, true);
                    false -> nil
                end,
                case is_list(Tg) of
                    true ->
                        case al_truthy(xav_str_starts_with_p(Tg, "rt_")) of
                            true ->
                                case ((Tg =:= "rt_call_clo") orelse (Tg =:= "rt_b_funcall") orelse (Tg =:= "rt_b_apply")) of
                                    true -> {values, nil, IndSv, 0};
                                    false -> {values, nil, nil, xav_a64_rt_sa_pass_mask(Tg)}
                                end;
                            false -> {values, true, al_map_get_or(Sums, Tg, nil), 0}
                        end;
                    false -> {values, nil, IndSv, 0}
                end;
                false -> case al_truthy(xav_str_starts_with_p(Tgt, "rt_")) of
                    true -> {values, nil, nil, xav_a64_rt_sa_pass_mask(Tgt)};
                    false -> {values, true, al_map_get_or(Sums, Tgt, nil), 0}
                end
            end
        end
    end.

%% Pick the first register in `(0..7)` that carries a 48-bit constant on the side(s) required by `want-a`/`want-b` and
%% differs from the other edge (when `both-p`, require both edges to hold distinct 48-bit constants).
% local
% -spec xav_a64_disc_pick_reg(xai_int_int_map(), xai_int_int_map(), integer(), boolean(), boolean(), boolean()) -> {integer(), boolean(), boolean()}.
xav_a64_disc_pick_reg(Ca, Cb, R, WantA, WantB, BothP) ->
    case (R > 7) of
        true -> {values, -1, nil, nil};
        false ->
            Ha = case maps:is_key(R, Ca) of true -> xav_a64_k48_p(maps:get(R, Ca, nil)); false -> nil end,
            Hb = case maps:is_key(R, Cb) of true -> xav_a64_k48_p(maps:get(R, Cb, nil)); false -> nil end,
            case (al_truthy(case al_truthy(BothP) of
                    true -> case al_truthy(Ha) of true -> Hb; false -> nil end;
                    false ->
                        case case al_truthy(WantA) of true -> Ha; false -> nil end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case al_truthy(WantB) of true -> Hb; false -> nil end
                        end
                end) andalso
                (not (al_truthy(Ha) andalso al_truthy(Hb) andalso (maps:get(R, Ca, nil) =:= maps:get(R, Cb, nil))))) of
                true -> {values, R, Ha, Hb};
                false -> xav_a64_disc_pick_reg(Ca, Cb, al_wrap((R + 1)), WantA, WantB, BothP)
            end
    end.

%% Remove all discriminant-correlation keys (`100..104`) from `consts` map `c`.
% -spec xav_a64_del_disc_consts(xai_int_int_map()) -> xai_int_int_map().
xav_a64_del_disc_consts(C) ->
    C0 = case maps:is_key(100, C) of
        true -> maps:remove(100, C);
        false -> C
    end,
    C1 = case maps:is_key(101, C0) of
        true -> maps:remove(101, C0);
        false -> C0
    end,
    C2 = case maps:is_key(102, C1) of
        true -> maps:remove(102, C1);
        false -> C1
    end,
    C3 = case maps:is_key(103, C2) of
        true -> maps:remove(103, C2);
        false -> C2
    end,
    case maps:is_key(104, C3) of
        true -> maps:remove(104, C3);
        false -> C3
    end.

%% Record or preserve diamond discriminant correlation `(100 -> k-err, 101 -> tgt, 102 -> dreg, optional 103 -> sw)` in
%% `consts`: `tgt < 0` or `sw < 0` names a unique `eslots` word and `tgt > 0` names a 30-bit GPR `sa-m` mask whose taint
%% holds only when `dreg == k-err`.
% -spec xav_a64_merge_disc_consts(xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_merge_disc_consts(C0, Ca, Cb, Ea, Eb, Saa, Sab) ->
    case ((al_len(Ca) =:= 0) andalso (al_len(Cb) =:= 0)) of
        true -> C0;
        false ->
            C1 = xav_a64_del_disc_consts(C0),
            SaA = ((Saa band 1073741823) bor (Saa bsr 30)),
            SaB = ((Sab band 1073741823) bor (Sab bsr 30)),
            Ka = xav_a64_merge_disc_keep(C1, Ca, Cb, Eb, SaB),
            Kb = case (Ka =:= nil orelse Ka =:= []) of
                true -> xav_a64_merge_disc_keep(C1, Cb, Ca, Ea, SaA);
                false -> nil
            end,
            case (not (Ka =:= nil orelse Ka =:= [])) of
                true -> Ka;
                false -> case (not (Kb =:= nil orelse Kb =:= [])) of
                    true -> Kb;
                    false -> Wa = xav_a64_disc_uniq_slot(Ea, Eb),
                    Wb = xav_a64_disc_uniq_slot(Eb, Ea),
                    Ra = (SaA band (SaB bxor 1073741823)),
                    Rb = (SaB band (SaA bxor 1073741823)),
                    NeedA = (((Wa < 0) andalso (Wb =:= 0)) orelse ((Ra > 0) andalso (Rb =:= 0))),
                    NeedB = (((Wb < 0) andalso (Wa =:= 0)) orelse ((Rb > 0) andalso (Ra =:= 0))),
                    case ((not al_truthy(NeedA)) andalso (not al_truthy(NeedB))) of
                        true -> C1;
                        false ->
                            {values, Dr0, Ha0, Hb0} = xav_a64_disc_pick_reg(Ca, Cb, 0, NeedA, NeedB, true),
                            {values, Dr, Ha, Hb} = case (Dr0 >= 0) of
                                true -> {values, Dr0, Ha0, Hb0};
                                false -> xav_a64_disc_pick_reg(Ca, Cb, 0, NeedA, NeedB, nil)
                            end,
                            case (Dr < 0) of
                                true -> C1;
                                false -> case (al_truthy(Ha) andalso (Wa < 0) andalso (Wb =:= 0)) of
                                    true -> al_put(al_put(al_put(C1, 100, maps:get(Dr, Ca, nil)), 101, Wa), 102, Dr);
                                    false -> case (al_truthy(Hb) andalso (Wb < 0) andalso (Wa =:= 0)) of
                                        true -> al_put(al_put(al_put(C1, 100, maps:get(Dr, Cb, nil)), 101, Wb), 102, Dr);
                                        false -> case (al_truthy(Ha) andalso (Ra > 0) andalso (Rb =:= 0)) of
                                            true -> al_put(al_put(al_put(C1, 100, maps:get(Dr, Ca, nil)), 101, Ra), 102, Dr);
                                            false -> case (al_truthy(Hb) andalso (Rb > 0) andalso (Ra =:= 0)) of
                                                true -> al_put(al_put(al_put(C1, 100, maps:get(Dr, Cb, nil)), 101, Rb), 102, Dr);
                                                false -> C1
                                            end
                                        end
                                    end
                                end
                            end
                    end
                end
            end
    end.

%% Invalidate `(100 -> k-err, 101 -> tgt, 102 -> dreg, 103 -> sw, 104 -> dmask)` in `consts` when all discriminant copies
%% are written (tracking `mov-rr` copies of `dreg` in `104`), a tracked GPR in `tgt > 0` is written (preserving `mov-rr`/
%% `csel` aliases and recording frame spills into `103`), or `sp`/a store invalidates `tgt < 0` or `103`.
% -spec xav_a64_inval_disc_consts(xai_int_int_map(), list(), list(), integer(), integer()) -> xai_int_int_map().
xav_a64_inval_disc_consts(C, Ins, St, Wmask, Nsp) ->
    W = maps:get(101, C, nil),
    Dr = al_map_get_or(C, 102, 0),
    Dm0 = al_map_get_or(C, 104, xav_bit(Dr)),
    Op = al_car(Ins),
    MvOk = case (Op =:= 'mov-rr') of
        true ->
            case al_truthy(fixnump(xav_i1(Ins))) of
                true ->
                    case al_truthy(fixnump(xav_i2(Ins))) of
                        true ->
                            ((xav_i1(Ins) >= 0) andalso
                                (xav_i1(Ins) < 30) andalso
                                (xav_i2(Ins) >= 0) andalso
                                (xav_i2(Ins) < 30));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Dm = case (al_truthy(MvOk) andalso (not ((Dm0 band xav_bit(xav_i2(Ins))) =:= 0))) of
        true -> (Dm0 bor xav_bit(xav_i1(Ins)));
        false -> (Dm0 band (Wmask bxor 1073741823))
    end,
    case (Dm =:= 0) of
        true -> xav_a64_del_disc_consts(C);
        false ->
            Dr1 = case (not ((Dm band xav_bit(Dr)) =:= 0)) of
                true -> Dr;
                false -> xav_a64_first_bit(Dm, 0)
            end,
            C0a = case (Dr1 =:= Dr) of
                true -> C;
                false -> al_put(C, 102, Dr1)
            end,
            C0 = case (not (Dm =:= xav_bit(Dr1))) of
                true -> al_put(C0a, 104, Dm);
                false -> case maps:is_key(104, C0a) of
                    true -> maps:remove(104, C0a);
                    false -> C0a
                end
            end,
            C1 = case (maps:is_key(103, C0) andalso
                al_truthy(begin
                    Sw = maps:get(103, C0, nil),
                    case (Nsp > Sw) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            begin
                                {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
                                case al_truthy(IsSt) of
                                    true ->
                                        begin
                                            {values, IsStk, Boff} = xav_a64_stk_base_off(Base, St),
                                            case al_truthy(IsStk) of
                                                true ->
                                                    ((al_wrap((Boff + Lo)) < al_wrap((Sw + 8))) andalso (al_wrap((Boff + Hi)) > Sw));
                                                false -> nil
                                            end
                                        end;
                                    false -> nil
                                end
                            end
                    end
                end)) of
                true -> maps:remove(103, C0);
                false -> C0
            end,
            C2 = case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
                (W > 0) andalso
                al_truthy(al_at(St, 1)) andalso
                (xav_i2(Ins) =:= 29) andalso
                al_truthy(fixnump(xav_i3(Ins))) andalso
                (xav_i3(Ins) < 0) andalso
                al_truthy(fixnump(xav_i1(Ins))) andalso
                (xav_i1(Ins) >= 0) andalso
                (xav_i1(Ins) < 30) andalso
                (not ((W band xav_bit(xav_i1(Ins))) =:= 0))) of
                true -> al_put(C1, 103, al_wrap((al_at(St, 3) + xav_i3(Ins))));
                false -> C1
            end,
            case (al_truthy(MvOk) andalso (W > 0) andalso (not ((W band xav_bit(xav_i2(Ins))) =:= 0))) of
                true -> al_put(C2, 101, (W bor xav_bit(xav_i1(Ins))));
                false -> case ((Op =:= csel) andalso
                    (W > 0) andalso
                    al_truthy(fixnump(xav_i1(Ins))) andalso
                    al_truthy(fixnump(xav_i2(Ins))) andalso
                    al_truthy(fixnump(xav_i3(Ins))) andalso
                    (xav_i1(Ins) >= 0) andalso
                    (xav_i1(Ins) < 30) andalso
                    (xav_i2(Ins) >= 0) andalso
                    (xav_i2(Ins) < 30) andalso
                    (xav_i3(Ins) >= 0) andalso
                    (xav_i3(Ins) < 30) andalso
                    al_truthy(begin
                        Sa = ((al_at(St, 25) band 1073741823) bor (al_at(St, 25) bsr 30)),
                        (((not ((W band xav_bit(xav_i2(Ins))) =:= 0)) andalso ((Sa band xav_bit(xav_i3(Ins))) =:= 0)) orelse
                            ((not ((W band xav_bit(xav_i3(Ins))) =:= 0)) andalso ((Sa band xav_bit(xav_i2(Ins))) =:= 0)))
                    end)) of
                    true -> al_put(C2, 101, (W bor xav_bit(xav_i1(Ins))));
                    false -> case (W > 0) of
                        true -> case ((Wmask band W) =:= 0) of
                            true -> C2;
                            false ->
                                Nw = (W band (Wmask bxor 1073741823)),
                                case (Nw > 0) of
                                    true -> al_put(C2, 101, Nw);
                                    false -> case maps:is_key(103, C2) of
                                        true -> al_put(maps:remove(103, C2), 101, maps:get(103, C2, nil));
                                        false -> xav_a64_del_disc_consts(C2)
                                    end
                                end
                        end;
                        false -> case ((Nsp > W) orelse
                            al_truthy(begin
                                {values, IsSt_1, Base_1, Lo_1, Hi_1} = xav_a64_store_span(Ins),
                                case al_truthy(IsSt_1) of
                                    true ->
                                        begin
                                            {values, IsStk_1, Boff_1} = xav_a64_stk_base_off(Base_1, St),
                                            case al_truthy(IsStk_1) of
                                                true ->
                                                    ((al_wrap((Boff_1 + Lo_1)) < al_wrap((W + 8))) andalso (al_wrap((Boff_1 + Hi_1)) > W));
                                                false -> nil
                                            end
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> xav_a64_del_disc_consts(C2);
                            false -> C2
                        end
                    end
                end
            end
    end.

%% Drop both `sa-m` halves for every register in `rm` and clear `eslots` bit 2 on `slot-w` (when `< 0`) on `st`.
% -spec xav_a64_st_drop_sa_mask(list(), integer(), integer()) -> list().
xav_a64_st_drop_sa_mask(St, Rm, SlotW) ->
    Sa = al_at(St, 25),
    M = (Rm band 1073741823),
    K = (M bxor 1073741823),
    Ns = case ((Sa =:= 0) orelse (M =:= 0)) of
        true -> Sa;
        false -> ((Sa band K) bor al_wrap((((Sa bsr 30) band K) bsl 30)))
    end,
    Es = al_at(St, 23),
    Ov = case (SlotW < 0) of
        true -> al_map_get_or(Es, SlotW, 0);
        false -> 0
    end,
    ClrEs = (not ((Ov band 18) =:= 0)),
    case ((Ns =:= Sa) andalso (not al_truthy(ClrEs))) of
        true -> St;
        false ->
            St1 = al_put(xav_a64_st_clone(St), 25, Ns),
            Nv = (Ov band 13),
            Es1 = case al_truthy(ClrEs) of
                true ->
                    case (Nv =:= 0) of
                        true -> maps:remove(SlotW, Es);
                        false -> al_put(Es, SlotW, Nv)
                    end;
                false -> Es
            end,
            al_put(St1, 23, Es1)
    end.

%% Scan backwards from `j` down to `lim` for the last `(bl tgt)` before a `cmp-r 0 rc` branch without any intervening
%% write to `x0` or `blr`; returns the `bl` index or -1.
% local
% -spec xav_a64_sa_disc_find_bl(list(), integer(), integer()) -> integer().
xav_a64_sa_disc_find_bl(Imap, J, Lim) ->
    case (J < Lim) of
        true -> -1;
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case (Op =:= bl) of
                true -> J;
                false -> case ((Op =:= blr) orelse (not ((xav_a64_gpr_write_mask(Ins) band 1) =:= 0))) of
                    true -> -1;
                    false -> xav_a64_sa_disc_find_bl(Imap, al_wrap((J - 1)), Lim)
                end
            end
    end.

%% Walk forward `imap[p..end)` after a discriminant-checked `(bl tgt)`, tracking `smask` (registers holding only `tgt`'s
%% `x1` return lane or clean constants), `cmask` (clean constants), and optional `x29` spill offset `soff < 0`.
% -spec xav_a64_sa_disc_fwd(list(), integer(), integer(), integer(), integer(), integer()) -> {integer(), integer()}.
xav_a64_sa_disc_fwd(Imap, P, End, Smask, Cmask, Soff) ->
    case ((P >= End) orelse ((Smask =:= 0) andalso (Soff =:= 0))) of
        true -> {values, Smask, Soff};
        false ->
            Ins = al_at(Imap, P),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn -> D = xav_i1(Ins),
                B = case (al_truthy(fixnump(D)) andalso (D >= 0) andalso (D < 30)) of
                    true -> xav_bit(D);
                    false -> 0
                end,
                xav_a64_sa_disc_fwd(
                    Imap,
                    al_wrap((P + 1)),
                    End,
                    (Smask band (B bxor 1073741823)),
                    (Cmask bor B),
                    Soff
                );
                'mov-rr' -> D_1 = xav_i1(Ins),
                Sr = xav_i2(Ins),
                B_1 = case (al_truthy(fixnump(D_1)) andalso (D_1 >= 0) andalso (D_1 < 30)) of
                    true -> xav_bit(D_1);
                    false -> 0
                end,
                Sb = case (al_truthy(fixnump(Sr)) andalso (Sr >= 0) andalso (Sr < 30)) of
                    true -> xav_bit(Sr);
                    false -> 0
                end,
                K = (B_1 bxor 1073741823),
                case (not ((Smask band Sb) =:= 0)) of
                    true -> xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, (Smask bor B_1), (Cmask band K), Soff);
                    false -> case (not ((Cmask band Sb) =:= 0)) of
                        true -> xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, (Smask band K), (Cmask bor B_1), Soff);
                        false -> xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, (Smask band K), (Cmask band K), Soff)
                    end
                end;
                csel -> D_2 = xav_i1(Ins),
                A = xav_i2(Ins),
                C = xav_i3(Ins),
                B_2 = case (al_truthy(fixnump(D_2)) andalso (D_2 >= 0) andalso (D_2 < 30)) of
                    true -> xav_bit(D_2);
                    false -> 0
                end,
                Ab = case (al_truthy(fixnump(A)) andalso (A >= 0) andalso (A < 30)) of
                    true -> xav_bit(A);
                    false -> 0
                end,
                Cb = case (al_truthy(fixnump(C)) andalso (C >= 0) andalso (C < 30)) of
                    true -> xav_bit(C);
                    false -> 0
                end,
                K_1 = (B_2 bxor 1073741823),
                As = (not ((Smask band Ab) =:= 0)),
                Ac = (not ((Cmask band Ab) =:= 0)),
                Cs = (not ((Smask band Cb) =:= 0)),
                Cc = (not ((Cmask band Cb) =:= 0)),
                case ((al_truthy(As) andalso al_truthy(Cs)) orelse
                    (al_truthy(As) andalso al_truthy(Cc)) orelse
                    (al_truthy(Cs) andalso al_truthy(Ac))) of
                    true -> xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, (Smask bor B_2), (Cmask band K_1), Soff);
                    false -> case (al_truthy(Ac) andalso al_truthy(Cc)) of
                        true -> xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, (Smask band K_1), (Cmask bor B_2), Soff);
                        false -> xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, (Smask band K_1), (Cmask band K_1), Soff)
                    end
                end;
                AlCase_2 when AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'str-x' -> R = xav_i1(Ins),
                B_3 = xav_i2(Ins),
                O = xav_i3(Ins),
                Rb = case (al_truthy(fixnump(R)) andalso (R >= 0) andalso (R < 30)) of
                    true -> xav_bit(R);
                    false -> 0
                end,
                Ns = case ((B_3 =:= 29) andalso (O < 0) andalso (not ((Smask band Rb) =:= 0))) of
                    true -> O;
                    false -> case ((B_3 =:= 29) andalso (O =:= Soff)) of
                        true -> 0;
                        false -> Soff
                    end
                end,
                xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, Smask, Cmask, Ns);
                _ -> K_2 = ((xav_a64_gpr_write_mask(Ins) band 1073741823) bxor 1073741823),
                xav_a64_sa_disc_fwd(Imap, al_wrap((P + 1)), End, (Smask band K_2), (Cmask band K_2), Soff)
            end
    end.

%% When `imap[s..e)` ends in `(cmp-r 0 rc) (bcond "eq"/"ne" _)` testing `x0 == k-test` against either a diamond
%% discriminant `(100 -> k-err, 101 -> w)` or a same-block `(bl tgt)` whose summary proves `x1` has generated static
%% taint only at `x0 == k-err != k-test` (with bit 25 `x1-gen-only` set), return `(values reg-mask slot-w)` to clear.
% -spec xav_a64_sa_disc_clear(list(), integer(), integer(), list(), map()) -> {integer(), integer()}.
xav_a64_sa_disc_clear(Imap, S, I0, St, Sums) ->
    case (I0 < al_wrap((S + 2))) of
        true -> {values, 0, 0};
        false ->
            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
            case (not (al_car(Ins1) =:= 'cmp-r')) of
                true -> {values, 0, 0};
                false ->
                    A = xav_i1(Ins1),
                    B = xav_i2(Ins1),
                    Consts = al_at(St, 13),
                    DmDr = case (maps:is_key(100, Consts) andalso maps:is_key(101, Consts)) of
                        true -> al_map_get_or(Consts, 104, xav_bit(al_map_get_or(Consts, 102, 0)));
                        false -> 0
                    end,
                    ADr = case al_truthy(fixnump(A)) of
                        true ->
                            ((A >= 0) andalso (A < 30) andalso (not ((DmDr band xav_bit(A)) =:= 0)));
                        false -> nil
                    end,
                    BDr = case al_truthy(fixnump(B)) of
                        true ->
                            ((B >= 0) andalso (B < 30) andalso (not ((DmDr band xav_bit(B)) =:= 0)));
                        false -> nil
                    end,
                    Rc = case al_truthy(ADr) of
                        true -> B;
                        false -> case al_truthy(BDr) of
                            true -> A;
                            false -> case (A =:= 0) of
                                true -> B;
                                false -> case (B =:= 0) of
                                    true -> A;
                                    false -> -1
                                end
                            end
                        end
                    end,
                    case ((Rc < 0) orelse
                        (not maps:is_key(Rc, Consts)) orelse
                        (not al_truthy(xav_a64_k48_p(maps:get(Rc, Consts, nil))))) of
                        true -> {values, 0, 0};
                        false ->
                            KTest = maps:get(Rc, Consts, nil),
                            FromC = case maps:is_key(100, Consts) of
                                true ->
                                    case maps:is_key(101, Consts) of
                                        true ->
                                            case (al_truthy(ADr) orelse al_truthy(BDr)) of
                                                true ->
                                                    (not (maps:get(100, Consts, nil) =:= KTest));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            T1 = case al_truthy(FromC) of
                                true -> maps:get(101, Consts, nil);
                                false -> 0
                            end,
                            Rm0 = case (al_truthy(FromC) andalso (T1 > 0)) of
                                true -> T1;
                                false -> 0
                            end,
                            So0 = case (al_truthy(FromC) andalso (T1 < 0)) of
                                true -> T1;
                                false -> case (al_truthy(FromC) andalso maps:is_key(103, Consts)) of
                                    true -> maps:get(103, Consts, nil);
                                    false -> 0
                                end
                            end,
                            case ((al_at(St, 25) =:= 0) andalso (al_len(al_at(St, 23)) =:= 0)) of
                                true -> {values, 0, 0};
                                false ->
                                    Lim = case (al_wrap((I0 - 18)) > S) of
                                        true -> al_wrap((I0 - 18));
                                        false -> S
                                    end,
                                    Bi = xav_a64_sa_disc_find_bl(Imap, al_wrap((I0 - 2)), Lim),
                                    Tgt = case (Bi >= 0) of
                                        true -> xav_i1(al_at(Imap, Bi));
                                        false -> nil
                                    end,
                                    Sv = case is_list(Tgt) of
                                        true -> al_map_get_or(Sums, Tgt, nil);
                                        false -> nil
                                    end,
                                    case ((is_tuple(Sv) andalso element(1, Sv) =:= al_vec) andalso
                                        (al_len(Sv) >= 7) andalso
                                        al_truthy(xav_a64_k48_p(al_at(Sv, 6))) andalso
                                        (not (al_at(Sv, 6) =:= KTest)) andalso
                                        (not ((al_at(St, 20) band 33554432) =:= 0))) of
                                        true ->
                                            {values, Rm, Soff} = xav_a64_sa_disc_fwd(Imap, al_wrap((Bi + 1)), al_wrap((I0 - 1)), 2, 0, 0),
                                            {values, (Rm0 bor Rm), case (al_truthy(al_at(St, 1)) andalso (Soff < 0)) of
    true -> al_wrap((al_at(St, 3) + Soff));
    false -> So0
end};
                                        false -> {values, Rm0, So0}
                                    end
                            end
                    end
            end
    end.

%% If `imap[j]` (or `imap[j-2]` across a single `cmp-i`/`bcond` guard with no intervening write to `r` or `[x29+off]`)
%% is `(ldur-x r 29 off)` / `(ldr-x r 29 off)` with `off < 0` and `st` is framed, drop `hi`-only taint (bit 16) -- or
%% both bits (`18`) when `both-p` -- from the corresponding `eslots` word `fpo + off`.
% -spec xav_a64_st_drop_slot_from_ld(list(), list(), integer(), integer(), boolean()) -> list().
xav_a64_st_drop_slot_from_ld(St, Imap, J, R, BothP) ->
    case ((not al_truthy(al_at(St, 1))) orelse (J < 0) orelse (R < 0) orelse (R >= 30)) of
        true -> St;
        false ->
            Ins0 = al_at(Imap, J),
            Ins = case (((al_car(Ins0) =:= 'ldur-x') orelse (al_car(Ins0) =:= 'ldr-x')) andalso
                (xav_i1(Ins0) =:= R) andalso
                (xav_i2(Ins0) =:= 29)) of
                true -> Ins0;
                false -> case ((J >= 2) andalso
                    (al_car(Ins0) =:= bcond) andalso
                    (al_car(al_at(Imap, al_wrap((J - 1)))) =:= 'cmp-i')) of
                    true -> al_at(Imap, al_wrap((J - 2)));
                    false -> Ins0
                end
            end,
            case (((al_car(Ins) =:= 'ldur-x') orelse (al_car(Ins) =:= 'ldr-x')) andalso
                (xav_i1(Ins) =:= R) andalso
                (xav_i2(Ins) =:= 29) andalso
                al_truthy(fixnump(xav_i3(Ins))) andalso
                (xav_i3(Ins) < 0)) of
                true ->
                    W = al_wrap((al_at(St, 3) + xav_i3(Ins))),
                    Es = al_at(St, 23),
                    Ov = al_map_get_or(Es, W, 0),
                    Clr = case al_truthy(BothP) of
                        true -> 18;
                        false -> 16
                    end,
                    case ((Ov band Clr) =:= 0) of
                        true -> St;
                        false ->
                            Nv = (Ov band (Clr bxor 31)),
                            al_put(xav_a64_st_clone(St), 23, case (Nv =:= 0) of
    true -> maps:remove(W, Es);
    false -> al_put(Es, W, Nv)
end)
                    end;
                false -> St
            end
    end.

%% Drop each spilled `4000+off` consts marker whose `x29` word `[off, off + 8)` store `ins` may overwrite (any span on a
%% stack base, every key on a frame pointer of unknown offset), skipping in O(1) when no `4000` spill sentinel is present.
% -spec xav_a64_consts_slot_inval(xai_int_int_map(), list(), list()) -> xai_int_int_map().
xav_a64_consts_slot_inval(C, Ins, St) ->
    case (not maps:is_key(4000, C)) of
        true -> C;
        false ->
            {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
            case (not al_truthy(IsSt)) of
                true -> C;
                false ->
                    {values, IsStk, Boff} = xav_a64_stk_base_off(Base, St),
                    Fpo = al_at(St, 3),
                    Alo = al_wrap((Boff + Lo)),
                    Ahi = al_wrap((Boff + Hi)),
                    All = case (not al_truthy(IsStk)) of
                        true ->
                            case (Base < 31) of true -> xav_a64_frame_ptr_reg_p(Base, St); false -> nil end;
                        false -> nil
                    end,
                    case ((not al_truthy(IsStk)) andalso (not al_truthy(All))) of
                        true -> C;
                        false ->
                            al_map_fold(fun(M, K, _V) -> case ((K >= 3000) andalso
        (K < 4000) andalso
        (al_truthy(All) orelse
            ((al_wrap((Fpo + al_wrap((K - 4000)))) < Ahi) andalso
                (al_wrap((Fpo + al_wrap((K - 3992)))) > Alo)))) of
        true -> maps:remove(K, M);
        false -> M
    end end, C, C)
                    end
            end
    end.

%% Track MV `:ok`/`:err` discriminant keys (`100..101`) and `rt_alloc_clo` exact target markers after `bl`, `cset`
%% unsigned-bound flags (`5000`), static-closure markers on `adr-lbl-add`, and `4000+off` frame spills/reloads.
% -spec xav_a64_step_consts_extra(atom(), list(), list(), list(), integer(), xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_step_consts_extra(Op, Ins, St, Ctx, Csa, Nconsts1, Idx) ->
    case Op of
        bl -> case ((xav_i1(Ins) =:= "rt_alloc_clo") andalso (Idx > 0) andalso al_vecp(al_at(Ctx, 3))) of
            true -> Cl = xav_a64_blk_reg_src(al_at(Ctx, 3), al_wrap((Idx - 1)), 0, 256, true),
            case (is_list(Cl) andalso maps:is_key(Cl, al_at(Ctx, 2))) of
                true ->
                    Sv = al_map_get_or(al_at(al_at(Ctx, 9), 0), Cl, nil),
                    Sm = case (Sv =:= nil orelse Sv =:= []) of
                        true -> 0;
                        false -> (al_at(Sv, 5) band 1023)
                    end,
                    al_put(Nconsts1, 0, al_wrap((-281474976711000 - Sm)));
                false -> Nconsts1
            end;
            false -> case (is_list(xav_i1(Ins)) andalso (not ((Csa band 2199023255552) =:= 0))) of
                true -> Sv_1 = al_map_get_or(al_at(al_at(Ctx, 9), 0), xav_i1(Ins), nil),
                case ((is_tuple(Sv_1) andalso element(1, Sv_1) =:= al_vec) andalso
                    (al_len(Sv_1) >= 7) andalso
                    al_truthy(xav_a64_k48_p(al_at(Sv_1, 6)))) of
                    true -> al_put(al_put(xav_a64_del_disc_consts(Nconsts1), 100, al_at(Sv_1, 6)), 101, 2);
                    false -> Nconsts1
                end;
                false -> Nconsts1
            end
        end;
        csel -> xav_a64_csel_disc_consts(Ins, St, Ctx, Nconsts1, Idx);
        cset -> D = xav_i1(Ins),
        Cc = xav_i2(Ins),
        case (al_truthy(fixnump(D)) andalso
            (D >= 0) andalso
            (D < 30) andalso
            ((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) andalso
            (Idx > 0) andalso
            al_vecp(al_at(Ctx, 3))) of
            true ->
                P1 = al_at(al_at(Ctx, 3), al_wrap((Idx - 1))),
                case ((al_car(P1) =:= 'cmp-i') andalso
                    al_truthy(fixnump(xav_i1(P1))) andalso
                    (xav_i1(P1) >= 0) andalso
                    (xav_i1(P1) < 30) andalso
                    (not (xav_i1(P1) =:= D)) andalso
                    al_truthy(fixnump(xav_i2(P1))) andalso
                    (xav_i2(P1) >= 1) andalso
                    (xav_i2(P1) < 4096)) of
                    true -> al_put(al_put(Nconsts1, al_wrap((5000 + D)), (al_wrap((xav_i1(P1) bsl 12)) bor xav_i2(P1))), 5030, 1);
                    false -> Nconsts1
                end;
            false -> Nconsts1
        end;
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x' -> case ((al_len(al_at(St, 13)) > 0) andalso
            (xav_i2(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i3(Ins))) andalso
            (xav_i3(Ins) < 0) andalso
            (xav_i3(Ins) >= -1000) andalso
            al_truthy(fixnump(xav_i1(Ins))) andalso
            (xav_i1(Ins) >= 0) andalso
            (xav_i1(Ins) < 30)) of
            true ->
                K = al_wrap((4000 + xav_i3(Ins))),
                V = al_map_get_or(al_at(St, 13), xav_i1(Ins), 0),
                case al_truthy(xav_a64_ro_mark_p(V)) of
                    true -> al_put(al_put(Nconsts1, K, V), 4000, 1);
                    false -> case maps:is_key(K, Nconsts1) of
                        true -> maps:remove(K, Nconsts1);
                        false -> Nconsts1
                    end
                end;
            false -> Nconsts1
        end;
        AlCase_2 when AlCase_2 =:= 'ldur-x'; AlCase_2 =:= 'ldr-x' -> case (maps:is_key(4000, Nconsts1) andalso
            (xav_i2(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i3(Ins))) andalso
            (xav_i3(Ins) < 0) andalso
            (xav_i3(Ins) >= -1000) andalso
            al_truthy(fixnump(xav_i1(Ins))) andalso
            (xav_i1(Ins) >= 0) andalso
            (xav_i1(Ins) < 30) andalso
            maps:is_key(al_wrap((4000 + xav_i3(Ins))), Nconsts1)) of
            true -> al_put(Nconsts1, xav_i1(Ins), maps:get(al_wrap((4000 + xav_i3(Ins))), Nconsts1, nil));
            false -> Nconsts1
        end;
        'stp-off' -> case ((al_len(al_at(St, 13)) > 0) andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (xav_i4(Ins) < 0) andalso
            (xav_i4(Ins) >= -125)) of
            true ->
                O1 = al_wrap((8 * xav_i4(Ins))),
                O2 = al_wrap((O1 + 8)),
                K1 = al_wrap((4000 + O1)),
                K2 = al_wrap((4000 + O2)),
                R1 = xav_i1(Ins),
                R2 = xav_i2(Ins),
                V1 = case (al_truthy(fixnump(R1)) andalso (R1 >= 0) andalso (R1 < 30)) of
                    true -> al_map_get_or(al_at(St, 13), R1, 0);
                    false -> 0
                end,
                V2 = case (al_truthy(fixnump(R2)) andalso (R2 >= 0) andalso (R2 < 30)) of
                    true -> al_map_get_or(al_at(St, 13), R2, 0);
                    false -> 0
                end,
                M1 = case al_truthy(xav_a64_ro_mark_p(V1)) of
                    true -> al_put(al_put(Nconsts1, K1, V1), 4000, 1);
                    false -> case maps:is_key(K1, Nconsts1) of
                        true -> maps:remove(K1, Nconsts1);
                        false -> Nconsts1
                    end
                end,
                case al_truthy(xav_a64_ro_mark_p(V2)) of
                    true -> al_put(al_put(M1, K2, V2), 4000, 1);
                    false -> case maps:is_key(K2, M1) of
                        true -> maps:remove(K2, M1);
                        false -> M1
                    end
                end;
            false -> Nconsts1
        end;
        'ldp-off' -> case ((al_len(Nconsts1) > 0) andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (xav_i4(Ins) < 0) andalso
            (xav_i4(Ins) >= -125)) of
            true ->
                O1_1 = al_wrap((8 * xav_i4(Ins))),
                O2_1 = al_wrap((O1_1 + 8)),
                K1_1 = al_wrap((4000 + O1_1)),
                K2_1 = al_wrap((4000 + O2_1)),
                R1_1 = xav_i1(Ins),
                R2_1 = xav_i2(Ins),
                M1_1 = case (al_truthy(fixnump(R1_1)) andalso
                    (R1_1 >= 0) andalso
                    (R1_1 < 30) andalso
                    maps:is_key(K1_1, Nconsts1)) of
                    true -> al_put(Nconsts1, R1_1, maps:get(K1_1, Nconsts1, nil));
                    false -> Nconsts1
                end,
                case (al_truthy(fixnump(R2_1)) andalso
                    (R2_1 >= 0) andalso
                    (R2_1 < 30) andalso
                    maps:is_key(K2_1, M1_1)) of
                    true -> al_put(M1_1, R2_1, maps:get(K2_1, M1_1, nil));
                    false -> M1_1
                end;
            false -> Nconsts1
        end;
        'adr-lbl-add' -> case ((xav_i3(Ins) =:= 4) andalso
            al_truthy(fixnump(xav_i1(Ins))) andalso
            (xav_i1(Ins) >= 0) andalso
            (xav_i1(Ins) < 30) andalso
            is_list(xav_i2(Ins)) andalso
            al_truthy(xav_sclo_lbl_p(xav_i2(Ins)))) of
            true ->
                Ls = xav_sclo_code_lbls(xav_i2(Ins)),
                Fe = al_at(Ctx, 5),
                Sums = al_at(al_at(Ctx, 9), 0),
                Ok = case (is_list(Ls) andalso Ls =/= []) of
                    true ->
                        xav_list_fold(
                            fun(A, F) -> case A of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> maps:is_key(F, Fe) end end,
                            nil,
                            Ls
                        );
                    false -> nil
                end,
                case (not al_truthy(Ok)) of
                    true -> Nconsts1;
                    false ->
                        Sm_1 = xav_list_fold(
                            fun(M, F_1) -> Sv_2 = al_map_get_or(Sums, F_1, nil),
                                case (Sv_2 =:= nil orelse Sv_2 =:= []) of
                                    true -> M;
                                    false -> (M bor (al_at(Sv_2, 5) band 1023))
                                end end,
                            0,
                            Ls
                        ),
                        al_put(Nconsts1, xav_i1(Ins), al_wrap((-281474976711000 - Sm_1)))
                end;
            false -> Nconsts1
        end;
        _ -> Nconsts1
    end.

%% Insert block id `b` into ascending deduplicated list `q` (O(1) on 1-2 element diamond frontiers, zero HAMT overhead).
% -spec xav_a64_sa_ins_blk(integer(), list()) -> list().
xav_a64_sa_ins_blk(B, Q) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> [B];
        false -> case (B =:= al_car(Q)) of
            true -> Q;
            false -> case (B < al_car(Q)) of
                true -> al_cons(B, Q);
                false -> al_cons(al_car(Q), xav_a64_sa_ins_blk(B, al_cdr(Q)))
            end
        end
    end.

%% Test whether GPR `r` (`0..28`) has its unboxed `nt5` bit (bits `30..58` of `tcm`) set.
% -spec xav_a64_tcm_nt5_p(integer(), integer()) -> boolean().
xav_a64_tcm_nt5_p(Tcm, R) ->
    ((R >= 0) andalso (R < 29) andalso (not (((Tcm bsr 30) band xav_bit(R)) =:= 0))).

%% Set or clear GPR `r`'s `nt5` bit (`30+r`) in packed `tcm` without altering low 30 TC-derived bits.
% -spec xav_a64_tcm_set_nt5(integer(), integer(), boolean()) -> integer().
xav_a64_tcm_set_nt5(Tcm, R, On) ->
    case ((R < 0) orelse (R >= 29)) of
        true -> Tcm;
        false ->
            B = al_wrap((1 bsl (al_wrap((30 + R)) band 63))),
            case al_truthy(On) of
                true -> (Tcm bor B);
                false -> (Tcm band (B bxor 576460752303423487))
            end
    end.

%% Compute 5-bit non-zero lane mask of a 60-bit packed 5x12-bit provenance word `w` in O(1) without loops.
% local
% -spec xav_a64_p5_nz(integer()) -> integer().
xav_a64_p5_nz(W) ->
    case (W =:= 0) of
        true -> 0;
        false ->
            (case ((W band 4095) =:= 0) of
    true -> 0;
    false -> 1
end bor (case ((W band 16773120) =:= 0) of
    true -> 0;
    false -> 2
end bor (case ((W band 68702699520) =:= 0) of
    true -> 0;
    false -> 4
end bor (case ((W band 281406257233920) =:= 0) of
    true -> 0;
    false -> 8
end bor case ((W band 1152640029630136320) =:= 0) of
    true -> 0;
    false -> 16
end))))
    end.

%% Compute 29-bit mask of GPRs `0..28` with non-zero provenance in packed summary state `sv` in O(1).
% local
% -spec xav_a64_sa_nz29(list(), integer(), integer()) -> integer().
xav_a64_sa_nz29(Sv, _R, _Acc) ->
    (xav_a64_p5_nz(al_at(Sv, 0)) bor (al_wrap((xav_a64_p5_nz(al_at(Sv, 1)) bsl 5)) bor (al_wrap((xav_a64_p5_nz(al_at(Sv, 2)) bsl 10)) bor (al_wrap((xav_a64_p5_nz(al_at(Sv, 3)) bsl 15)) bor (al_wrap((xav_a64_p5_nz(al_at(Sv, 4)) bsl 20)) bor al_wrap(((xav_a64_p5_nz(al_at(Sv, 5)) band 15) bsl 25))))))).

%% Join packed `tcm` (`bits 0..29` = OR of TC-derived GPRs; `bits 30..58` = `nt5` intersection with clean-reg vacuity).
% -spec xav_a64_tcm_join(list(), list()) -> integer().
xav_a64_tcm_join(Ov, Sv) ->
    Ta = al_at(Ov, 10),
    Tb = al_at(Sv, 10),
    Tlo = ((Ta band 1073741823) bor (Tb band 1073741823)),
    Na = (Ta bsr 30),
    Nb = (Tb bsr 30),
    case (Na =:= Nb) of
        true -> (Tlo bor al_wrap((Na bsl 30)));
        false ->
            Nza = xav_a64_sa_nz29(Ov, 0, 0),
            Nzb = xav_a64_sa_nz29(Sv, 0, 0),
            Nj = ((Na bor (Nza bxor 536870911)) band (Nb bor (Nzb bxor 536870911))),
            (Tlo bor al_wrap((Nj bsl 30)))
    end.

%% Update `sp-off` across `movk d imm hw` (maintaining 48-bit `x1` constant in key `390`).
% -spec xav_a64_sa_movk_spoff(list(), any(), any()) -> any().
xav_a64_sa_movk_spoff(Ins, D, SpOff) ->
    So0 = case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false -> xav_a64_spoff_del(SpOff, D)
    end,
    case ((D =:= 1) andalso
        (not (SpOff =:= nil orelse SpOff =:= [])) andalso
        maps:is_key(390, SpOff) andalso
        (xav_i3(Ins) =< 2)) of
        true ->
            Ok = maps:get(390, SpOff, nil),
            Hw = xav_i3(Ins),
            Lo = (Ok band 281474976710655),
            Nk = ((Lo band (al_wrap((65535 bsl (al_wrap((Hw * 16)) band 63))) bxor 281474976710655)) bor al_wrap((xav_i2(Ins) bsl (al_wrap((Hw * 16)) band 63)))),
            al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, 390, Nk);
        false -> So0
    end.

%% Compute updated `nt5` bit for `d` on a 2-source ALU/csel op (preserving `nt5` on `csel` when both operands are clean
%% or `nt5`), returning updated packed `tcm`.
% -spec xav_a64_sa_csel_tcm(atom(), integer(), any(), any(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_sa_csel_tcm(Op, D, S1, S2, P0, P1, P2, P3, P4, P5, Nt) ->
    On = case (Op =:= csel) of
        true ->
            case ((xav_a64_p_get(S1, P0, P1, P2, P3, P4, P5) =:= 0) orelse
                (al_truthy(fixnump(S1)) andalso al_truthy(xav_a64_tcm_nt5_p(Nt, S1)))) of
                true ->
                    case (xav_a64_p_get(S2, P0, P1, P2, P3, P4, P5) =:= 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(fixnump(S2)) of true -> xav_a64_tcm_nt5_p(Nt, S2); false -> nil end
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xav_a64_tcm_set_nt5(Nt, D, On).

%% Update `tcm` across a 1-source ALU op (`mov-rr`, `and-bm`, `add-i`, etc.), preserving low TC bits and high `nt5` bits.
% -spec xav_a64_sa_alu1_tcm(atom(), list(), integer(), any(), integer(), boolean(), integer()) -> integer().
xav_a64_sa_alu1_tcm(Op, Ins, D, Sr, V, IsBm, Tcm) ->
    Db = xav_bit(D),
    K = (Db bxor 2147483647),
    Sb = case (al_truthy(fixnump(Sr)) andalso (Sr >= 0) andalso (Sr < 31)) of
        true -> xav_bit(Sr);
        false -> 0
    end,
    Nt0 = (((Tcm band 1073741823) band K) bor (268435456 bor (Tcm band 576460751229681664))),
    Nt1 = case ((not (((Tcm band 1073741823) band Sb) =:= 0)) andalso (not al_truthy(IsBm))) of
        true -> (Nt0 bor Db);
        false -> Nt0
    end,
    xav_a64_tcm_set_nt5(
        Nt1,
        D,
        case case (Op =:= 'mov-rr') of
            true ->
                case al_truthy(fixnump(Sr)) of true -> xav_a64_tcm_nt5_p(Tcm, Sr); false -> nil end;
            false -> nil
        end of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                (((Op =:= 'and-bm') andalso (xav_i3(Ins) =:= 61) andalso (xav_i4(Ins) =:= 60)) orelse (V =:= 0))
        end
    ).

%% Refine `sp-off` after a 1-source ALU op: record 48-bit `x1` constant on `mov-rr 1 sr`.
% -spec xav_a64_sa_alu1_spoff(atom(), list(), integer(), any(), any(), any()) -> any().
xav_a64_sa_alu1_spoff(Op, Imap, I, D, Sr, So1a) ->
    case ((Op =:= 'mov-rr') andalso
        (D =:= 1) andalso
        al_truthy(fixnump(Sr)) andalso
        (Sr >= 0) andalso
        (Sr < 30)) of
        true ->
            K1 = xav_a64_sa_find_k48(
                Imap,
                al_wrap((I - 1)),
                case (al_wrap((I - 12)) > 0) of
                    true -> al_wrap((I - 12));
                    false -> 0
                end,
                Sr
            ),
            case al_truthy(xav_a64_k48_p(K1)) of
                true ->
                    al_put(case (So1a =:= nil orelse So1a =:= []) of
    true -> #{};
    false -> So1a
end, 390, K1);
                false -> So1a
            end;
        false -> So1a
    end.

%% Advance the AArch64 unwritten stack byte set (state slot 32, entry-SP-relative ascending disjoint ranges via `xav-us-*`):
%% lowering sp adds newly allocated bytes as unwritten, raising sp drops freed bytes, `stp-pre` writes `[nsp, nsp+16)`
%% (except the frame-record and catch-top spills, which stay protected separately) and any own-frame store cuts its span.
% -spec xav_a64_step_us(list(), list(), integer()) -> any().
xav_a64_step_us(Ins, St, Nsp) ->
    Op = al_car(Ins),
    OldSp = al_at(St, 0),
    U0 = al_at(St, 32),
    case ((Op =:= 'stp-pre') andalso (xav_i3(Ins) =:= 31)) of
        true -> U1 = case (al_wrap((Nsp + 16)) < OldSp) of
            true -> xav_us_add(U0, al_wrap((Nsp + 16)), OldSp, nil);
            false -> U0
        end,
        case ((Ins =:= ['stp-pre', 29, 30, 31, -2]) orelse (Ins =:= ['stp-pre', 9, 30, 31, -2])) of
            true -> U1;
            false -> xav_us_cut(U1, Nsp, al_wrap((Nsp + 16)))
        end;
        false -> case (Nsp < OldSp) of
            true -> xav_us_add(U0, Nsp, OldSp, nil);
            false -> case (Nsp > OldSp) of
                true -> xav_us_drop_below(U0, Nsp);
                false -> case (U0 =:= nil orelse U0 =:= []) of
                    true -> nil;
                    false -> case Op of
                        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off' -> {values, _S, Base, Lo, Hi} = xav_a64_store_span(Ins),
                        {values, IsStk, Boff} = xav_a64_stk_base_off(Base, St),
                        case al_truthy(IsStk) of
                            true -> xav_us_cut(U0, al_wrap((Boff + Lo)), al_wrap((Boff + Hi)));
                            false -> U0
                        end;
                        _ -> U0
                    end
                end
            end
        end
    end.

%% Update `sp-off` across `ldp-off r1 r2 29 off` for spilled `4000+off` (`xstr_*` / `xba_dfk_*`) markers.
% -spec xav_a64_sa_ldp_spoff(atom(), list(), any(), any()) -> any().
xav_a64_sa_ldp_spoff(Op, Ins, So0, SpOff) ->
    case ((Op =:= 'ldp-off') andalso
        (not (SpOff =:= nil orelse SpOff =:= [])) andalso
        (xav_i3(Ins) =:= 29) andalso
        al_truthy(fixnump(xav_i4(Ins))) andalso
        (xav_i4(Ins) < 0) andalso
        (xav_i4(Ins) >= -125)) of
        true ->
            O1 = al_wrap((8 * xav_i4(Ins))),
            O2 = al_wrap((O1 + 8)),
            K1 = al_wrap((4000 + O1)),
            K2 = al_wrap((4000 + O2)),
            R1 = xav_i1(Ins),
            R2 = xav_i2(Ins),
            S1 = case (al_truthy(fixnump(R1)) andalso (R1 >= 0) andalso (R1 < 30) andalso maps:is_key(K1, SpOff)) of
                true ->
                    al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, al_wrap((300 + R1)), maps:get(K1, SpOff, nil));
                false -> So0
            end,
            case (al_truthy(fixnump(R2)) andalso (R2 >= 0) andalso (R2 < 30) andalso maps:is_key(K2, SpOff)) of
                true ->
                    al_put(case (S1 =:= nil orelse S1 =:= []) of
    true -> #{};
    false -> S1
end, al_wrap((300 + R2)), maps:get(K2, SpOff, nil));
                false -> S1
            end;
        false -> So0
    end.

%% Update `(values sp-off spm tcm)` across a single-register load `(ldur-x/ldr-x/...)` into `d` from `(b, off)`,
%% preserving `100+d` alias slots (only when `has-wr`), `4000+off` `xstr_*` spills, and `380` `may-t5 == 0` spills.
% -spec xav_a64_sa_ld_spoff(atom(), list(), integer(), integer(), any(), integer(), integer(), boolean()) -> {any(), integer(), integer()}.
xav_a64_sa_ld_spoff(Op, Ins, D, Off, SpOff, Spm1a, Tcm1a, HasWr) ->
    IsX = (((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) andalso (xav_i2(Ins) =:= 29)),
    So0 = case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false -> xav_a64_spoff_del(SpOff, D)
    end,
    So1a = case (al_truthy(HasWr) andalso al_truthy(IsX) andalso (D < 19) andalso (Off < 0)) of
        true ->
            al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, al_wrap((100 + D)), Off);
        false -> So0
    end,
    So1 = case (al_truthy(IsX) andalso
        (Off < 0) andalso
        (Off >= -1000) andalso
        (not (SpOff =:= nil orelse SpOff =:= [])) andalso
        maps:is_key(al_wrap((4000 + Off)), SpOff)) of
        true ->
            al_put(case (So1a =:= nil orelse So1a =:= []) of
    true -> #{};
    false -> So1a
end, al_wrap((300 + D)), maps:get(al_wrap((4000 + Off)), SpOff, nil));
        false -> So1a
    end,
    Hit380 = case al_truthy(IsX) of
        true ->
            ((not (SpOff =:= nil orelse SpOff =:= [])) andalso
                maps:is_key(380, SpOff) andalso
                (Off =:= maps:get(380, SpOff, nil)));
        false -> nil
    end,
    Tcm1 = xav_a64_tcm_set_nt5(Tcm1a, D, Hit380),
    Spm1 = case (al_truthy(Hit380) andalso (D =:= 0)) of
        true -> (Spm1a bor 8796093022208);
        false -> case (al_truthy(Hit380) andalso (D =:= 1)) of
            true -> (Spm1a bor 17592186044416);
            false -> Spm1a
        end
    end,
    {values, So1, Spm1, Tcm1}.

%% Update `tcm[30..58]` across `(ldp-off/ldp-post r1 r2 b imm)`, clearing overwritten `r1`/`r2` bits and restoring `380`.
% -spec xav_a64_sa_ldp_tcm(atom(), integer(), integer(), integer(), integer(), any(), integer()) -> integer().
xav_a64_sa_ldp_tcm(Op, R1, R2, B, Off, SpOff, Tcm0) ->
    T1 = xav_a64_tcm_set_nt5(xav_a64_tcm_set_nt5(Tcm0, R1, nil), R2, nil),
    case ((Op =:= 'ldp-off') andalso
        (B =:= 29) andalso
        (not (SpOff =:= nil orelse SpOff =:= [])) andalso
        maps:is_key(380, SpOff)) of
        true ->
            case (maps:get(380, SpOff, nil) =:= Off) of
                true -> xav_a64_tcm_set_nt5(T1, R1, true);
                false -> case (maps:get(380, SpOff, nil) =:= al_wrap((Off + 8))) of
                    true -> xav_a64_tcm_set_nt5(T1, R2, true);
                    false -> T1
                end
            end;
        false -> T1
    end.

%% Scan backward from `j` down to `s` (stopping at any label, call, or write to `x1`) to find a spill `(stur-x 1 29 off)`
%% matching `off < 0` so a `:ok`/`:err` MV-discriminant clearing `x1` also clears its spilled frame copy.
% -spec xav_a64_sa_find_x1_spill(list(), integer(), integer()) -> integer().
xav_a64_sa_find_x1_spill(Imap, S, J) ->
    case (J < S) of
        true -> 0;
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
                (xav_i1(Ins) =:= 1) andalso
                (xav_i2(Ins) =:= 29) andalso
                al_truthy(fixnump(xav_i3(Ins))) andalso
                (xav_i3(Ins) < 0)) of
                true -> xav_i3(Ins);
                false -> case ((Op =:= lbl) orelse
                    (Op =:= bl) orelse
                    (Op =:= blr) orelse
                    (Op =:= b) orelse
                    (Op =:= br) orelse
                    (Op =:= ret)) of
                    true -> 0;
                    false -> case (not ((xav_a64_gpr_write_mask(Ins) band 2) =:= 0)) of
                        true -> 0;
                        false -> xav_a64_sa_find_x1_spill(Imap, S, al_wrap((J - 1)))
                    end
                end
            end
    end.

%% Apply callee summary `sv` (returns, FP, TC-out, store sinks) to caller's provenance state, or runtime field-reader mask
%% `rt-pm`; when `staged-p` holds (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`), GPR args come from `sp-staged`.
% -spec xav_a64_sa_call_effect(any(), integer(), integer(), integer(), integer(), integer(), integer(), any(), boolean(), integer(), integer()) -> {integer(), integer(), integer(), integer(), integer(), any(), integer(), integer()}.
xav_a64_sa_call_effect(Sv, RtPm, P0, P1, Fp0, Fp1, Fph, Tc, StagedP, SpStaged, TcProbe) ->
    D815 = (Fp1 band 1152640029630136320),
    case (not (RtPm =:= 0)) of
        true -> {values, xav_a64_sa_apply_dep(RtPm, P0, P1, 0, 0), 0, 0, D815, 0, Tc, 0, 0};
        false -> case (Sv =:= nil orelse Sv =:= []) of
            true -> {values, 0, 0, 0, D815, 0, Tc, 0, 0};
            false -> Afp = xav_a64_fp_caller_union(Fp0, Fp1, Fph),
            TrRaw = case (al_len(Sv) >= 8) of
                true -> al_at(Sv, 7);
                false -> 8589934591
            end,
            Tcrd = ((TrRaw band 8589934591) bor al_wrap((((TrRaw bsr 51) band 255) bsl 51))),
            Tsink = xav_a64_sa_tsink_mask(TrRaw),
            {values, Atc, Ptcr} = xav_a64_sa_tc_arg_for(Tc, Tcrd, 0, 0, TcProbe),
            {values, AtcSt, _Ps} = case (Tsink =:= Tcrd) of
                true -> {values, Atc, Ptcr};
                false -> xav_a64_sa_tc_arg_for(Tc, Tsink, 0, 0, TcProbe)
            end,
            Gen = al_at(Sv, 0),
            G0 = al_at(Sv, 1),
            G1 = al_at(Sv, 2),
            F0 = al_at(Sv, 3),
            F1 = al_at(Sv, 4),
            Meta = al_at(Sv, 5),
            R0 = (case ((Gen band 1) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep((G0 band 1023), P0, P1, Afp, Atc)),
            R1 = (case ((Gen band 2) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((G0 bsr 10) band 1023), P0, P1, Afp, Atc)),
            R2 = (case ((Gen band 4) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((G0 bsr 20) band 1023), P0, P1, Afp, Atc)),
            R3 = (case ((Gen band 8) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((G0 bsr 30) band 1023), P0, P1, Afp, Atc)),
            R4 = (case ((Gen band 16) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep((G1 band 1023), P0, P1, Afp, Atc)),
            R5 = (case ((Gen band 32) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((G1 bsr 10) band 1023), P0, P1, Afp, Atc)),
            R6 = (case ((Gen band 64) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((G1 bsr 20) band 1023), P0, P1, Afp, Atc)),
            R7 = (case ((Gen band 128) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((G1 bsr 30) band 1023), P0, P1, Afp, Atc)),
            Np0 = (R0 bor (al_wrap((R1 bsl 12)) bor (al_wrap((R2 bsl 24)) bor (al_wrap((R3 bsl 36)) bor al_wrap((R4 bsl 48)))))),
            Np1 = (R5 bor (al_wrap((R6 bsl 12)) bor al_wrap((R7 bsl 24)))),
            D0 = (case ((Gen band 256) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep((F0 band 1023), P0, P1, Afp, Atc)),
            D1 = (case ((Gen band 512) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((F0 bsr 10) band 1023), P0, P1, Afp, Atc)),
            D2 = (case ((Gen band 1024) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((F0 bsr 20) band 1023), P0, P1, Afp, Atc)),
            D3 = (case ((Gen band 2048) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((F0 bsr 30) band 1023), P0, P1, Afp, Atc)),
            D4 = (case ((Gen band 4096) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep((F1 band 1023), P0, P1, Afp, Atc)),
            D5 = (case ((Gen band 8192) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((F1 bsr 10) band 1023), P0, P1, Afp, Atc)),
            D6 = (case ((Gen band 16384) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((F1 bsr 20) band 1023), P0, P1, Afp, Atc)),
            D7 = (case ((Gen band 32768) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((F1 bsr 30) band 1023), P0, P1, Afp, Atc)),
            Nfp0 = (D0 bor (al_wrap((D1 bsl 12)) bor (al_wrap((D2 bsl 24)) bor (al_wrap((D3 bsl 36)) bor al_wrap((D4 bsl 48)))))),
            FhiG = ((Gen bsr 24) band 65535),
            FhiM = ((Meta bsr 30) band 65535),
            FhiP = xav_a64_sa_apply_dep(((Meta bsr 20) band 1023), P0, P1, Afp, Atc),
            FhiV = (case (FhiG =:= 0) of
    true -> 0;
    false -> 1024
end bor FhiP),
            Nfph = (FhiG bor case (FhiP =:= 0) of
    true -> 0;
    false -> FhiM
end),
            Nfp1 = (D5 bor (al_wrap((D6 bsl 12)) bor (al_wrap((D7 bsl 24)) bor (al_wrap((FhiV bsl 36)) bor D815)))),
            Tcv = (case ((Gen band 1099511627776) =:= 0) of
    true -> 0;
    false -> 1024
end bor xav_a64_sa_apply_dep(((Meta bsr 10) band 1023), P0, P1, Afp, Atc)),
            Ntc = xav_a64_sa_tc_or_unk(Tc, Tcv),
            M10 = (Meta band 1023),
            Nstin0 = case al_truthy(StagedP) of
                true -> (SpStaged bor xav_a64_sa_apply_dep((M10 band 768), 0, 0, Afp, AtcSt));
                false -> xav_a64_sa_apply_dep(M10, P0, P1, Afp, AtcSt)
            end,
            Nstin = ((Nstin0 band 1023) bor case ((Nstin0 band 2048) =:= 0) of
    true -> 0;
    false -> 512
end),
            Ptcr1 = case ((Nstin0 band 2048) =:= 0) of
                true -> Ptcr;
                false -> (Ptcr bor 4294967296)
            end,
            {values, Np0, Np1, Nfp0, Nfp1, Nfph, Ntc, Nstin, Ptcr1}
        end
    end.

%% Remove `r` (its literal marker `300+r`, upper bound `500+r`, `cset` flag `5000`, and any `100+r` / `100+k -> r` alias)
%% from `sp-off`.
% -spec xav_a64_spoff_del(any(), integer()) -> any().
xav_a64_spoff_del(So, R) ->
    case (So =:= nil orelse So =:= []) of
        true -> nil;
        false ->
            S0a = case maps:is_key(al_wrap((300 + R)), So) of
                true -> maps:remove(al_wrap((300 + R)), So);
                false -> So
            end,
            S0b0 = case maps:is_key(al_wrap((500 + R)), S0a) of
                true -> maps:remove(al_wrap((500 + R)), S0a);
                false -> S0a
            end,
            S0b1 = case (not maps:is_key(5030, S0b0)) of
                true -> S0b0;
                false ->
                    al_map_fold(fun(M, K, V) -> case ((K >= 5000) andalso
        (K < 5030) andalso
        ((R =:= al_wrap((K - 5000))) orelse (R =:= ((V bsr 12) band 31)))) of
        true -> maps:remove(K, M);
        false -> M
    end end, S0b0, S0b0)
            end,
            S0b = case (R =:= 1) of
                true ->
                    case maps:is_key(390, S0b1) of
                        true -> maps:remove(390, S0b1);
                        false -> S0b1
                    end;
                false -> S0b1
            end,
            S0c = case (maps:is_key(391, S0b) andalso maps:is_key(392, S0b)) of
                true ->
                    Rm = maps:get(392, S0b, nil),
                    Rb = xav_bit(R),
                    case (R =:= al_map_get_or(S0b, 393, 1)) of
                        true -> maps:remove(392, maps:remove(391, case maps:is_key(393, S0b) of
    true -> maps:remove(393, S0b);
    false -> S0b
end));
                        false -> case (not ((Rm band Rb) =:= 0)) of
                            true -> Rm1 = (Rm band (Rb bxor 1073741823)),
                            case (Rm1 =:= 0) of
                                true ->
                                    maps:remove(392, maps:remove(391, case maps:is_key(393, S0b) of
    true -> maps:remove(393, S0b);
    false -> S0b
end));
                                false -> al_put(S0b, 392, Rm1)
                            end;
                            false -> S0b
                        end
                    end;
                false -> S0b
            end,
            S1 = case maps:is_key(R, S0c) of
                true -> maps:remove(R, S0c);
                false -> S0c
            end,
            S2 = case ((R < 19) andalso maps:is_key(al_wrap((100 + R)), S1)) of
                true -> maps:remove(al_wrap((100 + R)), S1);
                false -> S1
            end,
            S3 = case (R =:= 0) of
                true ->
                    maps:remove(201, case maps:is_key(200, S2) of
    true -> maps:remove(200, S2);
    false -> S2
end);
                false -> S2
            end,
            S4 = case ((R >= 19) andalso (R =< 25)) of
                true ->
                    al_map_fold(fun(M_1, K_1, V_1) -> case ((K_1 >= 100) andalso (K_1 < 119) andalso (V_1 =:= R)) of
        true -> maps:remove(K_1, M_1);
        false -> M_1
    end end, S3, S3);
                false -> S3
            end,
            case (al_len(S4) =:= 0) of
                true -> nil;
                false -> S4
            end
    end.

%% Drop `sp-off` alias keys (`100..200`) and spilled-marker keys (`3000..3999`, encoding `4000+off`) whose `x29` word
%% overlaps `[lo, hi)` (or every such key when `drop-all` is set for an unknown-offset frame alias).
% -spec xav_a64_spoff_inval_slot(any(), integer(), integer(), boolean()) -> any().
xav_a64_spoff_inval_slot(So, Lo, Hi, DropAll) ->
    case (So =:= nil orelse So =:= []) of
        true -> nil;
        false ->
            S1 = al_map_fold(fun(M, K, V) -> case ((K >= 3000) andalso
        (K < 4000) andalso
        (al_truthy(DropAll) orelse ((al_wrap((K - 4000)) < Hi) andalso (al_wrap((K - 3992)) > Lo)))) of
        true -> maps:remove(K, M);
        false -> case ((K >= 100) andalso
            (K < 210) andalso
            (V < 0) andalso
            (al_truthy(DropAll) orelse ((V < Hi) andalso (al_wrap((V + 8)) > Lo)))) of
            true -> maps:remove(K, M);
            false -> M
        end
    end end, So, So),
            case (al_len(S1) =:= 0) of
                true -> nil;
                false -> S1
            end
    end.

%% Remove all registers in 30-bit mask `wm` (and caller-saved `100..118`/`200` on calls) from `sp-off`.
% -spec xav_a64_spoff_del_mask(any(), integer()) -> any().
xav_a64_spoff_del_mask(So, Wm) ->
    case ((So =:= nil orelse So =:= []) orelse (Wm =:= 0)) of
        true -> So;
        false ->
            R = xav_a64_first_bit(Wm, 0),
            xav_a64_spoff_del_mask(xav_a64_spoff_del(So, R), (Wm band al_wrap((Wm - 1))))
    end.

%% Join two `sp-off` maps: exact agreement on offsets/markers and `max` on `500..529` unsigned upper bounds.
xav_a64_spoff_join(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> M = al_map_fold(fun(Acc, K, V) -> case (not maps:is_key(K, B)) of
        true -> Acc;
        false ->
            Vb = maps:get(K, B, nil),
            case (Vb =:= V) of
                true -> al_put(Acc, K, V);
                false -> case ((K >= 500) andalso (K < 530) andalso (V < 2147483648) andalso (Vb < 2147483648)) of
                    true -> al_put(Acc, K, case (V > Vb) of
    true -> V;
    false -> Vb
end);
                    false -> Acc
                end
            end
    end end, #{}, A),
            case (al_len(M) =:= 0) of
                true -> nil;
                false -> M
            end
        end
    end.

%% Extract the effective TC store-sink mask from summary slot `tr` (using probed `tsink[0..7]` when bit 41 is set,
%% probed `tsink[8..15]` when bit 50 is set, preserving high slot count `hi-n` in bits 51..58, and falling back otherwise).
% -spec xav_a64_sa_tsink_mask(integer()) -> integer().
xav_a64_sa_tsink_mask(Tr) ->
    Lo = case (not ((Tr band 2199023255552) =:= 0)) of
        true -> ((Tr bsr 33) band 255);
        false -> (Tr band 255)
    end,
    Hi = case (not ((Tr band 1125899906842624) =:= 0)) of
        true -> al_wrap((((Tr bsr 42) band 255) bsl 8));
        false -> (Tr band 65280)
    end,
    Hn = al_wrap((((Tr bsr 51) band 255) bsl 51)),
    (Lo bor (Hi bor (Hn bor (Tr band 8589869056)))).

%% Update `sp-off` across generic `stp-off` frame-slot spills for `380` (`may-t5 == 0` slot), only recording `380` when
%% the spilled register actually carries `gen` (bit 10) AND `nt5` in `tcm`.
% -spec xav_a64_sa_generic_spoff(atom(), list(), any(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xav_a64_sa_generic_spoff(Op, Ins, SpOff, Tcm, P0, P1, P2, P3, P4, P5) ->
    case ((Op =:= 'stp-off') andalso
        (xav_i3(Ins) =:= 29) andalso
        al_truthy(fixnump(xav_i4(Ins))) andalso
        (xav_i4(Ins) < 0)) of
        true ->
            O1 = al_wrap((8 * xav_i4(Ins))),
            O2 = al_wrap((O1 + 8)),
            R1 = xav_i1(Ins),
            R2 = xav_i2(Ins),
            K2 = case al_truthy(fixnump(R2)) of
                true ->
                    case al_truthy(xav_a64_tcm_nt5_p(Tcm, R2)) of
                        true ->
                            (not ((xav_a64_p_get(R2, P0, P1, P2, P3, P4, P5) band 1024) =:= 0));
                        false -> nil
                    end;
                false -> nil
            end,
            K1 = case al_truthy(fixnump(R1)) of
                true ->
                    case al_truthy(xav_a64_tcm_nt5_p(Tcm, R1)) of
                        true ->
                            (not ((xav_a64_p_get(R1, P0, P1, P2, P3, P4, P5) band 1024) =:= 0));
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(K2) of
                true -> al_put(case (SpOff =:= nil orelse SpOff =:= []) of
    true -> #{};
    false -> SpOff
end, 380, O2);
                false -> case al_truthy(K1) of
                    true -> al_put(case (SpOff =:= nil orelse SpOff =:= []) of
    true -> #{};
    false -> SpOff
end, 380, O1);
                    false -> case ((not (SpOff =:= nil orelse SpOff =:= [])) andalso
                        maps:is_key(380, SpOff) andalso
                        ((maps:get(380, SpOff, nil) =:= O1) orelse (maps:get(380, SpOff, nil) =:= O2))) of
                        true -> maps:remove(380, SpOff);
                        false -> SpOff
                    end
                end
            end;
        false -> SpOff
    end.

%% When `eq-p` holds after `(cmp-i r k)` with `0 <= r < 30` and `0 <= k < 4096`, `r` equals small integer `k` and cannot
%% hold any static label or pointer: clear `r`'s provenance and set `tcm`'s unboxed `nt5` bit `30+r`.
% -spec xav_a64_sa_eq_small_clear(list(), list(), integer(), integer(), boolean()) -> list().
xav_a64_sa_eq_small_clear(St, Imap, S, I0, EqP) ->
    case ((not al_truthy(EqP)) orelse (I0 < al_wrap((S + 1)))) of
        true -> St;
        false ->
            P1 = al_at(Imap, al_wrap((I0 - 1))),
            case ((al_car(P1) =:= 'cmp-i') andalso
                al_truthy(fixnump(xav_i1(P1))) andalso
                (xav_i1(P1) >= 0) andalso
                (xav_i1(P1) < 30) andalso
                al_truthy(fixnump(xav_i2(P1))) andalso
                (xav_i2(P1) >= 0) andalso
                (xav_i2(P1) < 4096)) of
                true ->
                    R = xav_i1(P1),
                    case ((xav_a64_p_get(R, al_at(St, 0), al_at(St, 1), al_at(St, 2), al_at(St, 3), al_at(St, 4), al_at(St, 5)) =:= 0) andalso
                        al_truthy(xav_a64_tcm_nt5_p(al_at(St, 10), R))) of
                        true -> St;
                        false ->
                            {values, Q0, Q1, Q2, Q3, Q4, Q5} = xav_a64_p_set(
                                R,
                                0,
                                al_at(St, 0),
                                al_at(St, 1),
                                al_at(St, 2),
                                al_at(St, 3),
                                al_at(St, 4),
                                al_at(St, 5)
                            ),
                            al_vec([
                                Q0,
                                Q1,
                                Q2,
                                Q3,
                                Q4,
                                Q5,
                                al_at(St, 6),
                                al_at(St, 7),
                                al_at(St, 8),
                                al_at(St, 9),
                                xav_a64_tcm_set_nt5(al_at(St, 10), R, true),
                                al_at(St, 11),
                                al_at(St, 12),
                                al_at(St, 13),
                                al_at(St, 14),
                                al_at(St, 15),
                                al_at(St, 16)
                            ])
                    end;
                false -> St
            end
    end.

%% Check whether every caller GPR `0..7` carrying `gen` (bit 10) into callee `dep0` (`0..1023`) has `nt5` set in `tcm`
%% (and neither FP nor TC `gen` enters `dep0`), so a callee with `may-t15 == 0` preserves `may-t15 == 0` on its result.
% -spec xav_a64_sa_in_nt5_p(integer(), integer(), integer(), integer(), integer(), integer(), any(), integer()) -> boolean().
xav_a64_sa_in_nt5_p(Dep0, P0, P1, Fp0, Fp1, Fph, Tc, Tcm) ->
    case (((not ((Dep0 band 256) =:= 0)) andalso
            (not ((xav_a64_fp_caller_union(Fp0, Fp1, Fph) band 1024) =:= 0))) orelse
        ((not ((Dep0 band 512) =:= 0)) andalso (not ((xav_a64_sa_tc_out(Tc) band 1024) =:= 0)))) of
        true -> nil;
        false ->
            D8 = (Dep0 band 255),
            Nm = (Tcm bsr 30),
            case (D8 =:= 0) of
                true -> true;
                false ->
                    ((((D8 band 1) =:= 0) orelse ((P0 band 1024) =:= 0) orelse (not ((Nm band 1) =:= 0))) andalso
                        (((D8 band 2) =:= 0) orelse (((P0 bsr 12) band 1024) =:= 0) orelse (not ((Nm band 2) =:= 0))) andalso
                        (((D8 band 4) =:= 0) orelse (((P0 bsr 24) band 1024) =:= 0) orelse (not ((Nm band 4) =:= 0))) andalso
                        (((D8 band 8) =:= 0) orelse (((P0 bsr 36) band 1024) =:= 0) orelse (not ((Nm band 8) =:= 0))) andalso
                        (((D8 band 16) =:= 0) orelse (((P0 bsr 48) band 1024) =:= 0) orelse (not ((Nm band 16) =:= 0))) andalso
                        (((D8 band 32) =:= 0) orelse ((P1 band 1024) =:= 0) orelse (not ((Nm band 32) =:= 0))) andalso
                        (((D8 band 64) =:= 0) orelse (((P1 bsr 12) band 1024) =:= 0) orelse (not ((Nm band 64) =:= 0))) andalso
                        (((D8 band 128) =:= 0) orelse
                            (((P1 bsr 24) band 1024) =:= 0) orelse
                            (not ((Nm band 128) =:= 0))))
            end
    end.

%% Compute 30-bit mask of GPRs `0..29` whose bit 10 (`gen`) is set in packed summary state `sv`.
% local
% -spec xav_a64_sa_gen30(list(), integer(), integer()) -> integer().
xav_a64_sa_gen30(Sv, R, Acc) ->
    case (R >= 30) of
        true -> Acc;
        false ->
            V = xav_a64_p_get(R, al_at(Sv, 0), al_at(Sv, 1), al_at(Sv, 2), al_at(Sv, 3), al_at(Sv, 4), al_at(Sv, 5)),
            xav_a64_sa_gen30(
                Sv,
                al_wrap((R + 1)),
                case ((V band 1024) =:= 0) of
                    true -> Acc;
                    false -> (Acc bor xav_bit(R))
                end
            )
    end.

%% Compute preserved `392` mask for `(k, rm, dr)` from one side against the other side's `(g-oth, h0-oth, x0-oth, h1-oth, x1-oth, p1-oth, so-oth)`.
% local
% -spec xav_a64_sa_x1d_keep(integer(), integer(), integer(), integer(), boolean(), integer(), boolean(), boolean(), any()) -> integer().
xav_a64_sa_x1d_keep(K, Rm, Dr, GOth, H0Oth, X0Oth, H1Oth, P1Oth, SoOth) ->
    case al_truthy(case (Dr =:= 0) of
        true -> case al_truthy(H0Oth) of true -> (X0Oth =:= K); false -> nil end;
        false ->
            case (Dr =:= 1) of
                true ->
                    case al_truthy(H1Oth) of true -> (maps:get(390, SoOth, nil) =:= K); false -> nil end;
                false -> nil
            end
    end) of
        true -> Rm;
        false -> case (al_truthy(P1Oth) andalso
            (maps:get(391, SoOth, nil) =:= K) andalso
            (al_map_get_or(SoOth, 393, 1) =:= Dr)) of
            true -> (Rm band (maps:get(392, SoOth, nil) bor (GOth bxor 1073741823)));
            false -> (Rm band (GOth bxor 1073741823))
        end
    end.

%% Preserve or create `x0`/`x1`-discriminant diamond correlation `(391 -> k-err, 392 -> gen-rm, 393 -> dreg)` in
%% `sp-off` across a summary CFG join of `ov` and `sv` (`soj` = key-wise join; a triple whose `393` disagreed is dropped).
% -spec xav_a64_sa_merge_x1d(any(), any(), any(), list(), list()) -> any().
xav_a64_sa_merge_x1d(Soj, Soa, Sob, Ov, Sv) ->
    So0 = case ((not (Soj =:= nil orelse Soj =:= [])) andalso
        maps:is_key(392, Soj) andalso
        (not maps:is_key(393, Soj))) of
        true ->
            M = maps:remove(392, case maps:is_key(391, Soj) of
    true -> maps:remove(391, Soj);
    false -> Soj
end),
            case (al_len(M) =:= 0) of
                true -> nil;
                false -> M
            end;
        false -> Soj
    end,
    H0a = xav_a64_k48_p(al_at(Ov, 16)),
    H0b = xav_a64_k48_p(al_at(Sv, 16)),
    H1a = ((not (Soa =:= nil orelse Soa =:= [])) andalso maps:is_key(390, Soa)),
    H1b = ((not (Sob =:= nil orelse Sob =:= [])) andalso maps:is_key(390, Sob)),
    P1a = ((not (Soa =:= nil orelse Soa =:= [])) andalso
        maps:is_key(391, Soa) andalso
        maps:is_key(392, Soa)),
    P1b = ((not (Sob =:= nil orelse Sob =:= [])) andalso
        maps:is_key(391, Sob) andalso
        maps:is_key(392, Sob)),
    case ((not (al_truthy(H0a) orelse
            al_truthy(H0b) orelse
            al_truthy(H1a) orelse
            al_truthy(H1b) orelse
            al_truthy(P1a) orelse
            al_truthy(P1b))) orelse
        (al_truthy(H0a) andalso al_truthy(H0b) andalso (al_at(Ov, 16) =:= al_at(Sv, 16)))) of
        true -> So0;
        false ->
            Ga = xav_a64_sa_gen30(Ov, 0, 0),
            Gb = xav_a64_sa_gen30(Sv, 0, 0),
            Ra = (Ga band (Gb bxor 1073741823)),
            Rb = (Gb band (Ga bxor 1073741823)),
            Ka = case al_truthy(P1a) of
                true ->
                    K = maps:get(391, Soa, nil),
                    Dr = al_map_get_or(Soa, 393, 1),
                    Rm = case ((Dr =:= 0) andalso al_truthy(H0a) andalso (al_at(Ov, 16) =:= K)) of
                        true -> (maps:get(392, Soa, nil) bor Ga);
                        false -> maps:get(392, Soa, nil)
                    end,
                    xav_a64_sa_x1d_keep(K, Rm, Dr, Gb, H0b, al_at(Sv, 16), H1b, P1b, Sob);
                false -> 0
            end,
            Kb = case (al_truthy(P1b) andalso (Ka =:= 0)) of
                true ->
                    K_1 = maps:get(391, Sob, nil),
                    Dr_1 = al_map_get_or(Sob, 393, 1),
                    Rm_1 = case ((Dr_1 =:= 0) andalso al_truthy(H0b) andalso (al_at(Sv, 16) =:= K_1)) of
                        true -> (maps:get(392, Sob, nil) bor Gb);
                        false -> maps:get(392, Sob, nil)
                    end,
                    xav_a64_sa_x1d_keep(K_1, Rm_1, Dr_1, Ga, H0a, al_at(Ov, 16), H1a, P1a, Soa);
                false -> 0
            end,
            Base = case (So0 =:= nil orelse So0 =:= []) of
                true -> #{};
                false -> So0
            end,
            case (Ka > 0) of
                true -> al_put(al_put(al_put(Base, 391, maps:get(391, Soa, nil)), 392, Ka), 393, al_map_get_or(Soa, 393, 1));
                false -> case (Kb > 0) of
                    true -> al_put(al_put(al_put(Base, 391, maps:get(391, Sob, nil)), 392, Kb), 393, al_map_get_or(Sob, 393, 1));
                    false -> case (al_truthy(H0a) andalso
                        (Ra > 0) andalso
                        ((not al_truthy(H0b)) orelse (Rb =:= 0) orelse (not ((Ra band 2) =:= 0)))) of
                        true -> al_put(al_put(al_put(Base, 391, al_at(Ov, 16)), 392, Ra), 393, 0);
                        false -> case (al_truthy(H0b) andalso (Rb > 0)) of
                            true -> al_put(al_put(al_put(Base, 391, al_at(Sv, 16)), 392, Rb), 393, 0);
                            false -> case (al_truthy(H0a) andalso (Ra > 0)) of
                                true -> al_put(al_put(al_put(Base, 391, al_at(Ov, 16)), 392, Ra), 393, 0);
                                false -> case (al_truthy(H1a) andalso (Ra > 0) andalso (Rb =:= 0)) of
                                    true -> al_put(al_put(al_put(Base, 391, maps:get(390, Soa, nil)), 392, Ra), 393, 1);
                                    false -> case (al_truthy(H1b) andalso (Rb > 0) andalso (Ra =:= 0)) of
                                        true -> al_put(al_put(al_put(Base, 391, maps:get(390, Sob, nil)), 392, Rb), 393, 1);
                                        false -> So0
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Drop ONLY the high half (`clo-gen`, bits 30..59) of `sa-m` for register `r` (0..29) on `st`, keeping low `sa-m` intact.
% -spec xav_a64_st_drop_hi(list(), integer()) -> list().
xav_a64_st_drop_hi(St, R) ->
    case ((R < 0) orelse (R >= 30)) of
        true -> St;
        false ->
            Sa = al_at(St, 25),
            B = xav_bit(al_wrap((R + 30))),
            case ((Sa band B) =:= 0) of
                true -> St;
                false -> al_put(xav_a64_st_clone(St), 25, (Sa band (B bxor 1152921504606846975)))
            end
    end.

%% When `imap[s..i0]` ends in `(and-bm t r 0 2) (cmp-i t k) (bcond "eq"/"ne" _)` testing `(r & 7) == k`, return
%% `(values r k)`; else `(values -1 -1)`.
%% Scan backward up to 4 instructions from `j` (stopping at any label, call, or write to `tr`/`src`) to find
%% `(and-bm tr src 0 2)` feeding `(cmp-i tr k) (bcond ...)`.
% local
% -spec xav_a64_find_tag_and(list(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_find_tag_and(Imap, S, J, Tr, Rem) ->
    case ((J < S) orelse (Rem < 0)) of
        true -> -1;
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= 'and-bm') andalso
                (xav_i1(Ins) =:= Tr) andalso
                (xav_i3(Ins) =:= 0) andalso
                (xav_i4(Ins) =:= 2) andalso
                al_truthy(fixnump(xav_i2(Ins)))) of
                true -> xav_i2(Ins);
                false -> case ((Op =:= lbl) orelse
                    (Op =:= bl) orelse
                    (Op =:= blr) orelse
                    (Op =:= b) orelse
                    (Op =:= br) orelse
                    (Op =:= ret)) of
                    true -> -1;
                    false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(Tr)) =:= 0)) of
                        true -> -1;
                        false -> Sr = xav_a64_find_tag_and(Imap, S, al_wrap((J - 1)), Tr, al_wrap((Rem - 1))),
                        case ((Sr >= 0) andalso ((xav_a64_gpr_write_mask(Ins) band xav_bit(Sr)) =:= 0)) of
                            true -> Sr;
                            false -> -1
                        end
                    end
                end
            end
    end.

%% If `(at imap i0)` is a `bcond` preceded by `(cmp-i tr k)` whose `tr` comes from `(and-bm tr src 0 2)` within 4
%% straight-line instructions (allowing fallthrough `bcond` with no intervening `lbl`, call, or write to `tr`/`src`),
%% return `(values src k)`, else `(values -1 -1)`.
% -spec xav_a64_tag_test_info(list(), integer(), integer()) -> {integer(), integer()}.
xav_a64_tag_test_info(Imap, S, I0) ->
    case (I0 < al_wrap((S + 1))) of
        true -> {values, -1, -1};
        false ->
            P1 = al_at(Imap, al_wrap((I0 - 1))),
            case ((al_car(P1) =:= 'cmp-i') andalso
                al_truthy(fixnump(xav_i1(P1))) andalso
                (xav_i1(P1) >= 0) andalso
                (xav_i1(P1) < 30) andalso
                al_truthy(fixnump(xav_i2(P1)))) of
                true ->
                    Sr = xav_a64_find_tag_and(Imap, 0, al_wrap((I0 - 2)), xav_i1(P1), 4),
                    case (Sr >= 0) of
                        true -> {values, Sr, xav_i2(P1)};
                        false -> {values, -1, -1}
                    end;
                false -> {values, -1, -1}
            end
    end.

%% Per-register `sa-m` (both halves) reload transfer for `ldp-off` / `ldp-post` so taint on one 8-byte stack/TC word
%% never smears onto its pair neighbor and `eslots` bit 16 restores into `hi` half.
% -spec xav_a64_step_sa_ldp(list(), list(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_step_sa_ldp(Ins, St, Sa0, Sa, Hi0, Hi, W30) ->
    Op = al_car(Ins),
    B = xav_i3(Ins),
    Bb = case ((B >= 0) andalso (B < 30)) of
        true -> xav_bit(B);
        false -> 0
    end,
    NhiB = case (not ((Bb band Hi) =:= 0)) of
        true -> (Hi0 bor W30);
        false -> Hi0
    end,
    case (not ((Bb band Sa) =:= 0)) of
        true -> ((Sa0 bor W30) bor al_wrap((NhiB bsl 30)));
        false ->
            R1 = xav_i1(Ins),
            R2 = xav_i2(Ins),
            M1 = case ((R1 >= 0) andalso (R1 < 30)) of
                true -> xav_bit(R1);
                false -> 0
            end,
            M2 = case ((R2 >= 0) andalso (R2 < 30)) of
                true -> xav_bit(R2);
                false -> 0
            end,
            Off = case (Op =:= 'ldp-off') of
                true -> al_wrap((8 * xav_i4(Ins)));
                false -> 0
            end,
            {values, IsStk, Boff} = xav_a64_stk_base_off(B, St),
            case al_truthy(IsStk) of
                true ->
                    Lo = al_wrap((Boff + Off)),
                    Es = al_at(St, 23),
                    S1 = case (Lo < al_at(St, 0)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xav_a64_word_bit_overlap_p(Es, Lo, al_wrap((Lo + 8)), 2)
                    end,
                    S2 = case (al_wrap((Lo + 8)) < al_at(St, 0)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xav_a64_word_bit_overlap_p(Es, al_wrap((Lo + 8)), al_wrap((Lo + 16)), 2)
                    end,
                    H1 = xav_a64_word_bit_overlap_p(Es, Lo, al_wrap((Lo + 8)), 16),
                    H2 = xav_a64_word_bit_overlap_p(Es, al_wrap((Lo + 8)), al_wrap((Lo + 16)), 16),
                    ((Sa0 bor (case al_truthy(S1) of
    true -> M1;
    false -> 0
end bor case al_truthy(S2) of
    true -> M2;
    false -> 0
end)) bor al_wrap(((NhiB bor (case al_truthy(H1) of
    true -> M1;
    false -> 0
end bor case al_truthy(H2) of
    true -> M2;
    false -> 0
end)) bsl 30)));
                false ->
                    {values, IsTc, Toff} = xav_a64_tc_base_off(B, al_at(St, 14)),
                    case al_truthy(IsTc) of
                        true ->
                            Lo_1 = al_wrap((Toff + Off)),
                            Tcf = al_at(St, 24),
                            Sent = maps:is_key(-16, Tcf),
                            S1_1 = case xav_a64_word_bit_overlap_p(Tcf, Lo_1, al_wrap((Lo_1 + 8)), 2) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case al_truthy(Sent) of
                                        true ->
                                            xav_a64_tc_wr_overlap_p(Lo_1, al_wrap((Lo_1 + 8)));
                                        false -> nil
                                    end
                            end,
                            S2_1 = case xav_a64_word_bit_overlap_p(Tcf, al_wrap((Lo_1 + 8)), al_wrap((Lo_1 + 16)), 2) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case al_truthy(Sent) of
                                        true ->
                                            xav_a64_tc_wr_overlap_p(al_wrap((Lo_1 + 8)), al_wrap((Lo_1 + 16)));
                                        false -> nil
                                    end
                            end,
                            ((Sa0 bor (case al_truthy(S1_1) of
    true -> M1;
    false -> 0
end bor case al_truthy(S2_1) of
    true -> M2;
    false -> 0
end)) bor al_wrap((NhiB bsl 30)));
                        false -> (Sa0 bor al_wrap((NhiB bsl 30)))
                    end
            end
    end.

%% Evaluate a precomputed 6-element summary `sv` at a call site with caller's 10-bit `sa` input mask `in10` in O(1),
%% returning packed 41-bit `(g-ret-8 | (f-ret-32 << 8) | (tc-out << 40))`.
% local
% -spec xav_a64_sa_eval_sum(list(), integer()) -> integer().
xav_a64_sa_eval_sum(Sv, In10) ->
    Gen = al_at(Sv, 0),
    case (In10 =:= 0) of
        true -> Gen;
        false ->
            G0 = al_at(Sv, 1),
            G1 = al_at(Sv, 2),
            F0 = al_at(Sv, 3),
            F1 = al_at(Sv, 4),
            Meta = al_at(Sv, 5),
            Gr = (case (((G0 band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 1
end bor (case ((((G0 bsr 10) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 2
end bor (case ((((G0 bsr 20) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 4
end bor (case ((((G0 bsr 30) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 8
end bor (case (((G1 band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 16
end bor (case ((((G1 bsr 10) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 32
end bor (case ((((G1 bsr 20) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 64
end bor case ((((G1 bsr 30) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 128
end))))))),
            Fr0 = (case (((F0 band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 1
end bor (case ((((F0 bsr 10) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 2
end bor (case ((((F0 bsr 20) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 4
end bor (case ((((F0 bsr 30) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 8
end bor (case (((F1 band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 16
end bor (case ((((F1 bsr 10) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 32
end bor (case ((((F1 bsr 20) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 64
end bor case ((((F1 bsr 30) band 1023) band In10) =:= 0) of
    true -> 0;
    false -> 128
end))))))),
            Fhi = case ((((Meta bsr 20) band 1023) band In10) =:= 0) of
                true -> 0;
                false -> al_wrap((((Meta bsr 30) band 65535) bsl 16))
            end,
            Tco = case ((((Meta bsr 10) band 1023) band In10) =:= 0) of
                true -> 0;
                false -> 1099511627776
            end,
            (Gen bor (Gr bor (al_wrap(((Fr0 bor Fhi) bsl 8)) bor Tco)))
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

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

