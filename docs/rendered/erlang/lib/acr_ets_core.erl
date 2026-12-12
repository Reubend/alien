% [Alien pure view (erlang) | 168 fns, 0 structs | 0 effectful]
-module(acr_ets_core).
-export([ets_fx_max/0, ets_fx_min/0, ets_parse_fixnum/1, ets_counter_add/2, ets_i64_checked_add/2, splitmix61_seeded/2, splitmix61/1, fastrange60/2, hash_str60_seeded/2, hash_str60/1, hash_str31/1, ets_shard_idx_str_seeded/3, ets_shard_idx_str/2, ets_shard_idx_i64_seeded/3, ets_shard_idx_i64/2, ets_pow2_cap/2, i64t_new_seeded/2, i64t_new/1, i64t_cap/1, i64t_mask/1, i64t_size/1, i64t_has0/1, i64t_val0/1, i64t_nid0/1, i64t_set_nid0/2, i64t_ret0/1, i64t_seed/1, i64t_needs_grow_p/1, i64t_can_grow_p/1, i64t_should_shrink_p/1, i64t_shrink_target/1, i64t_find_slot/2, i64t_get/2, i64t_has/2, i64t_resize_copy/2, i64t_grow_copy/1, i64t_remap_tnodes/6, i64t_remap_wheel/6, i64t_put_no_grow/3, i64t_put/3, i64t_shift_wheel/4, i64t_shift_tnodes/3, i64t_del_slot/2, i64t_del_zero/1, i64t_del/2, i64t_keys/1, strt_side_thresh/0, strt_new_meta_seeded/3, strt_new_meta/1, strt_new_slab/1, strt_cap/1, strt_mask/1, strt_size/1, strt_used/1, strt_live/1, strt_seed/1, strt_init_slab/1, strt_big_len/1, strt_big_live/1, strt_bfree_len/1, strt_needs_grow_p/1, strt_can_grow_meta_p/1, strt_can_fit_slab_p/3, strt_can_alloc_big_p/1, strt_should_shrink_meta_p/1, strt_shrink_meta_target/1, strt_should_shrink_slab_p/2, strt_should_reset_bigs_p/2, strt_entry_need/2, strt_slot_entry_bytes/3, strt_slot_side_vid/3, strt_find_slot/4, strt_slot_val_at/4, strt_get/5, strt_has/4, strt_slot_inplace_ok_p/3, strt_write_slab_val_inplace/4, strt_meta_update_inplace/4, strt_slab_fits_p/3, strt_slab_should_compact_p/3, strt_slab_target_cap/1, strt_compact_slab/3, strt_shrink_slab/2, strt_compact_meta/2, strt_grow_slab/3, strt_write_slab_entry/4, strt_write_slab_side_entry/4, strt_meta_write_slot/9, strt_meta_write_side_slot/8, strt_meta_alloc_big/2, strt_meta_free_big/1, strt_meta_reset_bigs/1, strt_grow_bigs/1, strt_grow_bfree/3, strt_meta_resize_copy/2, strt_meta_grow_copy/1, strt_remap_tnodes/6, strt_remap_wheel/6, strt_shift_wheel/4, strt_shift_tnodes/3, strt_del_slot/3, strt_keys/2, strt_read_many/5]).

% module acr_ets_core

%% Largest 61-bit signed fixnum (2^60 - 1).
% -spec ets_fx_max() -> integer().
ets_fx_max() ->
    1152921504606846975.

%% Smallest 61-bit signed fixnum (-2^60).
% -spec ets_fx_min() -> integer().
ets_fx_min() ->
    -1152921504606846976.

