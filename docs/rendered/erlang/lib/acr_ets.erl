% [Alien pure view (erlang) | 93 fns, 3 structs | 79 effectful]
% effects: spawn=2
-module(acr_ets).
-export([ets_new_cap/2, ets_new/1, ets_put/3, ets_put_ttl/4, ets_get/2, ets_has/2, ets_del/2, ets_ttl/2, ets_update_counter/3, ets_get_many/2, ets_put_many/2, ets_size/1, ets_expire_now/1, ets_keys/1, ets_delete_table/1, ets_i64_new_cap/2, ets_i64_new/1, ets_i64_put/3, ets_i64_put_ttl/4, ets_i64_get/2, ets_i64_has/2, ets_i64_del/2, ets_i64_ttl/2, ets_i64_incr/3, ets_i64_put_many/3, ets_i64_get_many/2, ets_i64_size/1, ets_i64_expire_now/1, ets_i64_delete_table/1, ets_self_check_stale/0]).

%% Sharded string ETS table handle keeping shards/n-shards compatible while adding O(1) vec + HashDoS seed.
-record(etstable, {shards, n_shards, shard_vec, seed}).

%% Re-exported packed i64->i64 ETS table types.
%% -type etsi64table() :: acr_ets_i64:etsi64table().

%% -type etsi64cmd() :: acr_ets_i64:etsi64cmd().

%% -type etsi64reply() :: acr_ets_i64:etsi64reply().

%% Reply messages sent from a string ETS shard actor back to the calling actor.
%% -type etsshardreply() :: {etsreplyok, integer()} | {etsreplyval, integer(), string() | nil} | {etsreplybool, integer(), boolean()} | {etsreplyint, integer(), integer()} | {etsreplykeys, integer(), list(string())} | {etsreplymany, integer(), list({string(), string()})} | {etsreplyerr, integer(), atom()}.

%% Command messages accepted by each string ETS shard actor.
%% -type etsshardcmd() :: {etscmdput, string(), string(), pid(), integer(), integer()} | {etscmdputttl, string(), string(), integer(), pid(), integer(), integer()} | {etscmdget, string(), pid(), integer(), integer()} | {etscmdhas, string(), pid(), integer(), integer()} | {etscmddel, string(), pid(), integer(), integer()} | {etscmdttl, string(), pid(), integer(), integer()} | {etscmdexpirenow, pid(), integer(), integer()} | {etscmdupdatecounter, string(), integer(), pid(), integer(), integer()} | {etscmdgetmany, list(string()), pid(), integer(), integer()} | {etscmdputmany, list({string(), string()}), pid(), integer(), integer()} | {etscmdsize, pid(), integer(), integer()} | {etscmdkeys, pid(), integer(), integer()} | {etscmdstop}.

% module acr_ets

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
% -spec ets_fresh_ref() -> integer().
ets_fresh_ref() ->
    R = acr_ref:acr_make_ref(),
    case (R =:= nil orelse R =:= []) of
        true -> sys_time_ns();
        false -> R
    end.

%% Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed.
% local
% !unique: M: (!map i64 i64)
% -spec ets_seed_map(integer(), #{integer() => integer()}) -> #{integer() => integer()}.
ets_seed_map(I, M) ->
    case (I >= 32) of
        true -> M;
        false -> ets_seed_map(al_wrap((I + 1)), al_put(M, I, I))
    end.

%% Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
% local
% !caps: (!io !actors)
% -spec ets_fresh_seed() -> integer().
ets_fresh_seed() ->
    Perm = al_map_fold(fun(Acc, K, _V) -> (al_wrap((al_wrap((Acc * 1105712113983612345)) + al_wrap((K + 31)))) band 1152921504606846975) end, 17, ets_seed_map(0, #{})),
    D = sha256((bytes_u64(Perm) ++ bytes_u64(sys_time_ns()) ++ bytes_u64(ets_fresh_ref()))),
    S = ((bytes_u56_at(D, 0) bor al_wrap(((al_at(D, 7) band 15) bsl 56))) band 1152921504606846975),
    case (S =:= 0) of
        true -> 712545724962285505;
        false -> S
    end.

make_etstable(Shards, NShards, ShardVec, Seed) -> #etstable{shards = Shards, n_shards = NShards, shard_vec = ShardVec, seed = Seed}.
etstable_p(X) -> is_record(X, etstable).
etstable_shards(#etstable{shards = Val}) -> Val.
etstable_with_shards(Rec, Val) -> Rec#etstable{shards = Val}.
etstable_n_shards(#etstable{n_shards = Val}) -> Val.
etstable_with_n_shards(Rec, Val) -> Rec#etstable{n_shards = Val}.
etstable_shard_vec(#etstable{shard_vec = Val}) -> Val.
etstable_with_shard_vec(Rec, Val) -> Rec#etstable{shard_vec = Val}.
etstable_seed(#etstable{seed = Val}) -> Val.
etstable_with_seed(Rec, Val) -> Rec#etstable{seed = Val}.

%% Milliseconds a request may wait in a shard queue before it is dropped unapplied.
% local
% -spec ets_timeout_ms() -> integer().
ets_timeout_ms() ->
    10000.

%% Absolute deadline for a new request in nanoseconds.
% local
% !caps: !io
% -spec ets_deadline() -> integer().
ets_deadline() ->
    al_wrap((sys_time_ns() + al_wrap((ets_timeout_ms() * 1000000)))).

%% Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
% local
% -spec ets_wait_ms() -> integer().
ets_wait_ms() ->
    al_wrap((ets_timeout_ms() + 2000)).

%% Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
% local
% !caps: !io
% -spec ets_batch_wait(integer()) -> integer().
ets_batch_wait(Deadline) ->
    Left = al_wrap((al_wrap((Deadline + 2000000000)) - sys_time_ns())),
    case (Left =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap(al_div(Left, 1000000)) + 1))
    end.

%% True when a request deadline has passed (no cached clock).
% local
% !caps: !io
% -spec ets_expired_p(integer()) -> boolean().
ets_expired_p(Deadline) ->
    ((Deadline > 0) andalso (sys_time_ns() > Deadline)).

%% Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
% local
% !caps: !io
% -spec ets_expired_with_p(integer(), integer()) -> boolean().
ets_expired_with_p(Deadline, NowNs) ->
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
% -spec ets_calc_exp(integer(), integer()) -> integer().
ets_calc_exp(NowMs, TtlMs) ->
    Mx = acr_ets_core:ets_fx_max(),
    case (TtlMs > al_wrap((Mx - NowMs))) of
        true -> Mx;
        false -> al_wrap((NowMs + TtlMs))
    end.

%% Compute the shard-seeded 31-bit non-zero hash tag for key.
% local
% &borrow: Meta: &i64-vec
% -spec str_hash(list(integer()), string()) -> integer().
str_hash(Meta, Key) ->
    acr_ets_core:hash_str31(acr_ets_core:hash_str60_seeded(Key, acr_ets_core:strt_seed(Meta))).

%% Validate at runtime that xs is a proper list of strings (guards decoded parse-lisp input).
% local
% -spec ets_valid_keys_p(list(string())) -> boolean().
ets_valid_keys_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not is_list(al_car(Xs))) of
                true -> nil;
                false -> Tl = al_cdr(Xs),
                case (Tl =:= nil orelse Tl =:= []) of
                    true -> true;
                    false -> case (is_list(Tl) andalso Tl =/= []) of
                        true -> ets_valid_keys_p(Tl);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Validate at runtime that xs is a proper list of (str . str) pairs (guards decoded parse-lisp input).
% local
% -spec ets_valid_entries_p(list({string(), string()})) -> boolean().
ets_valid_entries_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> E = al_car(Xs),
            case (not ((is_list(E) andalso E =/= []) andalso is_list(al_car(E)) andalso is_list(al_cdr(E)))) of
                true -> nil;
                false ->
                    Tl = al_cdr(Xs),
                    case (Tl =:= nil orelse Tl =:= []) of
                        true -> true;
                        false -> case (is_list(Tl) andalso Tl =/= []) of
                            true -> ets_valid_entries_p(Tl);
                            false -> nil
                        end
                    end
            end
        end
    end.

%% Shrink meta and/or slab in fast mode after deletion if occupancy fell below hysteresis thresholds.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_shrink_core(list(integer()), list(integer()), list(string()), list(integer())) -> atom().
str_fast_shrink_core(Meta, Slab, Bigs, Bfree) ->
    M1 = case al_truthy(acr_ets_core:strt_should_shrink_meta_p(Meta)) of
        true -> acr_ets_core:strt_meta_resize_copy(Meta, acr_ets_core:strt_shrink_meta_target(Meta));
        false -> Meta
    end,
    case al_truthy(acr_ets_core:strt_should_shrink_slab_p(M1, Slab)) of
        true ->
            Ns = acr_ets_core:strt_shrink_slab(M1, Slab),
            M2 = acr_ets_core:strt_compact_meta(M1, Slab),
            ets_shard_loop_fast(M2, Ns, Bigs, Bfree);
        false -> ets_shard_loop_fast(M1, Slab, Bigs, Bfree)
    end.

%% Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in fast mode.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_maybe_shrink(list(integer()), list(integer()), list(string()), list(integer())) -> atom().
str_fast_maybe_shrink(Meta, Slab, Bigs, Bfree) ->
    case al_truthy(acr_ets_core:strt_should_reset_bigs_p(Meta, Bigs)) of
        true ->
            str_fast_shrink_core(
                acr_ets_core:strt_meta_reset_bigs(Meta),
                Slab,
                al_vec(lists:duplicate(0, "")),
                al_vec(lists:duplicate(0, 0))
            );
        false -> str_fast_shrink_core(Meta, Slab, Bigs, Bfree)
    end.

%% Append inline (<1 KiB) string entry into slab (compact at 1.25x or grow at 1.5x if full), then loop.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_write_inline(list(integer()), list(integer()), list(string()), list(integer()), integer(), string(), string(), integer(), integer(), boolean()) -> atom().
str_fast_write_inline(Meta, Slab, Bigs, Bfree, S, Key, Val, H31, OldBytes, IsNew) ->
    Kl = al_len(Key),
    Vl = al_len(Val),
    Need = acr_ets_core:strt_entry_need(Kl, Vl),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_entry(Slab, U, Key, Val),
        M1 = acr_ets_core:strt_meta_write_slot(Meta, S, H31, Kl, Vl, U, Need, OldBytes, IsNew),
        str_fast_maybe_shrink(M1, S1, Bigs, Bfree);
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_entry(Ns0, U_1, Key, Val),
            M1_1 = acr_ets_core:strt_meta_write_slot(M0, S, H31, Kl, Vl, U_1, Need, OldBytes, IsNew),
            str_fast_maybe_shrink(M1_1, S1_1, Bigs, Bfree);
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_entry(Ns0_1, U_2, Key, Val),
            M1_2 = acr_ets_core:strt_meta_write_slot(Meta, S, H31, Kl, Vl, U_2, Need, OldBytes, IsNew),
            str_fast_maybe_shrink(M1_2, S1_2, Bigs, Bfree)
        end
    end.

%% Append side-arena (>=1 KiB) entry [key][u32 vid] into slab after vid was placed in bigs, then loop.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_write_side_slab(list(integer()), list(integer()), list(string()), list(integer()), integer(), string(), integer(), integer(), integer(), boolean()) -> atom().
str_fast_write_side_slab(Meta, Slab, Bigs, Bfree, S, Key, Vid, H31, OldBytes, IsNew) ->
    Kl = al_len(Key),
    Need = acr_ets_core:strt_entry_need(Kl, acr_ets_core:strt_side_thresh()),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_side_entry(Slab, U, Key, Vid),
        M1 = acr_ets_core:strt_meta_write_side_slot(Meta, S, H31, Kl, U, Need, OldBytes, IsNew),
        ets_shard_loop_fast(M1, S1, Bigs, Bfree);
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_side_entry(Ns0, U_1, Key, Vid),
            M1_1 = acr_ets_core:strt_meta_write_side_slot(M0, S, H31, Kl, U_1, Need, OldBytes, IsNew),
            ets_shard_loop_fast(M1_1, S1_1, Bigs, Bfree);
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_side_entry(Ns0_1, U_2, Key, Vid),
            M1_2 = acr_ets_core:strt_meta_write_side_slot(Meta, S, H31, Kl, U_2, Need, OldBytes, IsNew),
            ets_shard_loop_fast(M1_2, S1_2, Bigs, Bfree)
        end
    end.

%% Allocate a side-arena slot in bigs (reusing bfree or growing 1.5x) and write [key][u32 vid] in slab.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_write_side(list(integer()), list(integer()), list(string()), list(integer()), integer(), string(), string(), integer(), integer(), boolean()) -> atom().
str_fast_write_side(Meta, Slab, Bigs, Bfree, S, Key, Val, H31, OldBytes, IsNew) ->
    Bfl = acr_ets_core:strt_bfree_len(Meta),
    case (Bfl > 0) of
        true ->
            Vid = al_at(Bfree, al_wrap((Bfl - 1))),
            B1 = vec_set(Bigs, Vid, Val),
            M0 = acr_ets_core:strt_meta_alloc_big(Meta, true),
            str_fast_write_side_slab(M0, Slab, B1, Bfree, S, Key, Vid, H31, OldBytes, IsNew);
        false ->
            Vid_1 = acr_ets_core:strt_big_len(Meta),
            Bcap = al_len(Bigs),
            case (Vid_1 < Bcap) of
                true ->
                    B1_1 = vec_set(Bigs, Vid_1, Val),
                    M0_1 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                    str_fast_write_side_slab(M0_1, Slab, B1_1, Bfree, S, Key, Vid_1, H31, OldBytes, IsNew);
                false ->
                    Nb = acr_ets_core:strt_grow_bigs(Bigs),
                    Ncap = al_len(Nb),
                    Nbf = acr_ets_core:strt_grow_bfree(Bfree, 0, Ncap),
                    B1_2 = vec_set(Nb, Vid_1, Val),
                    M0_2 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                    str_fast_write_side_slab(M0_2, Slab, B1_2, Nbf, S, Key, Vid_1, H31, OldBytes, IsNew)
            end
    end.

%% Execute non-TTL string put: zero-copy side arena for >=1 KiB, compact slab for <1 KiB, atomic cap check.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_put(list(integer()), list(integer()), list(string()), list(integer()), string(), string(), pid(), integer()) -> atom().
str_fast_put(Meta, Slab, Bigs, Bfree, Key, Val, From, Ref) ->
    H31 = str_hash(Meta, Key),
    R = acr_ets_core:strt_find_slot(Meta, Slab, Key, H31),
    Kl = al_len(Key),
    Vl = al_len(Val),
    IsBig = (Vl >= acr_ets_core:strt_side_thresh()),
    OldVid = case (R >= 0) of
        true -> acr_ets_core:strt_slot_side_vid(Meta, Slab, R);
        false -> -1
    end,
    case ((OldVid >= 0) andalso al_truthy(IsBig)) of
        true -> (From ! {etsreplyok, Ref}),
        ets_shard_loop_fast(Meta, Slab, vec_set(Bigs, OldVid, Val), Bfree);
        false -> case ((R >= 0) andalso al_truthy(acr_ets_core:strt_slot_inplace_ok_p(Meta, R, Vl))) of
            true -> (From ! {etsreplyok, Ref}),
            S1 = acr_ets_core:strt_write_slab_val_inplace(Meta, Slab, R, Val),
            M1 = acr_ets_core:strt_meta_update_inplace(Meta, R, H31, Vl),
            ets_shard_loop_fast(M1, S1, Bigs, Bfree);
            false -> case (((R < 0) andalso
                    al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) andalso
                    (not al_truthy(acr_ets_core:strt_can_grow_meta_p(Meta)))) orelse
                (al_truthy(IsBig) andalso (not al_truthy(acr_ets_core:strt_can_alloc_big_p(Meta)))) orelse
                (not al_truthy(acr_ets_core:strt_can_fit_slab_p(Meta, Slab, acr_ets_core:strt_entry_need(Kl, Vl))))) of
                true -> (From ! {etsreplyerr, Ref, capacity}),
                ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                false -> case (OldVid >= 0) of
                    true -> (From ! {etsreplyok, Ref}),
                    Ob = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                    Bfl = acr_ets_core:strt_bfree_len(Meta),
                    B1 = vec_set(Bigs, OldVid, ""),
                    Bf1 = i32_vec_set(Bfree, Bfl, OldVid),
                    M0 = acr_ets_core:strt_meta_free_big(Meta),
                    str_fast_write_inline(M0, Slab, B1, Bf1, R, Key, Val, H31, Ob, nil);
                    false -> case (R >= 0) of
                        true -> (From ! {etsreplyok, Ref}),
                        Ob_1 = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                        case al_truthy(IsBig) of
                            true -> str_fast_write_side(Meta, Slab, Bigs, Bfree, R, Key, Val, H31, Ob_1, nil);
                            false -> str_fast_write_inline(Meta, Slab, Bigs, Bfree, R, Key, Val, H31, Ob_1, nil)
                        end;
                        false -> case al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) of
                            true -> (From ! {etsreplyok, Ref}),
                            M1_1 = acr_ets_core:strt_meta_grow_copy(Meta),
                            S2 = al_wrap((-1 - acr_ets_core:strt_find_slot(M1_1, Slab, Key, H31))),
                            case al_truthy(IsBig) of
                                true -> str_fast_write_side(M1_1, Slab, Bigs, Bfree, S2, Key, Val, H31, 0, true);
                                false -> str_fast_write_inline(M1_1, Slab, Bigs, Bfree, S2, Key, Val, H31, 0, true)
                            end;
                            false -> (From ! {etsreplyok, Ref}),
                            S2_1 = al_wrap((-1 - R)),
                            case al_truthy(IsBig) of
                                true -> str_fast_write_side(Meta, Slab, Bigs, Bfree, S2_1, Key, Val, H31, 0, true);
                                false -> str_fast_write_inline(Meta, Slab, Bigs, Bfree, S2_1, Key, Val, H31, 0, true)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Execute non-TTL string counter update atomically with capacity pre-check and loop.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_counter(list(integer()), list(integer()), list(string()), list(integer()), string(), integer(), pid(), integer()) -> atom().
str_fast_counter(Meta, Slab, Bigs, Bfree, Key, Delta, From, Ref) ->
    H31 = str_hash(Meta, Key),
    R = acr_ets_core:strt_find_slot(Meta, Slab, Key, H31),
    CurText = case (R >= 0) of
        true -> acr_ets_core:strt_slot_val_at(Meta, Slab, Bigs, R);
        false -> nil
    end,
    Res = acr_ets_core:ets_counter_add(CurText, Delta),
    case is_atom(Res) of
        true ->
            (From ! {etsreplyerr, Ref, Res}),
            ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        false ->
            Nv = Res,
            Ns = al_str(Nv),
            Kl = al_len(Key),
            Vl = al_len(Ns),
            OldVid = case (R >= 0) of
                true -> acr_ets_core:strt_slot_side_vid(Meta, Slab, R);
                false -> -1
            end,
            case ((R >= 0) andalso al_truthy(acr_ets_core:strt_slot_inplace_ok_p(Meta, R, Vl))) of
                true -> (From ! {etsreplyint, Ref, Nv}),
                S1 = acr_ets_core:strt_write_slab_val_inplace(Meta, Slab, R, Ns),
                M1 = acr_ets_core:strt_meta_update_inplace(Meta, R, H31, Vl),
                ets_shard_loop_fast(M1, S1, Bigs, Bfree);
                false -> case (((R < 0) andalso
                        al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) andalso
                        (not al_truthy(acr_ets_core:strt_can_grow_meta_p(Meta)))) orelse
                    (not al_truthy(acr_ets_core:strt_can_fit_slab_p(Meta, Slab, acr_ets_core:strt_entry_need(Kl, Vl))))) of
                    true -> (From ! {etsreplyerr, Ref, capacity}),
                    ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                    false -> case (OldVid >= 0) of
                        true -> (From ! {etsreplyint, Ref, Nv}),
                        Ob = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                        Bfl = acr_ets_core:strt_bfree_len(Meta),
                        B1 = vec_set(Bigs, OldVid, ""),
                        Bf1 = i32_vec_set(Bfree, Bfl, OldVid),
                        M0 = acr_ets_core:strt_meta_free_big(Meta),
                        str_fast_write_inline(M0, Slab, B1, Bf1, R, Key, Ns, H31, Ob, nil);
                        false -> case (R >= 0) of
                            true -> (From ! {etsreplyint, Ref, Nv}),
                            Ob_1 = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                            str_fast_write_inline(Meta, Slab, Bigs, Bfree, R, Key, Ns, H31, Ob_1, nil);
                            false -> case al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) of
                                true -> (From ! {etsreplyint, Ref, Nv}),
                                M1_1 = acr_ets_core:strt_meta_grow_copy(Meta),
                                S2 = al_wrap((-1 - acr_ets_core:strt_find_slot(M1_1, Slab, Key, H31))),
                                str_fast_write_inline(M1_1, Slab, Bigs, Bfree, S2, Key, Ns, H31, 0, true);
                                false -> (From ! {etsreplyint, Ref, Nv}),
                                str_fast_write_inline(Meta, Slab, Bigs, Bfree, al_wrap((-1 - R)), Key, Ns, H31, 0, true)
                            end
                        end
                    end
                end
            end
    end.

%% Delete string key in fast mode, releasing any side large value and auto-shrinking sparse arenas.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_del(list(integer()), list(integer()), list(string()), list(integer()), string(), pid(), integer()) -> atom().
str_fast_del(Meta, Slab, Bigs, Bfree, Key, From, Ref) ->
    Hole = acr_ets_core:strt_find_slot(Meta, Slab, Key, str_hash(Meta, Key)),
    (From ! {etsreplyok, Ref}),
    case (Hole < 0) of
        true -> ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        false ->
            Vid = acr_ets_core:strt_slot_side_vid(Meta, Slab, Hole),
            case (Vid >= 0) of
                true ->
                    Bfl = acr_ets_core:strt_bfree_len(Meta),
                    B1 = vec_set(Bigs, Vid, ""),
                    Bf1 = i32_vec_set(Bfree, Bfl, Vid),
                    M0 = acr_ets_core:strt_meta_free_big(Meta),
                    M1 = acr_ets_core:strt_del_slot(M0, Slab, Hole),
                    str_fast_maybe_shrink(M1, Slab, B1, Bf1);
                false -> str_fast_maybe_shrink(acr_ets_core:strt_del_slot(Meta, Slab, Hole), Slab, Bigs, Bfree)
            end
    end.

%% Write one side-val batch item in fast mode into slab and continue batch.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_pm_side_slab(list(integer()), list(integer()), list(string()), list(integer()), integer(), string(), integer(), integer(), integer(), boolean(), list({string(), string()}), pid(), integer()) -> atom().
str_fast_pm_side_slab(Meta, Slab, Bigs, Bfree, Slot, Key, Vid, H31, Ob, IsNew, Rest, From, Ref) ->
    Kl = al_len(Key),
    Need = acr_ets_core:strt_entry_need(Kl, acr_ets_core:strt_side_thresh()),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_side_entry(Slab, U, Key, Vid),
        M1 = acr_ets_core:strt_meta_write_side_slot(Meta, Slot, H31, Kl, U, Need, Ob, IsNew),
        str_fast_put_many(M1, S1, Bigs, Bfree, Rest, From, Ref);
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_side_entry(Ns0, U_1, Key, Vid),
            M1_1 = acr_ets_core:strt_meta_write_side_slot(M0, Slot, H31, Kl, U_1, Need, Ob, IsNew),
            str_fast_put_many(M1_1, S1_1, Bigs, Bfree, Rest, From, Ref);
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_side_entry(Ns0_1, U_2, Key, Vid),
            M1_2 = acr_ets_core:strt_meta_write_side_slot(Meta, Slot, H31, Kl, U_2, Need, Ob, IsNew),
            str_fast_put_many(M1_2, S1_2, Bigs, Bfree, Rest, From, Ref)
        end
    end.

%% Write one inline batch item in fast mode into slab and continue batch.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_pm_inline(list(integer()), list(integer()), list(string()), list(integer()), integer(), string(), string(), integer(), integer(), boolean(), list({string(), string()}), pid(), integer()) -> atom().
str_fast_pm_inline(Meta, Slab, Bigs, Bfree, Slot, Key, Val, H31, Ob, IsNew, Rest, From, Ref) ->
    Kl = al_len(Key),
    Vl = al_len(Val),
    Need = acr_ets_core:strt_entry_need(Kl, Vl),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_entry(Slab, U, Key, Val),
        M1 = acr_ets_core:strt_meta_write_slot(Meta, Slot, H31, Kl, Vl, U, Need, Ob, IsNew),
        str_fast_put_many(M1, S1, Bigs, Bfree, Rest, From, Ref);
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_entry(Ns0, U_1, Key, Val),
            M1_1 = acr_ets_core:strt_meta_write_slot(M0, Slot, H31, Kl, Vl, U_1, Need, Ob, IsNew),
            str_fast_put_many(M1_1, S1_1, Bigs, Bfree, Rest, From, Ref);
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_entry(Ns0_1, U_2, Key, Val),
            M1_2 = acr_ets_core:strt_meta_write_slot(Meta, Slot, H31, Kl, Vl, U_2, Need, Ob, IsNew),
            str_fast_put_many(M1_2, S1_2, Bigs, Bfree, Rest, From, Ref)
        end
    end.

%% Apply one validated ordered batch of string writes in non-TTL fast mode, then reply Ok.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec str_fast_put_many(list(integer()), list(integer()), list(string()), list(integer()), list({string(), string()}), pid(), integer()) -> atom().
str_fast_put_many(Meta, Slab, Bigs, Bfree, Entries, From, Ref) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true ->
            (From ! {etsreplyok, Ref}),
            str_fast_maybe_shrink(Meta, Slab, Bigs, Bfree);
        false ->
            Entry = al_car(Entries),
            Rest = al_cdr(Entries),
            Key = al_car(Entry),
            Val = al_cdr(Entry),
            Kl = al_len(Key),
            Vl = al_len(Val),
            IsBig = (Vl >= acr_ets_core:strt_side_thresh()),
            H31 = str_hash(Meta, Key),
            R = acr_ets_core:strt_find_slot(Meta, Slab, Key, H31),
            OldVid = case (R >= 0) of
                true -> acr_ets_core:strt_slot_side_vid(Meta, Slab, R);
                false -> -1
            end,
            case ((OldVid >= 0) andalso al_truthy(IsBig)) of
                true -> str_fast_put_many(Meta, Slab, vec_set(Bigs, OldVid, Val), Bfree, Rest, From, Ref);
                false -> case ((R >= 0) andalso al_truthy(acr_ets_core:strt_slot_inplace_ok_p(Meta, R, Vl))) of
                    true -> S1 = acr_ets_core:strt_write_slab_val_inplace(Meta, Slab, R, Val),
                    M1 = acr_ets_core:strt_meta_update_inplace(Meta, R, H31, Vl),
                    str_fast_put_many(M1, S1, Bigs, Bfree, Rest, From, Ref);
                    false -> case ((R < 0) andalso al_truthy(acr_ets_core:strt_needs_grow_p(Meta))) of
                        true -> case (not al_truthy(acr_ets_core:strt_can_grow_meta_p(Meta))) of
                            true ->
                                (From ! {etsreplyerr, Ref, capacity}),
                                ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                            false -> str_fast_put_many(acr_ets_core:strt_meta_grow_copy(Meta), Slab, Bigs, Bfree, Entries, From, Ref)
                        end;
                        false -> case ((al_truthy(IsBig) andalso (not al_truthy(acr_ets_core:strt_can_alloc_big_p(Meta)))) orelse
                            (not al_truthy(acr_ets_core:strt_can_fit_slab_p(Meta, Slab, acr_ets_core:strt_entry_need(Kl, Vl))))) of
                            true -> (From ! {etsreplyerr, Ref, capacity}),
                            ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                            false -> case (OldVid >= 0) of
                                true -> Ob = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                                Bfl = acr_ets_core:strt_bfree_len(Meta),
                                B1 = vec_set(Bigs, OldVid, ""),
                                Bf1 = i32_vec_set(Bfree, Bfl, OldVid),
                                M0 = acr_ets_core:strt_meta_free_big(Meta),
                                str_fast_pm_inline(M0, Slab, B1, Bf1, R, Key, Val, H31, Ob, nil, Rest, From, Ref);
                                false -> case al_truthy(IsBig) of
                                    true -> IsNew = (R < 0),
                                    Slot = case al_truthy(IsNew) of
                                        true -> al_wrap((-1 - R));
                                        false -> R
                                    end,
                                    Ob_1 = case al_truthy(IsNew) of
                                        true -> 0;
                                        false -> acr_ets_core:strt_slot_entry_bytes(Meta, Slab, Slot)
                                    end,
                                    Bfl_1 = acr_ets_core:strt_bfree_len(Meta),
                                    case (Bfl_1 > 0) of
                                        true ->
                                            Vid = al_at(Bfree, al_wrap((Bfl_1 - 1))),
                                            B1_1 = vec_set(Bigs, Vid, Val),
                                            M0_1 = acr_ets_core:strt_meta_alloc_big(Meta, true),
                                            str_fast_pm_side_slab(M0_1, Slab, B1_1, Bfree, Slot, Key, Vid, H31, Ob_1, IsNew, Rest, From, Ref);
                                        false ->
                                            Vid_1 = acr_ets_core:strt_big_len(Meta),
                                            Bcap = al_len(Bigs),
                                            case (Vid_1 < Bcap) of
                                                true ->
                                                    B1_2 = vec_set(Bigs, Vid_1, Val),
                                                    M0_2 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                                                    str_fast_pm_side_slab(M0_2, Slab, B1_2, Bfree, Slot, Key, Vid_1, H31, Ob_1, IsNew, Rest, From, Ref);
                                                false ->
                                                    Nb = acr_ets_core:strt_grow_bigs(Bigs),
                                                    Ncap = al_len(Nb),
                                                    Nbf = acr_ets_core:strt_grow_bfree(Bfree, 0, Ncap),
                                                    B1_3 = vec_set(Nb, Vid_1, Val),
                                                    M0_3 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                                                    str_fast_pm_side_slab(M0_3, Slab, B1_3, Nbf, Slot, Key, Vid_1, H31, Ob_1, IsNew, Rest, From, Ref)
                                            end
                                    end;
                                    false -> IsNew_1 = (R < 0),
                                    Slot_1 = case al_truthy(IsNew_1) of
                                        true -> al_wrap((-1 - R));
                                        false -> R
                                    end,
                                    Ob_2 = case al_truthy(IsNew_1) of
                                        true -> 0;
                                        false -> acr_ets_core:strt_slot_entry_bytes(Meta, Slab, Slot_1)
                                    end,
                                    str_fast_pm_inline(Meta, Slab, Bigs, Bfree, Slot_1, Key, Val, H31, Ob_2, IsNew_1, Rest, From, Ref)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Zero-TTL-overhead string shard TCO loop; promotes seamlessly to TTL mode on first EtsCmdPutTtl.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec
% -spec ets_shard_loop_fast(list(integer()), list(integer()), list(string()), list(integer())) -> atom().
ets_shard_loop_fast(Meta, Slab, Bigs, Bfree) ->
    receive
        {etscmdget, Key, From, Ref, Dl} -> case al_truthy(ets_expired_p(Dl)) of
            true -> nil;
            false -> case (not is_list(Key)) of
                true -> (From ! {etsreplyerr, Ref, badarg});
                false -> (From ! {etsreplyval, Ref, acr_ets_core:strt_get(Meta, Slab, Bigs, Key, str_hash(Meta, Key))})
            end
        end,
        ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        {etscmdput, Key_1, Val, From_1, Ref_1, Dl_1} -> case al_truthy(ets_expired_p(Dl_1)) of
            true -> ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
            false -> case (not (is_list(Key_1) andalso is_list(Val))) of
                true -> (From_1 ! {etsreplyerr, Ref_1, badarg}),
                ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                false -> str_fast_put(Meta, Slab, Bigs, Bfree, Key_1, Val, From_1, Ref_1)
            end
        end;
        {etscmdhas, Key_2, From_2, Ref_2, Dl_2} -> case al_truthy(ets_expired_p(Dl_2)) of
            true -> nil;
            false -> case (not is_list(Key_2)) of
                true -> (From_2 ! {etsreplyerr, Ref_2, badarg});
                false -> (From_2 ! {etsreplybool, Ref_2, acr_ets_core:strt_has(Meta, Slab, Key_2, str_hash(Meta, Key_2))})
            end
        end,
        ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        {etscmddel, Key_3, From_3, Ref_3, Dl_3} -> case al_truthy(ets_expired_p(Dl_3)) of
            true -> ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
            false -> case (not is_list(Key_3)) of
                true -> (From_3 ! {etsreplyerr, Ref_3, badarg}),
                ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                false -> str_fast_del(Meta, Slab, Bigs, Bfree, Key_3, From_3, Ref_3)
            end
        end;
        {etscmdputmany, Entries, From_4, Ref_4, Dl_4} -> case al_truthy(ets_expired_p(Dl_4)) of
            true -> ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
            false -> case (not al_truthy(ets_valid_entries_p(Entries))) of
                true -> (From_4 ! {etsreplyerr, Ref_4, badarg}),
                ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                false -> str_fast_put_many(Meta, Slab, Bigs, Bfree, Entries, From_4, Ref_4)
            end
        end;
        {etscmdgetmany, Keys, From_5, Ref_5, Dl_5} -> case al_truthy(ets_expired_p(Dl_5)) of
            true -> nil;
            false -> case (not al_truthy(ets_valid_keys_p(Keys))) of
                true -> (From_5 ! {etsreplyerr, Ref_5, badarg});
                false -> (From_5 ! {etsreplymany, Ref_5, acr_ets_core:strt_read_many(Meta, Slab, Bigs, Keys, nil)})
            end
        end,
        ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        {etscmdupdatecounter, Key_4, Delta, From_6, Ref_6, Dl_6} -> case al_truthy(ets_expired_p(Dl_6)) of
            true -> ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
            false -> case (not is_list(Key_4)) of
                true -> (From_6 ! {etsreplyerr, Ref_6, badarg}),
                ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                false -> str_fast_counter(Meta, Slab, Bigs, Bfree, Key_4, Delta, From_6, Ref_6)
            end
        end;
        {etscmdsize, From_7, Ref_7, Dl_7} -> case al_truthy(ets_expired_p(Dl_7)) of
            true -> nil;
            false -> (From_7 ! {etsreplyint, Ref_7, acr_ets_core:strt_size(Meta)})
        end,
        ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        {etscmdkeys, From_8, Ref_8, Dl_8} -> case al_truthy(ets_expired_p(Dl_8)) of
            true -> nil;
            false -> (From_8 ! {etsreplykeys, Ref_8, acr_ets_core:strt_keys(Meta, Slab)})
        end,
        ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        {etscmdttl, Key_5, From_9, Ref_9, Dl_9} -> case al_truthy(ets_expired_p(Dl_9)) of
            true -> nil;
            false -> case (not is_list(Key_5)) of
                true -> (From_9 ! {etsreplyerr, Ref_9, badarg});
                false -> Hit = acr_ets_core:strt_has(Meta, Slab, Key_5, str_hash(Meta, Key_5)),
                (From_9 ! {etsreplyint, Ref_9, case al_truthy(Hit) of
    true -> -1;
    false -> -2
end})
            end
        end,
        ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        {etscmdexpirenow, From_10, Ref_10, Dl_10} -> case al_truthy(ets_expired_p(Dl_10)) of
            true -> nil;
            false -> (From_10 ! {etsreplyint, Ref_10, 0})
        end,
        ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
        {etscmdputttl, Key_6, Val_1, TtlMs, From_11, Ref_11, Dl_11} -> case al_truthy(ets_expired_p(Dl_11)) of
            true -> ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
            false -> case (not (is_list(Key_6) andalso is_list(Val_1))) of
                true -> (From_11 ! {etsreplyerr, Ref_11, badarg}),
                ets_shard_loop_fast(Meta, Slab, Bigs, Bfree);
                false -> case (TtlMs =< 0) of
                    true -> str_fast_del(Meta, Slab, Bigs, Bfree, Key_6, From_11, Ref_11);
                    false -> Nms = al_wrap(al_div(sys_time_ns(), 1000000)),
                    Cap = acr_ets_core:strt_cap(Meta),
                    str_ttl_put(
                        Meta,
                        Slab,
                        Bigs,
                        Bfree,
                        al_vec(lists:duplicate(Cap, -1)),
                        acr_ets_wheel:wheel_new(Nms, 16),
                        Key_6,
                        Val_1,
                        true,
                        ets_calc_exp(Nms, TtlMs),
                        From_11,
                        Ref_11
                    )
                end
            end
        end;
        {etscmdstop} -> stopped;
        _ -> ets_shard_loop_fast(Meta, Slab, Bigs, Bfree)
    end.

%% Shrink meta (remapping tn/w) and/or slab in TTL mode if occupancy fell below hysteresis thresholds.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_shrink_core(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer())) -> atom().
str_ttl_shrink_core(Meta, Slab, Bigs, Bfree, Tn, W) ->
    case al_truthy(acr_ets_core:strt_should_shrink_meta_p(Meta)) of
        true -> Ocap = acr_ets_core:strt_cap(Meta),
        Ncap = acr_ets_core:strt_shrink_meta_target(Meta),
        Nm = acr_ets_core:strt_meta_resize_copy(Meta, Ncap),
        Ntn = acr_ets_core:strt_remap_tnodes(Meta, Nm, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
        Nw = acr_ets_core:strt_remap_wheel(Meta, Nm, Tn, W, 0, Ocap),
        case al_truthy(acr_ets_core:strt_should_shrink_slab_p(Nm, Slab)) of
            true ->
                Ns = acr_ets_core:strt_shrink_slab(Nm, Slab),
                Nm2 = acr_ets_core:strt_compact_meta(Nm, Slab),
                ets_shard_loop_ttl(Nm2, Ns, Bigs, Bfree, Ntn, Nw);
            false -> ets_shard_loop_ttl(Nm, Slab, Bigs, Bfree, Ntn, Nw)
        end;
        false -> case al_truthy(acr_ets_core:strt_should_shrink_slab_p(Meta, Slab)) of
            true -> Ns_1 = acr_ets_core:strt_shrink_slab(Meta, Slab),
            M2 = acr_ets_core:strt_compact_meta(Meta, Slab),
            ets_shard_loop_ttl(M2, Ns_1, Bigs, Bfree, Tn, W);
            false -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W)
        end
    end.

%% Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in TTL mode.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_maybe_shrink(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer())) -> atom().
str_ttl_maybe_shrink(Meta, Slab, Bigs, Bfree, Tn, W) ->
    case al_truthy(acr_ets_core:strt_should_reset_bigs_p(Meta, Bigs)) of
        true ->
            str_ttl_shrink_core(
                acr_ets_core:strt_meta_reset_bigs(Meta),
                Slab,
                al_vec(lists:duplicate(0, "")),
                al_vec(lists:duplicate(0, 0)),
                Tn,
                W
            );
        false -> str_ttl_shrink_core(Meta, Slab, Bigs, Bfree, Tn, W)
    end.

%% After draining expired TTL entries, shrink sparse arenas before dispatching cmd.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_drain_done(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), etsshardcmd(), integer(), integer(), integer()) -> atom().
str_ttl_drain_done(Meta, Slab, Bigs, Bfree, Tn, W, Cmd, NowNs, NowMs, Evicted) ->
    Rst = acr_ets_core:strt_should_reset_bigs_p(Meta, Bigs),
    M0 = case al_truthy(Rst) of
        true -> acr_ets_core:strt_meta_reset_bigs(Meta);
        false -> Meta
    end,
    B0 = case al_truthy(Rst) of
        true -> al_vec(lists:duplicate(0, ""));
        false -> Bigs
    end,
    Bf0 = case al_truthy(Rst) of
        true -> al_vec(lists:duplicate(0, 0));
        false -> Bfree
    end,
    case al_truthy(acr_ets_core:strt_should_shrink_meta_p(M0)) of
        true -> Ocap = acr_ets_core:strt_cap(M0),
        Ncap = acr_ets_core:strt_shrink_meta_target(M0),
        Nm = acr_ets_core:strt_meta_resize_copy(M0, Ncap),
        Ntn = acr_ets_core:strt_remap_tnodes(M0, Nm, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
        Nw = acr_ets_core:strt_remap_wheel(M0, Nm, Tn, W, 0, Ocap),
        case al_truthy(acr_ets_core:strt_should_shrink_slab_p(Nm, Slab)) of
            true ->
                Ns = acr_ets_core:strt_shrink_slab(Nm, Slab),
                Nm2 = acr_ets_core:strt_compact_meta(Nm, Slab),
                str_ttl_dispatch(Nm2, Ns, B0, Bf0, Ntn, Nw, Cmd, NowNs, NowMs, Evicted);
            false -> str_ttl_dispatch(Nm, Slab, B0, Bf0, Ntn, Nw, Cmd, NowNs, NowMs, Evicted)
        end;
        false -> case al_truthy(acr_ets_core:strt_should_shrink_slab_p(M0, Slab)) of
            true -> Ns_1 = acr_ets_core:strt_shrink_slab(M0, Slab),
            M2 = acr_ets_core:strt_compact_meta(M0, Slab),
            str_ttl_dispatch(M2, Ns_1, B0, Bf0, Tn, W, Cmd, NowNs, NowMs, Evicted);
            false -> str_ttl_dispatch(M0, Slab, B0, Bf0, Tn, W, Cmd, NowNs, NowMs, Evicted)
        end
    end.

%% Drain all due entries from wheel W-EXP-HEAD via 3-pass backward-shift (freeing side bigs), then dispatch.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_drain(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), etsshardcmd(), integer(), integer(), integer()) -> atom().
str_ttl_drain(Meta, Slab, Bigs, Bfree, Tn, W, Cmd, NowNs, NowMs, Evicted) ->
    case (acr_ets_wheel:wheel_exp_head(W) < 0) of
        true -> str_ttl_drain_done(Meta, Slab, Bigs, Bfree, Tn, W, Cmd, NowNs, NowMs, Evicted);
        false ->
            W1 = acr_ets_wheel:wheel_pop_expired(W),
            Hole = acr_ets_wheel:wheel_ret0(W1),
            case ((Hole < 0) orelse (Hole >= acr_ets_core:strt_cap(Meta))) of
                true -> str_ttl_drain(Meta, Slab, Bigs, Bfree, Tn, W1, Cmd, NowNs, NowMs, Evicted);
                false ->
                    Vid = acr_ets_core:strt_slot_side_vid(Meta, Slab, Hole),
                    Tn0 = i32_vec_set(Tn, Hole, -1),
                    W2 = acr_ets_core:strt_shift_wheel(Meta, Tn0, W1, Hole),
                    Tn1 = acr_ets_core:strt_shift_tnodes(Meta, Tn0, Hole),
                    case (Vid >= 0) of
                        true ->
                            Bfl = acr_ets_core:strt_bfree_len(Meta),
                            B1 = vec_set(Bigs, Vid, ""),
                            Bf1 = i32_vec_set(Bfree, Bfl, Vid),
                            M0 = acr_ets_core:strt_meta_free_big(Meta),
                            M1 = acr_ets_core:strt_del_slot(M0, Slab, Hole),
                            str_ttl_drain(M1, Slab, B1, Bf1, Tn1, W2, Cmd, NowNs, NowMs, al_wrap((Evicted + 1)));
                        false ->
                            str_ttl_drain(
                                acr_ets_core:strt_del_slot(Meta, Slab, Hole),
                                Slab,
                                Bigs,
                                Bfree,
                                Tn1,
                                W2,
                                Cmd,
                                NowNs,
                                NowMs,
                                al_wrap((Evicted + 1))
                            )
                    end
            end
    end.

