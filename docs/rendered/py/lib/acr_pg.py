# [Alien pure view (python) | 94 fns, 7 structs | 16 effectful]
# effects: spawn=1
from __future__ import annotations
from dataclasses import dataclass
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_pg

# export: pg-protocol-v3, pg-max-msg-len, pg-max-cols, pg-max-rows, pg-max-result-bytes, pg-max-startup-msgs, pg-max-query-msgs, pg-max-startup-len, pg-max-err-fields, pg-max-timeout-ms, pgcoldesc, make-pgcoldesc, pgcoldesc-p, pgcoldesc-name, pgcoldesc-table-oid, pgcoldesc-attr-num, pgcoldesc-type-oid, pgcoldesc-type-size, pgcoldesc-type-mod, pgcoldesc-fmt-code, pgmsg, pgauthok, pgauthcleartext, pgauthmd5, pgauthunsupported, pgparamstatus, pgbackendkey, pgreadyforquery, pgrowdesc, pgdatarow, pgcmdcomplete, pgemptyquery, pgerrorresp, pgnoticeresp, pgunknown, pgqueryresult, make-pgqueryresult, pgqueryresult-p, pgqueryresult-cols, pgqueryresult-rows, pgqueryresult-command-tag, pgconn, make-pgconn, pgconn-p, pgconn-actor, pgconn-backend-pid, pgconn-backend-secret, pgconn-params, pgconn-timeout-ms, pgconnmsg, pgreqquery, pgreqclose, pgconnreply, pgqueryreply, pgclosereply, pg-md5-hex, pg-md5-password, pg-error-message, pg-encode-startup, pg-encode-password, pg-encode-query, pg-encode-terminate, pg-encode-copy-fail, pg-encode-auth-ok, pg-encode-auth-cleartext, pg-encode-auth-md5, pg-encode-param-status, pg-encode-backend-key, pg-encode-ready, pg-encode-row-desc, pg-encode-data-row, pg-encode-cmd-complete, pg-encode-error, pg-decode-msg-at, pg-decode-msg, pg-connect, pg-query, pg-close

import acr_net as net

import acr_ref as ref

import result

# PostgreSQL v3.0 protocol version number (3 << 16 = 196608).
def acr_pg__pg_protocol_v3() -> int:
    return 196608

# Maximum wire message length accepted (16 MiB, including the 4-byte length field).
def acr_pg__pg_max_msg_len() -> int:
    return 16777216

# Maximum number of columns accepted in RowDescription or DataRow.
def acr_pg__pg_max_cols() -> int:
    return 4096

# Maximum number of rows buffered in a single simple-query result.
def acr_pg__pg_max_rows() -> int:
    return 100000

# Maximum DataRow payload bytes buffered in a single simple-query result (64 MiB).
def acr_pg__pg_max_result_bytes() -> int:
    return 67108864

# Maximum backend messages accepted during startup before ReadyForQuery.
def acr_pg__pg_max_startup_msgs() -> int:
    return 4096

# Maximum non-DataRow backend messages accepted while one simple query awaits ReadyForQuery.
def acr_pg__pg_max_query_msgs() -> int:
    return 65536

# Maximum StartupMessage length (the PostgreSQL server's own MAX_STARTUP_PACKET_LENGTH).
def acr_pg__pg_max_startup_len() -> int:
    return 10000

# Maximum field pairs accepted in a single ErrorResponse or NoticeResponse message.
def acr_pg__pg_max_err_fields() -> int:
    return 256

# Largest accepted per-request timeout-ms for PostgreSQL connections (1 hour); timeouts must be >= 1.
def acr_pg__pg_max_timeout_ms() -> int:
    return 3600000

# Metadata describing one column from a PostgreSQL RowDescription message.
@dataclass(frozen=True)
class AcrPg__PgColDesc:
    name: str
    table_oid: int
    attr_num: int
    type_oid: int
    type_size: int
    type_mod: int
    fmt_code: int

# Decoded PostgreSQL v3.0 backend wire message.
@dataclass(frozen=True)
class AcrPg__PgAuthOk:
    pass

@dataclass(frozen=True)
class AcrPg__PgAuthCleartext:
    pass

@dataclass(frozen=True)
class AcrPg__PgAuthMD5:
    salt: str

@dataclass(frozen=True)
class AcrPg__PgAuthUnsupported:
    code: int

@dataclass(frozen=True)
class AcrPg__PgParamStatus:
    name: str
    val: str

@dataclass(frozen=True)
class AcrPg__PgBackendKey:
    pid: int
    secret: int

@dataclass(frozen=True)
class AcrPg__PgReadyForQuery:
    status: int

@dataclass(frozen=True)
class AcrPg__PgRowDesc:
    cols: list[AcrPg__PgColDesc]

@dataclass(frozen=True)
class AcrPg__PgDataRow:
    fields: list[str | None]

@dataclass(frozen=True)
class AcrPg__PgCmdComplete:
    tag: str

@dataclass(frozen=True)
class AcrPg__PgEmptyQuery:
    pass

@dataclass(frozen=True)
class AcrPg__PgErrorResp:
    fields: list[tuple[int, str]]

@dataclass(frozen=True)
class AcrPg__PgNoticeResp:
    fields: list[tuple[int, str]]

@dataclass(frozen=True)
class AcrPg__PgUnknown:
    tag: int
    body: str

AcrPg__PgMsg = AcrPg__PgAuthOk | AcrPg__PgAuthCleartext | AcrPg__PgAuthMD5 | AcrPg__PgAuthUnsupported | AcrPg__PgParamStatus | AcrPg__PgBackendKey | AcrPg__PgReadyForQuery | AcrPg__PgRowDesc | AcrPg__PgDataRow | AcrPg__PgCmdComplete | AcrPg__PgEmptyQuery | AcrPg__PgErrorResp | AcrPg__PgNoticeResp | AcrPg__PgUnknown

# Result of a PostgreSQL simple query containing columns, rows (nil = SQL NULL), and command tag.
@dataclass(frozen=True)
class AcrPg__PgQueryResult:
    cols: list[AcrPg__PgColDesc]
    rows: list[list[str | None]]
    command_tag: str

# Typed request protocol sent to a PostgreSQL connection actor.
@dataclass(frozen=True)
class AcrPg__PgReqQuery:
    reply: Pid[AcrPg__PgConnReply]
    ref: int
    sql: str

@dataclass(frozen=True)
class AcrPg__PgReqClose:
    reply: Pid[AcrPg__PgConnReply]
    ref: int

AcrPg__PgConnMsg = AcrPg__PgReqQuery | AcrPg__PgReqClose

# Typed response protocol returned by a PostgreSQL connection actor.
@dataclass(frozen=True)
class AcrPg__PgQueryReply:
    ref: int
    res: Result[AcrPg__PgQueryResult, str]

@dataclass(frozen=True)
class AcrPg__PgCloseReply:
    ref: int
    ok: bool

AcrPg__PgConnReply = AcrPg__PgQueryReply | AcrPg__PgCloseReply

# Live PostgreSQL connection handle wrapping its typed actor, startup session metadata, and the
# per-request timeout bounding each query end to end.
@dataclass(frozen=True)
class AcrPg__PgConn:
    actor: Pid[AcrPg__PgConnMsg]
    backend_pid: int
    backend_secret: int
    params: list[tuple[str, str]]
    timeout_ms: int

# Internal startup state accumulated between authentication and ReadyForQuery.
@dataclass(frozen=True)
class AcrPg__PgStartupState:
    pid: int
    secret: int
    params: list[tuple[str, str]]
    buf: str

# Mask an integer to unsigned 32-bit range (0 .. 4294967295).
# local
def acr_pg__u32(x: int) -> int:
    return (x & 4294967295)

# Wrapping unsigned 32-bit addition.
# local
def acr_pg__u32_plus_(a: int, b: int) -> int:
    return acr_pg__u32(al_wrap((a + b)))

# Unsigned 32-bit left rotation by n bits (1 <= n <= 31).
# local
def acr_pg__u32_rotl(v: int, n: int) -> int:
    return acr_pg__u32((al_wrap((v << (n & 63))) | (acr_pg__u32(v) >> (al_wrap((32 - n)) & 63))))

# Encode an integer as 2 big-endian bytes via a single bytes-u32 slice.
# local
def acr_pg__encode_i16_be(v: int) -> str:
    return al_sub((bytes_u32((((v >> 8) & 255) | al_wrap(((v & 255) << 8))))), 0, 2)