%% Accumulate decimal digits with fixnum-only overflow check before each step; nil on bad input.
% local
% -spec parse_digits(string(), integer(), integer(), integer()) -> integer() | nil.
parse_digits(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            B = al_at(S, I),
            case ((B < 48) orelse (B > 57)) of
                true -> nil;
                false ->
                    D = al_wrap((B - 48)),
                    case (Acc > al_wrap(al_div(al_wrap((ets_fx_max() - D)), 10))) of
                        true -> nil;
                        false -> parse_digits(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end
            end
    end.

%% Parse an optionally negative decimal string into a 61-bit fixnum, or nil if invalid/out of range.
% -spec ets_parse_fixnum(string()) -> integer() | nil.
ets_parse_fixnum(S) ->
    N = al_len(S),
    Neg = ((N > 0) andalso (al_at(S, 0) =:= 45)),
    Start = case al_truthy(Neg) of
        true -> 1;
        false -> 0
    end,
    case (Start >= N) of
        true -> nil;
        false -> case (S =:= "-1152921504606846976") of
            true -> ets_fx_min();
            false -> Mag = parse_digits(S, Start, N, 0),
            case (Mag =:= nil orelse Mag =:= []) of
                true -> nil;
                false -> case al_truthy(Neg) of
                    true -> al_wrap((0 - Mag));
                    false -> Mag
                end
            end
        end
    end.

%% Add delta to optional decimal counter text without wrap; returns new i64 or 'badarg/'overflow.
% -spec ets_counter_add(string() | nil, integer()) -> integer() | atom().
ets_counter_add(CurText, Delta) ->
    Cur = case (CurText =:= nil orelse CurText =:= []) of
        true -> 0;
        false -> ets_parse_fixnum(CurText)
    end,
    case (Cur =:= nil orelse Cur =:= []) of
        true -> badarg;
        false -> case ((Delta > 0) andalso (Cur > al_wrap((ets_fx_max() - Delta)))) of
            true -> overflow;
            false -> case ((Delta < 0) andalso (Cur < al_wrap((ets_fx_min() - Delta)))) of
                true -> overflow;
                false -> al_wrap((Cur + Delta))
            end
        end
    end.

%% Checked fixnum addition returning nil on 61-bit overflow instead of wrapping.
% -spec ets_i64_checked_add(integer(), integer()) -> integer() | nil.
ets_i64_checked_add(Cur, Delta) ->
    case ((Delta > 0) andalso (Cur > al_wrap((ets_fx_max() - Delta)))) of
        true -> nil;
        false -> case ((Delta < 0) andalso (Cur < al_wrap((ets_fx_min() - Delta)))) of
            true -> nil;
            false -> al_wrap((Cur + Delta))
        end
    end.

%% Keyed 2-round 61-bit SplitMix permutation (XOR-keyed before both rounds to resist HashDoS).
% -spec splitmix61_seeded(integer(), integer()) -> integer().
splitmix61_seeded(X, Seed) ->
    M = 1152921504606846975,
    S = al_wrap(((X bxor Seed) + 712545724962285505)),
    A = ((S bxor (S bsr 30)) band M),
    B = (al_wrap((A * 1105712113983612345)) band M),
    C = (al_wrap((((B bxor (B bsr 27)) bxor Seed) * 346858237876965867)) band M),
    (C bxor (C bsr 31)).

%% Unseeded 2-round 61-bit SplitMix hash in [0, 2^60 - 1] for deterministic standalone callers.
% -spec splitmix61(integer()) -> integer().
splitmix61(X) ->
    splitmix61_seeded(X, 0).

%% Map non-negative 60-bit hash h60 uniformly into [0, n - 1] via single-multiply Lemire fastrange.
% -spec fastrange60(integer(), integer()) -> integer().
fastrange60(H60, N) ->
    fxmulhi(H60, N).

%% Keyed allocation-free 60-bit string hash: inline word loads for <= 8 B, seeded XXH32 for > 8 B.
% -spec hash_str60_seeded(string(), integer()) -> integer().
hash_str60_seeded(S, Seed) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> splitmix61_seeded(0, Seed);
        false -> case (N =< 3) of
            true -> W = (al_at(S, 0) bor (al_wrap((al_at(S, (N bsr 1)) bsl 8)) bor (al_wrap((al_at(S, al_wrap((N - 1))) bsl 16)) bor al_wrap((N bsl 24))))),
            splitmix61_seeded(W, Seed);
            false -> case (N =< 8) of
                true -> M = 1152921504606846975,
                Lo = (bytes_u32_at(S, 0) bxor Seed),
                Hi = (bytes_u32_at(S, al_wrap((N - 4))) bxor (Seed bsr 17)),
                A = (al_wrap((al_wrap((Lo + al_wrap((N bsl 32)))) * 1105712113983612345)) band M),
                B = (al_wrap((((A bxor (A bsr 27)) bxor Hi) * 346858237876965867)) band M),
                (B bxor (B bsr 31));
                false -> S32 = ((Seed bxor 2654435761) band 4294967295),
                splitmix61_seeded((bytes_xxh32(S, 0, N, S32) bor al_wrap((N bsl 32))), Seed)
            end
        end
    end.

%% Unseeded 60-bit string hash for deterministic standalone callers.
% -spec hash_str60(string()) -> integer().
hash_str60(S) ->
    hash_str60_seeded(S, 0).

%% Extract a non-zero positive 31-bit hash tag in [1, 2^31 - 1] from a 60-bit hash (0 = empty).
% -spec hash_str31(integer()) -> integer().
hash_str31(H60) ->
    H = (H60 band 2147483647),
    case (H =:= 0) of
        true -> 1;
        false -> H
    end.

%% Keyed shard index in [0, n-shards - 1] for a string key using top hash bits via fastrange.
% -spec ets_shard_idx_str_seeded(string(), integer(), integer()) -> integer().
ets_shard_idx_str_seeded(Key, NShards, Seed) ->
    case (NShards =< 1) of
        true -> 0;
        false -> fastrange60(hash_str60_seeded(Key, Seed), NShards)
    end.

%% Unseeded shard index in [0, n-shards - 1] for a string key.
% -spec ets_shard_idx_str(string(), integer()) -> integer().
ets_shard_idx_str(Key, NShards) ->
    ets_shard_idx_str_seeded(Key, NShards, 0).

%% Keyed shard index in [0, n-shards - 1] for an i64 key using top hash bits via fastrange.
% -spec ets_shard_idx_i64_seeded(integer(), integer(), integer()) -> integer().
ets_shard_idx_i64_seeded(Key, NShards, Seed) ->
    case (NShards =< 1) of
        true -> 0;
        false -> fastrange60(splitmix61_seeded(Key, Seed), NShards)
    end.

%% Unseeded shard index in [0, n-shards - 1] for an i64 key.
% -spec ets_shard_idx_i64(integer(), integer()) -> integer().
ets_shard_idx_i64(Key, NShards) ->
    ets_shard_idx_i64_seeded(Key, NShards, 0).

%% Round n up to a power of two within [16, max-cap], capping at 2^59 so left-shift never wraps 61-bit fixnums.
% local
% -spec pow2_loop(integer(), integer(), integer()) -> integer().
pow2_loop(N, P, MaxCap) ->
    case ((P >= N) orelse (P >= MaxCap) orelse (P >= 576460752303423488)) of
        true -> P;
        false -> pow2_loop(N, al_wrap((P bsl 1)), MaxCap)
    end.

%% Compute a valid power-of-two table capacity in [16, min(max-cap, 2^59)].
% -spec ets_pow2_cap(integer(), integer()) -> integer().
ets_pow2_cap(N, MaxCap) ->
    Hi = case (MaxCap < 16) of
        true -> 16;
        false -> case (MaxCap > 576460752303423488) of
            true -> 576460752303423488;
            false -> MaxCap
        end
    end,
    pow2_loop(
        case (N < 16) of
            true -> 16;
            false -> N
        end,
        16,
        Hi
    ).

%% Round non-negative byte size n up to a 64-byte cache-line multiple.
% local
% -spec align64(integer()) -> integer().
align64(N) ->
    al_wrap(((al_wrap((N + 63)) bsr 6) bsl 6)).

%% True iff cyclic backward-shift must move slot cur into hole given home bucket home.
% local
% -spec shift_needed_p(integer(), integer(), integer(), integer()) -> boolean().
shift_needed_p(Hole, Cur, Home, Mask) ->
    ((al_wrap((Hole - Home)) band Mask) < (al_wrap((Cur - Home)) band Mask)).

%% Header offset: slot capacity (power of two).
% local
% -spec it_off_cap() -> integer().
it_off_cap() ->
    0.

%% Header offset: slot bitmask (cap - 1).
% local
% -spec it_off_mask() -> integer().
it_off_mask() ->
    1.

%% Header offset: live entry count (including key 0 when present).
% local
% -spec it_off_cnt() -> integer().
it_off_cnt() ->
    2.

%% Header offset: 1 iff key 0 is stored, else 0.
% local
% -spec it_off_has0() -> integer().
it_off_has0() ->
    3.

%% Header offset: stored value for key 0.
% local
% -spec it_off_val0() -> integer().
it_off_val0() ->
    4.

%% Header offset: timing-wheel node id for key 0 (-1 if none).
% local
% -spec it_off_nid0() -> integer().
it_off_nid0() ->
    5.

%% Header offset: scratch return slot 0.
% local
% -spec it_off_ret0() -> integer().
it_off_ret0() ->
    6.

%% Header offset: per-table 60-bit HashDoS seed.
% local
% -spec it_off_seed() -> integer().
it_off_seed() ->
    7.

%% Header offset: minimum initial capacity floor preserved across shrink.
% local
% -spec it_off_icap() -> integer().
it_off_icap() ->
    8.

%% Arena offset: start of interleaved [key, val] slots.
% local
% -spec it_off_slots() -> integer().
it_off_slots() ->
    10.

%% Hard maximum slot count for packed i64 tables (10 + 2*8388608 <= 33554432).
% local
% -spec it_max_cap() -> integer().
it_max_cap() ->
    8388608.

%% Allocate a fresh keyed packed i64->i64 table with power-of-two capacity >= init-cap and HashDoS seed.
% !unique: -> !i64-vec
% -spec i64t_new_seeded(integer(), integer()) -> list(integer()).
i64t_new_seeded(InitCap, Seed) ->
    Cap = ets_pow2_cap(InitCap, it_max_cap()),
    V = al_vec(lists:duplicate(al_wrap((it_off_slots() + al_wrap((Cap bsl 1)))), 0)),
    i64_vec_set(
        i64_vec_set(
            i64_vec_set(
                i64_vec_set(i64_vec_set(V, it_off_cap(), Cap), it_off_mask(), al_wrap((Cap - 1))),
                it_off_nid0(),
                -1
            ),
            it_off_seed(),
            Seed
        ),
        it_off_icap(),
        Cap
    ).

%% Allocate a fresh unseeded packed i64->i64 table (seed = 0) for deterministic standalone callers.
% !unique: -> !i64-vec
% -spec i64t_new(integer()) -> list(integer()).
i64t_new(InitCap) ->
    i64t_new_seeded(InitCap, 0).

%% Read table slot capacity (power of two).
% &borrow: Tab: &i64-vec
% -spec i64t_cap(list(integer())) -> integer().
i64t_cap(Tab) ->
    al_at(Tab, it_off_cap()).

%% Read table slot bitmask (cap - 1).
% &borrow: Tab: &i64-vec
% -spec i64t_mask(list(integer())) -> integer().
i64t_mask(Tab) ->
    al_at(Tab, it_off_mask()).

%% Read total live entry count (including key 0 when present).
% &borrow: Tab: &i64-vec
% -spec i64t_size(list(integer())) -> integer().
i64t_size(Tab) ->
    al_at(Tab, it_off_cnt()).

%% Return 1 if key 0 is currently stored, else 0.
% &borrow: Tab: &i64-vec
% -spec i64t_has0(list(integer())) -> integer().
i64t_has0(Tab) ->
    al_at(Tab, it_off_has0()).

%% Read stored value for key 0 (valid when i64t-has0 is 1).
% &borrow: Tab: &i64-vec
% -spec i64t_val0(list(integer())) -> integer().
i64t_val0(Tab) ->
    al_at(Tab, it_off_val0()).

%% Read timing-wheel node id for key 0 (-1 if persistent or absent).
% &borrow: Tab: &i64-vec
% -spec i64t_nid0(list(integer())) -> integer().
i64t_nid0(Tab) ->
    al_at(Tab, it_off_nid0()).

%% Update timing-wheel node id for key 0 in place.
% !unique: Tab: !i64-vec, -> !i64-vec
% -spec i64t_set_nid0(list(integer()), integer()) -> list(integer()).
i64t_set_nid0(Tab, Nid) ->
    i64_vec_set(Tab, it_off_nid0(), Nid).

%% Read scratch return slot 0 from the last mutation.
% &borrow: Tab: &i64-vec
% -spec i64t_ret0(list(integer())) -> integer().
i64t_ret0(Tab) ->
    al_at(Tab, it_off_ret0()).

%% Read the 60-bit per-table HashDoS seed stored in tab.
% &borrow: Tab: &i64-vec
% -spec i64t_seed(list(integer())) -> integer().
i64t_seed(Tab) ->
    al_at(Tab, it_off_seed()).

%% True when inserting a brand-new nonzero key would reach the 75% load threshold.
% &borrow: Tab: &i64-vec
% -spec i64t_needs_grow_p(list(integer())) -> boolean().
i64t_needs_grow_p(Tab) ->
    Nzc = al_wrap((al_at(Tab, it_off_cnt()) - al_at(Tab, it_off_has0()))),
    Cap = al_at(Tab, it_off_cap()),
    (al_wrap((al_wrap((Nzc + 1)) bsl 2)) >= al_wrap((Cap * 3))).

%% True iff tab can double its slot capacity without exceeding the 8,388,608-slot cap.
% &borrow: Tab: &i64-vec
% -spec i64t_can_grow_p(list(integer())) -> boolean().
i64t_can_grow_p(Tab) ->
    (al_at(Tab, it_off_cap()) < it_max_cap()).

%% True when load falls to <= 12.5% (or empty) above the initial floor, warranting a hysteresis-safe shrink.
% &borrow: Tab: &i64-vec
% -spec i64t_should_shrink_p(list(integer())) -> boolean().
i64t_should_shrink_p(Tab) ->
    Cap = al_at(Tab, it_off_cap()),
    Icap = al_at(Tab, it_off_icap()),
    Nzc = al_wrap((al_at(Tab, it_off_cnt()) - al_at(Tab, it_off_has0()))),
    ((Cap > Icap) andalso ((Nzc =:= 0) orelse ((Cap >= 64) andalso (al_wrap((Nzc bsl 3)) =< Cap)))).

%% Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
% &borrow: Tab: &i64-vec
% -spec i64t_shrink_target(list(integer())) -> integer().
i64t_shrink_target(Tab) ->
    Icap = al_at(Tab, it_off_icap()),
    Nzc = al_wrap((al_at(Tab, it_off_cnt()) - al_at(Tab, it_off_has0()))),
    Need = al_wrap((Nzc bsl 2)),
    P = ets_pow2_cap(
        case (Need < 16) of
            true -> 16;
            false -> Need
        end,
        it_max_cap()
    ),
    case (P < Icap) of
        true -> Icap;
        false -> P
    end.

%% Linear probe for nonzero key: returns slot >= 0 on hit or -(empty_slot + 1) < 0 on miss.
% local
% &borrow: Tab: &i64-vec
% -spec i64t_probe(list(integer()), integer(), integer(), integer()) -> integer().
i64t_probe(Tab, Key, Slot, Mask) ->
    K = al_at(Tab, al_wrap((it_off_slots() + al_wrap((Slot bsl 1))))),
    case (K =:= Key) of
        true -> Slot;
        false -> case (K =:= 0) of
            true -> al_wrap((-1 - Slot));
            false -> i64t_probe(Tab, Key, (al_wrap((Slot + 1)) band Mask), Mask)
        end
    end.

%% Locate key: -2 if key == 0 and present, >= 0 for nonzero hit slot, -1 if absent.
% &borrow: Tab: &i64-vec
% -spec i64t_find_slot(list(integer()), integer()) -> integer().
i64t_find_slot(Tab, Key) ->
    case (Key =:= 0) of
        true ->
            case (al_at(Tab, it_off_has0()) =:= 1) of
                true -> -2;
                false -> -1
            end;
        false ->
            Mask = al_at(Tab, it_off_mask()),
            Seed = al_at(Tab, it_off_seed()),
            R = i64t_probe(Tab, Key, (splitmix61_seeded(Key, Seed) band Mask), Mask),
            case (R >= 0) of
                true -> R;
                false -> -1
            end
    end.

%% Retrieve value for key in O(1), or nil if absent.
% &borrow: Tab: &i64-vec
% -spec i64t_get(list(integer()), integer()) -> integer() | nil.
i64t_get(Tab, Key) ->
    case (Key =:= 0) of
        true ->
            case (al_at(Tab, it_off_has0()) =:= 1) of
                true -> al_at(Tab, it_off_val0());
                false -> nil
            end;
        false ->
            Mask = al_at(Tab, it_off_mask()),
            Seed = al_at(Tab, it_off_seed()),
            R = i64t_probe(Tab, Key, (splitmix61_seeded(Key, Seed) band Mask), Mask),
            case (R >= 0) of
                true -> al_at(Tab, al_wrap((al_wrap((it_off_slots() + al_wrap((R bsl 1)))) + 1)));
                false -> nil
            end
    end.

%% Return t iff key is currently stored in tab.
% &borrow: Tab: &i64-vec
% -spec i64t_has(list(integer()), integer()) -> boolean().
i64t_has(Tab, Key) ->
    (not (i64t_find_slot(Tab, Key) =:= -1)).

%% Insert a distinct nonzero (key, val) pair into an empty slot during table resize.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% -spec i64t_rehash_insert(list(integer()), integer(), integer(), integer(), integer()) -> list(integer()).
i64t_rehash_insert(Dst, Key, Val, Slot, Mask) ->
    Off = al_wrap((it_off_slots() + al_wrap((Slot bsl 1)))),
    case (al_at(Dst, Off) =:= 0) of
        true -> i64_vec_set(i64_vec_set(Dst, Off, Key), al_wrap((Off + 1)), Val);
        false -> i64t_rehash_insert(Dst, Key, Val, (al_wrap((Slot + 1)) band Mask), Mask)
    end.

%% Scan old slots [i..old-cap) and rehash all nonzero entries into dst under seed.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% &borrow: Old: &i64-vec
% -spec i64t_resize_loop(list(integer()), list(integer()), integer(), integer(), integer(), integer()) -> list(integer()).
i64t_resize_loop(Old, Dst, I, OldCap, Nmask, Seed) ->
    case (I >= OldCap) of
        true -> Dst;
        false ->
            Off = al_wrap((it_off_slots() + al_wrap((I bsl 1)))),
            K = al_at(Old, Off),
            case (K =:= 0) of
                true -> i64t_resize_loop(Old, Dst, al_wrap((I + 1)), OldCap, Nmask, Seed);
                false ->
                    V = al_at(Old, al_wrap((Off + 1))),
                    i64t_resize_loop(
                        Old,
                        i64t_rehash_insert(Dst, K, V, (splitmix61_seeded(K, Seed) band Nmask), Nmask),
                        al_wrap((I + 1)),
                        OldCap,
                        Nmask,
                        Seed
                    )
            end
    end.

%% Allocate a table of capacity ncap and rehash all entries from old (preserving key 0, seed, init-cap).
% !unique: -> !i64-vec
% &borrow: Old: &i64-vec
% -spec i64t_resize_copy(list(integer()), integer()) -> list(integer()).
i64t_resize_copy(Old, Ncap) ->
    case (Ncap > it_max_cap()) of
        true -> error("acr_ets_core: i64 shard capacity exceeded");
        false ->
            Ocap = al_at(Old, it_off_cap()),
            Nmask = al_wrap((Ncap - 1)),
            Seed = al_at(Old, it_off_seed()),
            D0 = al_vec(lists:duplicate(al_wrap((it_off_slots() + al_wrap((Ncap bsl 1)))), 0)),
            D1 = i64_vec_set(
                i64_vec_set(i64_vec_set(D0, it_off_cap(), Ncap), it_off_mask(), Nmask),
                it_off_cnt(),
                al_at(Old, it_off_cnt())
            ),
            D2 = i64_vec_set(
                i64_vec_set(
                    i64_vec_set(
                        i64_vec_set(D1, it_off_has0(), al_at(Old, it_off_has0())),
                        it_off_val0(),
                        al_at(Old, it_off_val0())
                    ),
                    it_off_nid0(),
                    al_at(Old, it_off_nid0())
                ),
                it_off_seed(),
                Seed
            ),
            D3 = i64_vec_set(D2, it_off_icap(), al_at(Old, it_off_icap())),
            i64t_resize_loop(Old, D3, 0, Ocap, Nmask, Seed)
    end.

%% Allocate a 2x-capacity table and rehash all entries from borrowed old table.
% !unique: -> !i64-vec
% &borrow: Old: &i64-vec
% -spec i64t_grow_copy(list(integer())) -> list(integer()).
i64t_grow_copy(Old) ->
    Ocap = al_at(Old, it_off_cap()),
    case (Ocap >= it_max_cap()) of
        true -> error("acr_ets_core: i64 shard capacity exceeded");
        false -> i64t_resize_copy(Old, al_wrap((Ocap bsl 1)))
    end.

%% Remap TTL node back-index array from old table slots to resized ntab slots.
% !unique: Ntn: !i32-vec, -> !i32-vec
% &borrow: Old: &i64-vec, Ntab: &i64-vec, Otn: &i32-vec
% -spec i64t_remap_tnodes(list(integer()), list(integer()), list(integer()), list(integer()), integer(), integer()) -> list(integer()).
i64t_remap_tnodes(Old, Ntab, Otn, Ntn, I, Ocap) ->
    case (I >= Ocap) of
        true -> Ntn;
        false ->
            Nid = al_at(Otn, I),
            case (Nid < 0) of
                true -> i64t_remap_tnodes(Old, Ntab, Otn, Ntn, al_wrap((I + 1)), Ocap);
                false ->
                    K = al_at(Old, al_wrap((it_off_slots() + al_wrap((I bsl 1))))),
                    Ns = i64t_find_slot(Ntab, K),
                    i64t_remap_tnodes(
                        Old,
                        Ntab,
                        Otn,
                        case (Ns >= 0) of
                            true -> i32_vec_set(Ntn, Ns, Nid);
                            false -> Ntn
                        end,
                        al_wrap((I + 1)),
                        Ocap
                    )
            end
    end.

%% Remap timing-wheel ht-slot back-pointers from old table slots to resized ntab slots.
% !unique: W: !i64-vec, -> !i64-vec
% &borrow: Old: &i64-vec, Ntab: &i64-vec, Otn: &i32-vec
% -spec i64t_remap_wheel(list(integer()), list(integer()), list(integer()), list(integer()), integer(), integer()) -> list(integer()).
i64t_remap_wheel(Old, Ntab, Otn, W, I, Ocap) ->
    case (I >= Ocap) of
        true -> W;
        false ->
            Nid = al_at(Otn, I),
            case (Nid < 0) of
                true -> i64t_remap_wheel(Old, Ntab, Otn, W, al_wrap((I + 1)), Ocap);
                false ->
                    K = al_at(Old, al_wrap((it_off_slots() + al_wrap((I bsl 1))))),
                    Ns = i64t_find_slot(Ntab, K),
                    i64t_remap_wheel(
                        Old,
                        Ntab,
                        Otn,
                        case (Ns >= 0) of
                            true -> acr_ets_wheel:wheel_set_ht(W, Nid, Ns);
                            false -> W
                        end,
                        al_wrap((I + 1)),
                        Ocap
                    )
            end
    end.

%% Insert or update (key, val) assuming capacity already suffices; sets ret0=slot (-2 for key 0).
% !unique: Tab: !i64-vec, -> !i64-vec
% -spec i64t_put_no_grow(list(integer()), integer(), integer()) -> list(integer()).
i64t_put_no_grow(Tab, Key, Val) ->
    case (Key =:= 0) of
        true ->
            Was0 = al_at(Tab, it_off_has0()),
            Cnt = al_at(Tab, it_off_cnt()),
            T1 = i64_vec_set(
                i64_vec_set(i64_vec_set(Tab, it_off_has0(), 1), it_off_val0(), Val),
                it_off_cnt(),
                case (Was0 =:= 0) of
                    true -> al_wrap((Cnt + 1));
                    false -> Cnt
                end
            ),
            i64_vec_set(T1, it_off_ret0(), -2);
        false ->
            Mask = al_at(Tab, it_off_mask()),
            Seed = al_at(Tab, it_off_seed()),
            R = i64t_probe(Tab, Key, (splitmix61_seeded(Key, Seed) band Mask), Mask),
            case (R >= 0) of
                true ->
                    Off = al_wrap((it_off_slots() + al_wrap((R bsl 1)))),
                    i64_vec_set(i64_vec_set(Tab, al_wrap((Off + 1)), Val), it_off_ret0(), R);
                false ->
                    Slot = al_wrap((-1 - R)),
                    Off_1 = al_wrap((it_off_slots() + al_wrap((Slot bsl 1)))),
                    Cnt_1 = al_at(Tab, it_off_cnt()),
                    T1_1 = i64_vec_set(
                        i64_vec_set(i64_vec_set(Tab, Off_1, Key), al_wrap((Off_1 + 1)), Val),
                        it_off_cnt(),
                        al_wrap((Cnt_1 + 1))
                    ),
                    i64_vec_set(T1_1, it_off_ret0(), Slot)
            end
    end.

%% Insert or update (key, val) with automatic 2x growth at 75% load (no grow on update of existing key).
% !unique: Tab: !i64-vec, -> !i64-vec
% -spec i64t_put(list(integer()), integer(), integer()) -> list(integer()).
i64t_put(Tab, Key, Val) ->
    case ((not (Key =:= 0)) andalso al_truthy(i64t_needs_grow_p(Tab))) of
        true ->
            Hit = i64t_find_slot(Tab, Key),
            case (Hit >= 0) of
                true -> i64t_put_no_grow(Tab, Key, Val);
                false -> i64t_put_no_grow(i64t_grow_copy(Tab), Key, Val)
            end;
        false -> i64t_put_no_grow(Tab, Key, Val)
    end.

%% Pass 1 (TTL active): update timing-wheel ht-slot back-pointers along the backward-shift chain from hole.
% local
% !unique: W: !i64-vec, -> !i64-vec
% &borrow: Tab: &i64-vec, Tn: &i32-vec
% -spec i64t_shift_wheel_loop(list(integer()), list(integer()), list(integer()), integer(), integer(), integer(), integer()) -> list(integer()).
i64t_shift_wheel_loop(Tab, Tn, W, Mask, Seed, Hole, Cur) ->
    K = al_at(Tab, al_wrap((it_off_slots() + al_wrap((Cur bsl 1))))),
    case (K =:= 0) of
        true -> W;
        false ->
            Home = (splitmix61_seeded(K, Seed) band Mask),
            case al_truthy(shift_needed_p(Hole, Cur, Home, Mask)) of
                true ->
                    Nid = al_at(Tn, Cur),
                    W1 = case (Nid >= 0) of
                        true -> acr_ets_wheel:wheel_set_ht(W, Nid, Hole);
                        false -> W
                    end,
                    i64t_shift_wheel_loop(Tab, Tn, W1, Mask, Seed, Cur, (al_wrap((Cur + 1)) band Mask));
                false -> i64t_shift_wheel_loop(Tab, Tn, W, Mask, Seed, Hole, (al_wrap((Cur + 1)) band Mask))
            end
    end.

%% Update timing-wheel back-pointers prior to deleting slot hole from tab.
% !unique: W: !i64-vec, -> !i64-vec
% &borrow: Tab: &i64-vec, Tn: &i32-vec
% -spec i64t_shift_wheel(list(integer()), list(integer()), list(integer()), integer()) -> list(integer()).
i64t_shift_wheel(Tab, Tn, W, Hole) ->
    Mask = al_at(Tab, it_off_mask()),
    Seed = al_at(Tab, it_off_seed()),
    i64t_shift_wheel_loop(Tab, Tn, W, Mask, Seed, Hole, (al_wrap((Hole + 1)) band Mask)).

%% Pass 2 (TTL active): shift tnodes entries along the backward-shift chain and clear vacated tail to -1.
% local
% !unique: Tn: !i32-vec, -> !i32-vec
% &borrow: Tab: &i64-vec
% -spec i64t_shift_tn_loop(list(integer()), list(integer()), integer(), integer(), integer(), integer()) -> list(integer()).
i64t_shift_tn_loop(Tab, Tn, Mask, Seed, Hole, Cur) ->
    K = al_at(Tab, al_wrap((it_off_slots() + al_wrap((Cur bsl 1))))),
    case (K =:= 0) of
        true -> i32_vec_set(Tn, Hole, -1);
        false ->
            Home = (splitmix61_seeded(K, Seed) band Mask),
            case al_truthy(shift_needed_p(Hole, Cur, Home, Mask)) of
                true ->
                    Nid = al_at(Tn, Cur),
                    i64t_shift_tn_loop(Tab, i32_vec_set(Tn, Hole, Nid), Mask, Seed, Cur, (al_wrap((Cur + 1)) band Mask));
                false -> i64t_shift_tn_loop(Tab, Tn, Mask, Seed, Hole, (al_wrap((Cur + 1)) band Mask))
            end
    end.

%% Shift TTL node index side array prior to deleting slot hole from tab.
% !unique: Tn: !i32-vec, -> !i32-vec
% &borrow: Tab: &i64-vec
% -spec i64t_shift_tnodes(list(integer()), list(integer()), integer()) -> list(integer()).
i64t_shift_tnodes(Tab, Tn, Hole) ->
    Mask = al_at(Tab, it_off_mask()),
    Seed = al_at(Tab, it_off_seed()),
    i64t_shift_tn_loop(Tab, Tn, Mask, Seed, Hole, (al_wrap((Hole + 1)) band Mask)).

%% Pass 3: backward-shift [key, val] slots in tab and zero the vacated tail slot (0 tombstones).
% local
% !unique: Tab: !i64-vec, -> !i64-vec
% -spec i64t_shift_tab_loop(list(integer()), integer(), integer(), integer(), integer()) -> list(integer()).
i64t_shift_tab_loop(Tab, Mask, Seed, Hole, Cur) ->
    Coff = al_wrap((it_off_slots() + al_wrap((Cur bsl 1)))),
    K = al_at(Tab, Coff),
    case (K =:= 0) of
        true ->
            Hoff = al_wrap((it_off_slots() + al_wrap((Hole bsl 1)))),
            i64_vec_set(i64_vec_set(Tab, Hoff, 0), al_wrap((Hoff + 1)), 0);
        false ->
            Home = (splitmix61_seeded(K, Seed) band Mask),
            case al_truthy(shift_needed_p(Hole, Cur, Home, Mask)) of
                true ->
                    V = al_at(Tab, al_wrap((Coff + 1))),
                    Hoff_1 = al_wrap((it_off_slots() + al_wrap((Hole bsl 1)))),
                    T1 = i64_vec_set(i64_vec_set(Tab, Hoff_1, K), al_wrap((Hoff_1 + 1)), V),
                    i64t_shift_tab_loop(T1, Mask, Seed, Cur, (al_wrap((Cur + 1)) band Mask));
                false -> i64t_shift_tab_loop(Tab, Mask, Seed, Hole, (al_wrap((Cur + 1)) band Mask))
            end
    end.

%% Delete occupied nonzero slot hole via backward-shift deletion and decrement live count.
% !unique: Tab: !i64-vec, -> !i64-vec
% -spec i64t_del_slot(list(integer()), integer()) -> list(integer()).
i64t_del_slot(Tab, Hole) ->
    Mask = al_at(Tab, it_off_mask()),
    Seed = al_at(Tab, it_off_seed()),
    Cnt = al_at(Tab, it_off_cnt()),
    T1 = i64t_shift_tab_loop(Tab, Mask, Seed, Hole, (al_wrap((Hole + 1)) band Mask)),
    i64_vec_set(
        i64_vec_set(
            T1,
            it_off_cnt(),
            case (Cnt > 0) of
                true -> al_wrap((Cnt - 1));
                false -> 0
            end
        ),
        it_off_ret0(),
        1
    ).

%% Delete key 0 if present, clearing has0/val0/nid0 and decrementing count; sets ret0=1 if deleted.
% !unique: Tab: !i64-vec, -> !i64-vec
% -spec i64t_del_zero(list(integer())) -> list(integer()).
i64t_del_zero(Tab) ->
    case (al_at(Tab, it_off_has0()) =:= 0) of
        true -> i64_vec_set(Tab, it_off_ret0(), 0);
        false ->
            Cnt = al_at(Tab, it_off_cnt()),
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(i64_vec_set(i64_vec_set(Tab, it_off_has0(), 0), it_off_val0(), 0), it_off_nid0(), -1),
                    it_off_cnt(),
                    case (Cnt > 0) of
                        true -> al_wrap((Cnt - 1));
                        false -> 0
                    end
                ),
                it_off_ret0(),
                1
            )
    end.

