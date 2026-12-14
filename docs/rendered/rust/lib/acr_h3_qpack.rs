// [Alien pure view (rust) | 79 fns, 6 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_h3_qpack {
    // export: qpackentry, make-qpackentry, qpackentry-abs-idx, qpackentry-name, qpackentry-value, qpackentry-size, qpacksecref, make-qpacksecref, qpacksecref-ric, qpacksecref-min-ref, qpacktable, make-qpacktable, qpacktable-max-cap, qpacktable-peer-max-cap, qpacktable-cap, qpacktable-size, qpacktable-insert-count, qpacktable-dropped-count, qpacktable-known-received, qpacktable-max-blocked, qpacktable-entries, qpacktable-unacked, qpacktable-unacked-count, qpacktable-huff, qpackstreamres, qpackstreamres-tbl, qpackstreamres-rest, qpackstreamres-err, qpackencres, qpackencres-tbl, qpackencres-enc-insts, qpackencres-block, qpackencres-ric, qpackdecres, qpackdecres-status, qpackdecres-fields, qpackdecres-ric, qpackdecres-err, qpack-static-count, qpack-static-name, qpack-static-val, qpack-static-entry, qpack-static-find, qpack-encode-int, qpack-decode-int, qpack-encode-str, qpack-decode-str, qpack-entry-size, qpack-table-new, qpack-table-new-encoder, qpack-table-set-cap, qpack-table-insert, qpack-table-get-abs, qpack-table-find, qpack-table-blocked-count, qpack-encode-ric, qpack-decode-ric, qpack-enc-set-cap, qpack-enc-insert-name-ref, qpack-enc-insert-literal, qpack-enc-duplicate, qpack-enc-section-ack, qpack-enc-stream-cancel, qpack-enc-ic-inc, qpack-enc-stream-need, qpack-apply-encoder-stream, qpack-apply-decoder-stream, qpack-encode-field-section-static, qpack-decode-field-section-static, qpack-encode-section-dyn, qpack-encode-section-stream, qpack-decode-section-dyn

    use acr_huff as huff;

    use result as res;

    /// Largest prefix integer accepted (2^53 - 1) so arithmetic never overflows 61-bit fixnums.
    // local
    fn qint_max() -> i64 {
        9007199254740991
    }

    /// Maximum uncompressed field section size (RFC 9114 Section 4.2.2) and field line count.
    // local
    fn max_field_section_size() -> i64 {
        65536
    }

    // local
    fn max_field_lines() -> i64 {
        1024
    }

    /// Hard ceiling on dynamic table capacity to prevent unbounded memory claims.
    // local
    fn hard_max_table_cap() -> i64 {
        65536
    }

    /// Maximum tracked unacknowledged dynamic field sections per connection (RFC 9204 DoS bound).
    // local
    fn max_unacked_sections() -> i64 {
        256
    }

    /// Emit the continuation bytes of a prefix integer, 7 bits at a time.
    // local
    fn qint_tail(v: i64, acc: Vec<String>) -> String {
        if (v < 128) {
            bytes_concat(reverse(cons(bytes_byte(v), acc)))
        } else {
            qint_tail((v >> 7), cons(bytes_byte((128 | (v & 127))), acc))
        }
    }

    /// Encode v with an n-bit prefix (clamped to 1..8, v >= 0); flags supplies the bits above the prefix.
    pub fn qpack_encode_int(flags: i64, n: i64, v: i64) -> String {
        let nb = (if (n < 1) { 1 } else { (if (n > 8) { 8 } else { n }) });
        let val = (if (v < 0) { 0 } else { v });
        let maxp = al_wrap((al_wrap((1 << (nb & 63))) - 1));
        let fmask = (flags & (255 ^ maxp));
        if (val < maxp) {
            bytes_byte((fmask | val))
        } else {
            concat(bytes_byte((fmask | maxp)), qint_tail(al_wrap((val - maxp)), None))
        }
    }

    /// Fold continuation bytes, rejecting shifts beyond 49 bits and values above qint-max.
    // local
    fn qint_loop(s: String, off: i64, acc: i64, shift: i64) -> Option<(i64, i64)> {
        if ((off >= s.len()) || (shift > 49)) {
            None
        } else if (al_at(s, off) < 128) {
            let v = al_wrap((acc + al_wrap((al_at(s, off) << (shift & 63)))));
            if ((v < 0) || (v > qint_max())) {
                None
            } else {
                cons(v, al_wrap((off + 1)))
            }
        } else {
            qint_loop(s, al_wrap((off + 1)), al_wrap((acc + al_wrap(((al_at(s, off) & 127) << (shift & 63))))), al_wrap((shift + 7)))
        }
    }

    /// Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
    pub fn qpack_decode_int(s: String, off: i64, n: i64) -> Option<(i64, i64)> {
        if ((off < 0) || (off >= s.len()) || (n < 1) || (n > 8)) {
            None
        } else {
            let maxp = al_wrap((al_wrap((1 << (n & 63))) - 1));
            let v = (al_at(s, off) & maxp);
            if (v < maxp) {
                cons(v, al_wrap((off + 1)))
            } else {
                qint_loop(s, al_wrap((off + 1)), maxp, 0)
            }
        }
    }

    /// Encode a string literal with an n-bit length prefix under flags, optionally using Huffman coding
    /// when use-huff is set and the Huffman form is strictly shorter than raw bytes.
    pub fn qpack_encode_str(flags: i64, n: i64, s: String, use_huff: bool, ht: Option<huff::Hufftable>) -> String {
        if (al_truthy(&(use_huff)) && (!ht.is_none()) && (s.len() > 0)) {
            let hs = huff::acr_huff_encode_with(ht, s);
            if (hs.len() < s.len()) {
                concat(qpack_encode_int((flags | al_wrap((1 << (n & 63)))), n, hs.len()), hs)
            } else {
                concat(qpack_encode_int(flags, n, s.len()), s)
            }
        } else {
            concat(qpack_encode_int(flags, n, s.len()), s)
        }
    }

    /// Decode a string literal whose H bit is bit n of the first byte, enforcing max-out decoded bytes.
    /// Rejects Huffman strings when allow-huff is nil, and rejects invalid RFC 7541 padding/EOS when t.
    pub fn qpack_decode_str(s: String, off: i64, n: i64, allow_huff: bool, ht: Option<huff::Hufftable>, max_out: i64) -> Option<(String, i64)> {
        if ((off < 0) || (off >= s.len()) || (n < 1) || (n > 7)) {
            None
        } else {
            let hbit = (!((al_at(s, off) & al_wrap((1 << (n & 63)))) == 0));
            if (al_truthy(&(hbit)) && (!al_truthy(&(allow_huff)))) {
                None
            } else {
                let r = qpack_decode_int(s, off, n);
                if (r.is_none() || (head(r) < 0) || (head(r) > al_wrap((s.len() - tail(r))))) {
                    None
                } else {
                    let start = tail(r);
                    let end = al_wrap((start + head(r)));
                    if (!al_truthy(&(hbit))) {
                        if (head(r) > max_out) {
                            None
                        } else {
                            cons((&s[start..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */), end)
                        }
                    } else {
                        let tbl = (if ht.is_none() { huff::acr_huff_build_table() } else { ht });
                        let __xar_m = huff::acr_huff_decode_range_with(tbl, s, start, end, max_out);
                        if false {
                            cons(v, end)
                        } else if false {
                            None
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }

    /// Number of RFC 9204 static table entries.
    pub fn qpack_static_count() -> i64 {
        99
    }

    /// Zero-allocation O(1) lookup of static table field name for indices 0..49.
    // local
    fn st_name_lo(i: i64) -> String {
        match i {
            0 => {
                ":authority"
            }
            1 => {
                ":path"
            }
            2 => {
                "age"
            }
            3 => {
                "content-disposition"
            }
            4 => {
                "content-length"
            }
            5 => {
                "cookie"
            }
            6 => {
                "date"
            }
            7 => {
                "etag"
            }
            8 => {
                "if-modified-since"
            }
            9 => {
                "if-none-match"
            }
            10 => {
                "last-modified"
            }
            11 => {
                "link"
            }
            12 => {
                "location"
            }
            13 => {
                "referer"
            }
            14 => {
                "set-cookie"
            }
            15 => {
                ":method"
            }
            16 => {
                ":method"
            }
            17 => {
                ":method"
            }
            18 => {
                ":method"
            }
            19 => {
                ":method"
            }
            20 => {
                ":method"
            }
            21 => {
                ":method"
            }
            22 => {
                ":scheme"
            }
            23 => {
                ":scheme"
            }
            24 => {
                ":status"
            }
            25 => {
                ":status"
            }
            26 => {
                ":status"
            }
            27 => {
                ":status"
            }
            28 => {
                ":status"
            }
            29 => {
                "accept"
            }
            30 => {
                "accept"
            }
            31 => {
                "accept-encoding"
            }
            32 => {
                "accept-ranges"
            }
            33 => {
                "access-control-allow-headers"
            }
            34 => {
                "access-control-allow-headers"
            }
            35 => {
                "access-control-allow-origin"
            }
            36 => {
                "cache-control"
            }
            37 => {
                "cache-control"
            }
            38 => {
                "cache-control"
            }
            39 => {
                "cache-control"
            }
            40 => {
                "cache-control"
            }
            41 => {
                "cache-control"
            }
            42 => {
                "content-encoding"
            }
            43 => {
                "content-encoding"
            }
            44 => {
                "content-type"
            }
            45 => {
                "content-type"
            }
            46 => {
                "content-type"
            }
            47 => {
                "content-type"
            }
            48 => {
                "content-type"
            }
            49 => {
                "content-type"
            }
            _ => {
                ""
            }
        }
    }

    /// Zero-allocation O(1) lookup of static table field name for indices 50..98.
    // local
    fn st_name_hi(i: i64) -> String {
        match i {
            50 => {
                "content-type"
            }
            51 => {
                "content-type"
            }
            52 => {
                "content-type"
            }
            53 => {
                "content-type"
            }
            54 => {
                "content-type"
            }
            55 => {
                "range"
            }
            56 => {
                "strict-transport-security"
            }
            57 => {
                "strict-transport-security"
            }
            58 => {
                "strict-transport-security"
            }
            59 => {
                "vary"
            }
            60 => {
                "vary"
            }
            61 => {
                "x-content-type-options"
            }
            62 => {
                "x-xss-protection"
            }
            63 => {
                ":status"
            }
            64 => {
                ":status"
            }
            65 => {
                ":status"
            }
            66 => {
                ":status"
            }
            67 => {
                ":status"
            }
            68 => {
                ":status"
            }
            69 => {
                ":status"
            }
            70 => {
                ":status"
            }
            71 => {
                ":status"
            }
            72 => {
                "accept-language"
            }
            73 => {
                "access-control-allow-credentials"
            }
            74 => {
                "access-control-allow-credentials"
            }
            75 => {
                "access-control-allow-headers"
            }
            76 => {
                "access-control-allow-methods"
            }
            77 => {
                "access-control-allow-methods"
            }
            78 => {
                "access-control-allow-methods"
            }
            79 => {
                "access-control-expose-headers"
            }
            80 => {
                "access-control-request-headers"
            }
            81 => {
                "access-control-request-method"
            }
            82 => {
                "access-control-request-method"
            }
            83 => {
                "alt-svc"
            }
            84 => {
                "authorization"
            }
            85 => {
                "content-security-policy"
            }
            86 => {
                "early-data"
            }
            87 => {
                "expect-ct"
            }
            88 => {
                "forwarded"
            }
            89 => {
                "if-range"
            }
            90 => {
                "origin"
            }
            91 => {
                "purpose"
            }
            92 => {
                "server"
            }
            93 => {
                "timing-allow-origin"
            }
            94 => {
                "upgrade-insecure-requests"
            }
            95 => {
                "user-agent"
            }
            96 => {
                "x-forwarded-for"
            }
            97 => {
                "x-frame-options"
            }
            98 => {
                "x-frame-options"
            }
            _ => {
                ""
            }
        }
    }

    /// Zero-allocation O(1) lookup of static table field value for indices 0..49.
    // local
    fn st_val_lo(i: i64) -> String {
        match i {
            1 => {
                "/"
            }
            2 => {
                "0"
            }
            4 => {
                "0"
            }
            15 => {
                "CONNECT"
            }
            16 => {
                "DELETE"
            }
            17 => {
                "GET"
            }
            18 => {
                "HEAD"
            }
            19 => {
                "OPTIONS"
            }
            20 => {
                "POST"
            }
            21 => {
                "PUT"
            }
            22 => {
                "http"
            }
            23 => {
                "https"
            }
            24 => {
                "103"
            }
            25 => {
                "200"
            }
            26 => {
                "304"
            }
            27 => {
                "404"
            }
            28 => {
                "503"
            }
            29 => {
                "*/*"
            }
            30 => {
                "application/dns-message"
            }
            31 => {
                "gzip, deflate, br"
            }
            32 => {
                "bytes"
            }
            33 => {
                "cache-control"
            }
            34 => {
                "content-type"
            }
            35 => {
                "*"
            }
            36 => {
                "max-age=0"
            }
            37 => {
                "max-age=2592000"
            }
            38 => {
                "max-age=604800"
            }
            39 => {
                "no-cache"
            }
            40 => {
                "no-store"
            }
            41 => {
                "public, max-age=31536000"
            }
            42 => {
                "br"
            }
            43 => {
                "gzip"
            }
            44 => {
                "application/dns-message"
            }
            45 => {
                "application/javascript"
            }
            46 => {
                "application/json"
            }
            47 => {
                "application/x-www-form-urlencoded"
            }
            48 => {
                "image/gif"
            }
            49 => {
                "image/jpeg"
            }
            _ => {
                ""
            }
        }
    }

    /// Zero-allocation O(1) lookup of static table field value for indices 50..98.
    // local
    fn st_val_hi(i: i64) -> String {
        match i {
            50 => {
                "image/png"
            }
            51 => {
                "text/css"
            }
            52 => {
                "text/html; charset=utf-8"
            }
            53 => {
                "text/plain"
            }
            54 => {
                "text/plain;charset=utf-8"
            }
            55 => {
                "bytes=0-"
            }
            56 => {
                "max-age=31536000"
            }
            57 => {
                "max-age=31536000; includesubdomains"
            }
            58 => {
                "max-age=31536000; includesubdomains; preload"
            }
            59 => {
                "accept-encoding"
            }
            60 => {
                "origin"
            }
            61 => {
                "nosniff"
            }
            62 => {
                "1; mode=block"
            }
            63 => {
                "100"
            }
            64 => {
                "204"
            }
            65 => {
                "206"
            }
            66 => {
                "302"
            }
            67 => {
                "400"
            }
            68 => {
                "403"
            }
            69 => {
                "421"
            }
            70 => {
                "425"
            }
            71 => {
                "500"
            }
            73 => {
                "FALSE"
            }
            74 => {
                "TRUE"
            }
            75 => {
                "*"
            }
            76 => {
                "get"
            }
            77 => {
                "get, post, options"
            }
            78 => {
                "options"
            }
            79 => {
                "content-length"
            }
            80 => {
                "content-type"
            }
            81 => {
                "get"
            }
            82 => {
                "post"
            }
            83 => {
                "clear"
            }
            85 => {
                "script-src 'none'; object-src 'none'; base-uri 'none'"
            }
            86 => {
                "1"
            }
            91 => {
                "prefetch"
            }
            93 => {
                "*"
            }
            94 => {
                "1"
            }
            97 => {
                "deny"
            }
            98 => {
                "sameorigin"
            }
            _ => {
                ""
            }
        }
    }

    /// Static table field name for index i (0..98).
    pub fn qpack_static_name(i: i64) -> String {
        if (i < 50) {
            st_name_lo(i)
        } else {
            st_name_hi(i)
        }
    }

    /// Static table field value for index i (0..98).
    pub fn qpack_static_val(i: i64) -> String {
        if (i < 50) {
            st_val_lo(i)
        } else {
            st_val_hi(i)
        }
    }

    /// Static table entry i (0..98) as (name . value).
    pub fn qpack_static_entry(i: i64) -> (String, String) {
        cons(qpack_static_name(i), qpack_static_val(i))
    }

    /// Linear scan of static table entries from i..98; returns matching index or -1.
    // local
    fn st_find_loop(name: String, value: String, want_value: bool, i: i64) -> i64 {
        if (i >= 99) {
            -1
        } else if ((qpack_static_name(i) == name) &&
            ((!al_truthy(&(want_value))) || (qpack_static_val(i) == value))) {
            i
        } else {
            st_find_loop(name, value, want_value, al_wrap((i + 1)))
        }
    }

    /// Find first static table entry matching name (and value when want-value), or -1.
    pub fn qpack_static_find(name: String, value: String, want_value: bool) -> i64 {
        st_find_loop(name, value, want_value, 0)
    }

    /// One entry stored in the QPACK dynamic table with its RFC 9204 Section 3.2.1 byte size.
    pub struct QpackEntry {
        pub abs_idx: i64,
        pub name: String,
        pub value: String,
        pub size: i64,
    }

    pub fn make_qpackentry(abs_idx: i64, name: String, value: String, size: i64) -> QpackEntry {
        QpackEntry { abs_idx, name, value, size }
    }

    /// One unacknowledged field section sent on a stream: its Required Insert Count (> 0) and lowest
    /// referenced absolute dynamic entry index (>= 0, < ric).
    pub struct QpackSecRef {
        pub ric: i64,
        pub min_ref: i64,
    }

    pub fn make_qpacksecref(ric: i64, min_ref: i64) -> QpackSecRef {
        QpackSecRef { ric, min_ref }
    }

    /// QPACK dynamic table state: FIFO ring indexed by absolute insert count, peer's advertised
    /// SETTINGS_QPACK_MAX_TABLE_CAPACITY (for MaxEntries), per-stream unacknowledged refs with a running
    /// section count, and Huffman table.
    pub struct QpackTable {
        pub max_cap: i64,
        pub peer_max_cap: i64,
        pub cap: i64,
        pub size: i64,
        pub insert_count: i64,
        pub dropped_count: i64,
        pub known_received: i64,
        pub max_blocked: i64,
        pub entries: HashMap<i64, QpackEntry>,
        pub unacked: HashMap<i64, Vec<QpackSecRef>>,
        pub unacked_count: i64,
        pub huff: huff::Hufftable,
    }

    pub fn make_qpacktable(max_cap: i64, peer_max_cap: i64, cap: i64, size: i64, insert_count: i64, dropped_count: i64, known_received: i64, max_blocked: i64, entries: HashMap<i64, QpackEntry>, unacked: HashMap<i64, Vec<QpackSecRef>>, unacked_count: i64, huff: huff::Hufftable) -> QpackTable {
        QpackTable { max_cap, peer_max_cap, cap, size, insert_count, dropped_count, known_received, max_blocked, entries, unacked, unacked_count, huff }
    }

    /// Result of applying an encoder or decoder unidirectional stream buffer.
    pub struct QpackStreamRes {
        pub tbl: QpackTable,
        pub rest: String,
        pub err: i64,
    }

    pub fn make_qpackstreamres(tbl: QpackTable, rest: String, err: i64) -> QpackStreamRes {
        QpackStreamRes { tbl, rest, err }
    }

    /// Result of dynamic QPACK field section encoding: updated table, encoder stream bytes, block, and RIC.
    pub struct QpackEncRes {
        pub tbl: QpackTable,
        pub enc_insts: String,
        pub block: String,
        pub ric: i64,
    }

    pub fn make_qpackencres(tbl: QpackTable, enc_insts: String, block: String, ric: i64) -> QpackEncRes {
        QpackEncRes { tbl, enc_insts, block, ric }
    }

    /// Result of dynamic QPACK field section decoding: status 0 ok, 1 blocked (needs ric), 2 error (512).
    pub struct QpackDecRes {
        pub status: i64,
        pub fields: Vec<(String, String)>,
        pub ric: i64,
        pub err: i64,
    }

    pub fn make_qpackdecres(status: i64, fields: Vec<(String, String)>, ric: i64, err: i64) -> QpackDecRes {
        QpackDecRes { status, fields, ric, err }
    }

    /// RFC 9204 Section 3.2.1 entry size: len(name) + len(value) + 32.
    pub fn qpack_entry_size(name: String, value: String) -> i64 {
        al_wrap((32 + al_wrap((name.len() + value.len()))))
    }

    /// Construct an empty QPACK dynamic table bounded by max-cap and max-blocked streams.
    pub fn qpack_table_new(max_cap: i64, max_blocked: i64) -> QpackTable {
        let mc = (if (max_cap < 0) { 0 } else { (if (max_cap > hard_max_table_cap()) { hard_max_table_cap() } else { max_cap }) });
        let mb = (if (max_blocked < 0) { 0 } else { (if (max_blocked > 1024) { 1024 } else { max_blocked }) });
        make_qpacktable(
            mc,
            mc,
            0,
            0,
            0,
            0,
            0,
            mb,
            HashMap::new(),
            HashMap::new(),
            0,
            huff::acr_huff_build_table()
        )
    }

    /// Construct an encoder QPACK dynamic table storing peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY
    /// separately from the active capacity eff-cap (RFC 9204 Section 3.2.3 & Section 4.5.1.1).
    pub fn qpack_table_new_encoder(peer_max_cap: i64, eff_cap: i64, max_blocked: i64) -> Option<QpackTable> {
        if ((peer_max_cap < 0) || (eff_cap < 0)) {
            None
        } else {
            let pmc = (if (peer_max_cap > qint_max()) { qint_max() } else { peer_max_cap });
            let lim = (if (pmc < hard_max_table_cap()) { pmc } else { hard_max_table_cap() });
            let ec = (if (eff_cap > lim) { lim } else { eff_cap });
            let mb = (if (max_blocked < 0) { 0 } else { (if (max_blocked > 1024) { 1024 } else { max_blocked }) });
            make_qpacktable(
                ec,
                pmc,
                ec,
                0,
                0,
                0,
                0,
                mb,
                HashMap::new(),
                HashMap::new(),
                0,
                huff::acr_huff_build_table()
            )
        }
    }

    /// True when a QpackTable's counters, caps, and entry map length are structurally consistent.
    // local
    fn table_consistent_p(t: QpackTable) -> bool {
        let mc = qpacktable_max_cap(t);
        let cap = qpacktable_cap(t);
        let sz = qpacktable_size(t);
        let ic = qpacktable_insert_count(t);
        let dr = qpacktable_dropped_count(t);
        (
            (mc >= 0) &&
            (
                (mc <= hard_max_table_cap()) &&
                (
                    (cap >= 0) &&
                    (
                        (cap <= mc) &&
                        (
                            (sz >= 0) &&
                            ((dr >= 0) && ((ic >= dr) && (qpacktable_entries(t).len() == al_wrap((ic - dr)))))
                        )
                    )
                )
            )
        )
    }

    /// Evict oldest entries (lowest absolute indices) until current size <= target-size.
    // local
    fn evict_loop(entries: HashMap<i64, QpackEntry>, size: i64, dropped: i64, ic: i64, target: i64) -> (HashMap<i64, QpackEntry>, (i64, i64)) {
        if ((size <= target) || (dropped >= ic)) {
            cons(entries, cons((if (size < 0) { 0 } else { size }), dropped))
        } else if (!entries.contains_key(dropped)) {
            cons(entries, cons(0, ic))
        } else {
            let e = entries.get(dropped);
            let ns = al_wrap((size - qpackentry_size(e)));
            evict_loop(map_del(entries, dropped), (if (ns < 0) { 0 } else { ns }), al_wrap((dropped + 1)), ic, target)
        }
    }

    /// Set active dynamic table capacity (0 <= new-cap <= max-cap), evicting oldest entries as needed.
    pub fn qpack_table_set_cap(t: QpackTable, new_cap: i64) -> Option<QpackTable> {
        if ((!al_truthy(&(table_consistent_p(t)))) || (new_cap < 0) || (new_cap > qpacktable_max_cap(t))) {
            None
        } else {
            let ev = evict_loop(qpacktable_entries(t), qpacktable_size(t), qpacktable_dropped_count(t), qpacktable_insert_count(t), new_cap);
            make_qpacktable(
                qpacktable_max_cap(t),
                qpacktable_peer_max_cap(t),
                new_cap,
                head(tail(ev)),
                qpacktable_insert_count(t),
                tail(tail(ev)),
                qpacktable_known_received(t),
                qpacktable_max_blocked(t),
                head(ev),
                qpacktable_unacked(t),
                qpacktable_unacked_count(t),
                qpacktable_huff(t)
            )
        }
    }

    /// Insert (name, value) into the dynamic table; returns nil if entry size exceeds active capacity.
    pub fn qpack_table_insert(t: QpackTable, name: String, value: String) -> Option<QpackTable> {
        if (!al_truthy(&(table_consistent_p(t)))) {
            None
        } else {
            let esz = qpack_entry_size(name, value);
            let cap = qpacktable_cap(t);
            if (esz > cap) {
                None
            } else {
                let ic = qpacktable_insert_count(t);
                let ev = evict_loop(qpacktable_entries(t), qpacktable_size(t), qpacktable_dropped_count(t), ic, al_wrap((cap - esz)));
                let ent = make_qpackentry(ic, name, value, esz);
                make_qpacktable(
                    qpacktable_max_cap(t),
                    qpacktable_peer_max_cap(t),
                    cap,
                    al_wrap((head(tail(ev)) + esz)),
                    al_wrap((ic + 1)),
                    tail(tail(ev)),
                    qpacktable_known_received(t),
                    qpacktable_max_blocked(t),
                    map_put(head(ev), ic, ent),
                    qpacktable_unacked(t),
                    qpacktable_unacked_count(t),
                    qpacktable_huff(t)
                )
            }
        }
    }

    /// Look up a live dynamic table entry by absolute index, or nil if evicted or out of range.
    pub fn qpack_table_get_abs(t: QpackTable, abs_2: i64) -> Option<QpackEntry> {
        if ((abs_2 < qpacktable_dropped_count(t)) || (abs_2 >= qpacktable_insert_count(t))) {
            None
        } else if qpacktable_entries(t).contains_key(abs_2) {
            qpacktable_entries(t).get(abs_2)
        } else {
            None
        }
    }

    /// Scan dynamic entries from newest (abs) down to dropped for exact or name-only match; -1 on miss.
    // local
    fn dyn_find_loop(entries: HashMap<i64, QpackEntry>, abs_2: i64, dropped: i64, name: String, value: String, want_value: bool) -> i64 {
        if ((abs_2 < dropped) || (!entries.contains_key(abs_2))) {
            -1
        } else {
            let e = entries.get(abs_2);
            if ((qpackentry_name(e) == name) &&
                ((!al_truthy(&(want_value))) || (qpackentry_value(e) == value))) {
                abs_2
            } else {
                dyn_find_loop(entries, al_wrap((abs_2 - 1)), dropped, name, value, want_value)
            }
        }
    }

    /// Find the newest live dynamic table entry matching name (and value when want-value), or -1.
    pub fn qpack_table_find(t: QpackTable, name: String, value: String, want_value: bool) -> i64 {
        if (!al_truthy(&(table_consistent_p(t)))) {
            -1
        } else {
            dyn_find_loop(qpacktable_entries(t), al_wrap((qpacktable_insert_count(t) - 1)), qpacktable_dropped_count(t), name, value, want_value)
        }
    }

    /// RFC 9204 Section 4.5.1.1 wire encoding of Required Insert Count.
    pub fn qpack_encode_ric(max_cap: i64, ric: i64) -> i64 {
        let me = al_wrap(al_div(max_cap, 32));
        if ((ric <= 0) || (me <= 0)) {
            0
        } else {
            al_wrap((al_mod(ric, al_wrap((2 * me))) + 1))
        }
    }

    /// RFC 9204 Section 4.5.1.1 wire decoding of Encoded Insert Count; returns decoded RIC >= 0, or -1 on error.
    pub fn qpack_decode_ric(max_cap: i64, total_inserts: i64, enc_ric: i64) -> i64 {
        if (enc_ric == 0) {
            0
        } else if ((max_cap < 0) || (total_inserts < 0)) {
            -1
        } else {
            let me = al_wrap(al_div(max_cap, 32));
            if ((me <= 0) || (total_inserts > al_wrap((1152921504606846975 - me)))) {
                -1
            } else {
                let fr = al_wrap((2 * me));
                if ((enc_ric < 0) || (enc_ric > fr)) {
                    -1
                } else {
                    let maxv = al_wrap((total_inserts + me));
                    let maxw = al_wrap((al_wrap(al_div(maxv, fr)) * fr));
                    if (al_wrap((enc_ric - 1)) > al_wrap((1152921504606846975 - maxw))) {
                        -1
                    } else {
                        let r0 = al_wrap((maxw + al_wrap((enc_ric - 1))));
                        if (r0 <= maxv) {
                            if (r0 == 0) {
                                -1
                            } else {
                                r0
                            }
                        } else if (r0 <= fr) {
                            -1
                        } else {
                            let r1 = al_wrap((r0 - fr));
                            if (r1 <= 0) {
                                -1
                            } else {
                                r1
                            }
                        }
                    }
                }
            }
        }
    }

    /// Encode Set Dynamic Table Capacity (001xxxxx, 5-bit prefix).
    pub fn qpack_enc_set_cap(cap: i64) -> String {
        qpack_encode_int(32, 5, cap)
    }

    /// Encode Insert With Name Reference (1Txxxxxx, 6-bit prefix + value string literal).
    pub fn qpack_enc_insert_name_ref(static_: bool, idx: i64, val: String, use_huff: bool, ht: huff::Hufftable) -> String {
        concat(qpack_encode_int((if al_truthy(&(static_)) { 192 } else { 128 }), 6, idx), qpack_encode_str(0, 7, val, use_huff, ht))
    }

    /// Encode Insert With Literal Name (01Hxxxxx, 5-bit prefix name + 7-bit prefix value).
    pub fn qpack_enc_insert_literal(name: String, val: String, use_huff: bool, ht: huff::Hufftable) -> String {
        concat(qpack_encode_str(64, 5, name, use_huff, ht), qpack_encode_str(0, 7, val, use_huff, ht))
    }

    /// Encode Duplicate (000xxxxx, 5-bit prefix relative dynamic index).
    pub fn qpack_enc_duplicate(rel_idx: i64) -> String {
        qpack_encode_int(0, 5, rel_idx)
    }

    /// Encode Section Acknowledgment (1xxxxxxx, 7-bit prefix stream id).
    pub fn qpack_enc_section_ack(sid: i64) -> String {
        qpack_encode_int(128, 7, sid)
    }

    /// Encode Stream Cancellation (01xxxxxx, 6-bit prefix stream id).
    pub fn qpack_enc_stream_cancel(sid: i64) -> String {
        qpack_encode_int(64, 6, sid)
    }

    /// Encode Insert Count Increment (00xxxxxx, 6-bit prefix increment > 0).
    pub fn qpack_enc_ic_inc(inc: i64) -> String {
        qpack_encode_int(0, 6, inc)
    }

    /// Walk continuation bytes to distinguish truncation from shift overflow or value > max-val.
    // local
    fn int_trunc_loop(s: String, off: i64, acc: i64, shift: i64, max_val: i64) -> bool {
        if ((shift > 49) || (acc > max_val)) {
            None
        } else if (off >= s.len()) {
            true
        } else if (al_at(s, off) < 128) {
            None
        } else {
            let next_acc = al_wrap((acc + al_wrap(((al_at(s, off) & 127) << (shift & 63)))));
            if ((next_acc < 0) || (next_acc > max_val)) {
                None
            } else {
                int_trunc_loop(s, al_wrap((off + 1)), next_acc, al_wrap((shift + 7)), max_val)
            }
        }
    }

    /// True when a prefix integer starting at off is truncated and can still decode <= max-val.
    // local
    fn int_truncated_bounded_p(s: String, off: i64, n: i64, max_val: i64) -> bool {
        let lim = s.len();
        if (max_val < 0) {
            None
        } else if (off >= lim) {
            true
        } else {
            let maxp = al_wrap((al_wrap((1 << (n & 63))) - 1));
            if (((al_at(s, off) & maxp) < maxp) || (maxp > max_val)) {
                None
            } else {
                int_trunc_loop(s, al_wrap((off + 1)), maxp, 0, max_val)
            }
        }
    }

    /// True when a prefix integer starting at off is merely truncated (more stream bytes may complete it).
    // local
    fn int_truncated_p(s: String, off: i64, n: i64) -> bool {
        int_truncated_bounded_p(s, off, n, qint_max())
    }

    /// Maximum wire bytes for a string literal of at most max-len decoded bytes.
    /// When the Huffman H bit (bit n) is set, RFC 7541 Appendix B codes use up to 30 bits/byte + 7 pad bits.
    // local
    fn str_wire_max(s: String, off: i64, n: i64, max_len: i64) -> i64 {
        if ((off >= 0) && (off < s.len()) && (!((al_at(s, off) & al_wrap((1 << (n & 63)))) == 0))) {
            al_wrap(al_div(al_wrap((al_wrap((max_len * 30)) + 7)), 8))
        } else {
            max_len
        }
    }

    /// True when a string literal starting at off is truncated and its declared wire length fits in str-wire-max.
    // local
    fn str_truncated_p(s: String, off: i64, n: i64, max_len: i64) -> bool {
        if (max_len < 0) {
            None
        } else if (off >= s.len()) {
            true
        } else {
            let wmax = str_wire_max(s, off, n, max_len);
            let r = qpack_decode_int(s, off, n);
            if r.is_none() {
                int_truncated_bounded_p(s, off, n, wmax)
            } else {
                ((head(r) >= 0) && ((head(r) <= wmax) && (head(r) > al_wrap((s.len() - tail(r))))))
            }
        }
    }

    /// Resolve a QPACK encoder name reference: fixed table when is-st, else relative dynamic index; nil if invalid.
    // local
    fn enc_ref_name(tbl: QpackTable, is_st: bool, idx: i64) -> Option<String> {
        if al_truthy(&(is_st)) {
            if ((idx < 0) || (idx >= 99)) {
                None
            } else {
                qpack_static_name(idx)
            }
        } else {
            let e = qpack_table_get_abs(tbl, al_wrap((al_wrap((qpacktable_insert_count(tbl) - 1)) - idx)));
            if e.is_none() {
                None
            } else {
                qpackentry_name(e)
            }
        }
    }

    /// Minimum total buffer length needed for a string literal at off (plus tail following bytes),
    /// 0 when all bytes are already present, or -1 if invalid/oversized for str-wire-max.
    // local
    fn str_need_bytes(s: String, off: i64, n: i64, max_len: i64, tail_2: i64) -> i64 {
        let slen = s.len();
        if (max_len < 0) {
            -1
        } else if (off >= slen) {
            al_wrap((off + al_wrap((1 + tail_2))))
        } else {
            let wmax = str_wire_max(s, off, n, max_len);
            let r = qpack_decode_int(s, off, n);
            if r.is_none() {
                if al_truthy(&(int_truncated_bounded_p(s, off, n, wmax))) {
                    al_wrap((slen + 1))
                } else {
                    -1
                }
            } else {
                let dlen = head(r);
                let start = tail(r);
                if ((dlen < 0) || (dlen > wmax)) {
                    -1
                } else {
                    let need = al_wrap((al_wrap((start + dlen)) + tail_2));
                    if (need > slen) {
                        need
                    } else {
                        0
                    }
                }
            }
        }
    }

    /// Minimum total bytes required before the pending encoder stream instruction at offset 0 of buf
    /// can complete: returns > len(buf) when more bytes are needed, 0 when ready to decode, or -1 on error 513.
    pub fn qpack_enc_stream_need(tbl: QpackTable, buf: String) -> i64 {
        let slen = buf.len();
        if (slen == 0) {
            0
        } else {
            let b = al_at(buf, 0);
            let cap = qpacktable_cap(tbl);
            if ((b & 128) == 128) {
                if (cap < 32) {
                    -1
                } else {
                    let is_st = ((b & 64) == 64);
                    let ri = qpack_decode_int(buf, 0, 6);
                    if ri.is_none() {
                        if al_truthy(&(int_truncated_bounded_p(buf, 0, 6, (if al_truthy(&(is_st)) { 98 } else { al_wrap((qpacktable_insert_count(tbl) - 1)) })))) {
                            al_wrap((slen + 1))
                        } else {
                            -1
                        }
                    } else {
                        let nm = enc_ref_name(tbl, is_st, head(ri));
                        if nm.is_none() {
                            -1
                        } else {
                            str_need_bytes(buf, tail(ri), 7, al_wrap((al_wrap((cap - 32)) - nm.len())), 0)
                        }
                    }
                }
            } else if ((b & 192) == 64) {
                let name_max = al_wrap((cap - 32));
                let nn = str_need_bytes(buf, 0, 5, name_max, 1);
                if (!(nn == 0)) {
                    nn
                } else {
                    let rn = qpack_decode_str(buf, 0, 5, true, qpacktable_huff(tbl), name_max);
                    if rn.is_none() {
                        -1
                    } else {
                        str_need_bytes(buf, tail(rn), 7, al_wrap((name_max - head(rn).len())), 0)
                    }
                }
            } else if ((b & 224) == 32) {
                let rc = qpack_decode_int(buf, 0, 5);
                if rc.is_none() {
                    if al_truthy(&(int_truncated_bounded_p(buf, 0, 5, qpacktable_max_cap(tbl)))) {
                        al_wrap((slen + 1))
                    } else {
                        -1
                    }
                } else if ((head(rc) < 0) || (head(rc) > qpacktable_max_cap(tbl))) {
                    -1
                } else {
                    0
                }
            } else {
                let rd = qpack_decode_int(buf, 0, 5);
                if rd.is_none() {
                    if al_truthy(&(int_truncated_bounded_p(buf, 0, 5, al_wrap((qpacktable_insert_count(tbl) - 1))))) {
                        al_wrap((slen + 1))
                    } else {
                        -1
                    }
                } else {
                    0
                }
            }
        }
    }

    /// Apply Insert With Name Reference (1Txxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
    // local
    fn enc_inst_name_ref(tbl: QpackTable, s: String, off: i64, is_st: bool) -> (i64, (QpackTable, i64)) {
        let cap = qpacktable_cap(tbl);
        let ht = qpacktable_huff(tbl);
        if (cap < 32) {
            cons(2, cons(tbl, off))
        } else {
            let ri = qpack_decode_int(s, off, 6);
            if ri.is_none() {
                cons(
                    if al_truthy(&(int_truncated_bounded_p(s, off, 6, (if al_truthy(&(is_st)) { 98 } else { al_wrap((qpacktable_insert_count(tbl) - 1)) })))) {
                        1
                    } else {
                        2
                    },
                    cons(tbl, off)
                )
            } else {
                let nm = enc_ref_name(tbl, is_st, head(ri));
                if nm.is_none() {
                    cons(2, cons(tbl, off))
                } else {
                    let val_max = al_wrap((al_wrap((cap - 32)) - nm.len()));
                    if (val_max < 0) {
                        cons(2, cons(tbl, off))
                    } else {
                        let rv = qpack_decode_str(s, tail(ri), 7, true, ht, val_max);
                        if rv.is_none() {
                            cons((if al_truthy(&(str_truncated_p(s, tail(ri), 7, val_max))) { 1 } else { 2 }), cons(tbl, off))
                        } else {
                            let t2 = qpack_table_insert(tbl, nm, head(rv));
                            if t2.is_none() {
                                cons(2, cons(tbl, off))
                            } else {
                                cons(0, cons(t2, tail(rv)))
                            }
                        }
                    }
                }
            }
        }
    }

    /// Apply Insert With Literal Name (01Hxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
    // local
    fn enc_inst_lit_name(tbl: QpackTable, s: String, off: i64) -> (i64, (QpackTable, i64)) {
        let name_max = al_wrap((qpacktable_cap(tbl) - 32));
        let ht = qpacktable_huff(tbl);
        if (name_max < 0) {
            cons(2, cons(tbl, off))
        } else {
            let rn = qpack_decode_str(s, off, 5, true, ht, name_max);
            if rn.is_none() {
                cons((if al_truthy(&(str_truncated_p(s, off, 5, name_max))) { 1 } else { 2 }), cons(tbl, off))
            } else {
                let val_max = al_wrap((name_max - head(rn).len()));
                if (val_max < 0) {
                    cons(2, cons(tbl, off))
                } else {
                    let rv = qpack_decode_str(s, tail(rn), 7, true, ht, val_max);
                    if rv.is_none() {
                        cons((if al_truthy(&(str_truncated_p(s, tail(rn), 7, val_max))) { 1 } else { 2 }), cons(tbl, off))
                    } else {
                        let t2 = qpack_table_insert(tbl, head(rn), head(rv));
                        if t2.is_none() {
                            cons(2, cons(tbl, off))
                        } else {
                            cons(0, cons(t2, tail(rv)))
                        }
                    }
                }
            }
        }
    }

    /// Apply one QPACK encoder stream instruction at off; returns (status . (tbl . next-off)) where
    /// status 0 = consumed, 1 = need more bytes, 2 = QPACK_ENCODER_STREAM_ERROR (513).
    // local
    fn enc_inst_step(tbl: QpackTable, s: String, off: i64) -> (i64, (QpackTable, i64)) {
        let b = al_at(s, off);
        if ((b & 128) == 128) {
            enc_inst_name_ref(tbl, s, off, ((b & 64) == 64))
        } else if ((b & 192) == 64) {
            enc_inst_lit_name(tbl, s, off)
        } else if ((b & 224) == 32) {
            let rc = qpack_decode_int(s, off, 5);
            if rc.is_none() {
                cons(
                    (if al_truthy(&(int_truncated_bounded_p(s, off, 5, qpacktable_max_cap(tbl)))) { 1 } else { 2 }),
                    cons(tbl, off)
                )
            } else {
                let t2 = qpack_table_set_cap(tbl, head(rc));
                if t2.is_none() {
                    cons(2, cons(tbl, off))
                } else {
                    cons(0, cons(t2, tail(rc)))
                }
            }
        } else {
            let rd = qpack_decode_int(s, off, 5);
            if rd.is_none() {
                cons(
                    if al_truthy(&(int_truncated_bounded_p(s, off, 5, al_wrap((qpacktable_insert_count(tbl) - 1))))) {
                        1
                    } else {
                        2
                    },
                    cons(tbl, off)
                )
            } else {
                let e = qpack_table_get_abs(tbl, al_wrap((al_wrap((qpacktable_insert_count(tbl) - 1)) - head(rd))));
                if e.is_none() {
                    cons(2, cons(tbl, off))
                } else {
                    let t2 = qpack_table_insert(tbl, qpackentry_name(e), qpackentry_value(e));
                    if t2.is_none() {
                        cons(2, cons(tbl, off))
                    } else {
                        cons(0, cons(t2, tail(rd)))
                    }
                }
            }
        }
    }

    /// Fold encoder stream instructions over buf[off..len(buf)).
    // local
    fn enc_stream_loop(tbl: QpackTable, buf: String, off: i64) -> QpackStreamRes {
        if (off >= buf.len()) {
            make_qpackstreamres(tbl, "", 0)
        } else {
            let r = enc_inst_step(tbl, buf, off);
            if (head(r) == 0) {
                enc_stream_loop(head(tail(r)), buf, tail(tail(r)))
            } else if (head(r) == 1) {
                make_qpackstreamres(
                    tbl,
                    (&buf[off..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    0
                )
            } else {
                make_qpackstreamres(tbl, "", 513)
            }
        }
    }

    /// Apply incoming bytes from the peer's QPACK encoder stream (0x02); err=513 on protocol violation.
    pub fn qpack_apply_encoder_stream(tbl: QpackTable, buf: String) -> QpackStreamRes {
        enc_stream_loop(tbl, buf, 0)
    }

    /// Fold decoder stream (0x03) instructions over buf[off..len(buf)); err=514 on protocol violation.
    // local
    fn dec_stream_loop(tbl: QpackTable, buf: String, off: i64) -> QpackStreamRes {
        if (off >= buf.len()) {
            make_qpackstreamres(tbl, "", 0)
        } else {
            let b = al_at(buf, off);
            if ((b & 128) == 128) {
                let r = qpack_decode_int(buf, off, 7);
                if r.is_none() {
                    if al_truthy(&(int_truncated_p(buf, off, 7))) {
                        make_qpackstreamres(
                            tbl,
                            (&buf[off..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            0
                        )
                    } else {
                        make_qpackstreamres(tbl, "", 514)
                    }
                } else if (head(r) < 0) {
                    make_qpackstreamres(tbl, "", 514)
                } else {
                    let sid = head(r);
                    let ua = qpacktable_unacked(tbl);
                    if ((!ua.contains_key(sid)) || ua.get(sid).is_none()) {
                        make_qpackstreamres(tbl, "", 514)
                    } else {
                        let refs = ua.get(sid);
                        let ref_ = head(refs);
                        let rest_refs = tail(refs);
                        let ua2 = (if rest_refs.is_none() { map_del(ua, sid) } else { map_put(ua, sid, rest_refs) });
                        let uc2 = {
                            let n = al_wrap((qpacktable_unacked_count(tbl) - 1));
                            if (n < 0) {
                                0
                            } else {
                                n
                            }
                        };
                        let kr = qpacktable_known_received(tbl);
                        let kr2 = (if (qpacksecref_ric(ref_) > kr) { qpacksecref_ric(ref_) } else { kr });
                        let tbl2 = qpacktable_with_unacked_count(
                            qpacktable_with_known_received(qpacktable_with_unacked(tbl, ua2), kr2),
                            uc2
                        );
                        dec_stream_loop(tbl2, buf, tail(r))
                    }
                }
            } else if ((b & 192) == 64) {
                let r = qpack_decode_int(buf, off, 6);
                if r.is_none() {
                    if al_truthy(&(int_truncated_p(buf, off, 6))) {
                        make_qpackstreamres(
                            tbl,
                            (&buf[off..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            0
                        )
                    } else {
                        make_qpackstreamres(tbl, "", 514)
                    }
                } else if (head(r) < 0) {
                    make_qpackstreamres(tbl, "", 514)
                } else {
                    let sid = head(r);
                    let ua = qpacktable_unacked(tbl);
                    let tbl2 = if ua.contains_key(sid) {
                        {
                            let drop_n = ua.get(sid).len();
                            let uc2 = al_wrap((qpacktable_unacked_count(tbl) - drop_n));
                            qpacktable_with_unacked_count(
                                qpacktable_with_unacked(tbl, map_del(ua, sid)),
                                (if (uc2 < 0) { 0 } else { uc2 })
                            )
                        }
                    } else {
                        tbl
                    };
                    dec_stream_loop(tbl2, buf, tail(r))
                }
            } else {
                let r = qpack_decode_int(buf, off, 6);
                if r.is_none() {
                    if al_truthy(&(int_truncated_p(buf, off, 6))) {
                        make_qpackstreamres(
                            tbl,
                            (&buf[off..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            0
                        )
                    } else {
                        make_qpackstreamres(tbl, "", 514)
                    }
                } else if ((head(r) <= 0) ||
                    (head(r) > al_wrap((qpacktable_insert_count(tbl) - qpacktable_known_received(tbl))))) {
                    make_qpackstreamres(tbl, "", 514)
                } else {
                    dec_stream_loop(qpacktable_with_known_received(tbl, al_wrap((qpacktable_known_received(tbl) + head(r)))), buf, tail(r))
                }
            }
        }
    }

    /// Apply incoming bytes from the peer's QPACK decoder stream (0x03); err=514 on protocol violation.
    pub fn qpack_apply_decoder_stream(tbl: QpackTable, buf: String) -> QpackStreamRes {
        dec_stream_loop(tbl, buf, 0)
    }

    /// Fast-path static QPACK encoding for common HTTP/3 headers (zero static-table linear scan).
    // local
    fn enc_field_fast(name: String, value: String) -> String {
        if ((name == ":method") && (value == "GET")) {
            bytes_byte(209)
        } else if ((name == ":method") && (value == "POST")) {
            bytes_byte(212)
        } else if ((name == ":scheme") && (value == "https")) {
            bytes_byte(215)
        } else if ((name == ":status") && (value == "200")) {
            bytes_byte(217)
        } else if ((name == ":path") && (value == "/")) {
            bytes_byte(193)
        } else if (name == ":path") {
            concat(bytes_byte(81), qpack_encode_str(0, 7, value, None, None))
        } else if ((name == ":authority") && (value.len() > 0)) {
            concat(bytes_byte(80), qpack_encode_str(0, 7, value, None, None))
        } else if (name == "content-length") {
            if (value == "0") {
                bytes_byte(196)
            } else {
                concat(bytes_byte(84), qpack_encode_str(0, 7, value, None, None))
            }
        } else if ((name == "x-content-type-options") && (value == "nosniff")) {
            bytes_byte(253)
        } else if (name == "content-type") {
            if (value == "application/json") {
                bytes_byte(238)
            } else if (value == "text/html; charset=utf-8") {
                bytes_byte(244)
            } else if (value == "text/plain") {
                bytes_byte(245)
            } else if ((value == "application/json; charset=utf-8") || (value == "text/plain; charset=utf-8")) {
                concat(bytes_byte(95), bytes_byte(29), qpack_encode_str(0, 7, value, None, None))
            } else {
                ""
            }
        } else {
            ""
        }
    }

    /// Encode one field line using only the static table and raw literals.
    // local
    fn enc_field_static(name: String, value: String) -> String {
        let fast = enc_field_fast(name, value);
        if (fast.len() > 0) {
            fast
        } else {
            let exact = qpack_static_find(name, value, true);
            if (exact >= 0) {
                qpack_encode_int(192, 6, exact)
            } else {
                let ni = qpack_static_find(name, "", None);
                if (ni >= 0) {
                    concat(qpack_encode_int(80, 4, ni), qpack_encode_str(0, 7, value, None, None))
                } else {
                    concat(qpack_encode_str(32, 3, name, None, None), qpack_encode_str(0, 7, value, None, None))
                }
            }
        }
    }

    /// Encode static-only field lines in order.
    // local
    fn enc_fields_static(fs: Vec<(String, String)>, acc: Vec<String>) -> String {
        if fs.is_none() {
            bytes_concat(reverse(acc))
        } else {
            enc_fields_static(tail(fs), cons(enc_field_static(head(head(fs)), tail(head(fs))), acc))
        }
    }

    /// Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
    pub fn qpack_encode_field_section_static(fields: Vec<(String, String)>) -> String {
        concat(bytes_byte(0), bytes_byte(0), enc_fields_static(fields, None))
    }

    /// Decode one static-only field line at off (rejecting dynamic refs and Huffman literals), bounded by rem bytes.
    // local
    fn dec_field_static(s: String, off: i64, rem: i64) -> Option<((String, String), i64)> {
        if (rem < 0) {
            None
        } else {
            let b = al_at(s, off);
            if ((b & 192) == 192) {
                let r = qpack_decode_int(s, off, 6);
                if (r.is_none() || (head(r) < 0) || (head(r) >= 99)) {
                    None
                } else {
                    cons(cons(qpack_static_name(head(r)), qpack_static_val(head(r))), tail(r))
                }
            } else if ((b & 208) == 80) {
                let r = qpack_decode_int(s, off, 4);
                if (r.is_none() || (head(r) < 0) || (head(r) >= 99)) {
                    None
                } else {
                    let nm = qpack_static_name(head(r));
                    let vbud = al_wrap((rem - nm.len()));
                    if (vbud < 0) {
                        None
                    } else {
                        let v = qpack_decode_str(s, tail(r), 7, None, None, vbud);
                        if v.is_none() {
                            None
                        } else {
                            cons(cons(nm, head(v)), tail(v))
                        }
                    }
                }
            } else if ((b & 224) == 32) {
                let nm = qpack_decode_str(s, off, 3, None, None, rem);
                if nm.is_none() {
                    None
                } else {
                    let vbud = al_wrap((rem - head(nm).len()));
                    if (vbud < 0) {
                        None
                    } else {
                        let v = qpack_decode_str(s, tail(nm), 7, None, None, vbud);
                        if v.is_none() {
                            None
                        } else {
                            cons(cons(head(nm), head(v)), tail(v))
                        }
                    }
                }
            } else {
                None
            }
        }
    }

    /// Decode static-only field lines enforcing RFC 9114 field section size and line limits before allocating literals.
    // local
    fn dec_fields_static(s: String, off: i64, size: i64, n: i64, acc: Vec<(String, String)>) -> Option<Vec<(String, String)>> {
        if (off >= s.len()) {
            reverse(acc)
        } else if (n >= max_field_lines()) {
            None
        } else {
            let r = dec_field_static(s, off, al_wrap((al_wrap((max_field_section_size() - size)) - 32)));
            if r.is_none() {
                None
            } else {
                let sz = al_wrap((size + al_wrap((32 + al_wrap((head(head(r)).len() + tail(head(r)).len()))))));
                if (sz > max_field_section_size()) {
                    None
                } else {
                    dec_fields_static(s, tail(r), sz, al_wrap((n + 1)), cons(head(r), acc))
                }
            }
        }
    }

    /// Decode a static-only field section (zero RIC, non-negative base, no dynamic refs or Huffman).
    pub fn qpack_decode_field_section_static(s: String) -> Option<Vec<(String, String)>> {
        let ric = qpack_decode_int(s, 0, 8);
        if (ric.is_none() ||
            (!(head(ric) == 0)) ||
            (tail(ric) >= s.len()) ||
            ((al_at(s, tail(ric)) & 128) == 128)) {
            None
        } else {
            let base = qpack_decode_int(s, tail(ric), 7);
            if base.is_none() {
                None
            } else {
                dec_fields_static(s, tail(base), 0, 0, None)
            }
        }
    }

    /// Minimum referenced absolute index across a stream's unacknowledged sections.
    // local
    fn refs_min_abs(rs: Vec<QpackSecRef>, best: i64) -> i64 {
        if rs.is_none() {
            best
        } else {
            let m = qpacksecref_min_ref(head(rs));
            refs_min_abs(tail(rs), (if (m < best) { m } else { best }))
        }
    }

    /// Minimum referenced absolute index across all streams in unacked, bounded above by best.
    // local
    fn unacked_min_abs(ua: HashMap<i64, Vec<QpackSecRef>>, ks: Vec<i64>, best: i64) -> i64 {
        if ks.is_none() {
            best
        } else {
            unacked_min_abs(ua, tail(ks), refs_min_abs(ua.get(head(ks)), best))
        }
    }

    /// Exclusive upper bound on absolute indices safe to evict (never evict unacked or >= known-received).
    // local
    fn safe_evict_limit(tbl: QpackTable, cur_min_abs: i64) -> i64 {
        let kr = qpacktable_known_received(tbl);
        let u = if (qpacktable_unacked_count(tbl) <= 0) {
            kr
        } else {
            unacked_min_abs(qpacktable_unacked(tbl), map_keys(qpacktable_unacked(tbl)), kr)
        };
        if ((cur_min_abs >= 0) && (cur_min_abs < u)) {
            cur_min_abs
        } else {
            u
        }
    }

    /// True when evicting only entries strictly below lim suffices to bring table size <= target.
    // local
    fn can_evict_to(entries: HashMap<i64, QpackEntry>, size: i64, dropped: i64, lim: i64, target: i64) -> bool {
        if (size <= target) {
            true
        } else if ((dropped >= lim) || (!entries.contains_key(dropped))) {
            None
        } else {
            let ns = al_wrap((size - qpackentry_size(entries.get(dropped))));
            can_evict_to(entries, (if (ns < 0) { 0 } else { ns }), al_wrap((dropped + 1)), lim, target)
        }
    }

    /// True when any unacknowledged section in rs has Required Insert Count > known-received.
    // local
    fn refs_blocking_p(rs: Vec<QpackSecRef>, kr: i64) -> bool {
        if rs.is_none() {
            None
        } else if (qpacksecref_ric(head(rs)) > kr) {
            true
        } else {
            refs_blocking_p(tail(rs), kr)
        }
    }

    /// Count streams with at least one potentially blocking unacknowledged section.
    // local
    fn count_blocked_loop(ua: HashMap<i64, Vec<QpackSecRef>>, ks: Vec<i64>, kr: i64, acc: i64) -> i64 {
        if ks.is_none() {
            acc
        } else {
            count_blocked_loop(ua, tail(ks), kr, (if al_truthy(&(refs_blocking_p(ua.get(head(ks)), kr))) { al_wrap((acc + 1)) } else { acc }))
        }
    }

    /// Number of currently potentially-blocking streams tracked by encoder table tbl (RFC 9204 Section 2.1.2).
    pub fn qpack_table_blocked_count(tbl: QpackTable) -> i64 {
        if (qpacktable_unacked_count(tbl) <= 0) {
            0
        } else {
            count_blocked_loop(qpacktable_unacked(tbl), map_keys(qpacktable_unacked(tbl)), qpacktable_known_received(tbl), 0)
        }
    }

    /// True when stream sid is permitted to emit a blocking section (RIC > known-received) under max-blocked.
    // local
    fn can_block_stream(tbl: QpackTable, sid: i64) -> bool {
        let mb = qpacktable_max_blocked(tbl);
        if (mb <= 0) {
            None
        } else if ((sid >= 0) &&
            qpacktable_unacked(tbl).contains_key(sid) &&
            al_truthy(&(refs_blocking_p(qpacktable_unacked(tbl).get(sid), qpacktable_known_received(tbl))))) {
            true
        } else {
            (qpack_table_blocked_count(tbl) < mb)
        }
    }

    /// Encode a literal field line with static name ref when available, else literal name.
    // local
    fn enc_lit_field(sni: i64, name: String, value: String, use_huff: bool, ht: huff::Hufftable) -> String {
        if (sni >= 0) {
            concat(qpack_encode_int(80, 4, sni), qpack_encode_str(0, 7, value, use_huff, ht))
        } else {
            concat(qpack_encode_str(32, 3, name, use_huff, ht), qpack_encode_str(0, 7, value, use_huff, ht))
        }
    }

    /// Encode one field line with safe eviction and peer blocked-stream enforcement; tracks (max-abs . min-abs).
    /// Returns (tbl . (inst-str . (field-line-str . (max-abs . min-abs)))).
    // local
    fn enc_field_dyn(tbl: QpackTable, base: i64, name: String, value: String, use_huff: bool, can_block: bool, max_abs: i64, min_abs: i64) -> (QpackTable, (String, (String, (i64, i64)))) {
        let ht = qpacktable_huff(tbl);
        let fast = enc_field_fast(name, value);
        let mm = cons(max_abs, min_abs);
        if (fast.len() > 0) {
            cons(tbl, cons("", cons(fast, mm)))
        } else {
            let sexact = qpack_static_find(name, value, true);
            if (sexact >= 0) {
                cons(tbl, cons("", cons(qpack_encode_int(192, 6, sexact), mm)))
            } else {
                let max_ref = if al_truthy(&(can_block)) {
                    al_wrap((qpacktable_insert_count(tbl) - 1))
                } else {
                    al_wrap((qpacktable_known_received(tbl) - 1))
                };
                let dexact = dyn_find_loop(qpacktable_entries(tbl), max_ref, qpacktable_dropped_count(tbl), name, value, true);
                if (dexact >= 0) {
                    let line = if (dexact < base) {
                        qpack_encode_int(128, 6, al_wrap((al_wrap((base - 1)) - dexact)))
                    } else {
                        qpack_encode_int(16, 4, al_wrap((dexact - base)))
                    };
                    let nmax = (if (dexact > max_abs) { dexact } else { max_abs });
                    let nmin = (if ((min_abs < 0) || (dexact < min_abs)) { dexact } else { min_abs });
                    cons(tbl, cons("", cons(line, cons(nmax, nmin))))
                } else {
                    let esz = qpack_entry_size(name, value);
                    let cap = qpacktable_cap(tbl);
                    let sni = qpack_static_find(name, "", None);
                    let lit = enc_lit_field(sni, name, value, use_huff, ht);
                    let already = ((!al_truthy(&(can_block))) && (qpack_table_find(tbl, name, value, true) >= 0));
                    let ev_lim = safe_evict_limit(tbl, min_abs);
                    let safe_ins = if (!al_truthy(&(already))) {
                        if (cap > 0) {
                            if (esz <= cap) {
                                can_evict_to(qpacktable_entries(tbl), qpacktable_size(tbl), qpacktable_dropped_count(tbl), ev_lim, al_wrap((cap - esz)))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    if (!al_truthy(&(safe_ins))) {
                        cons(tbl, cons("", cons(lit, mm)))
                    } else {
                        let dni = (if (sni >= 0) { -1 } else { qpack_table_find(tbl, name, "", None) });
                        let inst = (if (sni >= 0) { qpack_enc_insert_name_ref(true, sni, value, use_huff, ht) } else { (if (dni >= 0) { qpack_enc_insert_name_ref(None, al_wrap((al_wrap((qpacktable_insert_count(tbl) - 1)) - dni)), value, use_huff, ht) } else { qpack_enc_insert_literal(name, value, use_huff, ht) }) });
                        let t2 = qpack_table_insert(tbl, name, value);
                        if t2.is_none() {
                            cons(tbl, cons("", cons(lit, mm)))
                        } else if (!al_truthy(&(can_block))) {
                            cons(t2, cons(inst, cons(lit, mm)))
                        } else {
                            let nabs = al_wrap((qpacktable_insert_count(t2) - 1));
                            let line = qpack_encode_int(16, 4, al_wrap((nabs - base)));
                            let nmax = (if (nabs > max_abs) { nabs } else { max_abs });
                            let nmin = (if ((min_abs < 0) || (nabs < min_abs)) { nabs } else { min_abs });
                            cons(t2, cons(inst, cons(line, cons(nmax, nmin))))
                        }
                    }
                }
            }
        }
    }

    /// Fold dynamic field line encoding across fields with fixed Base = initial insert-count.
    // local
    fn enc_fields_dyn_loop(tbl: QpackTable, sid: i64, base: i64, fs: Vec<(String, String)>, use_huff: bool, can_block: bool, insts: Vec<String>, lines: Vec<String>, max_abs: i64, min_abs: i64) -> QpackEncRes {
        if fs.is_none() {
            let ric = (if (max_abs < 0) { 0 } else { al_wrap((max_abs + 1)) });
            let eric = qpack_encode_ric(qpacktable_peer_max_cap(tbl), ric);
            let prefix = (if (ric == 0) { concat(bytes_byte(0), bytes_byte(0)) } else { (if (base >= ric) { concat(qpack_encode_int(0, 8, eric), qpack_encode_int(0, 7, al_wrap((base - ric)))) } else { concat(qpack_encode_int(0, 8, eric), qpack_encode_int(128, 7, al_wrap((al_wrap((ric - base)) - 1)))) }) });
            let tbl2 = if (ric <= 0) {
                tbl
            } else {
                {
                    let ua = qpacktable_unacked(tbl);
                    let prev = (if ua.contains_key(sid) { ua.get(sid) } else { None });
                    qpacktable_with_unacked_count(
                        qpacktable_with_unacked(tbl, map_put(ua, sid, append(prev, vec![make_qpacksecref(ric, min_abs)]))),
                        al_wrap((qpacktable_unacked_count(tbl) + 1))
                    )
                }
            };
            make_qpackencres(
                tbl2,
                bytes_concat(reverse(insts)),
                concat(prefix, bytes_concat(reverse(lines))),
                ric
            )
        } else {
            let f = head(fs);
            let r = enc_field_dyn(tbl, base, head(f), tail(f), use_huff, can_block, max_abs, min_abs);
            let t2 = head(r);
            let inst = head(tail(r));
            let line = head(tail(tail(r)));
            let mm = tail(tail(tail(r)));
            enc_fields_dyn_loop(t2, sid, base, tail(fs), use_huff, can_block, (if (inst.len() > 0) { cons(inst, insts) } else { insts }), cons(line, lines), head(mm), tail(mm))
        }
    }

    /// Encode a field section for stream sid using QPACK dynamic table tbl (static-only when cap == 0
    /// or when tracked unacknowledged sections reach max-unacked-sections).
    pub fn qpack_encode_section_stream(tbl: QpackTable, sid: i64, fields: Vec<(String, String)>, use_huff: bool) -> QpackEncRes {
        if ((qpacktable_cap(tbl) <= 0) || (qpacktable_unacked_count(tbl) >= max_unacked_sections())) {
            make_qpackencres(tbl, "", qpack_encode_field_section_static(fields), 0)
        } else {
            enc_fields_dyn_loop(tbl, sid, qpacktable_insert_count(tbl), fields, use_huff, can_block_stream(tbl, sid), None, None, -1, -1)
        }
    }

    /// Encode a field section using QPACK dynamic table tbl without an explicit stream id (sid = -1).
    pub fn qpack_encode_section_dyn(tbl: QpackTable, fields: Vec<(String, String)>, use_huff: bool) -> QpackEncRes {
        qpack_encode_section_stream(tbl, -1, fields, use_huff)
    }

    /// Look up a dynamic entry at abs-idx, verifying it is strictly below ric and not evicted.
    // local
    fn dyn_checked(tbl: QpackTable, abs_2: i64, ric: i64) -> Option<QpackEntry> {
        if ((abs_2 < 0) || (abs_2 >= ric)) {
            None
        } else {
            qpack_table_get_abs(tbl, abs_2)
        }
    }

    /// Decode one dynamic-capable RFC 9204 Section 4.5 field line at off, validating indices and enforcing rem budget first.
    // local
    fn dec_field_dyn(tbl: QpackTable, base: i64, ric: i64, s: String, off: i64, rem: i64) -> Option<((String, String), i64)> {
        if (rem < 0) {
            None
        } else {
            let b = al_at(s, off);
            let ht = qpacktable_huff(tbl);
            if ((b & 128) == 128) {
                let is_st = ((b & 64) == 64);
                let r = qpack_decode_int(s, off, 6);
                if r.is_none() {
                    None
                } else if al_truthy(&(is_st)) {
                    if ((head(r) < 0) || (head(r) >= 99)) {
                        None
                    } else {
                        cons(cons(qpack_static_name(head(r)), qpack_static_val(head(r))), tail(r))
                    }
                } else {
                    let e = dyn_checked(tbl, al_wrap((al_wrap((base - 1)) - head(r))), ric);
                    if e.is_none() {
                        None
                    } else {
                        cons(cons(qpackentry_name(e), qpackentry_value(e)), tail(r))
                    }
                }
            } else if ((b & 240) == 16) {
                let r = qpack_decode_int(s, off, 4);
                if r.is_none() {
                    None
                } else {
                    let e = dyn_checked(tbl, al_wrap((base + head(r))), ric);
                    if e.is_none() {
                        None
                    } else {
                        cons(cons(qpackentry_name(e), qpackentry_value(e)), tail(r))
                    }
                }
            } else if ((b & 192) == 64) {
                let is_st = ((b & 16) == 16);
                let r = qpack_decode_int(s, off, 4);
                if r.is_none() {
                    None
                } else {
                    let nm = if al_truthy(&(is_st)) {
                        (if ((head(r) < 0) || (head(r) >= 99)) { None } else { qpack_static_name(head(r)) })
                    } else {
                        {
                            let e = dyn_checked(tbl, al_wrap((al_wrap((base - 1)) - head(r))), ric);
                            if e.is_none() {
                                None
                            } else {
                                qpackentry_name(e)
                            }
                        }
                    };
                    if nm.is_none() {
                        None
                    } else {
                        let vbud = al_wrap((rem - nm.len()));
                        if (vbud < 0) {
                            None
                        } else {
                            let v = qpack_decode_str(s, tail(r), 7, true, ht, vbud);
                            if v.is_none() {
                                None
                            } else {
                                cons(cons(nm, head(v)), tail(v))
                            }
                        }
                    }
                }
            } else if ((b & 224) == 32) {
                let nm = qpack_decode_str(s, off, 3, true, ht, rem);
                if nm.is_none() {
                    None
                } else {
                    let vbud = al_wrap((rem - head(nm).len()));
                    if (vbud < 0) {
                        None
                    } else {
                        let v = qpack_decode_str(s, tail(nm), 7, true, ht, vbud);
                        if v.is_none() {
                            None
                        } else {
                            cons(cons(head(nm), head(v)), tail(v))
                        }
                    }
                }
            } else if ((b & 240) == 0) {
                let r = qpack_decode_int(s, off, 3);
                if r.is_none() {
                    None
                } else {
                    let e = dyn_checked(tbl, al_wrap((base + head(r))), ric);
                    if e.is_none() {
                        None
                    } else {
                        let vbud = al_wrap((rem - qpackentry_name(e).len()));
                        if (vbud < 0) {
                            None
                        } else {
                            let v = qpack_decode_str(s, tail(r), 7, true, ht, vbud);
                            if v.is_none() {
                                None
                            } else {
                                cons(cons(qpackentry_name(e), head(v)), tail(v))
                            }
                        }
                    }
                }
            } else {
                None
            }
        }
    }

    /// Decode dynamic field lines until end of section, enforcing size and line-count limits before decoding literals.
    // local
    fn dec_fields_dyn_loop(tbl: QpackTable, base: i64, ric: i64, s: String, off: i64, size: i64, n: i64, acc: Vec<(String, String)>) -> QpackDecRes {
        if (off >= s.len()) {
            make_qpackdecres(0, reverse(acc), ric, 0)
        } else if (n >= max_field_lines()) {
            make_qpackdecres(2, None, 0, 512)
        } else {
            let r = dec_field_dyn(tbl, base, ric, s, off, al_wrap((al_wrap((max_field_section_size() - size)) - 32)));
            if r.is_none() {
                make_qpackdecres(2, None, 0, 512)
            } else {
                let sz = al_wrap((size + al_wrap((32 + al_wrap((head(head(r)).len() + tail(head(r)).len()))))));
                if (sz > max_field_section_size()) {
                    make_qpackdecres(2, None, 0, 512)
                } else {
                    dec_fields_dyn_loop(tbl, base, ric, s, tail(r), sz, al_wrap((n + 1)), cons(head(r), acc))
                }
            }
        }
    }

    /// Decode a QPACK field section against dynamic table tbl: returns status 0 (ok), 1 (blocked on ric),
    /// or 2 (QPACK_DECOMPRESSION_FAILED = 512).
    pub fn qpack_decode_section_dyn(tbl: QpackTable, s: String) -> QpackDecRes {
        let eric = qpack_decode_int(s, 0, 8);
        if (eric.is_none() || (tail(eric) >= s.len())) {
            make_qpackdecres(2, None, 0, 512)
        } else {
            let ric = qpack_decode_ric(qpacktable_max_cap(tbl), qpacktable_insert_count(tbl), head(eric));
            if (ric < 0) {
                make_qpackdecres(2, None, 0, 512)
            } else if (ric > qpacktable_insert_count(tbl)) {
                make_qpackdecres(1, None, ric, 0)
            } else {
                let sb = al_at(s, tail(eric));
                let neg = ((sb & 128) == 128);
                let db = qpack_decode_int(s, tail(eric), 7);
                if db.is_none() {
                    make_qpackdecres(2, None, 0, 512)
                } else {
                    let base = if al_truthy(&(neg)) {
                        al_wrap((al_wrap((ric - head(db))) - 1))
                    } else {
                        al_wrap((ric + head(db)))
                    };
                    if (base < 0) {
                        make_qpackdecres(2, None, 0, 512)
                    } else {
                        dec_fields_dyn_loop(tbl, base, ric, s, tail(db), 0, 0, None)
                    }
                }
            }
        }
    }

}

