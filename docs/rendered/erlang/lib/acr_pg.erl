% [Alien pure view (erlang) | 94 fns, 7 structs | 16 effectful]
% effects: spawn=1
-module(acr_pg).
-export([pg_protocol_v3/0, pg_max_msg_len/0, pg_max_cols/0, pg_max_rows/0, pg_max_result_bytes/0, pg_max_startup_msgs/0, pg_max_query_msgs/0, pg_max_startup_len/0, pg_max_err_fields/0, pg_max_timeout_ms/0, pg_md5_hex/1, pg_md5_password/3, pg_encode_startup/3, pg_encode_password/1, pg_encode_query/1, pg_encode_terminate/0, pg_encode_copy_fail/1, pg_encode_auth_ok/0, pg_encode_auth_cleartext/0, pg_encode_auth_md5/1, pg_encode_param_status/2, pg_encode_backend_key/2, pg_encode_ready/1, pg_encode_row_desc/1, pg_encode_data_row/1, pg_encode_cmd_complete/1, pg_encode_error/1, pg_decode_msg_at/2, pg_decode_msg/1, pg_error_message/1, pg_connect/6, pg_query/2, pg_close/1]).

%% Metadata describing one column from a PostgreSQL RowDescription message.
-record(pgcoldesc, {name, table_oid, attr_num, type_oid, type_size, type_mod, fmt_code}).

%% Result of a PostgreSQL simple query containing columns, rows (nil = SQL NULL), and command tag.
-record(pgqueryresult, {cols, rows, command_tag}).

%% Live PostgreSQL connection handle wrapping its typed actor, startup session metadata, and the
%% per-request timeout bounding each query end to end.
-record(pgconn, {actor, backend_pid, backend_secret, params, timeout_ms}).

%% Internal startup state accumulated between authentication and ReadyForQuery.
-record(pgstartupstate, {pid, secret, params, buf}).

%% Decoded PostgreSQL v3.0 backend wire message.
%% -type pgmsg() :: {pgauthok} | {pgauthcleartext} | {pgauthmd5, string()} | {pgauthunsupported, integer()} | {pgparamstatus, string(), string()} | {pgbackendkey, integer(), integer()} | {pgreadyforquery, integer()} | {pgrowdesc, list(pgcoldesc())} | {pgdatarow, list(string() | nil)} | {pgcmdcomplete, string()} | {pgemptyquery} | {pgerrorresp, list({integer(), string()})} | {pgnoticeresp, list({integer(), string()})} | {pgunknown, integer(), string()}.

%% Typed request protocol sent to a PostgreSQL connection actor.
%% -type pgconnmsg() :: {pgreqquery, pid(), integer(), string()} | {pgreqclose, pid(), integer()}.

%% Typed response protocol returned by a PostgreSQL connection actor.
%% -type pgconnreply() :: {pgqueryreply, integer(), result(pgqueryresult(), string())} | {pgclosereply, integer(), boolean()}.

% module acr_pg

%% PostgreSQL v3.0 protocol version number (3 << 16 = 196608).
% -spec pg_protocol_v3() -> integer().
pg_protocol_v3() ->
    196608.

%% Maximum wire message length accepted (16 MiB, including the 4-byte length field).
% -spec pg_max_msg_len() -> integer().
pg_max_msg_len() ->
    16777216.

%% Maximum number of columns accepted in RowDescription or DataRow.
% -spec pg_max_cols() -> integer().
pg_max_cols() ->
    4096.

%% Maximum number of rows buffered in a single simple-query result.
% -spec pg_max_rows() -> integer().
pg_max_rows() ->
    100000.

%% Maximum DataRow payload bytes buffered in a single simple-query result (64 MiB).
% -spec pg_max_result_bytes() -> integer().
pg_max_result_bytes() ->
    67108864.

%% Maximum backend messages accepted during startup before ReadyForQuery.
% -spec pg_max_startup_msgs() -> integer().
pg_max_startup_msgs() ->
    4096.

%% Maximum non-DataRow backend messages accepted while one simple query awaits ReadyForQuery.
% -spec pg_max_query_msgs() -> integer().
pg_max_query_msgs() ->
    65536.