%% Schedule or cancel wheel node for slot s after a TTL-mode string write, then loop.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_finish_link(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), integer(), boolean(), integer()) -> atom().
str_ttl_finish_link(Meta, Slab, Bigs, Bfree, Tn, W, S, WithTtl, ExpMs) ->
    OldNid = al_at(Tn, S),
    case al_truthy(WithTtl) of
        true -> W1 = acr_ets_wheel:wheel_schedule(W, OldNid, S, ExpMs),
        Tn1 = i32_vec_set(Tn, S, acr_ets_wheel:wheel_ret0(W1)),
        str_ttl_maybe_shrink(Meta, Slab, Bigs, Bfree, Tn1, W1);
        false -> case (OldNid >= 0) of
            true -> W1_1 = acr_ets_wheel:wheel_cancel(W, OldNid),
            Tn1_1 = i32_vec_set(Tn, S, -1),
            str_ttl_maybe_shrink(Meta, Slab, Bigs, Bfree, Tn1_1, W1_1);
            false -> str_ttl_maybe_shrink(Meta, Slab, Bigs, Bfree, Tn, W)
        end
    end.

%% Append inline string entry in TTL mode and finish wheel scheduling (or preserve TTL for counters).
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_write_inline(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), integer(), string(), string(), integer(), integer(), boolean(), boolean(), integer(), boolean()) -> atom().
str_ttl_write_inline(Meta, Slab, Bigs, Bfree, Tn, W, S, Key, Val, H31, OldBytes, IsNew, WithTtl, ExpMs, PreserveTtl) ->
    Kl = al_len(Key),
    Vl = al_len(Val),
    Need = acr_ets_core:strt_entry_need(Kl, Vl),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_entry(Slab, U, Key, Val),
        M1 = acr_ets_core:strt_meta_write_slot(Meta, S, H31, Kl, Vl, U, Need, OldBytes, IsNew),
        case al_truthy(PreserveTtl) of
            true -> str_ttl_maybe_shrink(M1, S1, Bigs, Bfree, Tn, W);
            false -> str_ttl_finish_link(M1, S1, Bigs, Bfree, Tn, W, S, WithTtl, ExpMs)
        end;
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_entry(Ns0, U_1, Key, Val),
            M1_1 = acr_ets_core:strt_meta_write_slot(M0, S, H31, Kl, Vl, U_1, Need, OldBytes, IsNew),
            case al_truthy(PreserveTtl) of
                true -> str_ttl_maybe_shrink(M1_1, S1_1, Bigs, Bfree, Tn, W);
                false -> str_ttl_finish_link(M1_1, S1_1, Bigs, Bfree, Tn, W, S, WithTtl, ExpMs)
            end;
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_entry(Ns0_1, U_2, Key, Val),
            M1_2 = acr_ets_core:strt_meta_write_slot(Meta, S, H31, Kl, Vl, U_2, Need, OldBytes, IsNew),
            case al_truthy(PreserveTtl) of
                true -> str_ttl_maybe_shrink(M1_2, S1_2, Bigs, Bfree, Tn, W);
                false -> str_ttl_finish_link(M1_2, S1_2, Bigs, Bfree, Tn, W, S, WithTtl, ExpMs)
            end
        end
    end.

%% Append side-arena (>=1 KiB) entry [key][u32 vid] into slab in TTL mode, then finish wheel link.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_write_side_slab(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), integer(), string(), integer(), integer(), integer(), boolean(), boolean(), integer()) -> atom().
str_ttl_write_side_slab(Meta, Slab, Bigs, Bfree, Tn, W, S, Key, Vid, H31, OldBytes, IsNew, WithTtl, ExpMs) ->
    Kl = al_len(Key),
    Need = acr_ets_core:strt_entry_need(Kl, acr_ets_core:strt_side_thresh()),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_side_entry(Slab, U, Key, Vid),
        M1 = acr_ets_core:strt_meta_write_side_slot(Meta, S, H31, Kl, U, Need, OldBytes, IsNew),
        str_ttl_finish_link(M1, S1, Bigs, Bfree, Tn, W, S, WithTtl, ExpMs);
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_side_entry(Ns0, U_1, Key, Vid),
            M1_1 = acr_ets_core:strt_meta_write_side_slot(M0, S, H31, Kl, U_1, Need, OldBytes, IsNew),
            str_ttl_finish_link(M1_1, S1_1, Bigs, Bfree, Tn, W, S, WithTtl, ExpMs);
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_side_entry(Ns0_1, U_2, Key, Vid),
            M1_2 = acr_ets_core:strt_meta_write_side_slot(Meta, S, H31, Kl, U_2, Need, OldBytes, IsNew),
            str_ttl_finish_link(M1_2, S1_2, Bigs, Bfree, Tn, W, S, WithTtl, ExpMs)
        end
    end.

%% Allocate a side-arena slot in TTL mode and write [key][u32 vid] into slab.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_write_side(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), integer(), string(), string(), integer(), integer(), boolean(), boolean(), integer()) -> atom().
str_ttl_write_side(Meta, Slab, Bigs, Bfree, Tn, W, S, Key, Val, H31, OldBytes, IsNew, WithTtl, ExpMs) ->
    Bfl = acr_ets_core:strt_bfree_len(Meta),
    case (Bfl > 0) of
        true ->
            Vid = al_at(Bfree, al_wrap((Bfl - 1))),
            B1 = vec_set(Bigs, Vid, Val),
            M0 = acr_ets_core:strt_meta_alloc_big(Meta, true),
            str_ttl_write_side_slab(
                M0,
                Slab,
                B1,
                Bfree,
                Tn,
                W,
                S,
                Key,
                Vid,
                H31,
                OldBytes,
                IsNew,
                WithTtl,
                ExpMs
            );
        false ->
            Vid_1 = acr_ets_core:strt_big_len(Meta),
            Bcap = al_len(Bigs),
            case (Vid_1 < Bcap) of
                true ->
                    B1_1 = vec_set(Bigs, Vid_1, Val),
                    M0_1 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                    str_ttl_write_side_slab(
                        M0_1,
                        Slab,
                        B1_1,
                        Bfree,
                        Tn,
                        W,
                        S,
                        Key,
                        Vid_1,
                        H31,
                        OldBytes,
                        IsNew,
                        WithTtl,
                        ExpMs
                    );
                false ->
                    Nb = acr_ets_core:strt_grow_bigs(Bigs),
                    Ncap = al_len(Nb),
                    Nbf = acr_ets_core:strt_grow_bfree(Bfree, 0, Ncap),
                    B1_2 = vec_set(Nb, Vid_1, Val),
                    M0_2 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                    str_ttl_write_side_slab(
                        M0_2,
                        Slab,
                        B1_2,
                        Nbf,
                        Tn,
                        W,
                        S,
                        Key,
                        Vid_1,
                        H31,
                        OldBytes,
                        IsNew,
                        WithTtl,
                        ExpMs
                    )
            end
    end.

%% Put or put-ttl in TTL mode with atomic capacity pre-check, zero-copy side arena, and 2x growth/remap.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_put(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), string(), string(), boolean(), integer(), pid(), integer()) -> atom().
str_ttl_put(Meta, Slab, Bigs, Bfree, Tn, W, Key, Val, WithTtl, ExpMs, From, Ref) ->
    H31 = str_hash(Meta, Key),
    R = acr_ets_core:strt_find_slot(Meta, Slab, Key, H31),
    Kl = al_len(Key),
    Vl = al_len(Val),
    IsBig = (Vl >= acr_ets_core:strt_side_thresh()),
    OldVid = case (R >= 0) of
        true -> acr_ets_core:strt_slot_side_vid(Meta, Slab, R);
        false -> -1
    end,
    NeedsWn = case al_truthy(WithTtl) of true -> ((R < 0) orelse (al_at(Tn, R) < 0)); false -> nil end,
    Inpl = case (R >= 0) of true -> acr_ets_core:strt_slot_inplace_ok_p(Meta, R, Vl); false -> nil end,
    case (al_truthy(NeedsWn) andalso (not al_truthy(acr_ets_wheel:wheel_can_alloc_p(W)))) of
        true -> (From ! {etsreplyerr, Ref, capacity}),
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        false -> case ((OldVid >= 0) andalso al_truthy(IsBig)) of
            true -> (From ! {etsreplyok, Ref}),
            str_ttl_finish_link(Meta, Slab, vec_set(Bigs, OldVid, Val), Bfree, Tn, W, R, WithTtl, ExpMs);
            false -> case al_truthy(Inpl) of
                true -> (From ! {etsreplyok, Ref}),
                S1 = acr_ets_core:strt_write_slab_val_inplace(Meta, Slab, R, Val),
                M1 = acr_ets_core:strt_meta_update_inplace(Meta, R, H31, Vl),
                str_ttl_finish_link(M1, S1, Bigs, Bfree, Tn, W, R, WithTtl, ExpMs);
                false -> case (((R < 0) andalso
                        al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) andalso
                        (not al_truthy(acr_ets_core:strt_can_grow_meta_p(Meta)))) orelse
                    (al_truthy(IsBig) andalso (not al_truthy(acr_ets_core:strt_can_alloc_big_p(Meta)))) orelse
                    (not al_truthy(acr_ets_core:strt_can_fit_slab_p(Meta, Slab, acr_ets_core:strt_entry_need(Kl, Vl))))) of
                    true -> (From ! {etsreplyerr, Ref, capacity}),
                    ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                    false -> case (OldVid >= 0) of
                        true -> (From ! {etsreplyok, Ref}),
                        Ob = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                        Bfl = acr_ets_core:strt_bfree_len(Meta),
                        B1 = vec_set(Bigs, OldVid, ""),
                        Bf1 = i32_vec_set(Bfree, Bfl, OldVid),
                        M0 = acr_ets_core:strt_meta_free_big(Meta),
                        str_ttl_write_inline(M0, Slab, B1, Bf1, Tn, W, R, Key, Val, H31, Ob, nil, WithTtl, ExpMs, nil);
                        false -> case (R >= 0) of
                            true -> (From ! {etsreplyok, Ref}),
                            Ob_1 = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                            case al_truthy(IsBig) of
                                true -> str_ttl_write_side(Meta, Slab, Bigs, Bfree, Tn, W, R, Key, Val, H31, Ob_1, nil, WithTtl, ExpMs);
                                false ->
                                    str_ttl_write_inline(
                                        Meta,
                                        Slab,
                                        Bigs,
                                        Bfree,
                                        Tn,
                                        W,
                                        R,
                                        Key,
                                        Val,
                                        H31,
                                        Ob_1,
                                        nil,
                                        WithTtl,
                                        ExpMs,
                                        nil
                                    )
                            end;
                            false -> case al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) of
                                true -> (From ! {etsreplyok, Ref}),
                                Ocap = acr_ets_core:strt_cap(Meta),
                                Nm = acr_ets_core:strt_meta_grow_copy(Meta),
                                Ncap = acr_ets_core:strt_cap(Nm),
                                Ntn = acr_ets_core:strt_remap_tnodes(Meta, Nm, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
                                Nw = acr_ets_core:strt_remap_wheel(Meta, Nm, Tn, W, 0, Ocap),
                                S2 = al_wrap((-1 - acr_ets_core:strt_find_slot(Nm, Slab, Key, H31))),
                                case al_truthy(IsBig) of
                                    true -> str_ttl_write_side(Nm, Slab, Bigs, Bfree, Ntn, Nw, S2, Key, Val, H31, 0, true, WithTtl, ExpMs);
                                    false ->
                                        str_ttl_write_inline(
                                            Nm,
                                            Slab,
                                            Bigs,
                                            Bfree,
                                            Ntn,
                                            Nw,
                                            S2,
                                            Key,
                                            Val,
                                            H31,
                                            0,
                                            true,
                                            WithTtl,
                                            ExpMs,
                                            nil
                                        )
                                end;
                                false -> (From ! {etsreplyok, Ref}),
                                S2_1 = al_wrap((-1 - R)),
                                case al_truthy(IsBig) of
                                    true -> str_ttl_write_side(Meta, Slab, Bigs, Bfree, Tn, W, S2_1, Key, Val, H31, 0, true, WithTtl, ExpMs);
                                    false ->
                                        str_ttl_write_inline(
                                            Meta,
                                            Slab,
                                            Bigs,
                                            Bfree,
                                            Tn,
                                            W,
                                            S2_1,
                                            Key,
                                            Val,
                                            H31,
                                            0,
                                            true,
                                            WithTtl,
                                            ExpMs,
                                            nil
                                        )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Delete string key in TTL mode via 3-pass backward-shift, freeing any side value and shrinking if sparse.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_del(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), string(), pid(), integer()) -> atom().