%% Delete key from tab (non-TTL fast path with automatic hysteresis shrink); sets ret0=1 if deleted.
% !unique: Tab: !i64-vec, -> !i64-vec
% -spec i64t_del(list(integer()), integer()) -> list(integer()).
i64t_del(Tab, Key) ->
    T1 = case (Key =:= 0) of
        true -> i64t_del_zero(Tab);
        false ->
            Slot = i64t_find_slot(Tab, Key),
            case (Slot < 0) of
                true -> i64_vec_set(Tab, it_off_ret0(), 0);
                false -> i64t_del_slot(Tab, Slot)
            end
    end,
    case ((al_at(T1, it_off_ret0()) =:= 1) andalso al_truthy(i64t_should_shrink_p(T1))) of
        true -> i64_vec_set(i64t_resize_copy(T1, i64t_shrink_target(T1)), it_off_ret0(), 1);
        false -> T1
    end.

%% Collect all live keys in tab into a list (descending scan, O(cap) no reverse).
% local
% &borrow: Tab: &i64-vec
% -spec i64t_keys_loop(list(integer()), integer(), list(integer())) -> list(integer()).
i64t_keys_loop(Tab, I, Acc) ->
    case (I < 0) of
        true ->
            case (al_at(Tab, it_off_has0()) =:= 1) of
                true -> al_cons(0, Acc);
                false -> Acc
            end;
        false ->
            K = al_at(Tab, al_wrap((it_off_slots() + al_wrap((I bsl 1))))),
            i64t_keys_loop(
                Tab,
                al_wrap((I - 1)),
                case (K =:= 0) of
                    true -> Acc;
                    false -> al_cons(K, Acc)
                end
            )
    end.