# Encode an integer as 4 big-endian bytes in one allocation via bytes-u32.
# local
def acr_pg__encode_i32_be(v: int) -> str:
    return bytes_u32((((v >> 24) & 255) | (al_wrap((((v >> 16) & 255) << 8)) | (al_wrap((((v >> 8) & 255) << 16)) | al_wrap(((v & 255) << 24))))))

# Encode the 5-byte PostgreSQL message header (tag byte + 4-byte BE length) via bytes-u64.
# local
def acr_pg__encode_msg_hdr(tag: int, mlen: int) -> str:
    return al_sub((bytes_u64(((tag & 255) | (al_wrap((((mlen >> 24) & 255) << 8)) | (al_wrap((((mlen >> 16) & 255) << 16)) | (al_wrap((((mlen >> 8) & 255) << 24)) | al_wrap(((mlen & 255) << 32)))))))), 0, 5)

# Decode an unsigned 16-bit big-endian integer at pos.
# local
def acr_pg__decode_u16_be(s: str, pos: int) -> int:
    return (al_wrap((al_at(s, pos) << 8)) | al_at(s, al_wrap((pos + 1))))

# Decode a signed 16-bit big-endian integer at pos.
# local
def acr_pg__decode_i16_be(s: str, pos: int) -> int:
    u = acr_pg__decode_u16_be(s, pos)
    if (u >= 32768):
        return al_wrap((u - 65536))
    else:
        return u

# Decode an unsigned 32-bit big-endian integer at pos.
# local
def acr_pg__decode_u32_be(s: str, pos: int) -> int:
    return (al_wrap((al_at(s, pos) << 24)) | (al_wrap((al_at(s, al_wrap((pos + 1))) << 16)) | (al_wrap((al_at(s, al_wrap((pos + 2))) << 8)) | al_at(s, al_wrap((pos + 3))))))

# Decode a signed 32-bit big-endian integer at pos.
# local
def acr_pg__decode_i32_be(s: str, pos: int) -> int:
    u = acr_pg__decode_u32_be(s, pos)
    if (u >= 2147483648):
        return al_wrap((u - 4294967296))
    else:
        return u