str_ttl_del(Meta, Slab, Bigs, Bfree, Tn, W, Key, From, Ref) ->
    Hole = acr_ets_core:strt_find_slot(Meta, Slab, Key, str_hash(Meta, Key)),
    (From ! {etsreplyok, Ref}),
    case (Hole < 0) of
        true -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        false ->
            OldNid = al_at(Tn, Hole),
            Vid = acr_ets_core:strt_slot_side_vid(Meta, Slab, Hole),
            W1 = case (OldNid >= 0) of
                true -> acr_ets_wheel:wheel_cancel(W, OldNid);
                false -> W
            end,
            Tn0 = i32_vec_set(Tn, Hole, -1),
            W2 = acr_ets_core:strt_shift_wheel(Meta, Tn0, W1, Hole),
            Tn1 = acr_ets_core:strt_shift_tnodes(Meta, Tn0, Hole),
            case (Vid >= 0) of
                true ->
                    Bfl = acr_ets_core:strt_bfree_len(Meta),
                    B1 = vec_set(Bigs, Vid, ""),
                    Bf1 = i32_vec_set(Bfree, Bfl, Vid),
                    M0 = acr_ets_core:strt_meta_free_big(Meta),
                    M1 = acr_ets_core:strt_del_slot(M0, Slab, Hole),
                    str_ttl_maybe_shrink(M1, Slab, B1, Bf1, Tn1, W2);
                false -> str_ttl_maybe_shrink(acr_ets_core:strt_del_slot(Meta, Slab, Hole), Slab, Bigs, Bfree, Tn1, W2)
            end
    end.

%% Update counter in TTL mode with capacity pre-check, preserving any existing TTL on live keys.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_counter(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), string(), integer(), pid(), integer()) -> atom().
str_ttl_counter(Meta, Slab, Bigs, Bfree, Tn, W, Key, Delta, From, Ref) ->
    H31 = str_hash(Meta, Key),
    R = acr_ets_core:strt_find_slot(Meta, Slab, Key, H31),
    CurText = case (R >= 0) of
        true -> acr_ets_core:strt_slot_val_at(Meta, Slab, Bigs, R);
        false -> nil
    end,
    Res = acr_ets_core:ets_counter_add(CurText, Delta),
    case is_atom(Res) of
        true ->
            (From ! {etsreplyerr, Ref, Res}),
            ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        false ->
            Nv = Res,
            Ns = al_str(Nv),
            Kl = al_len(Key),
            Vl = al_len(Ns),
            OldVid = case (R >= 0) of
                true -> acr_ets_core:strt_slot_side_vid(Meta, Slab, R);
                false -> -1
            end,
            case ((R >= 0) andalso al_truthy(acr_ets_core:strt_slot_inplace_ok_p(Meta, R, Vl))) of
                true -> (From ! {etsreplyint, Ref, Nv}),
                S1 = acr_ets_core:strt_write_slab_val_inplace(Meta, Slab, R, Ns),
                M1 = acr_ets_core:strt_meta_update_inplace(Meta, R, H31, Vl),
                ets_shard_loop_ttl(M1, S1, Bigs, Bfree, Tn, W);
                false -> case (((R < 0) andalso
                        al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) andalso
                        (not al_truthy(acr_ets_core:strt_can_grow_meta_p(Meta)))) orelse
                    (not al_truthy(acr_ets_core:strt_can_fit_slab_p(Meta, Slab, acr_ets_core:strt_entry_need(Kl, Vl))))) of
                    true -> (From ! {etsreplyerr, Ref, capacity}),
                    ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                    false -> case (OldVid >= 0) of
                        true -> (From ! {etsreplyint, Ref, Nv}),
                        Ob = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                        Bfl = acr_ets_core:strt_bfree_len(Meta),
                        B1 = vec_set(Bigs, OldVid, ""),
                        Bf1 = i32_vec_set(Bfree, Bfl, OldVid),
                        M0 = acr_ets_core:strt_meta_free_big(Meta),
                        str_ttl_write_inline(M0, Slab, B1, Bf1, Tn, W, R, Key, Ns, H31, Ob, nil, nil, 0, true);
                        false -> case (R >= 0) of
                            true -> (From ! {etsreplyint, Ref, Nv}),
                            Ob_1 = acr_ets_core:strt_slot_entry_bytes(Meta, Slab, R),
                            str_ttl_write_inline(Meta, Slab, Bigs, Bfree, Tn, W, R, Key, Ns, H31, Ob_1, nil, nil, 0, true);
                            false -> case al_truthy(acr_ets_core:strt_needs_grow_p(Meta)) of
                                true -> (From ! {etsreplyint, Ref, Nv}),
                                Ocap = acr_ets_core:strt_cap(Meta),
                                Nm = acr_ets_core:strt_meta_grow_copy(Meta),
                                Ncap = acr_ets_core:strt_cap(Nm),
                                Ntn = acr_ets_core:strt_remap_tnodes(Meta, Nm, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
                                Nw = acr_ets_core:strt_remap_wheel(Meta, Nm, Tn, W, 0, Ocap),
                                S2 = al_wrap((-1 - acr_ets_core:strt_find_slot(Nm, Slab, Key, H31))),
                                str_ttl_write_inline(Nm, Slab, Bigs, Bfree, Ntn, Nw, S2, Key, Ns, H31, 0, true, nil, 0, true);
                                false -> (From ! {etsreplyint, Ref, Nv}),
                                str_ttl_write_inline(
                                    Meta,
                                    Slab,
                                    Bigs,
                                    Bfree,
                                    Tn,
                                    W,
                                    al_wrap((-1 - R)),
                                    Key,
                                    Ns,
                                    H31,
                                    0,
                                    true,
                                    nil,
                                    0,
                                    true
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Write one side-val batch item in TTL mode into slab (TTL already cancelled) and continue batch.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_pm_side_slab(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), integer(), string(), integer(), integer(), integer(), boolean(), list({string(), string()}), pid(), integer()) -> atom().
str_ttl_pm_side_slab(Meta, Slab, Bigs, Bfree, Tn, W, Slot, Key, Vid, H31, Ob, IsNew, Rest, From, Ref) ->
    Kl = al_len(Key),
    Need = acr_ets_core:strt_entry_need(Kl, acr_ets_core:strt_side_thresh()),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_side_entry(Slab, U, Key, Vid),
        M1 = acr_ets_core:strt_meta_write_side_slot(Meta, Slot, H31, Kl, U, Need, Ob, IsNew),
        str_ttl_put_many(M1, S1, Bigs, Bfree, Tn, W, Rest, From, Ref);
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_side_entry(Ns0, U_1, Key, Vid),
            M1_1 = acr_ets_core:strt_meta_write_side_slot(M0, Slot, H31, Kl, U_1, Need, Ob, IsNew),
            str_ttl_put_many(M1_1, S1_1, Bigs, Bfree, Tn, W, Rest, From, Ref);
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_side_entry(Ns0_1, U_2, Key, Vid),
            M1_2 = acr_ets_core:strt_meta_write_side_slot(Meta, Slot, H31, Kl, U_2, Need, Ob, IsNew),
            str_ttl_put_many(M1_2, S1_2, Bigs, Bfree, Tn, W, Rest, From, Ref)
        end
    end.

%% Write one inline batch item in TTL mode into slab (TTL already cancelled) and continue batch.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_pm_inline(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), integer(), string(), string(), integer(), integer(), boolean(), list({string(), string()}), pid(), integer()) -> atom().
str_ttl_pm_inline(Meta, Slab, Bigs, Bfree, Tn, W, Slot, Key, Val, H31, Ob, IsNew, Rest, From, Ref) ->
    Kl = al_len(Key),
    Vl = al_len(Val),
    Need = acr_ets_core:strt_entry_need(Kl, Vl),
    case al_truthy(acr_ets_core:strt_slab_fits_p(Meta, Slab, Need)) of
        true -> U = acr_ets_core:strt_used(Meta),
        S1 = acr_ets_core:strt_write_slab_entry(Slab, U, Key, Val),
        M1 = acr_ets_core:strt_meta_write_slot(Meta, Slot, H31, Kl, Vl, U, Need, Ob, IsNew),
        str_ttl_put_many(M1, S1, Bigs, Bfree, Tn, W, Rest, From, Ref);
        false -> case al_truthy(acr_ets_core:strt_slab_should_compact_p(Meta, Slab, Need)) of
            true -> Ns0 = acr_ets_core:strt_compact_slab(Meta, Slab, Need),
            M0 = acr_ets_core:strt_compact_meta(Meta, Slab),
            U_1 = acr_ets_core:strt_used(M0),
            S1_1 = acr_ets_core:strt_write_slab_entry(Ns0, U_1, Key, Val),
            M1_1 = acr_ets_core:strt_meta_write_slot(M0, Slot, H31, Kl, Vl, U_1, Need, Ob, IsNew),
            str_ttl_put_many(M1_1, S1_1, Bigs, Bfree, Tn, W, Rest, From, Ref);
            false -> U_2 = acr_ets_core:strt_used(Meta),
            Ns0_1 = acr_ets_core:strt_grow_slab(Slab, U_2, Need),
            S1_2 = acr_ets_core:strt_write_slab_entry(Ns0_1, U_2, Key, Val),
            M1_2 = acr_ets_core:strt_meta_write_slot(Meta, Slot, H31, Kl, Vl, U_2, Need, Ob, IsNew),
            str_ttl_put_many(M1_2, S1_2, Bigs, Bfree, Tn, W, Rest, From, Ref)
        end
    end.

%% Apply one validated ordered write batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_put_many(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), list({string(), string()}), pid(), integer()) -> atom().
str_ttl_put_many(Meta, Slab, Bigs, Bfree, Tn, W, Entries, From, Ref) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true ->
            (From ! {etsreplyok, Ref}),
            str_ttl_maybe_shrink(Meta, Slab, Bigs, Bfree, Tn, W);
        false ->
            Entry = al_car(Entries),
            Rest = al_cdr(Entries),
            Key = al_car(Entry),
            Val = al_cdr(Entry),
            Kl = al_len(Key),
            Vl = al_len(Val),
            IsBig = (Vl >= acr_ets_core:strt_side_thresh()),
            H31 = str_hash(Meta, Key),
            R = acr_ets_core:strt_find_slot(Meta, Slab, Key, H31),
            OldVid = case (R >= 0) of
                true -> acr_ets_core:strt_slot_side_vid(Meta, Slab, R);
                false -> -1
            end,
            case ((R < 0) andalso al_truthy(acr_ets_core:strt_needs_grow_p(Meta))) of
                true -> case (not al_truthy(acr_ets_core:strt_can_grow_meta_p(Meta))) of
                    true ->
                        (From ! {etsreplyerr, Ref, capacity}),
                        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                    false ->
                        Ocap = acr_ets_core:strt_cap(Meta),
                        Nm = acr_ets_core:strt_meta_grow_copy(Meta),
                        Ncap = acr_ets_core:strt_cap(Nm),
                        Ntn = acr_ets_core:strt_remap_tnodes(Meta, Nm, Tn, al_vec(lists:duplicate(Ncap, -1)), 0, Ocap),
                        Nw = acr_ets_core:strt_remap_wheel(Meta, Nm, Tn, W, 0, Ocap),
                        str_ttl_put_many(Nm, Slab, Bigs, Bfree, Ntn, Nw, Entries, From, Ref)
                end;
                false -> case ((OldVid >= 0) andalso al_truthy(IsBig)) of
                    true -> B1 = vec_set(Bigs, OldVid, Val),
                    OldNid = al_at(Tn, R),
                    case (OldNid >= 0) of
                        true ->
                            str_ttl_put_many(
                                Meta,
                                Slab,
                                B1,
                                Bfree,
                                i32_vec_set(Tn, R, -1),
                                acr_ets_wheel:wheel_cancel(W, OldNid),
                                Rest,
                                From,
                                Ref
                            );
                        false -> str_ttl_put_many(Meta, Slab, B1, Bfree, Tn, W, Rest, From, Ref)
                    end;
                    false -> case ((R >= 0) andalso al_truthy(acr_ets_core:strt_slot_inplace_ok_p(Meta, R, Vl))) of
                        true -> S1 = acr_ets_core:strt_write_slab_val_inplace(Meta, Slab, R, Val),
                        M1 = acr_ets_core:strt_meta_update_inplace(Meta, R, H31, Vl),
                        OldNid_1 = al_at(Tn, R),
                        case (OldNid_1 >= 0) of
                            true ->
                                str_ttl_put_many(
                                    M1,
                                    S1,
                                    Bigs,
                                    Bfree,
                                    i32_vec_set(Tn, R, -1),
                                    acr_ets_wheel:wheel_cancel(W, OldNid_1),
                                    Rest,
                                    From,
                                    Ref
                                );
                            false -> str_ttl_put_many(M1, S1, Bigs, Bfree, Tn, W, Rest, From, Ref)
                        end;
                        false -> case ((al_truthy(IsBig) andalso (not al_truthy(acr_ets_core:strt_can_alloc_big_p(Meta)))) orelse
                            (not al_truthy(acr_ets_core:strt_can_fit_slab_p(Meta, Slab, acr_ets_core:strt_entry_need(Kl, Vl))))) of
                            true -> (From ! {etsreplyerr, Ref, capacity}),
                            ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                            false -> IsNew = (R < 0),
                            Slot = case al_truthy(IsNew) of
                                true -> al_wrap((-1 - R));
                                false -> R
                            end,
                            Ob = case al_truthy(IsNew) of
                                true -> 0;
                                false -> acr_ets_core:strt_slot_entry_bytes(Meta, Slab, Slot)
                            end,
                            OldNid_2 = case al_truthy(IsNew) of
                                true -> -1;
                                false -> al_at(Tn, Slot)
                            end,
                            W1 = case (OldNid_2 >= 0) of
                                true -> acr_ets_wheel:wheel_cancel(W, OldNid_2);
                                false -> W
                            end,
                            Tn1 = case (OldNid_2 >= 0) of
                                true -> i32_vec_set(Tn, Slot, -1);
                                false -> Tn
                            end,
                            case (OldVid >= 0) of
                                true -> Bfl = acr_ets_core:strt_bfree_len(Meta),
                                B1_1 = vec_set(Bigs, OldVid, ""),
                                Bf1 = i32_vec_set(Bfree, Bfl, OldVid),
                                M0 = acr_ets_core:strt_meta_free_big(Meta),
                                str_ttl_pm_inline(M0, Slab, B1_1, Bf1, Tn1, W1, Slot, Key, Val, H31, Ob, nil, Rest, From, Ref);
                                false -> case al_truthy(IsBig) of
                                    true -> Bfl_1 = acr_ets_core:strt_bfree_len(Meta),
                                    case (Bfl_1 > 0) of
                                        true ->
                                            Vid = al_at(Bfree, al_wrap((Bfl_1 - 1))),
                                            B1_2 = vec_set(Bigs, Vid, Val),
                                            M0_1 = acr_ets_core:strt_meta_alloc_big(Meta, true),
                                            str_ttl_pm_side_slab(
                                                M0_1,
                                                Slab,
                                                B1_2,
                                                Bfree,
                                                Tn1,
                                                W1,
                                                Slot,
                                                Key,
                                                Vid,
                                                H31,
                                                Ob,
                                                IsNew,
                                                Rest,
                                                From,
                                                Ref
                                            );
                                        false ->
                                            Vid_1 = acr_ets_core:strt_big_len(Meta),
                                            Bcap = al_len(Bigs),
                                            case (Vid_1 < Bcap) of
                                                true ->
                                                    B1_3 = vec_set(Bigs, Vid_1, Val),
                                                    M0_2 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                                                    str_ttl_pm_side_slab(
                                                        M0_2,
                                                        Slab,
                                                        B1_3,
                                                        Bfree,
                                                        Tn1,
                                                        W1,
                                                        Slot,
                                                        Key,
                                                        Vid_1,
                                                        H31,
                                                        Ob,
                                                        IsNew,
                                                        Rest,
                                                        From,
                                                        Ref
                                                    );
                                                false ->
                                                    Nb = acr_ets_core:strt_grow_bigs(Bigs),
                                                    Ncap_1 = al_len(Nb),
                                                    Nbf = acr_ets_core:strt_grow_bfree(Bfree, 0, Ncap_1),
                                                    B1_4 = vec_set(Nb, Vid_1, Val),
                                                    M0_3 = acr_ets_core:strt_meta_alloc_big(Meta, nil),
                                                    str_ttl_pm_side_slab(
                                                        M0_3,
                                                        Slab,
                                                        B1_4,
                                                        Nbf,
                                                        Tn1,
                                                        W1,
                                                        Slot,
                                                        Key,
                                                        Vid_1,
                                                        H31,
                                                        Ob,
                                                        IsNew,
                                                        Rest,
                                                        From,
                                                        Ref
                                                    )
                                            end
                                    end;
                                    false -> str_ttl_pm_inline(Meta, Slab, Bigs, Bfree, Tn1, W1, Slot, Key, Val, H31, Ob, IsNew, Rest, From, Ref)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Compute remaining TTL in ms for a string key in TTL mode (>0 expiring, -1 persistent, -2 absent).
