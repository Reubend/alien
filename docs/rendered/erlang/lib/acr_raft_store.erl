% [Alien pure view (erlang) | 88 fns, 6 structs | 21 effectful]
% effects: spawn=3
-module(acr_raft_store).
-export([voters_init/1, voters_has/2, voters_add/2, voters_rem/2, parse_node_id/1, raft_store_node_dir/2, raft_store_recover_dir/2, map_copy_range/4, map_drop_range/3, raft_store_actor_start/1]).

%% One serializable Raft log entry stored in wal.bin.
-record(walentry, {term, index, tag, key, v1, v2}).

%% Full persistent state recovered from a replica's on-disk data directory.
-record(raftrecovered, {term, voted_for, voters, snap_index, snap_term, snap_voters, snap_kv, entries, truncated_tail}).

%% Internal mutable replay accumulator threaded through WAL frames.
-record(replayacc, {term, voted_for, voters, log, last_idx}).

%% Per-cluster open WAL descriptors and latest chained-CRC per node.
-record(storehandles, {fds, crcs}).

%% Synchronous replies sent by the cluster storage actor back to replicas and router.
%% -type raftstorereply() :: {storeack, boolean(), string()} | {storerecres, result(raftrecovered(), string())}.

%% Commands accepted by the per-cluster durable storage actor.
%% -type raftstoremsg() :: {storeinitnode, integer(), list(integer()), pid()} | {storesavemeta, integer(), integer(), integer() | nil, list(integer()), list(integer()), pid()} | {storeappend, integer(), list(walentry()), pid()} | {storetruncate, integer(), integer(), pid()} | {storesavesnap, integer(), integer(), integer() | nil, list(integer()), integer(), integer(), list(integer()), #{string() => string()}, list(walentry()), pid()} | {storeclosenode, integer(), pid()} | {storeshutdown, pid()}.

% module acr_raft_store

make_walentry(Term, Index, Tag, Key, V1, V2) -> #walentry{term = Term, index = Index, tag = Tag, key = Key, v1 = V1, v2 = V2}.
walentry_p(X) -> is_record(X, walentry).
walentry_term(#walentry{term = Val}) -> Val.
walentry_with_term(Rec, Val) -> Rec#walentry{term = Val}.
walentry_index(#walentry{index = Val}) -> Val.
walentry_with_index(Rec, Val) -> Rec#walentry{index = Val}.
walentry_tag(#walentry{tag = Val}) -> Val.
walentry_with_tag(Rec, Val) -> Rec#walentry{tag = Val}.
walentry_key(#walentry{key = Val}) -> Val.
walentry_with_key(Rec, Val) -> Rec#walentry{key = Val}.
walentry_v1(#walentry{v1 = Val}) -> Val.
walentry_with_v1(Rec, Val) -> Rec#walentry{v1 = Val}.
walentry_v2(#walentry{v2 = Val}) -> Val.
walentry_with_v2(Rec, Val) -> Rec#walentry{v2 = Val}.

make_raftrecovered(Term, VotedFor, Voters, SnapIndex, SnapTerm, SnapVoters, SnapKv, Entries, TruncatedTail) -> #raftrecovered{term = Term, voted_for = VotedFor, voters = Voters, snap_index = SnapIndex, snap_term = SnapTerm, snap_voters = SnapVoters, snap_kv = SnapKv, entries = Entries, truncated_tail = TruncatedTail}.
raftrecovered_p(X) -> is_record(X, raftrecovered).
raftrecovered_term(#raftrecovered{term = Val}) -> Val.
raftrecovered_with_term(Rec, Val) -> Rec#raftrecovered{term = Val}.
raftrecovered_voted_for(#raftrecovered{voted_for = Val}) -> Val.
raftrecovered_with_voted_for(Rec, Val) -> Rec#raftrecovered{voted_for = Val}.
raftrecovered_voters(#raftrecovered{voters = Val}) -> Val.
raftrecovered_with_voters(Rec, Val) -> Rec#raftrecovered{voters = Val}.
raftrecovered_snap_index(#raftrecovered{snap_index = Val}) -> Val.
raftrecovered_with_snap_index(Rec, Val) -> Rec#raftrecovered{snap_index = Val}.
raftrecovered_snap_term(#raftrecovered{snap_term = Val}) -> Val.
raftrecovered_with_snap_term(Rec, Val) -> Rec#raftrecovered{snap_term = Val}.
raftrecovered_snap_voters(#raftrecovered{snap_voters = Val}) -> Val.
raftrecovered_with_snap_voters(Rec, Val) -> Rec#raftrecovered{snap_voters = Val}.
raftrecovered_snap_kv(#raftrecovered{snap_kv = Val}) -> Val.
raftrecovered_with_snap_kv(Rec, Val) -> Rec#raftrecovered{snap_kv = Val}.
raftrecovered_entries(#raftrecovered{entries = Val}) -> Val.
raftrecovered_with_entries(Rec, Val) -> Rec#raftrecovered{entries = Val}.
raftrecovered_truncated_tail(#raftrecovered{truncated_tail = Val}) -> Val.
raftrecovered_with_truncated_tail(Rec, Val) -> Rec#raftrecovered{truncated_tail = Val}.

%% Build initial sorted voter list (i ... n-1).
% local
% -spec voters_init_loop(integer(), integer(), list(integer())) -> list(integer()).
voters_init_loop(I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> voters_init_loop(al_wrap((I + 1)), N, al_cons(I, Acc))
    end.

%% Build initial voter list (0 1 ... n-1) for n nodes.
% -spec voters_init(integer()) -> list(integer()).
voters_init(N) ->
    voters_init_loop(0, N, nil).

%% True when id is present in voter list vs.
% -spec voters_has(list(integer()), integer()) -> boolean().
voters_has(Vs, Id) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case (al_car(Vs) =:= Id) of
            true -> true;
            false -> voters_has(al_cdr(Vs), Id)
        end
    end.

%% Reverse-prepend an i64 prefix onto tail in O(1) stack.
% local
% -spec rev_i64_onto(list(integer()), list(integer())) -> list(integer()).
rev_i64_onto(Pre, Tail) ->
    case (Pre =:= nil orelse Pre =:= []) of
        true -> Tail;
        false -> rev_i64_onto(al_cdr(Pre), al_cons(al_car(Pre), Tail))
    end.

%% Tail-recursive insertion of id into sorted voter list vs without duplicates (O(1) stack).
% local
% -spec voters_add_go(list(integer()), integer(), list(integer())) -> list(integer()).
voters_add_go(Vs, Id, Pre) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> rev_i64_onto(Pre, [Id]);
        false -> case (al_car(Vs) =:= Id) of
            true -> rev_i64_onto(Pre, Vs);
            false -> case (Id < al_car(Vs)) of
                true -> rev_i64_onto(Pre, al_cons(Id, Vs));
                false -> voters_add_go(al_cdr(Vs), Id, al_cons(al_car(Vs), Pre))
            end
        end
    end.

%% Insert id into sorted voter list vs without duplicates.
% -spec voters_add(list(integer()), integer()) -> list(integer()).
voters_add(Vs, Id) ->
    voters_add_go(Vs, Id, nil).

%% Tail-recursive removal of id from voter list vs (O(1) stack).
% local
% -spec voters_rem_go(list(integer()), integer(), list(integer())) -> list(integer()).
voters_rem_go(Vs, Id, Pre) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Pre);
        false -> case (al_car(Vs) =:= Id) of
            true -> rev_i64_onto(Pre, al_cdr(Vs));
            false -> voters_rem_go(al_cdr(Vs), Id, al_cons(al_car(Vs), Pre))
        end
    end.

%% Remove id from voter list vs.
% -spec voters_rem(list(integer()), integer()) -> list(integer()).
voters_rem(Vs, Id) ->
    voters_rem_go(Vs, Id, nil).

%% Parse a non-negative decimal node ID string (rejecting 61-bit fixnum overflow), or -1 if malformed.
% local
% -spec parse_node_id_loop(string(), integer(), integer(), integer()) -> integer().
parse_node_id_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> -1;
                        false -> parse_node_id_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                false -> -1
            end
    end.

%% Parse node ID from config entry key string, returning -1 if invalid.
% -spec parse_node_id(string()) -> integer().
parse_node_id(S) ->
    case (al_len(S) =:= 0) of
        true -> -1;
        false -> parse_node_id_loop(S, 0, al_len(S), 0)
    end.

%% Encode an unsigned 16-bit integer as 2 big-endian bytes.
% local
% -spec enc_u16(integer()) -> string().
enc_u16(V) ->
    (bytes_byte(((V bsr 8) band 255)) ++ bytes_byte((V band 255))).

%% Encode an unsigned 32-bit integer as 4 big-endian bytes.
% local
% -spec enc_u32(integer()) -> string().
enc_u32(V) ->
    (bytes_byte(((V bsr 24) band 255)) ++ bytes_byte(((V bsr 16) band 255)) ++ bytes_byte(((V bsr 8) band 255)) ++ bytes_byte((V band 255))).

%% Encode a 64-bit integer as 8 big-endian bytes.
% local
% -spec enc_i64(integer()) -> string().
enc_i64(V) ->
    (enc_u32(((V bsr 32) band 4294967295)) ++ enc_u32((V band 4294967295))).

%% Decode an unsigned 16-bit big-endian integer at off.
% local
% -spec dec_u16(string(), integer()) -> integer().
dec_u16(S, Off) ->
    (al_wrap((al_at(S, Off) bsl 8)) bor al_at(S, al_wrap((Off + 1)))).

%% Decode an unsigned 32-bit big-endian integer at off.
% local
% -spec dec_u32(string(), integer()) -> integer().
dec_u32(S, Off) ->
    (al_wrap((al_at(S, Off) bsl 24)) bor (al_wrap((al_at(S, al_wrap((Off + 1))) bsl 16)) bor (al_wrap((al_at(S, al_wrap((Off + 2))) bsl 8)) bor al_at(S, al_wrap((Off + 3)))))).

%% Decode an unsigned 60-bit big-endian integer at off, returning -1 if >= 2^60.
% local
% -spec dec_u60(string(), integer()) -> integer().
dec_u60(S, Off) ->
    Hi = dec_u32(S, Off),
    Lo = dec_u32(S, al_wrap((Off + 4))),
    case (Hi >= 268435456) of
        true -> -1;
        false -> (al_wrap((Hi bsl 32)) bor Lo)
    end.

%% Encode a length-prefixed (u32) byte string.
% local
% -spec enc_str(string()) -> string().
enc_str(S) ->
    (enc_u32(al_len(S)) ++ S).

%% Decode a length-prefixed (u32) byte string at off, returning (cons str next-off) or nil.
% local
% -spec dec_str(string(), integer(), integer()) -> {string(), integer()} | nil.
dec_str(S, Off, End) ->
    case (al_wrap((Off + 4)) > End) of
        true -> nil;
        false ->
            N = dec_u32(S, Off),
            S0 = al_wrap((Off + 4)),
            S1 = al_wrap((S0 + N)),
            case ((N < 0) orelse (S1 > End)) of
                true -> nil;
                false -> al_cons(al_sub(S, S0, S1), S1)
            end
    end.

%% Encode a list of i64 voter IDs with a leading u32 count.
% local
% -spec enc_i64_list(list(integer()), list(string())) -> string().
enc_i64_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> enc_i64_list(al_cdr(Xs), al_cons(enc_i64(al_car(Xs)), Acc))
    end.

%% Encode voter list with count prefix.
% local
% -spec enc_voters(list(integer())) -> string().
enc_voters(Vs) ->
    (enc_u32(al_len(Vs)) ++ enc_i64_list(Vs, nil)).

%% Decode count non-negative 60-bit voter IDs starting at off.
% local
% -spec dec_voters_loop(string(), integer(), integer(), integer(), list(integer())) -> {list(integer()), integer()} | nil.
dec_voters_loop(S, Off, End, Rem, Acc) ->
    case (Rem =:= 0) of
        true -> al_cons(lists:reverse(Acc), Off);
        false -> case (al_wrap((Off + 8)) > End) of
            true -> nil;
            false -> Vid = dec_u60(S, Off),
            case (Vid < 0) of
                true -> nil;
                false -> dec_voters_loop(S, al_wrap((Off + 8)), End, al_wrap((Rem - 1)), al_cons(Vid, Acc))
            end
        end
    end.

%% Decode a count-prefixed voter list at off.
% local
% -spec dec_voters(string(), integer(), integer()) -> {list(integer()), integer()} | nil.
dec_voters(S, Off, End) ->
    case (al_wrap((Off + 4)) > End) of
        true -> nil;
        false ->
            Cnt = dec_u32(S, Off),
            case ((Cnt < 0) orelse (Cnt > 4096)) of
                true -> nil;
                false -> dec_voters_loop(S, al_wrap((Off + 4)), End, Cnt, nil)
            end
    end.

%% Encode a single WalEntry into binary bytes.
% local
% -spec enc_wal_entry(walentry()) -> string().
enc_wal_entry(E) ->
    Ts = al_str(walentry_tag(E)),
    (enc_i64(walentry_term(E)) ++ enc_i64(walentry_index(E)) ++ enc_u16(al_len(Ts)) ++ Ts ++ enc_str(walentry_key(E)) ++ enc_str(walentry_v1(E)) ++ enc_str(walentry_v2(E))).

%% Map serialized tag string back to a canonical Raft command symbol, or nil on unknown tags.
% local
% -spec tag_from_str(string()) -> atom() | nil.
tag_from_str(S) ->
    case (S =:= "put") of
        true -> put;
        false -> case (S =:= "del") of
            true -> del;
            false -> case (S =:= "cas") of
                true -> cas;
                false -> case (S =:= "noop") of
                    true -> noop;
                    false -> case (S =:= "cfg-add") of
                        true -> 'cfg-add';
                        false -> case (S =:= "cfg-rem") of
                            true -> 'cfg-rem';
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Decode one WalEntry at off within [off, end), enforcing non-negative term, index >= 1, and known command tag.
% local
% -spec dec_wal_entry(string(), integer(), integer()) -> {walentry(), integer()} | nil.
dec_wal_entry(S, Off, End) ->
    case (al_wrap((Off + 18)) > End) of
        true -> nil;
        false ->
            Tm = dec_u60(S, Off),
            Idx = dec_u60(S, al_wrap((Off + 8))),
            Tlen = dec_u16(S, al_wrap((Off + 16))),
            TEnd = al_wrap((al_wrap((Off + 18)) + Tlen)),
            case ((Tm < 0) orelse (Idx < 1) orelse (TEnd > End)) of
                true -> nil;
                false ->
                    Tag = tag_from_str(al_sub(S, al_wrap((Off + 18)), TEnd)),
                    case (Tag =:= nil orelse Tag =:= []) of
                        true -> nil;
                        false ->
                            Kr = dec_str(S, TEnd, End),
                            case (Kr =:= nil orelse Kr =:= []) of
                                true -> nil;
                                false ->
                                    V1r = dec_str(S, al_cdr(Kr), End),
                                    case (V1r =:= nil orelse V1r =:= []) of
                                        true -> nil;
                                        false ->
                                            V2r = dec_str(S, al_cdr(V1r), End),
                                            case (V2r =:= nil orelse V2r =:= []) of
                                                true -> nil;
                                                false -> al_cons(make_walentry(Tm, Idx, Tag, al_car(Kr), al_car(V1r), al_car(V2r)), al_cdr(V2r))
                                            end
                                    end
                            end
                    end
            end
    end.

%% Encode a list of WalEntry records.
% local
% -spec enc_entries_loop(list(walentry()), list(string())) -> string().
enc_entries_loop(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> enc_entries_loop(al_cdr(Es), al_cons(enc_wal_entry(al_car(Es)), Acc))
    end.

%% Decode rem WalEntry records starting at off.
% local
% -spec dec_entries_loop(string(), integer(), integer(), integer(), list(walentry())) -> {list(walentry()), integer()} | nil.
dec_entries_loop(S, Off, End, Rem, Acc) ->
    case (Rem =:= 0) of
        true -> al_cons(lists:reverse(Acc), Off);
        false ->
            Er = dec_wal_entry(S, Off, End),
            case (Er =:= nil orelse Er =:= []) of
                true -> nil;
                false -> dec_entries_loop(S, al_cdr(Er), End, al_wrap((Rem - 1)), al_cons(al_car(Er), Acc))
            end
    end.

%% Append a 4-byte big-endian CRC32C checksum over payload.
% local
% -spec seal_crc(string()) -> string().
seal_crc(Payload) ->
    (Payload ++ enc_u32(bytes_crc32c(Payload, 0, al_len(Payload)))).

%% Verify trailing 4-byte big-endian CRC32C checksum of blob.
% local
% -spec verify_crc(string()) -> boolean().
verify_crc(Blob) ->
    N = al_len(Blob),
    ((N >= 4) andalso (bytes_crc32c(Blob, 0, al_wrap((N - 4))) =:= dec_u32(Blob, al_wrap((N - 4))))).

%% Initial previous-frame CRC seed for a fresh RWL2 WAL header ("RWL2" as u32).
% local
% -spec wal_init_crc() -> integer().
wal_init_crc() ->
    1381452850.

%% Compute chained header-covered CRC32C over domain tag, previous frame CRC, length, and body.
% local
% -spec wal_body_crc(integer(), string(), string()) -> integer().
wal_body_crc(PrevCrc, LenBe, Body) ->
    Buf = ("RWLF" ++ enc_u32(PrevCrc) ++ LenBe ++ Body),
    bytes_crc32c(Buf, 0, al_len(Buf)).

%% Wrap a WAL record body with [u32 len][u32 chained-crc][body], returning (cons bytes frame-crc).
% local
% -spec frame_wal_rec(integer(), string()) -> {string(), integer()}.
frame_wal_rec(PrevCrc, Body) ->
    Lbe = enc_u32(al_len(Body)),
    Crc = wal_body_crc(PrevCrc, Lbe, Body),
    al_cons((Lbe ++ enc_u32(Crc) ++ Body), Crc).

%% Encode hard-state body shared by meta.bin and WAL-META records.
% local
% -spec enc_meta_body(integer(), integer() | nil, list(integer())) -> string().
enc_meta_body(Term, VotedFor, Voters) ->
    (enc_i64(Term) ++ bytes_byte(
    case (VotedFor =:= nil orelse VotedFor =:= []) of
        true -> 0;
        false -> 1
    end
) ++ enc_i64(
    case (VotedFor =:= nil orelse VotedFor =:= []) of
        true -> 0;
        false -> VotedFor
    end
) ++ enc_voters(Voters)).

%% Decode hard-state body at [off, end), returning #(term voted-for voters next-off) or nil.
% local
% -spec dec_meta_body(string(), integer(), integer()) -> {integer(), integer() | nil, list(integer()), integer()} | nil.
dec_meta_body(S, Off, End) ->
    case (al_wrap((Off + 17)) > End) of
        true -> nil;
        false ->
            Tm = dec_u60(S, Off),
            Hv = al_at(S, al_wrap((Off + 8))),
            Vf = dec_u60(S, al_wrap((Off + 9))),
            Vr = dec_voters(S, al_wrap((Off + 17)), End),
            case ((Vr =:= nil orelse Vr =:= []) orelse
                (Tm < 0) orelse
                (Hv > 1) orelse
                ((Hv =:= 1) andalso (Vf < 0))) of
                true -> nil;
                false ->
                    al_vec([
                        Tm,
                        case (Hv =:= 1) of
                            true -> Vf;
                            false -> nil
                        end,
                        al_car(Vr),
                        al_cdr(Vr)
                    ])
            end
    end.

%% Encode meta.bin v2 bytes with magic, version 2, hard state, immutable base-voters, and CRC32C trailer.
% local
% -spec encode_meta_file(integer(), integer() | nil, list(integer()), list(integer())) -> string().
encode_meta_file(Term, VotedFor, Voters, BaseVoters) ->
    seal_crc(("RMT1" ++ enc_u32(2) ++ enc_meta_body(Term, VotedFor, Voters) ++ enc_voters(BaseVoters))).

%% Encode KV map entries into binary bytes.
% local
% -spec enc_kv_loop(#{string() => string()}, list(string()), list(string())) -> string().
enc_kv_loop(Kv, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            K = al_car(Ks),
            enc_kv_loop(Kv, al_cdr(Ks), al_cons((enc_str(K) ++ enc_str(maps:get(K, Kv, nil))), Acc))
    end.

%% Decode rem KV pairs starting at off into acc.
% local
% -spec dec_kv_loop(string(), integer(), integer(), integer(), #{string() => string()}) -> {#{string() => string()}, integer()} | nil.
dec_kv_loop(S, Off, End, Rem, Acc) ->
    case (Rem =:= 0) of
        true -> al_cons(Acc, Off);
        false ->
            Kr = dec_str(S, Off, End),
            case (Kr =:= nil orelse Kr =:= []) of
                true -> nil;
                false ->
                    Vr = dec_str(S, al_cdr(Kr), End),
                    case (Vr =:= nil orelse Vr =:= []) of
                        true -> nil;
                        false -> dec_kv_loop(S, al_cdr(Vr), End, al_wrap((Rem - 1)), al_put(Acc, al_car(Kr), al_car(Vr)))
                    end
            end
    end.

%% Encode snap.bin file bytes with magic, snapshot metadata, voters, KV map, and CRC32C trailer.
% local
% -spec encode_snap_file(integer(), integer(), list(integer()), #{string() => string()}) -> string().
encode_snap_file(SnapIdx, SnapTerm, SnapVoters, Kv) ->
    Ks = maps:keys(Kv),
    seal_crc(("RSN1" ++ enc_i64(SnapIdx) ++ enc_i64(SnapTerm) ++ enc_voters(SnapVoters) ++ enc_u32(al_len(Ks)) ++ enc_kv_loop(Kv, Ks, nil))).

%% Encode WAL header bytes ("RWL2" + u32 version 2) for chained header-covered CRC32C framing.
% local
% -spec wal_header() -> string().
wal_header() ->
    ("RWL2" ++ enc_u32(2)).

%% Encode a WAL-META (type 1) frame chained from prev-crc, returning (cons bytes frame-crc).
% local
% -spec encode_wal_meta(integer(), integer(), integer() | nil, list(integer())) -> {string(), integer()}.
encode_wal_meta(PrevCrc, Term, VotedFor, Voters) ->
    frame_wal_rec(PrevCrc, (bytes_byte(1) ++ enc_meta_body(Term, VotedFor, Voters))).

%% Encode a WAL-APPEND (type 2) frame chained from prev-crc, returning (cons bytes frame-crc).
% local
% -spec encode_wal_append(integer(), list(walentry())) -> {string(), integer()}.
encode_wal_append(PrevCrc, Entries) ->
    frame_wal_rec(
        PrevCrc,
        (bytes_byte(2) ++ enc_u32(al_len(Entries)) ++ enc_entries_loop(Entries, nil))
    ).

%% Encode a WAL-TRUNCATE (type 3) frame chained from prev-crc, returning (cons bytes frame-crc).
% local
% -spec encode_wal_truncate(integer(), integer()) -> {string(), integer()}.
encode_wal_truncate(PrevCrc, KeepIndex) ->
    frame_wal_rec(PrevCrc, (bytes_byte(3) ++ enc_i64(KeepIndex))).

%% Per-node storage subdirectory path "<data-dir>/node-<id>".
% -spec raft_store_node_dir(string(), integer()) -> string().
raft_store_node_dir(DataDir, NodeId) ->
    (DataDir ++ "/node-" ++ al_str(NodeId)).

%% Best-effort create directory path, ignoring EEXIST.
% local
% !caps: (!fs !try)
% -spec ensure_dir(string()) -> boolean().
ensure_dir(Path) ->
    _ = al_try(fun() -> sys_mkdir(Path) end),
    true.

%% Write all bytes of data to fd at offset off, looping on short writes.
% local
% !caps: !fs
% -spec pwrite_all(integer(), string(), integer()) -> boolean().
pwrite_all(Fd, Data, Off) ->
    N = al_len(Data),
    case (N =:= 0) of
        true -> true;
        false ->
            W = fd_pwrite(Fd, Data, Off),
            case (W =< 0) of
                true -> nil;
                false -> case (W =:= N) of
                    true -> true;
                    false -> pwrite_all(Fd, al_sub(Data, W, N), al_wrap((Off + W)))
                end
            end
    end.

%% Append all bytes of data to an O_APPEND fd and fdatasync; on short write or fsync failure,
%% truncate back to the pre-write size so partial bytes never remain mid-WAL.
% local
% !caps: !fs
% -spec append_sync(integer(), string()) -> boolean().
append_sync(Fd, Data) ->
    N = al_len(Data),
    case (N =:= 0) of
        true -> true;
        false ->
            PreSz = fd_size(Fd),
            case (PreSz < 0) of
                true -> nil;
                false ->
                    W = fd_write_append(Fd, Data),
                    case ((W =:= N) andalso (fd_fdatasync(Fd) >= 0)) of
                        true -> true;
                        false ->
                            fd_ftruncate(Fd, PreSz),
                            fd_fdatasync(Fd),
                            nil
                    end
            end
    end.

%% Atomically write data to path via temp file -> pwrite -> fdatasync -> rename -> fsync-dir.
% local
% !caps: (!fs !try)
% -spec write_atomic(string(), string(), string()) -> result(boolean(), string()).
write_atomic(Dir, Path, Data) ->
    Tmp = (Path ++ ".tmp"),
    Fd = fd_open(Tmp, 86, 420),
    case (Fd < 0) of
        true -> err(("open failed: " ++ Tmp));
        false ->
            Wok = pwrite_all(Fd, Data, 0),
            Sok = case al_truthy(Wok) of
                true -> (fd_fdatasync(Fd) >= 0);
                false -> nil
            end,
            _ = fd_close(Fd),
            case (not al_truthy(Sok)) of
                true -> err(("write/fsync failed: " ++ Tmp));
                false ->
                    Rn = al_try(fun() -> sys_rename(Tmp, Path) end),
                    case ((is_tuple(Rn) andalso element(1, Rn) =:= al_vec) andalso
                        (al_at(Rn, 0) =:= ok) andalso
                        al_truthy(al_at(Rn, 1))) of
                        true ->
                            case (fd_fsync_dir(Dir) >= 0) of
                                true -> ok(true);
                                false -> err(("fsync-dir failed: " ++ Dir))
                            end;
                        false -> err(("rename failed: " ++ Tmp ++ " -> " ++ Path))
                    end
            end
    end.

%% Read entire regular file if it exists: only ENOENT (-2) yields (Ok nil); EACCES/EIO/etc fail loudly.
% local
% !caps: (!fs !try)
% -spec read_optional_file(string()) -> result(string() | nil, string()).
read_optional_file(Path) ->
    Fd = fd_open(Path, 64, 0),
    case (Fd =:= -2) of
        true -> ok(nil);
        false -> case (Fd < 0) of
            true -> err(("open failed (errno=" ++ al_str(al_wrap((0 - Fd))) ++ "): " ++ Path));
            false -> fd_close(Fd),
            R = al_try(fun() -> read_file(Path) end),
            case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
                true -> ok(al_at(R, 1));
                false -> err(("read failed: " ++ Path))
            end
        end
    end.

%% Truncate wal.bin at valid-end bytes and fdatasync so torn trailing bytes are removed cleanly.
% local
% !caps: !fs
% -spec truncate_wal_file(string(), integer()) -> result(boolean(), string()).
truncate_wal_file(WalPath, ValidEnd) ->
    Fd = fd_open(WalPath, 70, 420),
    case (Fd < 0) of
        true -> err(("open for truncate failed: " ++ WalPath));
        false ->
            Ok1 = case (ValidEnd =:= 0) of
                true -> case (fd_ftruncate(Fd, 0) >= 0) of true -> pwrite_all(Fd, wal_header(), 0); false -> nil end;
                false -> (fd_ftruncate(Fd, ValidEnd) >= 0)
            end,
            Ok2 = case al_truthy(Ok1) of true -> (fd_fdatasync(Fd) >= 0); false -> nil end,
            _ = fd_close(Fd),
            case al_truthy(Ok2) of
                true -> ok(true);
                false -> err(("truncate/fsync failed: " ++ WalPath))
            end
    end.

make_replayacc(Term, VotedFor, Voters, Log, LastIdx) -> #replayacc{term = Term, voted_for = VotedFor, voters = Voters, log = Log, last_idx = LastIdx}.
replayacc_p(X) -> is_record(X, replayacc).
replayacc_term(#replayacc{term = Val}) -> Val.
replayacc_with_term(Rec, Val) -> Rec#replayacc{term = Val}.
replayacc_voted_for(#replayacc{voted_for = Val}) -> Val.
replayacc_with_voted_for(Rec, Val) -> Rec#replayacc{voted_for = Val}.
replayacc_voters(#replayacc{voters = Val}) -> Val.
replayacc_with_voters(Rec, Val) -> Rec#replayacc{voters = Val}.
replayacc_log(#replayacc{log = Val}) -> Val.
replayacc_with_log(Rec, Val) -> Rec#replayacc{log = Val}.
replayacc_last_idx(#replayacc{last_idx = Val}) -> Val.
replayacc_with_last_idx(Rec, Val) -> Rec#replayacc{last_idx = Val}.

%% Drop entries with index > keep-idx from log map in O(|m|) time for sparse/gapped logs.
% local
% -spec drop_after_keys(list(integer()), #{integer() => walentry()}, integer()) -> #{integer() => walentry()}.
drop_after_keys(Ks, M, Keep) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            drop_after_keys(
                al_cdr(Ks),
                case (K > Keep) of
                    true -> maps:remove(K, M);
                    false -> M
                end,
                Keep
            )
    end.

%% Drop entries in [idx, hi] from log map directly when the span is small relative to |m|.
%% Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
% local
% -spec drop_after_dense(#{integer() => walentry()}, integer(), integer()) -> #{integer() => walentry()}.
drop_after_dense(M, Idx, Hi) ->
    case (Idx > Hi) of
        true -> M;
        false ->
            M1 = case maps:is_key(Idx, M) of
                true -> maps:remove(Idx, M);
                false -> M
            end,
            case (Idx =:= Hi) of
                true -> M1;
                false -> drop_after_dense(M1, al_wrap((Idx + 1)), Hi)
            end
    end.

%% Drop entries with index > keep from m in O(min(hi - keep, |m|)) time.
% local
% -spec drop_after(#{integer() => walentry()}, integer(), integer()) -> #{integer() => walentry()}.
drop_after(M, Keep, Hi) ->
    case (Hi =< Keep) of
        true -> M;
        false -> case ((Keep >= 0) andalso (al_wrap((Hi - Keep)) =< al_len(M))) of
            true -> drop_after_dense(M, al_wrap((Keep + 1)), Hi);
            false -> drop_after_keys(maps:keys(M), M, Keep)
        end
    end.

%% Insert WalEntry list into log map, tracking max index.
% local
% -spec put_entries_loop(list(walentry()), #{integer() => walentry()}, integer()) -> {#{integer() => walentry()}, integer()}.
put_entries_loop(Es, M, Hi) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(M, Hi);
        false ->
            E = al_car(Es),
            Idx = walentry_index(E),
            put_entries_loop(
                al_cdr(Es),
                al_put(M, Idx, E),
                case (Idx > Hi) of
                    true -> Idx;
                    false -> Hi
                end
            )
    end.

%% Decode and apply one verified WAL record body to acc; returns updated acc or nil on bad payload.
% local
% -spec apply_wal_body(replayacc(), string()) -> replayacc() | nil.
apply_wal_body(Acc, Body) ->
    N = al_len(Body),
    case (N < 1) of
        true -> nil;
        false ->
            Typ = al_at(Body, 0),
            case (Typ =:= 1) of
                true -> Mr = dec_meta_body(Body, 1, N),
                case ((Mr =:= nil orelse Mr =:= []) orelse (not (al_at(Mr, 3) =:= N))) of
                    true -> nil;
                    false ->
                        Nt = al_at(Mr, 0),
                        Nv = al_at(Mr, 1),
                        Nvs = al_at(Mr, 2),
                        Ct = replayacc_term(Acc),
                        Cv = replayacc_voted_for(Acc),
                        case (Nt < Ct) of
                            true -> Acc;
                            false -> case (Nt > Ct) of
                                true -> make_replayacc(Nt, Nv, Nvs, replayacc_log(Acc), replayacc_last_idx(Acc));
                                false -> make_replayacc(
                                    Ct,
                                    case (Cv =:= nil orelse Cv =:= []) of
                                        true -> Nv;
                                        false -> Cv
                                    end,
                                    Nvs,
                                    replayacc_log(Acc),
                                    replayacc_last_idx(Acc)
                                )
                            end
                        end
                end;
                false -> case (Typ =:= 2) of
                    true -> case (N < 5) of
                        true -> nil;
                        false ->
                            Cnt = dec_u32(Body, 1),
                            Er = case (Cnt > 1048576) of
                                true -> nil;
                                false -> dec_entries_loop(Body, 5, N, Cnt, nil)
                            end,
                            case ((Er =:= nil orelse Er =:= []) orelse (not (al_cdr(Er) =:= N))) of
                                true -> nil;
                                false ->
                                    Ins = put_entries_loop(al_car(Er), replayacc_log(Acc), replayacc_last_idx(Acc)),
                                    replayacc_with_last_idx(replayacc_with_log(Acc, al_car(Ins)), al_cdr(Ins))
                            end
                    end;
                    false -> case (Typ =:= 3) of
                        true -> case (not (N =:= 9)) of
                            true -> nil;
                            false ->
                                Keep = dec_u60(Body, 1),
                                case (Keep < 0) of
                                    true -> nil;
                                    false ->
                                        M1 = drop_after(replayacc_log(Acc), Keep, replayacc_last_idx(Acc)),
                                        replayacc_with_last_idx(
                                            replayacc_with_log(Acc, M1),
                                            case (Keep < replayacc_last_idx(Acc)) of
                                                true -> Keep;
                                                false -> replayacc_last_idx(Acc)
                                            end
                                        )
                                end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% O(1) structural pre-filter checking whether data at pos can begin a valid WAL frame within [pos, n).
% local
% -spec frame_header_plausible_p(string(), integer(), integer()) -> boolean().
frame_header_plausible_p(Data, Pos, N) ->
    case (al_wrap((Pos + 9)) > N) of
        true -> nil;
        false ->
            B0 = al_at(Data, Pos),
            Ty = al_at(Data, al_wrap((Pos + 8))),
            case ((B0 > 2) orelse (Ty < 1) orelse (Ty > 3)) of
                true -> nil;
                false ->
                    Rlen = dec_u32(Data, Pos),
                    Rend = al_wrap((al_wrap((Pos + 8)) + Rlen)),
                    case ((Rlen < 1) orelse (Rlen > 33554432) orelse (Rend > N)) of
                        true -> nil;
                        false -> case (Ty =:= 3) of
                            true -> (Rlen =:= 9);
                            false -> case (Ty =:= 1) of
                                true -> case (Rlen >= 22) of
                                    true ->
                                        case (al_at(Data, al_wrap((Pos + 17))) =< 1) of
                                            true ->
                                                begin
                                                    Vcnt = dec_u32(Data, al_wrap((Pos + 26))),
                                                    ((Vcnt >= 0) andalso (Vcnt =< 4096) andalso (Rlen =:= al_wrap((22 + al_wrap((Vcnt * 8))))))
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case (Rlen >= 5) of
                                    true ->
                                        begin
                                            Cnt = dec_u32(Data, al_wrap((Pos + 9))),
                                            case (Cnt >= 0) of
                                                true ->
                                                    case (Cnt =< 1048576) of
                                                        true ->
                                                            case (Cnt =:= 0) of
                                                                true -> (Rlen =:= 5);
                                                                false -> (Rlen >= al_wrap((5 + al_wrap((Cnt * 30)))))
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                        end;
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% True when body is a structurally well-formed WAL record payload (type 1, 2, or 3).
% local
% -spec valid_wal_body_p(string()) -> boolean().
valid_wal_body_p(Body) ->
    N = al_len(Body),
    case (N < 1) of
        true -> nil;
        false ->
            Typ = al_at(Body, 0),
            case (Typ =:= 1) of
                true -> Mr = dec_meta_body(Body, 1, N),
                ((not (Mr =:= nil orelse Mr =:= [])) andalso (al_at(Mr, 3) =:= N));
                false -> case (Typ =:= 2) of
                    true -> case (N < 5) of
                        true -> nil;
                        false ->
                            Cnt = dec_u32(Body, 1),
                            Er = case (Cnt > 1048576) of
                                true -> nil;
                                false -> dec_entries_loop(Body, 5, N, Cnt, nil)
                            end,
                            ((not (Er =:= nil orelse Er =:= [])) andalso (al_cdr(Er) =:= N))
                    end;
                    false -> case (Typ =:= 3) of
                        true -> ((N =:= 9) andalso (dec_u60(Body, 1) >= 0));
                        false -> nil
                    end
                end
            end
    end.

%% Verify a contiguous chain of chained-CRC, structurally valid WAL frames from pos to exact EOF n.
%% Returns (cons status remaining-crc-budget) where status is 'found, 'miss, or 'budget-exhausted.
% local
% -spec valid_frame_chain_p(string(), integer(), integer(), integer(), integer(), integer()) -> {atom(), integer()}.
valid_frame_chain_p(Data, Pos, N, PrevCrc, Frames, Budget) ->
    case (Pos =:= N) of
        true -> al_cons(case (Frames > 0) of
    true -> found;
    false -> miss
end, Budget);
        false -> case (not al_truthy(frame_header_plausible_p(Data, Pos, N))) of
            true -> al_cons(miss, Budget);
            false -> Rlen = dec_u32(Data, Pos),
            case (Budget < Rlen) of
                true -> al_cons('budget-exhausted', 0);
                false ->
                    Bstart = al_wrap((Pos + 8)),
                    Rend = al_wrap((Bstart + Rlen)),
                    Rcrc = dec_u32(Data, al_wrap((Pos + 4))),
                    Body = al_sub(Data, Bstart, Rend),
                    Budget1 = al_wrap((Budget - case (Rlen > 0) of
    true -> Rlen;
    false -> 1
end)),
                    case ((wal_body_crc(PrevCrc, al_sub(Data, Pos, al_wrap((Pos + 4))), Body) =:= Rcrc) andalso
                        al_truthy(valid_wal_body_p(Body))) of
                        true -> valid_frame_chain_p(Data, Rend, N, Rcrc, al_wrap((Frames + 1)), Budget1);
                        false -> al_cons(miss, Budget1)
                    end
            end
        end
    end.

%% Bounded forward scan for a contiguous chain of chained-CRC WAL frames ending at exact EOF n.
% local
% -spec has_valid_frame_after_loop(string(), integer(), integer(), integer(), integer(), integer()) -> atom().
has_valid_frame_after_loop(Data, Pos, N, PrevCrc, CrcBudget, StepsLeft) ->
    case (al_wrap((Pos + 9)) > N) of
        true -> none;
        false -> case ((StepsLeft =< 0) orelse (CrcBudget =< 0)) of
            true -> 'budget-exhausted';
            false -> case (not al_truthy(frame_header_plausible_p(Data, Pos, N))) of
                true -> has_valid_frame_after_loop(
                    Data,
                    al_wrap((Pos + 1)),
                    N,
                    PrevCrc,
                    CrcBudget,
                    al_wrap((StepsLeft - 1))
                );
                false -> Res = valid_frame_chain_p(Data, Pos, N, PrevCrc, 0, CrcBudget),
                case (al_car(Res) =:= found) of
                    true -> found;
                    false -> case (al_car(Res) =:= 'budget-exhausted') of
                        true -> 'budget-exhausted';
                        false -> has_valid_frame_after_loop(
                            Data,
                            al_wrap((Pos + 1)),
                            N,
                            PrevCrc,
                            al_cdr(Res),
                            al_wrap((StepsLeft - 1))
                        )
                    end
                end
            end
        end
    end.

%% Scan [pos, n - 9] for a contiguous chain of chained-CRC WAL frames ending cleanly at exact EOF n.
%% Budgets scale linearly with file length n (steps=n, crc=n+32 MiB) and fail closed if exhausted.
% local
% -spec has_valid_frame_after(string(), integer(), integer(), integer()) -> atom().
has_valid_frame_after(Data, Pos, N, PrevCrc) ->
    has_valid_frame_after_loop(Data, Pos, N, PrevCrc, al_wrap((N + 33554432)), N).

%% Classify a bad frame at off as torn tail or mid-WAL corruption, failing closed on scan budget.
% local
% -spec classify_tail_scan(string(), integer(), integer(), integer(), integer(), replayacc(), string()) -> result({replayacc(), integer(), boolean(), integer()}, string()).
classify_tail_scan(Data, Off, N, Rcrc, PrevCrc, Acc, ErrMsg) ->
    Scan = has_valid_frame_after(Data, al_wrap((Off + 1)), N, Rcrc),
    case (Scan =:= found) of
        true -> err(ErrMsg);
        false -> case (Scan =:= 'budget-exhausted') of
            true -> err("wal recovery scan budget exhausted");
            false -> ok(al_vec([Acc, Off, true, PrevCrc]))
        end
    end.

%% Replay WAL frames from off; returns (Ok #(acc valid-end truncated-p last-crc)) or (Err msg).
% local
% -spec replay_wal_loop(string(), integer(), integer(), integer(), replayacc()) -> result({replayacc(), integer(), boolean(), integer()}, string()).
replay_wal_loop(Data, Off, N, PrevCrc, Acc) ->
    case (Off =:= N) of
        true -> ok(al_vec([Acc, Off, nil, PrevCrc]));
        false -> case (al_wrap((N - Off)) < 8) of
            true -> ok(al_vec([Acc, Off, true, PrevCrc]));
            false -> Rlen = dec_u32(Data, Off),
            Rcrc = dec_u32(Data, al_wrap((Off + 4))),
            BodyStart = al_wrap((Off + 8)),
            case ((Rlen =< 0) orelse (Rlen > 33554432) orelse (al_wrap((BodyStart + Rlen)) > N)) of
                true -> classify_tail_scan(
                    Data,
                    Off,
                    N,
                    Rcrc,
                    PrevCrc,
                    Acc,
                    ("corrupted mid-wal frame length at offset " ++ al_str(Off))
                );
                false -> RecEnd = al_wrap((BodyStart + Rlen)),
                Body = al_sub(Data, BodyStart, RecEnd),
                Actual = wal_body_crc(PrevCrc, al_sub(Data, Off, al_wrap((Off + 4))), Body),
                case (not (Actual =:= Rcrc)) of
                    true ->
                        case (RecEnd =:= N) of
                            true ->
                                classify_tail_scan(
                                    Data,
                                    Off,
                                    N,
                                    Rcrc,
                                    PrevCrc,
                                    Acc,
                                    ("corrupted wal frame crc at offset " ++ al_str(Off))
                                );
                            false -> err(("corrupted wal frame crc at offset " ++ al_str(Off)))
                        end;
                    false ->
                        Acc1 = apply_wal_body(Acc, Body),
                        case (Acc1 =:= nil orelse Acc1 =:= []) of
                            true ->
                                case (RecEnd =:= N) of
                                    true ->
                                        classify_tail_scan(
                                            Data,
                                            Off,
                                            N,
                                            Rcrc,
                                            PrevCrc,
                                            Acc,
                                            ("corrupted wal record body at offset " ++ al_str(Off))
                                        );
                                    false -> err(("corrupted wal record body at offset " ++ al_str(Off)))
                                end;
                            false -> replay_wal_loop(Data, RecEnd, N, Rcrc, Acc1)
                        end
                end
            end
        end
    end.

%% Collect map keys strictly greater than snap-idx.
% local
% -spec post_snap_keys(list(integer()), integer(), list(integer())) -> list(integer()).
post_snap_keys(Ks, SnapIdx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            post_snap_keys(
                al_cdr(Ks),
                SnapIdx,
                case (K > SnapIdx) of
                    true -> al_cons(K, Acc);
                    false -> Acc
                end
            )
    end.

%% Reverse-append xs onto tail.
% local
% -spec rev_append_i64s(list(integer()), list(integer())) -> list(integer()).
rev_append_i64s(Xs, Tail) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tail;
        false -> rev_append_i64s(al_cdr(Xs), al_cons(al_car(Xs), Tail))
    end.

%% Split list xs into two halves (a . b) for O(n log n) merge sort.
% local
% -spec split_i64s(list(integer()), list(integer()), list(integer())) -> {list(integer()), list(integer())}.
split_i64s(Xs, A, B) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(A, B);
        false -> split_i64s(al_cdr(Xs), B, al_cons(al_car(Xs), A))
    end.

%% Merge two ascending i64 lists tail-recursively.
% local
% -spec merge_i64s(list(integer()), list(integer()), list(integer())) -> list(integer()).
merge_i64s(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> rev_append_i64s(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> rev_append_i64s(Acc, A);
            false -> case (al_car(A) =< al_car(B)) of
                true -> merge_i64s(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> merge_i64s(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Sort an i64 list in ascending order in O(n log n).
% local
% -spec sort_i64s(list(integer())) -> list(integer()).
sort_i64s(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false ->
            Sp = split_i64s(Xs, nil, nil),
            merge_i64s(sort_i64s(al_car(Sp)), sort_i64s(al_cdr(Sp)), nil)
    end.

%% Gather WalEntry records for sorted ascending indices ks.
% local
% -spec collect_by_keys(#{integer() => walentry()}, list(integer()), list(walentry())) -> list(walentry()).
collect_by_keys(M, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> collect_by_keys(M, al_cdr(Ks), al_cons(maps:get(al_car(Ks), M, nil), Acc))
    end.

%% Collect chronological WalEntry list for dense contiguous indices in [idx, hi] without sorting.
%% Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
% local
% -spec collect_post_snap_dense(#{integer() => walentry()}, integer(), integer(), list(walentry())) -> list(walentry()).
collect_post_snap_dense(M, Idx, Hi, Acc) ->
    case (Idx > Hi) of
        true -> lists:reverse(Acc);
        false ->
            Acc1 = case maps:is_key(Idx, M) of
                true -> al_cons(maps:get(Idx, M, nil), Acc);
                false -> Acc
            end,
            case (Idx =:= Hi) of
                true -> lists:reverse(Acc1);
                false -> collect_post_snap_dense(M, al_wrap((Idx + 1)), Hi, Acc1)
            end
    end.

%% Collect chronological WalEntry list for indices > snap-idx: O(n) dense fast path, O(|m| log |m|) sparse fallback.
% local
% -spec collect_post_snap(#{integer() => walentry()}, integer(), integer()) -> list(walentry()).
collect_post_snap(M, SnapIdx, Hi) ->
    case ((Hi =< SnapIdx) orelse (al_len(M) =:= 0)) of
        true -> nil;
        false -> case ((SnapIdx >= 0) andalso (al_wrap((Hi - SnapIdx)) =< al_wrap((2 * al_len(M))))) of
            true -> collect_post_snap_dense(M, al_wrap((SnapIdx + 1)), Hi, nil);
            false -> collect_by_keys(M, sort_i64s(post_snap_keys(maps:keys(M), SnapIdx, nil)), nil)
        end
    end.

%% Decode snap.bin bytes into #(snap-idx snap-term snap-voters snap-kv) or Err.
% local
% -spec decode_snap_file(string()) -> result({integer(), integer(), list(integer()), #{string() => string()}}, string()).
decode_snap_file(Blob) ->
    N = al_len(Blob),
    case ((N < 28) orelse (not (al_sub(Blob, 0, 4) =:= "RSN1")) orelse (not al_truthy(verify_crc(Blob)))) of
        true -> err("corrupted snap.bin header or crc");
        false ->
            End = al_wrap((N - 4)),
            Sidx = dec_u60(Blob, 4),
            Stm = dec_u60(Blob, 12),
            Vr = dec_voters(Blob, 20, End),
            case ((Sidx < 0) orelse
                (Stm < 0) orelse
                (Vr =:= nil orelse Vr =:= []) orelse
                (al_wrap((al_cdr(Vr) + 4)) > End)) of
                true -> err("corrupted snap.bin voters");
                false ->
                    Kcnt = dec_u32(Blob, al_cdr(Vr)),
                    Kvr = dec_kv_loop(Blob, al_wrap((al_cdr(Vr) + 4)), End, Kcnt, #{}),
                    case ((Kvr =:= nil orelse Kvr =:= []) orelse (not (al_cdr(Kvr) =:= End))) of
                        true -> err("corrupted snap.bin kv payload");
                        false -> ok(al_vec([Sidx, Stm, al_car(Vr), al_car(Kvr)]))
                    end
            end
    end.

%% Decode meta.bin bytes (v1 or v2 with immutable base-voters) into #(term voted-for voters base-voters) or Err.
% local
% -spec decode_meta_file(string()) -> result({integer(), integer() | nil, list(integer()), list(integer())}, string()).
decode_meta_file(Blob) ->
    N = al_len(Blob),
    case ((N < 29) orelse (not (al_sub(Blob, 0, 4) =:= "RMT1")) orelse (not al_truthy(verify_crc(Blob)))) of
        true -> err("corrupted meta.bin header or crc");
        false ->
            Ver = dec_u32(Blob, 4),
            End = al_wrap((N - 4)),
            case (Ver =:= 1) of
                true -> Mr = dec_meta_body(Blob, 8, End),
                case ((Mr =:= nil orelse Mr =:= []) orelse (not (al_at(Mr, 3) =:= End))) of
                    true -> err("corrupted meta.bin body");
                    false -> ok(al_vec([al_at(Mr, 0), al_at(Mr, 1), al_at(Mr, 2), nil]))
                end;
                false -> case (Ver =:= 2) of
                    true -> Mr_1 = dec_meta_body(Blob, 8, End),
                    case (Mr_1 =:= nil orelse Mr_1 =:= []) of
                        true -> err("corrupted meta.bin body");
                        false ->
                            Br = dec_voters(Blob, al_at(Mr_1, 3), End),
                            case ((Br =:= nil orelse Br =:= []) orelse (not (al_cdr(Br) =:= End))) of
                                true -> err("corrupted meta.bin base-voters");
                                false -> ok(al_vec([al_at(Mr_1, 0), al_at(Mr_1, 1), al_at(Mr_1, 2), al_car(Br)]))
                            end
                    end;
                    false -> err("unsupported meta.bin version")
                end
            end
    end.

%% Internal recovery helper returning (Ok (cons RaftRecovered last-wal-crc)) or (Err msg).
% local
% !caps: (!fs !try)
% -spec recover_dir_with_crc(string(), list(integer())) -> result({raftrecovered(), integer()}, string()).
recover_dir_with_crc(Dir, DefaultVoters) ->
    Sr = read_optional_file((Dir ++ "/snap.bin")),
    case Sr of
        _ -> err(e);
        _ -> SnapRes = case (sblob =:= nil orelse sblob =:= []) of
            true -> ok(al_vec([0, 0, DefaultVoters, #{}]));
            false -> decode_snap_file(sblob)
        end,
        case SnapRes of
            _ -> err(e);
            _ -> Mr = read_optional_file((Dir ++ "/meta.bin")),
            case Mr of
                _ -> err(e);
                _ -> MetaRes = case (mblob =:= nil orelse mblob =:= []) of
                    true -> ok(al_vec([0, nil, al_at(sp0, 2), al_at(sp0, 2)]));
                    false -> decode_meta_file(mblob)
                end,
                case MetaRes of
                    _ -> err(e);
                    _ -> BaseVs = case ((sblob =:= nil orelse sblob =:= []) andalso (not al_null(al_at(mp, 3)))) of
                        true -> al_at(mp, 3);
                        false -> al_at(sp0, 2)
                    end,
                    Sp = al_vec([al_at(sp0, 0), al_at(sp0, 1), BaseVs, al_at(sp0, 3)]),
                    recover_wal_stage(Dir, Sp, al_vec([al_at(mp, 0), al_at(mp, 1), al_at(mp, 2)]));
                    _ -> nil
                end;
                _ -> nil
            end;
            _ -> nil
        end;
        _ -> nil
    end.

%% Replay snapshot + metadata + WAL from dir, truncating any torn tail and rejecting mid-file corruption.
% !caps: (!fs !try)
% -spec raft_store_recover_dir(string(), list(integer())) -> result(raftrecovered(), string()).
raft_store_recover_dir(Dir, DefaultVoters) ->
    case recover_dir_with_crc(Dir, DefaultVoters) of
        _ -> err(e);
        _ -> ok(al_car(pr));
        _ -> nil
    end.

%% Stage 2 of recovery: replay wal.bin on top of decoded snapshot sp and metadata mp, returning last CRC.
% local
% !caps: (!fs !try)
% -spec recover_wal_stage(string(), {integer(), integer(), list(integer()), #{string() => string()}}, {integer(), integer() | nil, list(integer())}) -> result({raftrecovered(), integer()}, string()).
recover_wal_stage(Dir, Sp, Mp) ->
    WalPath = (Dir ++ "/wal.bin"),
    Wr = read_optional_file(WalPath),
    Acc0 = make_replayacc(al_at(Mp, 0), al_at(Mp, 1), al_at(Mp, 2), #{}, al_at(Sp, 0)),
    Icrc = wal_init_crc(),
    case Wr of
        _ -> err(e);
        _ -> case ((wblob =:= nil orelse wblob =:= []) orelse (al_len(wblob) =:= 0)) of
            true -> ok(
                al_cons(make_raftrecovered(
                    al_at(Mp, 0),
                    al_at(Mp, 1),
                    al_at(Mp, 2),
                    al_at(Sp, 0),
                    al_at(Sp, 1),
                    al_at(Sp, 2),
                    al_at(Sp, 3),
                    nil,
                    nil
                ), Icrc)
            );
            false -> case (al_len(wblob) < 8) of
                true -> case truncate_wal_file(WalPath, 0) of
                    _ -> err(e);
                    _ -> ok(
                        al_cons(make_raftrecovered(
                            al_at(Mp, 0),
                            al_at(Mp, 1),
                            al_at(Mp, 2),
                            al_at(Sp, 0),
                            al_at(Sp, 1),
                            al_at(Sp, 2),
                            al_at(Sp, 3),
                            nil,
                            true
                        ), Icrc)
                    );
                    _ -> nil
                end;
                false -> case ((not (al_sub(wblob, 0, 4) =:= "RWL2")) orelse (not (dec_u32(wblob, 4) =:= 2))) of
                    true -> err("corrupted wal.bin magic header");
                    false -> case replay_wal_loop(wblob, 8, al_len(wblob), Icrc, Acc0) of
                        _ -> err(e);
                        _ -> Acc1 = al_at(res, 0),
                        ValidEnd = al_at(res, 1),
                        TruncP = al_at(res, 2),
                        LastCrc = al_at(res, 3),
                        TrOk = case al_truthy(TruncP) of
                            true -> truncate_wal_file(WalPath, ValidEnd);
                            false -> ok(true)
                        end,
                        case TrOk of
                            _ -> err(e);
                            _ -> Es = collect_post_snap(replayacc_log(Acc1), al_at(Sp, 0), replayacc_last_idx(Acc1)),
                            ok(
                                al_cons(make_raftrecovered(
                                    replayacc_term(Acc1),
                                    replayacc_voted_for(Acc1),
                                    replayacc_voters(Acc1),
                                    al_at(Sp, 0),
                                    al_at(Sp, 1),
                                    al_at(Sp, 2),
                                    al_at(Sp, 3),
                                    Es,
                                    TruncP
                                ), LastCrc)
                            );
                            _ -> nil
                        end;
                        _ -> nil
                    end
                end
            end
        end;
        _ -> nil
    end.

make_storehandles(Fds, Crcs) -> #storehandles{fds = Fds, crcs = Crcs}.
storehandles_p(X) -> is_record(X, storehandles).
storehandles_fds(#storehandles{fds = Val}) -> Val.
storehandles_with_fds(Rec, Val) -> Rec#storehandles{fds = Val}.
storehandles_crcs(#storehandles{crcs = Val}) -> Val.
storehandles_with_crcs(Rec, Val) -> Rec#storehandles{crcs = Val}.

%% Open wal.bin in append mode, writing the 8-byte header when creating a new/empty file.
% local
% !caps: !fs
% -spec open_wal_append(string()) -> integer().
open_wal_append(Dir) ->
    Wpath = (Dir ++ "/wal.bin"),
    Fd = fd_open(Wpath, 102, 420),
    case (Fd < 0) of
        true -> -1;
        false ->
            Sz = fd_size(Fd),
            case (Sz =:= 0) of
                true ->
                    case (al_truthy(append_sync(Fd, wal_header())) andalso (fd_fsync_dir(Dir) >= 0)) of
                        true -> Fd;
                        false ->
                            fd_close(Fd),
                            -1
                    end;
                false -> Fd
            end
    end.

%% Close an open WAL fd and drop its cached chain CRC for node-id if present.
% local
% !caps: !fs
% -spec close_node_handle(storehandles(), integer()) -> storehandles().
close_node_handle(H, NodeId) ->
    Fds = storehandles_fds(H),
    Crcs = storehandles_crcs(H),
    case maps:is_key(NodeId, Fds) of
        true ->
            Fd = maps:get(NodeId, Fds, nil),
            case (Fd >= 0) of
                true -> fd_close(Fd);
                false -> 0
            end,
            make_storehandles(
                maps:remove(NodeId, Fds),
                case maps:is_key(NodeId, Crcs) of
                    true -> maps:remove(NodeId, Crcs);
                    false -> Crcs
                end
            );
        false ->
            make_storehandles(
                Fds,
                case maps:is_key(NodeId, Crcs) of
                    true -> maps:remove(NodeId, Crcs);
                    false -> Crcs
                end
            )
    end.

%% Close all open WAL fds on shutdown.
% local
% !caps: !fs
% -spec close_all_fds(#{integer() => integer()}, list(integer())) -> boolean().
close_all_fds(Fds, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            Fd = maps:get(al_car(Ks), Fds, nil),
            case (Fd >= 0) of
                true -> fd_close(Fd);
                false -> 0
            end,
            close_all_fds(Fds, al_cdr(Ks))
    end.

%% Handle StoreInitNode: ensure dir, recover/verify disk state, persist initial meta.bin if absent, open WAL fd.
% local
% !caps: (!fs !actors !try)
% -spec handle_init_node(string(), storehandles(), integer(), list(integer()), pid()) -> storehandles().
handle_init_node(DataDir, H, NodeId, DefaultVoters, ReplyTo) ->
    ensure_dir(DataDir),
    Ndir = raft_store_node_dir(DataDir, NodeId),
    _ = ensure_dir(Ndir),
    H0 = close_node_handle(H, NodeId),
    case recover_dir_with_crc(Ndir, DefaultVoters) of
        _ -> (ReplyTo ! {storerecres, err(e)}),
        H0;
        _ -> Rec = al_car(pr),
        LastCrc = al_cdr(pr),
        Mpath = (Ndir ++ "/meta.bin"),
        Mexist = read_optional_file(Mpath),
        InitMetaRes = case Mexist of
            _ -> err(e);
            _ -> write_atomic(
                Ndir,
                Mpath,
                encode_meta_file(
                    raftrecovered_term(Rec),
                    raftrecovered_voted_for(Rec),
                    raftrecovered_voters(Rec),
                    raftrecovered_snap_voters(Rec)
                )
            );
            _ -> ok(true);
            _ -> nil
        end,
        case InitMetaRes of
            _ -> (ReplyTo ! {storerecres, err(e)}),
            H0;
            _ -> Fd = open_wal_append(Ndir),
            case (Fd < 0) of
                true ->
                    (ReplyTo ! {storerecres, err(("failed to open wal.bin in " ++ Ndir))}),
                    H0;
                false ->
                    (ReplyTo ! {storerecres, ok(Rec)}),
                    make_storehandles(
                        al_put(storehandles_fds(H0), NodeId, Fd),
                        al_put(storehandles_crcs(H0), NodeId, LastCrc)
                    )
            end;
            _ -> nil
        end;
        _ -> nil
    end.

%% Handle StoreSaveSnap: atomic snap.bin + atomic meta.bin + atomic compacted wal.bin rewrite.
%% Keeps the old WAL fd and chain CRC intact until the replacement wal.bin is atomically renamed and reopened.
% local
% !caps: (!fs !actors !try)
% -spec handle_save_snap(string(), storehandles(), integer(), integer(), integer() | nil, list(integer()), integer(), integer(), list(integer()), #{string() => string()}, list(walentry()), pid()) -> storehandles().
handle_save_snap(DataDir, H, NodeId, Term, VotedFor, Voters, Sidx, Sterm, Svoters, Skv, Rem, ReplyTo) ->
    Ndir = raft_store_node_dir(DataDir, NodeId),
    Sbytes = encode_snap_file(Sidx, Sterm, Svoters, Skv),
    case write_atomic(Ndir, (Ndir ++ "/snap.bin"), Sbytes) of
        _ -> (ReplyTo ! {storeack, nil, e}),
        H;
        _ -> Mbytes = encode_meta_file(Term, VotedFor, Voters, Svoters),
        case write_atomic(Ndir, (Ndir ++ "/meta.bin"), Mbytes) of
            _ -> (ReplyTo ! {storeack, nil, e}),
            H;
            _ -> Mfr = encode_wal_meta(wal_init_crc(), Term, VotedFor, Voters),
            Afr = case (Rem =:= nil orelse Rem =:= []) of
                true -> al_cons("", al_cdr(Mfr));
                false -> encode_wal_append(al_cdr(Mfr), Rem)
            end,
            Wbytes = (wal_header() ++ al_car(Mfr) ++ al_car(Afr)),
            FinalCrc = al_cdr(Afr),
            case write_atomic(Ndir, (Ndir ++ "/wal.bin"), Wbytes) of
                _ -> (ReplyTo ! {storeack, nil, e}),
                H;
                _ -> NewFd = open_wal_append(Ndir),
                case (NewFd < 0) of
                    true ->
                        H0 = close_node_handle(H, NodeId),
                        (ReplyTo ! {storeack, nil, "reopen wal failed"}),
                        H0;
                    false ->
                        H0_1 = close_node_handle(H, NodeId),
                        (ReplyTo ! {storeack, true, ""}),
                        make_storehandles(
                            al_put(storehandles_fds(H0_1), NodeId, NewFd),
                            al_put(storehandles_crcs(H0_1), NodeId, FinalCrc)
                        )
                end;
                _ -> nil
            end;
            _ -> nil
        end;
        _ -> nil
    end.

%% Append one pre-encoded chained WAL frame for nid, updating its chain CRC iff append-sync succeeds.
% local
% !caps: !fs
% -spec append_chained_frame(storehandles(), integer(), {string(), integer()}) -> {boolean(), storehandles()}.
append_chained_frame(H, Nid, Fr) ->
    Fds = storehandles_fds(H),
    Fd = al_map_get_or(Fds, Nid, -1),
    Ok = case (Fd >= 0) of
        true -> append_sync(Fd, al_car(Fr));
        false -> nil
    end,
    case al_truthy(Ok) of
        true -> al_cons(true, make_storehandles(Fds, al_put(storehandles_crcs(H), Nid, al_cdr(Fr))));
        false -> al_cons(nil, H)
    end.

%% Storage actor event loop owning all open WAL descriptors and chain CRCs for one persistent cluster.
% local
% !caps: (!fs !actors !try)
% -spec store_actor_loop(string(), storehandles()) -> atom().
store_actor_loop(DataDir, H) ->
    receive
        {storeinitnode, Nid, Dflt, ReplyTo} -> store_actor_loop(DataDir, handle_init_node(DataDir, H, Nid, Dflt, ReplyTo));
        {storesavemeta, Nid_1, Term, Vf, Voters, BaseVoters, ReplyTo_1} -> Ndir = raft_store_node_dir(DataDir, Nid_1),
        Prev = al_map_get_or(storehandles_crcs(H), Nid_1, wal_init_crc()),
        Res1 = append_chained_frame(H, Nid_1, encode_wal_meta(Prev, Term, Vf, Voters)),
        Ok1 = al_car(Res1),
        H1 = al_cdr(Res1),
        Ok2 = case al_truthy(Ok1) of
            true ->
                case write_atomic(Ndir, (Ndir ++ "/meta.bin"), encode_meta_file(Term, Vf, Voters, BaseVoters)) of
                    _ -> true;
                    _ -> nil;
                    _ -> nil
                end;
            false -> nil
        end,
        (ReplyTo_1 ! {storeack, Ok2, case al_truthy(Ok2) of
    true -> "";
    false -> "save-meta failed"
end}),
        store_actor_loop(DataDir, H1);
        {storeappend, Nid_2, Entries, ReplyTo_2} -> case (Entries =:= nil orelse Entries =:= []) of
            true ->
                (ReplyTo_2 ! {storeack, true, ""}),
                store_actor_loop(DataDir, H);
            false ->
                Prev_1 = al_map_get_or(storehandles_crcs(H), Nid_2, wal_init_crc()),
                Res = append_chained_frame(H, Nid_2, encode_wal_append(Prev_1, Entries)),
                Ok = al_car(Res),
                (ReplyTo_2 ! {storeack, Ok, case al_truthy(Ok) of
    true -> "";
    false -> "wal-append failed"
end}),
                store_actor_loop(DataDir, al_cdr(Res))
        end;
        {storetruncate, Nid_3, KeepIdx, ReplyTo_3} -> Prev_2 = al_map_get_or(storehandles_crcs(H), Nid_3, wal_init_crc()),
        Res_1 = append_chained_frame(H, Nid_3, encode_wal_truncate(Prev_2, KeepIdx)),
        Ok_1 = al_car(Res_1),
        (ReplyTo_3 ! {storeack, Ok_1, case al_truthy(Ok_1) of
    true -> "";
    false -> "wal-truncate failed"
end}),
        store_actor_loop(DataDir, al_cdr(Res_1));
        {storesavesnap, Nid_4, Term_1, Vf_1, Voters_1, Sidx, Sterm, Svoters, Skv, Rem, ReplyTo_4} -> store_actor_loop(
            DataDir,
            handle_save_snap(
                DataDir,
                H,
                Nid_4,
                Term_1,
                Vf_1,
                Voters_1,
                Sidx,
                Sterm,
                Svoters,
                Skv,
                Rem,
                ReplyTo_4
            )
        );
        {storeclosenode, Nid_5, ReplyTo_5} -> H1_1 = close_node_handle(H, Nid_5),
        (ReplyTo_5 ! {storeack, true, ""}),
        store_actor_loop(DataDir, H1_1);
        {storeshutdown, ReplyTo_6} -> close_all_fds(storehandles_fds(H), maps:keys(storehandles_fds(H))),
        (ReplyTo_6 ! {storeack, true, ""}),
        stopped
    end.

%% Forward msg to the dedicated storage worker actor for nid, spawning it lazily on first use.
% local
% !caps: (!fs !actors !try)
% -spec dispatch_to_node(string(), #{integer() => pid()}, integer(), raftstoremsg()) -> #{integer() => pid()}.
dispatch_to_node(DataDir, Workers, Nid, Msg) ->
    case maps:is_key(Nid, Workers) of
        true ->
            (maps:get(Nid, Workers, nil) ! Msg),
            Workers;
        false ->
            W = spawn(fun() -> store_actor_loop(DataDir, make_storehandles(#{}, #{})) end),
            (W ! Msg),
            al_put(Workers, Nid, W)
    end.

%% Monitor and send StoreShutdown to every worker in keys in parallel, returning the set of monitored PIDs.
% local
% !caps: !actors
% -spec send_shutdown_all(#{integer() => pid()}, list(integer()), #{pid() => boolean()}) -> #{pid() => boolean()}.
send_shutdown_all(Workers, Keys, Pend) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Pend;
        false ->
            W = maps:get(al_car(Keys), Workers, nil),
            erlang:monitor(process, W),
            (W ! {storeshutdown, self()}),
            send_shutdown_all(Workers, al_cdr(Keys), al_put(Pend, W, true))
    end.

%% Wait until every monitored worker in pend exits (so every WAL fd is closed) and verify all total
%% workers reported StoreAck ok before exiting. Each worker sends StoreAck before returning so FIFO
%% per-sender ordering guarantees StoreAck arrives before its 3-tuple (list 'down p reason) notice.
% local
% !caps: !actors
% -spec await_shutdown_all(#{pid() => boolean()}, integer(), integer(), boolean()) -> boolean().
await_shutdown_all(Pend, Total, Acks, Ok) ->
    case (al_len(Pend) =:= 0) of
        true -> case al_truthy(Ok) of true -> (Acks =:= Total); false -> nil end;
        false ->
            receive
                {storeack, B, _} -> await_shutdown_all(
                    Pend,
                    Total,
                    al_wrap((Acks + 1)),
                    case al_truthy(Ok) of true -> B; false -> nil end
                );
                [down, P, _] ->
                    case maps:is_key(P, Pend) of
                        true -> await_shutdown_all(maps:remove(P, Pend), Total, Acks, Ok);
                        false -> error(invalid_message)
                    end
            after 5000 ->
                nil
            end
    end.

%% Dispatcher actor routing each replica's disk operations to its own per-node storage worker so
%% independent replicas execute WAL/meta/snapshot fsyncs concurrently without cross-node serialization.
% local
% !caps: (!fs !actors !try)
% -spec store_dispatch_loop(string(), #{integer() => pid()}) -> atom().
store_dispatch_loop(DataDir, Workers) ->
    receive
        {storeinitnode, Nid, Dflt, ReplyTo} -> store_dispatch_loop(
            DataDir,
            dispatch_to_node(DataDir, Workers, Nid, {storeinitnode, Nid, Dflt, ReplyTo})
        );
        {storesavemeta, Nid_1, Term, Vf, Voters, BaseVoters, ReplyTo_1} -> store_dispatch_loop(
            DataDir,
            dispatch_to_node(
                DataDir,
                Workers,
                Nid_1,
                {storesavemeta, Nid_1, Term, Vf, Voters, BaseVoters, ReplyTo_1}
            )
        );
        {storeappend, Nid_2, Entries, ReplyTo_2} -> store_dispatch_loop(
            DataDir,
            dispatch_to_node(DataDir, Workers, Nid_2, {storeappend, Nid_2, Entries, ReplyTo_2})
        );
        {storetruncate, Nid_3, KeepIdx, ReplyTo_3} -> store_dispatch_loop(
            DataDir,
            dispatch_to_node(DataDir, Workers, Nid_3, {storetruncate, Nid_3, KeepIdx, ReplyTo_3})
        );
        {storesavesnap, Nid_4, Term_1, Vf_1, Voters_1, Sidx, Sterm, Svoters, Skv, Rem, ReplyTo_4} -> store_dispatch_loop(
            DataDir,
            dispatch_to_node(
                DataDir,
                Workers,
                Nid_4,
                {storesavesnap, Nid_4, Term_1, Vf_1, Voters_1, Sidx, Sterm, Svoters, Skv, Rem, ReplyTo_4}
            )
        );
        {storeclosenode, Nid_5, ReplyTo_5} -> case maps:is_key(Nid_5, Workers) of
            true ->
                (maps:get(Nid_5, Workers, nil) ! {storeclosenode, Nid_5, ReplyTo_5}),
                store_dispatch_loop(DataDir, Workers);
            false ->
                (ReplyTo_5 ! {storeack, true, ""}),
                store_dispatch_loop(DataDir, Workers)
        end;
        {storeshutdown, ReplyTo_6} -> spawn(fun() -> al_apply(fun() -> Pend = send_shutdown_all(Workers, maps:keys(Workers), #{}),
    Ok = await_shutdown_all(Pend, al_len(Pend), 0, true),
    (ReplyTo_6 ! {storeack, Ok, case al_truthy(Ok) of
    true -> "";
    false -> "store worker shutdown failed"
end}),
    stopped end, nil) end),
        stopped
    end.

%% Copy entries with key in [from, to] into acc; falls back to map-fold when the span exceeds map size.
% -spec map_copy_range(#{integer() => V}, integer(), integer(), #{integer() => V}) -> #{integer() => V}.
map_copy_range(Src, From, To, Acc) ->
    case (From > To) of
        true -> Acc;
        false -> case ((From < 0) orelse (To < 0) orelse (al_wrap((To - From)) > al_len(Src))) of
            true -> al_map_fold(fun(A, K, Val) -> case ((K >= From) andalso (K =< To)) of
        true -> al_put(A, K, Val);
        false -> A
    end end, Acc, Src);
            false -> Acc1 = case maps:is_key(From, Src) of
                true -> al_put(Acc, From, maps:get(From, Src, nil));
                false -> Acc
            end,
            case (From =:= To) of
                true -> Acc1;
                false -> map_copy_range(Src, al_wrap((From + 1)), To, Acc1)
            end
        end
    end.

%% Remove every entry with key in [from, to]; falls back to map-fold when the span exceeds map size.
% -spec map_drop_range(#{integer() => V}, integer(), integer()) -> #{integer() => V}.
map_drop_range(M, From, To) ->
    case (From > To) of
        true -> M;
        false -> case ((From < 0) orelse (To < 0) orelse (al_wrap((To - From)) > al_len(M))) of
            true -> al_map_fold(fun(A, K, Val) -> case ((K >= From) andalso (K =< To)) of
        true -> A;
        false -> al_put(A, K, Val)
    end end, #{}, M);
            false -> M1 = case maps:is_key(From, M) of
                true -> maps:remove(From, M);
                false -> M
            end,
            case (From =:= To) of
                true -> M1;
                false -> map_drop_range(M1, al_wrap((From + 1)), To)
            end
        end
    end.

%% Spawn the per-cluster durable storage actor rooted at data-dir.
% !caps: (!fs !actors !try)
% -spec raft_store_actor_start(string()) -> pid().
raft_store_actor_start(DataDir) ->
    ensure_dir(DataDir),
    spawn(fun() -> store_dispatch_loop(DataDir, #{}) end).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