# Decode an unsigned 32-bit little-endian integer at pos.
# local
def acr_pg__decode_u32_le(s: str, pos: int) -> int:
    return (al_at(s, pos) | (al_wrap((al_at(s, al_wrap((pos + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((pos + 2))) << 16)) | al_wrap((al_at(s, al_wrap((pos + 3))) << 24)))))

# Return the 64-entry RFC 1321 MD5 sine constant table.
# local
def acr_pg__md5_k_table() -> list[int]:
    return [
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
    ]

# Return the 64-entry RFC 1321 MD5 per-round rotation shift counts.
# local
def acr_pg__md5_s_table() -> list[int]:
    return [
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
    ]

# Produce a string of count zero bytes.
# local
def acr_pg__zero_bytes(count: int, acc: list[str]) -> str:
    if (count <= 0):
        return bytes_concat(acc)
    else:
        return acr_pg__zero_bytes(al_wrap((count - 1)), cons(bytes_byte(0), acc))

# Pad input bytes per RFC 1321 (0x80 + zeros to 56 mod 64 + 64-bit LE bit length).
# local
def acr_pg__md5_pad(msg: str) -> str:
    n = al_len(msg)
    rem = (al_wrap((n + 1)) % 64)
    pad_zeros = (al_wrap((56 - rem)) if (rem <= 56) else al_wrap((120 - rem)))
    bit_lo = acr_pg__u32(al_wrap((n << 3)))
    bit_hi = acr_pg__u32((n >> 29))
    return bytes_concat([msg, bytes_byte(128), acr_pg__zero_bytes(pad_zeros, None), bytes_u32(bit_lo), bytes_u32(bit_hi)])

# Execute the 64 MD5 compression rounds on one 64-byte block at block-off.
# local
def acr_pg__md5_rounds(blk: str, off: int, ktab: list[int], stab: list[int], i: int, a: int, b: int, c: int, d: int) -> tuple[int, int, int, int]:
    if al_num_eq(i, 64):
        return [a, b, c, d]
    else:
        f = (acr_pg__u32(((b & c) | ((b ^ 4294967295) & d))) if (i < 16) else (acr_pg__u32(((d & b) | ((d ^ 4294967295) & c))) if (i < 32) else (acr_pg__u32((b ^ (c ^ d))) if (i < 48) else acr_pg__u32((c ^ (b | (d ^ 4294967295)))))))
        g = (i if (i < 16) else ((al_wrap((al_wrap((5 * i)) + 1)) % 16) if (i < 32) else ((al_wrap((al_wrap((3 * i)) + 5)) % 16) if (i < 48) else (al_wrap((7 * i)) % 16))))
        mg = acr_pg__decode_u32_le(blk, al_wrap((off + al_wrap((g * 4)))))
        ki = al_vec_ref(ktab, i)
        si = al_vec_ref(stab, i)
        tmp = acr_pg__u32_plus_(a, acr_pg__u32_plus_(f, acr_pg__u32_plus_(ki, mg)))
        nb = acr_pg__u32_plus_(b, acr_pg__u32_rotl(tmp, si))
        return acr_pg__md5_rounds(blk, off, ktab, stab, al_wrap((i + 1)), d, nb, b, c)

# Process all 64-byte blocks of the padded message sequentially.
# local
def acr_pg__md5_blocks(padded: str, n: int, off: int, ktab: list[int], stab: list[int], a: int, b: int, c: int, d: int) -> tuple[int, int, int, int]:
    if (off >= n):
        return [a, b, c, d]
    else:
        r = acr_pg__md5_rounds(padded, off, ktab, stab, 0, a, b, c, d)
        na = acr_pg__u32_plus_(a, al_at(r, 0))
        nb = acr_pg__u32_plus_(b, al_at(r, 1))
        nc = acr_pg__u32_plus_(c, al_at(r, 2))
        nd = acr_pg__u32_plus_(d, al_at(r, 3))
        return acr_pg__md5_blocks(padded, n, al_wrap((off + 64)), ktab, stab, na, nb, nc, nd)

# Convert a 4-bit nibble (0..15) to its lowercase ASCII hex character.
# local
def acr_pg__hex_nibble(v: int) -> str:
    return bytes_byte((al_wrap((48 + v)) if (v < 10) else al_wrap((87 + v))))

# Convert a byte string to lowercase hexadecimal.
# local
def acr_pg__bytes_to_hex_loop(s: str, n: int, i: int, acc: list[str]) -> str:
    if al_num_eq(i, n):
        return bytes_concat(reverse(acc))
    else:
        b = al_at(s, i)
        return acr_pg__bytes_to_hex_loop(s, n, al_wrap((i + 1)), cons(acr_pg__hex_nibble((b & 15)), cons(acr_pg__hex_nibble((b >> 4)), acc)))

# Compute the lowercase 32-character RFC 1321 MD5 hex digest of msg.
def acr_pg__pg_md5_hex(msg: str) -> str:
    padded = acr_pg__md5_pad(msg)
    st = acr_pg__md5_blocks(padded, al_len(padded), 0, acr_pg__md5_k_table(), acr_pg__md5_s_table(), 1732584193, 4023233417, 2562383102, 271733878)
    raw = bytes_concat([bytes_u32(al_at(st, 0)), bytes_u32(al_at(st, 1)), bytes_u32(al_at(st, 2)), bytes_u32(al_at(st, 3))])
    return acr_pg__bytes_to_hex_loop(raw, 16, 0, None)

# Compute the PostgreSQL MD5 authentication password string: "md5" + md5(md5(pw + user) + salt).
def acr_pg__pg_md5_password(user: str, password: str, salt: str) -> str:
    inner = acr_pg__pg_md5_hex((password + user))
    return ("md5" + acr_pg__pg_md5_hex((inner + salt)))

# Return t iff s contains a NUL byte (which would truncate or inject C-string wire fields).
# local
def acr_pg__has_nul(s: str) -> bool:
    return al_bool((bytes_find_byte(s, 0, 0) >= 0))

# Return t iff v fits a signed 16-bit wire field.
# local
def acr_pg__i16_p(v: int) -> bool:
    return (al_bool((v >= -32768)) and al_bool((v <= 32767)))

# Return t iff v fits a signed 32-bit wire field.
# local
def acr_pg__i32_p(v: int) -> bool:
    return (al_bool((v >= -2147483648)) and al_bool((v <= 2147483647)))

# Return t iff v fits an unsigned 32-bit wire field (PostgreSQL OIDs).
# local
def acr_pg__u32_p(v: int) -> bool:
    return (al_bool((v >= 0)) and al_bool((v <= 4294967295)))

# Validate extra startup parameters: reject empty keys, NUL bytes, and keys overriding user/database.
# local
def acr_pg__extra_startup_params_ok_p(ps: list[tuple[str, str]], has_db: bool) -> bool:
    if (ps is None):
        return True
    else:
        k = head(head(ps))
        v = tail(head(ps))
        if (al_num_eq(al_len(k), 0) or al_truthy(acr_pg__has_nul(k)) or al_truthy(acr_pg__has_nul(v))):
            return None
        elif al_equal(k, "user"):
            return None
        elif (al_truthy(has_db) and al_equal(k, "database")):
            return None
        else:
            return acr_pg__extra_startup_params_ok_p(tail(ps), has_db)

# Compute exact wire size of startup parameters, stopping early once acc exceeds limit.
# local
def acr_pg__startup_params_size(ps: list[tuple[str, str]], acc: int, limit: int) -> int:
    if (acc > limit):
        return acc
    elif (ps is None):
        return acc
    else:
        kv = head(ps)
        klen = al_len(head(kv))
        vlen = al_len(tail(kv))
        if ((klen > limit) or (vlen > limit)):
            return al_wrap((limit + 1))
        else:
            return acr_pg__startup_params_size(tail(ps), al_wrap((al_wrap((al_wrap((acc + klen)) + vlen)) + 2)), limit)

# Encode a list of (key . val) startup parameter pairs as NUL-terminated C-strings.
# local
def acr_pg__encode_startup_params(ps: list[tuple[str, str]], acc: list[str]) -> str:
    if (ps is None):
        return bytes_concat(reverse(acc))
    else:
        kv = head(ps)
        return acr_pg__encode_startup_params(tail(ps), cons(bytes_byte(0), cons(tail(kv), cons(bytes_byte(0), cons(head(kv), acc)))))

# Encode a PostgreSQL v3.0 StartupMessage frame (int32 len + int32 version + params + NUL), failing
# closed on an empty user, NUL bytes, empty/override parameter keys, or frames above PG-MAX-STARTUP-LEN.
def acr_pg__pg_encode_startup(user: str, database: str, params: list[tuple[str, str]]) -> Result[str, str]:
    has_db = al_bool((al_len(database) > 0))
    if al_num_eq(al_len(user), 0):
        return err("protocol: empty Postgres user")
    elif (al_truthy(acr_pg__has_nul(user)) or al_truthy(acr_pg__has_nul(database))):
        return err("protocol: NUL byte in Postgres user or database")
    elif (not al_truthy(acr_pg__extra_startup_params_ok_p(params, has_db))):
        return err("protocol: invalid, NUL, or reserved key in Postgres startup parameters")
    else:
        base = cons(
            cons("user", user),
            (cons(cons("database", database), params) if al_truthy(has_db) else params)
        )
        total = acr_pg__startup_params_size(base, 9, 10000)
        if (total > 10000):
            return err("limit: Postgres StartupMessage exceeds 10000 bytes")
        else:
            pbytes = (acr_pg__encode_startup_params(base, None) + bytes_byte(0))
            return ok(bytes_concat([acr_pg__encode_i32_be(total), acr_pg__encode_i32_be(196608), pbytes]))

# Encode a typed PostgreSQL message: tag(1) + int32(4 + len(body)) + body, failing closed when the
# frame would exceed PG-MAX-MSG-LEN (so the 32-bit length can never wrap).
# local
def acr_pg__encode_tagged_msg(tag: int, body: str) -> Result[str, str]:
    blen = al_len(body)
    if (blen > 16777212):
        return err("limit: Postgres message body exceeds 16 MiB")
    else:
        return ok((acr_pg__encode_msg_hdr(tag, al_wrap((4 + blen))) + body))

# Encode a tagged message whose body is one NUL-terminated C-string in a single copy, rejecting embedded NULs.
# local
def acr_pg__encode_cstr_msg(tag: int, s: str, what: str) -> Result[str, str]:
    slen = al_len(s)
    if al_truthy(acr_pg__has_nul(s)):
        return err(("protocol: NUL byte in Postgres " + what))
    elif (slen > 16777211):
        return err("limit: Postgres message body exceeds 16 MiB")
    else:
        return ok((acr_pg__encode_msg_hdr(tag, al_wrap((5 + slen))) + s + bytes_byte(0)))

# Encode a PostgreSQL PasswordMessage ('p') with NUL-terminated secret.
def acr_pg__pg_encode_password(secret: str) -> Result[str, str]:
    return acr_pg__encode_cstr_msg(112, secret, "password")

# Encode a PostgreSQL simple Query ('Q') message with NUL-terminated SQL string.
def acr_pg__pg_encode_query(sql: str) -> Result[str, str]:
    return acr_pg__encode_cstr_msg(81, sql, "simple-query SQL")

# Encode a PostgreSQL Terminate ('X') message.
def acr_pg__pg_encode_terminate() -> str:
    return acr_pg__encode_msg_hdr(88, 4)

# Encode a frontend CopyFail ('f') message refusing a server CopyIn/CopyBoth request.
def acr_pg__pg_encode_copy_fail(reason: str) -> Result[str, str]:
    return acr_pg__encode_cstr_msg(102, reason, "CopyFail reason")

# Encode a backend AuthenticationOk ('R', code=0) message.
def acr_pg__pg_encode_auth_ok() -> str:
    return (acr_pg__encode_msg_hdr(82, 8) + bytes_u32(0))

# Encode a backend AuthenticationCleartextPassword ('R', code=3) message.
def acr_pg__pg_encode_auth_cleartext() -> str:
    return (acr_pg__encode_msg_hdr(82, 8) + acr_pg__encode_i32_be(3))

# Encode a backend AuthenticationMD5Password ('R', code=5) message; salt must be exactly 4 bytes.
def acr_pg__pg_encode_auth_md5(salt: str) -> Result[str, str]:
    if (not al_num_eq(al_len(salt), 4)):
        return err("protocol: AuthenticationMD5Password salt must be 4 bytes")
    else:
        return ok((acr_pg__encode_msg_hdr(82, 12) + acr_pg__encode_i32_be(5) + salt))

# Encode a backend ParameterStatus ('S') message, rejecting NULs in name or value.
def acr_pg__pg_encode_param_status(name: str, val: str) -> Result[str, str]:
    blen = al_wrap((al_wrap((al_len(name) + al_len(val))) + 2))
    if (al_truthy(acr_pg__has_nul(name)) or al_truthy(acr_pg__has_nul(val))):
        return err("protocol: NUL byte in Postgres ParameterStatus")
    elif (blen > 16777212):
        return err("limit: Postgres message body exceeds 16 MiB")
    else:
        return ok((acr_pg__encode_msg_hdr(83, al_wrap((4 + blen))) + name + bytes_byte(0) + val + bytes_byte(0)))

# Encode a backend BackendKeyData ('K') message; pid and secret must fit signed 32 bits.
def acr_pg__pg_encode_backend_key(pid: int, secret: int) -> Result[str, str]:
    if (al_truthy(acr_pg__i32_p(pid)) and al_truthy(acr_pg__i32_p(secret))):
        return ok((acr_pg__encode_msg_hdr(75, 12) + acr_pg__encode_i32_be(pid) + acr_pg__encode_i32_be(secret)))
    else:
        return err("protocol: BackendKeyData pid/secret outside signed 32-bit range")

# Encode a backend ReadyForQuery ('Z') message; status must be 73 ('I'), 84 ('T'), or 69 ('E').
def acr_pg__pg_encode_ready(status: int) -> Result[str, str]:
    if (al_num_eq(status, 73) or al_num_eq(status, 84) or al_num_eq(status, 69)):
        return ok(al_sub((bytes_u64((90 | (al_wrap((5 << 32)) | al_wrap((status << 40)))))), 0, 6))
    else:
        return err("protocol: ReadyForQuery status must be I, T, or E")

# Validate all column descriptors and compute total RowDescription body bytes (-1 on invalid column, -2 on > 4096 cols).
# local
def acr_pg__col_descs_measure(cols: list[AcrPg__PgColDesc], cnt: int, blen: int) -> tuple[int, int]:
    if (cnt > 4096):
        return cons(-2, 0)
    elif (cols is None):
        return cons(cnt, blen)
    else:
        c = head(cols)
        if ((not al_truthy(acr_pg__has_nul(acr_pg__pgcoldesc_name(c)))) and
            al_truthy(acr_pg__u32_p(acr_pg__pgcoldesc_table_oid(c))) and
            al_truthy(acr_pg__i16_p(acr_pg__pgcoldesc_attr_num(c))) and
            al_truthy(acr_pg__u32_p(acr_pg__pgcoldesc_type_oid(c))) and
            al_truthy(acr_pg__i16_p(acr_pg__pgcoldesc_type_size(c))) and
            al_truthy(acr_pg__i32_p(acr_pg__pgcoldesc_type_mod(c))) and
            al_truthy(acr_pg__i16_p(acr_pg__pgcoldesc_fmt_code(c)))):
            nlen = al_len(acr_pg__pgcoldesc_name(c))
            return acr_pg__col_descs_measure(tail(cols), al_wrap((cnt + 1)), (
                16777213
                if ((blen > 16777212) or (nlen > 16777212))
                else al_wrap((blen + al_wrap((nlen + 19))))
            ))
        else:
            return cons(-1, 0)

# Push all PgColDesc wire chunks onto reversed list acc for a single-pass bytes-concat.
# local
def acr_pg__push_col_descs(cols: list[AcrPg__PgColDesc], acc: list[str]) -> list[str]:
    if (cols is None):
        return acc
    else:
        c = head(cols)
        toid = acr_pg__pgcoldesc_table_oid(c)
        anum = acr_pg__pgcoldesc_attr_num(c)
        tyoid = acr_pg__pgcoldesc_type_oid(c)
        tsize = acr_pg__pgcoldesc_type_size(c)
        tmod = acr_pg__pgcoldesc_type_mod(c)
        fcode = acr_pg__pgcoldesc_fmt_code(c)
        nul_b = bytes_byte(0)
        return acr_pg__push_col_descs(tail(cols), cons(
            acr_pg__encode_i16_be(fcode),
            cons(
                acr_pg__encode_i32_be(tmod),
                cons(
                    acr_pg__encode_i16_be(tsize),
                    cons(
                        acr_pg__encode_i32_be(tyoid),
                        cons(
                            acr_pg__encode_i16_be(anum),
                            cons(acr_pg__encode_i32_be(toid), cons(nul_b, cons(acr_pg__pgcoldesc_name(c), acc)))
                        )
                    )
                )
            )
        ))

# Encode a backend RowDescription ('T') message with at most PG-MAX-COLS validated columns in one copy.
def acr_pg__pg_encode_row_desc(cols: list[AcrPg__PgColDesc]) -> Result[str, str]:
    m = acr_pg__col_descs_measure(cols, 0, 2)
    cnt = head(m)
    blen = tail(m)
    if al_num_eq(cnt, -2):
        return err("limit: RowDescription exceeds 4096 columns")
    elif al_num_eq(cnt, -1):
        return err("protocol: invalid RowDescription column descriptor")
    elif (blen > 16777212):
        return err("limit: Postgres message body exceeds 16 MiB")
    else:
        return ok(bytes_concat(reverse(acr_pg__push_col_descs(cols, cons(acr_pg__encode_i16_be(cnt), [acr_pg__encode_msg_hdr(84, al_wrap((4 + blen)))])))))

# Count DataRow fields and compute total body byte length in one pass.
# local
def acr_pg__data_row_measure(fields: list[str | None], cnt: int, blen: int) -> tuple[int, int]:
    if (cnt > 4096):
        return cons(-2, 0)
    elif (fields is None):
        return cons(cnt, blen)
    else:
        f = head(fields)
        flen = (0 if (f is None) else al_len(f))
        return acr_pg__data_row_measure(tail(fields), al_wrap((cnt + 1)), (
            16777213
            if ((blen > 16777212) or (flen > 16777212))
            else al_wrap((blen + al_wrap((4 + flen))))
        ))

# Push all DataRow field chunks onto reversed list acc for a single-pass bytes-concat.
# local
def acr_pg__push_row_fields(fields: list[str | None], acc: list[str]) -> list[str]:
    if (fields is None):
        return acc
    else:
        f = head(fields)
        if (f is None):
            return acr_pg__push_row_fields(tail(fields), cons(bytes_u32(4294967295), acc))
        else:
            return acr_pg__push_row_fields(tail(fields), cons(f, cons(acr_pg__encode_i32_be(al_len(f)), acc)))

# Encode a backend DataRow ('D') message with at most PG-MAX-COLS fields in a single copy.
def acr_pg__pg_encode_data_row(fields: list[str | None]) -> Result[str, str]:
    m = acr_pg__data_row_measure(fields, 0, 2)
    cnt = head(m)
    blen = tail(m)
    if al_num_eq(cnt, -2):
        return err("limit: DataRow exceeds 4096 fields")
    elif (blen > 16777212):
        return err("limit: Postgres message body exceeds 16 MiB")
    else:
        return ok(bytes_concat(reverse(acr_pg__push_row_fields(fields, cons(acr_pg__encode_i16_be(cnt), [acr_pg__encode_msg_hdr(68, al_wrap((4 + blen)))])))))

# Encode a backend CommandComplete ('C') message.
def acr_pg__pg_encode_cmd_complete(tag: str) -> Result[str, str]:
    return acr_pg__encode_cstr_msg(67, tag, "CommandComplete tag")

# Return t iff every error field has a non-zero code byte and a NUL-free value.
# local
def acr_pg__err_fields_ok_p(fields: list[tuple[int, str]]) -> bool:
    if (fields is None):
        return True
    elif ((head(head(fields)) < 1) or
        (head(head(fields)) > 255) or
        al_truthy(acr_pg__has_nul(tail(head(fields))))):
        return None
    else:
        return acr_pg__err_fields_ok_p(tail(fields))

# Compute exact ErrorResponse body byte length, stopping early once acc exceeds limit.
# local
def acr_pg__err_fields_body_size(fields: list[tuple[int, str]], acc: int, limit: int) -> int:
    if (acc > limit):
        return acc
    elif (fields is None):
        return acc
    else:
        vlen = al_len(tail(head(fields)))
        if (vlen > limit):
            return al_wrap((limit + 1))
        else:
            return acr_pg__err_fields_body_size(tail(fields), al_wrap((al_wrap((acc + 2)) + vlen)), limit)

# Encode error/notice field pairs followed by a terminating NUL byte.
# local
def acr_pg__encode_err_fields(fields: list[tuple[int, str]], acc: list[str]) -> str:
    if (fields is None):
        return bytes_concat(reverse(cons(bytes_byte(0), acc)))
    else:
        kv = head(fields)
        return acr_pg__encode_err_fields(tail(fields), cons(bytes_byte(0), cons(tail(kv), cons(bytes_byte(head(kv)), acc))))

# Encode a backend ErrorResponse ('E') message from at most PG-MAX-ERR-FIELDS (code . text) pairs.
def acr_pg__pg_encode_error(fields: list[tuple[int, str]]) -> Result[str, str]:
    if (al_len(fields) > 256):
        return err("limit: ErrorResponse exceeds 256 fields")
    elif (not al_truthy(acr_pg__err_fields_ok_p(fields))):
        return err("protocol: invalid ErrorResponse field code or NUL in text")
    elif (acr_pg__err_fields_body_size(fields, 1, 16777212) > 16777212):
        return err("limit: Postgres message body exceeds 16 MiB")
    else:
        return acr_pg__encode_tagged_msg(69, acr_pg__encode_err_fields(fields, None))

# Unwrap Result bindings sequentially, short-circuiting immediately on Err.
# macro
def acr_pg__let_ok(bnds, *body):
    go = (lambda self, bs: (
        (head(body) if (tail(body) is None) else cons(sym("progn"), body))
        if (bs is None)
        else (
            lambda v, expr:
                [
                    sym("match"),
                    expr,
                    [[sym("err"), sym("__e")], [sym("err"), sym("__e")]],
                    [[sym("ok"), v], self(self, tail(bs))]
                ]
        )(head(head(bs)), head(tail(head(bs))))
    ))
    return go(go, bnds)

# Decode a 2-byte-counted Postgres table payload (RowDescription or DataRow) with 0..4096 bounds.
# macro
def acr_pg__decode_pg_counted(blen, buf, bstart, bend, label, dec_fn, ctor):
    return [
        sym("if"),
        [sym("fx<"), blen, 2],
        [sym("err"), ("protocol: truncated " + label + " header")],
        [
            sym("let"),
            [[sym("ncols"), [sym("decode-i16-be"), buf, bstart]]],
            [
                sym("if"),
                [sym("or"), [sym("fx<"), sym("ncols"), 0], [sym("fx>"), sym("ncols"), 4096]],
                [sym("err"), ("limit: " + label + " column count out of bounds")],
                [
                    sym("let-ok"),
                    [[sym("items"), [dec_fn, buf, [sym("fx+"), bstart, 2], bend, sym("ncols"), None]]],
                    [sym("ok"), [ctor, sym("items")]]
                ]
            ]
        ]
    ]

# Emit a synchronous connection-actor RPC: fast-fail if dead, drain stale replies, send req, await matching ref
# via sliced liveness probing (zero leaked monitors) so a mid-RPC actor exit unblocks within 25 ms.
# macro
def acr_pg__pg_conn_rpc(conn, req_ctor, req_args, await_fn, dead_val, timeout_val):
    return [
        sym("let"),
        [[sym("actor"), [sym("pgconn-actor"), conn]]],
        [
            sym("if"),
            [sym("not"), [sym("__acr_rt_pid_alive"), sym("actor")]],
            dead_val,
            [
                sym("progn"),
                [sym("drain-pg-replies")],
                [
                    sym("let"),
                    [[sym("ref"), [sym("fresh-ref")]], [sym("wait"), [sym("reply-wait-ms"), conn]]],
                    [sym("send"), sym("actor"), cons(req_ctor, cons([sym("self")], cons(sym("ref"), req_args)))],
                    [await_fn, sym("actor"), sym("ref"), 25, sym("wait"), dead_val, timeout_val]
                ]
            ]
        ]
    ]

# Read a NUL-terminated C-string starting at pos within [pos, end), returning (Ok (cons str next-pos)).
# local
def acr_pg__read_cstr(buf: str, pos: int, end: int) -> Result[tuple[str, int], str]:
    if (pos >= end):
        return err("protocol: missing NUL terminator in Postgres string")
    else:
        nul = bytes_find_byte(buf, pos, 0)
        if ((nul < 0) or (nul >= end)):
            return err("protocol: unterminated C-string in Postgres message")
        else:
            return ok(cons(al_sub(buf, pos, nul), al_wrap((nul + 1))))

# Decode rem column descriptors from a RowDescription body that must end exactly at end.
# local
def acr_pg__decode_row_desc_cols(buf: str, pos: int, end: int, rem: int, acc: list[AcrPg__PgColDesc]) -> Result[list[AcrPg__PgColDesc], str]:
    if al_num_eq(rem, 0):
        if al_num_eq(pos, end):
            return ok(reverse(acc))
        else:
            return err("protocol: trailing bytes in RowDescription")
    elif (pos >= end):
        return err("protocol: missing NUL terminator in Postgres string")
    else:
        nul = bytes_find_byte(buf, pos, 0)
        if ((nul < 0) or (nul >= end)):
            return err("protocol: unterminated C-string in Postgres message")
        else:
            p = al_wrap((nul + 1))
            if (al_wrap((p + 18)) > end):
                return err("protocol: truncated RowDescription column metadata")
            else:
                col = acr_pg__make_pgcoldesc(
                    al_sub(buf, pos, nul),
                    acr_pg__decode_u32_be(buf, p),
                    acr_pg__decode_i16_be(buf, al_wrap((p + 4))),
                    acr_pg__decode_u32_be(buf, al_wrap((p + 6))),
                    acr_pg__decode_i16_be(buf, al_wrap((p + 10))),
                    acr_pg__decode_i32_be(buf, al_wrap((p + 12))),
                    acr_pg__decode_i16_be(buf, al_wrap((p + 16)))
                )
                return acr_pg__decode_row_desc_cols(buf, al_wrap((p + 18)), end, al_wrap((rem - 1)), cons(col, acc))

# Decode rem column values from a DataRow body that must end exactly at end.
# local
def acr_pg__decode_data_row_fields(buf: str, pos: int, end: int, rem: int, acc: list[str | None]) -> Result[list[str | None], str]:
    if al_num_eq(rem, 0):
        if al_num_eq(pos, end):
            return ok(reverse(acc))
        else:
            return err("protocol: trailing bytes in DataRow")
    elif (al_wrap((pos + 4)) > end):
        return err("protocol: truncated DataRow column length")
    else:
        flen = acr_pg__decode_i32_be(buf, pos)
        vstart = al_wrap((pos + 4))
        if al_num_eq(flen, -1):
            return acr_pg__decode_data_row_fields(buf, vstart, end, al_wrap((rem - 1)), cons(None, acc))
        elif (flen < -1):
            return err("protocol: invalid negative DataRow field length")
        elif (flen > al_wrap((end - vstart))):
            return err("protocol: DataRow field length exceeds message body")
        else:
            return acr_pg__decode_data_row_fields(buf, al_wrap((vstart + flen)), end, al_wrap((rem - 1)), cons(al_sub(buf, vstart, al_wrap((vstart + flen))), acc))

# Decode at most PG-MAX-ERR-FIELDS (code . text) pairs from an ErrorResponse or NoticeResponse body.
# local
def acr_pg__decode_err_fields(buf: str, pos: int, end: int, count: int, acc: list[tuple[int, str]]) -> Result[list[tuple[int, str]], str]:
    if (pos >= end):
        return err("protocol: ErrorResponse missing terminating NUL byte")
    else:
        code = al_at(buf, pos)
        if al_num_eq(code, 0):
            if al_num_eq(al_wrap((pos + 1)), end):
                return ok(reverse(acc))
            else:
                return err("protocol: trailing bytes in ErrorResponse")
        elif (count >= 256):
            return err("limit: ErrorResponse exceeds 256 fields")
        else:
            return acr_pg__let_ok((sp(acr_pg__read_cstr(buf, al_wrap((pos + 1)), end)))(), acr_pg__decode_err_fields(buf, tail(sp), end, al_wrap((count + 1)), cons(cons(code, head(sp)), acc)))

# Decode a framed backend message body given its tag byte and body bounds [bstart, bend), requiring
# every known message to consume its body exactly.
# local
def acr_pg__decode_pg_body(tag: int, buf: str, bstart: int, bend: int) -> Result[AcrPg__PgMsg, str]:
    blen = al_wrap((bend - bstart))
    if al_num_eq(tag, 82):
        if (blen < 4):
            return err("protocol: truncated Authentication message")
        else:
            code = acr_pg__decode_i32_be(buf, bstart)
            if al_num_eq(code, 0):
                if al_num_eq(blen, 4):
                    return ok(AcrPg__PgAuthOk())
                else:
                    return err("protocol: AuthenticationOk must be 4 bytes")
            elif al_num_eq(code, 3):
                if al_num_eq(blen, 4):
                    return ok(AcrPg__PgAuthCleartext())
                else:
                    return err("protocol: AuthenticationCleartextPassword must be 4 bytes")
            elif al_num_eq(code, 5):
                if (not al_num_eq(blen, 8)):
                    return err("protocol: AuthenticationMD5Password requires 4-byte salt")
                else:
                    return ok(AcrPg__PgAuthMD5(al_sub(buf, al_wrap((bstart + 4)), bend)))
            else:
                return ok(AcrPg__PgAuthUnsupported(code))
    elif al_num_eq(tag, 83):
        return acr_pg__let_ok((np(acr_pg__read_cstr(buf, bstart, bend)))(vp(acr_pg__read_cstr(buf, tail(np), bend))), (
            ok(AcrPg__PgParamStatus(head(np), head(vp)))
            if al_num_eq(tail(vp), bend)
            else err("protocol: trailing bytes in ParameterStatus")
        ))
    elif al_num_eq(tag, 75):
        if (not al_num_eq(blen, 8)):
            return err("protocol: BackendKeyData must be 8 bytes")
        else:
            return ok(
                AcrPg__PgBackendKey(
                    acr_pg__decode_i32_be(buf, bstart),
                    acr_pg__decode_i32_be(buf, al_wrap((bstart + 4)))
                )
            )
    elif al_num_eq(tag, 90):
        if (not al_num_eq(blen, 1)):
            return err("protocol: ReadyForQuery must be 1 byte")
        else:
            st = al_at(buf, bstart)
            if (al_num_eq(st, 73) or al_num_eq(st, 84) or al_num_eq(st, 69)):
                return ok(AcrPg__PgReadyForQuery(st))
            else:
                return err("protocol: invalid ReadyForQuery transaction status")
    elif al_num_eq(tag, 84):
        return acr_pg__decode_pg_counted(blen, buf, bstart, bend, "RowDescription", acr_pg__decode_row_desc_cols, acr_pg__pgrowdesc)
    elif al_num_eq(tag, 68):
        return acr_pg__decode_pg_counted(blen, buf, bstart, bend, "DataRow", acr_pg__decode_data_row_fields, acr_pg__pgdatarow)
    elif al_num_eq(tag, 67):
        if (bstart >= bend):
            return err("protocol: missing NUL terminator in Postgres string")
        else:
            nul = bytes_find_byte(buf, bstart, 0)
            if ((nul < 0) or (nul >= bend)):
                return err("protocol: unterminated C-string in Postgres message")
            elif al_num_eq(al_wrap((nul + 1)), bend):
                return ok(AcrPg__PgCmdComplete(al_sub(buf, bstart, nul)))
            else:
                return err("protocol: trailing bytes in CommandComplete")
    elif al_num_eq(tag, 73):
        if al_num_eq(blen, 0):
            return ok(AcrPg__PgEmptyQuery())
        else:
            return err("protocol: EmptyQueryResponse must be empty")
    elif al_num_eq(tag, 69):
        return acr_pg__let_ok((fs(acr_pg__decode_err_fields(buf, bstart, bend, 0, None)))(), ok(AcrPg__PgErrorResp(fs)))
    elif al_num_eq(tag, 78):
        return acr_pg__let_ok((fs(acr_pg__decode_err_fields(buf, bstart, bend, 0, None)))(), ok(AcrPg__PgNoticeResp(fs)))
    else:
        return ok(AcrPg__PgUnknown(tag, al_sub(buf, bstart, bend)))

# Decode one PostgreSQL backend wire frame starting at pos, enforcing the 16 MiB message bound.
# Bounds are written as `pos > n - k` so an extreme pos can never wrap the 61-bit fixnum sum.
def acr_pg__pg_decode_msg_at(buf: str, pos: int) -> Result[tuple[AcrPg__PgMsg, int], str]:
    n = al_len(buf)
    if (pos < 0):
        return err("protocol: negative decode offset")
    elif (pos > al_wrap((n - 5))):
        return err("incomplete: awaiting 5-byte Postgres header")
    else:
        tag = al_at(buf, pos)
        mlen = acr_pg__decode_i32_be(buf, al_wrap((pos + 1)))
        if (mlen < 4):
            return err("limit: Postgres message length < 4")
        elif (mlen > 16777216):
            return err("limit: Postgres message length exceeds 16 MiB")
        elif (mlen > al_wrap((n - al_wrap((pos + 1))))):
            return err("incomplete: awaiting Postgres message payload")
        else:
            bstart = al_wrap((pos + 5))
            bend = al_wrap((al_wrap((pos + 1)) + mlen))
            return acr_pg__let_ok((msg(acr_pg__decode_pg_body(tag, buf, bstart, bend)))(), ok(cons(msg, bend)))

# Decode a single PostgreSQL backend wire message starting at offset 0.
def acr_pg__pg_decode_msg(buf: str) -> Result[AcrPg__PgMsg, str]:
    return acr_pg__let_ok((p(acr_pg__pg_decode_msg_at(buf, 0)))(), ok(head(p)))

# Find the first field value matching byte code in an ErrorResponse field list.
# local
def acr_pg__find_err_field(fields: list[tuple[int, str]], code: int) -> str | None:
    if (fields is None):
        return None
    else:
        kv = head(fields)
        if al_num_eq(head(kv), code):
            return tail(kv)
        else:
            return acr_pg__find_err_field(tail(fields), code)

# Format a PostgreSQL ErrorResponse field list into a human-readable diagnostic string, falling back
# to the non-localized 'V' severity field when localized 'S' is absent.
def acr_pg__pg_error_message(fields: list[tuple[int, str]]) -> str:
    sev_s = acr_pg__find_err_field(fields, 83)
    sev = (acr_pg__find_err_field(fields, 86) if (sev_s is None) else sev_s)
    sqlstate = acr_pg__find_err_field(fields, 67)
    msg = acr_pg__find_err_field(fields, 77)
    return (("ERROR" if (sev is None) else sev) + ("" if (sqlstate is None) else (" [" + sqlstate + "]")) + ": " + ("unknown Postgres error" if (msg is None) else msg))

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_pg____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
# local
# !caps: (!io !actors)
def acr_pg__fresh_ref() -> int:
    r = ref.acr_make_ref()
    if (r is None):
        return sys_time_ns()
    else:
        return r

# Return t iff err starts with "incomplete:" (indicating more socket bytes are needed).
# local
def acr_pg__err_incomplete_p(err: str) -> bool:
    return string_eq_at(err, 0, "incomplete:")

# Monotonic deadline in nanoseconds timeout-ms from now.
# local
# !caps: !io
def acr_pg__deadline_after(timeout_ms: int) -> int:
    return al_wrap((sys_time_ns() + al_wrap((timeout_ms * 1000000))))

# Milliseconds left before deadline (rounded up), or 0 once it has passed.
# local
# !caps: !io
def acr_pg__remaining_ms(deadline: int) -> int:
    left = al_wrap((deadline - sys_time_ns()))
    if (left <= 0):
        return 0
    else:
        return al_wrap((al_wrap((left // 1000000)) + 1))

# Write all bytes of data to fd before deadline.
# local
# !caps: !io
def acr_pg__tcp_write_all(fd: int, data: str, deadline: int) -> bool:
    tmo = acr_pg__remaining_ms(deadline)
    if (tmo <= 0):
        return None
    else:
        w = net.acr_tcp_write_opt(fd, data, tmo)
        return (al_bool((not (w is None))) and al_bool(al_num_eq(w, al_len(data))))

# Encode a fallible frontend message and write it before deadline, returning nil on any failure.
# local
# !caps: !io
def acr_pg__write_msg(fd: int, msg: Result[str, str], deadline: int) -> bool:
    __xar_m = msg
    if False:
        return None
    elif False:
        return acr_pg__tcp_write_all(fd, wire, deadline)
    else:
        return None

# Join a newest-first chunk list into one buffer with a single copy.
# local
def acr_pg__join_chunks(chunks: list[str]) -> str:
    if (tail(chunks) is None):
        return head(chunks)
    else:
        return bytes_concat(reverse(chunks))

# Total bytes buf must reach before its leading frame can decode: the 5-byte header, then the exact
# frame size the header declares.
# local
def acr_pg__pg_need(buf: str) -> int:
    n = al_len(buf)
    if (n < 5):
        return 5
    else:
        mlen = acr_pg__decode_i32_be(buf, 1)
        if ((mlen < 4) or (mlen > 16777216)):
            return al_wrap((n + 1))
        else:
            return al_wrap((1 + mlen))

# Accumulate socket chunks without re-copying until total reaches need, then join once and decode.
# local
# !caps: !io
def acr_pg__pg_fill(fd: int, chunks: list[str], total: int, need: int, deadline: int) -> Result[tuple[AcrPg__PgMsg, tuple[str, int]], str]:
    if (total >= need):
        return acr_pg__read_one_pg_msg(fd, cons(acr_pg__join_chunks(chunks), 0), deadline)
    else:
        tmo = acr_pg__remaining_ms(deadline)
        if (tmo <= 0):
            return err("io: Postgres request deadline exceeded")
        else:
            chunk = net.acr_tcp_read_opt(fd, 65536, tmo)
            if (chunk is None):
                return err("io: TCP read timeout or error")
            elif al_num_eq(al_len(chunk), 0):
                return err("io: unexpected EOF from Postgres server")
            else:
                return acr_pg__pg_fill(fd, cons(chunk, chunks), al_wrap((total + al_len(chunk))), need, deadline)

# Read one complete PostgreSQL backend message at cursor cur (buffer . offset). Buffered messages
# decode in place without copying; otherwise the unread tail is compacted once and more is read.
# local
# !caps: !io
def acr_pg__read_one_pg_msg(fd: int, cur: tuple[str, int], deadline: int) -> Result[tuple[AcrPg__PgMsg, tuple[str, int]], str]:
    buf = cur[0]
    pos = cur[1]
    __xar_m = acr_pg__pg_decode_msg_at(buf, pos)
    if False:
        return ok(cons(head(p), cons(buf, tail(p))))
    elif False:
        if al_truthy(acr_pg__err_incomplete_p(e)):
            rest = (buf if al_num_eq(pos, 0) else al_sub(buf, pos, al_len(buf)))
            return acr_pg__pg_fill(fd, [rest], al_len(rest), acr_pg__pg_need(rest), deadline)
        else:
            return err(e)
    else:
        return None

# Compact a cursor to its unread tail, copying at most once per request.
# local
def acr_pg__cur_rest(cur: tuple[str, int]) -> str:
    buf = cur[0]
    pos = cur[1]
    if al_num_eq(pos, 0):
        return buf
    elif (pos >= al_len(buf)):
        return ""
    else:
        return al_sub(buf, pos, al_len(buf))

# Drive the PostgreSQL v3.0 startup and authentication loop until ReadyForQuery. auth-st is 0 before
# any challenge, 1 after answering the single permitted challenge, and 2 after AuthenticationOk;
# ReadyForQuery, ParameterStatus, and BackendKeyData are accepted only once authenticated, and the
# loop fails closed after PG-MAX-STARTUP-MSGS messages.
# local
# !caps: !io
def acr_pg__pg_startup_loop(fd: int, cur: tuple[str, int], user: str, password: str, deadline: int, bpid: int, bsec: int, params: list[tuple[str, str]], steps: int, auth_st: int) -> Result[AcrPg__PgStartupState, str]:
    __xar_m = (
    err("limit: Postgres startup exceeded 4096 messages")
    if (steps >= 4096)
    else acr_pg__read_one_pg_msg(fd, cur, deadline)
)
    if False:
        return err(e)
    elif False:
        msg = head(p)
        nbuf = tail(p)
        next = al_wrap((steps + 1))
        match msg:
            case AcrPg__PgAuthOk():
                if al_num_eq(auth_st, 2):
                    return err("protocol: duplicate AuthenticationOk")
                else:
                    return acr_pg__pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 2)
            case AcrPg__PgAuthCleartext():
                if (not al_num_eq(auth_st, 0)):
                    return err("auth: repeated or post-authentication challenge rejected")
                elif (not al_truthy(acr_pg__write_msg(fd, acr_pg__pg_encode_password(password), deadline))):
                    return err("io: failed sending cleartext PasswordMessage")
                else:
                    return acr_pg__pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1)
            case AcrPg__PgAuthMD5(salt):
                if (not al_num_eq(auth_st, 0)):
                    return err("auth: repeated or post-authentication challenge rejected")
                elif (not al_truthy(acr_pg__write_msg(fd, acr_pg__pg_encode_password(acr_pg__pg_md5_password(user, password, salt)), deadline))):
                    return err("io: failed sending MD5 PasswordMessage")
                else:
                    return acr_pg__pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1)
            case AcrPg__PgAuthUnsupported(code):
                return err(("auth: unsupported Postgres auth method " + str(code)))
            case AcrPg__PgParamStatus(k, v):
                if al_num_eq(auth_st, 2):
                    return acr_pg__pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, cons(cons(k, v), params), next, auth_st)
                else:
                    return err("protocol: ParameterStatus before AuthenticationOk")
            case AcrPg__PgBackendKey(pid, sec):
                if al_num_eq(auth_st, 2):
                    return acr_pg__pg_startup_loop(fd, nbuf, user, password, deadline, pid, sec, params, next, auth_st)
                else:
                    return err("protocol: BackendKeyData before AuthenticationOk")
            case AcrPg__PgErrorResp(fs):
                return err(acr_pg__pg_error_message(fs))
            case AcrPg__PgNoticeResp(_):
                return acr_pg__pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, auth_st)
            case AcrPg__PgReadyForQuery(_):
                if al_num_eq(auth_st, 2):
                    return ok(acr_pg__make_pgstartupstate(bpid, bsec, reverse(params), acr_pg__cur_rest(nbuf)))
                else:
                    return err("auth: ReadyForQuery before AuthenticationOk")
            case AcrPg__PgUnknown(utag, _):
                if al_num_eq(utag, 118):
                    return acr_pg__pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, auth_st)
                else:
                    return err("protocol: unexpected backend message during Postgres startup")
            case _:
                return err("protocol: unexpected backend message during Postgres startup")
    else:
        return None

