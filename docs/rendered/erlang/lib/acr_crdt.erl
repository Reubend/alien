% [Alien pure view (erlang) | 107 fns, 8 structs | 0 effectful]
-module(acr_crdt).
-export([crdt_fx_cap/0, crdt_mv_max_entries/0, gcounter_new/0, gcounter_inc/3, gcounter_value/1, gcounter_merge/2, pncounter_new/0, pncounter_inc/3, pncounter_dec/3, pncounter_value/1, pncounter_merge/2, lww_new/3, lww_merge/2, lww_set/4, lww_get/1, lww_ts/1, lww_replica/1, orset_new/0, orset_add/3, orset_remove/2, orset_contains/2, orset_elements/1, orset_merge/2, mvreg_new/0, mvreg_set/3, mvreg_get/1, mvreg_merge/2, gcounter_encode/1, gcounter_decode/1, pncounter_encode/1, pncounter_decode/1, lww_encode/1, lww_decode/1, orset_encode/1, orset_decode/1, mvreg_encode/1, mvreg_decode/1, crdt_tag_rank/1, crdt_same_variant/2, crdt_merge/2, crdt_encode/1, crdt_decode/1]).

%% Grow-only counter mapping replica id to its non-negative local count.
-record(gcounter, {counts}).

%% Positive-negative counter represented as a pair of grow-only counters.
-record(pncounter, {pos, neg}).

%% Last-write-wins register carrying a string value, timestamp, and replica id.
-record(lwwregister, {val, ts, replica}).

%% Observed-remove add-wins set: per-element dot sets, tombstoned dots, and per-replica dot clocks.
-record(orset, {adds, tombstones, clocks}).

%% Single causally-tagged value entry inside a multi-value register.
-record(mventry, {vc, val}).

%% Multi-value register holding all mutually concurrent (vector-clock, value) entries.
-record(mvregister, {entries}).

%% Precomputed canonical key and positive vector-clock summary for one MVEntry during normalization.
-record(mvprep, {key, entry, vc, pairs, cnt, sum, pk, pv}).

%% Tagged CRDT envelope for uniform wire transport and SWIM anti-entropy gossip.
%% -type crdtval() :: {crdtgcounter, gcounter()} | {crdtpncounter, pncounter()} | {crdtlww, lwwregister()} | {crdtorset, orset()} | {crdtmvreg, mvregister()}.

% module acr_crdt