%% Maximum StartupMessage length (the PostgreSQL server's own MAX_STARTUP_PACKET_LENGTH).
% -spec pg_max_startup_len() -> integer().
pg_max_startup_len() ->
    10000.

%% Maximum field pairs accepted in a single ErrorResponse or NoticeResponse message.
% -spec pg_max_err_fields() -> integer().
pg_max_err_fields() ->
    256.

%% Largest accepted per-request timeout-ms for PostgreSQL connections (1 hour); timeouts must be >= 1.
% -spec pg_max_timeout_ms() -> integer().
pg_max_timeout_ms() ->
    3600000.

make_pgcoldesc(Name, TableOid, AttrNum, TypeOid, TypeSize, TypeMod, FmtCode) -> #pgcoldesc{name = Name, table_oid = TableOid, attr_num = AttrNum, type_oid = TypeOid, type_size = TypeSize, type_mod = TypeMod, fmt_code = FmtCode}.
pgcoldesc_p(X) -> is_record(X, pgcoldesc).
pgcoldesc_name(#pgcoldesc{name = Val}) -> Val.
pgcoldesc_with_name(Rec, Val) -> Rec#pgcoldesc{name = Val}.
pgcoldesc_table_oid(#pgcoldesc{table_oid = Val}) -> Val.
pgcoldesc_with_table_oid(Rec, Val) -> Rec#pgcoldesc{table_oid = Val}.
pgcoldesc_attr_num(#pgcoldesc{attr_num = Val}) -> Val.
pgcoldesc_with_attr_num(Rec, Val) -> Rec#pgcoldesc{attr_num = Val}.
pgcoldesc_type_oid(#pgcoldesc{type_oid = Val}) -> Val.
pgcoldesc_with_type_oid(Rec, Val) -> Rec#pgcoldesc{type_oid = Val}.
pgcoldesc_type_size(#pgcoldesc{type_size = Val}) -> Val.
pgcoldesc_with_type_size(Rec, Val) -> Rec#pgcoldesc{type_size = Val}.
pgcoldesc_type_mod(#pgcoldesc{type_mod = Val}) -> Val.
pgcoldesc_with_type_mod(Rec, Val) -> Rec#pgcoldesc{type_mod = Val}.
pgcoldesc_fmt_code(#pgcoldesc{fmt_code = Val}) -> Val.
pgcoldesc_with_fmt_code(Rec, Val) -> Rec#pgcoldesc{fmt_code = Val}.

make_pgqueryresult(Cols, Rows, CommandTag) -> #pgqueryresult{cols = Cols, rows = Rows, command_tag = CommandTag}.
pgqueryresult_p(X) -> is_record(X, pgqueryresult).
pgqueryresult_cols(#pgqueryresult{cols = Val}) -> Val.
pgqueryresult_with_cols(Rec, Val) -> Rec#pgqueryresult{cols = Val}.
pgqueryresult_rows(#pgqueryresult{rows = Val}) -> Val.
pgqueryresult_with_rows(Rec, Val) -> Rec#pgqueryresult{rows = Val}.
pgqueryresult_command_tag(#pgqueryresult{command_tag = Val}) -> Val.
pgqueryresult_with_command_tag(Rec, Val) -> Rec#pgqueryresult{command_tag = Val}.

make_pgconn(Actor, BackendPid, BackendSecret, Params, TimeoutMs) -> #pgconn{actor = Actor, backend_pid = BackendPid, backend_secret = BackendSecret, params = Params, timeout_ms = TimeoutMs}.
pgconn_p(X) -> is_record(X, pgconn).
pgconn_actor(#pgconn{actor = Val}) -> Val.
pgconn_with_actor(Rec, Val) -> Rec#pgconn{actor = Val}.
pgconn_backend_pid(#pgconn{backend_pid = Val}) -> Val.
pgconn_with_backend_pid(Rec, Val) -> Rec#pgconn{backend_pid = Val}.
pgconn_backend_secret(#pgconn{backend_secret = Val}) -> Val.
pgconn_with_backend_secret(Rec, Val) -> Rec#pgconn{backend_secret = Val}.
pgconn_params(#pgconn{params = Val}) -> Val.
pgconn_with_params(Rec, Val) -> Rec#pgconn{params = Val}.
pgconn_timeout_ms(#pgconn{timeout_ms = Val}) -> Val.
pgconn_with_timeout_ms(Rec, Val) -> Rec#pgconn{timeout_ms = Val}.

make_pgstartupstate(Pid, Secret, Params, Buf) -> #pgstartupstate{pid = Pid, secret = Secret, params = Params, buf = Buf}.
pgstartupstate_p(X) -> is_record(X, pgstartupstate).
pgstartupstate_pid(#pgstartupstate{pid = Val}) -> Val.
pgstartupstate_with_pid(Rec, Val) -> Rec#pgstartupstate{pid = Val}.
pgstartupstate_secret(#pgstartupstate{secret = Val}) -> Val.
pgstartupstate_with_secret(Rec, Val) -> Rec#pgstartupstate{secret = Val}.
pgstartupstate_params(#pgstartupstate{params = Val}) -> Val.
pgstartupstate_with_params(Rec, Val) -> Rec#pgstartupstate{params = Val}.
pgstartupstate_buf(#pgstartupstate{buf = Val}) -> Val.
pgstartupstate_with_buf(Rec, Val) -> Rec#pgstartupstate{buf = Val}.

%% Mask an integer to unsigned 32-bit range (0 .. 4294967295).
% local
% -spec u32(integer()) -> integer().
u32(X) ->
    (X band 4294967295).

%% Wrapping unsigned 32-bit addition.
% local
% -spec u32_plus_(integer(), integer()) -> integer().
u32_plus_(A, B) ->
    u32(al_wrap((A + B))).

%% Unsigned 32-bit left rotation by n bits (1 <= n <= 31).
% local
% -spec u32_rotl(integer(), integer()) -> integer().
u32_rotl(V, N) ->
    u32((al_wrap((V bsl (N band 63))) bor (u32(V) bsr (al_wrap((32 - N)) band 63)))).

%% Encode an integer as 2 big-endian bytes via a single bytes-u32 slice.
% local
% -spec encode_i16_be(integer()) -> string().
encode_i16_be(V) ->
    al_sub(bytes_u32((((V bsr 8) band 255) bor al_wrap(((V band 255) bsl 8)))), 0, 2).

%% Encode an integer as 4 big-endian bytes in one allocation via bytes-u32.
% local
% -spec encode_i32_be(integer()) -> string().
encode_i32_be(V) ->
    bytes_u32((((V bsr 24) band 255) bor (al_wrap((((V bsr 16) band 255) bsl 8)) bor (al_wrap((((V bsr 8) band 255) bsl 16)) bor al_wrap(((V band 255) bsl 24)))))).

%% Encode the 5-byte PostgreSQL message header (tag byte + 4-byte BE length) via bytes-u64.
% local
% -spec encode_msg_hdr(integer(), integer()) -> string().
encode_msg_hdr(Tag, Mlen) ->
    al_sub(bytes_u64(((Tag band 255) bor (al_wrap((((Mlen bsr 24) band 255) bsl 8)) bor (al_wrap((((Mlen bsr 16) band 255) bsl 16)) bor (al_wrap((((Mlen bsr 8) band 255) bsl 24)) bor al_wrap(((Mlen band 255) bsl 32))))))), 0, 5).

%% Decode an unsigned 16-bit big-endian integer at pos.
% local
% -spec decode_u16_be(string(), integer()) -> integer().
decode_u16_be(S, Pos) ->
    (al_wrap((al_at(S, Pos) bsl 8)) bor al_at(S, al_wrap((Pos + 1)))).

%% Decode a signed 16-bit big-endian integer at pos.
% local
% -spec decode_i16_be(string(), integer()) -> integer().
decode_i16_be(S, Pos) ->
    U = decode_u16_be(S, Pos),
    case (U >= 32768) of
        true -> al_wrap((U - 65536));
        false -> U
    end.

%% Decode an unsigned 32-bit big-endian integer at pos.
% local
% -spec decode_u32_be(string(), integer()) -> integer().
decode_u32_be(S, Pos) ->
    (al_wrap((al_at(S, Pos) bsl 24)) bor (al_wrap((al_at(S, al_wrap((Pos + 1))) bsl 16)) bor (al_wrap((al_at(S, al_wrap((Pos + 2))) bsl 8)) bor al_at(S, al_wrap((Pos + 3)))))).

%% Decode a signed 32-bit big-endian integer at pos.
% local
% -spec decode_i32_be(string(), integer()) -> integer().
decode_i32_be(S, Pos) ->
    U = decode_u32_be(S, Pos),
    case (U >= 2147483648) of
        true -> al_wrap((U - 4294967296));
        false -> U
    end.

%% Decode an unsigned 32-bit little-endian integer at pos.
% local
% -spec decode_u32_le(string(), integer()) -> integer().
decode_u32_le(S, Pos) ->
    (al_at(S, Pos) bor (al_wrap((al_at(S, al_wrap((Pos + 1))) bsl 8)) bor (al_wrap((al_at(S, al_wrap((Pos + 2))) bsl 16)) bor al_wrap((al_at(S, al_wrap((Pos + 3))) bsl 24))))).

%% Return the 64-entry RFC 1321 MD5 sine constant table.
% local
% -spec md5_k_table() -> list(integer()).
md5_k_table() ->
    al_vec([
        3614090360,
        3905402710,
        606105819,
        3250441966,
        4118548399,
        1200080426,
        2821735955,
        4249261313,
        1770035416,
        2336552879,
        4294925233,
        2304563134,
        1804603682,
        4254626195,
        2792965006,
        1236535329,
        4129170786,
        3225465664,
        643717713,
        3921069994,
        3593408605,
        38016083,
        3634488961,
        3889429448,
        568446438,
        3275163606,
        4107603335,
        1163531501,
        2850285829,
        4243563512,
        1735328473,
        2368359562,
        4294588738,
        2272392833,
        1839030562,
        4259657740,
        2763975236,
        1272893353,
        4139469664,
        3200236656,
        681279174,
        3936430074,
        3572445317,
        76029189,
        3654602809,
        3873151461,
        530742520,
        3299628645,
        4096336452,
        1126891415,
        2878612391,
        4237533241,
        1700485571,
        2399980690,
        4293915773,
        2240044497,
        1873313359,
        4264355552,
        2734768916,
        1309151649,
        4149444226,
        3174756917,
        718787259,
        3951481745
    ]).

%% Return the 64-entry RFC 1321 MD5 per-round rotation shift counts.
% local
% -spec md5_s_table() -> list(integer()).
md5_s_table() ->
    al_vec([
        7,
        12,
        17,
        22,
        7,
        12,
        17,
        22,
        7,
        12,
        17,
        22,
        7,
        12,
        17,
        22,
        5,
        9,
        14,
        20,
        5,
        9,
        14,
        20,
        5,
        9,
        14,
        20,
        5,
        9,
        14,
        20,
        4,
        11,
        16,
        23,
        4,
        11,
        16,
        23,
        4,
        11,
        16,
        23,
        4,
        11,
        16,
        23,
        6,
        10,
        15,
        21,
        6,
        10,
        15,
        21,
        6,
        10,
        15,
        21,
        6,
        10,
        15,
        21
    ]).

%% Produce a string of count zero bytes.
% local
% -spec zero_bytes(integer(), list(string())) -> string().
zero_bytes(Count, Acc) ->
    case (Count =< 0) of
        true -> bytes_concat(Acc);
        false -> zero_bytes(al_wrap((Count - 1)), al_cons(bytes_byte(0), Acc))
    end.

%% Pad input bytes per RFC 1321 (0x80 + zeros to 56 mod 64 + 64-bit LE bit length).
% local
% -spec md5_pad(string()) -> string().
md5_pad(Msg) ->
    N = al_len(Msg),
    Rem = al_mod(al_wrap((N + 1)), 64),
    PadZeros = case (Rem =< 56) of
        true -> al_wrap((56 - Rem));
        false -> al_wrap((120 - Rem))
    end,
    BitLo = u32(al_wrap((N bsl 3))),
    BitHi = u32((N bsr 29)),
    bytes_concat([Msg, bytes_byte(128), zero_bytes(PadZeros, nil), bytes_u32(BitLo), bytes_u32(BitHi)]).

%% Execute the 64 MD5 compression rounds on one 64-byte block at block-off.
% local
% -spec md5_rounds(string(), integer(), list(integer()), list(integer()), integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer(), integer()}.
md5_rounds(Blk, Off, Ktab, Stab, I, A, B, C, D) ->
    case (I =:= 64) of
        true -> al_vec([A, B, C, D]);
        false ->
            F = case (I < 16) of
                true -> u32(((B band C) bor ((B bxor 4294967295) band D)));
                false -> case (I < 32) of
                    true -> u32(((D band B) bor ((D bxor 4294967295) band C)));
                    false -> case (I < 48) of
                        true -> u32((B bxor (C bxor D)));
                        false -> u32((C bxor (B bor (D bxor 4294967295))))
                    end
                end
            end,
            G = case (I < 16) of
                true -> I;
                false -> case (I < 32) of
                    true -> al_mod(al_wrap((al_wrap((5 * I)) + 1)), 16);
                    false -> case (I < 48) of
                        true -> al_mod(al_wrap((al_wrap((3 * I)) + 5)), 16);
                        false -> al_mod(al_wrap((7 * I)), 16)
                    end
                end
            end,
            Mg = decode_u32_le(Blk, al_wrap((Off + al_wrap((G * 4))))),
            Ki = al_at(Ktab, I),
            Si = al_at(Stab, I),
            Tmp = u32_plus_(A, u32_plus_(F, u32_plus_(Ki, Mg))),
            Nb = u32_plus_(B, u32_rotl(Tmp, Si)),
            md5_rounds(Blk, Off, Ktab, Stab, al_wrap((I + 1)), D, Nb, B, C)
    end.

%% Process all 64-byte blocks of the padded message sequentially.
% local
% -spec md5_blocks(string(), integer(), integer(), list(integer()), list(integer()), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer(), integer()}.
md5_blocks(Padded, N, Off, Ktab, Stab, A, B, C, D) ->
    case (Off >= N) of
        true -> al_vec([A, B, C, D]);
        false ->
            R = md5_rounds(Padded, Off, Ktab, Stab, 0, A, B, C, D),
            Na = u32_plus_(A, al_at(R, 0)),
            Nb = u32_plus_(B, al_at(R, 1)),
            Nc = u32_plus_(C, al_at(R, 2)),
            Nd = u32_plus_(D, al_at(R, 3)),
            md5_blocks(Padded, N, al_wrap((Off + 64)), Ktab, Stab, Na, Nb, Nc, Nd)
    end.

%% Convert a 4-bit nibble (0..15) to its lowercase ASCII hex character.
% local
% -spec hex_nibble(integer()) -> string().
hex_nibble(V) ->
    bytes_byte(
        case (V < 10) of
            true -> al_wrap((48 + V));
            false -> al_wrap((87 + V))
        end
    ).

%% Convert a byte string to lowercase hexadecimal.
% local
% -spec bytes_to_hex_loop(string(), integer(), integer(), list(string())) -> string().
bytes_to_hex_loop(S, N, I, Acc) ->
    case (I =:= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_at(S, I),
            bytes_to_hex_loop(
                S,
                N,
                al_wrap((I + 1)),
                [hex_nibble((B band 15)) | al_cons(hex_nibble((B bsr 4)), Acc)]
            )
    end.

%% Compute the lowercase 32-character RFC 1321 MD5 hex digest of msg.
% -spec pg_md5_hex(string()) -> string().
pg_md5_hex(Msg) ->
    Padded = md5_pad(Msg),
    St = md5_blocks(
        Padded,
        al_len(Padded),
        0,
        md5_k_table(),
        md5_s_table(),
        1732584193,
        4023233417,
        2562383102,
        271733878
    ),
    Raw = bytes_concat([bytes_u32(al_at(St, 0)), bytes_u32(al_at(St, 1)), bytes_u32(al_at(St, 2)), bytes_u32(al_at(St, 3))]),
    bytes_to_hex_loop(Raw, 16, 0, nil).

%% Compute the PostgreSQL MD5 authentication password string: "md5" + md5(md5(pw + user) + salt).
% -spec pg_md5_password(string(), string(), string()) -> string().
pg_md5_password(User, Password, Salt) ->
    Inner = pg_md5_hex((Password ++ User)),
    ("md5" ++ pg_md5_hex((Inner ++ Salt))).

%% Return t iff s contains a NUL byte (which would truncate or inject C-string wire fields).
% local
% -spec has_nul(string()) -> boolean().
has_nul(S) ->
    (bytes_find_byte(S, 0, 0) >= 0).

%% Return t iff v fits a signed 16-bit wire field.
% local
% -spec i16_p(integer()) -> boolean().
i16_p(V) ->
    ((V >= -32768) andalso (V =< 32767)).

%% Return t iff v fits a signed 32-bit wire field.
% local
% -spec i32_p(integer()) -> boolean().
i32_p(V) ->
    ((V >= -2147483648) andalso (V =< 2147483647)).

%% Return t iff v fits an unsigned 32-bit wire field (PostgreSQL OIDs).
% local
% -spec u32_p(integer()) -> boolean().
u32_p(V) ->
    ((V >= 0) andalso (V =< 4294967295)).

%% Validate extra startup parameters: reject empty keys, NUL bytes, and keys overriding user/database.
% local
% -spec extra_startup_params_ok_p(list({string(), string()}), boolean()) -> boolean().
extra_startup_params_ok_p(Ps, HasDb) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            K = al_car(al_car(Ps)),
            V = al_cdr(al_car(Ps)),
            case ((al_len(K) =:= 0) orelse al_truthy(has_nul(K)) orelse al_truthy(has_nul(V))) of
                true -> nil;
                false -> case (K =:= "user") of
                    true -> nil;
                    false -> case (al_truthy(HasDb) andalso (K =:= "database")) of
                        true -> nil;
                        false -> extra_startup_params_ok_p(al_cdr(Ps), HasDb)
                    end
                end
            end
    end.

%% Compute exact wire size of startup parameters, stopping early once acc exceeds limit.
% local
% -spec startup_params_size(list({string(), string()}), integer(), integer()) -> integer().
startup_params_size(Ps, Acc, Limit) ->
    case (Acc > Limit) of
        true -> Acc;
        false -> case (Ps =:= nil orelse Ps =:= []) of
            true -> Acc;
            false -> Kv = al_car(Ps),
            Klen = al_len(al_car(Kv)),
            Vlen = al_len(al_cdr(Kv)),
            case ((Klen > Limit) orelse (Vlen > Limit)) of
                true -> al_wrap((Limit + 1));
                false -> startup_params_size(al_cdr(Ps), al_wrap((al_wrap((al_wrap((Acc + Klen)) + Vlen)) + 2)), Limit)
            end
        end
    end.

%% Encode a list of (key . val) startup parameter pairs as NUL-terminated C-strings.
% local
% -spec encode_startup_params(list({string(), string()}), list(string())) -> string().
encode_startup_params(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Kv = al_car(Ps),
            encode_startup_params(
                al_cdr(Ps),
                [bytes_byte(0) | [al_cdr(Kv) | [bytes_byte(0) | al_cons(al_car(Kv), Acc)]]]
            )
    end.

%% Encode a PostgreSQL v3.0 StartupMessage frame (int32 len + int32 version + params + NUL), failing
%% closed on an empty user, NUL bytes, empty/override parameter keys, or frames above PG-MAX-STARTUP-LEN.
% -spec pg_encode_startup(string(), string(), list({string(), string()})) -> result(string(), string()).
pg_encode_startup(User, Database, Params) ->
    HasDb = (al_len(Database) > 0),
    case (al_len(User) =:= 0) of
        true -> err("protocol: empty Postgres user");
        false -> case (al_truthy(has_nul(User)) orelse al_truthy(has_nul(Database))) of
            true -> err("protocol: NUL byte in Postgres user or database");
            false -> case (not al_truthy(extra_startup_params_ok_p(Params, HasDb))) of
                true -> err("protocol: invalid, NUL, or reserved key in Postgres startup parameters");
                false -> Base = al_cons(al_cons("user", User), case al_truthy(HasDb) of
    true -> al_cons(al_cons("database", Database), Params);
    false -> Params
end),
                Total = startup_params_size(Base, 9, 10000),
                case (Total > 10000) of
                    true -> err("limit: Postgres StartupMessage exceeds 10000 bytes");
                    false ->
                        Pbytes = (encode_startup_params(Base, nil) ++ bytes_byte(0)),
                        ok(bytes_concat([encode_i32_be(Total), encode_i32_be(196608), Pbytes]))
                end
            end
        end
    end.

%% Encode a typed PostgreSQL message: tag(1) + int32(4 + len(body)) + body, failing closed when the
%% frame would exceed PG-MAX-MSG-LEN (so the 32-bit length can never wrap).
% local
% -spec encode_tagged_msg(integer(), string()) -> result(string(), string()).
encode_tagged_msg(Tag, Body) ->
    Blen = al_len(Body),
    case (Blen > 16777212) of
        true -> err("limit: Postgres message body exceeds 16 MiB");
        false -> ok((encode_msg_hdr(Tag, al_wrap((4 + Blen))) ++ Body))
    end.

%% Encode a tagged message whose body is one NUL-terminated C-string in a single copy, rejecting embedded NULs.
% local
% -spec encode_cstr_msg(integer(), string(), string()) -> result(string(), string()).
encode_cstr_msg(Tag, S, What) ->
    Slen = al_len(S),
    case al_truthy(has_nul(S)) of
        true -> err(("protocol: NUL byte in Postgres " ++ What));
        false -> case (Slen > 16777211) of
            true -> err("limit: Postgres message body exceeds 16 MiB");
            false -> ok((encode_msg_hdr(Tag, al_wrap((5 + Slen))) ++ S ++ bytes_byte(0)))
        end
    end.

%% Encode a PostgreSQL PasswordMessage ('p') with NUL-terminated secret.
% -spec pg_encode_password(string()) -> result(string(), string()).
pg_encode_password(Secret) ->
    encode_cstr_msg(112, Secret, "password").

%% Encode a PostgreSQL simple Query ('Q') message with NUL-terminated SQL string.
% -spec pg_encode_query(string()) -> result(string(), string()).
pg_encode_query(Sql) ->
    encode_cstr_msg(81, Sql, "simple-query SQL").

%% Encode a PostgreSQL Terminate ('X') message.
% -spec pg_encode_terminate() -> string().
pg_encode_terminate() ->
    encode_msg_hdr(88, 4).

%% Encode a frontend CopyFail ('f') message refusing a server CopyIn/CopyBoth request.
% -spec pg_encode_copy_fail(string()) -> result(string(), string()).
pg_encode_copy_fail(Reason) ->
    encode_cstr_msg(102, Reason, "CopyFail reason").

%% Encode a backend AuthenticationOk ('R', code=0) message.
% -spec pg_encode_auth_ok() -> string().
pg_encode_auth_ok() ->
    (encode_msg_hdr(82, 8) ++ bytes_u32(0)).

%% Encode a backend AuthenticationCleartextPassword ('R', code=3) message.
% -spec pg_encode_auth_cleartext() -> string().
pg_encode_auth_cleartext() ->
    (encode_msg_hdr(82, 8) ++ encode_i32_be(3)).

%% Encode a backend AuthenticationMD5Password ('R', code=5) message; salt must be exactly 4 bytes.
% -spec pg_encode_auth_md5(string()) -> result(string(), string()).
pg_encode_auth_md5(Salt) ->
    case (not (al_len(Salt) =:= 4)) of
        true -> err("protocol: AuthenticationMD5Password salt must be 4 bytes");
        false -> ok((encode_msg_hdr(82, 12) ++ encode_i32_be(5) ++ Salt))
    end.

%% Encode a backend ParameterStatus ('S') message, rejecting NULs in name or value.
% -spec pg_encode_param_status(string(), string()) -> result(string(), string()).
pg_encode_param_status(Name, Val) ->
    Blen = al_wrap((al_wrap((al_len(Name) + al_len(Val))) + 2)),
    case (al_truthy(has_nul(Name)) orelse al_truthy(has_nul(Val))) of
        true -> err("protocol: NUL byte in Postgres ParameterStatus");
        false -> case (Blen > 16777212) of
            true -> err("limit: Postgres message body exceeds 16 MiB");
            false -> ok((encode_msg_hdr(83, al_wrap((4 + Blen))) ++ Name ++ bytes_byte(0) ++ Val ++ bytes_byte(0)))
        end
    end.

%% Encode a backend BackendKeyData ('K') message; pid and secret must fit signed 32 bits.
% -spec pg_encode_backend_key(integer(), integer()) -> result(string(), string()).
pg_encode_backend_key(Pid, Secret) ->
    case (al_truthy(i32_p(Pid)) andalso al_truthy(i32_p(Secret))) of
        true -> ok((encode_msg_hdr(75, 12) ++ encode_i32_be(Pid) ++ encode_i32_be(Secret)));
        false -> err("protocol: BackendKeyData pid/secret outside signed 32-bit range")
    end.

%% Encode a backend ReadyForQuery ('Z') message; status must be 73 ('I'), 84 ('T'), or 69 ('E').
% -spec pg_encode_ready(integer()) -> result(string(), string()).
pg_encode_ready(Status) ->
    case ((Status =:= 73) orelse (Status =:= 84) orelse (Status =:= 69)) of
        true -> ok(al_sub(bytes_u64((90 bor (al_wrap((5 bsl 32)) bor al_wrap((Status bsl 40))))), 0, 6));
        false -> err("protocol: ReadyForQuery status must be I, T, or E")
    end.

%% Validate all column descriptors and compute total RowDescription body bytes (-1 on invalid column, -2 on > 4096 cols).
% local
% -spec col_descs_measure(list(pgcoldesc()), integer(), integer()) -> {integer(), integer()}.
col_descs_measure(Cols, Cnt, Blen) ->
    case (Cnt > 4096) of
        true -> al_cons(-2, 0);
        false -> case (Cols =:= nil orelse Cols =:= []) of
            true -> al_cons(Cnt, Blen);
            false -> C = al_car(Cols),
            case ((not al_truthy(has_nul(pgcoldesc_name(C)))) andalso
                al_truthy(u32_p(pgcoldesc_table_oid(C))) andalso
                al_truthy(i16_p(pgcoldesc_attr_num(C))) andalso
                al_truthy(u32_p(pgcoldesc_type_oid(C))) andalso
                al_truthy(i16_p(pgcoldesc_type_size(C))) andalso
                al_truthy(i32_p(pgcoldesc_type_mod(C))) andalso
                al_truthy(i16_p(pgcoldesc_fmt_code(C)))) of
                true ->
                    Nlen = al_len(pgcoldesc_name(C)),
                    col_descs_measure(
                        al_cdr(Cols),
                        al_wrap((Cnt + 1)),
                        case ((Blen > 16777212) orelse (Nlen > 16777212)) of
                            true -> 16777213;
                            false -> al_wrap((Blen + al_wrap((Nlen + 19))))
                        end
                    );
                false -> al_cons(-1, 0)
            end
        end
    end.

%% Push all PgColDesc wire chunks onto reversed list acc for a single-pass bytes-concat.
% local
% -spec push_col_descs(list(pgcoldesc()), list(string())) -> list(string()).
push_col_descs(Cols, Acc) ->
    case (Cols =:= nil orelse Cols =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cols),
            Toid = pgcoldesc_table_oid(C),
            Anum = pgcoldesc_attr_num(C),
            Tyoid = pgcoldesc_type_oid(C),
            Tsize = pgcoldesc_type_size(C),
            Tmod = pgcoldesc_type_mod(C),
            Fcode = pgcoldesc_fmt_code(C),
            NulB = bytes_byte(0),
            push_col_descs(
                al_cdr(Cols),
                [encode_i16_be(Fcode) | [encode_i32_be(Tmod) | [encode_i16_be(Tsize) | [encode_i32_be(Tyoid) | [encode_i16_be(Anum) | [encode_i32_be(Toid) | [NulB | al_cons(pgcoldesc_name(C), Acc)]]]]]]]
            )
    end.

%% Encode a backend RowDescription ('T') message with at most PG-MAX-COLS validated columns in one copy.
% -spec pg_encode_row_desc(list(pgcoldesc())) -> result(string(), string()).
pg_encode_row_desc(Cols) ->
    M = col_descs_measure(Cols, 0, 2),
    Cnt = al_car(M),
    Blen = al_cdr(M),
    case (Cnt =:= -2) of
        true -> err("limit: RowDescription exceeds 4096 columns");
        false -> case (Cnt =:= -1) of
            true -> err("protocol: invalid RowDescription column descriptor");
            false -> case (Blen > 16777212) of
                true -> err("limit: Postgres message body exceeds 16 MiB");
                false -> ok(bytes_concat(lists:reverse(push_col_descs(Cols, [encode_i16_be(Cnt) | [encode_msg_hdr(84, al_wrap((4 + Blen)))]]))))
            end
        end
    end.

%% Count DataRow fields and compute total body byte length in one pass.
% local
% -spec data_row_measure(list(string() | nil), integer(), integer()) -> {integer(), integer()}.
data_row_measure(Fields, Cnt, Blen) ->
    case (Cnt > 4096) of
        true -> al_cons(-2, 0);
        false -> case (Fields =:= nil orelse Fields =:= []) of
            true -> al_cons(Cnt, Blen);
            false -> F = al_car(Fields),
            Flen = case (F =:= nil orelse F =:= []) of
                true -> 0;
                false -> al_len(F)
            end,
            data_row_measure(
                al_cdr(Fields),
                al_wrap((Cnt + 1)),
                case ((Blen > 16777212) orelse (Flen > 16777212)) of
                    true -> 16777213;
                    false -> al_wrap((Blen + al_wrap((4 + Flen))))
                end
            )
        end
    end.

%% Push all DataRow field chunks onto reversed list acc for a single-pass bytes-concat.
% local
% -spec push_row_fields(list(string() | nil), list(string())) -> list(string()).
push_row_fields(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fields),
            case (F =:= nil orelse F =:= []) of
                true -> push_row_fields(al_cdr(Fields), al_cons(bytes_u32(4294967295), Acc));
                false -> push_row_fields(al_cdr(Fields), [F | al_cons(encode_i32_be(al_len(F)), Acc)])
            end
    end.

%% Encode a backend DataRow ('D') message with at most PG-MAX-COLS fields in a single copy.
% -spec pg_encode_data_row(list(string() | nil)) -> result(string(), string()).
pg_encode_data_row(Fields) ->
    M = data_row_measure(Fields, 0, 2),
    Cnt = al_car(M),
    Blen = al_cdr(M),
    case (Cnt =:= -2) of
        true -> err("limit: DataRow exceeds 4096 fields");
        false -> case (Blen > 16777212) of
            true -> err("limit: Postgres message body exceeds 16 MiB");
            false -> ok(bytes_concat(lists:reverse(push_row_fields(Fields, [encode_i16_be(Cnt) | [encode_msg_hdr(68, al_wrap((4 + Blen)))]]))))
        end
    end.

%% Encode a backend CommandComplete ('C') message.
% -spec pg_encode_cmd_complete(string()) -> result(string(), string()).
pg_encode_cmd_complete(Tag) ->
    encode_cstr_msg(67, Tag, "CommandComplete tag").

%% Return t iff every error field has a non-zero code byte and a NUL-free value.
% local
% -spec err_fields_ok_p(list({integer(), string()})) -> boolean().
err_fields_ok_p(Fields) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false -> case ((al_car(al_car(Fields)) < 1) orelse
            (al_car(al_car(Fields)) > 255) orelse
            al_truthy(has_nul(al_cdr(al_car(Fields))))) of
            true -> nil;
            false -> err_fields_ok_p(al_cdr(Fields))
        end
    end.

%% Compute exact ErrorResponse body byte length, stopping early once acc exceeds limit.
% local
% -spec err_fields_body_size(list({integer(), string()}), integer(), integer()) -> integer().
err_fields_body_size(Fields, Acc, Limit) ->
    case (Acc > Limit) of
        true -> Acc;
        false -> case (Fields =:= nil orelse Fields =:= []) of
            true -> Acc;
            false -> Vlen = al_len(al_cdr(al_car(Fields))),
            case (Vlen > Limit) of
                true -> al_wrap((Limit + 1));
                false -> err_fields_body_size(al_cdr(Fields), al_wrap((al_wrap((Acc + 2)) + Vlen)), Limit)
            end
        end
    end.

%% Encode error/notice field pairs followed by a terminating NUL byte.
% local
% -spec encode_err_fields(list({integer(), string()}), list(string())) -> string().
encode_err_fields(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> bytes_concat(lists:reverse(al_cons(bytes_byte(0), Acc)));
        false ->
            Kv = al_car(Fields),
            encode_err_fields(
                al_cdr(Fields),
                [bytes_byte(0) | [al_cdr(Kv) | al_cons(bytes_byte(al_car(Kv)), Acc)]]
            )
    end.

%% Encode a backend ErrorResponse ('E') message from at most PG-MAX-ERR-FIELDS (code . text) pairs.
% -spec pg_encode_error(list({integer(), string()})) -> result(string(), string()).
pg_encode_error(Fields) ->
    case (al_len(Fields) > 256) of
        true -> err("limit: ErrorResponse exceeds 256 fields");
        false -> case (not al_truthy(err_fields_ok_p(Fields))) of
            true -> err("protocol: invalid ErrorResponse field code or NUL in text");
            false -> case (err_fields_body_size(Fields, 1, 16777212) > 16777212) of
                true -> err("limit: Postgres message body exceeds 16 MiB");
                false -> encode_tagged_msg(69, encode_err_fields(Fields, nil))
            end
        end
    end.

%% Unwrap Result bindings sequentially, short-circuiting immediately on Err.
% @macro
let_ok(Bnds, Body) ->
    Go = fun(Self, Bs) -> case (Bs =:= nil orelse Bs =:= []) of
            true ->
                case al_null(al_cdr(Body)) of
                    true -> al_car(Body);
                    false -> al_cons(progn, Body)
                end;
            false ->
                V = al_car(al_car(Bs)),
                Expr = al_car(al_cdr(al_car(Bs))),
                [match, Expr, [[err, '__e'], [err, '__e']], [[ok, V], Self(Self, al_cdr(Bs))]]
        end end,
    Go(Go, Bnds).

%% Decode a 2-byte-counted Postgres table payload (RowDescription or DataRow) with 0..4096 bounds.
% @macro
decode_pg_counted(Blen, Buf, Bstart, Bend, Label, DecFn, Ctor) ->
    [
        'if',
        ['fx<', Blen, 2],
        [err, ("protocol: truncated " ++ Label ++ " header")],
        [
            'let',
            [[ncols, ['decode-i16-be', Buf, Bstart]]],
            [
                'if',
                ['or', ['fx<', ncols, 0], ['fx>', ncols, 4096]],
                [err, ("limit: " ++ Label ++ " column count out of bounds")],
                ['let-ok', [[items, [DecFn, Buf, ['fx+', Bstart, 2], Bend, ncols, nil]]], [ok, [Ctor, items]]]
            ]
        ]
    ].

%% Emit a synchronous connection-actor RPC: fast-fail if dead, drain stale replies, send req, await matching ref
%% via sliced liveness probing (zero leaked monitors) so a mid-RPC actor exit unblocks within 25 ms.
% @macro
pg_conn_rpc(Conn, ReqCtor, ReqArgs, AwaitFn, DeadVal, TimeoutVal) ->
    [
        'let',
        [[actor, ['pgconn-actor', Conn]]],
        [
            'if',
            ['not', ['__acr_rt_pid_alive', actor]],
            DeadVal,
            [
                progn,
                ['drain-pg-replies'],
                [
                    'let',
                    [[ref, ['fresh-ref']], [wait, ['reply-wait-ms', Conn]]],
                    [send, actor, [ReqCtor | [[self] | al_cons(ref, ReqArgs)]]],
                    [AwaitFn, actor, ref, 25, wait, DeadVal, TimeoutVal]
                ]
            ]
        ]
    ].

%% Read a NUL-terminated C-string starting at pos within [pos, end), returning (Ok (cons str next-pos)).
% local
% -spec read_cstr(string(), integer(), integer()) -> result({string(), integer()}, string()).
read_cstr(Buf, Pos, End) ->
    case (Pos >= End) of
        true -> err("protocol: missing NUL terminator in Postgres string");
        false ->
            Nul = bytes_find_byte(Buf, Pos, 0),
            case ((Nul < 0) orelse (Nul >= End)) of
                true -> err("protocol: unterminated C-string in Postgres message");
                false -> ok(al_cons(al_sub(Buf, Pos, Nul), al_wrap((Nul + 1))))
            end
    end.

%% Decode rem column descriptors from a RowDescription body that must end exactly at end.
% local
% -spec decode_row_desc_cols(string(), integer(), integer(), integer(), list(pgcoldesc())) -> result(list(pgcoldesc()), string()).
decode_row_desc_cols(Buf, Pos, End, Rem, Acc) ->
    case (Rem =:= 0) of
        true -> case (Pos =:= End) of
            true -> ok(lists:reverse(Acc));
            false -> err("protocol: trailing bytes in RowDescription")
        end;
        false -> case (Pos >= End) of
            true -> err("protocol: missing NUL terminator in Postgres string");
            false -> Nul = bytes_find_byte(Buf, Pos, 0),
            case ((Nul < 0) orelse (Nul >= End)) of
                true -> err("protocol: unterminated C-string in Postgres message");
                false ->
                    P = al_wrap((Nul + 1)),
                    case (al_wrap((P + 18)) > End) of
                        true -> err("protocol: truncated RowDescription column metadata");
                        false ->
                            Col = make_pgcoldesc(
                                al_sub(Buf, Pos, Nul),
                                decode_u32_be(Buf, P),
                                decode_i16_be(Buf, al_wrap((P + 4))),
                                decode_u32_be(Buf, al_wrap((P + 6))),
                                decode_i16_be(Buf, al_wrap((P + 10))),
                                decode_i32_be(Buf, al_wrap((P + 12))),
                                decode_i16_be(Buf, al_wrap((P + 16)))
                            ),
                            decode_row_desc_cols(Buf, al_wrap((P + 18)), End, al_wrap((Rem - 1)), al_cons(Col, Acc))
                    end
            end
        end
    end.

%% Decode rem column values from a DataRow body that must end exactly at end.
% local
% -spec decode_data_row_fields(string(), integer(), integer(), integer(), list(string() | nil)) -> result(list(string() | nil), string()).
decode_data_row_fields(Buf, Pos, End, Rem, Acc) ->
    case (Rem =:= 0) of
        true -> case (Pos =:= End) of
            true -> ok(lists:reverse(Acc));
            false -> err("protocol: trailing bytes in DataRow")
        end;
        false -> case (al_wrap((Pos + 4)) > End) of
            true -> err("protocol: truncated DataRow column length");
            false -> Flen = decode_i32_be(Buf, Pos),
            Vstart = al_wrap((Pos + 4)),
            case (Flen =:= -1) of
                true -> decode_data_row_fields(Buf, Vstart, End, al_wrap((Rem - 1)), al_cons(nil, Acc));
                false -> case (Flen < -1) of
                    true -> err("protocol: invalid negative DataRow field length");
                    false -> case (Flen > al_wrap((End - Vstart))) of
                        true -> err("protocol: DataRow field length exceeds message body");
                        false -> decode_data_row_fields(
                            Buf,
                            al_wrap((Vstart + Flen)),
                            End,
                            al_wrap((Rem - 1)),
                            al_cons(al_sub(Buf, Vstart, al_wrap((Vstart + Flen))), Acc)
                        )
                    end
                end
            end
        end
    end.

%% Decode at most PG-MAX-ERR-FIELDS (code . text) pairs from an ErrorResponse or NoticeResponse body.
% local
% -spec decode_err_fields(string(), integer(), integer(), integer(), list({integer(), string()})) -> result(list({integer(), string()}), string()).
decode_err_fields(Buf, Pos, End, Count, Acc) ->
    case (Pos >= End) of
        true -> err("protocol: ErrorResponse missing terminating NUL byte");
        false ->
            Code = al_at(Buf, Pos),
            case (Code =:= 0) of
                true -> case (al_wrap((Pos + 1)) =:= End) of
                    true -> ok(lists:reverse(Acc));
                    false -> err("protocol: trailing bytes in ErrorResponse")
                end;
                false -> case (Count >= 256) of
                    true -> err("limit: ErrorResponse exceeds 256 fields");
                    false -> let_ok(
                        (sp(read_cstr(Buf, al_wrap((Pos + 1)), End)))(),
                        [decode_err_fields(
                            Buf,
                            al_cdr(sp),
                            End,
                            al_wrap((Count + 1)),
                            al_cons(al_cons(Code, al_car(sp)), Acc)
                        )]
                    )
                end
            end
    end.

%% Decode a framed backend message body given its tag byte and body bounds [bstart, bend), requiring
%% every known message to consume its body exactly.
% local
% -spec decode_pg_body(integer(), string(), integer(), integer()) -> result(pgmsg(), string()).
decode_pg_body(Tag, Buf, Bstart, Bend) ->
    Blen = al_wrap((Bend - Bstart)),
    case (Tag =:= 82) of
        true -> case (Blen < 4) of
            true -> err("protocol: truncated Authentication message");
            false ->
                Code = decode_i32_be(Buf, Bstart),
                case (Code =:= 0) of
                    true -> case (Blen =:= 4) of
                        true -> ok({pgauthok});
                        false -> err("protocol: AuthenticationOk must be 4 bytes")
                    end;
                    false -> case (Code =:= 3) of
                        true -> case (Blen =:= 4) of
                            true -> ok({pgauthcleartext});
                            false -> err("protocol: AuthenticationCleartextPassword must be 4 bytes")
                        end;
                        false -> case (Code =:= 5) of
                            true -> case (not (Blen =:= 8)) of
                                true -> err("protocol: AuthenticationMD5Password requires 4-byte salt");
                                false -> ok({pgauthmd5, al_sub(Buf, al_wrap((Bstart + 4)), Bend)})
                            end;
                            false -> ok({pgauthunsupported, Code})
                        end
                    end
                end
        end;
        false -> case (Tag =:= 83) of
            true -> let_ok(
                (np(read_cstr(Buf, Bstart, Bend)))(vp(read_cstr(Buf, al_cdr(np), Bend))),
                [case (al_cdr(vp) =:= Bend) of
                    true -> ok({pgparamstatus, al_car(np), al_car(vp)});
                    false -> err("protocol: trailing bytes in ParameterStatus")
                end]
            );
            false -> case (Tag =:= 75) of
                true -> case (not (Blen =:= 8)) of
                    true -> err("protocol: BackendKeyData must be 8 bytes");
                    false -> ok({pgbackendkey, decode_i32_be(Buf, Bstart), decode_i32_be(Buf, al_wrap((Bstart + 4)))})
                end;
                false -> case (Tag =:= 90) of
                    true -> case (not (Blen =:= 1)) of
                        true -> err("protocol: ReadyForQuery must be 1 byte");
                        false ->
                            St = al_at(Buf, Bstart),
                            case ((St =:= 73) orelse (St =:= 84) orelse (St =:= 69)) of
                                true -> ok({pgreadyforquery, St});
                                false -> err("protocol: invalid ReadyForQuery transaction status")
                            end
                    end;
                    false -> case (Tag =:= 84) of
                        true -> decode_pg_counted(Blen, Buf, Bstart, Bend, "RowDescription", fun decode_row_desc_cols/5, pgrowdesc);
                        false -> case (Tag =:= 68) of
                            true -> decode_pg_counted(Blen, Buf, Bstart, Bend, "DataRow", fun decode_data_row_fields/5, pgdatarow);
                            false -> case (Tag =:= 67) of
                                true -> case (Bstart >= Bend) of
                                    true -> err("protocol: missing NUL terminator in Postgres string");
                                    false ->
                                        Nul = bytes_find_byte(Buf, Bstart, 0),
                                        case ((Nul < 0) orelse (Nul >= Bend)) of
                                            true -> err("protocol: unterminated C-string in Postgres message");
                                            false -> case (al_wrap((Nul + 1)) =:= Bend) of
                                                true -> ok({pgcmdcomplete, al_sub(Buf, Bstart, Nul)});
                                                false -> err("protocol: trailing bytes in CommandComplete")
                                            end
                                        end
                                end;
                                false -> case (Tag =:= 73) of
                                    true -> case (Blen =:= 0) of
                                        true -> ok({pgemptyquery});
                                        false -> err("protocol: EmptyQueryResponse must be empty")
                                    end;
                                    false -> case (Tag =:= 69) of
                                        true -> let_ok((fs(decode_err_fields(Buf, Bstart, Bend, 0, nil)))(), [ok({pgerrorresp, fs})]);
                                        false -> case (Tag =:= 78) of
                                            true -> let_ok((fs(decode_err_fields(Buf, Bstart, Bend, 0, nil)))(), [ok({pgnoticeresp, fs})]);
                                            false -> ok({pgunknown, Tag, al_sub(Buf, Bstart, Bend)})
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

%% Decode one PostgreSQL backend wire frame starting at pos, enforcing the 16 MiB message bound.
%% Bounds are written as `pos > n - k` so an extreme pos can never wrap the 61-bit fixnum sum.
% -spec pg_decode_msg_at(string(), integer()) -> result({pgmsg(), integer()}, string()).
pg_decode_msg_at(Buf, Pos) ->
    N = al_len(Buf),
    case (Pos < 0) of
        true -> err("protocol: negative decode offset");
        false -> case (Pos > al_wrap((N - 5))) of
            true -> err("incomplete: awaiting 5-byte Postgres header");
            false -> Tag = al_at(Buf, Pos),
            Mlen = decode_i32_be(Buf, al_wrap((Pos + 1))),
            case (Mlen < 4) of
                true -> err("limit: Postgres message length < 4");
                false -> case (Mlen > 16777216) of
                    true -> err("limit: Postgres message length exceeds 16 MiB");
                    false -> case (Mlen > al_wrap((N - al_wrap((Pos + 1))))) of
                        true -> err("incomplete: awaiting Postgres message payload");
                        false -> Bstart = al_wrap((Pos + 5)),
                        Bend = al_wrap((al_wrap((Pos + 1)) + Mlen)),
                        let_ok((msg(decode_pg_body(Tag, Buf, Bstart, Bend)))(), [ok(al_cons(msg, Bend))])
                    end
                end
            end
        end
    end.

%% Decode a single PostgreSQL backend wire message starting at offset 0.
% -spec pg_decode_msg(string()) -> result(pgmsg(), string()).
pg_decode_msg(Buf) ->
    let_ok((p(pg_decode_msg_at(Buf, 0)))(), [ok(al_car(p))]).

%% Find the first field value matching byte code in an ErrorResponse field list.
% local
% -spec find_err_field(list({integer(), string()}), integer()) -> string() | nil.
find_err_field(Fields, Code) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> nil;
        false ->
            Kv = al_car(Fields),
            case (al_car(Kv) =:= Code) of
                true -> al_cdr(Kv);
                false -> find_err_field(al_cdr(Fields), Code)
            end
    end.

%% Format a PostgreSQL ErrorResponse field list into a human-readable diagnostic string, falling back
%% to the non-localized 'V' severity field when localized 'S' is absent.
% -spec pg_error_message(list({integer(), string()})) -> string().
pg_error_message(Fields) ->
    SevS = find_err_field(Fields, 83),
    Sev = case (SevS =:= nil orelse SevS =:= []) of
        true -> find_err_field(Fields, 86);
        false -> SevS
    end,
    Sqlstate = find_err_field(Fields, 67),
    Msg = find_err_field(Fields, 77),
    (case (Sev =:= nil orelse Sev =:= []) of
    true -> "ERROR";
    false -> Sev
end ++ case (Sqlstate =:= nil orelse Sqlstate =:= []) of
    true -> "";
    false -> (" [" ++ Sqlstate ++ "]")
end ++ ": " ++ case (Msg =:= nil orelse Msg =:= []) of
    true -> "unknown Postgres error";
    false -> Msg
end).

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

%% Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
% local
% !caps: (!io !actors)
% -spec fresh_ref() -> integer().
fresh_ref() ->
    R = acr_ref:acr_make_ref(),
    case (R =:= nil orelse R =:= []) of
        true -> sys_time_ns();
        false -> R
    end.

%% Return t iff err starts with "incomplete:" (indicating more socket bytes are needed).
% local
% -spec err_incomplete_p(string()) -> boolean().
err_incomplete_p(Err) ->
    string_eq_at(Err, 0, "incomplete:").

%% Monotonic deadline in nanoseconds timeout-ms from now.
% local
% !caps: !io
% -spec deadline_after(integer()) -> integer().
deadline_after(TimeoutMs) ->
    al_wrap((sys_time_ns() + al_wrap((TimeoutMs * 1000000)))).

%% Milliseconds left before deadline (rounded up), or 0 once it has passed.
% local
% !caps: !io
% -spec remaining_ms(integer()) -> integer().
remaining_ms(Deadline) ->
    Left = al_wrap((Deadline - sys_time_ns())),
    case (Left =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap(al_div(Left, 1000000)) + 1))
    end.

%% Write all bytes of data to fd before deadline.
% local
% !caps: !io
% -spec tcp_write_all(integer(), string(), integer()) -> boolean().
tcp_write_all(Fd, Data, Deadline) ->
    Tmo = remaining_ms(Deadline),
    case (Tmo =< 0) of
        true -> nil;
        false ->
            W = acr_net:acr_tcp_write_opt(Fd, Data, Tmo),
            ((not (W =:= nil orelse W =:= [])) andalso (W =:= al_len(Data)))
    end.

%% Encode a fallible frontend message and write it before deadline, returning nil on any failure.
% local
% !caps: !io
% -spec write_msg(integer(), result(string(), string()), integer()) -> boolean().
write_msg(Fd, Msg, Deadline) ->
    case Msg of
        _ -> nil;
        _ -> tcp_write_all(Fd, wire, Deadline);
        _ -> nil
    end.

%% Join a newest-first chunk list into one buffer with a single copy.
% local
% -spec join_chunks(list(string())) -> string().
join_chunks(Chunks) ->
    case al_null(al_cdr(Chunks)) of
        true -> al_car(Chunks);
        false -> bytes_concat(lists:reverse(Chunks))
    end.

%% Total bytes buf must reach before its leading frame can decode: the 5-byte header, then the exact
%% frame size the header declares.
% local
% -spec pg_need(string()) -> integer().
pg_need(Buf) ->
    N = al_len(Buf),
    case (N < 5) of
        true -> 5;
        false ->
            Mlen = decode_i32_be(Buf, 1),
            case ((Mlen < 4) orelse (Mlen > 16777216)) of
                true -> al_wrap((N + 1));
                false -> al_wrap((1 + Mlen))
            end
    end.

%% Accumulate socket chunks without re-copying until total reaches need, then join once and decode.
% local
% !caps: !io
% -spec pg_fill(integer(), list(string()), integer(), integer(), integer()) -> result({pgmsg(), {string(), integer()}}, string()).
pg_fill(Fd, Chunks, Total, Need, Deadline) ->
    case (Total >= Need) of
        true -> read_one_pg_msg(Fd, al_cons(join_chunks(Chunks), 0), Deadline);
        false ->
            Tmo = remaining_ms(Deadline),
            case (Tmo =< 0) of
                true -> err("io: Postgres request deadline exceeded");
                false ->
                    Chunk = acr_net:acr_tcp_read_opt(Fd, 65536, Tmo),
                    case (Chunk =:= nil orelse Chunk =:= []) of
                        true -> err("io: TCP read timeout or error");
                        false -> case (al_len(Chunk) =:= 0) of
                            true -> err("io: unexpected EOF from Postgres server");
                            false -> pg_fill(Fd, al_cons(Chunk, Chunks), al_wrap((Total + al_len(Chunk))), Need, Deadline)
                        end
                    end
            end
    end.

%% Read one complete PostgreSQL backend message at cursor cur (buffer . offset). Buffered messages
%% decode in place without copying; otherwise the unread tail is compacted once and more is read.
% local
% !caps: !io
% -spec read_one_pg_msg(integer(), {string(), integer()}, integer()) -> result({pgmsg(), {string(), integer()}}, string()).
read_one_pg_msg(Fd, Cur, Deadline) ->
    Buf = al_car(Cur),
    Pos = al_cdr(Cur),
    case pg_decode_msg_at(Buf, Pos) of
        _ -> ok([al_car(p) | al_cons(Buf, al_cdr(p))]);
        _ -> case al_truthy(err_incomplete_p(e)) of
            true ->
                Rest = case (Pos =:= 0) of
                    true -> Buf;
                    false -> al_sub(Buf, Pos, al_len(Buf))
                end,
                pg_fill(Fd, [Rest], al_len(Rest), pg_need(Rest), Deadline);
            false -> err(e)
        end;
        _ -> nil
    end.

%% Compact a cursor to its unread tail, copying at most once per request.
% local
% -spec cur_rest({string(), integer()}) -> string().
cur_rest(Cur) ->
    Buf = al_car(Cur),
    Pos = al_cdr(Cur),
    case (Pos =:= 0) of
        true -> Buf;
        false -> case (Pos >= al_len(Buf)) of
            true -> "";
            false -> al_sub(Buf, Pos, al_len(Buf))
        end
    end.

%% Drive the PostgreSQL v3.0 startup and authentication loop until ReadyForQuery. auth-st is 0 before
%% any challenge, 1 after answering the single permitted challenge, and 2 after AuthenticationOk;
%% ReadyForQuery, ParameterStatus, and BackendKeyData are accepted only once authenticated, and the
%% loop fails closed after PG-MAX-STARTUP-MSGS messages.
% local
% !caps: !io
% -spec pg_startup_loop(integer(), {string(), integer()}, string(), string(), integer(), integer(), integer(), list({string(), string()}), integer(), integer()) -> result(pgstartupstate(), string()).
pg_startup_loop(Fd, Cur, User, Password, Deadline, Bpid, Bsec, Params, Steps, AuthSt) ->
    case case (Steps >= 4096) of
    true -> err("limit: Postgres startup exceeded 4096 messages");
    false -> read_one_pg_msg(Fd, Cur, Deadline)
end of
        _ -> err(e);
        _ -> Msg = al_car(p),
        Nbuf = al_cdr(p),
        Next = al_wrap((Steps + 1)),
        case Msg of
            {pgauthok} -> case (AuthSt =:= 2) of
                true -> err("protocol: duplicate AuthenticationOk");
                false -> pg_startup_loop(Fd, Nbuf, User, Password, Deadline, Bpid, Bsec, Params, Next, 2)
            end;
            {pgauthcleartext} -> case (not (AuthSt =:= 0)) of
                true -> err("auth: repeated or post-authentication challenge rejected");
                false -> case (not al_truthy(write_msg(Fd, pg_encode_password(Password), Deadline))) of
                    true -> err("io: failed sending cleartext PasswordMessage");
                    false -> pg_startup_loop(Fd, Nbuf, User, Password, Deadline, Bpid, Bsec, Params, Next, 1)
                end
            end;
            {pgauthmd5, Salt} -> case (not (AuthSt =:= 0)) of
                true -> err("auth: repeated or post-authentication challenge rejected");
                false -> case (not al_truthy(write_msg(Fd, pg_encode_password(pg_md5_password(User, Password, Salt)), Deadline))) of
                    true -> err("io: failed sending MD5 PasswordMessage");
                    false -> pg_startup_loop(Fd, Nbuf, User, Password, Deadline, Bpid, Bsec, Params, Next, 1)
                end
            end;
            {pgauthunsupported, Code} -> err(("auth: unsupported Postgres auth method " ++ al_str(Code)));
            {pgparamstatus, K, V} -> case (AuthSt =:= 2) of
                true ->
                    pg_startup_loop(
                        Fd,
                        Nbuf,
                        User,
                        Password,
                        Deadline,
                        Bpid,
                        Bsec,
                        al_cons(al_cons(K, V), Params),
                        Next,
                        AuthSt
                    );
                false -> err("protocol: ParameterStatus before AuthenticationOk")
            end;
            {pgbackendkey, Pid, Sec} -> case (AuthSt =:= 2) of
                true -> pg_startup_loop(Fd, Nbuf, User, Password, Deadline, Pid, Sec, Params, Next, AuthSt);
                false -> err("protocol: BackendKeyData before AuthenticationOk")
            end;
            {pgerrorresp, Fs} -> err(pg_error_message(Fs));
            {pgnoticeresp, _} -> pg_startup_loop(Fd, Nbuf, User, Password, Deadline, Bpid, Bsec, Params, Next, AuthSt);
            {pgreadyforquery, _} -> case (AuthSt =:= 2) of
                true -> ok(make_pgstartupstate(Bpid, Bsec, lists:reverse(Params), cur_rest(Nbuf)));
                false -> err("auth: ReadyForQuery before AuthenticationOk")
            end;
            {pgunknown, Utag, _} -> case (Utag =:= 118) of
                true -> pg_startup_loop(Fd, Nbuf, User, Password, Deadline, Bpid, Bsec, Params, Next, AuthSt);
                false -> err("protocol: unexpected backend message during Postgres startup")
            end;
            _ -> err("protocol: unexpected backend message during Postgres startup")
        end;
        _ -> nil
    end.

%% Sum the payload bytes of one DataRow (SQL NULL counts as 0) plus 16 bytes per-field overhead.
% local
% -spec row_bytes(list(string() | nil), integer()) -> integer().
row_bytes(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            row_bytes(
                al_cdr(Fs),
                al_wrap((Acc + al_wrap((16 + case (F =:= nil orelse F =:= []) of
                    true -> 0;
                    false -> al_len(F)
                end))))
            )
    end.

%% Collect RowDescription, DataRow*, CommandComplete, and ErrorResponse until ReadyForQuery.
%% Rows of a multi-statement query are concatenated (cols and tag come from the last statement).
%% Each DataRow must match the active RowDescription column count. Results are bounded by PG-MAX-ROWS,
%% PG-MAX-RESULT-BYTES, and PG-MAX-QUERY-MSGS. One CopyIn/CopyBoth request is refused with CopyFail;
%% CopyOut, stray CopyData/CopyDone, or repeated CopyIn fail closed.
% local
% !caps: !io
% -spec pg_query_loop(integer(), {string(), integer()}, integer(), list(pgcoldesc()), boolean(), integer(), list(list(string() | nil)), integer(), integer(), string(), string() | nil, integer(), boolean()) -> result({result(pgqueryresult(), string()), {string(), integer()}}, string()).
pg_query_loop(Fd, Cur, Deadline, Cols, HasRd, Ncols, Rows, Nrows, Nbytes, Tag, ErrMsg, Steps, CopyFailed) ->
    case case (Steps >= 65536) of
    true -> err("limit: Postgres query exceeded 65536 non-DataRow messages");
    false -> read_one_pg_msg(Fd, Cur, Deadline)
end of
        _ -> case (ErrMsg =:= nil orelse ErrMsg =:= []) of
            true -> err(e);
            false -> err((ErrMsg ++ " (connection lost: " ++ e ++ ")"))
        end;
        _ -> Msg = al_car(p),
        Nbuf = al_cdr(p),
        Next = al_wrap((Steps + 1)),
        case Msg of
            {pgrowdesc, Cs} -> pg_query_loop(
                Fd,
                Nbuf,
                Deadline,
                Cs,
                true,
                al_len(Cs),
                Rows,
                Nrows,
                Nbytes,
                Tag,
                ErrMsg,
                Next,
                CopyFailed
            );
            {pgdatarow, Fs} -> Nb = row_bytes(Fs, Nbytes),
            case ((not al_truthy(HasRd)) orelse (not (al_len(Fs) =:= Ncols))) of
                true -> err("protocol: DataRow column count does not match RowDescription");
                false -> case (Nrows >= 100000) of
                    true -> err("limit: Postgres query result exceeded 100000 rows");
                    false -> case (Nb > 67108864) of
                        true -> err("limit: Postgres query result exceeded 64 MiB");
                        false -> pg_query_loop(
                            Fd,
                            Nbuf,
                            Deadline,
                            Cols,
                            HasRd,
                            Ncols,
                            al_cons(Fs, Rows),
                            al_wrap((Nrows + 1)),
                            Nb,
                            Tag,
                            ErrMsg,
                            Steps,
                            CopyFailed
                        )
                    end
                end
            end;
            {pgcmdcomplete, Ctag} -> pg_query_loop(Fd, Nbuf, Deadline, Cols, nil, 0, Rows, Nrows, Nbytes, Ctag, ErrMsg, Next, CopyFailed);
            {pgemptyquery} -> pg_query_loop(Fd, Nbuf, Deadline, Cols, nil, 0, Rows, Nrows, Nbytes, "", ErrMsg, Next, CopyFailed);
            {pgerrorresp, Fs_1} -> FirstErr = case (ErrMsg =:= nil orelse ErrMsg =:= []) of
                true -> pg_error_message(Fs_1);
                false -> ErrMsg
            end,
            pg_query_loop(
                Fd,
                Nbuf,
                Deadline,
                Cols,
                nil,
                0,
                Rows,
                Nrows,
                Nbytes,
                Tag,
                FirstErr,
                Next,
                CopyFailed
            );
            {pgreadyforquery, _} -> case (not (ErrMsg =:= nil orelse ErrMsg =:= [])) of
                true -> ok(al_cons(err(ErrMsg), Nbuf));
                false -> ok(al_cons(ok(make_pgqueryresult(Cols, lists:reverse(Rows), Tag)), Nbuf))
            end;
            {pgunknown, Utag, _} -> case ((Utag =:= 71) orelse (Utag =:= 87)) of
                true -> case al_truthy(CopyFailed) of
                    true -> err("protocol: repeated CopyInResponse after CopyFail");
                    false -> case al_truthy(write_msg(Fd, pg_encode_copy_fail("COPY is not supported by acr_pg"), Deadline)) of
                        true -> pg_query_loop(Fd, Nbuf, Deadline, Cols, HasRd, Ncols, Rows, Nrows, Nbytes, Tag, ErrMsg, Next, true);
                        false -> err("io: failed sending CopyFail")
                    end
                end;
                false -> case (Utag =:= 72) of
                    true -> err("protocol: COPY TO STDOUT (CopyOutResponse) is not supported by acr_pg");
                    false -> case ((Utag =:= 100) orelse (Utag =:= 99)) of
                        true -> err("protocol: unexpected CopyData/CopyDone outside COPY");
                        false -> pg_query_loop(
                            Fd,
                            Nbuf,
                            Deadline,
                            Cols,
                            HasRd,
                            Ncols,
                            Rows,
                            Nrows,
                            Nbytes,
                            Tag,
                            ErrMsg,
                            Next,
                            CopyFailed
                        )
                    end
                end
            end;
            _ -> pg_query_loop(
                Fd,
                Nbuf,
                Deadline,
                Cols,
                HasRd,
                Ncols,
                Rows,
                Nrows,
                Nbytes,
                Tag,
                ErrMsg,
                Next,
                CopyFailed
            )
        end;
        _ -> nil
    end.

%% Tail-recursive Wave-T9A connection actor serializing PostgreSQL queries and socket lifetime.
%% Each query runs against one monotonic deadline of timeout-ms covering its write and all reads.
% local
% !caps: (!io !actors)
% -spec pg_conn_loop(integer(), string(), integer(), boolean()) -> atom().
pg_conn_loop(Fd, Buf, TimeoutMs, Closed) ->
    receive
        {pgreqquery, Reply, Ref, Sql} -> case al_truthy(Closed) of
            true ->
                (Reply ! {pgqueryreply, Ref, err("io: Postgres connection closed")}),
                pg_conn_loop(Fd, Buf, TimeoutMs, true);
            false ->
                case pg_encode_query(Sql) of
                    _ -> (Reply ! {pgqueryreply, Ref, err(e)}),
                    pg_conn_loop(Fd, Buf, TimeoutMs, nil);
                    _ -> Deadline = deadline_after(TimeoutMs),
                    case (not al_truthy(tcp_write_all(Fd, wbytes, Deadline))) of
                        true ->
                            acr_net:acr_tcp_close(Fd),
                            (Reply ! {pgqueryreply, Ref, err("io: failed writing Query message")}),
                            pg_conn_loop(Fd, "", TimeoutMs, true);
                        false ->
                            case pg_query_loop(Fd, al_cons(Buf, 0), Deadline, nil, nil, 0, nil, 0, 0, "", nil, 0, nil) of
                                _ -> (Reply ! {pgqueryreply, Ref, al_car(p)}),
                                pg_conn_loop(Fd, cur_rest(al_cdr(p)), TimeoutMs, nil);
                                _ -> acr_net:acr_tcp_close(Fd),
                                (Reply ! {pgqueryreply, Ref, err(e)}),
                                pg_conn_loop(Fd, "", TimeoutMs, true);
                                _ -> nil
                            end
                    end;
                    _ -> nil
                end
        end;
        {pgreqclose, Reply_1, Ref_1} -> case (not al_truthy(Closed)) of
            true ->
                tcp_write_all(Fd, pg_encode_terminate(), deadline_after(TimeoutMs)),
                acr_net:acr_tcp_close(Fd);
            false -> nil
        end,
        (Reply_1 ! {pgclosereply, Ref_1, true}),
        closed
    end.

%% Return t iff res is an Err.
% local
% -spec is_err_p(result(string(), string())) -> boolean().
is_err_p(Res) ->
    case Res of
        _ -> true;
        _ -> nil;
        _ -> nil
    end.

%% Connect to a PostgreSQL v3.0 server, complete authentication, and spawn a connection actor.
%% timeout-ms (1..PG-MAX-TIMEOUT-MS) bounds the whole handshake and later each query end to end.
% !caps: (!io !actors)
% -spec pg_connect(string(), integer(), string(), string(), string(), integer()) -> result(pgconn(), string()).
pg_connect(Host, Port, User, Password, Database, TimeoutMs) ->
    Startup = pg_encode_startup(User, Database, nil),
    case ((TimeoutMs < 1) orelse (TimeoutMs > 3600000)) of
        true -> err("io: Postgres timeout-ms must be in 1..3600000");
        false -> case al_truthy(has_nul(Password)) of
            true -> err("protocol: NUL byte in Postgres password");
            false -> case al_truthy(is_err_p(Startup)) of
                true -> case Startup of
                    _ -> err(e);
                    _ -> err("protocol: invalid StartupMessage");
                    _ -> nil
                end;
                false -> Deadline = deadline_after(TimeoutMs),
                Fd = acr_net:acr_tcp_connect_opt(Host, Port, TimeoutMs),
                case (Fd =:= nil orelse Fd =:= []) of
                    true -> err("io: failed to connect to Postgres server");
                    false -> case (not al_truthy(write_msg(Fd, Startup, Deadline))) of
                        true -> acr_net:acr_tcp_close(Fd),
                        err("io: failed sending Postgres StartupMessage");
                        false -> case pg_startup_loop(Fd, al_cons("", 0), User, Password, Deadline, 0, 0, nil, 0, 0) of
                            _ -> acr_net:acr_tcp_close(Fd),
                            err(e);
                            _ -> Actor = spawn(fun() -> al_apply(fun() -> pg_conn_loop(Fd, pgstartupstate_buf(st), TimeoutMs, nil) end, nil) end),
                            ok(
                                make_pgconn(
                                    Actor,
                                    pgstartupstate_pid(st),
                                    pgstartupstate_secret(st),
                                    pgstartupstate_params(st),
                                    TimeoutMs
                                )
                            );
                            _ -> nil
                        end
                    end
                end
            end
        end
    end.

%% Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
% local
% -spec reply_wait_ms(pgconn()) -> integer().
reply_wait_ms(Conn) ->
    al_wrap((al_wrap((2 * pgconn_timeout_ms(Conn))) + 1000)).

%% Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
% local
% !caps: !actors
% -spec drain_pg_replies() -> boolean().
drain_pg_replies() ->
    Got = receive
        {pgqueryreply, _, _} -> true;
        {pgclosereply, _, _} -> true
    after 0 ->
        nil
    end,
    case al_truthy(Got) of
        true -> drain_pg_replies();
        false -> true
    end.

%% Await PgQueryReply matching ref from actor up to rem ms, probing actor liveness on exponential slices
%% (25..250 ms) so a dead connection actor never hangs callers until 2 * timeout-ms + 1000.
% local
% !caps: !actors
% -spec await_pg_query(pid(), integer(), integer(), integer(), result(pgqueryresult(), string()), result(pgqueryresult(), string())) -> result(pgqueryresult(), string()).
await_pg_query(Actor, Ref, Slice, Rem, DeadVal, TimeoutVal) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {pgqueryreply, R, Val} when (R =:= Ref) -> al_cons(true, Val)
    after W ->
        al_cons(nil, TimeoutVal)
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> TimeoutVal;
            false -> case al_truthy(a___acr_rt_pid_alive(Actor)) of
                true -> await_pg_query(
                    Actor,
                    Ref,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W)),
                    DeadVal,
                    TimeoutVal
                );
                false -> receive
                    {pgqueryreply, R_1, Val_1} when (R_1 =:= Ref) -> Val_1
                after 0 ->
                    DeadVal
                end
            end
        end
    end.

%% Execute a simple SQL query on conn and return (Ok PgQueryResult) or (Err message).
% !caps: (!io !actors)
% -spec pg_query(pgconn(), string()) -> result(pgqueryresult(), string()).
pg_query(Conn, Sql) ->
    case al_truthy(has_nul(Sql)) of
        true -> err("protocol: NUL byte in Postgres simple-query SQL");
        false -> case (al_len(Sql) > 16777211) of
            true -> err("limit: Postgres message body exceeds 16 MiB");
            false -> pg_conn_rpc(
                Conn,
                pgreqquery,
                Sql(),
                fun await_pg_query/6,
                err("io: Postgres connection closed"),
                err("io: pg-query actor reply timeout")
            )
        end
    end.

%% Send PostgreSQL Terminate ('X'), close the TCP socket, stop the connection actor, and consume
%% its DOWN so subsequent operations observe the closed actor immediately with zero stale mail.
% !caps: (!io !actors)
% -spec pg_close(pgconn()) -> boolean().
pg_close(Conn) ->
    Actor = pgconn_actor(Conn),
    case (not al_truthy(a___acr_rt_pid_alive(Actor))) of
        true -> nil;
        false ->
            drain_pg_replies(),
            Ref = fresh_ref(),
            Wait = reply_wait_ms(Conn),
            erlang:monitor(process, Actor),
            (Actor ! {pgreqclose, self(), Ref}),
            receive
                {pgclosereply, R, Ok} when (R =:= Ref) -> receive
                    [down, P, _] when (P =:= Actor) -> true
                after 2000 ->
                    nil
                end,
                Ok;
                [down, P_1, _] when (P_1 =:= Actor) -> nil
            after Wait ->
                nil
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

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

