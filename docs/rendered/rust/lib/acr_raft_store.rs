// [Alien pure view (rust) | 88 fns, 6 structs | 21 effectful]
// effects: spawn=3
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_raft_store {
    // export: walentry, make-walentry, walentry-term, walentry-index, walentry-tag, walentry-key, walentry-v1, walentry-v2, raftrecovered, make-raftrecovered, raftrecovered-term, raftrecovered-voted-for, raftrecovered-voters, raftrecovered-snap-index, raftrecovered-snap-term, raftrecovered-snap-voters, raftrecovered-snap-kv, raftrecovered-entries, raftrecovered-truncated-tail, raftstorereply, storeack, storerecres, raftstoremsg, storeinitnode, storesavemeta, storeappend, storetruncate, storesavesnap, storeclosenode, storeshutdown, voters-init, voters-has, voters-add, voters-rem, parse-node-id, map-copy-range, map-drop-range, raft-store-node-dir, raft-store-recover-dir, raft-store-actor-start

    use result::*;

    /// One serializable Raft log entry stored in wal.bin.
    pub struct WalEntry {
        pub term: i64,
        pub index: i64,
        pub tag: Symbol,
        pub key: String,
        pub v1: String,
        pub v2: String,
    }

    pub fn make_walentry(term: i64, index: i64, tag: Symbol, key: String, v1: String, v2: String) -> WalEntry {
        WalEntry { term, index, tag, key, v1, v2 }
    }

    /// Full persistent state recovered from a replica's on-disk data directory.
    pub struct RaftRecovered {
        pub term: i64,
        pub voted_for: Option<i64>,
        pub voters: Vec<i64>,
        pub snap_index: i64,
        pub snap_term: i64,
        pub snap_voters: Vec<i64>,
        pub snap_kv: HashMap<String, String>,
        pub entries: Vec<WalEntry>,
        pub truncated_tail: bool,
    }

    pub fn make_raftrecovered(term: i64, voted_for: Option<i64>, voters: Vec<i64>, snap_index: i64, snap_term: i64, snap_voters: Vec<i64>, snap_kv: HashMap<String, String>, entries: Vec<WalEntry>, truncated_tail: bool) -> RaftRecovered {
        RaftRecovered { term, voted_for, voters, snap_index, snap_term, snap_voters, snap_kv, entries, truncated_tail }
    }

    /// Synchronous replies sent by the cluster storage actor back to replicas and router.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftStoreReply {
        StoreAck(bool, String),
        StoreRecRes(Result<RaftRecovered, String>),
    }

    /// Commands accepted by the per-cluster durable storage actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RaftStoreMsg {
        StoreInitNode(i64, Vec<i64>, Pid<RaftStoreReply>),
        StoreSaveMeta(i64, i64, Option<i64>, Vec<i64>, Vec<i64>, Pid<RaftStoreReply>),
        StoreAppend(i64, Vec<WalEntry>, Pid<RaftStoreReply>),
        StoreTruncate(i64, i64, Pid<RaftStoreReply>),
        StoreSaveSnap(i64, i64, Option<i64>, Vec<i64>, i64, i64, Vec<i64>, HashMap<String, String>, Vec<WalEntry>, Pid<RaftStoreReply>),
        StoreCloseNode(i64, Pid<RaftStoreReply>),
        StoreShutdown(Pid<RaftStoreReply>),
    }

    /// Build initial sorted voter list (i ... n-1).
    // local
    fn voters_init_loop(i: i64, n: i64, acc: Vec<i64>) -> Vec<i64> {
        if (i >= n) {
            reverse(acc)
        } else {
            voters_init_loop(al_wrap((i + 1)), n, cons(i, acc))
        }
    }

    /// Build initial voter list (0 1 ... n-1) for n nodes.
    pub fn voters_init(n: i64) -> Vec<i64> {
        voters_init_loop(0, n, None)
    }

    /// True when id is present in voter list vs.
    pub fn voters_has(vs: Vec<i64>, id: i64) -> bool {
        if vs.is_none() {
            None
        } else if (head(vs) == id) {
            true
        } else {
            voters_has(tail(vs), id)
        }
    }

    /// Reverse-prepend an i64 prefix onto tail in O(1) stack.
    // local
    fn rev_i64_onto(pre: Vec<i64>, tail_2: Vec<i64>) -> Vec<i64> {
        if pre.is_none() {
            tail_2
        } else {
            rev_i64_onto(tail(pre), cons(head(pre), tail_2))
        }
    }

    /// Tail-recursive insertion of id into sorted voter list vs without duplicates (O(1) stack).
    // local
    fn voters_add_go(vs: Vec<i64>, id: i64, pre: Vec<i64>) -> Vec<i64> {
        if vs.is_none() {
            rev_i64_onto(pre, vec![id])
        } else if (head(vs) == id) {
            rev_i64_onto(pre, vs)
        } else if (id < head(vs)) {
            rev_i64_onto(pre, cons(id, vs))
        } else {
            voters_add_go(tail(vs), id, cons(head(vs), pre))
        }
    }

    /// Insert id into sorted voter list vs without duplicates.
    pub fn voters_add(vs: Vec<i64>, id: i64) -> Vec<i64> {
        voters_add_go(vs, id, None)
    }

    /// Tail-recursive removal of id from voter list vs (O(1) stack).
    // local
    fn voters_rem_go(vs: Vec<i64>, id: i64, pre: Vec<i64>) -> Vec<i64> {
        if vs.is_none() {
            reverse(pre)
        } else if (head(vs) == id) {
            rev_i64_onto(pre, tail(vs))
        } else {
            voters_rem_go(tail(vs), id, cons(head(vs), pre))
        }
    }

    /// Remove id from voter list vs.
    pub fn voters_rem(vs: Vec<i64>, id: i64) -> Vec<i64> {
        voters_rem_go(vs, id, None)
    }

    /// Parse a non-negative decimal node ID string (rejecting 61-bit fixnum overflow), or -1 if malformed.
    // local
    fn parse_node_id_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
        if (i >= n) {
            acc
        } else {
            let c = al_at(s, i);
            if ((c >= 48) && (c <= 57)) {
                let d = al_wrap((c - 48));
                if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                    -1
                } else {
                    parse_node_id_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
                }
            } else {
                -1
            }
        }
    }

    /// Parse node ID from config entry key string, returning -1 if invalid.
    pub fn parse_node_id(s: String) -> i64 {
        if (s.len() == 0) {
            -1
        } else {
            parse_node_id_loop(s, 0, s.len(), 0)
        }
    }

    /// Encode an unsigned 16-bit integer as 2 big-endian bytes.
    // local
    fn enc_u16(v: i64) -> String {
        concat(bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Encode an unsigned 32-bit integer as 4 big-endian bytes.
    // local
    fn enc_u32(v: i64) -> String {
        concat(bytes_byte(((v >> 24) & 255)), bytes_byte(((v >> 16) & 255)), bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Encode a 64-bit integer as 8 big-endian bytes.
    // local
    fn enc_i64(v: i64) -> String {
        concat(enc_u32(((v >> 32) & 4294967295)), enc_u32((v & 4294967295)))
    }

    /// Decode an unsigned 16-bit big-endian integer at off.
    // local
    fn dec_u16(s: String, off: i64) -> i64 {
        (al_wrap((al_at(s, off) << 8)) | al_at(s, al_wrap((off + 1))))
    }

    /// Decode an unsigned 32-bit big-endian integer at off.
    // local
    fn dec_u32(s: String, off: i64) -> i64 {
        (al_wrap((al_at(s, off) << 24)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 16)) | (al_wrap((al_at(s, al_wrap((off + 2))) << 8)) | al_at(s, al_wrap((off + 3))))))
    }

    /// Decode an unsigned 60-bit big-endian integer at off, returning -1 if >= 2^60.
    // local
    fn dec_u60(s: String, off: i64) -> i64 {
        let hi = dec_u32(s, off);
        let lo = dec_u32(s, al_wrap((off + 4)));
        if (hi >= 268435456) {
            -1
        } else {
            (al_wrap((hi << 32)) | lo)
        }
    }

    /// Encode a length-prefixed (u32) byte string.
    // local
    fn enc_str(s: String) -> String {
        concat(enc_u32(s.len()), s)
    }

    /// Decode a length-prefixed (u32) byte string at off, returning (cons str next-off) or nil.
    // local
    fn dec_str(s: String, off: i64, end: i64) -> Option<(String, i64)> {
        if (al_wrap((off + 4)) > end) {
            None
        } else {
            let n = dec_u32(s, off);
            let s0 = al_wrap((off + 4));
            let s1 = al_wrap((s0 + n));
            if ((n < 0) || (s1 > end)) {
                None
            } else {
                cons((&s[s0..s1] /* approximate: byte-string sub, panics off a UTF-8 boundary */), s1)
            }
        }
    }

    /// Encode a list of i64 voter IDs with a leading u32 count.
    // local
    fn enc_i64_list(xs: Vec<i64>, acc: Vec<String>) -> String {
        if xs.is_none() {
            bytes_concat(reverse(acc))
        } else {
            enc_i64_list(tail(xs), cons(enc_i64(head(xs)), acc))
        }
    }

    /// Encode voter list with count prefix.
    // local
    fn enc_voters(vs: Vec<i64>) -> String {
        concat(enc_u32(vs.len()), enc_i64_list(vs, None))
    }

    /// Decode count non-negative 60-bit voter IDs starting at off.
    // local
    fn dec_voters_loop(s: String, off: i64, end: i64, rem: i64, acc: Vec<i64>) -> Option<(Vec<i64>, i64)> {
        if (rem == 0) {
            cons(reverse(acc), off)
        } else if (al_wrap((off + 8)) > end) {
            None
        } else {
            let vid = dec_u60(s, off);
            if (vid < 0) {
                None
            } else {
                dec_voters_loop(s, al_wrap((off + 8)), end, al_wrap((rem - 1)), cons(vid, acc))
            }
        }
    }

    /// Decode a count-prefixed voter list at off.
    // local
    fn dec_voters(s: String, off: i64, end: i64) -> Option<(Vec<i64>, i64)> {
        if (al_wrap((off + 4)) > end) {
            None
        } else {
            let cnt = dec_u32(s, off);
            if ((cnt < 0) || (cnt > 4096)) {
                None
            } else {
                dec_voters_loop(s, al_wrap((off + 4)), end, cnt, None)
            }
        }
    }

    /// Encode a single WalEntry into binary bytes.
    // local
    fn enc_wal_entry(e: WalEntry) -> String {
        let ts = walentry_tag(e).to_string();
        concat(enc_i64(walentry_term(e)), enc_i64(walentry_index(e)), enc_u16(ts.len()), ts, enc_str(walentry_key(e)), enc_str(walentry_v1(e)), enc_str(walentry_v2(e)))
    }

    /// Map serialized tag string back to a canonical Raft command symbol.
    // local
    fn tag_from_str(s: String) -> Symbol {
        if (s == "put") {
            sym("put")
        } else if (s == "del") {
            sym("del")
        } else if (s == "cas") {
            sym("cas")
        } else if (s == "noop") {
            sym("noop")
        } else if (s == "cfg-add") {
            sym("cfg-add")
        } else if (s == "cfg-rem") {
            sym("cfg-rem")
        } else {
            string_to_symbol(s)
        }
    }

    /// Decode one WalEntry at off within [off, end), enforcing non-negative term and index >= 1.
    // local
    fn dec_wal_entry(s: String, off: i64, end: i64) -> Option<(WalEntry, i64)> {
        if (al_wrap((off + 18)) > end) {
            None
        } else {
            let tm = dec_u60(s, off);
            let idx = dec_u60(s, al_wrap((off + 8)));
            let tlen = dec_u16(s, al_wrap((off + 16)));
            let t_end = al_wrap((al_wrap((off + 18)) + tlen));
            if ((tm < 0) || (idx < 1) || (t_end > end)) {
                None
            } else {
                let kr = dec_str(s, t_end, end);
                if kr.is_none() {
                    None
                } else {
                    let v1r = dec_str(s, tail(kr), end);
                    if v1r.is_none() {
                        None
                    } else {
                        let v2r = dec_str(s, tail(v1r), end);
                        if v2r.is_none() {
                            None
                        } else {
                            cons(
                                make_walentry(
                                    tm,
                                    idx,
                                    tag_from_str((&s[al_wrap((off + 18))..t_end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                                    head(kr),
                                    head(v1r),
                                    head(v2r)
                                ),
                                tail(v2r)
                            )
                        }
                    }
                }
            }
        }
    }

    /// Encode a list of WalEntry records.
    // local
    fn enc_entries_loop(es: Vec<WalEntry>, acc: Vec<String>) -> String {
        if es.is_none() {
            bytes_concat(reverse(acc))
        } else {
            enc_entries_loop(tail(es), cons(enc_wal_entry(head(es)), acc))
        }
    }

    /// Decode rem WalEntry records starting at off.
    // local
    fn dec_entries_loop(s: String, off: i64, end: i64, rem: i64, acc: Vec<WalEntry>) -> Option<(Vec<WalEntry>, i64)> {
        if (rem == 0) {
            cons(reverse(acc), off)
        } else {
            let er = dec_wal_entry(s, off, end);
            if er.is_none() {
                None
            } else {
                dec_entries_loop(s, tail(er), end, al_wrap((rem - 1)), cons(head(er), acc))
            }
        }
    }

    /// Append a 4-byte big-endian CRC32C checksum over payload.
    // local
    fn seal_crc(payload: String) -> String {
        concat(payload, enc_u32(bytes_crc32c(payload, 0, payload.len())))
    }

    /// Verify trailing 4-byte big-endian CRC32C checksum of blob.
    // local
    fn verify_crc(blob: String) -> bool {
        let n = blob.len();
        ((n >= 4) && (bytes_crc32c(blob, 0, al_wrap((n - 4))) == dec_u32(blob, al_wrap((n - 4)))))
    }

    /// Initial previous-frame CRC seed for a fresh RWL2 WAL header ("RWL2" as u32).
    // local
    fn wal_init_crc() -> i64 {
        1381452850
    }

    /// Compute chained header-covered CRC32C over domain tag, previous frame CRC, length, and body.
    // local
    fn wal_body_crc(prev_crc: i64, len_be: String, body: String) -> i64 {
        let buf = concat("RWLF", enc_u32(prev_crc), len_be, body);
        bytes_crc32c(buf, 0, buf.len())
    }

    /// Wrap a WAL record body with [u32 len][u32 chained-crc][body], returning (cons bytes frame-crc).
    // local
    fn frame_wal_rec(prev_crc: i64, body: String) -> (String, i64) {
        let lbe = enc_u32(body.len());
        let crc = wal_body_crc(prev_crc, lbe, body);
        cons(concat(lbe, enc_u32(crc), body), crc)
    }

    /// Encode hard-state body shared by meta.bin and WAL-META records.
    // local
    fn enc_meta_body(term: i64, voted_for: Option<i64>, voters: Vec<i64>) -> String {
        concat(enc_i64(term), bytes_byte((if voted_for.is_none() { 0 } else { 1 })), enc_i64((if voted_for.is_none() { 0 } else { voted_for })), enc_voters(voters))
    }

    /// Decode hard-state body at [off, end), returning #(term voted-for voters next-off) or nil.
    // local
    fn dec_meta_body(s: String, off: i64, end: i64) -> Option<(i64, Option<i64>, Vec<i64>, i64)> {
        if (al_wrap((off + 17)) > end) {
            None
        } else {
            let tm = dec_u60(s, off);
            let hv = al_at(s, al_wrap((off + 8)));
            let vf = dec_u60(s, al_wrap((off + 9)));
            let vr = dec_voters(s, al_wrap((off + 17)), end);
            if (vr.is_none() || (tm < 0) || (hv > 1) || ((hv == 1) && (vf < 0))) {
                None
            } else {
                vec![tm, (if (hv == 1) { vf } else { None }), head(vr), tail(vr)]
            }
        }
    }

    /// Encode meta.bin v2 bytes with magic, version 2, hard state, immutable base-voters, and CRC32C trailer.
    // local
    fn encode_meta_file(term: i64, voted_for: Option<i64>, voters: Vec<i64>, base_voters: Vec<i64>) -> String {
        seal_crc(concat("RMT1", enc_u32(2), enc_meta_body(term, voted_for, voters), enc_voters(base_voters)))
    }

    /// Encode KV map entries into binary bytes.
    // local
    fn enc_kv_loop(kv: HashMap<String, String>, ks: Vec<String>, acc: Vec<String>) -> String {
        if ks.is_none() {
            bytes_concat(reverse(acc))
        } else {
            let k = head(ks);
            enc_kv_loop(kv, tail(ks), cons(concat(enc_str(k), enc_str(kv.get(k))), acc))
        }
    }

    /// Decode rem KV pairs starting at off into acc.
    // local
    fn dec_kv_loop(s: String, off: i64, end: i64, rem: i64, acc: HashMap<String, String>) -> Option<(HashMap<String, String>, i64)> {
        if (rem == 0) {
            cons(acc, off)
        } else {
            let kr = dec_str(s, off, end);
            if kr.is_none() {
                None
            } else {
                let vr = dec_str(s, tail(kr), end);
                if vr.is_none() {
                    None
                } else {
                    dec_kv_loop(s, tail(vr), end, al_wrap((rem - 1)), map_put(acc, head(kr), head(vr)))
                }
            }
        }
    }

    /// Encode snap.bin file bytes with magic, snapshot metadata, voters, KV map, and CRC32C trailer.
    // local
    fn encode_snap_file(snap_idx: i64, snap_term: i64, snap_voters: Vec<i64>, kv: HashMap<String, String>) -> String {
        let ks = map_keys(kv);
        seal_crc(concat("RSN1", enc_i64(snap_idx), enc_i64(snap_term), enc_voters(snap_voters), enc_u32(ks.len()), enc_kv_loop(kv, ks, None)))
    }

    /// Encode WAL header bytes ("RWL2" + u32 version 2) for chained header-covered CRC32C framing.
    // local
    fn wal_header() -> String {
        concat("RWL2", enc_u32(2))
    }

    /// Encode a WAL-META (type 1) frame chained from prev-crc, returning (cons bytes frame-crc).
    // local
    fn encode_wal_meta(prev_crc: i64, term: i64, voted_for: Option<i64>, voters: Vec<i64>) -> (String, i64) {
        frame_wal_rec(prev_crc, concat(bytes_byte(1), enc_meta_body(term, voted_for, voters)))
    }

    /// Encode a WAL-APPEND (type 2) frame chained from prev-crc, returning (cons bytes frame-crc).
    // local
    fn encode_wal_append(prev_crc: i64, entries: Vec<WalEntry>) -> (String, i64) {
        frame_wal_rec(prev_crc, concat(bytes_byte(2), enc_u32(entries.len()), enc_entries_loop(entries, None)))
    }

    /// Encode a WAL-TRUNCATE (type 3) frame chained from prev-crc, returning (cons bytes frame-crc).
    // local
    fn encode_wal_truncate(prev_crc: i64, keep_index: i64) -> (String, i64) {
        frame_wal_rec(prev_crc, concat(bytes_byte(3), enc_i64(keep_index)))
    }

    /// Per-node storage subdirectory path "<data-dir>/node-<id>".
    pub fn raft_store_node_dir(data_dir: String, node_id: i64) -> String {
        concat(data_dir, "/node-", node_id.to_string())
    }

    /// Best-effort create directory path, ignoring EEXIST.
    // local
    // !caps: (!fs !try)
    fn ensure_dir(path: String) -> bool {
        let _ = xa_try(
            (|| -> bool {
                sys_mkdir(path)
            })
        );
        true
    }

    /// Write all bytes of data to fd at offset off, looping on short writes.
    // local
    // !caps: !fs
    fn pwrite_all(fd: i64, data: String, off: i64) -> bool {
        let n = data.len();
        if (n == 0) {
            true
        } else {
            let w = fd_pwrite(fd, data, off);
            if (w <= 0) {
                None
            } else if (w == n) {
                true
            } else {
                pwrite_all(fd, (&data[w..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), al_wrap((off + w)))
            }
        }
    }

    /// Append all bytes of data to an O_APPEND fd and fdatasync; on short write or fsync failure,
    /// truncate back to the pre-write size so partial bytes never remain mid-WAL.
    // local
    // !caps: !fs
    fn append_sync(fd: i64, data: String) -> bool {
        let n = data.len();
        if (n == 0) {
            true
        } else {
            let pre_sz = fd_size(fd);
            if (pre_sz < 0) {
                None
            } else {
                let w = fd_write_append(fd, data);
                if ((w == n) && (fd_fdatasync(fd) >= 0)) {
                    true
                } else {
                    fd_ftruncate(fd, pre_sz);
                    fd_fdatasync(fd);
                    None
                }
            }
        }
    }

    /// Atomically write data to path via temp file -> pwrite -> fdatasync -> rename -> fsync-dir.
    // local
    // !caps: (!fs !try)
    fn write_atomic(dir: String, path: String, data: String) -> Result<bool, String> {
        let tmp = concat(path, ".tmp");
        let fd = fd_open(tmp, 86, 420);
        if (fd < 0) {
            err(concat("open failed: ", tmp))
        } else {
            let wok = pwrite_all(fd, data, 0);
            let sok = (if al_truthy(&(wok)) { (fd_fdatasync(fd) >= 0) } else { None });
            let _ = fd_close(fd);
            if (!al_truthy(&(sok))) {
                err(concat("write/fsync failed: ", tmp))
            } else {
                let rn = xa_try(
                    (|| -> bool {
                        sys_rename(tmp, path)
                    })
                );
                if (vecp(rn) && al_eq(al_at(rn, 0), sym("ok")) && al_truthy(&(al_at(rn, 1)))) {
                    if (fd_fsync_dir(dir) >= 0) {
                        ok(true)
                    } else {
                        err(concat("fsync-dir failed: ", dir))
                    }
                } else {
                    err(concat("rename failed: ", tmp, " -> ", path))
                }
            }
        }
    }

    /// Read entire regular file if it exists: only ENOENT (-2) yields (Ok nil); EACCES/EIO/etc fail loudly.
    // local
    // !caps: (!fs !try)
    fn read_optional_file(path: String) -> Result<Option<String>, String> {
        let fd = fd_open(path, 64, 0);
        if (fd == -2) {
            ok(None)
        } else if (fd < 0) {
            err(concat("open failed (errno=", (al_wrap((0 - fd))).to_string(), "): ", path))
        } else {
            fd_close(fd);
            let r = xa_try(
                (|| -> String {
                    read_file(path)
                })
            );
            if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) {
                ok(al_at(r, 1))
            } else {
                err(concat("read failed: ", path))
            }
        }
    }

    /// Truncate wal.bin at valid-end bytes and fdatasync so torn trailing bytes are removed cleanly.
    // local
    // !caps: !fs
    fn truncate_wal_file(wal_path: String, valid_end: i64) -> Result<bool, String> {
        let fd = fd_open(wal_path, 70, 420);
        if (fd < 0) {
            err(concat("open for truncate failed: ", wal_path))
        } else {
            let ok1 = if (valid_end == 0) {
                (if (fd_ftruncate(fd, 0) >= 0) { pwrite_all(fd, wal_header(), 0) } else { None })
            } else {
                (fd_ftruncate(fd, valid_end) >= 0)
            };
            let ok2 = (if al_truthy(&(ok1)) { (fd_fdatasync(fd) >= 0) } else { None });
            let _ = fd_close(fd);
            if al_truthy(&(ok2)) {
                ok(true)
            } else {
                err(concat("truncate/fsync failed: ", wal_path))
            }
        }
    }

    /// Internal mutable replay accumulator threaded through WAL frames.
    pub struct ReplayAcc {
        pub term: i64,
        pub voted_for: Option<i64>,
        pub voters: Vec<i64>,
        pub log: HashMap<i64, WalEntry>,
        pub last_idx: i64,
    }

    pub fn make_replayacc(term: i64, voted_for: Option<i64>, voters: Vec<i64>, log: HashMap<i64, WalEntry>, last_idx: i64) -> ReplayAcc {
        ReplayAcc { term, voted_for, voters, log, last_idx }
    }

    /// Drop entries with index > keep-idx from log map in O(|m|) time for sparse/gapped logs.
    // local
    fn drop_after_keys(ks: Vec<i64>, m: HashMap<i64, WalEntry>, keep: i64) -> HashMap<i64, WalEntry> {
        if ks.is_none() {
            m
        } else {
            let k = head(ks);
            drop_after_keys(tail(ks), (if (k > keep) { map_del(m, k) } else { m }), keep)
        }
    }

    /// Drop entries in [idx, hi] from log map directly when the span is small relative to |m|.
    /// Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
    // local
    fn drop_after_dense(m: HashMap<i64, WalEntry>, idx: i64, hi: i64) -> HashMap<i64, WalEntry> {
        if (idx > hi) {
            m
        } else {
            let m1 = (if m.contains_key(idx) { map_del(m, idx) } else { m });
            if (idx == hi) {
                m1
            } else {
                drop_after_dense(m1, al_wrap((idx + 1)), hi)
            }
        }
    }

    /// Drop entries with index > keep from m in O(min(hi - keep, |m|)) time.
    // local
    fn drop_after(m: HashMap<i64, WalEntry>, keep: i64, hi: i64) -> HashMap<i64, WalEntry> {
        if (hi <= keep) {
            m
        } else if ((keep >= 0) && (al_wrap((hi - keep)) <= m.len())) {
            drop_after_dense(m, al_wrap((keep + 1)), hi)
        } else {
            drop_after_keys(map_keys(m), m, keep)
        }
    }

    /// Insert WalEntry list into log map, tracking max index.
    // local
    fn put_entries_loop(es: Vec<WalEntry>, m: HashMap<i64, WalEntry>, hi: i64) -> (HashMap<i64, WalEntry>, i64) {
        if es.is_none() {
            cons(m, hi)
        } else {
            let e = head(es);
            let idx = walentry_index(e);
            put_entries_loop(tail(es), map_put(m, idx, e), (if (idx > hi) { idx } else { hi }))
        }
    }

    /// Decode and apply one verified WAL record body to acc; returns updated acc or nil on bad payload.
    // local
    fn apply_wal_body(acc: ReplayAcc, body: String) -> Option<ReplayAcc> {
        let n = body.len();
        if (n < 1) {
            None
        } else {
            let typ = al_at(body, 0);
            if (typ == 1) {
                let mr = dec_meta_body(body, 1, n);
                if (mr.is_none() || (!(al_at(mr, 3) == n))) {
                    None
                } else {
                    let nt = al_at(mr, 0);
                    let nv = al_at(mr, 1);
                    let nvs = al_at(mr, 2);
                    let ct = replayacc_term(acc);
                    let cv = replayacc_voted_for(acc);
                    if (nt < ct) {
                        acc
                    } else if (nt > ct) {
                        make_replayacc(nt, nv, nvs, replayacc_log(acc), replayacc_last_idx(acc))
                    } else {
                        make_replayacc(
                            ct,
                            (if cv.is_none() { nv } else { cv }),
                            nvs,
                            replayacc_log(acc),
                            replayacc_last_idx(acc)
                        )
                    }
                }
            } else if (typ == 2) {
                if (n < 5) {
                    None
                } else {
                    let cnt = dec_u32(body, 1);
                    let er = (if (cnt > 1048576) { None } else { dec_entries_loop(body, 5, n, cnt, None) });
                    if (er.is_none() || (!(tail(er) == n))) {
                        None
                    } else {
                        let ins = put_entries_loop(head(er), replayacc_log(acc), replayacc_last_idx(acc));
                        replayacc_with_last_idx(replayacc_with_log(acc, head(ins)), tail(ins))
                    }
                }
            } else if (typ == 3) {
                if (!(n == 9)) {
                    None
                } else {
                    let keep = dec_u60(body, 1);
                    if (keep < 0) {
                        None
                    } else {
                        let m1 = drop_after(replayacc_log(acc), keep, replayacc_last_idx(acc));
                        replayacc_with_last_idx(
                            replayacc_with_log(acc, m1),
                            (if (keep < replayacc_last_idx(acc)) { keep } else { replayacc_last_idx(acc) })
                        )
                    }
                }
            } else {
                None
            }
        }
    }

    /// O(1) structural pre-filter checking whether data at pos can begin a valid WAL frame within [pos, n).
    // local
    fn frame_header_plausible_p(data: String, pos: i64, n: i64) -> bool {
        if (al_wrap((pos + 9)) > n) {
            None
        } else {
            let b0 = al_at(data, pos);
            let ty = al_at(data, al_wrap((pos + 8)));
            if ((b0 > 2) || (ty < 1) || (ty > 3)) {
                None
            } else {
                let rlen = dec_u32(data, pos);
                let rend = al_wrap((al_wrap((pos + 8)) + rlen));
                if ((rlen < 1) || (rlen > 33554432) || (rend > n)) {
                    None
                } else if (ty == 3) {
                    (rlen == 9)
                } else if (ty == 1) {
                    if (rlen >= 22) {
                        if (al_at(data, al_wrap((pos + 17))) <= 1) {
                            {
                                let vcnt = dec_u32(data, al_wrap((pos + 26)));
                                ((vcnt >= 0) && ((vcnt <= 4096) && (rlen == al_wrap((22 + al_wrap((vcnt * 8)))))))
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    if (rlen >= 5) {
                        {
                            let cnt = dec_u32(data, al_wrap((pos + 9)));
                            if (cnt >= 0) {
                                if (cnt <= 1048576) {
                                    (if (cnt == 0) { (rlen == 5) } else { (rlen >= al_wrap((5 + al_wrap((cnt * 30))))) })
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// True when body is a structurally well-formed WAL record payload (type 1, 2, or 3).
    // local
    fn valid_wal_body_p(body: String) -> bool {
        let n = body.len();
        if (n < 1) {
            None
        } else {
            let typ = al_at(body, 0);
            if (typ == 1) {
                let mr = dec_meta_body(body, 1, n);
                ((!mr.is_none()) && (al_at(mr, 3) == n))
            } else if (typ == 2) {
                if (n < 5) {
                    None
                } else {
                    let cnt = dec_u32(body, 1);
                    let er = (if (cnt > 1048576) { None } else { dec_entries_loop(body, 5, n, cnt, None) });
                    ((!er.is_none()) && (tail(er) == n))
                }
            } else if (typ == 3) {
                ((n == 9) && (dec_u60(body, 1) >= 0))
            } else {
                None
            }
        }
    }

    /// Verify a contiguous chain of chained-CRC, structurally valid WAL frames from pos to exact EOF n.
    /// Returns (cons status remaining-crc-budget) where status is 'found, 'miss, or 'budget-exhausted.
    // local
    fn valid_frame_chain_p(data: String, pos: i64, n: i64, prev_crc: i64, frames: i64, budget: i64) -> (Symbol, i64) {
        if (pos == n) {
            cons((if (frames > 0) { sym("found") } else { sym("miss") }), budget)
        } else if (!(al_truthy(&(frame_header_plausible_p(data, pos, n))))) {
            cons(sym("miss"), budget)
        } else {
            let rlen = dec_u32(data, pos);
            if (budget < rlen) {
                cons(sym("budget-exhausted"), 0)
            } else {
                let bstart = al_wrap((pos + 8));
                let rend = al_wrap((bstart + rlen));
                let rcrc = dec_u32(data, al_wrap((pos + 4)));
                let body = (&data[bstart..rend] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let budget1 = al_wrap((budget - (if (rlen > 0) { rlen } else { 1 })));
                if ((wal_body_crc(prev_crc, (&data[pos..al_wrap((pos + 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), body) == rcrc) &&
                    al_truthy(&(valid_wal_body_p(body)))) {
                    valid_frame_chain_p(data, rend, n, rcrc, al_wrap((frames + 1)), budget1)
                } else {
                    cons(sym("miss"), budget1)
                }
            }
        }
    }

    /// Bounded forward scan for a contiguous chain of chained-CRC WAL frames ending at exact EOF n.
    // local
    fn has_valid_frame_after_loop(data: String, pos: i64, n: i64, prev_crc: i64, crc_budget: i64, steps_left: i64) -> Symbol {
        if (al_wrap((pos + 9)) > n) {
            sym("none")
        } else if ((steps_left <= 0) || (crc_budget <= 0)) {
            sym("budget-exhausted")
        } else if (!(al_truthy(&(frame_header_plausible_p(data, pos, n))))) {
            has_valid_frame_after_loop(data, al_wrap((pos + 1)), n, prev_crc, crc_budget, al_wrap((steps_left - 1)))
        } else {
            let res = valid_frame_chain_p(data, pos, n, prev_crc, 0, crc_budget);
            if al_eq(head(res), sym("found")) {
                sym("found")
            } else if al_eq(head(res), sym("budget-exhausted")) {
                sym("budget-exhausted")
            } else {
                has_valid_frame_after_loop(data, al_wrap((pos + 1)), n, prev_crc, tail(res), al_wrap((steps_left - 1)))
            }
        }
    }

    /// Scan [pos, n - 9] for a contiguous chain of chained-CRC WAL frames ending cleanly at exact EOF n.
    /// Budgets scale linearly with file length n (steps=n, crc=n+32 MiB) and fail closed if exhausted.
    // local
    fn has_valid_frame_after(data: String, pos: i64, n: i64, prev_crc: i64) -> Symbol {
        has_valid_frame_after_loop(data, pos, n, prev_crc, al_wrap((n + 33554432)), n)
    }

    /// Classify a bad frame at off as torn tail or mid-WAL corruption, failing closed on scan budget.
    // local
    fn classify_tail_scan(data: String, off: i64, n: i64, rcrc: i64, prev_crc: i64, acc: ReplayAcc, err_msg: String) -> Result<(ReplayAcc, i64, bool, i64), String> {
        let scan = has_valid_frame_after(data, al_wrap((off + 1)), n, rcrc);
        if al_eq(scan, sym("found")) {
            err(err_msg)
        } else if al_eq(scan, sym("budget-exhausted")) {
            err("wal recovery scan budget exhausted")
        } else {
            ok(vec![acc, off, true, prev_crc])
        }
    }

    /// Replay WAL frames from off; returns (Ok #(acc valid-end truncated-p last-crc)) or (Err msg).
    // local
    fn replay_wal_loop(data: String, off: i64, n: i64, prev_crc: i64, acc: ReplayAcc) -> Result<(ReplayAcc, i64, bool, i64), String> {
        if (off == n) {
            ok(vec![acc, off, None, prev_crc])
        } else if (al_wrap((n - off)) < 8) {
            ok(vec![acc, off, true, prev_crc])
        } else {
            let rlen = dec_u32(data, off);
            let rcrc = dec_u32(data, al_wrap((off + 4)));
            let body_start = al_wrap((off + 8));
            if ((rlen <= 0) || (rlen > 33554432) || (al_wrap((body_start + rlen)) > n)) {
                classify_tail_scan(data, off, n, rcrc, prev_crc, acc, concat("corrupted mid-wal frame length at offset ", off.to_string()))
            } else {
                let rec_end = al_wrap((body_start + rlen));
                let body = (&data[body_start..rec_end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let actual = wal_body_crc(prev_crc, (&data[off..al_wrap((off + 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), body);
                if (!(actual == rcrc)) {
                    if (rec_end == n) {
                        classify_tail_scan(data, off, n, rcrc, prev_crc, acc, concat("corrupted wal frame crc at offset ", off.to_string()))
                    } else {
                        err(concat("corrupted wal frame crc at offset ", off.to_string()))
                    }
                } else {
                    let acc1 = apply_wal_body(acc, body);
                    if acc1.is_none() {
                        if (rec_end == n) {
                            classify_tail_scan(data, off, n, rcrc, prev_crc, acc, concat("corrupted wal record body at offset ", off.to_string()))
                        } else {
                            err(concat("corrupted wal record body at offset ", off.to_string()))
                        }
                    } else {
                        replay_wal_loop(data, rec_end, n, rcrc, acc1)
                    }
                }
            }
        }
    }

    /// Collect map keys strictly greater than snap-idx.
    // local
    fn post_snap_keys(ks: Vec<i64>, snap_idx: i64, acc: Vec<i64>) -> Vec<i64> {
        if ks.is_none() {
            acc
        } else {
            let k = head(ks);
            post_snap_keys(tail(ks), snap_idx, (if (k > snap_idx) { cons(k, acc) } else { acc }))
        }
    }

    /// Reverse-append xs onto tail.
    // local
    fn rev_append_i64s(xs: Vec<i64>, tail_2: Vec<i64>) -> Vec<i64> {
        if xs.is_none() {
            tail_2
        } else {
            rev_append_i64s(tail(xs), cons(head(xs), tail_2))
        }
    }

    /// Split list xs into two halves (a . b) for O(n log n) merge sort.
    // local
    fn split_i64s(xs: Vec<i64>, a: Vec<i64>, b: Vec<i64>) -> (Vec<i64>, Vec<i64>) {
        if xs.is_none() {
            cons(a, b)
        } else {
            split_i64s(tail(xs), b, cons(head(xs), a))
        }
    }

    /// Merge two ascending i64 lists tail-recursively.
    // local
    fn merge_i64s(a: Vec<i64>, b: Vec<i64>, acc: Vec<i64>) -> Vec<i64> {
        if a.is_none() {
            rev_append_i64s(acc, b)
        } else if b.is_none() {
            rev_append_i64s(acc, a)
        } else if (head(a) <= head(b)) {
            merge_i64s(tail(a), b, cons(head(a), acc))
        } else {
            merge_i64s(a, tail(b), cons(head(b), acc))
        }
    }

    /// Sort an i64 list in ascending order in O(n log n).
    // local
    fn sort_i64s(xs: Vec<i64>) -> Vec<i64> {
        if (xs.is_none() || tail(xs).is_none()) {
            xs
        } else {
            let sp = split_i64s(xs, None, None);
            merge_i64s(sort_i64s(head(sp)), sort_i64s(tail(sp)), None)
        }
    }

    /// Gather WalEntry records for sorted ascending indices ks.
    // local
    fn collect_by_keys(m: HashMap<i64, WalEntry>, ks: Vec<i64>, acc: Vec<WalEntry>) -> Vec<WalEntry> {
        if ks.is_none() {
            reverse(acc)
        } else {
            collect_by_keys(m, tail(ks), cons(m.get(head(ks)), acc))
        }
    }

    /// Collect chronological WalEntry list for dense contiguous indices in [idx, hi] without sorting.
    /// Guard idx == hi before incrementing so hi = 2^60 - 1 cannot wrap idx to -2^60.
    // local
    fn collect_post_snap_dense(m: HashMap<i64, WalEntry>, idx: i64, hi: i64, acc: Vec<WalEntry>) -> Vec<WalEntry> {
        if (idx > hi) {
            reverse(acc)
        } else {
            let acc1 = (if m.contains_key(idx) { cons(m.get(idx), acc) } else { acc });
            if (idx == hi) {
                reverse(acc1)
            } else {
                collect_post_snap_dense(m, al_wrap((idx + 1)), hi, acc1)
            }
        }
    }

    /// Collect chronological WalEntry list for indices > snap-idx: O(n) dense fast path, O(|m| log |m|) sparse fallback.
    // local
    fn collect_post_snap(m: HashMap<i64, WalEntry>, snap_idx: i64, hi: i64) -> Vec<WalEntry> {
        if ((hi <= snap_idx) || (m.len() == 0)) {
            None
        } else if ((snap_idx >= 0) && (al_wrap((hi - snap_idx)) <= al_wrap((2 * m.len())))) {
            collect_post_snap_dense(m, al_wrap((snap_idx + 1)), hi, None)
        } else {
            collect_by_keys(m, sort_i64s(post_snap_keys(map_keys(m), snap_idx, None)), None)
        }
    }

    /// Decode snap.bin bytes into #(snap-idx snap-term snap-voters snap-kv) or Err.
    // local
    fn decode_snap_file(blob: String) -> Result<(i64, i64, Vec<i64>, HashMap<String, String>), String> {
        let n = blob.len();
        if ((n < 28) ||
            (!((&blob[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "RSN1")) ||
            (!al_truthy(&(verify_crc(blob))))) {
            err("corrupted snap.bin header or crc")
        } else {
            let end = al_wrap((n - 4));
            let sidx = dec_u60(blob, 4);
            let stm = dec_u60(blob, 12);
            let vr = dec_voters(blob, 20, end);
            if ((sidx < 0) || (stm < 0) || vr.is_none() || (al_wrap((tail(vr) + 4)) > end)) {
                err("corrupted snap.bin voters")
            } else {
                let kcnt = dec_u32(blob, tail(vr));
                let kvr = dec_kv_loop(blob, al_wrap((tail(vr) + 4)), end, kcnt, HashMap::new());
                if (kvr.is_none() || (!(tail(kvr) == end))) {
                    err("corrupted snap.bin kv payload")
                } else {
                    ok(vec![sidx, stm, head(vr), head(kvr)])
                }
            }
        }
    }

    /// Decode meta.bin bytes (v1 or v2 with immutable base-voters) into #(term voted-for voters base-voters) or Err.
    // local
    fn decode_meta_file(blob: String) -> Result<(i64, Option<i64>, Vec<i64>, Vec<i64>), String> {
        let n = blob.len();
        if ((n < 29) ||
            (!((&blob[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "RMT1")) ||
            (!al_truthy(&(verify_crc(blob))))) {
            err("corrupted meta.bin header or crc")
        } else {
            let ver = dec_u32(blob, 4);
            let end = al_wrap((n - 4));
            if (ver == 1) {
                let mr = dec_meta_body(blob, 8, end);
                if (mr.is_none() || (!(al_at(mr, 3) == end))) {
                    err("corrupted meta.bin body")
                } else {
                    ok(vec![al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), None])
                }
            } else if (ver == 2) {
                let mr = dec_meta_body(blob, 8, end);
                if mr.is_none() {
                    err("corrupted meta.bin body")
                } else {
                    let br = dec_voters(blob, al_at(mr, 3), end);
                    if (br.is_none() || (!(tail(br) == end))) {
                        err("corrupted meta.bin base-voters")
                    } else {
                        ok(vec![al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), head(br)])
                    }
                }
            } else {
                err("unsupported meta.bin version")
            }
        }
    }

    /// Internal recovery helper returning (Ok (cons RaftRecovered last-wal-crc)) or (Err msg).
    // local
    // !caps: (!fs !try)
    fn recover_dir_with_crc(dir: String, default_voters: Vec<i64>) -> Result<(RaftRecovered, i64), String> {
        let sr = read_optional_file(concat(dir, "/snap.bin"));
        let __xar_m = sr;
        if false {
            err(e)
        } else if false {
            let snap_res = if sblob.is_none() {
                ok(vec![0, 0, default_voters, HashMap::new()])
            } else {
                decode_snap_file(sblob)
            };
            let __xar_m_2 = snap_res;
            if false {
                err(e)
            } else if false {
                let mr = read_optional_file(concat(dir, "/meta.bin"));
                let __xar_m_3 = mr;
                if false {
                    err(e)
                } else if false {
                    let meta_res = if mblob.is_none() {
                        ok(vec![0, None, al_at(sp0, 2), al_at(sp0, 2)])
                    } else {
                        decode_meta_file(mblob)
                    };
                    let __xar_m_4 = meta_res;
                    if false {
                        err(e)
                    } else if false {
                        let base_vs = (if (sblob.is_none() && (!((al_at(mp, 3)).is_none()))) { al_at(mp, 3) } else { al_at(sp0, 2) });
                        let sp = vec![al_at(sp0, 0), al_at(sp0, 1), base_vs, al_at(sp0, 3)];
                        recover_wal_stage(dir, sp, vec![al_at(mp, 0), al_at(mp, 1), al_at(mp, 2)])
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Replay snapshot + metadata + WAL from dir, truncating any torn tail and rejecting mid-file corruption.
    // !caps: (!fs !try)
    pub fn raft_store_recover_dir(dir: String, default_voters: Vec<i64>) -> Result<RaftRecovered, String> {
        let __xar_m = recover_dir_with_crc(dir, default_voters);
        if false {
            err(e)
        } else if false {
            ok(head(pr))
        } else {
            None
        }
    }

    /// Stage 2 of recovery: replay wal.bin on top of decoded snapshot sp and metadata mp, returning last CRC.
    // local
    // !caps: (!fs !try)
    fn recover_wal_stage(dir: String, sp: (i64, i64, Vec<i64>, HashMap<String, String>), mp: (i64, Option<i64>, Vec<i64>)) -> Result<(RaftRecovered, i64), String> {
        let wal_path = concat(dir, "/wal.bin");
        let wr = read_optional_file(wal_path);
        let acc0 = make_replayacc(al_at(mp, 0), al_at(mp, 1), al_at(mp, 2), HashMap::new(), al_at(sp, 0));
        let icrc = wal_init_crc();
        let __xar_m = wr;
        if false {
            err(e)
        } else if false {
            if (wblob.is_none() || (wblob.len() == 0)) {
                ok(
                    cons(
                        make_raftrecovered(
                            al_at(mp, 0),
                            al_at(mp, 1),
                            al_at(mp, 2),
                            al_at(sp, 0),
                            al_at(sp, 1),
                            al_at(sp, 2),
                            al_at(sp, 3),
                            None,
                            None
                        ),
                        icrc
                    )
                )
            } else if (wblob.len() < 8) {
                let __xar_m_2 = truncate_wal_file(wal_path, 0);
                if false {
                    err(e)
                } else if false {
                    ok(
                        cons(
                            make_raftrecovered(
                                al_at(mp, 0),
                                al_at(mp, 1),
                                al_at(mp, 2),
                                al_at(sp, 0),
                                al_at(sp, 1),
                                al_at(sp, 2),
                                al_at(sp, 3),
                                None,
                                true
                            ),
                            icrc
                        )
                    )
                } else {
                    None
                }
            } else if ((!((&wblob[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "RWL2")) ||
                (!(dec_u32(wblob, 4) == 2))) {
                err("corrupted wal.bin magic header")
            } else {
                let __xar_m_2 = replay_wal_loop(wblob, 8, wblob.len(), icrc, acc0);
                if false {
                    err(e)
                } else if false {
                    let acc1 = al_at(res, 0);
                    let valid_end = al_at(res, 1);
                    let trunc_p = al_at(res, 2);
                    let last_crc = al_at(res, 3);
                    let tr_ok = (if al_truthy(&(trunc_p)) { truncate_wal_file(wal_path, valid_end) } else { ok(true) });
                    let __xar_m_3 = tr_ok;
                    if false {
                        err(e)
                    } else if false {
                        let es = collect_post_snap(replayacc_log(acc1), al_at(sp, 0), replayacc_last_idx(acc1));
                        ok(
                            cons(
                                make_raftrecovered(
                                    replayacc_term(acc1),
                                    replayacc_voted_for(acc1),
                                    replayacc_voters(acc1),
                                    al_at(sp, 0),
                                    al_at(sp, 1),
                                    al_at(sp, 2),
                                    al_at(sp, 3),
                                    es,
                                    trunc_p
                                ),
                                last_crc
                            )
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        } else {
            None
        }
    }

    /// Per-cluster open WAL descriptors and latest chained-CRC per node.
    pub struct StoreHandles {
        pub fds: HashMap<i64, i64>,
        pub crcs: HashMap<i64, i64>,
    }

    pub fn make_storehandles(fds: HashMap<i64, i64>, crcs: HashMap<i64, i64>) -> StoreHandles {
        StoreHandles { fds, crcs }
    }

    /// Open wal.bin in append mode, writing the 8-byte header when creating a new/empty file.
    // local
    // !caps: !fs
    fn open_wal_append(dir: String) -> i64 {
        let wpath = concat(dir, "/wal.bin");
        let fd = fd_open(wpath, 102, 420);
        if (fd < 0) {
            -1
        } else {
            let sz = fd_size(fd);
            if (sz == 0) {
                if (al_truthy(&(append_sync(fd, wal_header()))) && (fd_fsync_dir(dir) >= 0)) {
                    fd
                } else {
                    fd_close(fd);
                    -1
                }
            } else {
                fd
            }
        }
    }

    /// Close an open WAL fd and drop its cached chain CRC for node-id if present.
    // local
    // !caps: !fs
    fn close_node_handle(h: StoreHandles, node_id: i64) -> StoreHandles {
        let fds = storehandles_fds(h);
        let crcs = storehandles_crcs(h);
        if fds.contains_key(node_id) {
            let fd = fds.get(node_id);
            if (fd >= 0) {
                fd_close(fd);
            } else {
                0;
            }
            make_storehandles(
                map_del(fds, node_id),
                (if crcs.contains_key(node_id) { map_del(crcs, node_id) } else { crcs })
            )
        } else {
            make_storehandles(fds, (if crcs.contains_key(node_id) { map_del(crcs, node_id) } else { crcs }))
        }
    }

    /// Close all open WAL fds on shutdown.
    // local
    // !caps: !fs
    fn close_all_fds(fds: HashMap<i64, i64>, ks: Vec<i64>) -> bool {
        if ks.is_none() {
            true
        } else {
            let fd = fds.get(head(ks));
            if (fd >= 0) {
                fd_close(fd);
            } else {
                0;
            }
            close_all_fds(fds, tail(ks))
        }
    }

    /// Handle StoreInitNode: ensure dir, recover/verify disk state, persist initial meta.bin if absent, open WAL fd.
    // local
    // !caps: (!fs !actors !try)
    fn handle_init_node(data_dir: String, h: StoreHandles, node_id: i64, default_voters: Vec<i64>, reply_to: Pid<RaftStoreReply>) -> StoreHandles {
        ensure_dir(data_dir);
        let ndir = raft_store_node_dir(data_dir, node_id);
        let _ = ensure_dir(ndir);
        let h0 = close_node_handle(h, node_id);
        let __xar_m = recover_dir_with_crc(ndir, default_voters);
        if false {
            send(reply_to, acr_raft_store::RaftStoreReply::StoreRecRes(err(e)));
            h0
        } else if false {
            let rec = head(pr);
            let last_crc = tail(pr);
            let mpath = concat(ndir, "/meta.bin");
            let mexist = read_optional_file(mpath);
            let init_meta_res = {
                let __xar_m_2 = mexist;
                if false {
                    err(e)
                } else if false {
                    write_atomic(ndir, mpath, encode_meta_file(raftrecovered_term(rec), raftrecovered_voted_for(rec), raftrecovered_voters(rec), raftrecovered_snap_voters(rec)))
                } else if false {
                    ok(true)
                } else {
                    None
                }
            };
            let __xar_m_2 = init_meta_res;
            if false {
                send(reply_to, acr_raft_store::RaftStoreReply::StoreRecRes(err(e)));
                h0
            } else if false {
                let fd = open_wal_append(ndir);
                if (fd < 0) {
                    send(
                        reply_to,
                        acr_raft_store::RaftStoreReply::StoreRecRes(err(concat("failed to open wal.bin in ", ndir)))
                    );
                    h0
                } else {
                    send(reply_to, acr_raft_store::RaftStoreReply::StoreRecRes(ok(rec)));
                    make_storehandles(
                        map_put(storehandles_fds(h0), node_id, fd),
                        map_put(storehandles_crcs(h0), node_id, last_crc)
                    )
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Handle StoreSaveSnap: atomic snap.bin + atomic meta.bin + atomic compacted wal.bin rewrite.
    /// Keeps the old WAL fd and chain CRC intact until the replacement wal.bin is atomically renamed and reopened.
    // local
    // !caps: (!fs !actors !try)
    fn handle_save_snap(data_dir: String, h: StoreHandles, node_id: i64, term: i64, voted_for: Option<i64>, voters: Vec<i64>, sidx: i64, sterm: i64, svoters: Vec<i64>, skv: HashMap<String, String>, rem: Vec<WalEntry>, reply_to: Pid<RaftStoreReply>) -> StoreHandles {
        let ndir = raft_store_node_dir(data_dir, node_id);
        let sbytes = encode_snap_file(sidx, sterm, svoters, skv);
        let __xar_m = write_atomic(ndir, concat(ndir, "/snap.bin"), sbytes);
        if false {
            send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(None, e));
            h
        } else if false {
            let mbytes = encode_meta_file(term, voted_for, voters, svoters);
            let __xar_m_2 = write_atomic(ndir, concat(ndir, "/meta.bin"), mbytes);
            if false {
                send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(None, e));
                h
            } else if false {
                let mfr = encode_wal_meta(wal_init_crc(), term, voted_for, voters);
                let afr = (if rem.is_none() { cons("", tail(mfr)) } else { encode_wal_append(tail(mfr), rem) });
                let wbytes = concat(wal_header(), head(mfr), head(afr));
                let final_crc = tail(afr);
                let __xar_m_3 = write_atomic(ndir, concat(ndir, "/wal.bin"), wbytes);
                if false {
                    send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(None, e));
                    h
                } else if false {
                    let new_fd = open_wal_append(ndir);
                    if (new_fd < 0) {
                        let h0 = close_node_handle(h, node_id);
                        send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(None, "reopen wal failed"));
                        h0
                    } else {
                        let h0 = close_node_handle(h, node_id);
                        send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(true, ""));
                        make_storehandles(
                            map_put(storehandles_fds(h0), node_id, new_fd),
                            map_put(storehandles_crcs(h0), node_id, final_crc)
                        )
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Append one pre-encoded chained WAL frame for nid, updating its chain CRC iff append-sync succeeds.
    // local
    // !caps: !fs
    fn append_chained_frame(h: StoreHandles, nid: i64, fr: (String, i64)) -> (bool, StoreHandles) {
        let fds = storehandles_fds(h);
        let fd = al_map_get_or(fds, nid, -1);
        let ok = (if (fd >= 0) { append_sync(fd, fr.0) } else { None });
        if al_truthy(&(ok)) {
            cons(true, make_storehandles(fds, map_put(storehandles_crcs(h), nid, fr.1)))
        } else {
            cons(None, h)
        }
    }

    /// Storage actor event loop owning all open WAL descriptors and chain CRCs for one persistent cluster.
    // local
    // !caps: (!fs !actors !try)
    fn store_actor_loop(data_dir: String, h: StoreHandles) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_raft_store::RaftStoreMsg::StoreInitNode(nid, dflt, reply_to) => {
                store_actor_loop(data_dir, handle_init_node(data_dir, h, nid, dflt, reply_to))
            }
            acr_raft_store::RaftStoreMsg::StoreSaveMeta(nid, term, vf, voters, base_voters, reply_to) => {
                let ndir = raft_store_node_dir(data_dir, nid);
                let prev = al_map_get_or(storehandles_crcs(h), nid, wal_init_crc());
                let res1 = append_chained_frame(h, nid, encode_wal_meta(prev, term, vf, voters));
                let ok1 = head(res1);
                let h1 = tail(res1);
                let ok2 = if al_truthy(&(ok1)) {
                    {
                        let __xar_m = write_atomic(ndir, concat(ndir, "/meta.bin"), encode_meta_file(term, vf, voters, base_voters));
                        if false {
                            true
                        } else if false {
                            None
                        } else {
                            None
                        }
                    }
                } else {
                    None
                };
                send(
                    reply_to,
                    acr_raft_store::RaftStoreReply::StoreAck(
                        ok2,
                        (if al_truthy(&(ok2)) { "" } else { "save-meta failed" })
                    )
                );
                store_actor_loop(data_dir, h1)
            }
            acr_raft_store::RaftStoreMsg::StoreAppend(nid, entries, reply_to) => {
                if entries.is_none() {
                    send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(true, ""));
                    store_actor_loop(data_dir, h)
                } else {
                    let prev = al_map_get_or(storehandles_crcs(h), nid, wal_init_crc());
                    let res = append_chained_frame(h, nid, encode_wal_append(prev, entries));
                    let ok = head(res);
                    send(
                        reply_to,
                        acr_raft_store::RaftStoreReply::StoreAck(
                            ok,
                            (if al_truthy(&(ok)) { "" } else { "wal-append failed" })
                        )
                    );
                    store_actor_loop(data_dir, tail(res))
                }
            }
            acr_raft_store::RaftStoreMsg::StoreTruncate(nid, keep_idx, reply_to) => {
                let prev = al_map_get_or(storehandles_crcs(h), nid, wal_init_crc());
                let res = append_chained_frame(h, nid, encode_wal_truncate(prev, keep_idx));
                let ok = head(res);
                send(
                    reply_to,
                    acr_raft_store::RaftStoreReply::StoreAck(
                        ok,
                        (if al_truthy(&(ok)) { "" } else { "wal-truncate failed" })
                    )
                );
                store_actor_loop(data_dir, tail(res))
            }
            acr_raft_store::RaftStoreMsg::StoreSaveSnap(nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to) => {
                store_actor_loop(data_dir, handle_save_snap(data_dir, h, nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to))
            }
            acr_raft_store::RaftStoreMsg::StoreCloseNode(nid, reply_to) => {
                let h1 = close_node_handle(h, nid);
                send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(true, ""));
                store_actor_loop(data_dir, h1)
            }
            acr_raft_store::RaftStoreMsg::StoreShutdown(reply_to) => {
                close_all_fds(storehandles_fds(h), map_keys(storehandles_fds(h)));
                send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(true, ""));
                sym("stopped")
            }
        }
    }

    /// Forward msg to the dedicated storage worker actor for nid, spawning it lazily on first use.
    // local
    // !caps: (!fs !actors !try)
    fn dispatch_to_node(data_dir: String, workers: HashMap<i64, Pid<RaftStoreMsg>>, nid: i64, msg: RaftStoreMsg) -> HashMap<i64, Pid<RaftStoreMsg>> {
        if workers.contains_key(nid) {
            send(workers.get(nid), msg);
            workers
        } else {
            let w = spawn(store_actor_loop, vec![data_dir, make_storehandles(HashMap::new(), HashMap::new())]);
            send(w, msg);
            map_put(workers, nid, w)
        }
    }

    /// Monitor and send StoreShutdown to every worker in keys in parallel, returning the set of monitored PIDs.
    // local
    // !caps: !actors
    fn send_shutdown_all(workers: HashMap<i64, Pid<RaftStoreMsg>>, keys: Vec<i64>, pend: HashMap<Pid<RaftStoreMsg>, bool>) -> HashMap<Pid<RaftStoreMsg>, bool> {
        if keys.is_none() {
            pend
        } else {
            let w = workers.get(head(keys));
            monitor(w);
            send(w, acr_raft_store::RaftStoreMsg::StoreShutdown(self_()));
            send_shutdown_all(workers, tail(keys), map_put(pend, w, true))
        }
    }

    /// Wait until every monitored worker in pend exits (so every WAL fd is closed) and verify all total
    /// workers reported StoreAck ok before exiting. Each worker sends StoreAck before returning so FIFO
    /// per-sender ordering guarantees StoreAck arrives before its 3-tuple (list 'down p reason) notice.
    // local
    // !caps: !actors
    fn await_shutdown_all(pend: HashMap<Pid<RaftStoreMsg>, bool>, total: i64, acks: i64, ok: bool) -> bool {
        if (pend.len() == 0) {
            (if al_truthy(&(ok)) { (acks == total) } else { None })
        } else {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if matches!(__xar_m, acr_raft_store::RaftStoreReply::StoreAck(..)) {
                        let b = __xar_m.ok;
                        await_shutdown_all(pend, total, al_wrap((acks + 1)), (if al_truthy(&(ok)) { b } else { None }))
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| pend.contains_key(p))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        await_shutdown_all(map_del(pend, p), total, acks, ok)
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Dispatcher actor routing each replica's disk operations to its own per-node storage worker so
    /// independent replicas execute WAL/meta/snapshot fsyncs concurrently without cross-node serialization.
    // local
    // !caps: (!fs !actors !try)
    fn store_dispatch_loop(data_dir: String, workers: HashMap<i64, Pid<RaftStoreMsg>>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_raft_store::RaftStoreMsg::StoreInitNode(nid, dflt, reply_to) => {
                store_dispatch_loop(data_dir, dispatch_to_node(data_dir, workers, nid, acr_raft_store::RaftStoreMsg::StoreInitNode(nid, dflt, reply_to)))
            }
            acr_raft_store::RaftStoreMsg::StoreSaveMeta(nid, term, vf, voters, base_voters, reply_to) => {
                store_dispatch_loop(data_dir, dispatch_to_node(data_dir, workers, nid, acr_raft_store::RaftStoreMsg::StoreSaveMeta(nid, term, vf, voters, base_voters, reply_to)))
            }
            acr_raft_store::RaftStoreMsg::StoreAppend(nid, entries, reply_to) => {
                store_dispatch_loop(data_dir, dispatch_to_node(data_dir, workers, nid, acr_raft_store::RaftStoreMsg::StoreAppend(nid, entries, reply_to)))
            }
            acr_raft_store::RaftStoreMsg::StoreTruncate(nid, keep_idx, reply_to) => {
                store_dispatch_loop(data_dir, dispatch_to_node(data_dir, workers, nid, acr_raft_store::RaftStoreMsg::StoreTruncate(nid, keep_idx, reply_to)))
            }
            acr_raft_store::RaftStoreMsg::StoreSaveSnap(nid, term, vf, voters, sidx, sterm, svoters, skv, rem, reply_to) => {
                store_dispatch_loop(data_dir, dispatch_to_node(data_dir, workers, nid, acr_raft_store::RaftStoreMsg::StoreSaveSnap(
                    nid,
                    term,
                    vf,
                    voters,
                    sidx,
                    sterm,
                    svoters,
                    skv,
                    rem,
                    reply_to
                )))
            }
            acr_raft_store::RaftStoreMsg::StoreCloseNode(nid, reply_to) => {
                if workers.contains_key(nid) {
                    send(workers.get(nid), acr_raft_store::RaftStoreMsg::StoreCloseNode(nid, reply_to));
                    store_dispatch_loop(data_dir, workers)
                } else {
                    send(reply_to, acr_raft_store::RaftStoreReply::StoreAck(true, ""));
                    store_dispatch_loop(data_dir, workers)
                }
            }
            acr_raft_store::RaftStoreMsg::StoreShutdown(reply_to) => {
                spawn(
                    (|| {
                        let pend = send_shutdown_all(workers, map_keys(workers), Map::new());
                        let ok = await_shutdown_all(pend, pend.len(), 0, true);
                        send(
                            reply_to,
                            acr_raft_store::RaftStoreReply::StoreAck(
                                ok,
                                (if al_truthy(&(ok)) { "" } else { "store worker shutdown failed" })
                            )
                        );
                        sym("stopped")
                    }),
                    None
                );
                sym("stopped")
            }
        }
    }

    /// Copy entries with key in [from, to] into acc; falls back to map-fold when the span exceeds map size.
    pub fn map_copy_range<V>(src: HashMap<i64, V>, from: i64, to: i64, acc: HashMap<i64, V>) -> HashMap<i64, V> {
        if (from > to) {
            acc
        } else if ((from < 0) || (to < 0) || (al_wrap((to - from)) > src.len())) {
            al_map_fold((|a: HashMap<i64, V>, k: i64, val: V| -> HashMap<i64, V> {
                if ((k >= from) && (k <= to)) {
                    map_put(a, k, val)
                } else {
                    a
                }
            }), acc, src)
        } else {
            let acc1 = (if src.contains_key(from) { map_put(acc, from, src.get(from)) } else { acc });
            if (from == to) {
                acc1
            } else {
                map_copy_range(src, al_wrap((from + 1)), to, acc1)
            }
        }
    }

    /// Remove every entry with key in [from, to]; falls back to map-fold when the span exceeds map size.
    pub fn map_drop_range<V>(m: HashMap<i64, V>, from: i64, to: i64) -> HashMap<i64, V> {
        if (from > to) {
            m
        } else if ((from < 0) || (to < 0) || (al_wrap((to - from)) > m.len())) {
            al_map_fold((|a: HashMap<i64, V>, k: i64, val: V| -> HashMap<i64, V> {
                if ((k >= from) && (k <= to)) {
                    a
                } else {
                    map_put(a, k, val)
                }
            }), Map::new(), m)
        } else {
            let m1 = (if m.contains_key(from) { map_del(m, from) } else { m });
            if (from == to) {
                m1
            } else {
                map_drop_range(m1, al_wrap((from + 1)), to)
            }
        }
    }

    /// Spawn the per-cluster durable storage actor rooted at data-dir.
    // !caps: (!fs !actors !try)
    pub fn raft_store_actor_start(data_dir: String) -> Pid<RaftStoreMsg> {
        ensure_dir(data_dir);
        spawn(store_dispatch_loop, vec![data_dir, Map::new()])
    }

}