make_gcounter(Counts) -> #gcounter{counts = Counts}.
gcounter_p(X) -> is_record(X, gcounter).
gcounter_counts(#gcounter{counts = Val}) -> Val.
gcounter_with_counts(Rec, Val) -> Rec#gcounter{counts = Val}.

make_pncounter(Pos, Neg) -> #pncounter{pos = Pos, neg = Neg}.
pncounter_p(X) -> is_record(X, pncounter).
pncounter_pos(#pncounter{pos = Val}) -> Val.
pncounter_with_pos(Rec, Val) -> Rec#pncounter{pos = Val}.
pncounter_neg(#pncounter{neg = Val}) -> Val.
pncounter_with_neg(Rec, Val) -> Rec#pncounter{neg = Val}.

make_lwwregister(Val, Ts, Replica) -> #lwwregister{val = Val, ts = Ts, replica = Replica}.
lwwregister_p(X) -> is_record(X, lwwregister).
lwwregister_val(#lwwregister{val = Val}) -> Val.
lwwregister_with_val(Rec, Val) -> Rec#lwwregister{val = Val}.
lwwregister_ts(#lwwregister{ts = Val}) -> Val.
lwwregister_with_ts(Rec, Val) -> Rec#lwwregister{ts = Val}.
lwwregister_replica(#lwwregister{replica = Val}) -> Val.
lwwregister_with_replica(Rec, Val) -> Rec#lwwregister{replica = Val}.

make_orset(Adds, Tombstones, Clocks) -> #orset{adds = Adds, tombstones = Tombstones, clocks = Clocks}.
orset_p(X) -> is_record(X, orset).
orset_adds(#orset{adds = Val}) -> Val.
orset_with_adds(Rec, Val) -> Rec#orset{adds = Val}.
orset_tombstones(#orset{tombstones = Val}) -> Val.
orset_with_tombstones(Rec, Val) -> Rec#orset{tombstones = Val}.
orset_clocks(#orset{clocks = Val}) -> Val.
orset_with_clocks(Rec, Val) -> Rec#orset{clocks = Val}.

make_mventry(Vc, Val) -> #mventry{vc = Vc, val = Val}.
mventry_p(X) -> is_record(X, mventry).
mventry_vc(#mventry{vc = Val}) -> Val.
mventry_with_vc(Rec, Val) -> Rec#mventry{vc = Val}.
mventry_val(#mventry{val = Val}) -> Val.
mventry_with_val(Rec, Val) -> Rec#mventry{val = Val}.

make_mvregister(Entries) -> #mvregister{entries = Entries}.
mvregister_p(X) -> is_record(X, mvregister).
mvregister_entries(#mvregister{entries = Val}) -> Val.
mvregister_with_entries(Rec, Val) -> Rec#mvregister{entries = Val}.

%% Compare two strings bytewise starting at index i; returns t iff a < b.
% local
% -spec str_lt_at(string(), string(), integer(), integer(), integer()) -> boolean().
str_lt_at(A, B, I, La, Lb) ->
    case ((I =:= La) andalso (I =:= Lb)) of
        true -> nil;
        false -> case (I =:= La) of
            true -> true;
            false -> case (I =:= Lb) of
                true -> nil;
                false -> Ba = al_at(A, I),
                Bb = al_at(B, I),
                case (Ba < Bb) of
                    true -> true;
                    false -> case (Ba > Bb) of
                        true -> nil;
                        false -> str_lt_at(A, B, al_wrap((I + 1)), La, Lb)
                    end
                end
            end
        end
    end.

%% Strict lexicographic bytewise less-than on strings.
% local
% -spec str_lt(string(), string()) -> boolean().
str_lt(A, B) ->
    str_lt_at(A, B, 0, al_len(A), al_len(B)).

%% Return the maximum of two fixnums.
% local
% -spec fx_max(integer(), integer()) -> integer().
fx_max(A, B) ->
    case (A > B) of
        true -> A;
        false -> B
    end.

%% Largest non-negative 61-bit fixnum: every counter, clock, seq and wire integer is bounded by it.
% -spec crdt_fx_cap() -> integer().
crdt_fx_cap() ->
    1152921504606846975.

%% Maximum number of concurrent MV-Register entries admitted from the wire (bounds quadratic merge work).
% -spec crdt_mv_max_entries() -> integer().
crdt_mv_max_entries() ->
    1024.

%% Maximum total vector-clock components across all entries of one wire MV-Register (bounds O(N^2 * K) DoS).
% local
% -spec crdt_mv_max_vc_entries() -> integer().
crdt_mv_max_vc_entries() ->
    65536.

%% Saturating addition of two non-negative fixnums, clamped at crdt-fx-cap instead of wrapping negative.
% local
% -spec sat_add(integer(), integer()) -> integer().
sat_add(A, B) ->
    case (B > al_wrap((crdt_fx_cap() - A))) of
        true -> crdt_fx_cap();
        false -> al_wrap((A + B))
    end.

%% Reverse-append a list of strings onto a tail list.
% local
% -spec rev_append_str(list(string()), list(string())) -> list(string()).
rev_append_str(Xs, Tail) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tail;
        false -> rev_append_str(al_cdr(Xs), al_cons(al_car(Xs), Tail))
    end.

%% Merge two ascending lists of strings in O(n) time and O(1) stack.
% local
% -spec merge_str_lists(list(string()), list(string()), list(string())) -> list(string()).
merge_str_lists(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> rev_append_str(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> rev_append_str(Acc, A);
            false -> case al_truthy(str_lt(al_car(B), al_car(A))) of
                true -> merge_str_lists(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> merge_str_lists(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Wrap each string in a singleton run for bottom-up merge sort.
% local
% -spec msort_str_init(list(string()), list(list(string()))) -> list(list(string())).
msort_str_init(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> msort_str_init(al_cdr(Xs), al_cons([al_car(Xs)], Acc))
    end.

%% Perform one pairwise merge pass over sorted string runs.
% local
% -spec msort_str_pass(list(list(string())), list(list(string()))) -> list(list(string())).
msort_str_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_cons(al_car(Runs), Acc);
            false -> msort_str_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(merge_str_lists(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Repeatedly merge string runs until a single sorted list remains.
% local
% -spec msort_str_all(list(list(string()))) -> list(string()).
msort_str_all(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> msort_str_all(msort_str_pass(Runs, nil))
        end
    end.

%% Sort a list of strings in ascending bytewise order.
% local
% -spec sort_strings(list(string())) -> list(string()).
sort_strings(Xs) ->
    msort_str_all(msort_str_init(Xs, nil)).

%% Join a reversed list of string chunks into one string in O(N) total time via bytes-concat.
% local
% -spec join_chunks(list(string()), string()) -> string().
join_chunks(Chunks, Acc) ->
    case (al_len(Acc) =:= 0) of
        true -> bytes_concat(lists:reverse(Chunks));
        false -> bytes_concat(lists:reverse(al_cons(Acc, Chunks)))
    end.

%% Pointwise maximum merge of keys from ks in src into dst (keeping only positive entries).
% local
% -spec merge_i64_map_keys(list(string()), #{string() => integer()}, #{string() => integer()}) -> #{string() => integer()}.
merge_i64_map_keys(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            Sv = al_map_get_or(Src, K, 0),
            Dv = al_map_get_or(Dst, K, 0),
            Mv = fx_max(Sv, Dv),
            merge_i64_map_keys(
                al_cdr(Ks),
                Src,
                case (Mv > 0) of
                    true -> al_put(Dst, K, Mv);
                    false -> Dst
                end
            )
    end.

%% Pointwise maximum of two non-negative (map str i64) maps.
% local
% -spec merge_i64_maps(#{string() => integer()}, #{string() => integer()}) -> #{string() => integer()}.
merge_i64_maps(A, B) ->
    merge_i64_map_keys(maps:keys(B), B, merge_i64_map_keys(maps:keys(A), A, #{})).

%% Union keys ks into a (map str bool) set.
% local
% -spec union_bool_keys(list(string()), #{string() => boolean()}) -> #{string() => boolean()}.
union_bool_keys(Ks, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> union_bool_keys(al_cdr(Ks), al_put(Dst, al_car(Ks), true))
    end.

%% Union two (map str bool) sets.
% local
% -spec union_bool_maps(#{string() => boolean()}, #{string() => boolean()}) -> #{string() => boolean()}.
union_bool_maps(A, B) ->
    union_bool_keys(maps:keys(B), union_bool_keys(maps:keys(A), #{})).

%% Create an empty grow-only counter with zero count for all replicas.
% -spec gcounter_new() -> gcounter().
gcounter_new() ->
    make_gcounter(#{}).

%% Increment replica's counter slot by delta, saturating at crdt-fx-cap (non-positive deltas are ignored).
% -spec gcounter_inc(gcounter(), string(), integer()) -> gcounter().
gcounter_inc(Gc, Replica, Delta) ->
    case (Delta =< 0) of
        true -> Gc;
        false ->
            M = gcounter_counts(Gc),
            Cur = al_map_get_or(M, Replica, 0),
            make_gcounter(al_put(M, Replica, sat_add(Cur, Delta)))
    end.

%% Saturating sum of all values in a counter map over its key list.
% local
% -spec sum_counts_loop(list(string()), #{string() => integer()}, integer()) -> integer().
sum_counts_loop(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> sum_counts_loop(al_cdr(Ks), M, sat_add(Acc, al_map_get_or(M, al_car(Ks), 0)))
    end.

%% Return the total value of a grow-only counter across all replicas (saturating at crdt-fx-cap).
% -spec gcounter_value(gcounter()) -> integer().
gcounter_value(Gc) ->
    M = gcounter_counts(Gc),
    sum_counts_loop(maps:keys(M), M, 0).

%% Semilattice join of two grow-only counters via pointwise maximum.
% -spec gcounter_merge(gcounter(), gcounter()) -> gcounter().
gcounter_merge(A, B) ->
    make_gcounter(merge_i64_maps(gcounter_counts(A), gcounter_counts(B))).

%% Create an empty positive-negative counter with value 0.
% -spec pncounter_new() -> pncounter().
pncounter_new() ->
    make_pncounter(gcounter_new(), gcounter_new()).

%% Increment replica's positive counter by delta (non-positive deltas are ignored).
% -spec pncounter_inc(pncounter(), string(), integer()) -> pncounter().
pncounter_inc(Pn, Replica, Delta) ->
    make_pncounter(gcounter_inc(pncounter_pos(Pn), Replica, Delta), pncounter_neg(Pn)).

%% Increment replica's negative counter by delta (non-positive deltas are ignored).
% -spec pncounter_dec(pncounter(), string(), integer()) -> pncounter().
pncounter_dec(Pn, Replica, Delta) ->
    make_pncounter(pncounter_pos(Pn), gcounter_inc(pncounter_neg(Pn), Replica, Delta)).

%% Return the signed net value (pos - neg) of a PN-Counter.
% -spec pncounter_value(pncounter()) -> integer().
pncounter_value(Pn) ->
    al_wrap((gcounter_value(pncounter_pos(Pn)) - gcounter_value(pncounter_neg(Pn)))).

%% Semilattice join of two PN-Counters by merging pos and neg G-Counters independently.
% -spec pncounter_merge(pncounter(), pncounter()) -> pncounter().
pncounter_merge(A, B) ->
    make_pncounter(
        gcounter_merge(pncounter_pos(A), pncounter_pos(B)),
        gcounter_merge(pncounter_neg(A), pncounter_neg(B))
    ).

%% Create a new LWW-Register with initial value, timestamp, and replica id.
% -spec lww_new(string(), integer(), string()) -> lwwregister().
lww_new(Val, Ts, Replica) ->
    make_lwwregister(Val, Ts, Replica).

%% Strict total order on LWWRegister: (ts, replica, val) lexicographically.
% local
% -spec lww_lt(lwwregister(), lwwregister()) -> boolean().
lww_lt(A, B) ->
    Ta = lwwregister_ts(A),
    Tb = lwwregister_ts(B),
    case (Ta < Tb) of
        true -> true;
        false -> case (Ta > Tb) of
            true -> nil;
            false -> Ra = lwwregister_replica(A),
            Rb = lwwregister_replica(B),
            case al_truthy(str_lt(Ra, Rb)) of
                true -> true;
                false -> case al_truthy(str_lt(Rb, Ra)) of
                    true -> nil;
                    false -> str_lt(lwwregister_val(A), lwwregister_val(B))
                end
            end
        end
    end.

%% Semilattice join of two LWW-Registers using deterministic (ts, replica, val) ordering.
% -spec lww_merge(lwwregister(), lwwregister()) -> lwwregister().
lww_merge(A, B) ->
    case al_truthy(lww_lt(A, B)) of
        true -> B;
        false -> A
    end.

%% Monotonically update an LWW-Register by merging with a candidate (val, ts, replica) write.
% -spec lww_set(lwwregister(), string(), integer(), string()) -> lwwregister().
lww_set(Reg, Val, Ts, Replica) ->
    lww_merge(Reg, make_lwwregister(Val, Ts, Replica)).

%% Read the current string value stored in an LWW-Register.
% -spec lww_get(lwwregister()) -> string().
lww_get(Reg) ->
    lwwregister_val(Reg).

%% Read the winning timestamp stored in an LWW-Register.
% -spec lww_ts(lwwregister()) -> integer().
lww_ts(Reg) ->
    lwwregister_ts(Reg).

%% Read the winning replica id stored in an LWW-Register.
% -spec lww_replica(lwwregister()) -> string().
lww_replica(Reg) ->
    lwwregister_replica(Reg).

%% Create an empty observed-remove set.
% -spec orset_new() -> orset().
orset_new() ->
    make_orset(#{}, #{}, #{}).

%% Format a collision-free length-prefixed dot tag "(replica, seq)".
% local
% -spec make_dot(string(), integer()) -> string().
make_dot(Replica, Seq) ->
    (al_str(al_len(Replica)) ++ ":" ++ Replica ++ ":" ++ al_str(Seq)).

%% Add elem to the OR-Set from replica, minting a fresh (replica, clocks[replica] + 1) dot.
%% The decoder guarantees every dot is <= its replica clock, so the minted dot is fresh; a
%% replica whose clock reached crdt-fx-cap cannot mint and the state is returned unchanged.
% -spec orset_add(orset(), string(), string()) -> orset().
orset_add(S, Replica, Elem) ->
    Clocks = orset_clocks(S),
    CurSeq = al_map_get_or(Clocks, Replica, 0),
    case (CurSeq >= crdt_fx_cap()) of
        true -> S;
        false ->
            NextSeq = al_wrap((1 + CurSeq)),
            Dot = make_dot(Replica, NextSeq),
            Adds = orset_adds(S),
            CurDots = al_map_get_or(Adds, Elem, #{}),
            NewDots = al_put(CurDots, Dot, true),
            make_orset(al_put(Adds, Elem, NewDots), orset_tombstones(S), al_put(Clocks, Replica, NextSeq))
    end.

%% Remove elem from the OR-Set by tombstoning all currently observed dots of elem.
% -spec orset_remove(orset(), string()) -> orset().
orset_remove(S, Elem) ->
    Adds = orset_adds(S),
    case maps:is_key(Elem, Adds) of
        true ->
            Edots = maps:get(Elem, Adds, nil),
            NewTombs = union_bool_maps(orset_tombstones(S), Edots),
            make_orset(Adds, NewTombs, orset_clocks(S));
        false -> S
    end.

%% Return t iff at least one dot in ds is absent from tombstones.
% local
% -spec any_live_dot(list(string()), #{string() => boolean()}) -> boolean().
any_live_dot(Ds, Tombs) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_car(Ds), Tombs)) of
            true -> true;
            false -> any_live_dot(al_cdr(Ds), Tombs)
        end
    end.

%% Return t iff elem is currently present (has at least one non-tombstoned dot).
% -spec orset_contains(orset(), string()) -> boolean().
orset_contains(S, Elem) ->
    Adds = orset_adds(S),
    case maps:is_key(Elem, Adds) of
        true -> any_live_dot(maps:keys(maps:get(Elem, Adds, nil)), orset_tombstones(S));
        false -> nil
    end.

%% Collect all elements in ks that have at least one live dot.
% local
% -spec collect_live_elems(list(string()), #{string() => #{string() => boolean()}}, #{string() => boolean()}, list(string())) -> list(string()).
collect_live_elems(Ks, Adds, Tombs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            E = al_car(Ks),
            Edots = maps:get(E, Adds, nil),
            collect_live_elems(
                al_cdr(Ks),
                Adds,
                Tombs,
                case al_truthy(any_live_dot(maps:keys(Edots), Tombs)) of
                    true -> al_cons(E, Acc);
                    false -> Acc
                end
            )
    end.

%% Return the sorted list of all elements currently present in the OR-Set.
% -spec orset_elements(orset()) -> list(string()).
orset_elements(S) ->
    Adds = orset_adds(S),
    sort_strings(collect_live_elems(maps:keys(Adds), Adds, orset_tombstones(S), nil)).

%% Merge per-element dot sets from src into dst over keys ks.
% local
% -spec merge_adds_keys(list(string()), #{string() => #{string() => boolean()}}, #{string() => #{string() => boolean()}}) -> #{string() => #{string() => boolean()}}.
merge_adds_keys(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            Sdots = maps:get(K, Src, nil),
            Ndots = case maps:is_key(K, Dst) of
                true -> union_bool_maps(maps:get(K, Dst, nil), Sdots);
                false -> union_bool_maps(Sdots, #{})
            end,
            merge_adds_keys(al_cdr(Ks), Src, al_put(Dst, K, Ndots))
    end.

%% Semilattice join of two OR-Sets: union of adds, union of tombstones, pointwise max of clocks.
% -spec orset_merge(orset(), orset()) -> orset().
orset_merge(A, B) ->
    Adds1 = merge_adds_keys(maps:keys(orset_adds(A)), orset_adds(A), #{}),
    Adds2 = merge_adds_keys(maps:keys(orset_adds(B)), orset_adds(B), Adds1),
    Tombs = union_bool_maps(orset_tombstones(A), orset_tombstones(B)),
    Clocks = merge_i64_maps(orset_clocks(A), orset_clocks(B)),
    make_orset(Adds2, Tombs, Clocks).

%% Create an empty multi-value register with no concurrent values.
% -spec mvreg_new() -> mvregister().
mvreg_new() ->
    make_mvregister(nil).

%% Compute the pointwise maximum vector clock across all entries in xs.
% local
% -spec vc_lub_entries(list(mventry()), #{string() => integer()}) -> #{string() => integer()}.
vc_lub_entries(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> vc_lub_entries(al_cdr(Xs), merge_i64_maps(Acc, mventry_vc(al_car(Xs))))
    end.

%% Write val from replica, advancing the least upper bound of all observed vector clocks.
%% A replica whose clock component reached crdt-fx-cap cannot advance; the register is returned unchanged.
% -spec mvreg_set(mvregister(), string(), string()) -> mvregister().
mvreg_set(Reg, Replica, Val) ->
    Lub = vc_lub_entries(mvregister_entries(Reg), #{}),
    CurC = al_map_get_or(Lub, Replica, 0),
    case (CurC >= crdt_fx_cap()) of
        true -> Reg;
        false -> make_mvregister([make_mventry(al_put(Lub, Replica, al_wrap((1 + CurC))), Val)])
    end.

%% Extract the list of values from MVEntry records.
% local
% -spec mv_extract_vals(list(mventry()), list(string())) -> list(string()).
mv_extract_vals(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> mv_extract_vals(al_cdr(Xs), al_cons(mventry_val(al_car(Xs)), Acc))
    end.

%% Return the sorted list of all currently concurrent values in the MV-Register.
% -spec mvreg_get(mvregister()) -> list(string()).
mvreg_get(Reg) ->
    sort_strings(mv_extract_vals(mvregister_entries(Reg), nil)).

make_mvprep(Key, Entry, Vc, Pairs, Cnt, Sum, Pk, Pv) -> #mvprep{key = Key, entry = Entry, vc = Vc, pairs = Pairs, cnt = Cnt, sum = Sum, pk = Pk, pv = Pv}.
mvprep_p(X) -> is_record(X, mvprep).
mvprep_key(#mvprep{key = Val}) -> Val.
mvprep_with_key(Rec, Val) -> Rec#mvprep{key = Val}.
mvprep_entry(#mvprep{entry = Val}) -> Val.
mvprep_with_entry(Rec, Val) -> Rec#mvprep{entry = Val}.
mvprep_vc(#mvprep{vc = Val}) -> Val.
mvprep_with_vc(Rec, Val) -> Rec#mvprep{vc = Val}.
mvprep_pairs(#mvprep{pairs = Val}) -> Val.
mvprep_with_pairs(Rec, Val) -> Rec#mvprep{pairs = Val}.
mvprep_cnt(#mvprep{cnt = Val}) -> Val.
mvprep_with_cnt(Rec, Val) -> Rec#mvprep{cnt = Val}.
mvprep_sum(#mvprep{sum = Val}) -> Val.
mvprep_with_sum(Rec, Val) -> Rec#mvprep{sum = Val}.
mvprep_pk(#mvprep{pk = Val}) -> Val.
mvprep_with_pk(Rec, Val) -> Rec#mvprep{pk = Val}.
mvprep_pv(#mvprep{pv = Val}) -> Val.
mvprep_with_pv(Rec, Val) -> Rec#mvprep{pv = Val}.

%% Single-pass scan over sorted vector-clock keys building the canonical key string, positive (k . v) pairs,
%% positive count, saturating sum, and peak component (pk, pv) for O(1) non-domination rejection.
% local
% -spec prep_vc_loop(list(string()), #{string() => integer()}, list(string()), list({string(), integer()}), integer(), integer(), string(), integer()) -> {string(), list({string(), integer()}), integer(), integer(), string(), integer()}.
prep_vc_loop(Ks, Vc, Chunks, Pairs, Cnt, Sum, Pk, Pv) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, join_chunks(Chunks, ""), Pairs, Cnt, Sum, Pk, Pv};
        false ->
            K = al_car(Ks),
            V = al_map_get_or(Vc, K, 0),
            Chunk = (al_str(al_len(K)) ++ ":" ++ K ++ "=" ++ al_str(V) ++ ";"),
            case (V > 0) of
                true ->
                    Better = (V > Pv),
                    prep_vc_loop(
                        al_cdr(Ks),
                        Vc,
                        al_cons(Chunk, Chunks),
                        al_cons(al_cons(K, V), Pairs),
                        al_wrap((Cnt + 1)),
                        sat_add(Sum, V),
                        case al_truthy(Better) of
                            true -> K;
                            false -> Pk
                        end,
                        case al_truthy(Better) of
                            true -> V;
                            false -> Pv
                        end
                    );
                false -> prep_vc_loop(al_cdr(Ks), Vc, al_cons(Chunk, Chunks), Pairs, Cnt, Sum, Pk, Pv)
            end
    end.

%% Precompute canonical key and vector-clock summary for one MVEntry once before sorting and filtering.
% local
% -spec prep_mventry(mventry()) -> mvprep().
prep_mventry(E) ->
    Vc = mventry_vc(E),
    V = mventry_val(E),
    {values, Cks, Pairs, Cnt, Sum, Pk, Pv} = prep_vc_loop(sort_strings(maps:keys(Vc)), Vc, nil, nil, 0, 0, "", 0),
    make_mvprep(
        (al_str(al_len(Cks)) ++ ":" ++ Cks ++ al_str(al_len(V)) ++ ":" ++ V),
        E,
        Vc,
        Pairs,
        Cnt,
        Sum,
        Pk,
        Pv
    ).

%% Return t iff every positive (k . v) pair in ps has v <= b[k] (zero map-keys allocation).
% local
% -spec prep_vc_leq(list({string(), integer()}), #{string() => integer()}) -> boolean().
prep_vc_leq(Ps, B) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (al_cdr(al_car(Ps)) > al_map_get_or(B, al_car(al_car(Ps)), 0)) of
            true -> nil;
            false -> prep_vc_leq(al_cdr(Ps), B)
        end
    end.

%% Return t iff prepared entry a is strictly causally dominated by prepared entry b.
% local
% -spec prep_vc_lt(mvprep(), mvprep()) -> boolean().
prep_vc_lt(A, B) ->
    Sa = mvprep_sum(A),
    Sb = mvprep_sum(B),
    Pv = mvprep_pv(A),
    case (mvprep_cnt(A) > mvprep_cnt(B)) of
        true -> nil;
        false -> case (Sa > Sb) of
            true -> nil;
            false -> case ((Sa =:= Sb) andalso (Sb < crdt_fx_cap())) of
                true -> nil;
                false -> case ((Pv > 0) andalso (Pv > al_map_get_or(mvprep_vc(B), mvprep_pk(A), 0))) of
                    true -> nil;
                    false -> case (not al_truthy(prep_vc_leq(mvprep_pairs(A), mvprep_vc(B)))) of
                        true -> nil;
                        false -> case (Sa < Sb) of
                            true -> true;
                            false -> (not al_truthy(prep_vc_leq(mvprep_pairs(B), mvprep_vc(A))))
                        end
                    end
                end
            end
        end
    end.

%% Return t iff prepared entry p is strictly dominated by any entry in all.
% local
% -spec prep_dominated(mvprep(), list(mvprep())) -> boolean().
prep_dominated(P, All) ->
    case (All =:= nil orelse All =:= []) of
        true -> nil;
        false -> case al_truthy(prep_vc_lt(P, al_car(All))) of
            true -> true;
            false -> prep_dominated(P, al_cdr(All))
        end
    end.

%% Filter prepared entries xs, keeping only entries not strictly dominated by any entry in all.
% local
% -spec filter_maximal_prep(list(mvprep()), list(mvprep()), list(mventry())) -> list(mventry()).
filter_maximal_prep(Xs, All, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Xs),
            filter_maximal_prep(
                al_cdr(Xs),
                All,
                case al_truthy(prep_dominated(P, All)) of
                    true -> Acc;
                    false -> al_cons(mvprep_entry(P), Acc)
                end
            )
    end.

%% Reverse-append MVEntry list onto tail.
% local
% -spec rev_append_mv(list(mventry()), list(mventry())) -> list(mventry()).
rev_append_mv(Xs, Tail) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tail;
        false -> rev_append_mv(al_cdr(Xs), al_cons(al_car(Xs), Tail))
    end.

%% Reverse-append MVPrep list onto tail.
% local
% -spec rev_append_prep(list(mvprep()), list(mvprep())) -> list(mvprep()).
rev_append_prep(Xs, Tail) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tail;
        false -> rev_append_prep(al_cdr(Xs), al_cons(al_car(Xs), Tail))
    end.

%% Append two MVEntry lists in O(1) stack via two tail-recursive reverse-appends.
% local
% -spec append_mventries(list(mventry()), list(mventry())) -> list(mventry()).
append_mventries(A, B) ->
    rev_append_mv(rev_append_mv(A, nil), B).

%% Merge two ascending MVPrep lists using precomputed canonical keys (zero key recomputation).
% local
% -spec merge_prep_lists(list(mvprep()), list(mvprep()), list(mvprep())) -> list(mvprep()).
merge_prep_lists(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> rev_append_prep(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> rev_append_prep(Acc, A);
            false -> case al_truthy(str_lt(mvprep_key(al_car(B)), mvprep_key(al_car(A)))) of
                true -> merge_prep_lists(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> merge_prep_lists(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Wrap each prepared MVEntry in a singleton run for bottom-up merge sort.
% local
% -spec msort_prep_init(list(mventry()), list(list(mvprep()))) -> list(list(mvprep())).
msort_prep_init(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> msort_prep_init(al_cdr(Xs), al_cons([prep_mventry(al_car(Xs))], Acc))
    end.

%% Perform one pairwise merge pass over sorted MVPrep runs.
% local
% -spec msort_prep_pass(list(list(mvprep())), list(list(mvprep()))) -> list(list(mvprep())).
msort_prep_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_cons(al_car(Runs), Acc);
            false -> msort_prep_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(merge_prep_lists(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Repeatedly merge MVPrep runs until one sorted list remains.
% local
% -spec msort_prep_all(list(list(mvprep()))) -> list(mvprep()).
msort_prep_all(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> msort_prep_all(msort_prep_pass(Runs, nil))
        end
    end.

%% Deduplicate adjacent equal precomputed keys in a sorted MVPrep list.
% local
% -spec dedup_sorted_prep(list(mvprep()), string() | nil, list(mvprep())) -> list(mvprep()).
dedup_sorted_prep(Xs, PrevKey, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> rev_append_prep(Acc, nil);
        false ->
            P = al_car(Xs),
            K = mvprep_key(P),
            case ((not (PrevKey =:= nil orelse PrevKey =:= [])) andalso (K =:= PrevKey)) of
                true -> dedup_sorted_prep(al_cdr(Xs), PrevKey, Acc);
                false -> dedup_sorted_prep(al_cdr(Xs), K, al_cons(P, Acc))
            end
    end.

%% Canonical MV entry set: precompute keys/summaries once, sort, deduplicate, and keep maximal entries.
% local
% -spec mv_normalize(list(mventry())) -> list(mventry()).
mv_normalize(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false ->
            Sorted = msort_prep_all(msort_prep_init(Xs, nil)),
            Uniq = dedup_sorted_prep(Sorted, nil, nil),
            Maxed = filter_maximal_prep(Uniq, Uniq, nil),
            rev_append_mv(Maxed, nil)
    end.

%% Semilattice join of two MV-Registers: maximal undominated (vc, val) entries, sorted and deduplicated.
% -spec mvreg_merge(mvregister(), mvregister()) -> mvregister().
mvreg_merge(A, B) ->
    make_mvregister(mv_normalize(append_mventries(mvregister_entries(A), mvregister_entries(B)))).

%% Encode a string with length prefix "<len>:<bytes>".
% local
% -spec enc_str(string()) -> string().
enc_str(S) ->
    (al_str(al_len(S)) ++ ":" ++ S).

%% Encode a signed fixnum terminated by ";".
% local
% -spec enc_i64(integer()) -> string().
enc_i64(N) ->
    (al_str(N) ++ ";").

%% Parse canonical unsigned decimal digits from pos up to byte delim (-1 means end of string),
%% rejecting empty input, leading zeros, and any value above crdt-fx-cap before it can overflow.
% local
% -spec dec_uint_until(string(), integer(), integer(), integer(), integer(), integer()) -> {integer(), integer()} | nil.
dec_uint_until(S, Pos, N, Delim, Acc, Ndig) ->
    case (Pos >= N) of
        true ->
            case ((Delim =:= -1) andalso (Ndig > 0)) of
                true -> al_cons(Acc, Pos);
                false -> nil
            end;
        false ->
            B = al_at(S, Pos),
            case (B =:= Delim) of
                true -> case (Ndig > 0) of
                    true -> al_cons(Acc, al_wrap((Pos + 1)));
                    false -> nil
                end;
                false -> case ((B >= 48) andalso (B =< 57)) of
                    true -> D = al_wrap((B - 48)),
                    case ((Ndig =:= 1) andalso (Acc =:= 0)) of
                        true -> nil;
                        false -> case (Acc > al_wrap(al_div(al_wrap((crdt_fx_cap() - D)), 10))) of
                            true -> nil;
                            false -> dec_uint_until(
                                S,
                                al_wrap((Pos + 1)),
                                N,
                                Delim,
                                al_wrap((al_wrap((Acc * 10)) + D)),
                                al_wrap((Ndig + 1))
                            )
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% Decode a ";"-terminated canonical signed integer in [-cap, cap] starting at pos ("-0" is rejected).
% local
% -spec dec_i64(string(), integer()) -> {integer(), integer()} | nil.
dec_i64(S, Pos) ->
    N = al_len(S),
    case (Pos >= N) of
        true -> nil;
        false -> case (al_at(S, Pos) =:= 45) of
            true -> R = dec_uint_until(S, al_wrap((Pos + 1)), N, 59, 0, 0),
            case ((R =:= nil orelse R =:= []) orelse (al_car(R) =:= 0)) of
                true -> nil;
                false -> al_cons(al_wrap((0 - al_car(R))), al_cdr(R))
            end;
            false -> dec_uint_until(S, Pos, N, 59, 0, 0)
        end
    end.

%% Decode a ";"-terminated element count, rejecting counts larger than the bytes remaining after it.
% local
% -spec dec_count(string(), integer()) -> {integer(), integer()} | nil.
dec_count(S, Pos) ->
    R = dec_uint_until(S, Pos, al_len(S), 59, 0, 0),
    case ((R =:= nil orelse R =:= []) orelse (al_car(R) > al_wrap((al_len(S) - al_cdr(R))))) of
        true -> nil;
        false -> R
    end.

%% Decode a length-prefixed string "<len>:<bytes>" starting at pos, bounds-checked without overflow.
% local
% -spec dec_str(string(), integer()) -> {string(), integer()} | nil.
dec_str(S, Pos) ->
    N = al_len(S),
    Lr = dec_uint_until(S, Pos, N, 58, 0, 0),
    case (Lr =:= nil orelse Lr =:= []) of
        true -> nil;
        false ->
            Slen = al_car(Lr),
            Start = al_cdr(Lr),
            case (Slen > al_wrap((N - Start))) of
                true -> nil;
                false -> al_cons(al_sub(S, Start, al_wrap((Start + Slen))), al_wrap((Start + Slen)))
            end
    end.

%% Return t iff key k may follow prev in a canonical strictly ascending (duplicate-free) key sequence.
% local
% -spec key_follows(string() | nil, string()) -> boolean().
key_follows(Prev, K) ->
    case (Prev =:= nil orelse Prev =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            str_lt(Prev, K)
    end.

%% Encode sorted keys of a (map str i64) into chunks.
% local
% -spec enc_i64_map_loop(list(string()), #{string() => integer()}, list(string())) -> list(string()).
enc_i64_map_loop(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            enc_i64_map_loop(al_cdr(Ks), M, [enc_i64(al_map_get_or(M, K, 0)) | al_cons(enc_str(K), Acc)])
    end.

%% Encode a (map str i64) deterministically with count prefix.
% local
% -spec enc_i64_map(#{string() => integer()}) -> string().
enc_i64_map(M) ->
    Ks = sort_strings(maps:keys(M)),
    Chunks = enc_i64_map_loop(Ks, M, [enc_i64(al_len(Ks))]),
    join_chunks(Chunks, "").

%% Decode rem entries of a canonical (map str i64): strictly ascending keys, values in [1, cap].
% local
% -spec dec_i64_map_loop(string(), integer(), integer(), string() | nil, #{string() => integer()}) -> {#{string() => integer()}, integer()} | nil.
dec_i64_map_loop(S, Pos, Rem, Prev, Acc) ->
    case (Rem =:= 0) of
        true -> al_cons(Acc, Pos);
        false ->
            Kr = dec_str(S, Pos),
            case ((Kr =:= nil orelse Kr =:= []) orelse (not al_truthy(key_follows(Prev, al_car(Kr))))) of
                true -> nil;
                false ->
                    Vr = dec_i64(S, al_cdr(Kr)),
                    case ((Vr =:= nil orelse Vr =:= []) orelse (al_car(Vr) =< 0)) of
                        true -> nil;
                        false -> dec_i64_map_loop(S, al_cdr(Vr), al_wrap((Rem - 1)), al_car(Kr), al_put(Acc, al_car(Kr), al_car(Vr)))
                    end
            end
    end.

%% Decode a count-prefixed canonical positive (map str i64) starting at pos.
% local
% -spec dec_i64_map(string(), integer()) -> {#{string() => integer()}, integer()} | nil.
dec_i64_map(S, Pos) ->
    Cr = dec_count(S, Pos),
    case (Cr =:= nil orelse Cr =:= []) of
        true -> nil;
        false -> dec_i64_map_loop(S, al_cdr(Cr), al_car(Cr), nil, #{})
    end.

%% Encode sorted keys of a (map str bool) set into chunks.
% local
% -spec enc_bool_map_loop(list(string()), list(string())) -> list(string()).
enc_bool_map_loop(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> enc_bool_map_loop(al_cdr(Ks), al_cons(enc_str(al_car(Ks)), Acc))
    end.

%% Encode a (map str bool) set deterministically with count prefix.
% local
% -spec enc_bool_map(#{string() => boolean()}) -> string().
enc_bool_map(M) ->
    Ks = sort_strings(maps:keys(M)),
    Chunks = enc_bool_map_loop(Ks, [enc_i64(al_len(Ks))]),
    join_chunks(Chunks, "").

%% Decode rem strictly ascending keys of a (map str bool) set starting at pos.
% local
% -spec dec_bool_map_loop(string(), integer(), integer(), string() | nil, #{string() => boolean()}) -> {#{string() => boolean()}, integer()} | nil.
dec_bool_map_loop(S, Pos, Rem, Prev, Acc) ->
    case (Rem =:= 0) of
        true -> al_cons(Acc, Pos);
        false ->
            Kr = dec_str(S, Pos),
            case ((Kr =:= nil orelse Kr =:= []) orelse (not al_truthy(key_follows(Prev, al_car(Kr))))) of
                true -> nil;
                false -> dec_bool_map_loop(S, al_cdr(Kr), al_wrap((Rem - 1)), al_car(Kr), al_put(Acc, al_car(Kr), true))
            end
    end.

%% Decode a count-prefixed canonical (map str bool) set starting at pos.
% local
% -spec dec_bool_map(string(), integer()) -> {#{string() => boolean()}, integer()} | nil.
dec_bool_map(S, Pos) ->
    Cr = dec_count(S, Pos),
    case (Cr =:= nil orelse Cr =:= []) of
        true -> nil;
        false -> dec_bool_map_loop(S, al_cdr(Cr), al_car(Cr), nil, #{})
    end.

%% Check whether wire string s begins with 4-byte magic prefix tag.
% local
% -spec has_magic(string(), string()) -> boolean().
has_magic(S, Tag) ->
    ((al_len(S) >= 4) andalso (al_sub(S, 0, 4) =:= Tag)).

%% Encode a GCounter to a canonical wire string.
% -spec gcounter_encode(gcounter()) -> string().
gcounter_encode(Gc) ->
    ("GC1;" ++ enc_i64_map(gcounter_counts(Gc))).

%% Decode a GCounter from a wire string, returning nil on malformed or non-canonical input.
% -spec gcounter_decode(string()) -> gcounter() | nil.
gcounter_decode(S) ->
    case (not al_truthy(has_magic(S, "GC1;"))) of
        true -> nil;
        false ->
            R = dec_i64_map(S, 4),
            case ((not (R =:= nil orelse R =:= [])) andalso (al_cdr(R) =:= al_len(S))) of
                true -> make_gcounter(al_car(R));
                false -> nil
            end
    end.

%% Encode a PNCounter to a canonical wire string.
% -spec pncounter_encode(pncounter()) -> string().
pncounter_encode(Pn) ->
    ("PN1;" ++ enc_i64_map(gcounter_counts(pncounter_pos(Pn))) ++ enc_i64_map(gcounter_counts(pncounter_neg(Pn)))).

%% Decode a PNCounter from a wire string, returning nil on malformed or non-canonical input.
% -spec pncounter_decode(string()) -> pncounter() | nil.
pncounter_decode(S) ->
    case (not al_truthy(has_magic(S, "PN1;"))) of
        true -> nil;
        false ->
            R1 = dec_i64_map(S, 4),
            case (R1 =:= nil orelse R1 =:= []) of
                true -> nil;
                false ->
                    R2 = dec_i64_map(S, al_cdr(R1)),
                    case ((not (R2 =:= nil orelse R2 =:= [])) andalso (al_cdr(R2) =:= al_len(S))) of
                        true -> make_pncounter(make_gcounter(al_car(R1)), make_gcounter(al_car(R2)));
                        false -> nil
                    end
            end
    end.

%% Encode an LWWRegister to a canonical wire string.
% -spec lww_encode(lwwregister()) -> string().
lww_encode(Reg) ->
    ("LW1;" ++ enc_str(lwwregister_val(Reg)) ++ enc_i64(lwwregister_ts(Reg)) ++ enc_str(lwwregister_replica(Reg))).

%% Decode an LWWRegister from a wire string, returning nil on malformed or out-of-range input.
% -spec lww_decode(string()) -> lwwregister() | nil.
lww_decode(S) ->
    case (not al_truthy(has_magic(S, "LW1;"))) of
        true -> nil;
        false ->
            Vr = dec_str(S, 4),
            case (Vr =:= nil orelse Vr =:= []) of
                true -> nil;
                false ->
                    Tr = dec_i64(S, al_cdr(Vr)),
                    case (Tr =:= nil orelse Tr =:= []) of
                        true -> nil;
                        false ->
                            Rr = dec_str(S, al_cdr(Tr)),
                            case ((not (Rr =:= nil orelse Rr =:= [])) andalso (al_cdr(Rr) =:= al_len(S))) of
                                true -> make_lwwregister(al_car(Vr), al_car(Tr), al_car(Rr));
                                false -> nil
                            end
                    end
            end
    end.

%% Encode sorted element->dots entries of an ORSet into chunks.
% local
% -spec enc_orset_adds_loop(list(string()), #{string() => #{string() => boolean()}}, list(string())) -> list(string()).
enc_orset_adds_loop(Ks, Adds, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            enc_orset_adds_loop(
                al_cdr(Ks),
                Adds,
                [enc_bool_map(maps:get(K, Adds, nil)) | al_cons(enc_str(K), Acc)]
            )
    end.

%% Encode an ORSet to a canonical wire string.
% -spec orset_encode(orset()) -> string().
orset_encode(Os) ->
    Adds = orset_adds(Os),
    Ks = sort_strings(maps:keys(Adds)),
    Chunks = enc_orset_adds_loop(Ks, Adds, [enc_i64(al_len(Ks)), "OR1;"]),
    (join_chunks(Chunks, "") ++ enc_bool_map(orset_tombstones(Os)) ++ enc_i64_map(orset_clocks(Os))).

%% Decode rem element->dots entries (strictly ascending elements, non-empty dot sets) starting at pos.
% local
% -spec dec_orset_adds_loop(string(), integer(), integer(), string() | nil, #{string() => #{string() => boolean()}}) -> {#{string() => #{string() => boolean()}}, integer()} | nil.
dec_orset_adds_loop(S, Pos, Rem, Prev, Acc) ->
    case (Rem =:= 0) of
        true -> al_cons(Acc, Pos);
        false ->
            Kr = dec_str(S, Pos),
            case ((Kr =:= nil orelse Kr =:= []) orelse (not al_truthy(key_follows(Prev, al_car(Kr))))) of
                true -> nil;
                false ->
                    Dr = dec_bool_map(S, al_cdr(Kr)),
                    case ((Dr =:= nil orelse Dr =:= []) orelse al_null(maps:keys(al_car(Dr)))) of
                        true -> nil;
                        false ->
                            dec_orset_adds_loop(
                                S,
                                al_cdr(Dr),
                                al_wrap((Rem - 1)),
                                al_car(Kr),
                                al_put(Acc, al_car(Kr), al_car(Dr))
                            )
                    end
            end
    end.

%% Parse a canonical dot "<len>:<replica>:<seq>" into (replica . seq) with seq in [1, cap], or nil.
% local
% -spec parse_dot(string()) -> {string(), integer()} | nil.
parse_dot(D) ->
    N = al_len(D),
    Rr = dec_str(D, 0),
    case ((Rr =:= nil orelse Rr =:= []) orelse
        (al_cdr(Rr) >= N) orelse
        (not (al_at(D, al_cdr(Rr)) =:= 58))) of
        true -> nil;
        false ->
            Sr = dec_uint_until(D, al_wrap((al_cdr(Rr) + 1)), N, -1, 0, 0),
            case ((Sr =:= nil orelse Sr =:= []) orelse (al_car(Sr) =< 0)) of
                true -> nil;
                false -> al_cons(al_car(Rr), al_car(Sr))
            end
    end.

%% Validate one element's dots (canonical, seq <= clocks[replica], not owned by another element),
%% returning the extended set of owned dots or nil on the first violation.
% local
% -spec check_dots(list(string()), #{string() => integer()}, #{string() => boolean()}) -> #{string() => boolean()} | nil.
check_dots(Ds, Clocks, Seen) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Seen;
        false ->
            D = al_car(Ds),
            Pd = parse_dot(D),
            case (Pd =:= nil orelse Pd =:= []) of
                true -> nil;
                false -> case (al_cdr(Pd) > al_map_get_or(Clocks, al_car(Pd), 0)) of
                    true -> nil;
                    false -> case maps:is_key(D, Seen) of
                        true -> nil;
                        false -> check_dots(al_cdr(Ds), Clocks, al_put(Seen, D, true))
                    end
                end
            end
    end.

%% Validate the dot sets of every element in ks, returning all owned dots or nil on violation.
% local
% -spec check_elem_dots(list(string()), #{string() => #{string() => boolean()}}, #{string() => integer()}, #{string() => boolean()}) -> #{string() => boolean()} | nil.
check_elem_dots(Ks, Adds, Clocks, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Seen;
        false ->
            R = check_dots(maps:keys(maps:get(al_car(Ks), Adds, nil)), Clocks, Seen),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> check_elem_dots(al_cdr(Ks), Adds, Clocks, R)
            end
    end.

%% Return t iff every key in ks is present in the set m.
% local
% -spec all_keys_in(list(string()), #{string() => boolean()}) -> boolean().
all_keys_in(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Ks), M)) of
            true -> nil;
            false -> all_keys_in(al_cdr(Ks), M)
        end
    end.

%% ORSet clock invariant: dots are canonical, owned by one element, covered by clocks (so orset-add
%% always mints a fresh dot), and every tombstone is an observed dot.
% local
% -spec orset_wire_valid(#{string() => #{string() => boolean()}}, #{string() => boolean()}, #{string() => integer()}) -> boolean().
orset_wire_valid(Adds, Tombs, Clocks) ->
    Seen = check_elem_dots(maps:keys(Adds), Adds, Clocks, #{}),
    case (not (Seen =:= nil orelse Seen =:= [])) of
        true ->
            all_keys_in(maps:keys(Tombs), Seen);
        false -> nil
    end.

%% Decode an ORSet from a wire string, returning nil on malformed input or a clock-invariant violation.
% -spec orset_decode(string()) -> orset() | nil.
orset_decode(S) ->
    case (not al_truthy(has_magic(S, "OR1;"))) of
        true -> nil;
        false ->
            Cr = dec_count(S, 4),
            case (Cr =:= nil orelse Cr =:= []) of
                true -> nil;
                false ->
                    Ar = dec_orset_adds_loop(S, al_cdr(Cr), al_car(Cr), nil, #{}),
                    case (Ar =:= nil orelse Ar =:= []) of
                        true -> nil;
                        false ->
                            Tr = dec_bool_map(S, al_cdr(Ar)),
                            case (Tr =:= nil orelse Tr =:= []) of
                                true -> nil;
                                false ->
                                    Clr = dec_i64_map(S, al_cdr(Tr)),
                                    case ((not (Clr =:= nil orelse Clr =:= [])) andalso
                                        (al_cdr(Clr) =:= al_len(S)) andalso
                                        al_truthy(orset_wire_valid(al_car(Ar), al_car(Tr), al_car(Clr)))) of
                                        true -> make_orset(al_car(Ar), al_car(Tr), al_car(Clr));
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Encode MVEntry list into chunks.
% local
% -spec enc_mv_entries_loop(list(mventry()), list(string())) -> list(string()).
enc_mv_entries_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            E = al_car(Xs),
            enc_mv_entries_loop(
                al_cdr(Xs),
                [enc_str(mventry_val(E)) | al_cons(enc_i64_map(mventry_vc(E)), Acc)]
            )
    end.

%% Encode an MVRegister to a canonical wire string.
% -spec mvreg_encode(mvregister()) -> string().
mvreg_encode(Mv) ->
    Xs = mvregister_entries(Mv),
    Chunks = enc_mv_entries_loop(Xs, [enc_i64(al_len(Xs)), "MV1;"]),
    join_chunks(Chunks, "").

%% Decode rem MVEntry items (each with a non-empty positive vector clock) under total vc-budget starting at pos.
% local
% -spec dec_mv_entries_loop(string(), integer(), integer(), integer(), list(mventry())) -> {list(mventry()), integer()} | nil.
dec_mv_entries_loop(S, Pos, Rem, VcBudget, Acc) ->
    case (Rem =:= 0) of
        true -> al_cons(Acc, Pos);
        false ->
            Cr = dec_count(S, Pos),
            case ((Cr =:= nil orelse Cr =:= []) orelse (al_car(Cr) =< 0) orelse (al_car(Cr) > VcBudget)) of
                true -> nil;
                false ->
                    Vcr = dec_i64_map_loop(S, al_cdr(Cr), al_car(Cr), nil, #{}),
                    case (Vcr =:= nil orelse Vcr =:= []) of
                        true -> nil;
                        false ->
                            Vr = dec_str(S, al_cdr(Vcr)),
                            case (Vr =:= nil orelse Vr =:= []) of
                                true -> nil;
                                false ->
                                    dec_mv_entries_loop(
                                        S,
                                        al_cdr(Vr),
                                        al_wrap((Rem - 1)),
                                        al_wrap((VcBudget - al_car(Cr))),
                                        al_cons(make_mventry(al_car(Vcr), al_car(Vr)), Acc)
                                    )
                            end
                    end
            end
    end.

%% Decode an MVRegister (at most crdt-mv-max-entries entries and crdt-mv-max-vc-entries total VC components),
%% normalizing to the canonical maximal antichain so decoded states merge associatively and idempotently.
% -spec mvreg_decode(string()) -> mvregister() | nil.
mvreg_decode(S) ->
    case (not al_truthy(has_magic(S, "MV1;"))) of
        true -> nil;
        false ->
            Cr = dec_count(S, 4),
            case ((Cr =:= nil orelse Cr =:= []) orelse (al_car(Cr) > crdt_mv_max_entries())) of
                true -> nil;
                false ->
                    Er = dec_mv_entries_loop(S, al_cdr(Cr), al_car(Cr), crdt_mv_max_vc_entries(), nil),
                    case ((not (Er =:= nil orelse Er =:= [])) andalso (al_cdr(Er) =:= al_len(S))) of
                        true -> make_mvregister(mv_normalize(al_car(Er)));
                        false -> nil
                    end
            end
    end.

%% Deterministic variant rank (GCounter < PNCounter < LWW < ORSet < MVReg) used to totally order
%% mismatched CrdtVal variants so crdt-merge stays commutative, associative and idempotent.
% -spec crdt_tag_rank(crdtval()) -> integer().
crdt_tag_rank(V) ->
    case V of
        {crdtgcounter, _} -> 0;
        {crdtpncounter, _} -> 1;
        {crdtlww, _} -> 2;
        {crdtorset, _} -> 3;
        {crdtmvreg, _} -> 4;
        _ -> nil
    end.

%% Return t iff a and b carry the same CrdtVal variant (so an update is a compatible merge).
% -spec crdt_same_variant(crdtval(), crdtval()) -> boolean().
crdt_same_variant(A, B) ->
    (crdt_tag_rank(A) =:= crdt_tag_rank(B)).

%% Generate a typed join arm per variant; an unexpected second tag keeps the original state.
% @macro
crdt_join_variants(A, B, Variants) ->
    Arms = fun(Self, Xs) -> case (Xs =:= nil orelse Xs =:= []) of
            true -> nil;
            false ->
                Row = al_car(Xs),
                Tag = al_car(Row),
                Join = al_car(al_cdr(Row)),
                al_cons([[Tag, left], [match, B, [[Tag, right], [Tag, [Join, left, right]]], ['_', A]]], Self(Self, al_cdr(Xs)))
        end end,
    ([match] ++ [A] ++ Arms(Arms, Variants)).

%% Merge two states of the same variant with that variant's semilattice join.
% local
% -spec crdt_merge_same(crdtval(), crdtval()) -> crdtval().
crdt_merge_same(A, B) ->
    crdt_join_variants(
        A,
        B,
        [{crdtgcounter, fun gcounter_merge/2}, {crdtpncounter, fun pncounter_merge/2}, {crdtlww, fun lww_merge/2}, {crdtorset, fun orset_merge/2}, {crdtmvreg, fun mvreg_merge/2}]
    ).

%% Join two tagged CrdtVal states as an ordinal sum: same variants merge, otherwise the higher
%% crdt-tag-rank variant wins, so merge(a, b) == merge(b, a) and every gossip key converges.
% -spec crdt_merge(crdtval(), crdtval()) -> crdtval().
crdt_merge(A, B) ->
    Ra = crdt_tag_rank(A),
    Rb = crdt_tag_rank(B),
    case (Ra < Rb) of
        true -> B;
        false -> case (Ra > Rb) of
            true -> A;
            false -> crdt_merge_same(A, B)
        end
    end.

%% Encode any tagged CrdtVal to a canonical self-describing wire string.
% -spec crdt_encode(crdtval()) -> string().
crdt_encode(V) ->
    case V of
        {crdtgcounter, G} -> gcounter_encode(G);
        {crdtpncounter, P} -> pncounter_encode(P);
        {crdtlww, R} -> lww_encode(R);
        {crdtorset, O} -> orset_encode(O);
        {crdtmvreg, M} -> mvreg_encode(M);
        _ -> nil
    end.

%% Decode any tagged CrdtVal from a self-describing wire string, returning nil on failure.
% -spec crdt_decode(string()) -> crdtval() | nil.
crdt_decode(S) ->
    case al_truthy(has_magic(S, "GC1;")) of
        true -> R = gcounter_decode(S),
        case (R =:= nil orelse R =:= []) of
            true -> nil;
            false -> {crdtgcounter, R}
        end;
        false -> case al_truthy(has_magic(S, "PN1;")) of
            true -> R_1 = pncounter_decode(S),
            case (R_1 =:= nil orelse R_1 =:= []) of
                true -> nil;
                false -> {crdtpncounter, R_1}
            end;
            false -> case al_truthy(has_magic(S, "LW1;")) of
                true -> R_2 = lww_decode(S),
                case (R_2 =:= nil orelse R_2 =:= []) of
                    true -> nil;
                    false -> {crdtlww, R_2}
                end;
                false -> case al_truthy(has_magic(S, "OR1;")) of
                    true -> R_3 = orset_decode(S),
                    case (R_3 =:= nil orelse R_3 =:= []) of
                        true -> nil;
                        false -> {crdtorset, R_3}
                    end;
                    false -> case al_truthy(has_magic(S, "MV1;")) of
                        true -> R_4 = mvreg_decode(S),
                        case (R_4 =:= nil orelse R_4 =:= []) of
                            true -> nil;
                            false -> {crdtmvreg, R_4}
                        end;
                        false -> nil
                    end
                end
            end
        end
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