# Sum the payload bytes of one DataRow (SQL NULL counts as 0) plus 16 bytes per-field overhead.
# local
def acr_pg__row_bytes(fs: list[str | None], acc: int) -> int:
    if (fs is None):
        return acc
    else:
        f = head(fs)
        return acr_pg__row_bytes(tail(fs), al_wrap((acc + al_wrap((16 + (0 if (f is None) else al_len(f)))))))

# Collect RowDescription, DataRow*, CommandComplete, and ErrorResponse until ReadyForQuery.
# Rows of a multi-statement query are concatenated (cols and tag come from the last statement).
# Each DataRow must match the active RowDescription column count. Results are bounded by PG-MAX-ROWS,
# PG-MAX-RESULT-BYTES, and PG-MAX-QUERY-MSGS. One CopyIn/CopyBoth request is refused with CopyFail;
# CopyOut, stray CopyData/CopyDone, or repeated CopyIn fail closed.
# local
# !caps: !io
def acr_pg__pg_query_loop(fd: int, cur: tuple[str, int], deadline: int, cols: list[AcrPg__PgColDesc], has_rd: bool, ncols: int, rows: list[list[str | None]], nrows: int, nbytes: int, tag: str, err_msg: str | None, steps: int, copy_failed: bool) -> Result[tuple[Result[AcrPg__PgQueryResult, str], tuple[str, int]], str]:
    __xar_m = (
    err("limit: Postgres query exceeded 65536 non-DataRow messages")
    if (steps >= 65536)
    else acr_pg__read_one_pg_msg(fd, cur, deadline)
)
    if False:
        if (err_msg is None):
            return err(e)
        else:
            return err((err_msg + " (connection lost: " + e + ")"))
    elif False:
        msg = head(p)
        nbuf = tail(p)
        next = al_wrap((steps + 1))
        match msg:
            case AcrPg__PgRowDesc(cs):
                return acr_pg__pg_query_loop(fd, nbuf, deadline, cs, True, al_len(cs), rows, nrows, nbytes, tag, err_msg, next, copy_failed)
            case AcrPg__PgDataRow(fs):
                nb = acr_pg__row_bytes(fs, nbytes)
                if ((not al_truthy(has_rd)) or (not al_num_eq(al_len(fs), ncols))):
                    return err("protocol: DataRow column count does not match RowDescription")
                elif (nrows >= 100000):
                    return err("limit: Postgres query result exceeded 100000 rows")
                elif (nb > 67108864):
                    return err("limit: Postgres query result exceeded 64 MiB")
                else:
                    return acr_pg__pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, cons(fs, rows), al_wrap((nrows + 1)), nb, tag, err_msg, steps, copy_failed)
            case AcrPg__PgCmdComplete(ctag):
                return acr_pg__pg_query_loop(fd, nbuf, deadline, cols, None, 0, rows, nrows, nbytes, ctag, err_msg, next, copy_failed)
            case AcrPg__PgEmptyQuery():
                return acr_pg__pg_query_loop(fd, nbuf, deadline, cols, None, 0, rows, nrows, nbytes, "", err_msg, next, copy_failed)
            case AcrPg__PgErrorResp(fs):
                first_err = (acr_pg__pg_error_message(fs) if (err_msg is None) else err_msg)
                return acr_pg__pg_query_loop(fd, nbuf, deadline, cols, None, 0, rows, nrows, nbytes, tag, first_err, next, copy_failed)
            case AcrPg__PgReadyForQuery(_):
                if (not (err_msg is None)):
                    return ok(cons(err(err_msg), nbuf))
                else:
                    return ok(cons(ok(acr_pg__make_pgqueryresult(cols, reverse(rows), tag)), nbuf))
            case AcrPg__PgUnknown(utag, _):
                if (al_num_eq(utag, 71) or al_num_eq(utag, 87)):
                    if al_truthy(copy_failed):
                        return err("protocol: repeated CopyInResponse after CopyFail")
                    elif al_truthy(acr_pg__write_msg(fd, acr_pg__pg_encode_copy_fail("COPY is not supported by acr_pg"), deadline)):
                        return acr_pg__pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, rows, nrows, nbytes, tag, err_msg, next, True)
                    else:
                        return err("io: failed sending CopyFail")
                elif al_num_eq(utag, 72):
                    return err("protocol: COPY TO STDOUT (CopyOutResponse) is not supported by acr_pg")
                elif (al_num_eq(utag, 100) or al_num_eq(utag, 99)):
                    return err("protocol: unexpected CopyData/CopyDone outside COPY")
                else:
                    return acr_pg__pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, rows, nrows, nbytes, tag, err_msg, next, copy_failed)
            case _:
                return acr_pg__pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, rows, nrows, nbytes, tag, err_msg, next, copy_failed)
    else:
        return None