%% Return all live keys stored in tab.
% &borrow: Tab: &i64-vec
% -spec i64t_keys(list(integer())) -> list(integer()).
i64t_keys(Tab) ->
    i64t_keys_loop(Tab, al_wrap((al_at(Tab, it_off_cap()) - 1)), nil).

%% Header offset: slot capacity (power of two).
% local
% -spec sm_off_cap() -> integer().
sm_off_cap() ->
    0.

%% Header offset: slot bitmask (cap - 1).
% local
% -spec sm_off_mask() -> integer().
sm_off_mask() ->
    1.

%% Header offset: live entry count.
% local
% -spec sm_off_cnt() -> integer().
sm_off_cnt() ->
    2.

%% Header offset: slab bump pointer (bytes used).
% local
% -spec sm_off_used() -> integer().
sm_off_used() ->
    3.

%% Header offset: sum of live entry byte footprints in slab.
% local
% -spec sm_off_live() -> integer().
sm_off_live() ->
    4.

%% Header offset: bump high-water mark into side bigs vector.
% local
% -spec sm_off_blen() -> integer().
sm_off_blen() ->
    5.

%% Header offset: count of live entries stored in side bigs vector.
% local
% -spec sm_off_blive() -> integer().
sm_off_blive() ->
    6.

%% Header offset: per-table 60-bit HashDoS seed.
% local
% -spec sm_off_seed() -> integer().
sm_off_seed() ->
    7.

%% Header offset: free-index stack depth in bfree.
% local
% -spec sm_off_bfree() -> integer().
sm_off_bfree() ->
    8.

%% Header offset: minimum initial slot capacity floor for shrink.
% local
% -spec sm_off_icap() -> integer().
sm_off_icap() ->
    9.

%% Header offset: minimum initial slab byte floor for shrink.
% local
% -spec sm_off_islab() -> integer().
sm_off_islab() ->
    10.

%% Header offset: scratch return slot 0.
% local
% -spec sm_off_ret0() -> integer().
sm_off_ret0() ->
    11.

%% Arena offset: start of interleaved [tag, slab_off] slots.
% local
% -spec sm_off_slots() -> integer().
sm_off_slots() ->
    12.

%% Hard maximum slot count for string meta tables (12 + 2*8388608 <= 33554432).
% local
% -spec sm_max_cap() -> integer().
sm_max_cap() ->
    8388608.

%% Hard maximum byte slab size per shard (256 MiB u8-vec-make limit).
% local
% -spec sm_max_slab() -> integer().
sm_max_slab() ->
    268435456.

%% Hard maximum side-arena large-value slots per shard.
% local
% -spec sm_max_bigs() -> integer().
sm_max_bigs() ->
    8388608.

%% Inline vtag sentinel identifying a zero-copy side-arena value (>= 1024 B) in bigs[vid].
% local
% -spec sm_side_val() -> integer().
sm_side_val() ->
    16382.

%% Inline length sentinel marking an 8-byte slab header for keys >= 16383 B.
% local
% -spec sm_large() -> integer().
sm_large() ->
    16383.

%% Byte threshold at or above which string values are stored zero-copy in the side !vec str arena.
% -spec strt_side_thresh() -> integer().
strt_side_thresh() ->
    1024.

%% Allocate a zero-initialized keyed string metadata vector with capacity >= init-cap, slab floor, and seed.
% !unique: -> !i64-vec
% -spec strt_new_meta_seeded(integer(), integer(), integer()) -> list(integer()).
strt_new_meta_seeded(InitCap, InitSlab, Seed) ->
    Cap = ets_pow2_cap(InitCap, sm_max_cap()),
    Isl = align64(
        case (InitSlab < 256) of
            true -> 256;
            false ->
                case (InitSlab > 4194304) of
                    true -> 4194304;
                    false -> InitSlab
                end
        end
    ),
    M = al_vec(lists:duplicate(al_wrap((sm_off_slots() + al_wrap((Cap bsl 1)))), 0)),
    i64_vec_set(
        i64_vec_set(
            i64_vec_set(
                i64_vec_set(i64_vec_set(M, sm_off_cap(), Cap), sm_off_mask(), al_wrap((Cap - 1))),
                sm_off_seed(),
                Seed
            ),
            sm_off_icap(),
            Cap
        ),
        sm_off_islab(),
        Isl
    ).

%% Allocate an unseeded string metadata vector (seed = 0, slab floor 256 B) for standalone callers.
% !unique: -> !i64-vec
% -spec strt_new_meta(integer()) -> list(integer()).
strt_new_meta(InitCap) ->
    strt_new_meta_seeded(InitCap, 256, 0).

%% Allocate an initial 64-byte-aligned byte slab (minimum 256 B, capped at 256 MiB).
% !unique: -> !u8-vec
% -spec strt_new_slab(integer()) -> list(integer()).
strt_new_slab(InitBytes) ->
    Sz = align64(
        case (InitBytes < 256) of
            true -> 256;
            false ->
                case (InitBytes > sm_max_slab()) of
                    true -> sm_max_slab();
                    false -> InitBytes
                end
        end
    ),
    al_vec(lists:duplicate(Sz, 0)).

%% Read string table slot capacity.
% &borrow: Meta: &i64-vec
% -spec strt_cap(list(integer())) -> integer().
strt_cap(Meta) ->
    al_at(Meta, sm_off_cap()).

%% Read string table slot mask (cap - 1).
% &borrow: Meta: &i64-vec
% -spec strt_mask(list(integer())) -> integer().
strt_mask(Meta) ->
    al_at(Meta, sm_off_mask()).

%% Read string table live entry count.
% &borrow: Meta: &i64-vec
% -spec strt_size(list(integer())) -> integer().
strt_size(Meta) ->
    al_at(Meta, sm_off_cnt()).

%% Read current slab bump pointer (bytes used).
% &borrow: Meta: &i64-vec
% -spec strt_used(list(integer())) -> integer().
strt_used(Meta) ->
    al_at(Meta, sm_off_used()).

%% Read current sum of live entry byte footprints in the slab.
% &borrow: Meta: &i64-vec
% -spec strt_live(list(integer())) -> integer().
strt_live(Meta) ->
    al_at(Meta, sm_off_live()).

%% Read the 60-bit per-table HashDoS seed stored in meta.
% &borrow: Meta: &i64-vec
% -spec strt_seed(list(integer())) -> integer().
strt_seed(Meta) ->
    al_at(Meta, sm_off_seed()).

%% Read minimum initial slab byte floor stored in meta.
% &borrow: Meta: &i64-vec
% -spec strt_init_slab(list(integer())) -> integer().
strt_init_slab(Meta) ->
    al_at(Meta, sm_off_islab()).

%% Read bump high-water mark of the side large-value vector.
% &borrow: Meta: &i64-vec
% -spec strt_big_len(list(integer())) -> integer().
strt_big_len(Meta) ->
    al_at(Meta, sm_off_blen()).

%% Read count of live values currently stored in the side large-value vector.
% &borrow: Meta: &i64-vec
% -spec strt_big_live(list(integer())) -> integer().
strt_big_live(Meta) ->
    al_at(Meta, sm_off_blive()).

%% Read free-index stack depth in bfree.
% &borrow: Meta: &i64-vec
% -spec strt_bfree_len(list(integer())) -> integer().
strt_bfree_len(Meta) ->
    al_at(Meta, sm_off_bfree()).

%% True when inserting one new entry would reach the 75% load threshold.
% &borrow: Meta: &i64-vec
% -spec strt_needs_grow_p(list(integer())) -> boolean().
strt_needs_grow_p(Meta) ->
    (al_wrap((al_wrap((al_at(Meta, sm_off_cnt()) + 1)) bsl 2)) >= al_wrap((al_at(Meta, sm_off_cap()) * 3))).

%% True iff meta can double its slot capacity without exceeding the 8,388,608-slot cap.
% &borrow: Meta: &i64-vec
% -spec strt_can_grow_meta_p(list(integer())) -> boolean().
strt_can_grow_meta_p(Meta) ->
    (al_at(Meta, sm_off_cap()) < sm_max_cap()).

%% True iff appending need bytes will fit in slab (directly, via growth, or via compaction) within 256 MiB.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_can_fit_slab_p(list(integer()), list(integer()), integer()) -> boolean().
strt_can_fit_slab_p(Meta, Slab, Need) ->
    ((al_wrap((al_at(Meta, sm_off_used()) + Need)) =< al_len(Slab)) orelse
        (al_wrap((al_at(Meta, sm_off_used()) + Need)) =< sm_max_slab()) orelse
        (al_wrap((al_at(Meta, sm_off_live()) + Need)) =< sm_max_slab())).

%% True iff allocating one new side large-value slot will succeed within the 8,388,608-entry cap.
% &borrow: Meta: &i64-vec
% -spec strt_can_alloc_big_p(list(integer())) -> boolean().
strt_can_alloc_big_p(Meta) ->
    ((al_at(Meta, sm_off_bfree()) > 0) orelse (al_at(Meta, sm_off_blen()) < sm_max_bigs())).

