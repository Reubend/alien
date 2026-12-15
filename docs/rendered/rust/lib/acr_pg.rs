// [Alien pure view (rust) | 94 fns, 7 structs | 16 effectful]
// effects: spawn=1
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_pg {
    // export: pg-protocol-v3, pg-max-msg-len, pg-max-cols, pg-max-rows, pg-max-result-bytes, pg-max-startup-msgs, pg-max-query-msgs, pg-max-startup-len, pg-max-err-fields, pg-max-timeout-ms, pgcoldesc, make-pgcoldesc, pgcoldesc-p, pgcoldesc-name, pgcoldesc-table-oid, pgcoldesc-attr-num, pgcoldesc-type-oid, pgcoldesc-type-size, pgcoldesc-type-mod, pgcoldesc-fmt-code, pgmsg, pgauthok, pgauthcleartext, pgauthmd5, pgauthunsupported, pgparamstatus, pgbackendkey, pgreadyforquery, pgrowdesc, pgdatarow, pgcmdcomplete, pgemptyquery, pgerrorresp, pgnoticeresp, pgunknown, pgqueryresult, make-pgqueryresult, pgqueryresult-p, pgqueryresult-cols, pgqueryresult-rows, pgqueryresult-command-tag, pgconn, make-pgconn, pgconn-p, pgconn-actor, pgconn-backend-pid, pgconn-backend-secret, pgconn-params, pgconn-timeout-ms, pgconnmsg, pgreqquery, pgreqclose, pgconnreply, pgqueryreply, pgclosereply, pg-md5-hex, pg-md5-password, pg-error-message, pg-encode-startup, pg-encode-password, pg-encode-query, pg-encode-terminate, pg-encode-copy-fail, pg-encode-auth-ok, pg-encode-auth-cleartext, pg-encode-auth-md5, pg-encode-param-status, pg-encode-backend-key, pg-encode-ready, pg-encode-row-desc, pg-encode-data-row, pg-encode-cmd-complete, pg-encode-error, pg-decode-msg-at, pg-decode-msg, pg-connect, pg-query, pg-close

    use acr_net as net;

    use acr_ref as ref_;

    use result::*;

    /// PostgreSQL v3.0 protocol version number (3 << 16 = 196608).
    pub fn pg_protocol_v3() -> i64 {
        196608
    }

    /// Maximum wire message length accepted (16 MiB, including the 4-byte length field).
    pub fn pg_max_msg_len() -> i64 {
        16777216
    }

    /// Maximum number of columns accepted in RowDescription or DataRow.
    pub fn pg_max_cols() -> i64 {
        4096
    }

    /// Maximum number of rows buffered in a single simple-query result.
    pub fn pg_max_rows() -> i64 {
        100000
    }

    /// Maximum DataRow payload bytes buffered in a single simple-query result (64 MiB).
    pub fn pg_max_result_bytes() -> i64 {
        67108864
    }

    /// Maximum backend messages accepted during startup before ReadyForQuery.
    pub fn pg_max_startup_msgs() -> i64 {
        4096
    }

    /// Maximum non-DataRow backend messages accepted while one simple query awaits ReadyForQuery.
    pub fn pg_max_query_msgs() -> i64 {
        65536
    }

    /// Maximum StartupMessage length (the PostgreSQL server's own MAX_STARTUP_PACKET_LENGTH).
    pub fn pg_max_startup_len() -> i64 {
        10000
    }

    /// Maximum field pairs accepted in a single ErrorResponse or NoticeResponse message.
    pub fn pg_max_err_fields() -> i64 {
        256
    }

    /// Largest accepted per-request timeout-ms for PostgreSQL connections (1 hour); timeouts must be >= 1.
    pub fn pg_max_timeout_ms() -> i64 {
        3600000
    }

    /// Metadata describing one column from a PostgreSQL RowDescription message.
    pub struct PgColDesc {
        pub name: String,
        pub table_oid: i64,
        pub attr_num: i64,
        pub type_oid: i64,
        pub type_size: i64,
        pub type_mod: i64,
        pub fmt_code: i64,
    }

    pub fn make_pgcoldesc(name: String, table_oid: i64, attr_num: i64, type_oid: i64, type_size: i64, type_mod: i64, fmt_code: i64) -> PgColDesc {
        PgColDesc { name, table_oid, attr_num, type_oid, type_size, type_mod, fmt_code }
    }

    /// Decoded PostgreSQL v3.0 backend wire message.
    #[derive(Debug, Clone, PartialEq)]
    pub enum PgMsg {
        PgAuthOk,
        PgAuthCleartext,
        PgAuthMD5(String),
        PgAuthUnsupported(i64),
        PgParamStatus(String, String),
        PgBackendKey(i64, i64),
        PgReadyForQuery(i64),
        PgRowDesc(Vec<PgColDesc>),
        PgDataRow(Vec<Option<String>>),
        PgCmdComplete(String),
        PgEmptyQuery,
        PgErrorResp(Vec<(i64, String)>),
        PgNoticeResp(Vec<(i64, String)>),
        PgUnknown(i64, String),
    }

    /// Result of a PostgreSQL simple query containing columns, rows (nil = SQL NULL), and command tag.
    pub struct PgQueryResult {
        pub cols: Vec<PgColDesc>,
        pub rows: Vec<Vec<Option<String>>>,
        pub command_tag: String,
    }

    pub fn make_pgqueryresult(cols: Vec<PgColDesc>, rows: Vec<Vec<Option<String>>>, command_tag: String) -> PgQueryResult {
        PgQueryResult { cols, rows, command_tag }
    }

    /// Typed request protocol sent to a PostgreSQL connection actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum PgConnMsg {
        PgReqQuery(Pid<PgConnReply>, i64, String),
        PgReqClose(Pid<PgConnReply>, i64),
    }

    /// Typed response protocol returned by a PostgreSQL connection actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum PgConnReply {
        PgQueryReply(i64, Result<PgQueryResult, String>),
        PgCloseReply(i64, bool),
    }

    /// Live PostgreSQL connection handle wrapping its typed actor, startup session metadata, and the
    /// per-request timeout bounding each query end to end.
    pub struct PgConn {
        pub actor: Pid<PgConnMsg>,
        pub backend_pid: i64,
        pub backend_secret: i64,
        pub params: Vec<(String, String)>,
        pub timeout_ms: i64,
    }

    pub fn make_pgconn(actor: Pid<PgConnMsg>, backend_pid: i64, backend_secret: i64, params: Vec<(String, String)>, timeout_ms: i64) -> PgConn {
        PgConn { actor, backend_pid, backend_secret, params, timeout_ms }
    }

    /// Internal startup state accumulated between authentication and ReadyForQuery.
    pub struct PgStartupState {
        pub pid: i64,
        pub secret: i64,
        pub params: Vec<(String, String)>,
        pub buf: String,
    }

    pub fn make_pgstartupstate(pid: i64, secret: i64, params: Vec<(String, String)>, buf: String) -> PgStartupState {
        PgStartupState { pid, secret, params, buf }
    }

    /// Mask an integer to unsigned 32-bit range (0 .. 4294967295).
    // local
    fn u32(x: i64) -> i64 {
        (x & 4294967295)
    }

    /// Wrapping unsigned 32-bit addition.
    // local
    fn u32_plus_(a: i64, b: i64) -> i64 {
        u32(al_wrap((a + b)))
    }

    /// Unsigned 32-bit left rotation by n bits (1 <= n <= 31).
    // local
    fn u32_rotl(v: i64, n: i64) -> i64 {
        u32((al_wrap((v << (n & 63))) | (u32(v) >> (al_wrap((32 - n)) & 63))))
    }

    /// Encode an integer as 2 big-endian bytes via a single bytes-u32 slice.
    // local
    fn encode_i16_be(v: i64) -> String {
        (&(bytes_u32((((v >> 8) & 255) | al_wrap(((v & 255) << 8)))))[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }

    /// Encode an integer as 4 big-endian bytes in one allocation via bytes-u32.
    // local
    fn encode_i32_be(v: i64) -> String {
        bytes_u32((((v >> 24) & 255) | (al_wrap((((v >> 16) & 255) << 8)) | (al_wrap((((v >> 8) & 255) << 16)) | al_wrap(((v & 255) << 24))))))
    }

    /// Encode the 5-byte PostgreSQL message header (tag byte + 4-byte BE length) via bytes-u64.
    // local
    fn encode_msg_hdr(tag: i64, mlen: i64) -> String {
        (&(bytes_u64(((tag & 255) | (al_wrap((((mlen >> 24) & 255) << 8)) | (al_wrap((((mlen >> 16) & 255) << 16)) | (al_wrap((((mlen >> 8) & 255) << 24)) | al_wrap(((mlen & 255) << 32))))))))[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }

    /// Decode an unsigned 16-bit big-endian integer at pos.
    // local
    fn decode_u16_be(s: String, pos: i64) -> i64 {
        (al_wrap((al_at(s, pos) << 8)) | al_at(s, al_wrap((pos + 1))))
    }

    /// Decode a signed 16-bit big-endian integer at pos.
    // local
    fn decode_i16_be(s: String, pos: i64) -> i64 {
        let u = decode_u16_be(s, pos);
        if (u >= 32768) {
            al_wrap((u - 65536))
        } else {
            u
        }
    }

    /// Decode an unsigned 32-bit big-endian integer at pos.
    // local
    fn decode_u32_be(s: String, pos: i64) -> i64 {
        (al_wrap((al_at(s, pos) << 24)) | (al_wrap((al_at(s, al_wrap((pos + 1))) << 16)) | (al_wrap((al_at(s, al_wrap((pos + 2))) << 8)) | al_at(s, al_wrap((pos + 3))))))
    }

    /// Decode a signed 32-bit big-endian integer at pos.
    // local
    fn decode_i32_be(s: String, pos: i64) -> i64 {
        let u = decode_u32_be(s, pos);
        if (u >= 2147483648) {
            al_wrap((u - 4294967296))
        } else {
            u
        }
    }

    /// Decode an unsigned 32-bit little-endian integer at pos.
    // local
    fn decode_u32_le(s: String, pos: i64) -> i64 {
        (al_at(s, pos) | (al_wrap((al_at(s, al_wrap((pos + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((pos + 2))) << 16)) | al_wrap((al_at(s, al_wrap((pos + 3))) << 24)))))
    }

    /// Return the 64-entry RFC 1321 MD5 sine constant table.
    // local
    fn md5_k_table() -> Vec<i64> {
        vec![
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
    }

    /// Return the 64-entry RFC 1321 MD5 per-round rotation shift counts.
    // local
    fn md5_s_table() -> Vec<i64> {
        vec![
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
    }

    /// Produce a string of count zero bytes.
    // local
    fn zero_bytes(count: i64, acc: Vec<String>) -> String {
        if (count <= 0) {
            bytes_concat(acc)
        } else {
            zero_bytes(al_wrap((count - 1)), cons(bytes_byte(0), acc))
        }
    }

    /// Pad input bytes per RFC 1321 (0x80 + zeros to 56 mod 64 + 64-bit LE bit length).
    // local
    fn md5_pad(msg: String) -> String {
        let n = msg.len();
        let rem = al_mod(al_wrap((n + 1)), 64);
        let pad_zeros = (if (rem <= 56) { al_wrap((56 - rem)) } else { al_wrap((120 - rem)) });
        let bit_lo = u32(al_wrap((n << 3)));
        let bit_hi = u32((n >> 29));
        bytes_concat(vec![msg, bytes_byte(128), zero_bytes(pad_zeros, None), bytes_u32(bit_lo), bytes_u32(bit_hi)])
    }

    /// Execute the 64 MD5 compression rounds on one 64-byte block at block-off.
    // local
    fn md5_rounds(blk: String, off: i64, ktab: Vec<i64>, stab: Vec<i64>, i: i64, a: i64, b: i64, c: i64, d: i64) -> (i64, i64, i64, i64) {
        if (i == 64) {
            vec![a, b, c, d]
        } else {
            let f = (if (i < 16) { u32(((b & c) | ((b ^ 4294967295) & d))) } else { (if (i < 32) { u32(((d & b) | ((d ^ 4294967295) & c))) } else { (if (i < 48) { u32((b ^ (c ^ d))) } else { u32((c ^ (b | (d ^ 4294967295)))) }) }) });
            let g = (if (i < 16) { i } else { (if (i < 32) { al_mod(al_wrap((al_wrap((5 * i)) + 1)), 16) } else { (if (i < 48) { al_mod(al_wrap((al_wrap((3 * i)) + 5)), 16) } else { al_mod(al_wrap((7 * i)), 16) }) }) });
            let mg = decode_u32_le(blk, al_wrap((off + al_wrap((g * 4)))));
            let ki = al_vec_ref(ktab, i);
            let si = al_vec_ref(stab, i);
            let tmp = u32_plus_(a, u32_plus_(f, u32_plus_(ki, mg)));
            let nb = u32_plus_(b, u32_rotl(tmp, si));
            md5_rounds(blk, off, ktab, stab, al_wrap((i + 1)), d, nb, b, c)
        }
    }

    /// Process all 64-byte blocks of the padded message sequentially.
    // local
    fn md5_blocks(padded: String, n: i64, off: i64, ktab: Vec<i64>, stab: Vec<i64>, a: i64, b: i64, c: i64, d: i64) -> (i64, i64, i64, i64) {
        if (off >= n) {
            vec![a, b, c, d]
        } else {
            let r = md5_rounds(padded, off, ktab, stab, 0, a, b, c, d);
            let na = u32_plus_(a, al_at(r, 0));
            let nb = u32_plus_(b, al_at(r, 1));
            let nc = u32_plus_(c, al_at(r, 2));
            let nd = u32_plus_(d, al_at(r, 3));
            md5_blocks(padded, n, al_wrap((off + 64)), ktab, stab, na, nb, nc, nd)
        }
    }

    /// Convert a 4-bit nibble (0..15) to its lowercase ASCII hex character.
    // local
    fn hex_nibble(v: i64) -> String {
        bytes_byte((if (v < 10) { al_wrap((48 + v)) } else { al_wrap((87 + v)) }))
    }

    /// Convert a byte string to lowercase hexadecimal.
    // local
    fn bytes_to_hex_loop(s: String, n: i64, i: i64, acc: Vec<String>) -> String {
        if (i == n) {
            bytes_concat(reverse(acc))
        } else {
            let b = al_at(s, i);
            bytes_to_hex_loop(s, n, al_wrap((i + 1)), cons(hex_nibble((b & 15)), cons(hex_nibble((b >> 4)), acc)))
        }
    }

    /// Compute the lowercase 32-character RFC 1321 MD5 hex digest of msg.
    pub fn pg_md5_hex(msg: String) -> String {
        let padded = md5_pad(msg);
        let st = md5_blocks(padded, padded.len(), 0, md5_k_table(), md5_s_table(), 1732584193, 4023233417, 2562383102, 271733878);
        let raw = bytes_concat(
            vec![
                bytes_u32(al_at(st, 0)),
                bytes_u32(al_at(st, 1)),
                bytes_u32(al_at(st, 2)),
                bytes_u32(al_at(st, 3))
            ]
        );
        bytes_to_hex_loop(raw, 16, 0, None)
    }

    /// Compute the PostgreSQL MD5 authentication password string: "md5" + md5(md5(pw + user) + salt).
    pub fn pg_md5_password(user: String, password: String, salt: String) -> String {
        let inner = pg_md5_hex(concat(password, user));
        concat("md5", pg_md5_hex(concat(inner, salt)))
    }

    /// Return t iff s contains a NUL byte (which would truncate or inject C-string wire fields).
    // local
    fn has_nul(s: String) -> bool {
        (bytes_find_byte(s, 0, 0) >= 0)
    }

    /// Return t iff v fits a signed 16-bit wire field.
    // local
    fn i16_p(v: i64) -> bool {
        ((v >= -32768) && (v <= 32767))
    }

    /// Return t iff v fits a signed 32-bit wire field.
    // local
    fn i32_p(v: i64) -> bool {
        ((v >= -2147483648) && (v <= 2147483647))
    }

    /// Return t iff v fits an unsigned 32-bit wire field (PostgreSQL OIDs).
    // local
    fn u32_p(v: i64) -> bool {
        ((v >= 0) && (v <= 4294967295))
    }

    /// Validate extra startup parameters: reject empty keys, NUL bytes, and keys overriding user/database.
    // local
    fn extra_startup_params_ok_p(ps: Vec<(String, String)>, has_db: bool) -> bool {
        if ps.is_none() {
            true
        } else {
            let k = head(head(ps));
            let v = tail(head(ps));
            if ((k.len() == 0) || al_truthy(&(has_nul(k))) || al_truthy(&(has_nul(v)))) {
                None
            } else if (k == "user") {
                None
            } else if (al_truthy(&(has_db)) && (k == "database")) {
                None
            } else {
                extra_startup_params_ok_p(tail(ps), has_db)
            }
        }
    }

    /// Compute exact wire size of startup parameters, stopping early once acc exceeds limit.
    // local
    fn startup_params_size(ps: Vec<(String, String)>, acc: i64, limit: i64) -> i64 {
        if (acc > limit) {
            acc
        } else if ps.is_none() {
            acc
        } else {
            let kv = head(ps);
            let klen = head(kv).len();
            let vlen = tail(kv).len();
            if ((klen > limit) || (vlen > limit)) {
                al_wrap((limit + 1))
            } else {
                startup_params_size(tail(ps), al_wrap((al_wrap((al_wrap((acc + klen)) + vlen)) + 2)), limit)
            }
        }
    }

    /// Encode a list of (key . val) startup parameter pairs as NUL-terminated C-strings.
    // local
    fn encode_startup_params(ps: Vec<(String, String)>, acc: Vec<String>) -> String {
        if ps.is_none() {
            bytes_concat(reverse(acc))
        } else {
            let kv = head(ps);
            encode_startup_params(tail(ps), cons(bytes_byte(0), cons(tail(kv), cons(bytes_byte(0), cons(head(kv), acc)))))
        }
    }

    /// Encode a PostgreSQL v3.0 StartupMessage frame (int32 len + int32 version + params + NUL), failing
    /// closed on an empty user, NUL bytes, empty/override parameter keys, or frames above PG-MAX-STARTUP-LEN.
    pub fn pg_encode_startup(user: String, database: String, params: Vec<(String, String)>) -> Result<String, String> {
        let has_db = (database.len() > 0);
        if (user.len() == 0) {
            err("protocol: empty Postgres user")
        } else if (al_truthy(&(has_nul(user))) || al_truthy(&(has_nul(database)))) {
            err("protocol: NUL byte in Postgres user or database")
        } else if (!(al_truthy(&(extra_startup_params_ok_p(params, has_db))))) {
            err("protocol: invalid, NUL, or reserved key in Postgres startup parameters")
        } else {
            let base = cons(
                cons("user", user),
                (if al_truthy(&(has_db)) { cons(cons("database", database), params) } else { params })
            );
            let total = startup_params_size(base, 9, 10000);
            if (total > 10000) {
                err("limit: Postgres StartupMessage exceeds 10000 bytes")
            } else {
                let pbytes = concat(encode_startup_params(base, None), bytes_byte(0));
                ok(bytes_concat(vec![encode_i32_be(total), encode_i32_be(196608), pbytes]))
            }
        }
    }

    /// Encode a typed PostgreSQL message: tag(1) + int32(4 + len(body)) + body, failing closed when the
    /// frame would exceed PG-MAX-MSG-LEN (so the 32-bit length can never wrap).
    // local
    fn encode_tagged_msg(tag: i64, body: String) -> Result<String, String> {
        let blen = body.len();
        if (blen > 16777212) {
            err("limit: Postgres message body exceeds 16 MiB")
        } else {
            ok(concat(encode_msg_hdr(tag, al_wrap((4 + blen))), body))
        }
    }

    /// Encode a tagged message whose body is one NUL-terminated C-string in a single copy, rejecting embedded NULs.
    // local
    fn encode_cstr_msg(tag: i64, s: String, what: String) -> Result<String, String> {
        let slen = s.len();
        if al_truthy(&(has_nul(s))) {
            err(concat("protocol: NUL byte in Postgres ", what))
        } else if (slen > 16777211) {
            err("limit: Postgres message body exceeds 16 MiB")
        } else {
            ok(concat(encode_msg_hdr(tag, al_wrap((5 + slen))), s, bytes_byte(0)))
        }
    }

    /// Encode a PostgreSQL PasswordMessage ('p') with NUL-terminated secret.
    pub fn pg_encode_password(secret: String) -> Result<String, String> {
        encode_cstr_msg(112, secret, "password")
    }

    /// Encode a PostgreSQL simple Query ('Q') message with NUL-terminated SQL string.
    pub fn pg_encode_query(sql: String) -> Result<String, String> {
        encode_cstr_msg(81, sql, "simple-query SQL")
    }

    /// Encode a PostgreSQL Terminate ('X') message.
    pub fn pg_encode_terminate() -> String {
        encode_msg_hdr(88, 4)
    }

    /// Encode a frontend CopyFail ('f') message refusing a server CopyIn/CopyBoth request.
    pub fn pg_encode_copy_fail(reason: String) -> Result<String, String> {
        encode_cstr_msg(102, reason, "CopyFail reason")
    }

    /// Encode a backend AuthenticationOk ('R', code=0) message.
    pub fn pg_encode_auth_ok() -> String {
        concat(encode_msg_hdr(82, 8), bytes_u32(0))
    }

    /// Encode a backend AuthenticationCleartextPassword ('R', code=3) message.
    pub fn pg_encode_auth_cleartext() -> String {
        concat(encode_msg_hdr(82, 8), encode_i32_be(3))
    }

    /// Encode a backend AuthenticationMD5Password ('R', code=5) message; salt must be exactly 4 bytes.
    pub fn pg_encode_auth_md5(salt: String) -> Result<String, String> {
        if (!(salt.len() == 4)) {
            err("protocol: AuthenticationMD5Password salt must be 4 bytes")
        } else {
            ok(concat(encode_msg_hdr(82, 12), encode_i32_be(5), salt))
        }
    }

    /// Encode a backend ParameterStatus ('S') message, rejecting NULs in name or value.
    pub fn pg_encode_param_status(name: String, val: String) -> Result<String, String> {
        let blen = al_wrap((al_wrap((name.len() + val.len())) + 2));
        if (al_truthy(&(has_nul(name))) || al_truthy(&(has_nul(val)))) {
            err("protocol: NUL byte in Postgres ParameterStatus")
        } else if (blen > 16777212) {
            err("limit: Postgres message body exceeds 16 MiB")
        } else {
            ok(concat(encode_msg_hdr(83, al_wrap((4 + blen))), name, bytes_byte(0), val, bytes_byte(0)))
        }
    }

    /// Encode a backend BackendKeyData ('K') message; pid and secret must fit signed 32 bits.
    pub fn pg_encode_backend_key(pid: i64, secret: i64) -> Result<String, String> {
        if (al_truthy(&(i32_p(pid))) && al_truthy(&(i32_p(secret)))) {
            ok(concat(encode_msg_hdr(75, 12), encode_i32_be(pid), encode_i32_be(secret)))
        } else {
            err("protocol: BackendKeyData pid/secret outside signed 32-bit range")
        }
    }

    /// Encode a backend ReadyForQuery ('Z') message; status must be 73 ('I'), 84 ('T'), or 69 ('E').
    pub fn pg_encode_ready(status: i64) -> Result<String, String> {
        if ((status == 73) || (status == 84) || (status == 69)) {
            ok((&(bytes_u64((90 | (al_wrap((5 << 32)) | al_wrap((status << 40))))))[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            err("protocol: ReadyForQuery status must be I, T, or E")
        }
    }

    /// Validate all column descriptors and compute total RowDescription body bytes (-1 on invalid column, -2 on > 4096 cols).
    // local
    fn col_descs_measure(cols: Vec<PgColDesc>, cnt: i64, blen: i64) -> (i64, i64) {
        if (cnt > 4096) {
            cons(-2, 0)
        } else if cols.is_none() {
            cons(cnt, blen)
        } else {
            let c = head(cols);
            if ((!al_truthy(&(has_nul(pgcoldesc_name(c))))) &&
                al_truthy(&(u32_p(pgcoldesc_table_oid(c)))) &&
                al_truthy(&(i16_p(pgcoldesc_attr_num(c)))) &&
                al_truthy(&(u32_p(pgcoldesc_type_oid(c)))) &&
                al_truthy(&(i16_p(pgcoldesc_type_size(c)))) &&
                al_truthy(&(i32_p(pgcoldesc_type_mod(c)))) &&
                al_truthy(&(i16_p(pgcoldesc_fmt_code(c))))) {
                let nlen = pgcoldesc_name(c).len();
                col_descs_measure(tail(cols), al_wrap((cnt + 1)), if ((blen > 16777212) || (nlen > 16777212)) {
                    16777213
                } else {
                    al_wrap((blen + al_wrap((nlen + 19))))
                })
            } else {
                cons(-1, 0)
            }
        }
    }

    /// Push all PgColDesc wire chunks onto reversed list acc for a single-pass bytes-concat.
    // local
    fn push_col_descs(cols: Vec<PgColDesc>, acc: Vec<String>) -> Vec<String> {
        if cols.is_none() {
            acc
        } else {
            let c = head(cols);
            let toid = pgcoldesc_table_oid(c);
            let anum = pgcoldesc_attr_num(c);
            let tyoid = pgcoldesc_type_oid(c);
            let tsize = pgcoldesc_type_size(c);
            let tmod = pgcoldesc_type_mod(c);
            let fcode = pgcoldesc_fmt_code(c);
            let nul_b = bytes_byte(0);
            push_col_descs(tail(cols), cons(
                encode_i16_be(fcode),
                cons(
                    encode_i32_be(tmod),
                    cons(
                        encode_i16_be(tsize),
                        cons(
                            encode_i32_be(tyoid),
                            cons(encode_i16_be(anum), cons(encode_i32_be(toid), cons(nul_b, cons(pgcoldesc_name(c), acc))))
                        )
                    )
                )
            ))
        }
    }

    /// Encode a backend RowDescription ('T') message with at most PG-MAX-COLS validated columns in one copy.
    pub fn pg_encode_row_desc(cols: Vec<PgColDesc>) -> Result<String, String> {
        let m = col_descs_measure(cols, 0, 2);
        let cnt = head(m);
        let blen = tail(m);
        if (cnt == -2) {
            err("limit: RowDescription exceeds 4096 columns")
        } else if (cnt == -1) {
            err("protocol: invalid RowDescription column descriptor")
        } else if (blen > 16777212) {
            err("limit: Postgres message body exceeds 16 MiB")
        } else {
            ok(bytes_concat(reverse(push_col_descs(cols, cons(encode_i16_be(cnt), vec![encode_msg_hdr(84, al_wrap((4 + blen)))])))))
        }
    }

    /// Count DataRow fields and compute total body byte length in one pass.
    // local
    fn data_row_measure(fields: Vec<Option<String>>, cnt: i64, blen: i64) -> (i64, i64) {
        if (cnt > 4096) {
            cons(-2, 0)
        } else if fields.is_none() {
            cons(cnt, blen)
        } else {
            let f = head(fields);
            let flen = (if f.is_none() { 0 } else { f.len() });
            data_row_measure(tail(fields), al_wrap((cnt + 1)), if ((blen > 16777212) || (flen > 16777212)) {
                16777213
            } else {
                al_wrap((blen + al_wrap((4 + flen))))
            })
        }
    }

    /// Push all DataRow field chunks onto reversed list acc for a single-pass bytes-concat.
    // local
    fn push_row_fields(fields: Vec<Option<String>>, acc: Vec<String>) -> Vec<String> {
        if fields.is_none() {
            acc
        } else {
            let f = head(fields);
            if f.is_none() {
                push_row_fields(tail(fields), cons(bytes_u32(4294967295), acc))
            } else {
                push_row_fields(tail(fields), cons(f, cons(encode_i32_be(f.len()), acc)))
            }
        }
    }

    /// Encode a backend DataRow ('D') message with at most PG-MAX-COLS fields in a single copy.
    pub fn pg_encode_data_row(fields: Vec<Option<String>>) -> Result<String, String> {
        let m = data_row_measure(fields, 0, 2);
        let cnt = head(m);
        let blen = tail(m);
        if (cnt == -2) {
            err("limit: DataRow exceeds 4096 fields")
        } else if (blen > 16777212) {
            err("limit: Postgres message body exceeds 16 MiB")
        } else {
            ok(bytes_concat(reverse(push_row_fields(fields, cons(encode_i16_be(cnt), vec![encode_msg_hdr(68, al_wrap((4 + blen)))])))))
        }
    }

    /// Encode a backend CommandComplete ('C') message.
    pub fn pg_encode_cmd_complete(tag: String) -> Result<String, String> {
        encode_cstr_msg(67, tag, "CommandComplete tag")
    }

    /// Return t iff every error field has a non-zero code byte and a NUL-free value.
    // local
    fn err_fields_ok_p(fields: Vec<(i64, String)>) -> bool {
        if fields.is_none() {
            true
        } else if ((head(head(fields)) < 1) ||
            (head(head(fields)) > 255) ||
            al_truthy(&(has_nul(tail(head(fields)))))) {
            None
        } else {
            err_fields_ok_p(tail(fields))
        }
    }

    /// Compute exact ErrorResponse body byte length, stopping early once acc exceeds limit.
    // local
    fn err_fields_body_size(fields: Vec<(i64, String)>, acc: i64, limit: i64) -> i64 {
        if (acc > limit) {
            acc
        } else if fields.is_none() {
            acc
        } else {
            let vlen = tail(head(fields)).len();
            if (vlen > limit) {
                al_wrap((limit + 1))
            } else {
                err_fields_body_size(tail(fields), al_wrap((al_wrap((acc + 2)) + vlen)), limit)
            }
        }
    }

    /// Encode error/notice field pairs followed by a terminating NUL byte.
    // local
    fn encode_err_fields(fields: Vec<(i64, String)>, acc: Vec<String>) -> String {
        if fields.is_none() {
            bytes_concat(reverse(cons(bytes_byte(0), acc)))
        } else {
            let kv = head(fields);
            encode_err_fields(tail(fields), cons(bytes_byte(0), cons(tail(kv), cons(bytes_byte(head(kv)), acc))))
        }
    }

    /// Encode a backend ErrorResponse ('E') message from at most PG-MAX-ERR-FIELDS (code . text) pairs.
    pub fn pg_encode_error(fields: Vec<(i64, String)>) -> Result<String, String> {
        if (fields.len() > 256) {
            err("limit: ErrorResponse exceeds 256 fields")
        } else if (!al_truthy(&(err_fields_ok_p(fields)))) {
            err("protocol: invalid ErrorResponse field code or NUL in text")
        } else if (err_fields_body_size(fields, 1, 16777212) > 16777212) {
            err("limit: Postgres message body exceeds 16 MiB")
        } else {
            encode_tagged_msg(69, encode_err_fields(fields, None))
        }
    }

    /// Unwrap Result bindings sequentially, short-circuiting immediately on Err.
    // macro
    pub fn let_ok(bnds: Val, body: Val) -> Val {
        let go = (|self_, bs| {
            if bs.is_none() {
                if tail(body).is_none() {
                    head(body)
                } else {
                    cons(sym("progn"), body)
                }
            } else {
                let v = head(head(bs));
                let expr = head(tail(head(bs)));
                vec![
                    sym("match"),
                    expr,
                    vec![vec![sym("err"), sym("__e")], vec![sym("err"), sym("__e")]],
                    vec![vec![sym("ok"), v], self_(self_, tail(bs))]
                ]
            }
        });
        go(go, bnds)
    }

    /// Decode a 2-byte-counted Postgres table payload (RowDescription or DataRow) with 0..4096 bounds.
    // macro
    pub fn decode_pg_counted(blen: Val, buf: Val, bstart: Val, bend: Val, label: Val, dec_fn: Val, ctor: Val) -> Val {
        vec![
            sym("if"),
            vec![sym("fx<"), blen, 2],
            vec![sym("err"), concat("protocol: truncated ", label, " header")],
            vec![
                sym("let"),
                vec![vec![sym("ncols"), vec![sym("decode-i16-be"), buf, bstart]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("fx<"), sym("ncols"), 0], vec![sym("fx>"), sym("ncols"), 4096]],
                    vec![sym("err"), concat("limit: ", label, " column count out of bounds")],
                    vec![
                        sym("let-ok"),
                        vec![vec![sym("items"), vec![dec_fn, buf, vec![sym("fx+"), bstart, 2], bend, sym("ncols"), None]]],
                        vec![sym("ok"), vec![ctor, sym("items")]]
                    ]
                ]
            ]
        ]
    }

    /// Emit a synchronous connection-actor RPC: fast-fail if dead, drain stale replies, send req, await matching ref
    /// via sliced liveness probing (zero leaked monitors) so a mid-RPC actor exit unblocks within 25 ms.
    // macro
    pub fn pg_conn_rpc(conn: Val, req_ctor: Val, req_args: Val, await_fn: Val, dead_val: Val, timeout_val: Val) -> Val {
        vec![
            sym("let"),
            vec![vec![sym("actor"), vec![sym("pgconn-actor"), conn]]],
            vec![
                sym("if"),
                vec![sym("not"), vec![sym("__acr_rt_pid_alive"), sym("actor")]],
                dead_val,
                vec![
                    sym("progn"),
                    vec![sym("drain-pg-replies")],
                    vec![
                        sym("let"),
                        vec![vec![sym("ref"), vec![sym("fresh-ref")]], vec![sym("wait"), vec![sym("reply-wait-ms"), conn]]],
                        vec![sym("send"), sym("actor"), cons(req_ctor, cons(vec![sym("self")], cons(sym("ref"), req_args)))],
                        vec![await_fn, sym("actor"), sym("ref"), 25, sym("wait"), dead_val, timeout_val]
                    ]
                ]
            ]
        ]
    }

    /// Read a NUL-terminated C-string starting at pos within [pos, end), returning (Ok (cons str next-pos)).
    // local
    fn read_cstr(buf: String, pos: i64, end: i64) -> Result<(String, i64), String> {
        if (pos >= end) {
            err("protocol: missing NUL terminator in Postgres string")
        } else {
            let nul = bytes_find_byte(buf, pos, 0);
            if ((nul < 0) || (nul >= end)) {
                err("protocol: unterminated C-string in Postgres message")
            } else {
                ok(
                    cons(
                        (&buf[pos..nul] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        al_wrap((nul + 1))
                    )
                )
            }
        }
    }

    /// Decode rem column descriptors from a RowDescription body that must end exactly at end.
    // local
    fn decode_row_desc_cols(buf: String, pos: i64, end: i64, rem: i64, acc: Vec<PgColDesc>) -> Result<Vec<PgColDesc>, String> {
        if (rem == 0) {
            if (pos == end) {
                ok(reverse(acc))
            } else {
                err("protocol: trailing bytes in RowDescription")
            }
        } else if (pos >= end) {
            err("protocol: missing NUL terminator in Postgres string")
        } else {
            let nul = bytes_find_byte(buf, pos, 0);
            if ((nul < 0) || (nul >= end)) {
                err("protocol: unterminated C-string in Postgres message")
            } else {
                let p = al_wrap((nul + 1));
                if (al_wrap((p + 18)) > end) {
                    err("protocol: truncated RowDescription column metadata")
                } else {
                    let col = make_pgcoldesc(
                        (&buf[pos..nul] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        decode_u32_be(buf, p),
                        decode_i16_be(buf, al_wrap((p + 4))),
                        decode_u32_be(buf, al_wrap((p + 6))),
                        decode_i16_be(buf, al_wrap((p + 10))),
                        decode_i32_be(buf, al_wrap((p + 12))),
                        decode_i16_be(buf, al_wrap((p + 16)))
                    );
                    decode_row_desc_cols(buf, al_wrap((p + 18)), end, al_wrap((rem - 1)), cons(col, acc))
                }
            }
        }
    }

    /// Decode rem column values from a DataRow body that must end exactly at end.
    // local
    fn decode_data_row_fields(buf: String, pos: i64, end: i64, rem: i64, acc: Vec<Option<String>>) -> Result<Vec<Option<String>>, String> {
        if (rem == 0) {
            if (pos == end) {
                ok(reverse(acc))
            } else {
                err("protocol: trailing bytes in DataRow")
            }
        } else if (al_wrap((pos + 4)) > end) {
            err("protocol: truncated DataRow column length")
        } else {
            let flen = decode_i32_be(buf, pos);
            let vstart = al_wrap((pos + 4));
            if (flen == -1) {
                decode_data_row_fields(buf, vstart, end, al_wrap((rem - 1)), cons(None, acc))
            } else if (flen < -1) {
                err("protocol: invalid negative DataRow field length")
            } else if (flen > al_wrap((end - vstart))) {
                err("protocol: DataRow field length exceeds message body")
            } else {
                decode_data_row_fields(buf, al_wrap((vstart + flen)), end, al_wrap((rem - 1)), cons(
                    (&buf[vstart..al_wrap((vstart + flen))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    acc
                ))
            }
        }
    }

    /// Decode at most PG-MAX-ERR-FIELDS (code . text) pairs from an ErrorResponse or NoticeResponse body.
    // local
    fn decode_err_fields(buf: String, pos: i64, end: i64, count: i64, acc: Vec<(i64, String)>) -> Result<Vec<(i64, String)>, String> {
        if (pos >= end) {
            err("protocol: ErrorResponse missing terminating NUL byte")
        } else {
            let code = al_at(buf, pos);
            if (code == 0) {
                if (al_wrap((pos + 1)) == end) {
                    ok(reverse(acc))
                } else {
                    err("protocol: trailing bytes in ErrorResponse")
                }
            } else if (count >= 256) {
                err("limit: ErrorResponse exceeds 256 fields")
            } else {
                let_ok((sp(read_cstr(buf, al_wrap((pos + 1)), end)))(), decode_err_fields(buf, tail(sp), end, al_wrap((count + 1)), cons(cons(code, head(sp)), acc)))
            }
        }
    }

    /// Decode a framed backend message body given its tag byte and body bounds [bstart, bend), requiring
    /// every known message to consume its body exactly.
    // local
    fn decode_pg_body(tag: i64, buf: String, bstart: i64, bend: i64) -> Result<PgMsg, String> {
        let blen = al_wrap((bend - bstart));
        if (tag == 82) {
            if (blen < 4) {
                err("protocol: truncated Authentication message")
            } else {
                let code = decode_i32_be(buf, bstart);
                if (code == 0) {
                    if (blen == 4) {
                        ok(acr_pg::PgMsg::PgAuthOk)
                    } else {
                        err("protocol: AuthenticationOk must be 4 bytes")
                    }
                } else if (code == 3) {
                    if (blen == 4) {
                        ok(acr_pg::PgMsg::PgAuthCleartext)
                    } else {
                        err("protocol: AuthenticationCleartextPassword must be 4 bytes")
                    }
                } else if (code == 5) {
                    if (!(blen == 8)) {
                        err("protocol: AuthenticationMD5Password requires 4-byte salt")
                    } else {
                        ok(acr_pg::PgMsg::PgAuthMD5((&buf[al_wrap((bstart + 4))..bend] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
                    }
                } else {
                    ok(acr_pg::PgMsg::PgAuthUnsupported(code))
                }
            }
        } else if (tag == 83) {
            let_ok((np(read_cstr(buf, bstart, bend)))(vp(read_cstr(buf, tail(np), bend))), if (tail(vp) == bend) {
                ok(acr_pg::PgMsg::PgParamStatus(head(np), head(vp)))
            } else {
                err("protocol: trailing bytes in ParameterStatus")
            })
        } else if (tag == 75) {
            if (!(blen == 8)) {
                err("protocol: BackendKeyData must be 8 bytes")
            } else {
                ok(acr_pg::PgMsg::PgBackendKey(decode_i32_be(buf, bstart), decode_i32_be(buf, al_wrap((bstart + 4)))))
            }
        } else if (tag == 90) {
            if (!(blen == 1)) {
                err("protocol: ReadyForQuery must be 1 byte")
            } else {
                let st = al_at(buf, bstart);
                if ((st == 73) || (st == 84) || (st == 69)) {
                    ok(acr_pg::PgMsg::PgReadyForQuery(st))
                } else {
                    err("protocol: invalid ReadyForQuery transaction status")
                }
            }
        } else if (tag == 84) {
            decode_pg_counted(blen, buf, bstart, bend, "RowDescription", decode_row_desc_cols, pgrowdesc)
        } else if (tag == 68) {
            decode_pg_counted(blen, buf, bstart, bend, "DataRow", decode_data_row_fields, pgdatarow)
        } else if (tag == 67) {
            if (bstart >= bend) {
                err("protocol: missing NUL terminator in Postgres string")
            } else {
                let nul = bytes_find_byte(buf, bstart, 0);
                if ((nul < 0) || (nul >= bend)) {
                    err("protocol: unterminated C-string in Postgres message")
                } else if (al_wrap((nul + 1)) == bend) {
                    ok(acr_pg::PgMsg::PgCmdComplete((&buf[bstart..nul] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
                } else {
                    err("protocol: trailing bytes in CommandComplete")
                }
            }
        } else if (tag == 73) {
            if (blen == 0) {
                ok(acr_pg::PgMsg::PgEmptyQuery)
            } else {
                err("protocol: EmptyQueryResponse must be empty")
            }
        } else if (tag == 69) {
            let_ok((fs(decode_err_fields(buf, bstart, bend, 0, None)))(), ok(acr_pg::PgMsg::PgErrorResp(fs)))
        } else if (tag == 78) {
            let_ok((fs(decode_err_fields(buf, bstart, bend, 0, None)))(), ok(acr_pg::PgMsg::PgNoticeResp(fs)))
        } else {
            ok(
                acr_pg::PgMsg::PgUnknown(
                    tag,
                    (&buf[bstart..bend] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                )
            )
        }
    }

    /// Decode one PostgreSQL backend wire frame starting at pos, enforcing the 16 MiB message bound.
    /// Bounds are written as `pos > n - k` so an extreme pos can never wrap the 61-bit fixnum sum.
    pub fn pg_decode_msg_at(buf: String, pos: i64) -> Result<(PgMsg, i64), String> {
        let n = buf.len();
        if (pos < 0) {
            err("protocol: negative decode offset")
        } else if (pos > al_wrap((n - 5))) {
            err("incomplete: awaiting 5-byte Postgres header")
        } else {
            let tag = al_at(buf, pos);
            let mlen = decode_i32_be(buf, al_wrap((pos + 1)));
            if (mlen < 4) {
                err("limit: Postgres message length < 4")
            } else if (mlen > 16777216) {
                err("limit: Postgres message length exceeds 16 MiB")
            } else if (mlen > al_wrap((n - al_wrap((pos + 1))))) {
                err("incomplete: awaiting Postgres message payload")
            } else {
                let bstart = al_wrap((pos + 5));
                let bend = al_wrap((al_wrap((pos + 1)) + mlen));
                let_ok((msg(decode_pg_body(tag, buf, bstart, bend)))(), ok(cons(msg, bend)))
            }
        }
    }

    /// Decode a single PostgreSQL backend wire message starting at offset 0.
    pub fn pg_decode_msg(buf: String) -> Result<PgMsg, String> {
        let_ok((p(pg_decode_msg_at(buf, 0)))(), ok(head(p)))
    }

    /// Find the first field value matching byte code in an ErrorResponse field list.
    // local
    fn find_err_field(fields: Vec<(i64, String)>, code: i64) -> Option<String> {
        if fields.is_none() {
            None
        } else {
            let kv = head(fields);
            if (head(kv) == code) {
                tail(kv)
            } else {
                find_err_field(tail(fields), code)
            }
        }
    }

    /// Format a PostgreSQL ErrorResponse field list into a human-readable diagnostic string, falling back
    /// to the non-localized 'V' severity field when localized 'S' is absent.
    pub fn pg_error_message(fields: Vec<(i64, String)>) -> String {
        let sev_s = find_err_field(fields, 83);
        let sev = (if sev_s.is_none() { find_err_field(fields, 86) } else { sev_s });
        let sqlstate = find_err_field(fields, 67);
        let msg = find_err_field(fields, 77);
        concat((if sev.is_none() { "ERROR" } else { sev }), (if sqlstate.is_none() { "" } else { concat(" [", sqlstate, "]") }), ": ", (if msg.is_none() { "unknown Postgres error" } else { msg }))
    }

    /// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
    // local
    // !caps: !actors
    fn __acr_rt_pid_alive<M>(p: Pid<M>) -> bool {
        let _s = self_();
        if al_eq(p, _s) {
            true
        } else {
            pidp(p)
        }
    }

    /// Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
    // local
    // !caps: (!io !actors)
    fn fresh_ref() -> i64 {
        let r = ref_::acr_make_ref();
        if r.is_none() {
            sys_time_ns()
        } else {
            r
        }
    }

    /// Return t iff err starts with "incomplete:" (indicating more socket bytes are needed).
    // local
    fn err_incomplete_p(err: String) -> bool {
        string_eq_at(err, 0, "incomplete:")
    }

    /// Monotonic deadline in nanoseconds timeout-ms from now.
    // local
    // !caps: !io
    fn deadline_after(timeout_ms: i64) -> i64 {
        al_wrap((sys_time_ns() + al_wrap((timeout_ms * 1000000))))
    }

    /// Milliseconds left before deadline (rounded up), or 0 once it has passed.
    // local
    // !caps: !io
    fn remaining_ms(deadline: i64) -> i64 {
        let left = al_wrap((deadline - sys_time_ns()));
        if (left <= 0) {
            0
        } else {
            al_wrap((al_wrap(al_div(left, 1000000)) + 1))
        }
    }

    /// Write all bytes of data to fd before deadline.
    // local
    // !caps: !io
    fn tcp_write_all(fd: i64, data: String, deadline: i64) -> bool {
        let tmo = remaining_ms(deadline);
        if (tmo <= 0) {
            None
        } else {
            let w = net::acr_tcp_write_opt(fd, data, tmo);
            ((!w.is_none()) && (w == data.len()))
        }
    }

    /// Encode a fallible frontend message and write it before deadline, returning nil on any failure.
    // local
    // !caps: !io
    fn write_msg(fd: i64, msg: Result<String, String>, deadline: i64) -> bool {
        let __xar_m = msg;
        if false {
            None
        } else if false {
            tcp_write_all(fd, wire, deadline)
        } else {
            None
        }
    }

    /// Join a newest-first chunk list into one buffer with a single copy.
    // local
    fn join_chunks(chunks: Vec<String>) -> String {
        if tail(chunks).is_none() {
            head(chunks)
        } else {
            bytes_concat(reverse(chunks))
        }
    }

    /// Total bytes buf must reach before its leading frame can decode: the 5-byte header, then the exact
    /// frame size the header declares.
    // local
    fn pg_need(buf: String) -> i64 {
        let n = buf.len();
        if (n < 5) {
            5
        } else {
            let mlen = decode_i32_be(buf, 1);
            if ((mlen < 4) || (mlen > 16777216)) {
                al_wrap((n + 1))
            } else {
                al_wrap((1 + mlen))
            }
        }
    }

    /// Accumulate socket chunks without re-copying until total reaches need, then join once and decode.
    // local
    // !caps: !io
    fn pg_fill(fd: i64, chunks: Vec<String>, total: i64, need: i64, deadline: i64) -> Result<(PgMsg, (String, i64)), String> {
        if (total >= need) {
            read_one_pg_msg(fd, cons(join_chunks(chunks), 0), deadline)
        } else {
            let tmo = remaining_ms(deadline);
            if (tmo <= 0) {
                err("io: Postgres request deadline exceeded")
            } else {
                let chunk = net::acr_tcp_read_opt(fd, 65536, tmo);
                if chunk.is_none() {
                    err("io: TCP read timeout or error")
                } else if (chunk.len() == 0) {
                    err("io: unexpected EOF from Postgres server")
                } else {
                    pg_fill(fd, cons(chunk, chunks), al_wrap((total + chunk.len())), need, deadline)
                }
            }
        }
    }

    /// Read one complete PostgreSQL backend message at cursor cur (buffer . offset). Buffered messages
    /// decode in place without copying; otherwise the unread tail is compacted once and more is read.
    // local
    // !caps: !io
    fn read_one_pg_msg(fd: i64, cur: (String, i64), deadline: i64) -> Result<(PgMsg, (String, i64)), String> {
        let buf = cur.0;
        let pos = cur.1;
        let __xar_m = pg_decode_msg_at(buf, pos);
        if false {
            ok(cons(head(p), cons(buf, tail(p))))
        } else if false {
            if al_truthy(&(err_incomplete_p(e))) {
                let rest = if (pos == 0) {
                    buf
                } else {
                    (&buf[pos..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                };
                pg_fill(fd, vec![rest], rest.len(), pg_need(rest), deadline)
            } else {
                err(e)
            }
        } else {
            None
        }
    }

    /// Compact a cursor to its unread tail, copying at most once per request.
    // local
    fn cur_rest(cur: (String, i64)) -> String {
        let buf = cur.0;
        let pos = cur.1;
        if (pos == 0) {
            buf
        } else if (pos >= buf.len()) {
            ""
        } else {
            (&buf[pos..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Drive the PostgreSQL v3.0 startup and authentication loop until ReadyForQuery. auth-st is 0 before
    /// any challenge, 1 after answering the single permitted challenge, and 2 after AuthenticationOk;
    /// ReadyForQuery, ParameterStatus, and BackendKeyData are accepted only once authenticated, and the
    /// loop fails closed after PG-MAX-STARTUP-MSGS messages.
    // local
    // !caps: !io
    fn pg_startup_loop(fd: i64, cur: (String, i64), user: String, password: String, deadline: i64, bpid: i64, bsec: i64, params: Vec<(String, String)>, steps: i64, auth_st: i64) -> Result<PgStartupState, String> {
        let __xar_m = if (steps >= 4096) {
        err("limit: Postgres startup exceeded 4096 messages")
    } else {
        read_one_pg_msg(fd, cur, deadline)
    };
        if false {
            err(e)
        } else if false {
            let msg = head(p);
            let nbuf = tail(p);
            let next = al_wrap((steps + 1));
            match msg {
                acr_pg::PgMsg::PgAuthOk => {
                    if (auth_st == 2) {
                        err("protocol: duplicate AuthenticationOk")
                    } else {
                        pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 2)
                    }
                }
                acr_pg::PgMsg::PgAuthCleartext => {
                    if (!(auth_st == 0)) {
                        err("auth: repeated or post-authentication challenge rejected")
                    } else if (!(al_truthy(&(write_msg(fd, pg_encode_password(password), deadline))))) {
                        err("io: failed sending cleartext PasswordMessage")
                    } else {
                        pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1)
                    }
                }
                acr_pg::PgMsg::PgAuthMD5(salt) => {
                    if (!(auth_st == 0)) {
                        err("auth: repeated or post-authentication challenge rejected")
                    } else if (!(al_truthy(&(write_msg(fd, pg_encode_password(pg_md5_password(user, password, salt)), deadline))))) {
                        err("io: failed sending MD5 PasswordMessage")
                    } else {
                        pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1)
                    }
                }
                acr_pg::PgMsg::PgAuthUnsupported(code) => {
                    err(concat("auth: unsupported Postgres auth method ", code.to_string()))
                }
                acr_pg::PgMsg::PgParamStatus(k, v) => {
                    if (auth_st == 2) {
                        pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, cons(cons(k, v), params), next, auth_st)
                    } else {
                        err("protocol: ParameterStatus before AuthenticationOk")
                    }
                }
                acr_pg::PgMsg::PgBackendKey(pid, sec) => {
                    if (auth_st == 2) {
                        pg_startup_loop(fd, nbuf, user, password, deadline, pid, sec, params, next, auth_st)
                    } else {
                        err("protocol: BackendKeyData before AuthenticationOk")
                    }
                }
                acr_pg::PgMsg::PgErrorResp(fs) => {
                    err(pg_error_message(fs))
                }
                acr_pg::PgMsg::PgNoticeResp(_) => {
                    pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, auth_st)
                }
                acr_pg::PgMsg::PgReadyForQuery(_) => {
                    if (auth_st == 2) {
                        ok(make_pgstartupstate(bpid, bsec, reverse(params), cur_rest(nbuf)))
                    } else {
                        err("auth: ReadyForQuery before AuthenticationOk")
                    }
                }
                acr_pg::PgMsg::PgUnknown(utag, _) => {
                    if (utag == 118) {
                        pg_startup_loop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, auth_st)
                    } else {
                        err("protocol: unexpected backend message during Postgres startup")
                    }
                }
                _ => {
                    err("protocol: unexpected backend message during Postgres startup")
                }
            }
        } else {
            None
        }
    }

    /// Sum the payload bytes of one DataRow (SQL NULL counts as 0) plus 16 bytes per-field overhead.
    // local
    fn row_bytes(fs: Vec<Option<String>>, acc: i64) -> i64 {
        if fs.is_none() {
            acc
        } else {
            let f = head(fs);
            row_bytes(tail(fs), al_wrap((acc + al_wrap((16 + (if f.is_none() { 0 } else { f.len() }))))))
        }
    }

    /// Collect RowDescription, DataRow*, CommandComplete, and ErrorResponse until ReadyForQuery.
    /// Rows of a multi-statement query are concatenated (cols and tag come from the last statement).
    /// Each DataRow must match the active RowDescription column count. Results are bounded by PG-MAX-ROWS,
    /// PG-MAX-RESULT-BYTES, and PG-MAX-QUERY-MSGS. One CopyIn/CopyBoth request is refused with CopyFail;
    /// CopyOut, stray CopyData/CopyDone, or repeated CopyIn fail closed.
    // local
    // !caps: !io
    fn pg_query_loop(fd: i64, cur: (String, i64), deadline: i64, cols: Vec<PgColDesc>, has_rd: bool, ncols: i64, rows: Vec<Vec<Option<String>>>, nrows: i64, nbytes: i64, tag: String, err_msg: Option<String>, steps: i64, copy_failed: bool) -> Result<(Result<PgQueryResult, String>, (String, i64)), String> {
        let __xar_m = if (steps >= 65536) {
        err("limit: Postgres query exceeded 65536 non-DataRow messages")
    } else {
        read_one_pg_msg(fd, cur, deadline)
    };
        if false {
            if err_msg.is_none() {
                err(e)
            } else {
                err(concat(err_msg, " (connection lost: ", e, ")"))
            }
        } else if false {
            let msg = head(p);
            let nbuf = tail(p);
            let next = al_wrap((steps + 1));
            match msg {
                acr_pg::PgMsg::PgRowDesc(cs) => {
                    pg_query_loop(fd, nbuf, deadline, cs, true, cs.len(), rows, nrows, nbytes, tag, err_msg, next, copy_failed)
                }
                acr_pg::PgMsg::PgDataRow(fs) => {
                    let nb = row_bytes(fs, nbytes);
                    if ((!al_truthy(&(has_rd))) || (!(fs.len() == ncols))) {
                        err("protocol: DataRow column count does not match RowDescription")
                    } else if (nrows >= 100000) {
                        err("limit: Postgres query result exceeded 100000 rows")
                    } else if (nb > 67108864) {
                        err("limit: Postgres query result exceeded 64 MiB")
                    } else {
                        pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, cons(fs, rows), al_wrap((nrows + 1)), nb, tag, err_msg, steps, copy_failed)
                    }
                }
                acr_pg::PgMsg::PgCmdComplete(ctag) => {
                    pg_query_loop(fd, nbuf, deadline, cols, None, 0, rows, nrows, nbytes, ctag, err_msg, next, copy_failed)
                }
                acr_pg::PgMsg::PgEmptyQuery => {
                    pg_query_loop(fd, nbuf, deadline, cols, None, 0, rows, nrows, nbytes, "", err_msg, next, copy_failed)
                }
                acr_pg::PgMsg::PgErrorResp(fs) => {
                    let first_err = (if err_msg.is_none() { pg_error_message(fs) } else { err_msg });
                    pg_query_loop(fd, nbuf, deadline, cols, None, 0, rows, nrows, nbytes, tag, first_err, next, copy_failed)
                }
                acr_pg::PgMsg::PgReadyForQuery(_) => {
                    if (!err_msg.is_none()) {
                        ok(cons(err(err_msg), nbuf))
                    } else {
                        ok(cons(ok(make_pgqueryresult(cols, reverse(rows), tag)), nbuf))
                    }
                }
                acr_pg::PgMsg::PgUnknown(utag, _) => {
                    if ((utag == 71) || (utag == 87)) {
                        if al_truthy(&(copy_failed)) {
                            err("protocol: repeated CopyInResponse after CopyFail")
                        } else if al_truthy(&(write_msg(fd, pg_encode_copy_fail("COPY is not supported by acr_pg"), deadline))) {
                            pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, rows, nrows, nbytes, tag, err_msg, next, true)
                        } else {
                            err("io: failed sending CopyFail")
                        }
                    } else if (utag == 72) {
                        err("protocol: COPY TO STDOUT (CopyOutResponse) is not supported by acr_pg")
                    } else if ((utag == 100) || (utag == 99)) {
                        err("protocol: unexpected CopyData/CopyDone outside COPY")
                    } else {
                        pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, rows, nrows, nbytes, tag, err_msg, next, copy_failed)
                    }
                }
                _ => {
                    pg_query_loop(fd, nbuf, deadline, cols, has_rd, ncols, rows, nrows, nbytes, tag, err_msg, next, copy_failed)
                }
            }
        } else {
            None
        }
    }

    /// Tail-recursive Wave-T9A connection actor serializing PostgreSQL queries and socket lifetime.
    /// Each query runs against one monotonic deadline of timeout-ms covering its write and all reads.
    // local
    // !caps: (!io !actors)
    fn pg_conn_loop(fd: i64, buf: String, timeout_ms: i64, closed: bool) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_pg::PgConnMsg::PgReqQuery(reply, ref__2, sql) => {
                if al_truthy(&(closed)) {
                    send(reply, acr_pg::PgConnReply::PgQueryReply(ref__2, err("io: Postgres connection closed")));
                    pg_conn_loop(fd, buf, timeout_ms, true)
                } else {
                    let __xar_m = pg_encode_query(sql);
                    if false {
                        send(reply, acr_pg::PgConnReply::PgQueryReply(ref__2, err(e)));
                        pg_conn_loop(fd, buf, timeout_ms, None)
                    } else if false {
                        let deadline = deadline_after(timeout_ms);
                        if (!(al_truthy(&(tcp_write_all(fd, wbytes, deadline))))) {
                            net::acr_tcp_close(fd);
                            send(reply, acr_pg::PgConnReply::PgQueryReply(ref__2, err("io: failed writing Query message")));
                            pg_conn_loop(fd, "", timeout_ms, true)
                        } else {
                            let __xar_m_2 = pg_query_loop(fd, cons(buf, 0), deadline, None, None, 0, None, 0, 0, "", None, 0, None);
                            if false {
                                send(reply, acr_pg::PgConnReply::PgQueryReply(ref__2, head(p)));
                                pg_conn_loop(fd, cur_rest(tail(p)), timeout_ms, None)
                            } else if false {
                                net::acr_tcp_close(fd);
                                send(reply, acr_pg::PgConnReply::PgQueryReply(ref__2, err(e)));
                                pg_conn_loop(fd, "", timeout_ms, true)
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    }
                }
            }
            acr_pg::PgConnMsg::PgReqClose(reply, ref__2) => {
                if (!al_truthy(&(closed))) {
                    tcp_write_all(fd, pg_encode_terminate(), deadline_after(timeout_ms));
                    net::acr_tcp_close(fd);
                }
                send(reply, acr_pg::PgConnReply::PgCloseReply(ref__2, true));
                sym("closed")
            }
        }
    }

    /// Return t iff res is an Err.
    // local
    fn is_err_p(res: Result<String, String>) -> bool {
        let __xar_m = res;
        if false {
            true
        } else if false {
            None
        } else {
            None
        }
    }

    /// Connect to a PostgreSQL v3.0 server, complete authentication, and spawn a connection actor.
    /// timeout-ms (1..PG-MAX-TIMEOUT-MS) bounds the whole handshake and later each query end to end.
    // !caps: (!io !actors)
    pub fn pg_connect(host: String, port: i64, user: String, password: String, database: String, timeout_ms: i64) -> Result<PgConn, String> {
        let startup = pg_encode_startup(user, database, None);
        if ((timeout_ms < 1) || (timeout_ms > 3600000)) {
            err("io: Postgres timeout-ms must be in 1..3600000")
        } else if al_truthy(&(has_nul(password))) {
            err("protocol: NUL byte in Postgres password")
        } else if al_truthy(&(is_err_p(startup))) {
            let __xar_m = startup;
            if false {
                err(e)
            } else if false {
                err("protocol: invalid StartupMessage")
            } else {
                None
            }
        } else {
            let deadline = deadline_after(timeout_ms);
            let fd = net::acr_tcp_connect_opt(host, port, timeout_ms);
            if fd.is_none() {
                err("io: failed to connect to Postgres server")
            } else if (!(al_truthy(&(write_msg(fd, startup, deadline))))) {
                net::acr_tcp_close(fd);
                err("io: failed sending Postgres StartupMessage")
            } else {
                let __xar_m = pg_startup_loop(fd, cons("", 0), user, password, deadline, 0, 0, None, 0, 0);
                if false {
                    net::acr_tcp_close(fd);
                    err(e)
                } else if false {
                    let actor = spawn(
                        (|| {
                            pg_conn_loop(fd, pgstartupstate_buf(st), timeout_ms, None)
                        }),
                        None
                    );
                    ok(
                        make_pgconn(
                            actor,
                            pgstartupstate_pid(st),
                            pgstartupstate_secret(st),
                            pgstartupstate_params(st),
                            timeout_ms
                        )
                    )
                } else {
                    None
                }
            }
        }
    }

    /// Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
    // local
    fn reply_wait_ms(conn: PgConn) -> i64 {
        al_wrap((al_wrap((2 * pgconn_timeout_ms(conn))) + 1000))
    }

    /// Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
    // local
    // !caps: !actors
    fn drain_pg_replies() -> bool {
        let got = {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_pg::PgConnReply::PgQueryReply(_, _) => {
                            true
                        }
                        acr_pg::PgConnReply::PgCloseReply(_, _) => {
                            true
                        }
                    }
                }
            }
        };
        if al_truthy(&(got)) {
            drain_pg_replies()
        } else {
            true
        }
    }

    /// Await PgQueryReply matching ref from actor up to rem ms, probing actor liveness on exponential slices
    /// (25..250 ms) so a dead connection actor never hangs callers until 2 * timeout-ms + 1000.
    // local
    // !caps: !actors
    fn await_pg_query(actor: Pid<PgConnMsg>, ref_: i64, slice: i64, rem: i64, dead_val: Result<PgQueryResult, String>, timeout_val: Result<PgQueryResult, String>) -> Result<PgQueryResult, String> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, timeout_val)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_pg::PgConnReply::PgQueryReply(r, val) if (r == ref_) => {
                            cons(true, val)
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            timeout_val
        } else if al_truthy(&(__acr_rt_pid_alive(actor))) {
            await_pg_query(actor, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)), dead_val, timeout_val)
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    dead_val
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_pg::PgConnReply::PgQueryReply(r, val) if (r == ref_) => {
                            val
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Execute a simple SQL query on conn and return (Ok PgQueryResult) or (Err message).
    // !caps: (!io !actors)
    pub fn pg_query(conn: PgConn, sql: String) -> Result<PgQueryResult, String> {
        if al_truthy(&(has_nul(sql))) {
            err("protocol: NUL byte in Postgres simple-query SQL")
        } else if (sql.len() > 16777211) {
            err("limit: Postgres message body exceeds 16 MiB")
        } else {
            pg_conn_rpc(conn, pgreqquery, sql(), await_pg_query, err("io: Postgres connection closed"), err("io: pg-query actor reply timeout"))
        }
    }

    /// Send PostgreSQL Terminate ('X'), close the TCP socket, stop the connection actor, and consume
    /// its DOWN so subsequent operations observe the closed actor immediately with zero stale mail.
    // !caps: (!io !actors)
    pub fn pg_close(conn: PgConn) -> bool {
        let actor = pgconn_actor(conn);
        if (!al_truthy(&(__acr_rt_pid_alive(actor)))) {
            None
        } else {
            drain_pg_replies();
            let ref__2 = fresh_ref();
            let wait = reply_wait_ms(conn);
            monitor(actor);
            send(actor, acr_pg::PgConnMsg::PgReqClose(self_(), ref__2));
            let __xar_msg = recv_timeout(wait); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_pg::PgConnReply::PgCloseReply(..)) &&
                        (|r, ok| (r == ref__2))(__xar_m.ref_, __xar_m.ok)) {
                        let r = __xar_m.ref_;
                        let ok = __xar_m.ok;
                        {
                            let __xar_msg_2 = recv_timeout(2000); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                        (|p| (p == actor))(head(tail(__xar_m_2)))) {
                                        let p = head(tail(__xar_m_2));
                                        true;
                                    }
                                }
                            }
                        }
                        ok
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == actor))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        }
    }

}