% local
% &borrow: Meta: &i64-vec, Slab: &u8-vec, Tn: &i32-vec, W: &i64-vec
% -spec str_ttl_of(list(integer()), list(integer()), list(integer()), list(integer()), string(), integer()) -> integer().
str_ttl_of(Meta, Slab, Tn, W, Key, NowMs) ->
    R = acr_ets_core:strt_find_slot(Meta, Slab, Key, str_hash(Meta, Key)),
    case (R < 0) of
        true -> -2;
        false ->
            Nid = al_at(Tn, R),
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

%% Dispatch one string shard command in TTL mode after due expirations have been drained.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec str_ttl_dispatch(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer()), etsshardcmd(), integer(), integer(), integer()) -> atom().
str_ttl_dispatch(Meta, Slab, Bigs, Bfree, Tn, W, Cmd, NowNs, NowMs, Evicted) ->
    case Cmd of
        {etscmdput, Key, Val, From, Ref, Dl} -> case al_truthy(ets_expired_with_p(Dl, NowNs)) of
            true -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
            false -> case (not (is_list(Key) andalso is_list(Val))) of
                true -> (From ! {etsreplyerr, Ref, badarg}),
                ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                false -> str_ttl_put(Meta, Slab, Bigs, Bfree, Tn, W, Key, Val, nil, 0, From, Ref)
            end
        end;
        {etscmdputttl, Key_1, Val_1, TtlMs, From_1, Ref_1, Dl_1} -> case al_truthy(ets_expired_with_p(Dl_1, NowNs)) of
            true -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
            false -> case (not (is_list(Key_1) andalso is_list(Val_1))) of
                true -> (From_1 ! {etsreplyerr, Ref_1, badarg}),
                ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                false -> case (TtlMs =< 0) of
                    true -> str_ttl_del(Meta, Slab, Bigs, Bfree, Tn, W, Key_1, From_1, Ref_1);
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
                    str_ttl_put(
                        Meta,
                        Slab,
                        Bigs,
                        Bfree,
                        Tn,
                        W1,
                        Key_1,
                        Val_1,
                        true,
                        ets_calc_exp(EffMs, TtlMs),
                        From_1,
                        Ref_1
                    )
                end
            end
        end;
        {etscmdget, Key_2, From_2, Ref_2, Dl_2} -> case al_truthy(ets_expired_with_p(Dl_2, NowNs)) of
            true -> nil;
            false -> case (not is_list(Key_2)) of
                true -> (From_2 ! {etsreplyerr, Ref_2, badarg});
                false -> (From_2 ! {etsreplyval, Ref_2, acr_ets_core:strt_get(Meta, Slab, Bigs, Key_2, str_hash(Meta, Key_2))})
            end
        end,
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        {etscmdhas, Key_3, From_3, Ref_3, Dl_3} -> case al_truthy(ets_expired_with_p(Dl_3, NowNs)) of
            true -> nil;
            false -> case (not is_list(Key_3)) of
                true -> (From_3 ! {etsreplyerr, Ref_3, badarg});
                false -> (From_3 ! {etsreplybool, Ref_3, acr_ets_core:strt_has(Meta, Slab, Key_3, str_hash(Meta, Key_3))})
            end
        end,
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        {etscmddel, Key_4, From_4, Ref_4, Dl_4} -> case al_truthy(ets_expired_with_p(Dl_4, NowNs)) of
            true -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
            false -> case (not is_list(Key_4)) of
                true -> (From_4 ! {etsreplyerr, Ref_4, badarg}),
                ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                false -> str_ttl_del(Meta, Slab, Bigs, Bfree, Tn, W, Key_4, From_4, Ref_4)
            end
        end;
        {etscmdupdatecounter, Key_5, Delta, From_5, Ref_5, Dl_5} -> case al_truthy(ets_expired_with_p(Dl_5, NowNs)) of
            true -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
            false -> case (not is_list(Key_5)) of
                true -> (From_5 ! {etsreplyerr, Ref_5, badarg}),
                ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                false -> str_ttl_counter(Meta, Slab, Bigs, Bfree, Tn, W, Key_5, Delta, From_5, Ref_5)
            end
        end;
        {etscmdsize, From_6, Ref_6, Dl_6} -> case al_truthy(ets_expired_with_p(Dl_6, NowNs)) of
            true -> nil;
            false -> (From_6 ! {etsreplyint, Ref_6, acr_ets_core:strt_size(Meta)})
        end,
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        {etscmdkeys, From_7, Ref_7, Dl_7} -> case al_truthy(ets_expired_with_p(Dl_7, NowNs)) of
            true -> nil;
            false -> (From_7 ! {etsreplykeys, Ref_7, acr_ets_core:strt_keys(Meta, Slab)})
        end,
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        {etscmdgetmany, Keys, From_8, Ref_8, Dl_8} -> case al_truthy(ets_expired_with_p(Dl_8, NowNs)) of
            true -> nil;
            false -> case (not al_truthy(ets_valid_keys_p(Keys))) of
                true -> (From_8 ! {etsreplyerr, Ref_8, badarg});
                false -> (From_8 ! {etsreplymany, Ref_8, acr_ets_core:strt_read_many(Meta, Slab, Bigs, Keys, nil)})
            end
        end,
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        {etscmdputmany, Entries, From_9, Ref_9, Dl_9} -> case al_truthy(ets_expired_with_p(Dl_9, NowNs)) of
            true -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
            false -> case (not al_truthy(ets_valid_entries_p(Entries))) of
                true -> (From_9 ! {etsreplyerr, Ref_9, badarg}),
                ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
                false -> str_ttl_put_many(Meta, Slab, Bigs, Bfree, Tn, W, Entries, From_9, Ref_9)
            end
        end;
        {etscmdttl, Key_6, From_10, Ref_10, Dl_10} -> case al_truthy(ets_expired_with_p(Dl_10, NowNs)) of
            true -> nil;
            false -> case (not is_list(Key_6)) of
                true -> (From_10 ! {etsreplyerr, Ref_10, badarg});
                false -> Nms_1 = case (NowNs > 0) of
                    true -> NowMs;
                    false -> al_wrap(al_div(sys_time_ns(), 1000000))
                end,
                (From_10 ! {etsreplyint, Ref_10, str_ttl_of(Meta, Slab, Tn, W, Key_6, Nms_1)})
            end
        end,
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        {etscmdexpirenow, From_11, Ref_11, Dl_11} -> case al_truthy(ets_expired_with_p(Dl_11, NowNs)) of
            true -> nil;
            false -> (From_11 ! {etsreplyint, Ref_11, Evicted})
        end,
        ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W);
        _ -> ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W)
    end.

%% TTL-mode string shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
% local
% !caps: (!io !actors)
% !unique: Meta: !i64-vec, Slab: !u8-vec, Bigs: (!vec str), Bfree: !i32-vec, Tn: !i32-vec, W: !i64-vec
% -spec ets_shard_loop_ttl(list(integer()), list(integer()), list(string()), list(integer()), list(integer()), list(integer())) -> atom().
ets_shard_loop_ttl(Meta, Slab, Bigs, Bfree, Tn, W) ->
    receive
        {etscmdstop} -> stopped;
        Cmd -> case (acr_ets_wheel:wheel_live(W) > 0) of
            true ->
                NowNs = sys_time_ns(),
                NowMs = al_wrap(al_div(NowNs, 1000000)),
                W1 = acr_ets_wheel:wheel_advance(W, NowMs),
                case (acr_ets_wheel:wheel_exp_cnt(W1) > 0) of
                    true -> str_ttl_drain(Meta, Slab, Bigs, Bfree, Tn, W1, Cmd, NowNs, NowMs, 0);
                    false -> str_ttl_dispatch(Meta, Slab, Bigs, Bfree, Tn, W1, Cmd, NowNs, NowMs, 0)
                end;
            false -> str_ttl_dispatch(Meta, Slab, Bigs, Bfree, Tn, W, Cmd, 0, 0, 0)
        end
    end.

%% Spawn n string shard actors with initial capacity init-cap, capped initial slab, and HashDoS seed.
% local
% !caps: (!io !actors)
% !unique: Sv: (!vec (pid etsshardcmd))
% -spec ets_spawn_shards(integer(), integer(), integer(), integer(), integer(), integer(), list(pid()), list(pid())) -> etstable().
ets_spawn_shards(N, I, InitCap, InitSlab, Seed, Sseed, Sv, Acc) ->
    case (I < 0) of
        true -> make_etstable(Acc, N, Sv, Seed);
        false ->
            P = spawn(fun() -> al_apply(fun() -> ets_shard_loop_fast(
        acr_ets_core:strt_new_meta_seeded(InitCap, InitSlab, Sseed),
        acr_ets_core:strt_new_slab(InitSlab),
        al_vec(lists:duplicate(0, "")),
        al_vec(lists:duplicate(0, 0))
    ) end, nil) end),
            Sv1 = vec_set(Sv, I, P),
            ets_spawn_shards(N, al_wrap((I - 1)), InitCap, InitSlab, Seed, Sseed, Sv1, al_cons(P, Acc))
    end.

%% Create a new sharded string ETS table with explicit initial per-shard slot capacity (slab capped <= 4 MiB).
% !caps: (!io !actors)
% -spec ets_new_cap(integer(), integer()) -> etstable().
ets_new_cap(NShards, InitShardCap) ->
    N = case (NShards < 1) of
        true -> 1;
        false -> NShards
    end,
    Cap = acr_ets_core:ets_pow2_cap(InitShardCap, 8388608),
    RawSlab = al_wrap((Cap bsl 4)),
    InitSlab = case (RawSlab > 4194304) of
        true -> 4194304;
        false -> RawSlab
    end,
    Seed = ets_fresh_seed(),
    Sseed = acr_ets_core:splitmix61_seeded(Seed, 712545724962285505),
    P0 = spawn(fun() -> al_apply(fun() -> ets_shard_loop_fast(
        acr_ets_core:strt_new_meta_seeded(Cap, InitSlab, Sseed),
        acr_ets_core:strt_new_slab(InitSlab),
        al_vec(lists:duplicate(0, "")),
        al_vec(lists:duplicate(0, 0))
    ) end, nil) end),
    Sv0 = al_vec(lists:duplicate(N, P0)),
    ets_spawn_shards(N, al_wrap((N - 2)), Cap, InitSlab, Seed, Sseed, Sv0, [P0]).

%% Create a new sharded string ETS table with at least 1 actor shard (16 initial slots/shard).
% !caps: (!io !actors)
% -spec ets_new(integer()) -> etstable().
ets_new(NShards) ->
    ets_new_cap(NShards, 16).

%% Route a string key to its shard actor pid in O(1) via keyed Lemire fastrange + flat vector lookup.
% local
% -spec ets_shard_for(etstable(), string()) -> pid().
ets_shard_for(Tbl, Key) ->
    al_at(etstable_shard_vec(Tbl), acr_ets_core:ets_shard_idx_str_seeded(Key, etstable_n_shards(Tbl), etstable_seed(Tbl))).

%% Clamp one liveness-probe receive slice against remaining deadline ms.
% local
% -spec ets_slice_ms(integer(), integer()) -> integer().
ets_slice_ms(Rem, Slice) ->
    case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end.