%% True when slot load drops to <= 12.5% (or empty) above initial floor, triggering hysteresis-safe meta shrink.
% &borrow: Meta: &i64-vec
% -spec strt_should_shrink_meta_p(list(integer())) -> boolean().
strt_should_shrink_meta_p(Meta) ->
    Cap = al_at(Meta, sm_off_cap()),
    Icap = al_at(Meta, sm_off_icap()),
    Cnt = al_at(Meta, sm_off_cnt()),
    ((Cap > Icap) andalso ((Cnt =:= 0) orelse ((Cap >= 64) andalso (al_wrap((Cnt bsl 3)) =< Cap)))).

%% Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
% &borrow: Meta: &i64-vec
% -spec strt_shrink_meta_target(list(integer())) -> integer().
strt_shrink_meta_target(Meta) ->
    Icap = al_at(Meta, sm_off_icap()),
    Need = al_wrap((al_at(Meta, sm_off_cnt()) bsl 2)),
    P = ets_pow2_cap(
        case (Need < 16) of
            true -> 16;
            false -> Need
        end,
        sm_max_cap()
    ),
    case (P < Icap) of
        true -> Icap;
        false -> P
    end.

%% True when live slab bytes fall to 0 or <= 25% of slab capacity above init-slab.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_should_shrink_slab_p(list(integer()), list(integer())) -> boolean().
strt_should_shrink_slab_p(Meta, Slab) ->
    Scap = al_len(Slab),
    Isl = al_at(Meta, sm_off_islab()),
    Live = al_at(Meta, sm_off_live()),
    ((Scap > Isl) andalso
        ((Live =:= 0) orelse ((Scap >= 4096) andalso (al_wrap((Live bsl 2)) =< Scap)))).

%% True when all side large values have been deleted and the backing vector holds > 32 empty slots.
% &borrow: Meta: &i64-vec, Bigs: (&vec str)
% -spec strt_should_reset_bigs_p(list(integer()), list(string())) -> boolean().
strt_should_reset_bigs_p(Meta, Bigs) ->
    ((al_at(Meta, sm_off_blive()) =:= 0) andalso (al_len(Bigs) > 32)).

%% Pack (h31, klen, vlen) for an inline (< 1024 B) value into a positive 59-bit slot tag.
% local
% -spec pack_inline_tag(integer(), integer(), integer()) -> integer().
pack_inline_tag(H31, Klen, Vlen) ->
    case (Klen < sm_large()) of
        true -> (al_wrap((H31 bsl 28)) bor (al_wrap((Klen bsl 14)) bor Vlen));
        false -> (al_wrap((H31 bsl 28)) bor 268435455)
    end.

%% Pack (h31, klen) for a side-arena (>= 1024 B) value into a positive 59-bit slot tag.
% local
% -spec pack_side_tag(integer(), integer()) -> integer().
pack_side_tag(H31, Klen) ->
    Kt = case (Klen < sm_large()) of
        true -> Klen;
        false -> sm_large()
    end,
    (al_wrap((H31 bsl 28)) bor (al_wrap((Kt bsl 14)) bor sm_side_val())).

%% True iff tag denotes a large key (>= 16383 B) with a u32 klen header in slab.
% local
% -spec tag_large_key_p(integer()) -> boolean().
tag_large_key_p(Tag) ->
    (((Tag bsr 14) band sm_large()) =:= sm_large()).

%% True iff tag denotes a value stored zero-copy in side bigs[vid].
% local
% -spec tag_side_val_p(integer()) -> boolean().
tag_side_val_p(Tag) ->
    ((Tag band sm_large()) =:= sm_side_val()).

%% Extract 31-bit hash tag from slot tag.
% local
% -spec tag_h31(integer()) -> integer().
tag_h31(Tag) ->
    (Tag bsr 28).

%% Extract inline klen (valid when not tag-large-key-p).
% local
% -spec tag_klen(integer()) -> integer().
tag_klen(Tag) ->
    ((Tag bsr 14) band sm_large()).

%% Extract inline vlen (valid when neither tag-large-key-p nor tag-side-val-p).
% local
% -spec tag_vlen(integer()) -> integer().
tag_vlen(Tag) ->
    (Tag band sm_large()).

%% Total bytes required in slab for a (klen, vlen) entry (side values take only 4 B for u32 vid).
% -spec strt_entry_need(integer(), integer()) -> integer().
strt_entry_need(Klen, Vlen) ->
    case (Vlen >= strt_side_thresh()) of
        true -> case (Klen < sm_large()) of
            true -> al_wrap((Klen + 4));
            false -> al_wrap((8 + Klen))
        end;
        false -> case (Klen < sm_large()) of
            true -> al_wrap((Klen + Vlen));
            false -> al_wrap((8 + al_wrap((Klen + Vlen))))
        end
    end.

%% Total bytes currently occupied in slab by slot s.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_slot_entry_bytes(list(integer()), list(integer()), integer()) -> integer().
strt_slot_entry_bytes(Meta, Slab, S) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
    Tag = al_at(Meta, Moff),
    Soff = al_at(Meta, al_wrap((Moff + 1))),
    case al_truthy(tag_side_val_p(Tag)) of
        true -> case al_truthy(tag_large_key_p(Tag)) of
            true -> al_wrap((8 + u8_vec_u32_at(Slab, Soff)));
            false -> al_wrap((tag_klen(Tag) + 4))
        end;
        false -> case al_truthy(tag_large_key_p(Tag)) of
            true -> al_wrap((8 + al_wrap((u8_vec_u32_at(Slab, Soff) + u8_vec_u32_at(Slab, al_wrap((Soff + 4)))))));
            false -> al_wrap((tag_klen(Tag) + tag_vlen(Tag)))
        end
    end.

%% Return side-arena value index vid >= 0 for slot s, or -1 if slot s stores its value inline in slab.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_slot_side_vid(list(integer()), list(integer()), integer()) -> integer().
strt_slot_side_vid(Meta, Slab, S) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
    Tag = al_at(Meta, Moff),
    case (not al_truthy(tag_side_val_p(Tag))) of
        true -> -1;
        false ->
            Soff = al_at(Meta, al_wrap((Moff + 1))),
            case al_truthy(tag_large_key_p(Tag)) of
                true -> u8_vec_u32_at(Slab, al_wrap((Soff + 4)));
                false -> u8_vec_u32_at(Slab, al_wrap((Soff + tag_klen(Tag))))
            end
    end.

%% Materialize n bytes at slab[off..off+n) into an immutable str while borrowing slab (used for <1 KiB only).
% local
% &borrow: Slab: &u8-vec
% -spec slab_read_str(list(integer()), integer(), integer()) -> string().
slab_read_str(Slab, Off, N) ->
    case (N =:= 0) of
        true -> "";
        false -> case (N =:= 1) of
            true -> bytes_byte(al_at(Slab, Off));
            false -> case (N =:= 4) of
                true -> bytes_u32(u8_vec_u32_at(Slab, Off));
                false -> bytes_from_tvec(al_vec_sub(Slab, Off, al_wrap((Off + N))), 0, N)
            end
        end
    end.

%% Tail-recursive 7-byte u56 chunk comparison for strings longer than 14 bytes.
% local
% &borrow: Slab: &u8-vec
% -spec slab_eq_long(list(integer()), integer(), string(), integer(), integer()) -> boolean().
slab_eq_long(Slab, Off, S, I, N) ->
    case (al_wrap((I + 7)) > N) of
        true -> Tail = al_wrap((N - 7)),
        (u8_vec_u56_at(Slab, al_wrap((Off + Tail))) =:= bytes_u56_at(S, Tail));
        false -> case (u8_vec_u56_at(Slab, al_wrap((Off + I))) =:= bytes_u56_at(S, I)) of
            true -> slab_eq_long(Slab, Off, S, al_wrap((I + 7)), N);
            false -> nil
        end
    end.

%% Zero-allocation inline byte comparison of slab[off..off+n) against str s of length n.
% local
% &borrow: Slab: &u8-vec
% -spec slab_eq_str(list(integer()), integer(), string(), integer()) -> boolean().
slab_eq_str(Slab, Off, S, N) ->
    case (N =:= 0) of
        true -> true;
        false -> case (N =:= 1) of
            true -> (al_at(Slab, Off) =:= al_at(S, 0));
            false -> case (N =:= 2) of
                true -> (u8_vec_u16_at(Slab, Off) =:= bytes_u16_at(S, 0));
                false -> case (N =:= 3) of
                    true -> ((u8_vec_u16_at(Slab, Off) =:= bytes_u16_at(S, 0)) andalso
                        (al_at(Slab, al_wrap((Off + 2))) =:= al_at(S, 2)));
                    false -> case (N =< 6) of
                        true -> D = al_wrap((N - 4)),
                        ((u8_vec_u32_at(Slab, Off) =:= bytes_u32_at(S, 0)) andalso
                            (u8_vec_u32_at(Slab, al_wrap((Off + D))) =:= bytes_u32_at(S, D)));
                        false -> case (N =:= 7) of
                            true -> (u8_vec_u56_at(Slab, Off) =:= bytes_u56_at(S, 0));
                            false -> case (N =< 14) of
                                true -> D_1 = al_wrap((N - 7)),
                                ((u8_vec_u56_at(Slab, Off) =:= bytes_u56_at(S, 0)) andalso
                                    (u8_vec_u56_at(Slab, al_wrap((Off + D_1))) =:= bytes_u56_at(S, D_1)));
                                false -> slab_eq_long(Slab, Off, S, 0, N)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check whether occupied slot with (tag, soff) matches (key, klen, h31).
% local
% &borrow: Slab: &u8-vec
% -spec slot_key_match_p(list(integer()), integer(), integer(), string(), integer(), integer()) -> boolean().
slot_key_match_p(Slab, Tag, Soff, Key, Klen, H31) ->
    case (not (tag_h31(Tag) =:= H31)) of
        true -> nil;
        false -> case al_truthy(tag_large_key_p(Tag)) of
            true -> case (u8_vec_u32_at(Slab, Soff) =:= Klen) of
                true ->
                    slab_eq_str(Slab, al_wrap((Soff + 8)), Key, Klen);
                false -> nil
            end;
            false -> case (tag_klen(Tag) =:= Klen) of true -> slab_eq_str(Slab, Soff, Key, Klen); false -> nil end
        end
    end.

%% Linear probe for small key (klen < 16383): checks both h31 and klen in one integer compare.
% local
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_probe_small(list(integer()), list(integer()), integer(), string(), integer(), integer(), integer(), integer()) -> integer().
strt_probe_small(Meta, Slab, Mask, Key, Klen, WantHk, H31, Slot) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((Slot bsl 1)))),
    Tag = al_at(Meta, Moff),
    case (Tag =:= 0) of
        true -> al_wrap((-1 - Slot));
        false -> case (((Tag bsr 14) =:= WantHk) andalso
            al_truthy(slab_eq_str(Slab, al_at(Meta, al_wrap((Moff + 1))), Key, Klen))) of
            true -> Slot;
            false -> strt_probe_small(Meta, Slab, Mask, Key, Klen, WantHk, H31, (al_wrap((Slot + 1)) band Mask))
        end
    end.

%% Linear probe for large key (klen >= 16383).
% local
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_probe_large(list(integer()), list(integer()), integer(), string(), integer(), integer(), integer()) -> integer().
strt_probe_large(Meta, Slab, Mask, Key, Klen, H31, Slot) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((Slot bsl 1)))),
    Tag = al_at(Meta, Moff),
    case (Tag =:= 0) of
        true -> al_wrap((-1 - Slot));
        false -> case al_truthy(slot_key_match_p(Slab, Tag, al_at(Meta, al_wrap((Moff + 1))), Key, Klen, H31)) of
            true -> Slot;
            false -> strt_probe_large(Meta, Slab, Mask, Key, Klen, H31, (al_wrap((Slot + 1)) band Mask))
        end
    end.