# Tail-recursive Wave-T9A connection actor serializing PostgreSQL queries and socket lifetime.
# Each query runs against one monotonic deadline of timeout-ms covering its write and all reads.
# local
# !caps: (!io !actors)
def acr_pg__pg_conn_loop(fd: int, buf: str, timeout_ms: int, closed: bool) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrPg__PgReqQuery(reply, ref_2, sql):
            if al_truthy(closed):
                send(reply, AcrPg__PgQueryReply(ref_2, err("io: Postgres connection closed")))
                return acr_pg__pg_conn_loop(fd, buf, timeout_ms, True)
            else:
                __xar_m = acr_pg__pg_encode_query(sql)
                if False:
                    send(reply, AcrPg__PgQueryReply(ref_2, err(e)))
                    return acr_pg__pg_conn_loop(fd, buf, timeout_ms, None)
                elif False:
                    deadline = acr_pg__deadline_after(timeout_ms)
                    if (not al_truthy(acr_pg__tcp_write_all(fd, wbytes, deadline))):
                        net.acr_tcp_close(fd)
                        send(reply, AcrPg__PgQueryReply(ref_2, err("io: failed writing Query message")))
                        return acr_pg__pg_conn_loop(fd, "", timeout_ms, True)
                    else:
                        __xar_m_2 = acr_pg__pg_query_loop(fd, cons(buf, 0), deadline, None, None, 0, None, 0, 0, "", None, 0, None)
                        if False:
                            send(reply, AcrPg__PgQueryReply(ref_2, head(p)))
                            return acr_pg__pg_conn_loop(fd, acr_pg__cur_rest(tail(p)), timeout_ms, None)
                        elif False:
                            net.acr_tcp_close(fd)
                            send(reply, AcrPg__PgQueryReply(ref_2, err(e)))
                            return acr_pg__pg_conn_loop(fd, "", timeout_ms, True)
                        else:
                            return None
                else:
                    return None
        case AcrPg__PgReqClose(reply, ref_2):
            if (not al_truthy(closed)):
                acr_pg__tcp_write_all(fd, acr_pg__pg_encode_terminate(), acr_pg__deadline_after(timeout_ms))
                net.acr_tcp_close(fd)
            send(reply, AcrPg__PgCloseReply(ref_2, True))
            return sym("closed")

