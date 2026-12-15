% [Alien pure view (erlang) | 65 fns, 3 structs | 47 effectful]
% effects: spawn=2
-module(acr_ets_i64).
-export([ets_i64_new_cap/2, ets_i64_new/1, ets_i64_put/3, ets_i64_put_ttl/4, ets_i64_get/2, ets_i64_has/2, ets_i64_del/2, ets_i64_ttl/2, ets_i64_incr/3, ets_i64_put_many/3, ets_i64_get_many/2, ets_i64_size/1, ets_i64_expire_now/1, ets_i64_delete_table/1, i64_self_check_stale/0]).

%% Sharded packed i64->i64 ETS table handle with O(1) flat shard vector and per-table HashDoS seed.
-record(etsi64table, {shards, n_shards, seed}).

%% Reply messages sent from a packed i64 ETS shard actor back to the calling actor.
%% -type etsi64reply() :: {etsi64replyok, integer()} | {etsi64replyval, integer(), integer() | nil} | {etsi64replybool, integer(), boolean()} | {etsi64replyint, integer(), integer()} | {etsi64replymany, integer(), list(integer()), list(integer())} | {etsi64replyerr, integer(), atom()}.

%% Command messages accepted by each packed i64 ETS shard actor.
%% -type etsi64cmd() :: {etsi64cmdput, integer(), integer(), pid(), integer(), integer()} | {etsi64cmdputttl, integer(), integer(), integer(), pid(), integer(), integer()} | {etsi64cmdget, integer(), pid(), integer(), integer()} | {etsi64cmdhas, integer(), pid(), integer(), integer()} | {etsi64cmddel, integer(), pid(), integer(), integer()} | {etsi64cmdttl, integer(), pid(), integer(), integer()} | {etsi64cmdincr, integer(), integer(), pid(), integer(), integer()} | {etsi64cmdsize, pid(), integer(), integer()} | {etsi64cmdexpirenow, pid(), integer(), integer()} | {etsi64cmdputmany, list(integer()), list(integer()), pid(), integer(), integer()} | {etsi64cmdgetmany, list(integer()), pid(), integer(), integer()} | {etsi64cmdstop}.

% module acr_ets_i64

%% Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
% local
% !caps: !actors
% -spec a___acr_rt_pid_alive(pid()) -> boolean().
a___acr_rt_pid_alive(P) ->
    _S = self(),
    case (P =:= _S) of
        true -> true;
        false -> is_pid(P)
    end.

%% Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime).
% local
% !caps: (!io !actors)
% -spec i64_fresh_ref() -> integer().
i64_fresh_ref() ->
    R = acr_ref:acr_make_ref(),
    case (R =:= nil orelse R =:= []) of
        true -> sys_time_ns();
        false -> R
    end.

%% Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed.
% local
% !unique: M: (!map i64 i64)
% -spec i64_seed_map(integer(), #{integer() => integer()}) -> #{integer() => integer()}.
i64_seed_map(I, M) ->
    case (I >= 32) of
        true -> M;
        false -> i64_seed_map(al_wrap((I + 1)), al_put(M, I, I))
    end.

%% Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
% local
% !caps: (!io !actors)
% -spec i64_fresh_seed() -> integer().
i64_fresh_seed() ->
    Perm = al_map_fold(fun(Acc, K, _V) -> (al_wrap((al_wrap((Acc * 1105712113983612345)) + al_wrap((K + 31)))) band 1152921504606846975) end, 17, i64_seed_map(0, #{})),
    D = sha256((bytes_u64(Perm) ++ bytes_u64(sys_time_ns()) ++ bytes_u64(i64_fresh_ref()))),
    S = ((bytes_u56_at(D, 0) bor al_wrap(((al_at(D, 7) band 15) bsl 56))) band 1152921504606846975),
    case (S =:= 0) of
        true -> 712545724962285505;
        false -> S
    end.

make_etsi64table(Shards, NShards, Seed) -> #etsi64table{shards = Shards, n_shards = NShards, seed = Seed}.
etsi64table_p(X) -> is_record(X, etsi64table).
etsi64table_shards(#etsi64table{shards = Val}) -> Val.
etsi64table_with_shards(Rec, Val) -> Rec#etsi64table{shards = Val}.
etsi64table_n_shards(#etsi64table{n_shards = Val}) -> Val.
etsi64table_with_n_shards(Rec, Val) -> Rec#etsi64table{n_shards = Val}.
etsi64table_seed(#etsi64table{seed = Val}) -> Val.
etsi64table_with_seed(Rec, Val) -> Rec#etsi64table{seed = Val}.

%% Milliseconds a request may wait in a shard queue before it is dropped unapplied.
% local
% -spec i64_timeout_ms() -> integer().
i64_timeout_ms() ->
    10000.

%% Absolute deadline for a new request in nanoseconds.
% local
% !caps: !io
% -spec i64_deadline() -> integer().
i64_deadline() ->
    al_wrap((sys_time_ns() + al_wrap((i64_timeout_ms() * 1000000)))).

%% Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
% local
% -spec i64_wait_ms() -> integer().
i64_wait_ms() ->
    al_wrap((i64_timeout_ms() + 2000)).

%% Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
% local
% !caps: !io
% -spec i64_batch_wait(integer()) -> integer().
i64_batch_wait(Deadline) ->
    Left = al_wrap((al_wrap((Deadline + 2000000000)) - sys_time_ns())),
    case (Left =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap(al_div(Left, 1000000)) + 1))
    end.

%% True when a request deadline has passed (no cached clock).
% local
% !caps: !io
% -spec i64_expired_p(integer()) -> boolean().
i64_expired_p(Deadline) ->
    ((Deadline > 0) andalso (sys_time_ns() > Deadline)).

%% Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
% local
% !caps: !io
% -spec i64_expired_with_p(integer(), integer()) -> boolean().
i64_expired_with_p(Deadline, NowNs) ->
    case (Deadline =< 0) of
        true -> nil;
        false ->
            TNs = case (NowNs > 0) of
                true -> NowNs;
                false -> sys_time_ns()
            end,
            (TNs > Deadline)
    end.

%% Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
% local
% -spec i64_calc_exp(integer(), integer()) -> integer().
i64_calc_exp(NowMs, TtlMs) ->
    Mx = acr_ets_core:ets_fx_max(),
    case (TtlMs > al_wrap((Mx - NowMs))) of
        true -> Mx;
        false -> al_wrap((NowMs + TtlMs))
    end.

%% Count how many keys in ks are currently present in tab.
% local
% &borrow: Tab: &i64-vec
% -spec i64_count_hits(list(integer()), list(integer()), integer(), integer(), integer()) -> integer().
i64_count_hits(Tab, Ks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            i64_count_hits(
                Tab,
                Ks,
                al_wrap((I + 1)),
                N,
                case al_truthy(acr_ets_core:i64t_has(Tab, al_at(Ks, I))) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Fill found-keys vector from present keys in ks.
% local
% !unique: Dst: !i64-vec
% &borrow: Tab: &i64-vec
% -spec i64_fill_fkeys(list(integer()), list(integer()), integer(), integer(), list(integer()), integer()) -> list(integer()).
i64_fill_fkeys(Tab, Ks, I, N, Dst, J) ->
    case (I >= N) of
        true -> Dst;
        false ->
            K = al_at(Ks, I),
            case al_truthy(acr_ets_core:i64t_has(Tab, K)) of
                true -> i64_fill_fkeys(Tab, Ks, al_wrap((I + 1)), N, i64_vec_set(Dst, J, K), al_wrap((J + 1)));
                false -> i64_fill_fkeys(Tab, Ks, al_wrap((I + 1)), N, Dst, J)
            end
    end.

%% Fill found-vals vector matching found-keys.
% local
% !unique: Dst: !i64-vec
% &borrow: Tab: &i64-vec
% -spec i64_fill_fvals(list(integer()), list(integer()), integer(), integer(), list(integer())) -> list(integer()).
i64_fill_fvals(Tab, Fks, I, N, Dst) ->
    case (I >= N) of
        true -> Dst;
        false ->
            V = acr_ets_core:i64t_get(Tab, al_at(Fks, I)),
            i64_fill_fvals(
                Tab,
                Fks,
                al_wrap((I + 1)),
                N,
                i64_vec_set(
                    Dst,
                    I,
                    case (V =:= nil orelse V =:= []) of
                        true -> 0;
                        false -> V
                    end
                )
            )
    end.

%% True iff inserting key into tab can succeed without exceeding the 8,388,608-slot shard cap.
% local
% &borrow: Tab: &i64-vec
% -spec i64_can_insert_p(list(integer()), integer()) -> boolean().
i64_can_insert_p(Tab, Key) ->
    case (Key =:= 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_truthy(acr_ets_core:i64t_needs_grow_p(Tab))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (acr_ets_core:i64t_find_slot(Tab, Key) >= 0) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            acr_ets_core:i64t_can_grow_p(Tab)
                    end
            end
    end.

%% Apply packed i64-vec batch in fast non-TTL mode with capacity check per entry.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec
% -spec i64_fast_put_many(list(integer()), list(integer()), list(integer()), integer(), integer(), pid(), integer()) -> atom().
i64_fast_put_many(Tab, Ks, Vs, I, N, From, Ref) ->
    case (I >= N) of
        true ->
            (From ! {etsi64replyok, Ref}),
            i64_shard_loop_fast(Tab);
        false ->
            K = al_at(Ks, I),
            case (not al_truthy(i64_can_insert_p(Tab, K))) of
                true ->
                    (From ! {etsi64replyerr, Ref, capacity}),
                    i64_shard_loop_fast(Tab);
                false ->
                    i64_fast_put_many(
                        acr_ets_core:i64t_put(Tab, K, al_at(Vs, I)),
                        Ks,
                        Vs,
                        al_wrap((I + 1)),
                        N,
                        From,
                        Ref
                    )
            end
    end.

%% Zero-TTL-overhead packed i64 shard TCO loop (1 register); promotes on first EtsI64CmdPutTtl.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec
% -spec i64_shard_loop_fast(list(integer())) -> atom().
i64_shard_loop_fast(Tab) ->
    receive
        {etsi64cmdget, Key, From, Ref, Dl} -> case al_truthy(i64_expired_p(Dl)) of
            true -> nil;
            false -> (From ! {etsi64replyval, Ref, acr_ets_core:i64t_get(Tab, Key)})
        end,
        i64_shard_loop_fast(Tab);
        {etsi64cmdput, Key_1, Val, From_1, Ref_1, Dl_1} -> case al_truthy(i64_expired_p(Dl_1)) of
            true -> i64_shard_loop_fast(Tab);
            false -> case (not al_truthy(i64_can_insert_p(Tab, Key_1))) of
                true -> (From_1 ! {etsi64replyerr, Ref_1, capacity}),
                i64_shard_loop_fast(Tab);
                false -> (From_1 ! {etsi64replyok, Ref_1}),
                i64_shard_loop_fast(acr_ets_core:i64t_put(Tab, Key_1, Val))
            end
        end;
        {etsi64cmdhas, Key_2, From_2, Ref_2, Dl_2} -> case al_truthy(i64_expired_p(Dl_2)) of
            true -> nil;
            false -> (From_2 ! {etsi64replybool, Ref_2, acr_ets_core:i64t_has(Tab, Key_2)})
        end,
        i64_shard_loop_fast(Tab);
        {etsi64cmddel, Key_3, From_3, Ref_3, Dl_3} -> case al_truthy(i64_expired_p(Dl_3)) of
            true -> i64_shard_loop_fast(Tab);
            false ->
                (From_3 ! {etsi64replyok, Ref_3}),
                i64_shard_loop_fast(acr_ets_core:i64t_del(Tab, Key_3))
        end;
        {etsi64cmdincr, Key_4, Delta, From_4, Ref_4, Dl_4} -> case al_truthy(i64_expired_p(Dl_4)) of
            true -> i64_shard_loop_fast(Tab);
            false ->
                CurOpt = acr_ets_core:i64t_get(Tab, Key_4),
                Nxt = acr_ets_core:ets_i64_checked_add(
                    case (CurOpt =:= nil orelse CurOpt =:= []) of
                        true -> 0;
                        false -> CurOpt
                    end,
                    Delta
                ),
                case (Nxt =:= nil orelse Nxt =:= []) of
                    true -> (From_4 ! {etsi64replyerr, Ref_4, overflow}),
                    i64_shard_loop_fast(Tab);
                    false -> case ((CurOpt =:= nil orelse CurOpt =:= []) andalso (not al_truthy(i64_can_insert_p(Tab, Key_4)))) of
                        true -> (From_4 ! {etsi64replyerr, Ref_4, capacity}),
                        i64_shard_loop_fast(Tab);
                        false -> (From_4 ! {etsi64replyint, Ref_4, Nxt}),
                        i64_shard_loop_fast(acr_ets_core:i64t_put(Tab, Key_4, Nxt))
                    end
                end
        end;
        {etsi64cmdputmany, Ks, Vs, From_5, Ref_5, Dl_5} -> case al_truthy(i64_expired_p(Dl_5)) of
            true -> i64_shard_loop_fast(Tab);
            false -> i64_fast_put_many(Tab, Ks, Vs, 0, al_len(Ks), From_5, Ref_5)
        end;
        {etsi64cmdgetmany, Ks_1, From_6, Ref_6, Dl_6} -> case al_truthy(i64_expired_p(Dl_6)) of
            true -> nil;
            false ->
                Kn = al_len(Ks_1),
                Hits = i64_count_hits(Tab, Ks_1, 0, Kn, 0),
                Fks = i64_fill_fkeys(Tab, Ks_1, 0, Kn, al_vec(lists:duplicate(Hits, 0)), 0),
                Fvs = i64_fill_fvals(Tab, Fks, 0, Hits, al_vec(lists:duplicate(Hits, 0))),
                (From_6 ! {etsi64replymany, Ref_6, Fks, Fvs})
        end,
        i64_shard_loop_fast(Tab);
        {etsi64cmdsize, From_7, Ref_7, Dl_7} -> case al_truthy(i64_expired_p(Dl_7)) of
            true -> nil;
            false -> (From_7 ! {etsi64replyint, Ref_7, acr_ets_core:i64t_size(Tab)})
        end,
        i64_shard_loop_fast(Tab);
        {etsi64cmdttl, Key_5, From_8, Ref_8, Dl_8} -> case al_truthy(i64_expired_p(Dl_8)) of
            true -> nil;
            false ->
                (From_8 ! {etsi64replyint, Ref_8, case al_truthy(acr_ets_core:i64t_has(Tab, Key_5)) of
    true -> -1;
    false -> -2
end})
        end,
        i64_shard_loop_fast(Tab);
        {etsi64cmdexpirenow, From_9, Ref_9, Dl_9} -> case al_truthy(i64_expired_p(Dl_9)) of
            true -> nil;
            false -> (From_9 ! {etsi64replyint, Ref_9, 0})
        end,
        i64_shard_loop_fast(Tab);
        {etsi64cmdputttl, Key_6, Val_1, TtlMs, From_10, Ref_10, Dl_10} -> case al_truthy(i64_expired_p(Dl_10)) of
            true -> i64_shard_loop_fast(Tab);
            false -> case (TtlMs =< 0) of
                true -> (From_10 ! {etsi64replyok, Ref_10}),
                i64_shard_loop_fast(acr_ets_core:i64t_del(Tab, Key_6));
                false -> Nms = al_wrap(al_div(sys_time_ns(), 1000000)),
                Tcap = acr_ets_core:i64t_cap(Tab),
                i64_ttl_put(
                    Tab,
                    al_vec(lists:duplicate(Tcap, -1)),
                    acr_ets_wheel:wheel_new(Nms, 16),
                    Key_6,
                    Val_1,
                    true,
                    i64_calc_exp(Nms, TtlMs),
                    From_10,
                    Ref_10
                )
            end
        end;
        {etsi64cmdstop} -> stopped;
        _ -> i64_shard_loop_fast(Tab)
    end.

%% Shrink i64 TTL-mode shard if load fell to <= 12.5%, remapping tnodes and wheel back-pointers.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_maybe_shrink(list(integer()), list(integer()), list(integer())) -> atom().
i64_ttl_maybe_shrink(Tab, Tn, W) ->
    case al_truthy(acr_ets_core:i64t_should_shrink_p(Tab)) of
        true ->
            Ocap = acr_ets_core:i64t_cap(Tab),
            Ncap = acr_ets_core:i64t_shrink_target(Tab),
            Ntab = acr_ets_core:i64t_resize_copy(Tab, Ncap),
            Ntn = acr_ets_core:i64t_remap_tnodes(Tab, Ntab, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
            Nw = acr_ets_core:i64t_remap_wheel(Tab, Ntab, Tn, W, 0, Ocap),
            i64_shard_loop_ttl(Ntab, Ntn, Nw);
        false -> i64_shard_loop_ttl(Tab, Tn, W)
    end.

%% Drain all due entries from wheel W-EXP-HEAD in an i64 TTL shard, shrink if needed, then dispatch cmd.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_drain(list(integer()), list(integer()), list(integer()), etsi64cmd(), integer(), integer(), integer()) -> atom().
i64_ttl_drain(Tab, Tn, W, Cmd, NowNs, NowMs, Evicted) ->
    case (acr_ets_wheel:wheel_exp_head(W) < 0) of
        true ->
            case al_truthy(acr_ets_core:i64t_should_shrink_p(Tab)) of
                true ->
                    Ocap = acr_ets_core:i64t_cap(Tab),
                    Ncap = acr_ets_core:i64t_shrink_target(Tab),
                    Ntab = acr_ets_core:i64t_resize_copy(Tab, Ncap),
                    Ntn = acr_ets_core:i64t_remap_tnodes(Tab, Ntab, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
                    Nw = acr_ets_core:i64t_remap_wheel(Tab, Ntab, Tn, W, 0, Ocap),
                    i64_ttl_dispatch(Ntab, Ntn, Nw, Cmd, NowNs, NowMs, Evicted);
                false -> i64_ttl_dispatch(Tab, Tn, W, Cmd, NowNs, NowMs, Evicted)
            end;
        false ->
            W1 = acr_ets_wheel:wheel_pop_expired(W),
            Hole = acr_ets_wheel:wheel_ret0(W1),
            case (Hole =:= -2) of
                true -> i64_ttl_drain(acr_ets_core:i64t_del_zero(Tab), Tn, W1, Cmd, NowNs, NowMs, al_wrap((Evicted + 1)));
                false -> case ((Hole < 0) orelse (Hole >= acr_ets_core:i64t_cap(Tab))) of
                    true -> i64_ttl_drain(Tab, Tn, W1, Cmd, NowNs, NowMs, Evicted);
                    false -> Tn0 = i32_vec_set(Tn, Hole, -1),
                    W2 = acr_ets_core:i64t_shift_wheel(Tab, Tn0, W1, Hole),
                    Tn1 = acr_ets_core:i64t_shift_tnodes(Tab, Tn0, Hole),
                    Tab1 = acr_ets_core:i64t_del_slot(Tab, Hole),
                    i64_ttl_drain(Tab1, Tn1, W2, Cmd, NowNs, NowMs, al_wrap((Evicted + 1)))
                end
            end
    end.

%% Complete an i64 TTL-mode put after any needed growth, reply Ok, and loop.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_put_finish(list(integer()), list(integer()), list(integer()), integer(), integer(), boolean(), integer(), pid(), integer()) -> atom().
i64_ttl_put_finish(Tab, Tn, W, Key, Val, WithTtl, ExpMs, From, Ref) ->
    Tab1 = acr_ets_core:i64t_put_no_grow(Tab, Key, Val),
    Slot = acr_ets_core:i64t_ret0(Tab1),
    (From ! {etsi64replyok, Ref}),
    case (Slot =:= -2) of
        true -> OldNid = acr_ets_core:i64t_nid0(Tab1),
        case al_truthy(WithTtl) of
            true -> W1 = acr_ets_wheel:wheel_schedule(W, OldNid, -2, ExpMs),
            Tab2 = acr_ets_core:i64t_set_nid0(Tab1, acr_ets_wheel:wheel_ret0(W1)),
            i64_shard_loop_ttl(Tab2, Tn, W1);
            false -> case (OldNid >= 0) of
                true -> W1_1 = acr_ets_wheel:wheel_cancel(W, OldNid),
                Tab2_1 = acr_ets_core:i64t_set_nid0(Tab1, -1),
                i64_shard_loop_ttl(Tab2_1, Tn, W1_1);
                false -> i64_shard_loop_ttl(Tab1, Tn, W)
            end
        end;
        false -> case al_truthy(WithTtl) of
            true -> OldNid_1 = al_at(Tn, Slot),
            W1_2 = acr_ets_wheel:wheel_schedule(W, OldNid_1, Slot, ExpMs),
            Tn1 = i32_vec_set(Tn, Slot, acr_ets_wheel:wheel_ret0(W1_2)),
            i64_shard_loop_ttl(Tab1, Tn1, W1_2);
            false -> case (al_at(Tn, Slot) >= 0) of
                true -> OldNid_2 = al_at(Tn, Slot),
                W1_3 = acr_ets_wheel:wheel_cancel(W, OldNid_2),
                Tn1_1 = i32_vec_set(Tn, Slot, -1),
                i64_shard_loop_ttl(Tab1, Tn1_1, W1_3);
                false -> i64_shard_loop_ttl(Tab1, Tn, W)
            end
        end
    end.

%% Put or put-ttl in i64 TTL mode with atomic capacity pre-check, 2x growth, and wheel/tnodes remap.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_put(list(integer()), list(integer()), list(integer()), integer(), integer(), boolean(), integer(), pid(), integer()) -> atom().
i64_ttl_put(Tab, Tn, W, Key, Val, WithTtl, ExpMs, From, Ref) ->
    Hit = acr_ets_core:i64t_find_slot(Tab, Key),
    HasNid = case (Hit =:= -2) of
        true -> (acr_ets_core:i64t_nid0(Tab) >= 0);
        false -> case (Hit >= 0) of
            true -> (al_at(Tn, Hit) >= 0);
            false -> nil
        end
    end,
    NeedsGrow = case (not (Key =:= 0)) of
        true ->
            case al_truthy(acr_ets_core:i64t_needs_grow_p(Tab)) of true -> (Hit =:= -1); false -> nil end;
        false -> nil
    end,
    case ((al_truthy(WithTtl) andalso
            (not al_truthy(HasNid)) andalso
            (not al_truthy(acr_ets_wheel:wheel_can_alloc_p(W)))) orelse
        (al_truthy(NeedsGrow) andalso (not al_truthy(acr_ets_core:i64t_can_grow_p(Tab))))) of
        true -> (From ! {etsi64replyerr, Ref, capacity}),
        i64_shard_loop_ttl(Tab, Tn, W);
        false -> case al_truthy(NeedsGrow) of
            true -> Ocap = acr_ets_core:i64t_cap(Tab),
            Ntab = acr_ets_core:i64t_grow_copy(Tab),
            Ncap = acr_ets_core:i64t_cap(Ntab),
            Ntn = acr_ets_core:i64t_remap_tnodes(Tab, Ntab, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
            Nw = acr_ets_core:i64t_remap_wheel(Tab, Ntab, Tn, W, 0, Ocap),
            i64_ttl_put_finish(Ntab, Ntn, Nw, Key, Val, WithTtl, ExpMs, From, Ref);
            false -> i64_ttl_put_finish(Tab, Tn, W, Key, Val, WithTtl, ExpMs, From, Ref)
        end
    end.

%% Delete i64 key in TTL mode via backward-shift, cancelling any active TTL and shrinking if sparse.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_del(list(integer()), list(integer()), list(integer()), integer(), pid(), integer()) -> atom().
i64_ttl_del(Tab, Tn, W, Key, From, Ref) ->
    Slot = acr_ets_core:i64t_find_slot(Tab, Key),
    (From ! {etsi64replyok, Ref}),
    case (Slot =:= -1) of
        true -> i64_shard_loop_ttl(Tab, Tn, W);
        false -> case (Slot =:= -2) of
            true -> OldNid = acr_ets_core:i64t_nid0(Tab),
            case (OldNid >= 0) of
                true -> i64_ttl_maybe_shrink(acr_ets_core:i64t_del_zero(Tab), Tn, acr_ets_wheel:wheel_cancel(W, OldNid));
                false -> i64_ttl_maybe_shrink(acr_ets_core:i64t_del_zero(Tab), Tn, W)
            end;
            false -> OldNid_1 = al_at(Tn, Slot),
            W1 = case (OldNid_1 >= 0) of
                true -> acr_ets_wheel:wheel_cancel(W, OldNid_1);
                false -> W
            end,
            Tn0 = i32_vec_set(Tn, Slot, -1),
            W2 = acr_ets_core:i64t_shift_wheel(Tab, Tn0, W1, Slot),
            Tn1 = acr_ets_core:i64t_shift_tnodes(Tab, Tn0, Slot),
            Tab1 = acr_ets_core:i64t_del_slot(Tab, Slot),
            i64_ttl_maybe_shrink(Tab1, Tn1, W2)
        end
    end.

%% Atomically increment i64 counter in TTL mode with capacity pre-check, preserving any existing TTL.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_incr(list(integer()), list(integer()), list(integer()), integer(), integer(), pid(), integer()) -> atom().
i64_ttl_incr(Tab, Tn, W, Key, Delta, From, Ref) ->
    CurOpt = acr_ets_core:i64t_get(Tab, Key),
    Nxt = acr_ets_core:ets_i64_checked_add(
        case (CurOpt =:= nil orelse CurOpt =:= []) of
            true -> 0;
            false -> CurOpt
        end,
        Delta
    ),
    NeedsGrow = case (CurOpt =:= nil orelse CurOpt =:= []) of
        true ->
            case (not (Key =:= 0)) of true -> acr_ets_core:i64t_needs_grow_p(Tab); false -> nil end;
        false -> nil
    end,
    case (Nxt =:= nil orelse Nxt =:= []) of
        true -> (From ! {etsi64replyerr, Ref, overflow}),
        i64_shard_loop_ttl(Tab, Tn, W);
        false -> case (al_truthy(NeedsGrow) andalso (not al_truthy(acr_ets_core:i64t_can_grow_p(Tab)))) of
            true -> (From ! {etsi64replyerr, Ref, capacity}),
            i64_shard_loop_ttl(Tab, Tn, W);
            false -> case al_truthy(NeedsGrow) of
                true -> (From ! {etsi64replyint, Ref, Nxt}),
                Ocap = acr_ets_core:i64t_cap(Tab),
                Ntab = acr_ets_core:i64t_grow_copy(Tab),
                Ncap = acr_ets_core:i64t_cap(Ntab),
                Ntn = acr_ets_core:i64t_remap_tnodes(Tab, Ntab, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
                Nw = acr_ets_core:i64t_remap_wheel(Tab, Ntab, Tn, W, 0, Ocap),
                i64_shard_loop_ttl(acr_ets_core:i64t_put_no_grow(Ntab, Key, Nxt), Ntn, Nw);
                false -> (From ! {etsi64replyint, Ref, Nxt}),
                i64_shard_loop_ttl(acr_ets_core:i64t_put_no_grow(Tab, Key, Nxt), Tn, W)
            end
        end
    end.

%% Apply packed i64-vec batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_put_many(list(integer()), list(integer()), list(integer()), list(integer()), list(integer()), integer(), integer(), pid(), integer()) -> atom().
i64_ttl_put_many(Tab, Tn, W, Ks, Vs, I, N, From, Ref) ->
    case (I >= N) of
        true ->
            (From ! {etsi64replyok, Ref}),
            i64_shard_loop_ttl(Tab, Tn, W);
        false ->
            K = al_at(Ks, I),
            V = al_at(Vs, I),
            case ((not (K =:= 0)) andalso
                al_truthy(acr_ets_core:i64t_needs_grow_p(Tab)) andalso
                (acr_ets_core:i64t_find_slot(Tab, K) < 0)) of
                true ->
                    case (not al_truthy(acr_ets_core:i64t_can_grow_p(Tab))) of
                        true ->
                            (From ! {etsi64replyerr, Ref, capacity}),
                            i64_shard_loop_ttl(Tab, Tn, W);
                        false ->
                            Ocap = acr_ets_core:i64t_cap(Tab),
                            Ntab = acr_ets_core:i64t_grow_copy(Tab),
                            Ncap = acr_ets_core:i64t_cap(Ntab),
                            Ntn = acr_ets_core:i64t_remap_tnodes(Tab, Ntab, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
                            Nw = acr_ets_core:i64t_remap_wheel(Tab, Ntab, Tn, W, 0, Ocap),
                            i64_ttl_put_many(Ntab, Ntn, Nw, Ks, Vs, I, N, From, Ref)
                    end;
                false ->
                    Tab1 = acr_ets_core:i64t_put_no_grow(Tab, K, V),
                    Slot = acr_ets_core:i64t_ret0(Tab1),
                    case ((Slot =:= -2) andalso (acr_ets_core:i64t_nid0(Tab1) >= 0)) of
                        true -> Nid = acr_ets_core:i64t_nid0(Tab1),
                        W1 = acr_ets_wheel:wheel_cancel(W, Nid),
                        Tab2 = acr_ets_core:i64t_set_nid0(Tab1, -1),
                        i64_ttl_put_many(Tab2, Tn, W1, Ks, Vs, al_wrap((I + 1)), N, From, Ref);
                        false -> case ((Slot >= 0) andalso (al_at(Tn, Slot) >= 0)) of
                            true -> Nid_1 = al_at(Tn, Slot),
                            W1_1 = acr_ets_wheel:wheel_cancel(W, Nid_1),
                            Tn1 = i32_vec_set(Tn, Slot, -1),
                            i64_ttl_put_many(Tab1, Tn1, W1_1, Ks, Vs, al_wrap((I + 1)), N, From, Ref);
                            false -> i64_ttl_put_many(Tab1, Tn, W, Ks, Vs, al_wrap((I + 1)), N, From, Ref)
                        end
                    end
            end
    end.

%% Compute remaining TTL in ms for an i64 key in TTL mode (>0 expiring, -1 persistent, -2 absent).
% local
% &borrow: Tab: &i64-vec, Tn: &i32-vec, W: &i64-vec
% -spec i64_ttl_of(list(integer()), list(integer()), list(integer()), integer(), integer()) -> integer().
i64_ttl_of(Tab, Tn, W, Key, NowMs) ->
    Slot = acr_ets_core:i64t_find_slot(Tab, Key),
    case (Slot =:= -1) of
        true -> -2;
        false ->
            Nid = case (Slot =:= -2) of
                true -> acr_ets_core:i64t_nid0(Tab);
                false -> al_at(Tn, Slot)
            end,
            case (Nid < 0) of
                true -> -1;
                false ->
                    Rem = al_wrap((acr_ets_wheel:wheel_node_exp(W, Nid) - NowMs)),
                    case (Rem > 0) of
                        true -> Rem;
                        false -> 1
                    end
            end
    end.

%% Dispatch one validated packed i64 shard command in TTL mode after due expirations have drained.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_ttl_dispatch(list(integer()), list(integer()), list(integer()), etsi64cmd(), integer(), integer(), integer()) -> atom().
i64_ttl_dispatch(Tab, Tn, W, Cmd, NowNs, NowMs, Evicted) ->
    case Cmd of
        {etsi64cmdput, Key, Val, From, Ref, Dl} -> case al_truthy(i64_expired_with_p(Dl, NowNs)) of
            true -> i64_shard_loop_ttl(Tab, Tn, W);
            false -> i64_ttl_put(Tab, Tn, W, Key, Val, nil, 0, From, Ref)
        end;
        {etsi64cmdputttl, Key_1, Val_1, TtlMs, From_1, Ref_1, Dl_1} -> case al_truthy(i64_expired_with_p(Dl_1, NowNs)) of
            true -> i64_shard_loop_ttl(Tab, Tn, W);
            false -> case (TtlMs =< 0) of
                true -> i64_ttl_del(Tab, Tn, W, Key_1, From_1, Ref_1);
                false -> Nms = case (NowNs > 0) of
                    true -> NowMs;
                    false -> al_wrap(al_div(sys_time_ns(), 1000000))
                end,
                W1 = acr_ets_wheel:wheel_advance(W, Nms),
                Wcur = acr_ets_wheel:wheel_cur(W1),
                EffMs = case (Nms < Wcur) of
                    true -> Wcur;
                    false -> Nms
                end,
                i64_ttl_put(Tab, Tn, W1, Key_1, Val_1, true, i64_calc_exp(EffMs, TtlMs), From_1, Ref_1)
            end
        end;
        {etsi64cmdget, Key_2, From_2, Ref_2, Dl_2} -> case al_truthy(i64_expired_with_p(Dl_2, NowNs)) of
            true -> nil;
            false -> (From_2 ! {etsi64replyval, Ref_2, acr_ets_core:i64t_get(Tab, Key_2)})
        end,
        i64_shard_loop_ttl(Tab, Tn, W);
        {etsi64cmdhas, Key_3, From_3, Ref_3, Dl_3} -> case al_truthy(i64_expired_with_p(Dl_3, NowNs)) of
            true -> nil;
            false -> (From_3 ! {etsi64replybool, Ref_3, acr_ets_core:i64t_has(Tab, Key_3)})
        end,
        i64_shard_loop_ttl(Tab, Tn, W);
        {etsi64cmddel, Key_4, From_4, Ref_4, Dl_4} -> case al_truthy(i64_expired_with_p(Dl_4, NowNs)) of
            true -> i64_shard_loop_ttl(Tab, Tn, W);
            false -> i64_ttl_del(Tab, Tn, W, Key_4, From_4, Ref_4)
        end;
        {etsi64cmdttl, Key_5, From_5, Ref_5, Dl_5} -> case al_truthy(i64_expired_with_p(Dl_5, NowNs)) of
            true -> nil;
            false ->
                Nms_1 = case (NowNs > 0) of
                    true -> NowMs;
                    false -> al_wrap(al_div(sys_time_ns(), 1000000))
                end,
                (From_5 ! {etsi64replyint, Ref_5, i64_ttl_of(Tab, Tn, W, Key_5, Nms_1)})
        end,
        i64_shard_loop_ttl(Tab, Tn, W);
        {etsi64cmdincr, Key_6, Delta, From_6, Ref_6, Dl_6} -> case al_truthy(i64_expired_with_p(Dl_6, NowNs)) of
            true -> i64_shard_loop_ttl(Tab, Tn, W);
            false -> i64_ttl_incr(Tab, Tn, W, Key_6, Delta, From_6, Ref_6)
        end;
        {etsi64cmdsize, From_7, Ref_7, Dl_7} -> case al_truthy(i64_expired_with_p(Dl_7, NowNs)) of
            true -> nil;
            false -> (From_7 ! {etsi64replyint, Ref_7, acr_ets_core:i64t_size(Tab)})
        end,
        i64_shard_loop_ttl(Tab, Tn, W);
        {etsi64cmdexpirenow, From_8, Ref_8, Dl_8} -> case al_truthy(i64_expired_with_p(Dl_8, NowNs)) of
            true -> nil;
            false -> (From_8 ! {etsi64replyint, Ref_8, Evicted})
        end,
        i64_shard_loop_ttl(Tab, Tn, W);
        {etsi64cmdputmany, Ks, Vs, From_9, Ref_9, Dl_9} -> case al_truthy(i64_expired_with_p(Dl_9, NowNs)) of
            true -> i64_shard_loop_ttl(Tab, Tn, W);
            false -> i64_ttl_put_many(Tab, Tn, W, Ks, Vs, 0, al_len(Ks), From_9, Ref_9)
        end;
        {etsi64cmdgetmany, Ks_1, From_10, Ref_10, Dl_10} -> case al_truthy(i64_expired_with_p(Dl_10, NowNs)) of
            true -> nil;
            false ->
                Kn = al_len(Ks_1),
                Hits = i64_count_hits(Tab, Ks_1, 0, Kn, 0),
                Fks = i64_fill_fkeys(Tab, Ks_1, 0, Kn, al_vec(lists:duplicate(Hits, 0)), 0),
                Fvs = i64_fill_fvals(Tab, Fks, 0, Hits, al_vec(lists:duplicate(Hits, 0))),
                (From_10 ! {etsi64replymany, Ref_10, Fks, Fvs})
        end,
        i64_shard_loop_ttl(Tab, Tn, W);
        _ -> i64_shard_loop_ttl(Tab, Tn, W)
    end.

%% TTL-mode packed i64 shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
% local
% !caps: (!io !actors)
% !unique: Tab: !i64-vec, Tn: !i32-vec, W: !i64-vec
% -spec i64_shard_loop_ttl(list(integer()), list(integer()), list(integer())) -> atom().
i64_shard_loop_ttl(Tab, Tn, W) ->
    receive
        {etsi64cmdstop} -> stopped;
        Cmd -> case (acr_ets_wheel:wheel_live(W) > 0) of
            true ->
                NowNs = sys_time_ns(),
                NowMs = al_wrap(al_div(NowNs, 1000000)),
                W1 = acr_ets_wheel:wheel_advance(W, NowMs),
                case (acr_ets_wheel:wheel_exp_cnt(W1) > 0) of
                    true -> i64_ttl_drain(Tab, Tn, W1, Cmd, NowNs, NowMs, 0);
                    false -> i64_ttl_dispatch(Tab, Tn, W1, Cmd, NowNs, NowMs, 0)
                end;
            false -> i64_ttl_dispatch(Tab, Tn, W, Cmd, 0, 0, 0)
        end
    end.

%% Spawn keyed packed i64 shard actors into a flat vector.
% local
% !caps: (!io !actors)
% !unique: Sv: (!vec (pid etsi64cmd))
% -spec i64_spawn_shards(integer(), integer(), integer(), integer(), list(pid())) -> list(pid()).
i64_spawn_shards(I, N, Cap, Sseed, Sv) ->
    case (I >= N) of
        true -> Sv;
        false ->
            P = spawn(fun() -> al_apply(fun() -> i64_shard_loop_fast(acr_ets_core:i64t_new_seeded(Cap, Sseed)) end, nil) end),
            i64_spawn_shards(al_wrap((I + 1)), N, Cap, Sseed, vec_set(Sv, I, P))
    end.

%% Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
% !caps: (!io !actors)
% -spec ets_i64_new_cap(integer(), integer()) -> etsi64table().
ets_i64_new_cap(NShards, InitShardCap) ->
    N = case (NShards < 1) of
        true -> 1;
        false -> NShards
    end,
    Cap = acr_ets_core:ets_pow2_cap(InitShardCap, 8388608),
    Seed = i64_fresh_seed(),
    Sseed = acr_ets_core:splitmix61_seeded(Seed, 712545724962285505),
    P0 = spawn(fun() -> al_apply(fun() -> i64_shard_loop_fast(acr_ets_core:i64t_new_seeded(Cap, Sseed)) end, nil) end),
    Sv = i64_spawn_shards(1, N, Cap, Sseed, al_vec(lists:duplicate(N, P0))),
    make_etsi64table(Sv, N, Seed).

%% Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
% !caps: (!io !actors)
% -spec ets_i64_new(integer()) -> etsi64table().
ets_i64_new(NShards) ->
    ets_i64_new_cap(NShards, 16).

%% Route an i64 key to its shard actor pid in O(1) via keyed SplitMix61 + Lemire fastrange.
% local
% -spec i64_shard_for(etsi64table(), integer()) -> pid().
i64_shard_for(Tbl, Key) ->
    al_at(etsi64table_shards(Tbl), acr_ets_core:ets_shard_idx_i64_seeded(Key, etsi64table_n_shards(Tbl), etsi64table_seed(Tbl))).

%% Clamp one liveness-probe receive slice against remaining deadline ms.
% local
% -spec i64_slice_ms(integer(), integer()) -> integer().
i64_slice_ms(Rem, Slice) ->
    case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end.

%% Await EtsI64ReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec i64_await_ok(pid(), integer(), integer(), integer(), integer()) -> boolean().
i64_await_ok(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsi64replyok, R2} -> case (R2 =:= Ref) of
            true -> true;
            false -> i64_await_ok(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyval, R2_1, _} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> i64_await_ok(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replybool, R2_2, _} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> i64_await_ok(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyint, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> i64_await_ok(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replymany, R2_4, _, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> i64_await_ok(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyerr, R2_5, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> i64_await_ok(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = i64_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        i64_await_ok(Sh, Ref, Dl, Ns, i64_slice_ms(Rem, Ns));
                        false -> i64_await_ok(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Await EtsI64ReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec i64_await_val(pid(), integer(), integer(), integer(), integer()) -> integer() | nil.
i64_await_val(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsi64replyval, R2, Val} -> case (R2 =:= Ref) of
            true -> Val;
            false -> i64_await_val(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyok, R2_1} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> i64_await_val(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replybool, R2_2, _} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> i64_await_val(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyint, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> i64_await_val(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replymany, R2_4, _, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> i64_await_val(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyerr, R2_5, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> i64_await_val(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = i64_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        i64_await_val(Sh, Ref, Dl, Ns, i64_slice_ms(Rem, Ns));
                        false -> i64_await_val(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Await EtsI64ReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec i64_await_bool(pid(), integer(), integer(), integer(), integer()) -> boolean().
i64_await_bool(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsi64replybool, R2, Flag} -> case (R2 =:= Ref) of
            true -> Flag;
            false -> i64_await_bool(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyok, R2_1} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> i64_await_bool(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyval, R2_2, _} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> i64_await_bool(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyint, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> i64_await_bool(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replymany, R2_4, _, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> i64_await_bool(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyerr, R2_5, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> i64_await_bool(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = i64_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        i64_await_bool(Sh, Ref, Dl, Ns, i64_slice_ms(Rem, Ns));
                        false -> i64_await_bool(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Await EtsI64ReplyInt (or EtsI64ReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec i64_await_int(pid(), integer(), integer(), integer(), integer()) -> integer() | nil.
i64_await_int(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsi64replyint, R2, Num} -> case (R2 =:= Ref) of
            true -> Num;
            false -> i64_await_int(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyerr, R2_1, _} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> i64_await_int(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyok, R2_2} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> i64_await_int(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replyval, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> i64_await_int(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replybool, R2_4, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> i64_await_int(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end;
        {etsi64replymany, R2_5, _, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> i64_await_int(Sh, Ref, Dl, Slice, i64_slice_ms(i64_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = i64_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        i64_await_int(Sh, Ref, Dl, Ns, i64_slice_ms(Rem, Ns));
                        false -> i64_await_int(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Insert or update a persistent i64 key-value pair (cancels any prior TTL).
% !caps: (!io !actors)
% -spec ets_i64_put(etsi64table(), integer(), integer()) -> boolean().
ets_i64_put(Tbl, Key, Val) ->
    Sh = i64_shard_for(Tbl, Key),
    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
        true -> nil;
        false ->
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            (Sh ! {etsi64cmdput, Key, Val, Me, Ref, Dl}),
            i64_await_ok(Sh, Ref, Dl, 25, 25)
    end.

%% Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
% !caps: (!io !actors)
% -spec ets_i64_put_ttl(etsi64table(), integer(), integer(), integer()) -> boolean().
ets_i64_put_ttl(Tbl, Key, Val, TtlMs) ->
    Sh = i64_shard_for(Tbl, Key),
    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
        true -> nil;
        false ->
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            (Sh ! {etsi64cmdputttl, Key, Val, TtlMs, Me, Ref, Dl}),
            i64_await_ok(Sh, Ref, Dl, 25, 25)
    end.

%% Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
% !caps: (!io !actors)
% -spec ets_i64_get(etsi64table(), integer()) -> integer() | nil.
ets_i64_get(Tbl, Key) ->
    Sh = i64_shard_for(Tbl, Key),
    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
        true -> nil;
        false ->
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            (Sh ! {etsi64cmdget, Key, Me, Ref, Dl}),
            i64_await_val(Sh, Ref, Dl, 25, 25)
    end.

%% Check whether a live i64 key exists in the packed table.
% !caps: (!io !actors)
% -spec ets_i64_has(etsi64table(), integer()) -> boolean().
ets_i64_has(Tbl, Key) ->
    Sh = i64_shard_for(Tbl, Key),
    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
        true -> nil;
        false ->
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            (Sh ! {etsi64cmdhas, Key, Me, Ref, Dl}),
            i64_await_bool(Sh, Ref, Dl, 25, 25)
    end.

%% Delete an i64 key via backward-shift deletion.
% !caps: (!io !actors)
% -spec ets_i64_del(etsi64table(), integer()) -> boolean().
ets_i64_del(Tbl, Key) ->
    Sh = i64_shard_for(Tbl, Key),
    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
        true -> nil;
        false ->
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            (Sh ! {etsi64cmddel, Key, Me, Ref, Dl}),
            i64_await_ok(Sh, Ref, Dl, 25, 25)
    end.

%% Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
% !caps: (!io !actors)
% -spec ets_i64_ttl(etsi64table(), integer()) -> integer().
ets_i64_ttl(Tbl, Key) ->
    Sh = i64_shard_for(Tbl, Key),
    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
        true -> -2;
        false ->
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            _S = (Sh ! {etsi64cmdttl, Key, Me, Ref, Dl}),
            Res = i64_await_int(Sh, Ref, Dl, 25, 25),
            case (Res =:= nil orelse Res =:= []) of
                true -> -2;
                false -> Res
            end
    end.

%% Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
% !caps: (!io !actors)
% -spec ets_i64_incr(etsi64table(), integer(), integer()) -> integer() | nil.
ets_i64_incr(Tbl, Key, Delta) ->
    Sh = i64_shard_for(Tbl, Key),
    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
        true -> nil;
        false ->
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            (Sh ! {etsi64cmdincr, Key, Delta, Me, Ref, Dl}),
            i64_await_int(Sh, Ref, Dl, 25, 25)
    end.

%% Compute keyed shard index for each key in O(N) into sids[i].
% local
% !unique: Sids: !i32-vec
% -spec i64_assign_sids(list(integer()), integer(), integer(), integer(), integer(), list(integer())) -> list(integer()).
i64_assign_sids(Ks, I, N, Ns, Seed, Sids) ->
    case (I >= N) of
        true -> Sids;
        false ->
            i64_assign_sids(
                Ks,
                al_wrap((I + 1)),
                N,
                Ns,
                Seed,
                i32_vec_set(Sids, I, acr_ets_core:ets_shard_idx_i64_seeded(al_at(Ks, I), Ns, Seed))
            )
    end.

%% Tally per-shard counts from precomputed sids in O(N).
% local
% !unique: Cnts: !i32-vec
% -spec i64_tally_sids(list(integer()), integer(), integer(), list(integer())) -> list(integer()).
i64_tally_sids(Sids, I, N, Cnts) ->
    case (I >= N) of
        true -> Cnts;
        false ->
            S = al_at(Sids, I),
            C = al_at(Cnts, S),
            i64_tally_sids(Sids, al_wrap((I + 1)), N, i32_vec_set(Cnts, S, al_wrap((C + 1))))
    end.

%% Compute exclusive prefix sums of cnts[0..ns) into offs[0..ns] in O(ns).
% local
% !unique: Offs: !i32-vec
% -spec i64_prefix_sums(list(integer()), integer(), integer(), integer(), list(integer())) -> list(integer()).
i64_prefix_sums(Cnts, I, Ns, Acc, Offs) ->
    case (I >= Ns) of
        true -> i32_vec_set(Offs, Ns, Acc);
        false ->
            i64_prefix_sums(
                Cnts,
                al_wrap((I + 1)),
                Ns,
                al_wrap((Acc + al_at(Cnts, I))),
                i32_vec_set(Offs, I, Acc)
            )
    end.

%% Compute write destination index for each input slot in O(N) into pos[0..n) preserving input order.
% local
% !unique: Cur: !i32-vec, Pos: !i32-vec
% -spec i64_plan_pos(list(integer()), integer(), integer(), list(integer()), list(integer())) -> list(integer()).
i64_plan_pos(Sids, I, N, Cur, Pos) ->
    case (I >= N) of
        true -> Pos;
        false ->
            S = al_at(Sids, I),
            P = al_at(Cur, S),
            i64_plan_pos(
                Sids,
                al_wrap((I + 1)),
                N,
                i32_vec_set(Cur, S, al_wrap((P + 1))),
                i32_vec_set(Pos, I, P)
            )
    end.

%% Scatter src i64-vec into dst according to precomputed destination positions pos in O(N).
% local
% !unique: Dst: !i64-vec
% -spec i64_scatter_vec(list(integer()), list(integer()), integer(), integer(), list(integer())) -> list(integer()).
i64_scatter_vec(Src, Pos, I, N, Dst) ->
    case (I >= N) of
        true -> Dst;
        false -> i64_scatter_vec(Src, Pos, al_wrap((I + 1)), N, i64_vec_set(Dst, al_at(Pos, I), al_at(Src, I)))
    end.

%% Send one shard's [lo..hi) range as <= 65536-lane put-many chunks to stay under ACR message caps.
% local
% !caps: !actors
% -spec i64_send_put_range(pid(), list(integer()), list(integer()), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
i64_send_put_range(Sh, Pks, Pvs, Lo, Hi, Me, Ref, Dl, Sent) ->
    case (Lo >= Hi) of
        true -> Sent;
        false ->
            End = case (al_wrap((Hi - Lo)) > 65536) of
                true -> al_wrap((Lo + 65536));
                false -> Hi
            end,
            (Sh ! {etsi64cmdputmany, al_vec_sub(Pks, Lo, End), al_vec_sub(Pvs, Lo, End), Me, Ref, Dl}),
            i64_send_put_range(Sh, Pks, Pvs, End, Hi, Me, Ref, Dl, al_wrap((Sent + 1)))
    end.

%% Send packed put-many slices from pre-partitioned flat buffers; returns sent count or -1 if dead.
% local
% !caps: !actors
% -spec i64_send_put_slices(list(pid()), list(integer()), list(integer()), list(integer()), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
i64_send_put_slices(Svec, Pks, Pvs, Offs, Sid, Ns, Me, Ref, Dl, Sent) ->
    case (Sid >= Ns) of
        true -> Sent;
        false ->
            Lo = al_at(Offs, Sid),
            Hi = al_at(Offs, al_wrap((Sid + 1))),
            case (Lo >= Hi) of
                true -> i64_send_put_slices(Svec, Pks, Pvs, Offs, al_wrap((Sid + 1)), Ns, Me, Ref, Dl, Sent);
                false ->
                    Sh = al_at(Svec, Sid),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> -1;
                        false ->
                            S1 = i64_send_put_range(Sh, Pks, Pvs, Lo, Hi, Me, Ref, Dl, Sent),
                            i64_send_put_slices(Svec, Pks, Pvs, Offs, al_wrap((Sid + 1)), Ns, Me, Ref, Dl, S1)
                    end
            end
    end.

%% Await n EtsI64ReplyOk acknowledgements from a batch put.
% local
% !caps: (!io !actors)
% -spec i64_await_writes(integer(), integer(), integer()) -> boolean().
i64_await_writes(N, Ref, Dl) ->
    case (N =< 0) of
        true -> true;
        false ->
            receive
                {etsi64replyok, R2} -> case (R2 =:= Ref) of
                    true -> i64_await_writes(al_wrap((N - 1)), Ref, Dl);
                    false -> i64_await_writes(N, Ref, Dl)
                end;
                {etsi64replyval, R2_1, _} -> case (R2_1 =:= Ref) of
                    true -> nil;
                    false -> i64_await_writes(N, Ref, Dl)
                end;
                {etsi64replybool, R2_2, _} -> case (R2_2 =:= Ref) of
                    true -> nil;
                    false -> i64_await_writes(N, Ref, Dl)
                end;
                {etsi64replyint, R2_3, _} -> case (R2_3 =:= Ref) of
                    true -> nil;
                    false -> i64_await_writes(N, Ref, Dl)
                end;
                {etsi64replymany, R2_4, _, _} -> case (R2_4 =:= Ref) of
                    true -> nil;
                    false -> i64_await_writes(N, Ref, Dl)
                end;
                {etsi64replyerr, R2_5, _} -> case (R2_5 =:= Ref) of
                    true -> nil;
                    false -> i64_await_writes(N, Ref, Dl)
                end
            after i64_batch_wait(Dl) ->
                nil
            end
    end.

%% Write packed i64-vec (keys, vals) across shards in parallel via O(N) scatter; failure may leave partial writes.
% !caps: (!io !actors)
% -spec ets_i64_put_many(etsi64table(), list(integer()), list(integer())) -> boolean().
ets_i64_put_many(Tbl, Keys, Vals) ->
    N = al_len(Keys),
    case (not (N =:= al_len(Vals))) of
        true -> nil;
        false -> case (N =:= 0) of
            true -> true;
            false -> Ns = etsi64table_n_shards(Tbl),
            Svec = etsi64table_shards(Tbl),
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            case (Ns =:= 1) of
                true ->
                    Sh = al_at(Svec, 0),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> nil;
                        false ->
                            Sent = case (N =< 65536) of
                                true ->
                                    (Sh ! {etsi64cmdputmany, Keys, Vals, Me, Ref, Dl}),
                                    1;
                                false -> i64_send_put_range(Sh, Keys, Vals, 0, N, Me, Ref, Dl, 0)
                            end,
                            i64_await_writes(Sent, Ref, Dl)
                    end;
                false ->
                    Sids = i64_assign_sids(Keys, 0, N, Ns, etsi64table_seed(Tbl), al_vec(lists:duplicate(N, 0))),
                    Cnts = i64_tally_sids(Sids, 0, N, al_vec(lists:duplicate(Ns, 0))),
                    Offs = i64_prefix_sums(Cnts, 0, Ns, 0, al_vec(lists:duplicate(al_wrap((Ns + 1)), 0))),
                    Pos = i64_plan_pos(Sids, 0, N, al_vec_sub(Offs, 0, Ns), al_vec(lists:duplicate(N, 0))),
                    Pks = i64_scatter_vec(Keys, Pos, 0, N, al_vec(lists:duplicate(N, 0))),
                    Pvs = i64_scatter_vec(Vals, Pos, 0, N, al_vec(lists:duplicate(N, 0))),
                    Sent_1 = i64_send_put_slices(Svec, Pks, Pvs, Offs, 0, Ns, Me, Ref, Dl, 0),
                    case (Sent_1 < 0) of
                        true -> nil;
                        false -> i64_await_writes(Sent_1, Ref, Dl)
                    end
            end
        end
    end.

%% Send one shard's [lo..hi) range as <= 65536-lane get-many chunks to stay under ACR message caps.
% local
% !caps: !actors
% -spec i64_send_get_range(pid(), list(integer()), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
i64_send_get_range(Sh, Pks, Lo, Hi, Me, Ref, Dl, Sent) ->
    case (Lo >= Hi) of
        true -> Sent;
        false ->
            End = case (al_wrap((Hi - Lo)) > 65536) of
                true -> al_wrap((Lo + 65536));
                false -> Hi
            end,
            (Sh ! {etsi64cmdgetmany, al_vec_sub(Pks, Lo, End), Me, Ref, Dl}),
            i64_send_get_range(Sh, Pks, End, Hi, Me, Ref, Dl, al_wrap((Sent + 1)))
    end.

%% Send packed get-many slices from pre-partitioned flat buffer; returns sent count or -1 if dead.
% local
% !caps: !actors
% -spec i64_send_get_slices(list(pid()), list(integer()), list(integer()), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
i64_send_get_slices(Svec, Pks, Offs, Sid, Ns, Me, Ref, Dl, Sent) ->
    case (Sid >= Ns) of
        true -> Sent;
        false ->
            Lo = al_at(Offs, Sid),
            Hi = al_at(Offs, al_wrap((Sid + 1))),
            case (Lo >= Hi) of
                true -> i64_send_get_slices(Svec, Pks, Offs, al_wrap((Sid + 1)), Ns, Me, Ref, Dl, Sent);
                false ->
                    Sh = al_at(Svec, Sid),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> -1;
                        false ->
                            S1 = i64_send_get_range(Sh, Pks, Lo, Hi, Me, Ref, Dl, Sent),
                            i64_send_get_slices(Svec, Pks, Offs, al_wrap((Sid + 1)), Ns, Me, Ref, Dl, S1)
                    end
            end
    end.

%% Copy all lanes of src into dst starting at off.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% -spec i64_blit(list(integer()), integer(), integer(), list(integer()), integer()) -> list(integer()).
i64_blit(Src, I, N, Dst, Off) ->
    case (I >= N) of
        true -> Dst;
        false -> i64_blit(Src, al_wrap((I + 1)), N, i64_vec_set(Dst, al_wrap((Off + I)), al_at(Src, I)), Off)
    end.

%% Concatenate a list of packed i64-vec chunks into one flat i64-vec.
% local
% !unique: Dst: !i64-vec
% -spec i64_concat_chunks(list(list(integer())), list(integer()), integer()) -> list(integer()).
i64_concat_chunks(Chunks, Dst, Off) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> Dst;
        false ->
            C = al_car(Chunks),
            Cn = al_len(C),
            i64_concat_chunks(al_cdr(Chunks), i64_blit(C, 0, Cn, Dst, Off), al_wrap((Off + Cn)))
    end.

%% Await n EtsI64ReplyMany chunks and merge into (found-keys . found-vals).
% local
% !caps: (!io !actors)
% -spec i64_await_reads(integer(), integer(), integer(), list(list(integer())), list(list(integer())), integer()) -> {list(integer()), list(integer())} | nil.
i64_await_reads(N, Ref, Dl, Kcs, Vcs, Tot) ->
    case (N =< 0) of
        true -> al_cons(i64_concat_chunks(Kcs, al_vec(lists:duplicate(Tot, 0)), 0), i64_concat_chunks(Vcs, al_vec(lists:duplicate(Tot, 0)), 0));
        false ->
            receive
                {etsi64replymany, R2, Fks, Fvs} -> case (R2 =:= Ref) of
                    true ->
                        i64_await_reads(
                            al_wrap((N - 1)),
                            Ref,
                            Dl,
                            al_cons(Fks, Kcs),
                            al_cons(Fvs, Vcs),
                            al_wrap((Tot + al_len(Fks)))
                        );
                    false -> i64_await_reads(N, Ref, Dl, Kcs, Vcs, Tot)
                end;
                {etsi64replyok, R2_1} -> case (R2_1 =:= Ref) of
                    true -> nil;
                    false -> i64_await_reads(N, Ref, Dl, Kcs, Vcs, Tot)
                end;
                {etsi64replyval, R2_2, _} -> case (R2_2 =:= Ref) of
                    true -> nil;
                    false -> i64_await_reads(N, Ref, Dl, Kcs, Vcs, Tot)
                end;
                {etsi64replybool, R2_3, _} -> case (R2_3 =:= Ref) of
                    true -> nil;
                    false -> i64_await_reads(N, Ref, Dl, Kcs, Vcs, Tot)
                end;
                {etsi64replyint, R2_4, _} -> case (R2_4 =:= Ref) of
                    true -> nil;
                    false -> i64_await_reads(N, Ref, Dl, Kcs, Vcs, Tot)
                end;
                {etsi64replyerr, R2_5, _} -> case (R2_5 =:= Ref) of
                    true -> nil;
                    false -> i64_await_reads(N, Ref, Dl, Kcs, Vcs, Tot)
                end
            after i64_batch_wait(Dl) ->
                nil
            end
    end.

%% Read packed i64-vec keys across shards in parallel via O(N) scatter, returning (found-keys . found-vals).
% !caps: (!io !actors)
% -spec ets_i64_get_many(etsi64table(), list(integer())) -> {list(integer()), list(integer())} | nil.
ets_i64_get_many(Tbl, Keys) ->
    N = al_len(Keys),
    case (N =:= 0) of
        true -> al_cons(al_vec(lists:duplicate(0, 0)), al_vec(lists:duplicate(0, 0)));
        false ->
            Ns = etsi64table_n_shards(Tbl),
            Svec = etsi64table_shards(Tbl),
            Me = self(),
            Ref = i64_fresh_ref(),
            Dl = i64_deadline(),
            case (Ns =:= 1) of
                true ->
                    Sh = al_at(Svec, 0),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> nil;
                        false ->
                            Sent = case (N =< 65536) of
                                true ->
                                    (Sh ! {etsi64cmdgetmany, Keys, Me, Ref, Dl}),
                                    1;
                                false -> i64_send_get_range(Sh, Keys, 0, N, Me, Ref, Dl, 0)
                            end,
                            i64_await_reads(Sent, Ref, Dl, nil, nil, 0)
                    end;
                false ->
                    Sids = i64_assign_sids(Keys, 0, N, Ns, etsi64table_seed(Tbl), al_vec(lists:duplicate(N, 0))),
                    Cnts = i64_tally_sids(Sids, 0, N, al_vec(lists:duplicate(Ns, 0))),
                    Offs = i64_prefix_sums(Cnts, 0, Ns, 0, al_vec(lists:duplicate(al_wrap((Ns + 1)), 0))),
                    Pos = i64_plan_pos(Sids, 0, N, al_vec_sub(Offs, 0, Ns), al_vec(lists:duplicate(N, 0))),
                    Pks = i64_scatter_vec(Keys, Pos, 0, N, al_vec(lists:duplicate(N, 0))),
                    Sent_1 = i64_send_get_slices(Svec, Pks, Offs, 0, Ns, Me, Ref, Dl, 0),
                    case (Sent_1 < 0) of
                        true -> nil;
                        false -> i64_await_reads(Sent_1, Ref, Dl, nil, nil, 0)
                    end
            end
    end.

%% Fan out an integer query (kind 0 = size, 1 = expire-now) across all live i64 shards.
% local
% !caps: !actors
% -spec i64_fanout_int(list(pid()), integer(), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
i64_fanout_int(Svec, I, N, Kind, Me, Ref, Dl, Sent) ->
    case (I >= N) of
        true -> Sent;
        false ->
            Sh = al_at(Svec, I),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> i64_fanout_int(Svec, al_wrap((I + 1)), N, Kind, Me, Ref, Dl, Sent);
                false ->
                    (Sh ! case (Kind =:= 0) of
    true -> {etsi64cmdsize, Me, Ref, Dl};
    false -> {etsi64cmdexpirenow, Me, Ref, Dl}
end),
                    i64_fanout_int(Svec, al_wrap((I + 1)), N, Kind, Me, Ref, Dl, al_wrap((Sent + 1)))
            end
    end.

%% Collect and sum n EtsI64ReplyInt responses.
% local
% !caps: (!io !actors)
% -spec i64_await_sum(integer(), integer(), integer(), integer()) -> integer().
i64_await_sum(N, Ref, Dl, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            receive
                {etsi64replyint, R2, Val} -> case (R2 =:= Ref) of
                    true -> i64_await_sum(al_wrap((N - 1)), Ref, Dl, al_wrap((Acc + Val)));
                    false -> i64_await_sum(N, Ref, Dl, Acc)
                end;
                {etsi64replyok, R2_1} -> case (R2_1 =:= Ref) of
                    true -> Acc;
                    false -> i64_await_sum(N, Ref, Dl, Acc)
                end;
                {etsi64replyval, R2_2, _} -> case (R2_2 =:= Ref) of
                    true -> Acc;
                    false -> i64_await_sum(N, Ref, Dl, Acc)
                end;
                {etsi64replybool, R2_3, _} -> case (R2_3 =:= Ref) of
                    true -> Acc;
                    false -> i64_await_sum(N, Ref, Dl, Acc)
                end;
                {etsi64replymany, R2_4, _, _} -> case (R2_4 =:= Ref) of
                    true -> Acc;
                    false -> i64_await_sum(N, Ref, Dl, Acc)
                end;
                {etsi64replyerr, R2_5, _} -> case (R2_5 =:= Ref) of
                    true -> Acc;
                    false -> i64_await_sum(N, Ref, Dl, Acc)
                end
            after i64_batch_wait(Dl) ->
                Acc
            end
    end.

%% Return the total number of live entries across all packed i64 shards via 1-RTT parallel fan-out.
% !caps: (!io !actors)
% -spec ets_i64_size(etsi64table()) -> integer().
ets_i64_size(Tbl) ->
    Me = self(),
    Ref = i64_fresh_ref(),
    Dl = i64_deadline(),
    Sent = i64_fanout_int(etsi64table_shards(Tbl), 0, etsi64table_n_shards(Tbl), 0, Me, Ref, Dl, 0),
    case (Sent =< 0) of
        true -> 0;
        false -> i64_await_sum(Sent, Ref, Dl, 0)
    end.

%% Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
% !caps: (!io !actors)
% -spec ets_i64_expire_now(etsi64table()) -> integer().
ets_i64_expire_now(Tbl) ->
    Me = self(),
    Ref = i64_fresh_ref(),
    Dl = i64_deadline(),
    Sent = i64_fanout_int(etsi64table_shards(Tbl), 0, etsi64table_n_shards(Tbl), 1, Me, Ref, Dl, 0),
    case (Sent =< 0) of
        true -> 0;
        false -> i64_await_sum(Sent, Ref, Dl, 0)
    end.

%% Send stop signal to each packed i64 shard actor.
% local
% !caps: !actors
% -spec i64_stop_vec(list(pid()), integer(), integer()) -> boolean().
i64_stop_vec(Svec, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            (al_at(Svec, I) ! {etsi64cmdstop}),
            i64_stop_vec(Svec, al_wrap((I + 1)), N)
    end.

%% Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
% !caps: !actors
% -spec ets_i64_delete_table(etsi64table()) -> boolean().
ets_i64_delete_table(Tbl) ->
    i64_stop_vec(etsi64table_shards(Tbl), 0, etsi64table_n_shards(Tbl)).

%% Self-check: stale EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
% !caps: (!io !actors)
% -spec i64_self_check_stale() -> boolean().
i64_self_check_stale() ->
    MeI = self(),
    MeT = self(),
    It = ets_i64_new(2),
    ets_i64_put(It, 7, 777),
    (MeT ! 'keep-i64'),
    (MeI ! {etsi64replyval, 3, 999}),
    G = (ets_i64_get(It, 7) =:= 777),
    Kept = receive
        'keep-i64' -> true
    after 500 ->
        nil
    end,
    ets_i64_delete_table(It),
    case al_truthy(G) of true -> Kept; false -> nil end.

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

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->
    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;
al_vec_sub(_, _, _) -> erlang:error(badarg).