%% Locate string key: returns slot >= 0 on hit, or -(empty_slot + 1) < 0 on miss.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_find_slot(list(integer()), list(integer()), string(), integer()) -> integer().
strt_find_slot(Meta, Slab, Key, H31) ->
    Mask = al_at(Meta, sm_off_mask()),
    Klen = al_len(Key),
    case (Klen < sm_large()) of
        true ->
            strt_probe_small(
                Meta,
                Slab,
                Mask,
                Key,
                Klen,
                (al_wrap((H31 bsl 14)) bor Klen),
                H31,
                (H31 band Mask)
            );
        false -> strt_probe_large(Meta, Slab, Mask, Key, Klen, H31, (H31 band Mask))
    end.

%% Return the stored value at occupied slot s (zero-copy from bigs for >=1 KiB values).
% &borrow: Meta: &i64-vec, Slab: &u8-vec, Bigs: (&vec str)
% -spec strt_slot_val_at(list(integer()), list(integer()), list(string()), integer()) -> string().
strt_slot_val_at(Meta, Slab, Bigs, S) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
    Tag = al_at(Meta, Moff),
    Soff = al_at(Meta, al_wrap((Moff + 1))),
    case al_truthy(tag_side_val_p(Tag)) of
        true -> Vid = case al_truthy(tag_large_key_p(Tag)) of
            true -> u8_vec_u32_at(Slab, al_wrap((Soff + 4)));
            false -> u8_vec_u32_at(Slab, al_wrap((Soff + tag_klen(Tag))))
        end,
        al_at(Bigs, Vid);
        false -> case al_truthy(tag_large_key_p(Tag)) of
            true -> Kl = u8_vec_u32_at(Slab, Soff),
            Vl = u8_vec_u32_at(Slab, al_wrap((Soff + 4))),
            slab_read_str(Slab, al_wrap((al_wrap((Soff + 8)) + Kl)), Vl);
            false -> slab_read_str(Slab, al_wrap((Soff + tag_klen(Tag))), tag_vlen(Tag))
        end
    end.

%% Lookup string key in O(1), returning stored value (zero-copy for >=1 KiB) or nil if absent.
% &borrow: Meta: &i64-vec, Slab: &u8-vec, Bigs: (&vec str)
% -spec strt_get(list(integer()), list(integer()), list(string()), string(), integer()) -> string() | nil.
strt_get(Meta, Slab, Bigs, Key, H31) ->
    R = strt_find_slot(Meta, Slab, Key, H31),
    case (R >= 0) of
        true -> strt_slot_val_at(Meta, Slab, Bigs, R);
        false -> nil
    end.

%% Return t iff string key is present.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_has(list(integer()), list(integer()), string(), integer()) -> boolean().
strt_has(Meta, Slab, Key, H31) ->
    (strt_find_slot(Meta, Slab, Key, H31) >= 0).

%% True iff updating occupied inline slot s with a small value (<1024 B) fits in place in slab.
% &borrow: Meta: &i64-vec
% -spec strt_slot_inplace_ok_p(list(integer()), integer(), integer()) -> boolean().
strt_slot_inplace_ok_p(Meta, S, NewVlen) ->
    Tag = al_at(Meta, al_wrap((sm_off_slots() + al_wrap((S bsl 1))))),
    ((not al_truthy(tag_large_key_p(Tag))) andalso
        (not al_truthy(tag_side_val_p(Tag))) andalso
        (NewVlen < strt_side_thresh()) andalso
        (NewVlen =< tag_vlen(Tag))).

%% Overwrite an existing inline slot's value bytes in place in slab (0 bump advance).
% !unique: Slab: !u8-vec, -> !u8-vec
% &borrow: Meta: &i64-vec
% -spec strt_write_slab_val_inplace(list(integer()), list(integer()), integer(), string()) -> list(integer()).
strt_write_slab_val_inplace(Meta, Slab, S, Val) ->
    Vl = al_len(Val),
    case (Vl =:= 0) of
        true -> Slab;
        false ->
            Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
            Kl = tag_klen(al_at(Meta, Moff)),
            Soff = al_at(Meta, al_wrap((Moff + 1))),
            u8_vec_copy_str(Slab, al_wrap((Soff + Kl)), Val)
    end.

%% Update meta tag and live byte count after an in-place inline value overwrite at slot s.
% !unique: Meta: !i64-vec, -> !i64-vec
% -spec strt_meta_update_inplace(list(integer()), integer(), integer(), integer()) -> list(integer()).
strt_meta_update_inplace(Meta, S, H31, NewVlen) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
    Tag = al_at(Meta, Moff),
    Kl = tag_klen(Tag),
    OldVl = tag_vlen(Tag),
    Live = al_at(Meta, sm_off_live()),
    Nt = pack_inline_tag(H31, Kl, NewVlen),
    i64_vec_set(
        i64_vec_set(Meta, Moff, Nt),
        sm_off_live(),
        al_wrap((Live - al_wrap((OldVl - NewVlen))))
    ).

%% True iff appending need bytes fits in slab without compaction or growth.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_slab_fits_p(list(integer()), list(integer()), integer()) -> boolean().
strt_slab_fits_p(Meta, Slab, Need) ->
    (al_wrap((al_at(Meta, sm_off_used()) + Need)) =< al_len(Slab)).

%% True iff compacting dead slab bytes (dead >= live or hitting 256 MiB) should run instead of growing.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_slab_should_compact_p(list(integer()), list(integer()), integer()) -> boolean().
strt_slab_should_compact_p(Meta, Slab, Need) ->
    Live = al_at(Meta, sm_off_live()),
    Used = al_at(Meta, sm_off_used()),
    ((al_wrap((Live + Need)) =< sm_max_slab()) andalso
        ((al_wrap((Used - Live)) >= Live) orelse (al_wrap((Used + Need)) > sm_max_slab()))).

%% Compute 64-byte-aligned slab capacity >= max(256, min-bytes), capped at 256 MiB.
% -spec strt_slab_target_cap(integer()) -> integer().
strt_slab_target_cap(MinBytes) ->
    case (MinBytes > sm_max_slab()) of
        true -> error("acr_ets_core: string shard slab capacity exceeded");
        false ->
            A = align64(
                case (MinBytes < 256) of
                    true -> 256;
                    false -> MinBytes
                end
            ),
            case (A > sm_max_slab()) of
                true -> sm_max_slab();
                false -> A
            end
    end.