# Return t iff res is an Err.
# local
def acr_pg__is_err_p(res: Result[str, str]) -> bool:
    __xar_m = res
    if False:
        return True
    elif False:
        return None
    else:
        return None

# Connect to a PostgreSQL v3.0 server, complete authentication, and spawn a connection actor.
# timeout-ms (1..PG-MAX-TIMEOUT-MS) bounds the whole handshake and later each query end to end.
# !caps: (!io !actors)
def acr_pg__pg_connect(host: str, port: int, user: str, password: str, database: str, timeout_ms: int) -> Result[AcrPg__PgConn, str]:
    startup = acr_pg__pg_encode_startup(user, database, None)
    if ((timeout_ms < 1) or (timeout_ms > 3600000)):
        return err("io: Postgres timeout-ms must be in 1..3600000")
    elif al_truthy(acr_pg__has_nul(password)):
        return err("protocol: NUL byte in Postgres password")
    elif al_truthy(acr_pg__is_err_p(startup)):
        __xar_m = startup
        if False:
            return err(e)
        elif False:
            return err("protocol: invalid StartupMessage")
        else:
            return None
    else:
        deadline = acr_pg__deadline_after(timeout_ms)
        fd = net.acr_tcp_connect_opt(host, port, timeout_ms)
        if (fd is None):
            return err("io: failed to connect to Postgres server")
        elif (not al_truthy(acr_pg__write_msg(fd, startup, deadline))):
            net.acr_tcp_close(fd)
            return err("io: failed sending Postgres StartupMessage")
        else:
            __xar_m = acr_pg__pg_startup_loop(fd, cons("", 0), user, password, deadline, 0, 0, None, 0, 0)
            if False:
                net.acr_tcp_close(fd)
                return err(e)
            elif False:
                actor = spawn((lambda : acr_pg__pg_conn_loop(fd, acr_pg__pgstartupstate_buf(st), timeout_ms, None)), None)
                return ok(
                    acr_pg__make_pgconn(
                        actor,
                        acr_pg__pgstartupstate_pid(st),
                        acr_pg__pgstartupstate_secret(st),
                        acr_pg__pgstartupstate_params(st),
                        timeout_ms
                    )
                )
            else:
                return None

# Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
# local
def acr_pg__reply_wait_ms(conn: AcrPg__PgConn) -> int:
    return al_wrap((al_wrap((2 * acr_pg__pgconn_timeout_ms(conn))) + 1000))

# Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
# local
# !caps: !actors
def acr_pg__drain_pg_replies() -> bool:
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            True
                            if isinstance(__xar_m, AcrPg__PgQueryReply)
                            else (True if isinstance(__xar_m, AcrPg__PgCloseReply) else None)
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(0))
    if al_truthy(got):
        return acr_pg__drain_pg_replies()
    else:
        return True

# Await PgQueryReply matching ref from actor up to rem ms, probing actor liveness on exponential slices
# (25..250 ms) so a dead connection actor never hangs callers until 2 * timeout-ms + 1000.
# local
# !caps: !actors
def acr_pg__await_pg_query(actor: Pid[AcrPg__PgConnMsg], ref: int, slice: int, rem: int, dead_val: Result[AcrPg__PgQueryResult, str], timeout_val: Result[AcrPg__PgQueryResult, str]) -> Result[AcrPg__PgQueryResult, str]:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                cons(None, timeout_val)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r, val: cons(True, val))(__xar_m.ref, __xar_m.res)
                            if (isinstance(__xar_m, AcrPg__PgQueryReply) and (lambda r, val: al_num_eq(r, ref))(__xar_m.ref, __xar_m.res))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return timeout_val
    elif al_truthy(acr_pg____acr_rt_pid_alive(actor)):
        return acr_pg__await_pg_query(actor, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)), dead_val, timeout_val)
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return dead_val
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrPg__PgQueryReply(r, val) if al_num_eq(r, ref):
                    return val