%% Await EtsReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec ets_await_ok(pid(), integer(), integer(), integer(), integer()) -> boolean().
ets_await_ok(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsreplyok, R2} -> case (R2 =:= Ref) of
            true -> true;
            false -> ets_await_ok(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyval, R2_1, _} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> ets_await_ok(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplybool, R2_2, _} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> ets_await_ok(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyint, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> ets_await_ok(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplykeys, R2_4, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> ets_await_ok(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplymany, R2_5, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> ets_await_ok(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyerr, R2_6, _} -> case (R2_6 =:= Ref) of
            true -> nil;
            false -> ets_await_ok(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = ets_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        ets_await_ok(Sh, Ref, Dl, Ns, ets_slice_ms(Rem, Ns));
                        false -> ets_await_ok(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Await EtsReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec ets_await_val(pid(), integer(), integer(), integer(), integer()) -> string() | nil.
ets_await_val(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsreplyval, R2, Val} -> case (R2 =:= Ref) of
            true -> Val;
            false -> ets_await_val(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyok, R2_1} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> ets_await_val(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplybool, R2_2, _} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> ets_await_val(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyint, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> ets_await_val(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplykeys, R2_4, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> ets_await_val(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplymany, R2_5, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> ets_await_val(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyerr, R2_6, _} -> case (R2_6 =:= Ref) of
            true -> nil;
            false -> ets_await_val(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = ets_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        ets_await_val(Sh, Ref, Dl, Ns, ets_slice_ms(Rem, Ns));
                        false -> ets_await_val(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Await EtsReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec ets_await_bool(pid(), integer(), integer(), integer(), integer()) -> boolean().
ets_await_bool(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsreplybool, R2, Flag} -> case (R2 =:= Ref) of
            true -> Flag;
            false -> ets_await_bool(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyok, R2_1} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> ets_await_bool(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyval, R2_2, _} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> ets_await_bool(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyint, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> ets_await_bool(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplykeys, R2_4, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> ets_await_bool(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplymany, R2_5, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> ets_await_bool(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyerr, R2_6, _} -> case (R2_6 =:= Ref) of
            true -> nil;
            false -> ets_await_bool(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = ets_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        ets_await_bool(Sh, Ref, Dl, Ns, ets_slice_ms(Rem, Ns));
                        false -> ets_await_bool(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Await EtsReplyInt (or EtsReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
% local
% !caps: (!io !actors)
% -spec ets_await_int(pid(), integer(), integer(), integer(), integer()) -> integer() | nil.
ets_await_int(Sh, Ref, Dl, Slice, WaitMs) ->
    receive
        {etsreplyint, R2, Num} -> case (R2 =:= Ref) of
            true -> Num;
            false -> ets_await_int(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyerr, R2_1, _} -> case (R2_1 =:= Ref) of
            true -> nil;
            false -> ets_await_int(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyok, R2_2} -> case (R2_2 =:= Ref) of
            true -> nil;
            false -> ets_await_int(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplyval, R2_3, _} -> case (R2_3 =:= Ref) of
            true -> nil;
            false -> ets_await_int(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplybool, R2_4, _} -> case (R2_4 =:= Ref) of
            true -> nil;
            false -> ets_await_int(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplykeys, R2_5, _} -> case (R2_5 =:= Ref) of
            true -> nil;
            false -> ets_await_int(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end;
        {etsreplymany, R2_6, _} -> case (R2_6 =:= Ref) of
            true -> nil;
            false -> ets_await_int(Sh, Ref, Dl, Slice, ets_slice_ms(ets_batch_wait(Dl), Slice))
        end
    after WaitMs ->
        case (Slice =< 0) of
            true -> nil;
            false ->
                Rem = ets_batch_wait(Dl),
                case (Rem =< 0) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Sh)) of
                        true -> Ns = case (Slice < 250) of
                            true -> al_wrap((Slice * 2));
                            false -> 250
                        end,
                        ets_await_int(Sh, Ref, Dl, Ns, ets_slice_ms(Rem, Ns));
                        false -> ets_await_int(Sh, Ref, Dl, 0, 0)
                    end
                end
        end
    end.

%% Insert or update a persistent string key-value pair (cancels any prior TTL); returns nil on dead/badarg.
% !caps: (!io !actors)
% -spec ets_put(etstable(), string(), string()) -> boolean().
ets_put(Tbl, Key, Val) ->
    case (not (is_list(Key) andalso is_list(Val))) of
        true -> nil;
        false ->
            Sh = ets_shard_for(Tbl, Key),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> nil;
                false ->
                    Me = self(),
                    Ref = ets_fresh_ref(),
                    Dl = ets_deadline(),
                    (Sh ! {etscmdput, Key, Val, Me, Ref, Dl}),
                    ets_await_ok(Sh, Ref, Dl, 25, 25)
            end
    end.

%% Insert or update a string key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
% !caps: (!io !actors)
% -spec ets_put_ttl(etstable(), string(), string(), integer()) -> boolean().
ets_put_ttl(Tbl, Key, Val, TtlMs) ->
    case (not (is_list(Key) andalso is_list(Val))) of
        true -> nil;
        false ->
            Sh = ets_shard_for(Tbl, Key),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> nil;
                false ->
                    Me = self(),
                    Ref = ets_fresh_ref(),
                    Dl = ets_deadline(),
                    (Sh ! {etscmdputttl, Key, Val, TtlMs, Me, Ref, Dl}),
                    ets_await_ok(Sh, Ref, Dl, 25, 25)
            end
    end.

%% Retrieve the value for key, or nil if absent, expired, malformed, or dead shard (zero-copy for >=1 KiB).
% !caps: (!io !actors)
% -spec ets_get(etstable(), string()) -> string() | nil.
ets_get(Tbl, Key) ->
    case (not is_list(Key)) of
        true -> nil;
        false ->
            Sh = ets_shard_for(Tbl, Key),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> nil;
                false ->
                    Me = self(),
                    Ref = ets_fresh_ref(),
                    Dl = ets_deadline(),
                    (Sh ! {etscmdget, Key, Me, Ref, Dl}),
                    ets_await_val(Sh, Ref, Dl, 25, 25)
            end
    end.

%% Check whether a live string key exists in the table.
% !caps: (!io !actors)
% -spec ets_has(etstable(), string()) -> boolean().
ets_has(Tbl, Key) ->
    case (not is_list(Key)) of
        true -> nil;
        false ->
            Sh = ets_shard_for(Tbl, Key),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> nil;
                false ->
                    Me = self(),
                    Ref = ets_fresh_ref(),
                    Dl = ets_deadline(),
                    (Sh ! {etscmdhas, Key, Me, Ref, Dl}),
                    ets_await_bool(Sh, Ref, Dl, 25, 25)
            end
    end.

%% Delete a string key from the table via backward-shift deletion.
% !caps: (!io !actors)
% -spec ets_del(etstable(), string()) -> boolean().
ets_del(Tbl, Key) ->
    case (not is_list(Key)) of
        true -> nil;
        false ->
            Sh = ets_shard_for(Tbl, Key),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> nil;
                false ->
                    Me = self(),
                    Ref = ets_fresh_ref(),
                    Dl = ets_deadline(),
                    (Sh ! {etscmddel, Key, Me, Ref, Dl}),
                    ets_await_ok(Sh, Ref, Dl, 25, 25)
            end
    end.

%% Query remaining TTL in ms for a string key (>0 expiring, -1 persistent, -2 absent/dead/badarg).
% !caps: (!io !actors)
% -spec ets_ttl(etstable(), string()) -> integer().
ets_ttl(Tbl, Key) ->
    case (not is_list(Key)) of
        true -> -2;
        false ->
            Sh = ets_shard_for(Tbl, Key),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> -2;
                false ->
                    Me = self(),
                    Ref = ets_fresh_ref(),
                    Dl = ets_deadline(),
                    _S = (Sh ! {etscmdttl, Key, Me, Ref, Dl}),
                    Res = ets_await_int(Sh, Ref, Dl, 25, 25),
                    case (Res =:= nil orelse Res =:= []) of
                        true -> -2;
                        false -> Res
                    end
            end
    end.

%% Atomically add delta to a decimal counter key, returning nil on invalid input, overflow or timeout.
% !caps: (!io !actors)
% -spec ets_update_counter(etstable(), string(), integer()) -> integer() | nil.
ets_update_counter(Tbl, Key, Delta) ->
    case (not is_list(Key)) of
        true -> nil;
        false ->
            Sh = ets_shard_for(Tbl, Key),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> nil;
                false ->
                    Me = self(),
                    Ref = ets_fresh_ref(),
                    Dl = ets_deadline(),
                    (Sh ! {etscmdupdatecounter, Key, Delta, Me, Ref, Dl}),
                    ets_await_int(Sh, Ref, Dl, 25, 25)
            end
    end.

%% Group validated read keys into a flat affine vector of per-shard lists using the table's HashDoS seed.
% local
% !unique: Groups: (!vec (list str))
% -spec ets_group_keys(list(string()), integer(), integer(), list(list(string()))) -> list(list(string())).
ets_group_keys(Keys, N, Seed, Groups) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Groups;
        false ->
            Key = al_car(Keys),
            Idx = acr_ets_core:ets_shard_idx_str_seeded(Key, N, Seed),
            Cur = al_at(Groups, Idx),
            ets_group_keys(al_cdr(Keys), N, Seed, vec_set(Groups, Idx, al_cons(Key, Cur)))
    end.

%% Group validated write entries into a flat affine vector of per-shard reversed lists.
% local
% !unique: Groups: (!vec (list (pair str str)))
% -spec ets_group_entries(list({string(), string()}), integer(), integer(), list(list({string(), string()}))) -> list(list({string(), string()})).
ets_group_entries(Entries, N, Seed, Groups) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Groups;
        false ->
            Entry = al_car(Entries),
            Idx = acr_ets_core:ets_shard_idx_str_seeded(al_car(Entry), N, Seed),
            Cur = al_at(Groups, Idx),
            ets_group_entries(al_cdr(Entries), N, Seed, vec_set(Groups, Idx, al_cons(Entry, Cur)))
    end.

%% Send one read batch per occupied shard; returns sent count or -1 if any target shard is dead.
% local
% !caps: !actors
% -spec ets_send_reads(list(pid()), list(list(string())), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
ets_send_reads(Svec, Groups, I, N, Me, Ref, Dl, Sent) ->
    case (I >= N) of
        true -> Sent;
        false ->
            Ks = al_at(Groups, I),
            case (Ks =:= nil orelse Ks =:= []) of
                true -> ets_send_reads(Svec, Groups, al_wrap((I + 1)), N, Me, Ref, Dl, Sent);
                false ->
                    Sh = al_at(Svec, I),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> -1;
                        false ->
                            (Sh ! {etscmdgetmany, Ks, Me, Ref, Dl}),
                            ets_send_reads(Svec, Groups, al_wrap((I + 1)), N, Me, Ref, Dl, al_wrap((Sent + 1)))
                    end
            end
    end.

%% Send one ordered write batch per occupied shard; returns sent count or -1 if any target shard is dead.
% local
% !caps: !actors
% -spec ets_send_writes(list(pid()), list(list({string(), string()})), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
ets_send_writes(Svec, Groups, I, N, Me, Ref, Dl, Sent) ->
    case (I >= N) of
        true -> Sent;
        false ->
            Es = al_at(Groups, I),
            case (Es =:= nil orelse Es =:= []) of
                true -> ets_send_writes(Svec, Groups, al_wrap((I + 1)), N, Me, Ref, Dl, Sent);
                false ->
                    Sh = al_at(Svec, I),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> -1;
                        false ->
                            (Sh ! {etscmdputmany, lists:reverse(Es), Me, Ref, Dl}),
                            ets_send_writes(Svec, Groups, al_wrap((I + 1)), N, Me, Ref, Dl, al_wrap((Sent + 1)))
                    end
            end
    end.

%% Merge (key . val) pairs into an affine !map in place via FBIP.
% local
% !unique: Acc: (!map str str), -> (!map str str)
% -spec ets_merge_pairs(#{string() => string()}, list({string(), string()})) -> #{string() => string()}.
ets_merge_pairs(Acc, Entries) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Acc;
        false ->
            E = al_car(Entries),
            ets_merge_pairs(al_put(Acc, al_car(E), al_cdr(E)), al_cdr(Entries))
    end.

%% Await n EtsReplyMany batch responses, discarding stale EtsReply* messages inline.
% local
% !caps: (!io !actors)
% !unique: Acc: (!map str str)
% -spec ets_await_reads(integer(), integer(), integer(), #{string() => string()}) -> #{string() => string()} | nil.
ets_await_reads(N, Ref, Dl, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            receive
                {etsreplymany, R2, Entries} -> case (R2 =:= Ref) of
                    true -> ets_await_reads(al_wrap((N - 1)), Ref, Dl, ets_merge_pairs(Acc, Entries));
                    false -> ets_await_reads(N, Ref, Dl, Acc)
                end;
                {etsreplyok, R2_1} -> case (R2_1 =:= Ref) of
                    true -> nil;
                    false -> ets_await_reads(N, Ref, Dl, Acc)
                end;
                {etsreplyval, R2_2, _} -> case (R2_2 =:= Ref) of
                    true -> nil;
                    false -> ets_await_reads(N, Ref, Dl, Acc)
                end;
                {etsreplybool, R2_3, _} -> case (R2_3 =:= Ref) of
                    true -> nil;
                    false -> ets_await_reads(N, Ref, Dl, Acc)
                end;
                {etsreplyint, R2_4, _} -> case (R2_4 =:= Ref) of
                    true -> nil;
                    false -> ets_await_reads(N, Ref, Dl, Acc)
                end;
                {etsreplykeys, R2_5, _} -> case (R2_5 =:= Ref) of
                    true -> nil;
                    false -> ets_await_reads(N, Ref, Dl, Acc)
                end;
                {etsreplyerr, R2_6, _} -> case (R2_6 =:= Ref) of
                    true -> nil;
                    false -> ets_await_reads(N, Ref, Dl, Acc)
                end
            after ets_batch_wait(Dl) ->
                nil
            end
    end.

%% Await n EtsReplyOk batch acknowledgements, discarding stale EtsReply* messages inline.
% local
% !caps: (!io !actors)
% -spec ets_await_writes(integer(), integer(), integer()) -> boolean().
ets_await_writes(N, Ref, Dl) ->
    case (N =< 0) of
        true -> true;
        false ->
            receive
                {etsreplyok, R2} -> case (R2 =:= Ref) of
                    true -> ets_await_writes(al_wrap((N - 1)), Ref, Dl);
                    false -> ets_await_writes(N, Ref, Dl)
                end;
                {etsreplyval, R2_1, _} -> case (R2_1 =:= Ref) of
                    true -> nil;
                    false -> ets_await_writes(N, Ref, Dl)
                end;
                {etsreplybool, R2_2, _} -> case (R2_2 =:= Ref) of
                    true -> nil;
                    false -> ets_await_writes(N, Ref, Dl)
                end;
                {etsreplyint, R2_3, _} -> case (R2_3 =:= Ref) of
                    true -> nil;
                    false -> ets_await_writes(N, Ref, Dl)
                end;
                {etsreplykeys, R2_4, _} -> case (R2_4 =:= Ref) of
                    true -> nil;
                    false -> ets_await_writes(N, Ref, Dl)
                end;
                {etsreplymany, R2_5, _} -> case (R2_5 =:= Ref) of
                    true -> nil;
                    false -> ets_await_writes(N, Ref, Dl)
                end;
                {etsreplyerr, R2_6, _} -> case (R2_6 =:= Ref) of
                    true -> nil;
                    false -> ets_await_writes(N, Ref, Dl)
                end
            after ets_batch_wait(Dl) ->
                nil
            end
    end.

%% Read one snapshot per occupied shard in parallel, omitting missing keys; nil on malformed/dead/timeout.
% !caps: (!io !actors)
% -spec ets_get_many(etstable(), list(string())) -> #{string() => string()} | nil.
ets_get_many(Tbl, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> #{};
        false -> case (not al_truthy(ets_valid_keys_p(Keys))) of
            true -> nil;
            false -> N = etstable_n_shards(Tbl),
            Svec = etstable_shard_vec(Tbl),
            Me = self(),
            Ref = ets_fresh_ref(),
            Dl = ets_deadline(),
            case (N =:= 1) of
                true ->
                    Sh = al_at(Svec, 0),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> nil;
                        false ->
                            (Sh ! {etscmdgetmany, Keys, Me, Ref, Dl}),
                            ets_await_reads(1, Ref, Dl, #{})
                    end;
                false ->
                    Groups = ets_group_keys(Keys, N, etstable_seed(Tbl), al_vec(lists:duplicate(N, nil))),
                    Sent = ets_send_reads(Svec, Groups, 0, N, Me, Ref, Dl, 0),
                    case (Sent < 0) of
                        true -> nil;
                        false -> ets_await_reads(Sent, Ref, Dl, #{})
                    end
            end
        end
    end.

%% Write independently across shards in parallel; last duplicate wins. Failure may leave partial writes.
% !caps: (!io !actors)
% -spec ets_put_many(etstable(), list({string(), string()})) -> boolean().
ets_put_many(Tbl, Entries) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> true;
        false -> case (not al_truthy(ets_valid_entries_p(Entries))) of
            true -> nil;
            false -> N = etstable_n_shards(Tbl),
            Svec = etstable_shard_vec(Tbl),
            Me = self(),
            Ref = ets_fresh_ref(),
            Dl = ets_deadline(),
            case (N =:= 1) of
                true ->
                    Sh = al_at(Svec, 0),
                    case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                        true -> nil;
                        false ->
                            (Sh ! {etscmdputmany, Entries, Me, Ref, Dl}),
                            ets_await_writes(1, Ref, Dl)
                    end;
                false ->
                    Groups = ets_group_entries(Entries, N, etstable_seed(Tbl), al_vec(lists:duplicate(N, nil))),
                    Sent = ets_send_writes(Svec, Groups, 0, N, Me, Ref, Dl, 0),
                    case (Sent < 0) of
                        true -> nil;
                        false -> ets_await_writes(Sent, Ref, Dl)
                    end
            end
        end
    end.

%% Fan out an integer query (kind 0 = size, 1 = expire-now) across all live string shards in parallel.
% local
% !caps: !actors
% -spec ets_fanout_int(list(pid()), integer(), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
ets_fanout_int(Svec, I, N, Kind, Me, Ref, Dl, Sent) ->
    case (I >= N) of
        true -> Sent;
        false ->
            Sh = al_at(Svec, I),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> ets_fanout_int(Svec, al_wrap((I + 1)), N, Kind, Me, Ref, Dl, Sent);
                false ->
                    (Sh ! case (Kind =:= 0) of
    true -> {etscmdsize, Me, Ref, Dl};
    false -> {etscmdexpirenow, Me, Ref, Dl}
end),
                    ets_fanout_int(Svec, al_wrap((I + 1)), N, Kind, Me, Ref, Dl, al_wrap((Sent + 1)))
            end
    end.

%% Collect and sum n EtsReplyInt responses, discarding stale EtsReply* messages inline.
% local
% !caps: (!io !actors)
% -spec ets_await_sum(integer(), integer(), integer(), integer()) -> integer().
ets_await_sum(N, Ref, Dl, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            receive
                {etsreplyint, R2, Val} -> case (R2 =:= Ref) of
                    true -> ets_await_sum(al_wrap((N - 1)), Ref, Dl, al_wrap((Acc + Val)));
                    false -> ets_await_sum(N, Ref, Dl, Acc)
                end;
                {etsreplyok, R2_1} -> case (R2_1 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_sum(N, Ref, Dl, Acc)
                end;
                {etsreplyval, R2_2, _} -> case (R2_2 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_sum(N, Ref, Dl, Acc)
                end;
                {etsreplybool, R2_3, _} -> case (R2_3 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_sum(N, Ref, Dl, Acc)
                end;
                {etsreplykeys, R2_4, _} -> case (R2_4 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_sum(N, Ref, Dl, Acc)
                end;
                {etsreplymany, R2_5, _} -> case (R2_5 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_sum(N, Ref, Dl, Acc)
                end;
                {etsreplyerr, R2_6, _} -> case (R2_6 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_sum(N, Ref, Dl, Acc)
                end
            after ets_batch_wait(Dl) ->
                Acc
            end
    end.

%% Return the total number of live entries across all string shards via 1-RTT parallel fan-out.
% !caps: (!io !actors)
% -spec ets_size(etstable()) -> integer().
ets_size(Tbl) ->
    Me = self(),
    Ref = ets_fresh_ref(),
    Dl = ets_deadline(),
    Sent = ets_fanout_int(etstable_shard_vec(Tbl), 0, etstable_n_shards(Tbl), 0, Me, Ref, Dl, 0),
    case (Sent =< 0) of
        true -> 0;
        false -> ets_await_sum(Sent, Ref, Dl, 0)
    end.

%% Advance every live string shard's timing wheel to now and return total expired entries evicted.
% !caps: (!io !actors)
% -spec ets_expire_now(etstable()) -> integer().
ets_expire_now(Tbl) ->
    Me = self(),
    Ref = ets_fresh_ref(),
    Dl = ets_deadline(),
    Sent = ets_fanout_int(etstable_shard_vec(Tbl), 0, etstable_n_shards(Tbl), 1, Me, Ref, Dl, 0),
    case (Sent =< 0) of
        true -> 0;
        false -> ets_await_sum(Sent, Ref, Dl, 0)
    end.

%% Fan out EtsCmdKeys across all live string shards in parallel.
% local
% !caps: !actors
% -spec ets_fanout_keys(list(pid()), integer(), integer(), pid(), integer(), integer(), integer()) -> integer().
ets_fanout_keys(Svec, I, N, Me, Ref, Dl, Sent) ->
    case (I >= N) of
        true -> Sent;
        false ->
            Sh = al_at(Svec, I),
            case (not al_truthy(a___acr_rt_pid_alive(Sh))) of
                true -> ets_fanout_keys(Svec, al_wrap((I + 1)), N, Me, Ref, Dl, Sent);
                false ->
                    (Sh ! {etscmdkeys, Me, Ref, Dl}),
                    ets_fanout_keys(Svec, al_wrap((I + 1)), N, Me, Ref, Dl, al_wrap((Sent + 1)))
            end
    end.

%% Prepend every element of ks onto acc in O(len ks) without intermediate list copies.
% local
% -spec ets_prepend_keys(list(string()), list(string())) -> list(string()).
ets_prepend_keys(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> ets_prepend_keys(al_cdr(Ks), al_cons(al_car(Ks), Acc))
    end.

%% Collect n EtsReplyKeys responses in parallel, discarding stale EtsReply* messages inline.
% local
% !caps: (!io !actors)
% -spec ets_await_keys(integer(), integer(), integer(), list(string())) -> list(string()).
ets_await_keys(N, Ref, Dl, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            receive
                {etsreplykeys, R2, Ks} -> case (R2 =:= Ref) of
                    true -> ets_await_keys(al_wrap((N - 1)), Ref, Dl, ets_prepend_keys(Ks, Acc));
                    false -> ets_await_keys(N, Ref, Dl, Acc)
                end;
                {etsreplyok, R2_1} -> case (R2_1 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_keys(N, Ref, Dl, Acc)
                end;
                {etsreplyval, R2_2, _} -> case (R2_2 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_keys(N, Ref, Dl, Acc)
                end;
                {etsreplybool, R2_3, _} -> case (R2_3 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_keys(N, Ref, Dl, Acc)
                end;
                {etsreplyint, R2_4, _} -> case (R2_4 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_keys(N, Ref, Dl, Acc)
                end;
                {etsreplymany, R2_5, _} -> case (R2_5 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_keys(N, Ref, Dl, Acc)
                end;
                {etsreplyerr, R2_6, _} -> case (R2_6 =:= Ref) of
                    true -> Acc;
                    false -> ets_await_keys(N, Ref, Dl, Acc)
                end
            after ets_batch_wait(Dl) ->
                Acc
            end
    end.

%% Collect all live string keys across all shards via 1-RTT parallel fan-out.
% !caps: (!io !actors)
% -spec ets_keys(etstable()) -> list(string()).
ets_keys(Tbl) ->
    Me = self(),
    Ref = ets_fresh_ref(),
    Dl = ets_deadline(),
    Sent = ets_fanout_keys(etstable_shard_vec(Tbl), 0, etstable_n_shards(Tbl), Me, Ref, Dl, 0),
    case (Sent =< 0) of
        true -> nil;
        false -> ets_await_keys(Sent, Ref, Dl, nil)
    end.

%% Send stop signal to each string shard actor.
% local
% !caps: !actors
% -spec ets_stop_vec(list(pid()), integer(), integer()) -> boolean().
ets_stop_vec(Svec, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            (al_at(Svec, I) ! {etscmdstop}),
            ets_stop_vec(Svec, al_wrap((I + 1)), N)
    end.

%% Delete the entire string ETS table by stopping every shard actor asynchronously.
% !caps: !actors
% -spec ets_delete_table(etstable()) -> boolean().
ets_delete_table(Tbl) ->
    ets_stop_vec(etstable_shard_vec(Tbl), 0, etstable_n_shards(Tbl)).

%% Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
% !caps: (!io !actors)
% -spec ets_i64_new_cap(integer(), integer()) -> etsi64table().
ets_i64_new_cap(NShards, InitShardCap) ->
    acr_ets_i64:ets_i64_new_cap(NShards, InitShardCap).

%% Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
% !caps: (!io !actors)
% -spec ets_i64_new(integer()) -> etsi64table().
ets_i64_new(NShards) ->
    acr_ets_i64:ets_i64_new(NShards).

%% Insert or update a persistent i64 key-value pair (cancels any prior TTL).
% !caps: (!io !actors)
% -spec ets_i64_put(etsi64table(), integer(), integer()) -> boolean().
ets_i64_put(Tbl, Key, Val) ->
    acr_ets_i64:ets_i64_put(Tbl, Key, Val).

%% Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
% !caps: (!io !actors)
% -spec ets_i64_put_ttl(etsi64table(), integer(), integer(), integer()) -> boolean().
ets_i64_put_ttl(Tbl, Key, Val, TtlMs) ->
    acr_ets_i64:ets_i64_put_ttl(Tbl, Key, Val, TtlMs).

%% Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
% !caps: (!io !actors)
% -spec ets_i64_get(etsi64table(), integer()) -> integer() | nil.
ets_i64_get(Tbl, Key) ->
    acr_ets_i64:ets_i64_get(Tbl, Key).

%% Check whether a live i64 key exists in the packed table.
% !caps: (!io !actors)
% -spec ets_i64_has(etsi64table(), integer()) -> boolean().
ets_i64_has(Tbl, Key) ->
    acr_ets_i64:ets_i64_has(Tbl, Key).

%% Delete an i64 key via backward-shift deletion with hysteresis auto-shrink.
% !caps: (!io !actors)
% -spec ets_i64_del(etsi64table(), integer()) -> boolean().
ets_i64_del(Tbl, Key) ->
    acr_ets_i64:ets_i64_del(Tbl, Key).

%% Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
% !caps: (!io !actors)
% -spec ets_i64_ttl(etsi64table(), integer()) -> integer().
ets_i64_ttl(Tbl, Key) ->
    acr_ets_i64:ets_i64_ttl(Tbl, Key).

%% Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
% !caps: (!io !actors)
% -spec ets_i64_incr(etsi64table(), integer(), integer()) -> integer() | nil.
ets_i64_incr(Tbl, Key, Delta) ->
    acr_ets_i64:ets_i64_incr(Tbl, Key, Delta).

%% Write packed i64-vec (keys, vals) across shards in parallel via O(N) chunked scatter.
% !caps: (!io !actors)
% -spec ets_i64_put_many(etsi64table(), list(integer()), list(integer())) -> boolean().
ets_i64_put_many(Tbl, Keys, Vals) ->
    acr_ets_i64:ets_i64_put_many(Tbl, Keys, Vals).

%% Read packed i64-vec keys across shards in parallel via O(N) chunked scatter.
% !caps: (!io !actors)
% -spec ets_i64_get_many(etsi64table(), list(integer())) -> {list(integer()), list(integer())} | nil.
ets_i64_get_many(Tbl, Keys) ->
    acr_ets_i64:ets_i64_get_many(Tbl, Keys).

%% Return the total number of live entries across all packed i64 shards via 1-RTT fan-out.
% !caps: (!io !actors)
% -spec ets_i64_size(etsi64table()) -> integer().
ets_i64_size(Tbl) ->
    acr_ets_i64:ets_i64_size(Tbl).

%% Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
% !caps: (!io !actors)
% -spec ets_i64_expire_now(etsi64table()) -> integer().
ets_i64_expire_now(Tbl) ->
    acr_ets_i64:ets_i64_expire_now(Tbl).

%% Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
% !caps: !actors
% -spec ets_i64_delete_table(etsi64table()) -> boolean().
ets_i64_delete_table(Tbl) ->
    acr_ets_i64:ets_i64_delete_table(Tbl).

%% Self-check: stale EtsReply* / EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
% !caps: (!io !actors)
% -spec ets_self_check_stale() -> boolean().
ets_self_check_stale() ->
    MeS = self(),
    MeT = self(),
    St = ets_new(2),
    ets_put(St, "k", "real"),
    (MeT ! 'keep-str'),
    (MeS ! {etsreplyval, 1, "stale-1"}),
    (MeS ! {etsreplyok, 2}),
    G1 = (ets_get(St, "k") =:= "real"),
    Kept = receive
        'keep-str' -> true
    after 500 ->
        nil
    end,
    ets_delete_table(St),
    case al_truthy(G1) of
        true ->
            case al_truthy(Kept) of true -> acr_ets_i64:i64_self_check_stale(); false -> nil end;
        false -> nil
    end.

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

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