%% Compaction Pass 1: copy all live entries sequentially into fresh nslab while borrowing meta & old-slab.
% local
% !unique: Nslab: !u8-vec, -> !u8-vec
% &borrow: Meta: &i64-vec, Oslab: &u8-vec
% -spec strt_compact_slab_loop(list(integer()), list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
strt_compact_slab_loop(Meta, Oslab, Nslab, S, Cap, Cur) ->
    case (S >= Cap) of
        true -> Nslab;
        false ->
            Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
            Tag = al_at(Meta, Moff),
            case (Tag =:= 0) of
                true -> strt_compact_slab_loop(Meta, Oslab, Nslab, al_wrap((S + 1)), Cap, Cur);
                false ->
                    Soff = al_at(Meta, al_wrap((Moff + 1))),
                    Eb = strt_slot_entry_bytes(Meta, Oslab, S),
                    Ns1 = case (Eb > 0) of
                        true -> u8_vec_copy(Nslab, Cur, Oslab, Soff, Eb);
                        false -> Nslab
                    end,
                    strt_compact_slab_loop(Meta, Oslab, Ns1, al_wrap((S + 1)), Cap, al_wrap((Cur + Eb)))
            end
    end.

%% Allocate and populate a compacted slab targeting ~1.25x (live + need) bytes (tight memory footprint).
% !unique: -> !u8-vec
% &borrow: Meta: &i64-vec, Oslab: &u8-vec
% -spec strt_compact_slab(list(integer()), list(integer()), integer()) -> list(integer()).
strt_compact_slab(Meta, Oslab, Need) ->
    Live = al_at(Meta, sm_off_live()),
    Isl = al_at(Meta, sm_off_islab()),
    Req = al_wrap((Live + Need)),
    Pad = al_wrap((Req + (Req bsr 2))),
    Want = case (Pad < Isl) of
        true -> Isl;
        false -> Pad
    end,
    Tcap = strt_slab_target_cap(
        case (Want > sm_max_slab()) of
            true -> Req;
            false -> Want
        end
    ),
    strt_compact_slab_loop(
        Meta,
        Oslab,
        al_vec(lists:duplicate(Tcap, 0)),
        0,
        al_at(Meta, sm_off_cap()),
        0
    ).

%% Allocate and populate a shrunk slab targeting max(init-slab, ~1.5x live bytes) after mass deletes.
% !unique: -> !u8-vec
% &borrow: Meta: &i64-vec, Oslab: &u8-vec
% -spec strt_shrink_slab(list(integer()), list(integer())) -> list(integer()).
strt_shrink_slab(Meta, Oslab) ->
    Live = al_at(Meta, sm_off_live()),
    Isl = al_at(Meta, sm_off_islab()),
    Want = al_wrap((Live + (Live bsr 1))),
    Tcap = strt_slab_target_cap(
        case (Want < Isl) of
            true -> Isl;
            false -> Want
        end
    ),
    strt_compact_slab_loop(
        Meta,
        Oslab,
        al_vec(lists:duplicate(Tcap, 0)),
        0,
        al_at(Meta, sm_off_cap()),
        0
    ).

%% Compaction Pass 2: rewrite each live slot's slab_off to match compacted layout and reset used=live.
% local
% !unique: Meta: !i64-vec, -> !i64-vec
% &borrow: Oslab: &u8-vec
% -spec strt_compact_meta_loop(list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
strt_compact_meta_loop(Meta, Oslab, S, Cap, Cur) ->
    case (S >= Cap) of
        true -> i64_vec_set(i64_vec_set(Meta, sm_off_used(), Cur), sm_off_live(), Cur);
        false ->
            Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
            Tag = al_at(Meta, Moff),
            case (Tag =:= 0) of
                true -> strt_compact_meta_loop(Meta, Oslab, al_wrap((S + 1)), Cap, Cur);
                false ->
                    Eb = strt_slot_entry_bytes(Meta, Oslab, S),
                    strt_compact_meta_loop(
                        i64_vec_set(Meta, al_wrap((Moff + 1)), Cur),
                        Oslab,
                        al_wrap((S + 1)),
                        Cap,
                        al_wrap((Cur + Eb))
                    )
            end
    end.

%% Rewrite slot offsets in meta after strt-compact-slab or strt-shrink-slab while old slab is borrowed.
% !unique: Meta: !i64-vec, -> !i64-vec
% &borrow: Oslab: &u8-vec
% -spec strt_compact_meta(list(integer()), list(integer())) -> list(integer()).
strt_compact_meta(Meta, Oslab) ->
    Cap = al_at(Meta, sm_off_cap()),
    strt_compact_meta_loop(Meta, Oslab, 0, Cap, 0).

%% Grow slab by ~1.5x (up to 256 MiB) and bulk-copy used bytes via u8-vec-copy.
% !unique: -> !u8-vec
% &borrow: Slab: &u8-vec
% -spec strt_grow_slab(list(integer()), integer(), integer()) -> list(integer()).
strt_grow_slab(Slab, Used, Need) ->
    Scap = al_len(Slab),
    G15 = al_wrap((Scap + (Scap bsr 1))),
    Req = al_wrap((Used + Need)),
    Reqp = al_wrap((Req + (Req bsr 3))),
    Want = case (G15 > Reqp) of
        true -> G15;
        false -> Reqp
    end,
    Ncap = strt_slab_target_cap(
        case (Want > sm_max_slab()) of
            true -> Req;
            false -> Want
        end
    ),
    Ns = al_vec(lists:duplicate(Ncap, 0)),
    case (Used > 0) of
        true -> u8_vec_copy(Ns, 0, Slab, 0, Used);
        false -> Ns
    end.

%% Append inline (<1024 B val) (key, val) entry into slab at offset off.
% !unique: Slab: !u8-vec, -> !u8-vec
% -spec strt_write_slab_entry(list(integer()), integer(), string(), string()) -> list(integer()).
strt_write_slab_entry(Slab, Off, Key, Val) ->
    Kl = al_len(Key),
    Vl = al_len(Val),
    case (Kl < sm_large()) of
        true ->
            S1 = case (Kl > 0) of
                true -> u8_vec_copy_str(Slab, Off, Key);
                false -> Slab
            end,
            case (Vl > 0) of
                true -> u8_vec_copy_str(S1, al_wrap((Off + Kl)), Val);
                false -> S1
            end;
        false ->
            S0 = u8_vec_set_u32(u8_vec_set_u32(Slab, Off, Kl), al_wrap((Off + 4)), Vl),
            S1_1 = case (Kl > 0) of
                true -> u8_vec_copy_str(S0, al_wrap((Off + 8)), Key);
                false -> S0
            end,
            case (Vl > 0) of
                true -> u8_vec_copy_str(S1_1, al_wrap((al_wrap((Off + 8)) + Kl)), Val);
                false -> S1_1
            end
    end.

%% Append side-arena (>=1024 B val) entry ([key][u32 vid] or [u32 klen][u32 vid][key]) into slab at off.
% !unique: Slab: !u8-vec, -> !u8-vec
% -spec strt_write_slab_side_entry(list(integer()), integer(), string(), integer()) -> list(integer()).
strt_write_slab_side_entry(Slab, Off, Key, Vid) ->
    Kl = al_len(Key),
    case (Kl < sm_large()) of
        true ->
            S1 = case (Kl > 0) of
                true -> u8_vec_copy_str(Slab, Off, Key);
                false -> Slab
            end,
            u8_vec_set_u32(S1, al_wrap((Off + Kl)), Vid);
        false ->
            S0 = u8_vec_set_u32(u8_vec_set_u32(Slab, Off, Kl), al_wrap((Off + 4)), Vid),
            case (Kl > 0) of
                true -> u8_vec_copy_str(S0, al_wrap((Off + 8)), Key);
                false -> S0
            end
    end.

%% Write inline-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
% !unique: Meta: !i64-vec, -> !i64-vec
% -spec strt_meta_write_slot(list(integer()), integer(), integer(), integer(), integer(), integer(), integer(), integer(), boolean()) -> list(integer()).
strt_meta_write_slot(Meta, S, H31, Klen, Vlen, NewOff, Need, OldBytes, IsNew) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
    Tag = pack_inline_tag(H31, Klen, Vlen),
    Cnt = al_at(Meta, sm_off_cnt()),
    Live = al_at(Meta, sm_off_live()),
    M1 = i64_vec_set(i64_vec_set(Meta, Moff, Tag), al_wrap((Moff + 1)), NewOff),
    M2 = i64_vec_set(
        i64_vec_set(M1, sm_off_used(), al_wrap((NewOff + Need))),
        sm_off_live(),
        al_wrap((al_wrap((Live - OldBytes)) + Need))
    ),
    case al_truthy(IsNew) of
        true -> i64_vec_set(M2, sm_off_cnt(), al_wrap((Cnt + 1)));
        false -> M2
    end.

%% Write side-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
% !unique: Meta: !i64-vec, -> !i64-vec
% -spec strt_meta_write_side_slot(list(integer()), integer(), integer(), integer(), integer(), integer(), integer(), boolean()) -> list(integer()).
strt_meta_write_side_slot(Meta, S, H31, Klen, NewOff, Need, OldBytes, IsNew) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
    Tag = pack_side_tag(H31, Klen),
    Cnt = al_at(Meta, sm_off_cnt()),
    Live = al_at(Meta, sm_off_live()),
    M1 = i64_vec_set(i64_vec_set(Meta, Moff, Tag), al_wrap((Moff + 1)), NewOff),
    M2 = i64_vec_set(
        i64_vec_set(M1, sm_off_used(), al_wrap((NewOff + Need))),
        sm_off_live(),
        al_wrap((al_wrap((Live - OldBytes)) + Need))
    ),
    case al_truthy(IsNew) of
        true -> i64_vec_set(M2, sm_off_cnt(), al_wrap((Cnt + 1)));
        false -> M2
    end.

%% Update meta counters when allocating one side large-value slot (from bfree if non-empty, else bump).
% !unique: Meta: !i64-vec, -> !i64-vec
% -spec strt_meta_alloc_big(list(integer()), boolean()) -> list(integer()).
strt_meta_alloc_big(Meta, FromFree) ->
    Blive = al_at(Meta, sm_off_blive()),
    case al_truthy(FromFree) of
        true ->
            Bf = al_at(Meta, sm_off_bfree()),
            i64_vec_set(
                i64_vec_set(Meta, sm_off_bfree(), al_wrap((Bf - 1))),
                sm_off_blive(),
                al_wrap((Blive + 1))
            );
        false ->
            Blen = al_at(Meta, sm_off_blen()),
            i64_vec_set(
                i64_vec_set(Meta, sm_off_blen(), al_wrap((Blen + 1))),
                sm_off_blive(),
                al_wrap((Blive + 1))
            )
    end.

%% Update meta counters when freeing one side large-value slot onto bfree.
% !unique: Meta: !i64-vec, -> !i64-vec
% -spec strt_meta_free_big(list(integer())) -> list(integer()).
strt_meta_free_big(Meta) ->
    Bf = al_at(Meta, sm_off_bfree()),
    Blive = al_at(Meta, sm_off_blive()),
    i64_vec_set(
        i64_vec_set(Meta, sm_off_bfree(), al_wrap((Bf + 1))),
        sm_off_blive(),
        case (Blive > 0) of
            true -> al_wrap((Blive - 1));
            false -> 0
        end
    ).

%% Reset side-arena bump/freelist counters after reclaiming an empty bigs vector.
% !unique: Meta: !i64-vec, -> !i64-vec
% -spec strt_meta_reset_bigs(list(integer())) -> list(integer()).
strt_meta_reset_bigs(Meta) ->
    i64_vec_set(i64_vec_set(Meta, sm_off_blen(), 0), sm_off_bfree(), 0).

%% Copy [i..n) entries from src string vector into fresh dst string vector.
% local
% !unique: Dst: (!vec str), -> (!vec str)
% &borrow: Src: (&vec str)
% -spec copy_str_vec(list(string()), list(string()), integer(), integer()) -> list(string()).
copy_str_vec(Src, Dst, I, N) ->
    case (I >= N) of
        true -> Dst;
        false -> copy_str_vec(Src, vec_set(Dst, I, al_at(Src, I)), al_wrap((I + 1)), N)
    end.

%% Grow side bigs vector by ~1.5x (min 16, max 8,388,608) while preserving indices.
% !unique: -> (!vec str)
% &borrow: Bigs: (&vec str)
% -spec strt_grow_bigs(list(string())) -> list(string()).
strt_grow_bigs(Bigs) ->
    Ocap = al_len(Bigs),
    G15 = case (Ocap < 16) of
        true -> 16;
        false -> al_wrap((Ocap + (Ocap bsr 1)))
    end,
    Ncap = case (G15 > sm_max_bigs()) of
        true -> sm_max_bigs();
        false -> G15
    end,
    copy_str_vec(Bigs, al_vec(lists:duplicate(Ncap, "")), 0, Ocap).

%% Copy [i..n) entries from src i32-vec into fresh dst i32-vec.
% local
% !unique: Dst: !i32-vec, -> !i32-vec
% &borrow: Src: &i32-vec
% -spec copy_i32_vec(list(integer()), list(integer()), integer(), integer()) -> list(integer()).
copy_i32_vec(Src, Dst, I, N) ->
    case (I >= N) of
        true -> Dst;
        false -> copy_i32_vec(Src, i32_vec_set(Dst, I, al_at(Src, I)), al_wrap((I + 1)), N)
    end.

%% Grow bfree i32-vec to match ncap (matching bigs capacity so freeing never overflows bfree).
% !unique: -> !i32-vec
% &borrow: Bfree: &i32-vec
% -spec strt_grow_bfree(list(integer()), integer(), integer()) -> list(integer()).
strt_grow_bfree(Bfree, BfreeLen, Ncap) ->
    copy_i32_vec(Bfree, al_vec(lists:duplicate(Ncap, 0)), 0, BfreeLen).

%% Rehash one (tag, soff) slot into an empty bucket of resized meta dst.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% -spec strt_rehash_put(list(integer()), integer(), integer(), integer(), integer()) -> list(integer()).
strt_rehash_put(Dst, Tag, Soff, Slot, Nmask) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((Slot bsl 1)))),
    case (al_at(Dst, Moff) =:= 0) of
        true -> i64_vec_set(i64_vec_set(Dst, Moff, Tag), al_wrap((Moff + 1)), Soff);
        false -> strt_rehash_put(Dst, Tag, Soff, (al_wrap((Slot + 1)) band Nmask), Nmask)
    end.

%% Single-pass meta resize loop: rehashes directly from stored h31 without touching slab.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% &borrow: Old: &i64-vec
% -spec strt_meta_resize_loop(list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
strt_meta_resize_loop(Old, Dst, I, Ocap, Nmask) ->
    case (I >= Ocap) of
        true -> Dst;
        false ->
            Moff = al_wrap((sm_off_slots() + al_wrap((I bsl 1)))),
            Tag = al_at(Old, Moff),
            case (Tag =:= 0) of
                true -> strt_meta_resize_loop(Old, Dst, al_wrap((I + 1)), Ocap, Nmask);
                false ->
                    Soff = al_at(Old, al_wrap((Moff + 1))),
                    strt_meta_resize_loop(
                        Old,
                        strt_rehash_put(Dst, Tag, Soff, (tag_h31(Tag) band Nmask), Nmask),
                        al_wrap((I + 1)),
                        Ocap,
                        Nmask
                    )
            end
    end.

%% Allocate a string metadata table of capacity ncap and rehash all entries in one pass (preserving headers).
% !unique: -> !i64-vec
% &borrow: Old: &i64-vec
% -spec strt_meta_resize_copy(list(integer()), integer()) -> list(integer()).
strt_meta_resize_copy(Old, Ncap) ->
    case (Ncap > sm_max_cap()) of
        true -> error("acr_ets_core: string shard capacity exceeded");
        false ->
            Ocap = al_at(Old, sm_off_cap()),
            Nmask = al_wrap((Ncap - 1)),
            D0 = al_vec(lists:duplicate(al_wrap((sm_off_slots() + al_wrap((Ncap bsl 1)))), 0)),
            D1 = i64_vec_set(
                i64_vec_set(i64_vec_set(D0, sm_off_cap(), Ncap), sm_off_mask(), Nmask),
                sm_off_cnt(),
                al_at(Old, sm_off_cnt())
            ),
            D2 = i64_vec_set(
                i64_vec_set(
                    i64_vec_set(D1, sm_off_used(), al_at(Old, sm_off_used())),
                    sm_off_live(),
                    al_at(Old, sm_off_live())
                ),
                sm_off_blen(),
                al_at(Old, sm_off_blen())
            ),
            D3 = i64_vec_set(
                i64_vec_set(
                    i64_vec_set(D2, sm_off_blive(), al_at(Old, sm_off_blive())),
                    sm_off_seed(),
                    al_at(Old, sm_off_seed())
                ),
                sm_off_bfree(),
                al_at(Old, sm_off_bfree())
            ),
            D4 = i64_vec_set(
                i64_vec_set(D3, sm_off_icap(), al_at(Old, sm_off_icap())),
                sm_off_islab(),
                al_at(Old, sm_off_islab())
            ),
            strt_meta_resize_loop(Old, D4, 0, Ocap, Nmask)
    end.

%% Allocate a 2x-capacity string metadata table and rehash all entries in one pass.
% !unique: -> !i64-vec
% &borrow: Old: &i64-vec
% -spec strt_meta_grow_copy(list(integer())) -> list(integer()).
strt_meta_grow_copy(Old) ->
    Ocap = al_at(Old, sm_off_cap()),
    case (Ocap >= sm_max_cap()) of
        true -> error("acr_ets_core: string shard capacity exceeded");
        false -> strt_meta_resize_copy(Old, al_wrap((Ocap bsl 1)))
    end.

%% Find the exact slot in resized nmeta carrying (tag, soff) by probing from (tag-h31 & nmask).
% local
% &borrow: Nmeta: &i64-vec
% -spec strt_find_by_soff(list(integer()), integer(), integer(), integer(), integer()) -> integer().
strt_find_by_soff(Nmeta, Tag, Soff, Slot, Nmask) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((Slot bsl 1)))),
    Nt = al_at(Nmeta, Moff),
    case (Nt =:= 0) of
        true -> -1;
        false -> case ((Nt =:= Tag) andalso (al_at(Nmeta, al_wrap((Moff + 1))) =:= Soff)) of
            true -> Slot;
            false -> strt_find_by_soff(Nmeta, Tag, Soff, (al_wrap((Slot + 1)) band Nmask), Nmask)
        end
    end.