# Execute a simple SQL query on conn and return (Ok PgQueryResult) or (Err message).
# !caps: (!io !actors)
def acr_pg__pg_query(conn: AcrPg__PgConn, sql: str) -> Result[AcrPg__PgQueryResult, str]:
    if al_truthy(acr_pg__has_nul(sql)):
        return err("protocol: NUL byte in Postgres simple-query SQL")
    elif (al_len(sql) > 16777211):
        return err("limit: Postgres message body exceeds 16 MiB")
    else:
        return acr_pg__pg_conn_rpc(conn, acr_pg__pgreqquery, sql(), acr_pg__await_pg_query, err("io: Postgres connection closed"), err("io: pg-query actor reply timeout"))

# Send PostgreSQL Terminate ('X'), close the TCP socket, stop the connection actor, and consume
# its DOWN so subsequent operations observe the closed actor immediately with zero stale mail.
# !caps: (!io !actors)
def acr_pg__pg_close(conn: AcrPg__PgConn) -> bool:
    actor = acr_pg__pgconn_actor(conn)
    if (not al_truthy(acr_pg____acr_rt_pid_alive(actor))):
        return None
    else:
        acr_pg__drain_pg_replies()
        ref_2 = acr_pg__fresh_ref()
        wait = acr_pg__reply_wait_ms(conn)
        monitor(actor)
        send(actor, AcrPg__PgReqClose(self(), ref_2))
        __xar_msg = recv_timeout(wait)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrPg__PgCloseReply(r, ok) if al_num_eq(r, ref_2):
                    __xar_msg_2 = recv_timeout(2000)  # recv-match
                    if __xar_msg_2 is None:
                        None
                    else:
                        __xar_m_2 = __xar_msg_2[1]
                        match __xar_m_2:
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, actor)):
                                True
                    return ok
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, actor)):
                    return None