%% Remap TTL node back-index array from old meta slots to resized nmeta slots.
% !unique: Ntn: !i32-vec, -> !i32-vec
% &borrow: Old: &i64-vec, Nmeta: &i64-vec, Otn: &i32-vec
% -spec strt_remap_tnodes(list(integer()), list(integer()), list(integer()), list(integer()), integer(), integer()) -> list(integer()).
strt_remap_tnodes(Old, Nmeta, Otn, Ntn, I, Ocap) ->
    case (I >= Ocap) of
        true -> Ntn;
        false ->
            Nid = al_at(Otn, I),
            case (Nid < 0) of
                true -> strt_remap_tnodes(Old, Nmeta, Otn, Ntn, al_wrap((I + 1)), Ocap);
                false ->
                    Moff = al_wrap((sm_off_slots() + al_wrap((I bsl 1)))),
                    Tag = al_at(Old, Moff),
                    Soff = al_at(Old, al_wrap((Moff + 1))),
                    Nmask = al_at(Nmeta, sm_off_mask()),
                    Ns = strt_find_by_soff(Nmeta, Tag, Soff, (tag_h31(Tag) band Nmask), Nmask),
                    strt_remap_tnodes(
                        Old,
                        Nmeta,
                        Otn,
                        case (Ns >= 0) of
                            true -> i32_vec_set(Ntn, Ns, Nid);
                            false -> Ntn
                        end,
                        al_wrap((I + 1)),
                        Ocap
                    )
            end
    end.

%% Remap timing-wheel ht-slot back-pointers from old meta slots to resized nmeta slots.
% !unique: W: !i64-vec, -> !i64-vec
% &borrow: Old: &i64-vec, Nmeta: &i64-vec, Otn: &i32-vec
% -spec strt_remap_wheel(list(integer()), list(integer()), list(integer()), list(integer()), integer(), integer()) -> list(integer()).
strt_remap_wheel(Old, Nmeta, Otn, W, I, Ocap) ->
    case (I >= Ocap) of
        true -> W;
        false ->
            Nid = al_at(Otn, I),
            case (Nid < 0) of
                true -> strt_remap_wheel(Old, Nmeta, Otn, W, al_wrap((I + 1)), Ocap);
                false ->
                    Moff = al_wrap((sm_off_slots() + al_wrap((I bsl 1)))),
                    Tag = al_at(Old, Moff),
                    Soff = al_at(Old, al_wrap((Moff + 1))),
                    Nmask = al_at(Nmeta, sm_off_mask()),
                    Ns = strt_find_by_soff(Nmeta, Tag, Soff, (tag_h31(Tag) band Nmask), Nmask),
                    strt_remap_wheel(
                        Old,
                        Nmeta,
                        Otn,
                        case (Ns >= 0) of
                            true -> acr_ets_wheel:wheel_set_ht(W, Nid, Ns);
                            false -> W
                        end,
                        al_wrap((I + 1)),
                        Ocap
                    )
            end
    end.

%% Backward-shift Pass 1 (TTL active): update wheel ht-slot back-pointers using unmodified meta.
% local
% !unique: W: !i64-vec, -> !i64-vec
% &borrow: Meta: &i64-vec, Tn: &i32-vec
% -spec strt_sh_wh_loop(list(integer()), list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
strt_sh_wh_loop(Meta, Tn, W, Mask, Hole, Cur) ->
    Tag = al_at(Meta, al_wrap((sm_off_slots() + al_wrap((Cur bsl 1))))),
    case (Tag =:= 0) of
        true -> W;
        false -> case al_truthy(shift_needed_p(Hole, Cur, (tag_h31(Tag) band Mask), Mask)) of
            true -> Nid = al_at(Tn, Cur),
            W1 = case (Nid >= 0) of
                true -> acr_ets_wheel:wheel_set_ht(W, Nid, Hole);
                false -> W
            end,
            strt_sh_wh_loop(Meta, Tn, W1, Mask, Cur, (al_wrap((Cur + 1)) band Mask));
            false -> strt_sh_wh_loop(Meta, Tn, W, Mask, Hole, (al_wrap((Cur + 1)) band Mask))
        end
    end.

%% Update timing-wheel ht-slot back-pointers prior to deleting slot hole from string meta.
% !unique: W: !i64-vec, -> !i64-vec
% &borrow: Meta: &i64-vec, Tn: &i32-vec
% -spec strt_shift_wheel(list(integer()), list(integer()), list(integer()), integer()) -> list(integer()).
strt_shift_wheel(Meta, Tn, W, Hole) ->
    Mask = al_at(Meta, sm_off_mask()),
    strt_sh_wh_loop(Meta, Tn, W, Mask, Hole, (al_wrap((Hole + 1)) band Mask)).

%% Backward-shift Pass 2 (TTL active): shift tnodes entries and clear vacated tail to -1.
% local
% !unique: Tn: !i32-vec, -> !i32-vec
% &borrow: Meta: &i64-vec
% -spec strt_sh_tn_loop(list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
strt_sh_tn_loop(Meta, Tn, Mask, Hole, Cur) ->
    Tag = al_at(Meta, al_wrap((sm_off_slots() + al_wrap((Cur bsl 1))))),
    case (Tag =:= 0) of
        true -> i32_vec_set(Tn, Hole, -1);
        false -> case al_truthy(shift_needed_p(Hole, Cur, (tag_h31(Tag) band Mask), Mask)) of
            true -> Nid = al_at(Tn, Cur),
            strt_sh_tn_loop(Meta, i32_vec_set(Tn, Hole, Nid), Mask, Cur, (al_wrap((Cur + 1)) band Mask));
            false -> strt_sh_tn_loop(Meta, Tn, Mask, Hole, (al_wrap((Cur + 1)) band Mask))
        end
    end.

%% Shift TTL node index side array prior to deleting slot hole from string meta.
% !unique: Tn: !i32-vec, -> !i32-vec
% &borrow: Meta: &i64-vec
% -spec strt_shift_tnodes(list(integer()), list(integer()), integer()) -> list(integer()).
strt_shift_tnodes(Meta, Tn, Hole) ->
    Mask = al_at(Meta, sm_off_mask()),
    strt_sh_tn_loop(Meta, Tn, Mask, Hole, (al_wrap((Hole + 1)) band Mask)).

%% Backward-shift Pass 3: shift [tag, slab_off] slots in meta and zero vacated tail (0 tombstones).
% local
% !unique: Meta: !i64-vec, -> !i64-vec
% -spec strt_sh_meta_loop(list(integer()), integer(), integer(), integer()) -> list(integer()).
strt_sh_meta_loop(Meta, Mask, Hole, Cur) ->
    Coff = al_wrap((sm_off_slots() + al_wrap((Cur bsl 1)))),
    Tag = al_at(Meta, Coff),
    case (Tag =:= 0) of
        true -> Hoff = al_wrap((sm_off_slots() + al_wrap((Hole bsl 1)))),
        i64_vec_set(i64_vec_set(Meta, Hoff, 0), al_wrap((Hoff + 1)), 0);
        false -> case al_truthy(shift_needed_p(Hole, Cur, (tag_h31(Tag) band Mask), Mask)) of
            true -> Soff = al_at(Meta, al_wrap((Coff + 1))),
            Hoff_1 = al_wrap((sm_off_slots() + al_wrap((Hole bsl 1)))),
            M1 = i64_vec_set(i64_vec_set(Meta, Hoff_1, Tag), al_wrap((Hoff_1 + 1)), Soff),
            strt_sh_meta_loop(M1, Mask, Cur, (al_wrap((Cur + 1)) band Mask));
            false -> strt_sh_meta_loop(Meta, Mask, Hole, (al_wrap((Cur + 1)) band Mask))
        end
    end.

%% Delete occupied string slot hole via backward-shift and decrement cnt and slab-live.
% !unique: Meta: !i64-vec, -> !i64-vec
% &borrow: Slab: &u8-vec
% -spec strt_del_slot(list(integer()), list(integer()), integer()) -> list(integer()).
strt_del_slot(Meta, Slab, Hole) ->
    Eb = strt_slot_entry_bytes(Meta, Slab, Hole),
    Mask = al_at(Meta, sm_off_mask()),
    Cnt = al_at(Meta, sm_off_cnt()),
    Live = al_at(Meta, sm_off_live()),
    M1 = strt_sh_meta_loop(Meta, Mask, Hole, (al_wrap((Hole + 1)) band Mask)),
    i64_vec_set(
        i64_vec_set(
            M1,
            sm_off_cnt(),
            case (Cnt > 0) of
                true -> al_wrap((Cnt - 1));
                false -> 0
            end
        ),
        sm_off_live(),
        case (Live > Eb) of
            true -> al_wrap((Live - Eb));
            false -> 0
        end
    ).

%% Materialize the stored key string at occupied slot s.
% local
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_slot_key_at(list(integer()), list(integer()), integer()) -> string().
strt_slot_key_at(Meta, Slab, S) ->
    Moff = al_wrap((sm_off_slots() + al_wrap((S bsl 1)))),
    Tag = al_at(Meta, Moff),
    Soff = al_at(Meta, al_wrap((Moff + 1))),
    case al_truthy(tag_large_key_p(Tag)) of
        true -> slab_read_str(Slab, al_wrap((Soff + 8)), u8_vec_u32_at(Slab, Soff));
        false -> slab_read_str(Slab, Soff, tag_klen(Tag))
    end.

%% Collect all live string keys in descending slot order (O(cap), no sort or reverse).
% local
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_keys_loop(list(integer()), list(integer()), integer(), list(string())) -> list(string()).
strt_keys_loop(Meta, Slab, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> case (al_at(Meta, al_wrap((sm_off_slots() + al_wrap((I bsl 1))))) =:= 0) of
            true -> strt_keys_loop(Meta, Slab, al_wrap((I - 1)), Acc);
            false -> strt_keys_loop(Meta, Slab, al_wrap((I - 1)), al_cons(strt_slot_key_at(Meta, Slab, I), Acc))
        end
    end.

%% Return all live string keys currently stored in the hybrid table.
% &borrow: Meta: &i64-vec, Slab: &u8-vec
% -spec strt_keys(list(integer()), list(integer())) -> list(string()).
strt_keys(Meta, Slab) ->
    strt_keys_loop(Meta, Slab, al_wrap((al_at(Meta, sm_off_cap()) - 1)), nil).

%% Read all present keys from a batch list into (key . val) pairs using the table's HashDoS seed.
% &borrow: Meta: &i64-vec, Slab: &u8-vec, Bigs: (&vec str)
% -spec strt_read_many(list(integer()), list(integer()), list(string()), list(string()), list({string(), string()})) -> list({string(), string()}).
strt_read_many(Meta, Slab, Bigs, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            V = strt_get(Meta, Slab, Bigs, K, hash_str31(hash_str60_seeded(K, strt_seed(Meta)))),
            strt_read_many(
                Meta,
                Slab,
                Bigs,
                al_cdr(Keys),
                case (V =:= nil orelse V =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(K, V), Acc)
                end
            )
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

al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->
    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;
al_vec_sub(_, _, _) -> erlang:error(badarg).

