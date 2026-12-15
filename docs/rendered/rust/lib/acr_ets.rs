// [Alien pure view (rust) | 93 fns, 3 structs | 79 effectful]
// effects: spawn=2
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;
pub fn al_int_add(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_add(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_sub(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_sub(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_mul(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_mul(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,
// as Alien raises a type error.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum AlienNum {
    Int(AlienInt),
    F64(f64),
}
impl From<i32> for AlienNum {
    fn from(x: i32) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i64> for AlienNum {
    fn from(x: i64) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i128> for AlienNum {
    fn from(x: i128) -> Self {
        AlienNum::Int(x)
    }
}
impl From<f64> for AlienNum {
    fn from(x: f64) -> Self {
        AlienNum::F64(x)
    }
}
impl PartialOrd for AlienNum {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {
        match (self, o) {
            (AlienNum::Int(a), AlienNum::Int(b)) => a.partial_cmp(b),
            (AlienNum::F64(a), AlienNum::F64(b)) => a.partial_cmp(b),
            _ => panic!("Alien num comparison: cannot mix int and f64"),
        }
    }
}
impl std::fmt::Display for AlienNum {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AlienNum::Int(v) => write!(f, "{}", v),
            AlienNum::F64(v) => write!(f, "{:?}", v),
        }
    }
}
pub fn al_num_from<T: Into<AlienNum>>(x: T) -> AlienNum {
    x.into()
}
pub fn al_num_arith(a: AlienNum, b: AlienNum, op: char) -> AlienNum {
    match (a, b) {
        (AlienNum::Int(x), AlienNum::Int(y)) => AlienNum::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),
        (AlienNum::F64(x), AlienNum::F64(y)) => AlienNum::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),
        _ => panic!("Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)"),
    }
}
pub fn al_num_add(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '+')
}
impl std::ops::Add for AlienNum {
    type Output = AlienNum;
    fn add(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '+')
    }
}
pub fn al_num_sub(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '-')
}
impl std::ops::Sub for AlienNum {
    type Output = AlienNum;
    fn sub(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '-')
    }
}
pub fn al_num_mul(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '*')
}
impl std::ops::Mul for AlienNum {
    type Output = AlienNum;
    fn mul(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '*')
    }
}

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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_ets {
    // export: etstable, etsshardcmd, etsshardreply, ets-new, ets-new-cap, ets-put, ets-put-ttl, ets-get, ets-has, ets-del, ets-ttl, ets-expire-now, ets-update-counter, ets-get-many, ets-put-many, ets-size, ets-keys, ets-delete-table, etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, ets-self-check-stale

    use acr_ref as ref_;

    use acr_ets_core as core;

    use acr_ets_wheel as wh;

    use acr_ets_i64 as i64m;

    /// Re-exported packed i64->i64 ETS table types.
    pub type EtsI64Table = i64m::Etsi64table;

    pub type EtsI64Cmd = i64m::Etsi64cmd;

    pub type EtsI64Reply = i64m::Etsi64reply;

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

    /// Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime).
    // local
    // !caps: (!io !actors)
    fn ets_fresh_ref() -> i64 {
        let r = ref_::acr_make_ref();
        if r.is_none() {
            sys_time_ns()
        } else {
            r
        }
    }

    /// Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed.
    // local
    // !unique: m: (!map i64 i64)
    fn ets_seed_map(i: i64, m: HashMap<i64, i64>) -> HashMap<i64, i64> {
        if (i >= 32) {
            m
        } else {
            ets_seed_map(al_wrap((i + 1)), map_put(m, i, i))
        }
    }

    /// Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
    // local
    // !caps: (!io !actors)
    fn ets_fresh_seed() -> i64 {
        let perm = al_map_fold((|acc: i64, k: i64, _v: i64| -> i64 {
            (al_wrap((al_wrap((acc * 1105712113983612345)) + al_wrap((k + 31)))) & 1152921504606846975)
        }), 17, ets_seed_map(0, Map::new()));
        let d = sha256(concat(bytes_u64(perm), bytes_u64(sys_time_ns()), bytes_u64(ets_fresh_ref())));
        let s = ((bytes_u56_at(d, 0) | al_wrap(((al_at(d, 7) & 15) << 56))) & 1152921504606846975);
        if (s == 0) {
            712545724962285505
        } else {
            s
        }
    }

    /// Reply messages sent from a string ETS shard actor back to the calling actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum EtsShardReply {
        EtsReplyOk(i64),
        EtsReplyVal(i64, Option<String>),
        EtsReplyBool(i64, bool),
        EtsReplyInt(i64, i64),
        EtsReplyKeys(i64, Vec<String>),
        EtsReplyMany(i64, Vec<(String, String)>),
        EtsReplyErr(i64, Symbol),
    }

    /// Command messages accepted by each string ETS shard actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum EtsShardCmd {
        EtsCmdPut(String, String, Pid<EtsShardReply>, i64, i64),
        EtsCmdPutTtl(String, String, i64, Pid<EtsShardReply>, i64, i64),
        EtsCmdGet(String, Pid<EtsShardReply>, i64, i64),
        EtsCmdHas(String, Pid<EtsShardReply>, i64, i64),
        EtsCmdDel(String, Pid<EtsShardReply>, i64, i64),
        EtsCmdTtl(String, Pid<EtsShardReply>, i64, i64),
        EtsCmdExpireNow(Pid<EtsShardReply>, i64, i64),
        EtsCmdUpdateCounter(String, i64, Pid<EtsShardReply>, i64, i64),
        EtsCmdGetMany(Vec<String>, Pid<EtsShardReply>, i64, i64),
        EtsCmdPutMany(Vec<(String, String)>, Pid<EtsShardReply>, i64, i64),
        EtsCmdSize(Pid<EtsShardReply>, i64, i64),
        EtsCmdKeys(Pid<EtsShardReply>, i64, i64),
        EtsCmdStop,
    }

    /// Sharded string ETS table handle keeping shards/n-shards compatible while adding O(1) vec + HashDoS seed.
    pub struct EtsTable {
        pub shards: Vec<Pid<EtsShardCmd>>,
        pub n_shards: i64,
        pub shard_vec: Vec<Pid<EtsShardCmd>>,
        pub seed: i64,
    }

    pub fn make_etstable(shards: Vec<Pid<EtsShardCmd>>, n_shards: i64, shard_vec: Vec<Pid<EtsShardCmd>>, seed: i64) -> EtsTable {
        EtsTable { shards, n_shards, shard_vec, seed }
    }

    /// Milliseconds a request may wait in a shard queue before it is dropped unapplied.
    // local
    fn ets_timeout_ms() -> i64 {
        10000
    }

    /// Absolute deadline for a new request in nanoseconds.
    // local
    // !caps: !io
    fn ets_deadline() -> i64 {
        al_wrap((sys_time_ns() + al_wrap((ets_timeout_ms() * 1000000))))
    }

    /// Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
    // local
    fn ets_wait_ms() -> i64 {
        al_wrap((ets_timeout_ms() + 2000))
    }

    /// Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
    // local
    // !caps: !io
    fn ets_batch_wait(deadline: i64) -> i64 {
        let left = al_wrap((al_wrap((deadline + 2000000000)) - sys_time_ns()));
        if (left <= 0) {
            0
        } else {
            al_wrap((al_wrap(al_div(left, 1000000)) + 1))
        }
    }

    /// True when a request deadline has passed (no cached clock).
    // local
    // !caps: !io
    fn ets_expired_p(deadline: i64) -> bool {
        ((deadline > 0) && (sys_time_ns() > deadline))
    }

    /// Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
    // local
    // !caps: !io
    fn ets_expired_with_p(deadline: i64, now_ns: i64) -> bool {
        if (deadline <= 0) {
            None
        } else {
            let t_ns = (if (now_ns > 0) { now_ns } else { sys_time_ns() });
            (t_ns > deadline)
        }
    }

    /// Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
    // local
    fn ets_calc_exp(now_ms: i64, ttl_ms: i64) -> i64 {
        let mx = core::ets_fx_max();
        if (ttl_ms > al_wrap((mx - now_ms))) {
            mx
        } else {
            al_wrap((now_ms + ttl_ms))
        }
    }

    /// Compute the shard-seeded 31-bit non-zero hash tag for key.
    // local
    fn str_hash(meta: &[i64], key: String) -> i64 {
        core::hash_str31(core::hash_str60_seeded(key, core::strt_seed(meta)))
    }

    /// Validate at runtime that xs is a proper list of strings (guards decoded parse-lisp input).
    // local
    fn ets_valid_keys_p(xs: Vec<String>) -> bool {
        if xs.is_none() {
            true
        } else if (!pairp(xs)) {
            None
        } else if (!stringp(head(xs))) {
            None
        } else {
            let tl = tail(xs);
            if tl.is_none() {
                true
            } else if pairp(tl) {
                ets_valid_keys_p(tl)
            } else {
                None
            }
        }
    }

    /// Validate at runtime that xs is a proper list of (str . str) pairs (guards decoded parse-lisp input).
    // local
    fn ets_valid_entries_p(xs: Vec<(String, String)>) -> bool {
        if xs.is_none() {
            true
        } else if (!pairp(xs)) {
            None
        } else {
            let e = head(xs);
            if (!(pairp(e) && stringp(head(e)) && stringp(tail(e)))) {
                None
            } else {
                let tl = tail(xs);
                if tl.is_none() {
                    true
                } else if pairp(tl) {
                    ets_valid_entries_p(tl)
                } else {
                    None
                }
            }
        }
    }

    /// Shrink meta and/or slab in fast mode after deletion if occupancy fell below hysteresis thresholds.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_shrink_core(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>) -> Symbol {
        let m1: Vec<i64> = if al_truthy(&(core::strt_should_shrink_meta_p(meta))) {
            core::strt_meta_resize_copy(meta, core::strt_shrink_meta_target(meta))
        } else {
            meta
        }; // !unique
        if al_truthy(&(core::strt_should_shrink_slab_p(m1, slab))) {
            let ns: Vec<u8> = core::strt_shrink_slab(m1, slab); // !unique
            let m2: Vec<i64> = core::strt_compact_meta(m1, slab); // !unique
            ets_shard_loop_fast(m2, ns, bigs, bfree)
        } else {
            ets_shard_loop_fast(m1, slab, bigs, bfree)
        }
    }

    /// Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in fast mode.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_maybe_shrink(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>) -> Symbol {
        if al_truthy(&(core::strt_should_reset_bigs_p(meta, bigs))) {
            str_fast_shrink_core(core::strt_meta_reset_bigs(meta), slab, vec![""; (0) as usize], vec![0; (0) as usize])
        } else {
            str_fast_shrink_core(meta, slab, bigs, bfree)
        }
    }

    /// Append inline (<1 KiB) string entry into slab (compact at 1.25x or grow at 1.5x if full), then loop.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_write_inline(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, s: i64, key: String, val: String, h31: i64, old_bytes: i64, is_new: bool) -> Symbol {
        let kl = key.len();
        let vl = val.len();
        let need = core::strt_entry_need(kl, vl);
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_entry(slab, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
            str_fast_maybe_shrink(m1, s1, bigs, bfree)
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(m0, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
            str_fast_maybe_shrink(m1, s1, bigs, bfree)
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
            str_fast_maybe_shrink(m1, s1, bigs, bfree)
        }
    }

    /// Append side-arena (>=1 KiB) entry [key][u32 vid] into slab after vid was placed in bigs, then loop.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_write_side_slab(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, s: i64, key: String, vid: i64, h31: i64, old_bytes: i64, is_new: bool) -> Symbol {
        let kl = key.len();
        let need = core::strt_entry_need(kl, core::strt_side_thresh());
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
            ets_shard_loop_fast(m1, s1, bigs, bfree)
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(m0, s, h31, kl, u, need, old_bytes, is_new); // !unique
            ets_shard_loop_fast(m1, s1, bigs, bfree)
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
            ets_shard_loop_fast(m1, s1, bigs, bfree)
        }
    }

    /// Allocate a side-arena slot in bigs (reusing bfree or growing 1.5x) and write [key][u32 vid] in slab.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_write_side(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, s: i64, key: String, val: String, h31: i64, old_bytes: i64, is_new: bool) -> Symbol {
        let bfl = core::strt_bfree_len(meta);
        if (bfl > 0) {
            let vid = al_vec_ref(bfree, al_wrap((bfl - 1)));
            let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
            let m0: Vec<i64> = core::strt_meta_alloc_big(meta, true); // !unique
            str_fast_write_side_slab(m0, slab, b1, bfree, s, key, vid, h31, old_bytes, is_new)
        } else {
            let vid = core::strt_big_len(meta);
            let bcap = bigs.len();
            if (vid < bcap) {
                let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
                let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                str_fast_write_side_slab(m0, slab, b1, bfree, s, key, vid, h31, old_bytes, is_new)
            } else {
                let nb: Vec<String> = core::strt_grow_bigs(bigs); // !unique
                let ncap = nb.len();
                let nbf: Vec<i32> = core::strt_grow_bfree(bfree, 0, ncap); // !unique
                let b1: Vec<String> = vec_set(nb, vid, val); // !unique
                let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                str_fast_write_side_slab(m0, slab, b1, nbf, s, key, vid, h31, old_bytes, is_new)
            }
        }
    }

    /// Execute non-TTL string put: zero-copy side arena for >=1 KiB, compact slab for <1 KiB, atomic cap check.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_put(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, key: String, val: String, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let h31 = str_hash(&meta, key);
        let r = core::strt_find_slot(meta, slab, key, h31);
        let kl = key.len();
        let vl = val.len();
        let is_big = (vl >= core::strt_side_thresh());
        let old_vid = (if (r >= 0) { core::strt_slot_side_vid(meta, slab, r) } else { -1 });
        if ((old_vid >= 0) && al_truthy(&(is_big))) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            ets_shard_loop_fast(meta, slab, vec_set(bigs, old_vid, val), bfree)
        } else if ((r >= 0) && al_truthy(&(core::strt_slot_inplace_ok_p(meta, r, vl)))) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let s1: Vec<u8> = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
            let m1: Vec<i64> = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
            ets_shard_loop_fast(m1, s1, bigs, bfree)
        } else if (((r < 0) &&
                al_truthy(&(core::strt_needs_grow_p(meta))) &&
                (!al_truthy(&(core::strt_can_grow_meta_p(meta))))) ||
            (al_truthy(&(is_big)) && (!al_truthy(&(core::strt_can_alloc_big_p(meta))))) ||
            (!(al_truthy(&(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl))))))) {
            send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
            ets_shard_loop_fast(meta, slab, bigs, bfree)
        } else if (old_vid >= 0) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let ob = core::strt_slot_entry_bytes(meta, slab, r);
            let bfl = core::strt_bfree_len(meta);
            let b1: Vec<String> = vec_set(bigs, old_vid, ""); // !unique
            let bf1: Vec<i32> = i32_vec_set(bfree, bfl, old_vid); // !unique
            let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
            str_fast_write_inline(m0, slab, b1, bf1, r, key, val, h31, ob, None)
        } else if (r >= 0) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let ob = core::strt_slot_entry_bytes(meta, slab, r);
            if al_truthy(&(is_big)) {
                str_fast_write_side(meta, slab, bigs, bfree, r, key, val, h31, ob, None)
            } else {
                str_fast_write_inline(meta, slab, bigs, bfree, r, key, val, h31, ob, None)
            }
        } else if al_truthy(&(core::strt_needs_grow_p(meta))) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let m1: Vec<i64> = core::strt_meta_grow_copy(meta); // !unique
            let s2 = al_wrap((-1 - core::strt_find_slot(m1, slab, key, h31)));
            if al_truthy(&(is_big)) {
                str_fast_write_side(m1, slab, bigs, bfree, s2, key, val, h31, 0, true)
            } else {
                str_fast_write_inline(m1, slab, bigs, bfree, s2, key, val, h31, 0, true)
            }
        } else {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let s2 = al_wrap((-1 - r));
            if al_truthy(&(is_big)) {
                str_fast_write_side(meta, slab, bigs, bfree, s2, key, val, h31, 0, true)
            } else {
                str_fast_write_inline(meta, slab, bigs, bfree, s2, key, val, h31, 0, true)
            }
        }
    }

    /// Execute non-TTL string counter update atomically with capacity pre-check and loop.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_counter(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, key: String, delta: i64, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let h31 = str_hash(&meta, key);
        let r = core::strt_find_slot(meta, slab, key, h31);
        let cur_text = (if (r >= 0) { core::strt_slot_val_at(meta, slab, bigs, r) } else { None });
        let res = core::ets_counter_add(cur_text, delta);
        if symbolp(res) {
            send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, res));
            ets_shard_loop_fast(meta, slab, bigs, bfree)
        } else {
            let nv: i64 = res;
            let ns = nv.to_string();
            let kl = key.len();
            let vl = ns.len();
            let old_vid = (if (r >= 0) { core::strt_slot_side_vid(meta, slab, r) } else { -1 });
            if ((r >= 0) && al_truthy(&(core::strt_slot_inplace_ok_p(meta, r, vl)))) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let s1: Vec<u8> = core::strt_write_slab_val_inplace(meta, slab, r, ns); // !unique
                let m1: Vec<i64> = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
                ets_shard_loop_fast(m1, s1, bigs, bfree)
            } else if (((r < 0) &&
                    al_truthy(&(core::strt_needs_grow_p(meta))) &&
                    (!al_truthy(&(core::strt_can_grow_meta_p(meta))))) ||
                (!(al_truthy(&(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl))))))) {
                send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            } else if (old_vid >= 0) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let ob = core::strt_slot_entry_bytes(meta, slab, r);
                let bfl = core::strt_bfree_len(meta);
                let b1: Vec<String> = vec_set(bigs, old_vid, ""); // !unique
                let bf1: Vec<i32> = i32_vec_set(bfree, bfl, old_vid); // !unique
                let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
                str_fast_write_inline(m0, slab, b1, bf1, r, key, ns, h31, ob, None)
            } else if (r >= 0) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let ob = core::strt_slot_entry_bytes(meta, slab, r);
                str_fast_write_inline(meta, slab, bigs, bfree, r, key, ns, h31, ob, None)
            } else if al_truthy(&(core::strt_needs_grow_p(meta))) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let m1: Vec<i64> = core::strt_meta_grow_copy(meta); // !unique
                let s2 = al_wrap((-1 - core::strt_find_slot(m1, slab, key, h31)));
                str_fast_write_inline(m1, slab, bigs, bfree, s2, key, ns, h31, 0, true)
            } else {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                str_fast_write_inline(meta, slab, bigs, bfree, al_wrap((-1 - r)), key, ns, h31, 0, true)
            }
        }
    }

    /// Delete string key in fast mode, releasing any side large value and auto-shrinking sparse arenas.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_del(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, key: String, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let hole = core::strt_find_slot(meta, slab, key, str_hash(&meta, key));
        send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
        if (hole < 0) {
            ets_shard_loop_fast(meta, slab, bigs, bfree)
        } else {
            let vid = core::strt_slot_side_vid(meta, slab, hole);
            if (vid >= 0) {
                let bfl = core::strt_bfree_len(meta);
                let b1: Vec<String> = vec_set(bigs, vid, ""); // !unique
                let bf1: Vec<i32> = i32_vec_set(bfree, bfl, vid); // !unique
                let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
                let m1: Vec<i64> = core::strt_del_slot(m0, slab, hole); // !unique
                str_fast_maybe_shrink(m1, slab, b1, bf1)
            } else {
                str_fast_maybe_shrink(core::strt_del_slot(meta, slab, hole), slab, bigs, bfree)
            }
        }
    }

    /// Write one side-val batch item in fast mode into slab and continue batch.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_pm_side_slab(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, slot: i64, key: String, vid: i64, h31: i64, ob: i64, is_new: bool, rest: Vec<(String, String)>, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let kl = key.len();
        let need = core::strt_entry_need(kl, core::strt_side_thresh());
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
            str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref_)
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(m0, slot, h31, kl, u, need, ob, is_new); // !unique
            str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref_)
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
            str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref_)
        }
    }

    /// Write one inline batch item in fast mode into slab and continue batch.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_pm_inline(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, slot: i64, key: String, val: String, h31: i64, ob: i64, is_new: bool, rest: Vec<(String, String)>, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let kl = key.len();
        let vl = val.len();
        let need = core::strt_entry_need(kl, vl);
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_entry(slab, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
            str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref_)
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(m0, slot, h31, kl, vl, u, need, ob, is_new); // !unique
            str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref_)
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
            str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref_)
        }
    }

    /// Apply one validated ordered batch of string writes in non-TTL fast mode, then reply Ok.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn str_fast_put_many(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, entries: Vec<(String, String)>, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        if entries.is_none() {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            str_fast_maybe_shrink(meta, slab, bigs, bfree)
        } else {
            let entry = head(entries);
            let rest = tail(entries);
            let key = head(entry);
            let val = tail(entry);
            let kl = key.len();
            let vl = val.len();
            let is_big = (vl >= core::strt_side_thresh());
            let h31 = str_hash(&meta, key);
            let r = core::strt_find_slot(meta, slab, key, h31);
            let old_vid = (if (r >= 0) { core::strt_slot_side_vid(meta, slab, r) } else { -1 });
            if ((old_vid >= 0) && al_truthy(&(is_big))) {
                str_fast_put_many(meta, slab, vec_set(bigs, old_vid, val), bfree, rest, from, ref_)
            } else if ((r >= 0) && al_truthy(&(core::strt_slot_inplace_ok_p(meta, r, vl)))) {
                let s1: Vec<u8> = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
                let m1: Vec<i64> = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
                str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref_)
            } else if ((r < 0) && al_truthy(&(core::strt_needs_grow_p(meta)))) {
                if (!al_truthy(&(core::strt_can_grow_meta_p(meta)))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else {
                    str_fast_put_many(core::strt_meta_grow_copy(meta), slab, bigs, bfree, entries, from, ref_)
                }
            } else if ((al_truthy(&(is_big)) && (!al_truthy(&(core::strt_can_alloc_big_p(meta))))) ||
                (!(al_truthy(&(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl))))))) {
                send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            } else if (old_vid >= 0) {
                let ob = core::strt_slot_entry_bytes(meta, slab, r);
                let bfl = core::strt_bfree_len(meta);
                let b1: Vec<String> = vec_set(bigs, old_vid, ""); // !unique
                let bf1: Vec<i32> = i32_vec_set(bfree, bfl, old_vid); // !unique
                let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
                str_fast_pm_inline(m0, slab, b1, bf1, r, key, val, h31, ob, None, rest, from, ref_)
            } else if al_truthy(&(is_big)) {
                let is_new = (r < 0);
                let slot = (if al_truthy(&(is_new)) { al_wrap((-1 - r)) } else { r });
                let ob = (if al_truthy(&(is_new)) { 0 } else { core::strt_slot_entry_bytes(meta, slab, slot) });
                let bfl = core::strt_bfree_len(meta);
                if (bfl > 0) {
                    let vid = al_vec_ref(bfree, al_wrap((bfl - 1)));
                    let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
                    let m0: Vec<i64> = core::strt_meta_alloc_big(meta, true); // !unique
                    str_fast_pm_side_slab(m0, slab, b1, bfree, slot, key, vid, h31, ob, is_new, rest, from, ref_)
                } else {
                    let vid = core::strt_big_len(meta);
                    let bcap = bigs.len();
                    if (vid < bcap) {
                        let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
                        let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                        str_fast_pm_side_slab(m0, slab, b1, bfree, slot, key, vid, h31, ob, is_new, rest, from, ref_)
                    } else {
                        let nb: Vec<String> = core::strt_grow_bigs(bigs); // !unique
                        let ncap = nb.len();
                        let nbf: Vec<i32> = core::strt_grow_bfree(bfree, 0, ncap); // !unique
                        let b1: Vec<String> = vec_set(nb, vid, val); // !unique
                        let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                        str_fast_pm_side_slab(m0, slab, b1, nbf, slot, key, vid, h31, ob, is_new, rest, from, ref_)
                    }
                }
            } else {
                let is_new = (r < 0);
                let slot = (if al_truthy(&(is_new)) { al_wrap((-1 - r)) } else { r });
                let ob = (if al_truthy(&(is_new)) { 0 } else { core::strt_slot_entry_bytes(meta, slab, slot) });
                str_fast_pm_inline(meta, slab, bigs, bfree, slot, key, val, h31, ob, is_new, rest, from, ref_)
            }
        }
    }

    /// Zero-TTL-overhead string shard TCO loop; promotes seamlessly to TTL mode on first EtsCmdPutTtl.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
    fn ets_shard_loop_fast(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_ets::EtsShardCmd::EtsCmdGet(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    None;
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    send(
                        from,
                        acr_ets::EtsShardReply::EtsReplyVal(
                            ref__2,
                            core::strt_get(meta, slab, bigs, key, str_hash(&meta, key))
                        )
                    );
                }
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
            acr_ets::EtsShardCmd::EtsCmdPut(key, val, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else if (!(stringp(key) && stringp(val))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else {
                    str_fast_put(meta, slab, bigs, bfree, key, val, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdHas(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    None;
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    send(
                        from,
                        acr_ets::EtsShardReply::EtsReplyBool(ref__2, core::strt_has(meta, slab, key, str_hash(&meta, key)))
                    );
                }
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
            acr_ets::EtsShardCmd::EtsCmdDel(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else {
                    str_fast_del(meta, slab, bigs, bfree, key, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdPutMany(entries, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else if (!al_truthy(&(ets_valid_entries_p(entries)))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else {
                    str_fast_put_many(meta, slab, bigs, bfree, entries, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdGetMany(keys, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    None;
                } else if (!al_truthy(&(ets_valid_keys_p(keys)))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    send(
                        from,
                        acr_ets::EtsShardReply::EtsReplyMany(ref__2, core::strt_read_many(meta, slab, bigs, keys, None))
                    );
                }
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
            acr_ets::EtsShardCmd::EtsCmdUpdateCounter(key, delta, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else {
                    str_fast_counter(meta, slab, bigs, bfree, key, delta, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdSize(from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    None;
                } else {
                    send(from, acr_ets::EtsShardReply::EtsReplyInt(ref__2, core::strt_size(meta)));
                }
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
            acr_ets::EtsShardCmd::EtsCmdKeys(from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    None;
                } else {
                    send(from, acr_ets::EtsShardReply::EtsReplyKeys(ref__2, core::strt_keys(meta, slab)));
                }
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
            acr_ets::EtsShardCmd::EtsCmdTtl(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    None;
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    let hit = core::strt_has(meta, slab, key, str_hash(&meta, key));
                    send(from, acr_ets::EtsShardReply::EtsReplyInt(ref__2, (if al_truthy(&(hit)) { -1 } else { -2 })));
                }
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
            acr_ets::EtsShardCmd::EtsCmdExpireNow(from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    None;
                } else {
                    send(from, acr_ets::EtsShardReply::EtsReplyInt(ref__2, 0));
                }
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
            acr_ets::EtsShardCmd::EtsCmdPutTtl(key, val, ttl_ms, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_p(dl))) {
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else if (!(stringp(key) && stringp(val))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_fast(meta, slab, bigs, bfree)
                } else if (ttl_ms <= 0) {
                    str_fast_del(meta, slab, bigs, bfree, key, from, ref__2)
                } else {
                    let nms = al_wrap(al_div(sys_time_ns(), 1000000));
                    let cap = core::strt_cap(meta);
                    str_ttl_put(meta, slab, bigs, bfree, vec![-1; (cap) as usize], wh::wheel_new(nms, 16), key, val, true, ets_calc_exp(nms, ttl_ms), from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdStop => {
                sym("stopped")
            }
            _ => {
                ets_shard_loop_fast(meta, slab, bigs, bfree)
            }
        }
    }

    /// Shrink meta (remapping tn/w) and/or slab in TTL mode if occupancy fell below hysteresis thresholds.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_shrink_core(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>) -> Symbol {
        if al_truthy(&(core::strt_should_shrink_meta_p(meta))) {
            let ocap = core::strt_cap(meta);
            let ncap = core::strt_shrink_meta_target(meta);
            let nm: Vec<i64> = core::strt_meta_resize_copy(meta, ncap); // !unique
            let ntn: Vec<i32> = core::strt_remap_tnodes(meta, nm, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
            let nw: Vec<i64> = core::strt_remap_wheel(meta, nm, tn, w, 0, ocap); // !unique
            if al_truthy(&(core::strt_should_shrink_slab_p(nm, slab))) {
                let ns: Vec<u8> = core::strt_shrink_slab(nm, slab); // !unique
                let nm2: Vec<i64> = core::strt_compact_meta(nm, slab); // !unique
                ets_shard_loop_ttl(nm2, ns, bigs, bfree, ntn, nw)
            } else {
                ets_shard_loop_ttl(nm, slab, bigs, bfree, ntn, nw)
            }
        } else if al_truthy(&(core::strt_should_shrink_slab_p(meta, slab))) {
            let ns: Vec<u8> = core::strt_shrink_slab(meta, slab); // !unique
            let m2: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            ets_shard_loop_ttl(m2, ns, bigs, bfree, tn, w)
        } else {
            ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        }
    }

    /// Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in TTL mode.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_maybe_shrink(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>) -> Symbol {
        if al_truthy(&(core::strt_should_reset_bigs_p(meta, bigs))) {
            str_ttl_shrink_core(core::strt_meta_reset_bigs(meta), slab, vec![""; (0) as usize], vec![0; (0) as usize], tn, w)
        } else {
            str_ttl_shrink_core(meta, slab, bigs, bfree, tn, w)
        }
    }

    /// After draining expired TTL entries, shrink sparse arenas before dispatching cmd.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_drain_done(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, cmd: EtsShardCmd, now_ns: i64, now_ms: i64, evicted: i64) -> Symbol {
        let rst = core::strt_should_reset_bigs_p(meta, bigs);
        let m0: Vec<i64> = (if al_truthy(&(rst)) { core::strt_meta_reset_bigs(meta) } else { meta }); // !unique
        let b0: Vec<String> = (if al_truthy(&(rst)) { vec![""; (0) as usize] } else { bigs }); // !unique
        let bf0: Vec<i32> = (if al_truthy(&(rst)) { vec![0; (0) as usize] } else { bfree }); // !unique
        if al_truthy(&(core::strt_should_shrink_meta_p(m0))) {
            let ocap = core::strt_cap(m0);
            let ncap = core::strt_shrink_meta_target(m0);
            let nm: Vec<i64> = core::strt_meta_resize_copy(m0, ncap); // !unique
            let ntn: Vec<i32> = core::strt_remap_tnodes(m0, nm, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
            let nw: Vec<i64> = core::strt_remap_wheel(m0, nm, tn, w, 0, ocap); // !unique
            if al_truthy(&(core::strt_should_shrink_slab_p(nm, slab))) {
                let ns: Vec<u8> = core::strt_shrink_slab(nm, slab); // !unique
                let nm2: Vec<i64> = core::strt_compact_meta(nm, slab); // !unique
                str_ttl_dispatch(nm2, ns, b0, bf0, ntn, nw, cmd, now_ns, now_ms, evicted)
            } else {
                str_ttl_dispatch(nm, slab, b0, bf0, ntn, nw, cmd, now_ns, now_ms, evicted)
            }
        } else if al_truthy(&(core::strt_should_shrink_slab_p(m0, slab))) {
            let ns: Vec<u8> = core::strt_shrink_slab(m0, slab); // !unique
            let m2: Vec<i64> = core::strt_compact_meta(m0, slab); // !unique
            str_ttl_dispatch(m2, ns, b0, bf0, tn, w, cmd, now_ns, now_ms, evicted)
        } else {
            str_ttl_dispatch(m0, slab, b0, bf0, tn, w, cmd, now_ns, now_ms, evicted)
        }
    }

    /// Drain all due entries from wheel W-EXP-HEAD via 3-pass backward-shift (freeing side bigs), then dispatch.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_drain(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, cmd: EtsShardCmd, now_ns: i64, now_ms: i64, evicted: i64) -> Symbol {
        if (wh::wheel_exp_head(w) < 0) {
            str_ttl_drain_done(meta, slab, bigs, bfree, tn, w, cmd, now_ns, now_ms, evicted)
        } else {
            let w1: Vec<i64> = wh::wheel_pop_expired(w); // !unique
            let hole = wh::wheel_ret0(w1);
            if ((hole < 0) || (hole >= core::strt_cap(meta))) {
                str_ttl_drain(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, evicted)
            } else {
                let vid = core::strt_slot_side_vid(meta, slab, hole);
                let tn0: Vec<i32> = i32_vec_set(tn, hole, -1); // !unique
                let w2: Vec<i64> = core::strt_shift_wheel(meta, tn0, w1, hole); // !unique
                let tn1: Vec<i32> = core::strt_shift_tnodes(meta, tn0, hole); // !unique
                if (vid >= 0) {
                    let bfl = core::strt_bfree_len(meta);
                    let b1: Vec<String> = vec_set(bigs, vid, ""); // !unique
                    let bf1: Vec<i32> = i32_vec_set(bfree, bfl, vid); // !unique
                    let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
                    let m1: Vec<i64> = core::strt_del_slot(m0, slab, hole); // !unique
                    str_ttl_drain(m1, slab, b1, bf1, tn1, w2, cmd, now_ns, now_ms, al_wrap((evicted + 1)))
                } else {
                    str_ttl_drain(core::strt_del_slot(meta, slab, hole), slab, bigs, bfree, tn1, w2, cmd, now_ns, now_ms, al_wrap((evicted + 1)))
                }
            }
        }
    }

    /// Schedule or cancel wheel node for slot s after a TTL-mode string write, then loop.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_finish_link(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, s: i64, with_ttl: bool, exp_ms: i64) -> Symbol {
        let old_nid = al_vec_ref(tn, s);
        if al_truthy(&(with_ttl)) {
            let w1: Vec<i64> = wh::wheel_schedule(w, old_nid, s, exp_ms); // !unique
            let tn1: Vec<i32> = i32_vec_set(tn, s, wh::wheel_ret0(w1)); // !unique
            str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn1, w1)
        } else if (old_nid >= 0) {
            let w1: Vec<i64> = wh::wheel_cancel(w, old_nid); // !unique
            let tn1: Vec<i32> = i32_vec_set(tn, s, -1); // !unique
            str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn1, w1)
        } else {
            str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn, w)
        }
    }

    /// Append inline string entry in TTL mode and finish wheel scheduling (or preserve TTL for counters).
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_write_inline(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, s: i64, key: String, val: String, h31: i64, old_bytes: i64, is_new: bool, with_ttl: bool, exp_ms: i64, preserve_ttl: bool) -> Symbol {
        let kl = key.len();
        let vl = val.len();
        let need = core::strt_entry_need(kl, vl);
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_entry(slab, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
            if al_truthy(&(preserve_ttl)) {
                str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w)
            } else {
                str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
            }
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(m0, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
            if al_truthy(&(preserve_ttl)) {
                str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w)
            } else {
                str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
            }
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
            if al_truthy(&(preserve_ttl)) {
                str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w)
            } else {
                str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
            }
        }
    }

    /// Append side-arena (>=1 KiB) entry [key][u32 vid] into slab in TTL mode, then finish wheel link.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_write_side_slab(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, s: i64, key: String, vid: i64, h31: i64, old_bytes: i64, is_new: bool, with_ttl: bool, exp_ms: i64) -> Symbol {
        let kl = key.len();
        let need = core::strt_entry_need(kl, core::strt_side_thresh());
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
            str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(m0, s, h31, kl, u, need, old_bytes, is_new); // !unique
            str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
            str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
        }
    }

    /// Allocate a side-arena slot in TTL mode and write [key][u32 vid] into slab.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_write_side(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, s: i64, key: String, val: String, h31: i64, old_bytes: i64, is_new: bool, with_ttl: bool, exp_ms: i64) -> Symbol {
        let bfl = core::strt_bfree_len(meta);
        if (bfl > 0) {
            let vid = al_vec_ref(bfree, al_wrap((bfl - 1)));
            let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
            let m0: Vec<i64> = core::strt_meta_alloc_big(meta, true); // !unique
            str_ttl_write_side_slab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, old_bytes, is_new, with_ttl, exp_ms)
        } else {
            let vid = core::strt_big_len(meta);
            let bcap = bigs.len();
            if (vid < bcap) {
                let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
                let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                str_ttl_write_side_slab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, old_bytes, is_new, with_ttl, exp_ms)
            } else {
                let nb: Vec<String> = core::strt_grow_bigs(bigs); // !unique
                let ncap = nb.len();
                let nbf: Vec<i32> = core::strt_grow_bfree(bfree, 0, ncap); // !unique
                let b1: Vec<String> = vec_set(nb, vid, val); // !unique
                let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                str_ttl_write_side_slab(m0, slab, b1, nbf, tn, w, s, key, vid, h31, old_bytes, is_new, with_ttl, exp_ms)
            }
        }
    }

    /// Put or put-ttl in TTL mode with atomic capacity pre-check, zero-copy side arena, and 2x growth/remap.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_put(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, key: String, val: String, with_ttl: bool, exp_ms: i64, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let h31 = str_hash(&meta, key);
        let r = core::strt_find_slot(meta, slab, key, h31);
        let kl = key.len();
        let vl = val.len();
        let is_big = (vl >= core::strt_side_thresh());
        let old_vid = (if (r >= 0) { core::strt_slot_side_vid(meta, slab, r) } else { -1 });
        let needs_wn = (if al_truthy(&(with_ttl)) { ((r < 0) || (al_vec_ref(tn, r) < 0)) } else { None });
        let inpl = (if (r >= 0) { core::strt_slot_inplace_ok_p(meta, r, vl) } else { None });
        if (al_truthy(&(needs_wn)) && (!al_truthy(&(wh::wheel_can_alloc_p(w))))) {
            send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
            ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        } else if ((old_vid >= 0) && al_truthy(&(is_big))) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            str_ttl_finish_link(meta, slab, vec_set(bigs, old_vid, val), bfree, tn, w, r, with_ttl, exp_ms)
        } else if al_truthy(&(inpl)) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let s1: Vec<u8> = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
            let m1: Vec<i64> = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
            str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, r, with_ttl, exp_ms)
        } else if (((r < 0) &&
                al_truthy(&(core::strt_needs_grow_p(meta))) &&
                (!al_truthy(&(core::strt_can_grow_meta_p(meta))))) ||
            (al_truthy(&(is_big)) && (!al_truthy(&(core::strt_can_alloc_big_p(meta))))) ||
            (!(al_truthy(&(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl))))))) {
            send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
            ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        } else if (old_vid >= 0) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let ob = core::strt_slot_entry_bytes(meta, slab, r);
            let bfl = core::strt_bfree_len(meta);
            let b1: Vec<String> = vec_set(bigs, old_vid, ""); // !unique
            let bf1: Vec<i32> = i32_vec_set(bfree, bfl, old_vid); // !unique
            let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
            str_ttl_write_inline(m0, slab, b1, bf1, tn, w, r, key, val, h31, ob, None, with_ttl, exp_ms, None)
        } else if (r >= 0) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let ob = core::strt_slot_entry_bytes(meta, slab, r);
            if al_truthy(&(is_big)) {
                str_ttl_write_side(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, None, with_ttl, exp_ms)
            } else {
                str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, None, with_ttl, exp_ms, None)
            }
        } else if al_truthy(&(core::strt_needs_grow_p(meta))) {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let ocap = core::strt_cap(meta);
            let nm: Vec<i64> = core::strt_meta_grow_copy(meta); // !unique
            let ncap = core::strt_cap(nm);
            let ntn: Vec<i32> = core::strt_remap_tnodes(meta, nm, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
            let nw: Vec<i64> = core::strt_remap_wheel(meta, nm, tn, w, 0, ocap); // !unique
            let s2 = al_wrap((-1 - core::strt_find_slot(nm, slab, key, h31)));
            if al_truthy(&(is_big)) {
                str_ttl_write_side(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0, true, with_ttl, exp_ms)
            } else {
                str_ttl_write_inline(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0, true, with_ttl, exp_ms, None)
            }
        } else {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            let s2 = al_wrap((-1 - r));
            if al_truthy(&(is_big)) {
                str_ttl_write_side(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0, true, with_ttl, exp_ms)
            } else {
                str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0, true, with_ttl, exp_ms, None)
            }
        }
    }

    /// Delete string key in TTL mode via 3-pass backward-shift, freeing any side value and shrinking if sparse.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_del(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, key: String, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let hole = core::strt_find_slot(meta, slab, key, str_hash(&meta, key));
        send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
        if (hole < 0) {
            ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        } else {
            let old_nid = al_vec_ref(tn, hole);
            let vid = core::strt_slot_side_vid(meta, slab, hole);
            let w1: Vec<i64> = (if (old_nid >= 0) { wh::wheel_cancel(w, old_nid) } else { w }); // !unique
            let tn0: Vec<i32> = i32_vec_set(tn, hole, -1); // !unique
            let w2: Vec<i64> = core::strt_shift_wheel(meta, tn0, w1, hole); // !unique
            let tn1: Vec<i32> = core::strt_shift_tnodes(meta, tn0, hole); // !unique
            if (vid >= 0) {
                let bfl = core::strt_bfree_len(meta);
                let b1: Vec<String> = vec_set(bigs, vid, ""); // !unique
                let bf1: Vec<i32> = i32_vec_set(bfree, bfl, vid); // !unique
                let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
                let m1: Vec<i64> = core::strt_del_slot(m0, slab, hole); // !unique
                str_ttl_maybe_shrink(m1, slab, b1, bf1, tn1, w2)
            } else {
                str_ttl_maybe_shrink(core::strt_del_slot(meta, slab, hole), slab, bigs, bfree, tn1, w2)
            }
        }
    }

    /// Update counter in TTL mode with capacity pre-check, preserving any existing TTL on live keys.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_counter(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, key: String, delta: i64, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let h31 = str_hash(&meta, key);
        let r = core::strt_find_slot(meta, slab, key, h31);
        let cur_text = (if (r >= 0) { core::strt_slot_val_at(meta, slab, bigs, r) } else { None });
        let res = core::ets_counter_add(cur_text, delta);
        if symbolp(res) {
            send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, res));
            ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        } else {
            let nv: i64 = res;
            let ns = nv.to_string();
            let kl = key.len();
            let vl = ns.len();
            let old_vid = (if (r >= 0) { core::strt_slot_side_vid(meta, slab, r) } else { -1 });
            if ((r >= 0) && al_truthy(&(core::strt_slot_inplace_ok_p(meta, r, vl)))) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let s1: Vec<u8> = core::strt_write_slab_val_inplace(meta, slab, r, ns); // !unique
                let m1: Vec<i64> = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
                ets_shard_loop_ttl(m1, s1, bigs, bfree, tn, w)
            } else if (((r < 0) &&
                    al_truthy(&(core::strt_needs_grow_p(meta))) &&
                    (!al_truthy(&(core::strt_can_grow_meta_p(meta))))) ||
                (!(al_truthy(&(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl))))))) {
                send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            } else if (old_vid >= 0) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let ob = core::strt_slot_entry_bytes(meta, slab, r);
                let bfl = core::strt_bfree_len(meta);
                let b1: Vec<String> = vec_set(bigs, old_vid, ""); // !unique
                let bf1: Vec<i32> = i32_vec_set(bfree, bfl, old_vid); // !unique
                let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
                str_ttl_write_inline(m0, slab, b1, bf1, tn, w, r, key, ns, h31, ob, None, None, 0, true)
            } else if (r >= 0) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let ob = core::strt_slot_entry_bytes(meta, slab, r);
                str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, r, key, ns, h31, ob, None, None, 0, true)
            } else if al_truthy(&(core::strt_needs_grow_p(meta))) {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                let ocap = core::strt_cap(meta);
                let nm: Vec<i64> = core::strt_meta_grow_copy(meta); // !unique
                let ncap = core::strt_cap(nm);
                let ntn: Vec<i32> = core::strt_remap_tnodes(meta, nm, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
                let nw: Vec<i64> = core::strt_remap_wheel(meta, nm, tn, w, 0, ocap); // !unique
                let s2 = al_wrap((-1 - core::strt_find_slot(nm, slab, key, h31)));
                str_ttl_write_inline(nm, slab, bigs, bfree, ntn, nw, s2, key, ns, h31, 0, true, None, 0, true)
            } else {
                send(from, acr_ets::EtsShardReply::EtsReplyInt(ref_, nv));
                str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, al_wrap((-1 - r)), key, ns, h31, 0, true, None, 0, true)
            }
        }
    }

    /// Write one side-val batch item in TTL mode into slab (TTL already cancelled) and continue batch.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_pm_side_slab(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, slot: i64, key: String, vid: i64, h31: i64, ob: i64, is_new: bool, rest: Vec<(String, String)>, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let kl = key.len();
        let need = core::strt_entry_need(kl, core::strt_side_thresh());
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
            str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref_)
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(m0, slot, h31, kl, u, need, ob, is_new); // !unique
            str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref_)
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
            let m1: Vec<i64> = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
            str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref_)
        }
    }

    /// Write one inline batch item in TTL mode into slab (TTL already cancelled) and continue batch.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_pm_inline(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, slot: i64, key: String, val: String, h31: i64, ob: i64, is_new: bool, rest: Vec<(String, String)>, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        let kl = key.len();
        let vl = val.len();
        let need = core::strt_entry_need(kl, vl);
        if al_truthy(&(core::strt_slab_fits_p(meta, slab, need))) {
            let u = core::strt_used(meta);
            let s1: Vec<u8> = core::strt_write_slab_entry(slab, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
            str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref_)
        } else if al_truthy(&(core::strt_slab_should_compact_p(meta, slab, need))) {
            let ns0: Vec<u8> = core::strt_compact_slab(meta, slab, need); // !unique
            let m0: Vec<i64> = core::strt_compact_meta(meta, slab); // !unique
            let u = core::strt_used(m0);
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(m0, slot, h31, kl, vl, u, need, ob, is_new); // !unique
            str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref_)
        } else {
            let u = core::strt_used(meta);
            let ns0: Vec<u8> = core::strt_grow_slab(slab, u, need); // !unique
            let s1: Vec<u8> = core::strt_write_slab_entry(ns0, u, key, val); // !unique
            let m1: Vec<i64> = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
            str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref_)
        }
    }

    /// Apply one validated ordered write batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_put_many(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, entries: Vec<(String, String)>, from: Pid<EtsShardReply>, ref_: i64) -> Symbol {
        if entries.is_none() {
            send(from, acr_ets::EtsShardReply::EtsReplyOk(ref_));
            str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn, w)
        } else {
            let entry = head(entries);
            let rest = tail(entries);
            let key = head(entry);
            let val = tail(entry);
            let kl = key.len();
            let vl = val.len();
            let is_big = (vl >= core::strt_side_thresh());
            let h31 = str_hash(&meta, key);
            let r = core::strt_find_slot(meta, slab, key, h31);
            let old_vid = (if (r >= 0) { core::strt_slot_side_vid(meta, slab, r) } else { -1 });
            if ((r < 0) && al_truthy(&(core::strt_needs_grow_p(meta)))) {
                if (!al_truthy(&(core::strt_can_grow_meta_p(meta)))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else {
                    let ocap = core::strt_cap(meta);
                    let nm: Vec<i64> = core::strt_meta_grow_copy(meta); // !unique
                    let ncap = core::strt_cap(nm);
                    let ntn: Vec<i32> = core::strt_remap_tnodes(meta, nm, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
                    let nw: Vec<i64> = core::strt_remap_wheel(meta, nm, tn, w, 0, ocap); // !unique
                    str_ttl_put_many(nm, slab, bigs, bfree, ntn, nw, entries, from, ref_)
                }
            } else if ((old_vid >= 0) && al_truthy(&(is_big))) {
                let b1: Vec<String> = vec_set(bigs, old_vid, val); // !unique
                let old_nid = al_vec_ref(tn, r);
                if (old_nid >= 0) {
                    str_ttl_put_many(meta, slab, b1, bfree, i32_vec_set(tn, r, -1), wh::wheel_cancel(w, old_nid), rest, from, ref_)
                } else {
                    str_ttl_put_many(meta, slab, b1, bfree, tn, w, rest, from, ref_)
                }
            } else if ((r >= 0) && al_truthy(&(core::strt_slot_inplace_ok_p(meta, r, vl)))) {
                let s1: Vec<u8> = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
                let m1: Vec<i64> = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
                let old_nid = al_vec_ref(tn, r);
                if (old_nid >= 0) {
                    str_ttl_put_many(m1, s1, bigs, bfree, i32_vec_set(tn, r, -1), wh::wheel_cancel(w, old_nid), rest, from, ref_)
                } else {
                    str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref_)
                }
            } else if ((al_truthy(&(is_big)) && (!al_truthy(&(core::strt_can_alloc_big_p(meta))))) ||
                (!(al_truthy(&(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl))))))) {
                send(from, acr_ets::EtsShardReply::EtsReplyErr(ref_, sym("capacity")));
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            } else {
                let is_new = (r < 0);
                let slot = (if al_truthy(&(is_new)) { al_wrap((-1 - r)) } else { r });
                let ob = (if al_truthy(&(is_new)) { 0 } else { core::strt_slot_entry_bytes(meta, slab, slot) });
                let old_nid = (if al_truthy(&(is_new)) { -1 } else { al_vec_ref(tn, slot) });
                let w1: Vec<i64> = (if (old_nid >= 0) { wh::wheel_cancel(w, old_nid) } else { w }); // !unique
                let tn1: Vec<i32> = (if (old_nid >= 0) { i32_vec_set(tn, slot, -1) } else { tn }); // !unique
                if (old_vid >= 0) {
                    let bfl = core::strt_bfree_len(meta);
                    let b1: Vec<String> = vec_set(bigs, old_vid, ""); // !unique
                    let bf1: Vec<i32> = i32_vec_set(bfree, bfl, old_vid); // !unique
                    let m0: Vec<i64> = core::strt_meta_free_big(meta); // !unique
                    str_ttl_pm_inline(m0, slab, b1, bf1, tn1, w1, slot, key, val, h31, ob, None, rest, from, ref_)
                } else if al_truthy(&(is_big)) {
                    let bfl = core::strt_bfree_len(meta);
                    if (bfl > 0) {
                        let vid = al_vec_ref(bfree, al_wrap((bfl - 1)));
                        let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
                        let m0: Vec<i64> = core::strt_meta_alloc_big(meta, true); // !unique
                        str_ttl_pm_side_slab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, is_new, rest, from, ref_)
                    } else {
                        let vid = core::strt_big_len(meta);
                        let bcap = bigs.len();
                        if (vid < bcap) {
                            let b1: Vec<String> = vec_set(bigs, vid, val); // !unique
                            let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                            str_ttl_pm_side_slab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, is_new, rest, from, ref_)
                        } else {
                            let nb: Vec<String> = core::strt_grow_bigs(bigs); // !unique
                            let ncap = nb.len();
                            let nbf: Vec<i32> = core::strt_grow_bfree(bfree, 0, ncap); // !unique
                            let b1: Vec<String> = vec_set(nb, vid, val); // !unique
                            let m0: Vec<i64> = core::strt_meta_alloc_big(meta, None); // !unique
                            str_ttl_pm_side_slab(m0, slab, b1, nbf, tn1, w1, slot, key, vid, h31, ob, is_new, rest, from, ref_)
                        }
                    }
                } else {
                    str_ttl_pm_inline(meta, slab, bigs, bfree, tn1, w1, slot, key, val, h31, ob, is_new, rest, from, ref_)
                }
            }
        }
    }

    /// Compute remaining TTL in ms for a string key in TTL mode (>0 expiring, -1 persistent, -2 absent).
    // local
    fn str_ttl_of(meta: &[i64], slab: &[u8], tn: &[i32], w: &[i64], key: String, now_ms: i64) -> i64 {
        let r = core::strt_find_slot(meta, slab, key, str_hash(meta, key));
        if (r < 0) {
            -2
        } else {
            let nid = al_vec_ref(tn, r);
            if (nid < 0) {
                -1
            } else {
                let rem = al_wrap((wh::wheel_node_exp(w, nid) - now_ms));
                if (rem > 0) {
                    rem
                } else {
                    1
                }
            }
        }
    }

    /// Dispatch one string shard command in TTL mode after due expirations have been drained.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn str_ttl_dispatch(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>, cmd: EtsShardCmd, now_ns: i64, now_ms: i64, evicted: i64) -> Symbol {
        match cmd {
            acr_ets::EtsShardCmd::EtsCmdPut(key, val, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else if (!(stringp(key) && stringp(val))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else {
                    str_ttl_put(meta, slab, bigs, bfree, tn, w, key, val, None, 0, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdPutTtl(key, val, ttl_ms, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else if (!(stringp(key) && stringp(val))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else if (ttl_ms <= 0) {
                    str_ttl_del(meta, slab, bigs, bfree, tn, w, key, from, ref__2)
                } else {
                    let nms = (if (now_ns > 0) { now_ms } else { al_wrap(al_div(sys_time_ns(), 1000000)) });
                    let w1: Vec<i64> = wh::wheel_advance(w, nms); // !unique
                    let wcur = wh::wheel_cur(w1);
                    let eff_ms = (if (nms < wcur) { wcur } else { nms });
                    str_ttl_put(meta, slab, bigs, bfree, tn, w1, key, val, true, ets_calc_exp(eff_ms, ttl_ms), from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdGet(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    None;
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    send(
                        from,
                        acr_ets::EtsShardReply::EtsReplyVal(
                            ref__2,
                            core::strt_get(meta, slab, bigs, key, str_hash(&meta, key))
                        )
                    );
                }
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
            acr_ets::EtsShardCmd::EtsCmdHas(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    None;
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    send(
                        from,
                        acr_ets::EtsShardReply::EtsReplyBool(ref__2, core::strt_has(meta, slab, key, str_hash(&meta, key)))
                    );
                }
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
            acr_ets::EtsShardCmd::EtsCmdDel(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else {
                    str_ttl_del(meta, slab, bigs, bfree, tn, w, key, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdUpdateCounter(key, delta, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else {
                    str_ttl_counter(meta, slab, bigs, bfree, tn, w, key, delta, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdSize(from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    send(from, acr_ets::EtsShardReply::EtsReplyInt(ref__2, core::strt_size(meta)));
                }
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
            acr_ets::EtsShardCmd::EtsCmdKeys(from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    send(from, acr_ets::EtsShardReply::EtsReplyKeys(ref__2, core::strt_keys(meta, slab)));
                }
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
            acr_ets::EtsShardCmd::EtsCmdGetMany(keys, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    None;
                } else if (!al_truthy(&(ets_valid_keys_p(keys)))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    send(
                        from,
                        acr_ets::EtsShardReply::EtsReplyMany(ref__2, core::strt_read_many(meta, slab, bigs, keys, None))
                    );
                }
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
            acr_ets::EtsShardCmd::EtsCmdPutMany(entries, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else if (!al_truthy(&(ets_valid_entries_p(entries)))) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                    ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
                } else {
                    str_ttl_put_many(meta, slab, bigs, bfree, tn, w, entries, from, ref__2)
                }
            }
            acr_ets::EtsShardCmd::EtsCmdTtl(key, from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    None;
                } else if (!stringp(key)) {
                    send(from, acr_ets::EtsShardReply::EtsReplyErr(ref__2, sym("badarg")));
                } else {
                    let nms = (if (now_ns > 0) { now_ms } else { al_wrap(al_div(sys_time_ns(), 1000000)) });
                    send(from, acr_ets::EtsShardReply::EtsReplyInt(ref__2, str_ttl_of(&meta, &slab, &tn, &w, key, nms)));
                }
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
            acr_ets::EtsShardCmd::EtsCmdExpireNow(from, ref__2, dl) => {
                if al_truthy(&(ets_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    send(from, acr_ets::EtsShardReply::EtsReplyInt(ref__2, evicted));
                }
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
            _ => {
                ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            }
        }
    }

    /// TTL-mode string shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
    // local
    // !caps: (!io !actors)
    // !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
    fn ets_shard_loop_ttl(meta: Vec<i64>, slab: Vec<u8>, bigs: Vec<String>, bfree: Vec<i32>, tn: Vec<i32>, w: Vec<i64>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_ets::EtsShardCmd::EtsCmdStop => {
                sym("stopped")
            }
            cmd => {
                if (wh::wheel_live(w) > 0) {
                    let now_ns = sys_time_ns();
                    let now_ms = al_wrap(al_div(now_ns, 1000000));
                    let w1: Vec<i64> = wh::wheel_advance(w, now_ms); // !unique
                    if (wh::wheel_exp_cnt(w1) > 0) {
                        str_ttl_drain(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, 0)
                    } else {
                        str_ttl_dispatch(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, 0)
                    }
                } else {
                    str_ttl_dispatch(meta, slab, bigs, bfree, tn, w, cmd, 0, 0, 0)
                }
            }
        }
    }

    /// Spawn n string shard actors with initial capacity init-cap, capped initial slab, and HashDoS seed.
    // local
    // !caps: (!io !actors)
    // !unique: sv: (!vec (pid etsshardcmd))
    fn ets_spawn_shards(n: i64, i: i64, init_cap: i64, init_slab: i64, seed: i64, sseed: i64, sv: Vec<Pid<EtsShardCmd>>, acc: Vec<Pid<EtsShardCmd>>) -> EtsTable {
        if (i < 0) {
            make_etstable(acc, n, sv, seed)
        } else {
            let p: Pid<EtsShardCmd> = spawn(
                (|| {
                    ets_shard_loop_fast(core::strt_new_meta_seeded(init_cap, init_slab, sseed), core::strt_new_slab(init_slab), vec![""; (0) as usize], vec![0; (0) as usize])
                }),
                None
            );
            let sv1: Vec<Pid<EtsShardCmd>> = vec_set(sv, i, p); // !unique
            ets_spawn_shards(n, al_wrap((i - 1)), init_cap, init_slab, seed, sseed, sv1, cons(p, acc))
        }
    }

    /// Create a new sharded string ETS table with explicit initial per-shard slot capacity (slab capped <= 4 MiB).
    // !caps: (!io !actors)
    pub fn ets_new_cap(n_shards: i64, init_shard_cap: i64) -> EtsTable {
        let n = (if (n_shards < 1) { 1 } else { n_shards });
        let cap = core::ets_pow2_cap(init_shard_cap, 8388608);
        let raw_slab = al_wrap((cap << 4));
        let init_slab = (if (raw_slab > 4194304) { 4194304 } else { raw_slab });
        let seed = ets_fresh_seed();
        let sseed = core::splitmix61_seeded(seed, 712545724962285505);
        let p0: Pid<EtsShardCmd> = spawn(
            (|| {
                ets_shard_loop_fast(core::strt_new_meta_seeded(cap, init_slab, sseed), core::strt_new_slab(init_slab), vec![""; (0) as usize], vec![0; (0) as usize])
            }),
            None
        );
        let sv0: Vec<Pid<EtsShardCmd>> = vec![p0; (n) as usize]; // !unique
        ets_spawn_shards(n, al_wrap((n - 2)), cap, init_slab, seed, sseed, sv0, vec![p0])
    }

    /// Create a new sharded string ETS table with at least 1 actor shard (16 initial slots/shard).
    // !caps: (!io !actors)
    pub fn ets_new(n_shards: i64) -> EtsTable {
        ets_new_cap(n_shards, 16)
    }

    /// Route a string key to its shard actor pid in O(1) via keyed Lemire fastrange + flat vector lookup.
    // local
    fn ets_shard_for(tbl: EtsTable, key: String) -> Pid<EtsShardCmd> {
        al_vec_ref(etstable_shard_vec(tbl), core::ets_shard_idx_str_seeded(key, etstable_n_shards(tbl), etstable_seed(tbl)))
    }

    /// Clamp one liveness-probe receive slice against remaining deadline ms.
    // local
    fn ets_slice_ms(rem: i64, slice: i64) -> i64 {
        if (rem <= 0) {
            0
        } else if (rem < slice) {
            rem
        } else {
            slice
        }
    }

    /// Await EtsReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn ets_await_ok(sh: Pid<EtsShardCmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> bool {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = ets_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        ets_await_ok(sh, ref_, dl, ns, ets_slice_ms(rem, ns))
                    } else {
                        ets_await_ok(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                        if (r2 == ref_) {
                            true
                        } else {
                            ets_await_ok(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyVal(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_ok(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyBool(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_ok(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyInt(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_ok(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyKeys(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_ok(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyMany(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_ok(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_ok(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Await EtsReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn ets_await_val(sh: Pid<EtsShardCmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> Option<String> {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = ets_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        ets_await_val(sh, ref_, dl, ns, ets_slice_ms(rem, ns))
                    } else {
                        ets_await_val(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets::EtsShardReply::EtsReplyVal(r2, val) => {
                        if (r2 == ref_) {
                            val
                        } else {
                            ets_await_val(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_val(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyBool(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_val(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyInt(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_val(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyKeys(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_val(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyMany(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_val(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_val(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Await EtsReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn ets_await_bool(sh: Pid<EtsShardCmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> bool {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = ets_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        ets_await_bool(sh, ref_, dl, ns, ets_slice_ms(rem, ns))
                    } else {
                        ets_await_bool(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets::EtsShardReply::EtsReplyBool(r2, flag) => {
                        if (r2 == ref_) {
                            flag
                        } else {
                            ets_await_bool(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_bool(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyVal(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_bool(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyInt(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_bool(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyKeys(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_bool(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyMany(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_bool(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_bool(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Await EtsReplyInt (or EtsReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn ets_await_int(sh: Pid<EtsShardCmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> Option<i64> {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = ets_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        ets_await_int(sh, ref_, dl, ns, ets_slice_ms(rem, ns))
                    } else {
                        ets_await_int(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets::EtsShardReply::EtsReplyInt(r2, num) => {
                        if (r2 == ref_) {
                            num
                        } else {
                            ets_await_int(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_int(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_int(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyVal(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_int(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyBool(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_int(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyKeys(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_int(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                    acr_ets::EtsShardReply::EtsReplyMany(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            ets_await_int(sh, ref_, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Insert or update a persistent string key-value pair (cancels any prior TTL); returns nil on dead/badarg.
    // !caps: (!io !actors)
    pub fn ets_put(tbl: EtsTable, key: String, val: String) -> bool {
        if (!(stringp(key) && stringp(val))) {
            None
        } else {
            let sh = ets_shard_for(tbl, key);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                None
            } else {
                let me: Pid<EtsShardReply> = self_();
                let ref__2 = ets_fresh_ref();
                let dl = ets_deadline();
                send(sh, acr_ets::EtsShardCmd::EtsCmdPut(key, val, me, ref__2, dl));
                ets_await_ok(sh, ref__2, dl, 25, 25)
            }
        }
    }

    /// Insert or update a string key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
    // !caps: (!io !actors)
    pub fn ets_put_ttl(tbl: EtsTable, key: String, val: String, ttl_ms: i64) -> bool {
        if (!(stringp(key) && stringp(val))) {
            None
        } else {
            let sh = ets_shard_for(tbl, key);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                None
            } else {
                let me: Pid<EtsShardReply> = self_();
                let ref__2 = ets_fresh_ref();
                let dl = ets_deadline();
                send(sh, acr_ets::EtsShardCmd::EtsCmdPutTtl(key, val, ttl_ms, me, ref__2, dl));
                ets_await_ok(sh, ref__2, dl, 25, 25)
            }
        }
    }

    /// Retrieve the value for key, or nil if absent, expired, malformed, or dead shard (zero-copy for >=1 KiB).
    // !caps: (!io !actors)
    pub fn ets_get(tbl: EtsTable, key: String) -> Option<String> {
        if (!stringp(key)) {
            None
        } else {
            let sh = ets_shard_for(tbl, key);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                None
            } else {
                let me: Pid<EtsShardReply> = self_();
                let ref__2 = ets_fresh_ref();
                let dl = ets_deadline();
                send(sh, acr_ets::EtsShardCmd::EtsCmdGet(key, me, ref__2, dl));
                ets_await_val(sh, ref__2, dl, 25, 25)
            }
        }
    }

    /// Check whether a live string key exists in the table.
    // !caps: (!io !actors)
    pub fn ets_has(tbl: EtsTable, key: String) -> bool {
        if (!stringp(key)) {
            None
        } else {
            let sh = ets_shard_for(tbl, key);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                None
            } else {
                let me: Pid<EtsShardReply> = self_();
                let ref__2 = ets_fresh_ref();
                let dl = ets_deadline();
                send(sh, acr_ets::EtsShardCmd::EtsCmdHas(key, me, ref__2, dl));
                ets_await_bool(sh, ref__2, dl, 25, 25)
            }
        }
    }

    /// Delete a string key from the table via backward-shift deletion.
    // !caps: (!io !actors)
    pub fn ets_del(tbl: EtsTable, key: String) -> bool {
        if (!stringp(key)) {
            None
        } else {
            let sh = ets_shard_for(tbl, key);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                None
            } else {
                let me: Pid<EtsShardReply> = self_();
                let ref__2 = ets_fresh_ref();
                let dl = ets_deadline();
                send(sh, acr_ets::EtsShardCmd::EtsCmdDel(key, me, ref__2, dl));
                ets_await_ok(sh, ref__2, dl, 25, 25)
            }
        }
    }

    /// Query remaining TTL in ms for a string key (>0 expiring, -1 persistent, -2 absent/dead/badarg).
    // !caps: (!io !actors)
    pub fn ets_ttl(tbl: EtsTable, key: String) -> i64 {
        if (!stringp(key)) {
            -2
        } else {
            let sh = ets_shard_for(tbl, key);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                -2
            } else {
                let me: Pid<EtsShardReply> = self_();
                let ref__2 = ets_fresh_ref();
                let dl = ets_deadline();
                let _s = send(sh, acr_ets::EtsShardCmd::EtsCmdTtl(key, me, ref__2, dl));
                let res = ets_await_int(sh, ref__2, dl, 25, 25);
                if res.is_none() {
                    -2
                } else {
                    res
                }
            }
        }
    }

    /// Atomically add delta to a decimal counter key, returning nil on invalid input, overflow or timeout.
    // !caps: (!io !actors)
    pub fn ets_update_counter(tbl: EtsTable, key: String, delta: i64) -> Option<i64> {
        if (!stringp(key)) {
            None
        } else {
            let sh = ets_shard_for(tbl, key);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                None
            } else {
                let me: Pid<EtsShardReply> = self_();
                let ref__2 = ets_fresh_ref();
                let dl = ets_deadline();
                send(sh, acr_ets::EtsShardCmd::EtsCmdUpdateCounter(key, delta, me, ref__2, dl));
                ets_await_int(sh, ref__2, dl, 25, 25)
            }
        }
    }

    /// Group validated read keys into a flat affine vector of per-shard lists using the table's HashDoS seed.
    // local
    // !unique: groups: (!vec (list str))
    fn ets_group_keys(keys: Vec<String>, n: i64, seed: i64, groups: Vec<Vec<String>>) -> Vec<Vec<String>> {
        if keys.is_none() {
            groups
        } else {
            let key = head(keys);
            let idx = core::ets_shard_idx_str_seeded(key, n, seed);
            let cur = al_vec_ref(groups, idx);
            ets_group_keys(tail(keys), n, seed, vec_set(groups, idx, cons(key, cur)))
        }
    }

    /// Group validated write entries into a flat affine vector of per-shard reversed lists.
    // local
    // !unique: groups: (!vec (list (pair str str)))
    fn ets_group_entries(entries: Vec<(String, String)>, n: i64, seed: i64, groups: Vec<Vec<(String, String)>>) -> Vec<Vec<(String, String)>> {
        if entries.is_none() {
            groups
        } else {
            let entry = head(entries);
            let idx = core::ets_shard_idx_str_seeded(head(entry), n, seed);
            let cur = al_vec_ref(groups, idx);
            ets_group_entries(tail(entries), n, seed, vec_set(groups, idx, cons(entry, cur)))
        }
    }

    /// Send one read batch per occupied shard; returns sent count or -1 if any target shard is dead.
    // local
    // !caps: !actors
    fn ets_send_reads(svec: Vec<Pid<EtsShardCmd>>, groups: Vec<Vec<String>>, i: i64, n: i64, me: Pid<EtsShardReply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (i >= n) {
            sent
        } else {
            let ks = al_vec_ref(groups, i);
            if ks.is_none() {
                ets_send_reads(svec, groups, al_wrap((i + 1)), n, me, ref_, dl, sent)
            } else {
                let sh = al_vec_ref(svec, i);
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    -1
                } else {
                    send(sh, acr_ets::EtsShardCmd::EtsCmdGetMany(ks, me, ref_, dl));
                    ets_send_reads(svec, groups, al_wrap((i + 1)), n, me, ref_, dl, al_wrap((sent + 1)))
                }
            }
        }
    }

    /// Send one ordered write batch per occupied shard; returns sent count or -1 if any target shard is dead.
    // local
    // !caps: !actors
    fn ets_send_writes(svec: Vec<Pid<EtsShardCmd>>, groups: Vec<Vec<(String, String)>>, i: i64, n: i64, me: Pid<EtsShardReply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (i >= n) {
            sent
        } else {
            let es = al_vec_ref(groups, i);
            if es.is_none() {
                ets_send_writes(svec, groups, al_wrap((i + 1)), n, me, ref_, dl, sent)
            } else {
                let sh = al_vec_ref(svec, i);
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    -1
                } else {
                    send(sh, acr_ets::EtsShardCmd::EtsCmdPutMany(reverse(es), me, ref_, dl));
                    ets_send_writes(svec, groups, al_wrap((i + 1)), n, me, ref_, dl, al_wrap((sent + 1)))
                }
            }
        }
    }

    /// Merge (key . val) pairs into an affine !map in place via FBIP.
    // local
    // !unique: acc: (!map str str), -> (!map str str)
    fn ets_merge_pairs(acc: HashMap<String, String>, entries: Vec<(String, String)>) -> HashMap<String, String> {
        if entries.is_none() {
            acc
        } else {
            let e = head(entries);
            ets_merge_pairs(map_put(acc, head(e), tail(e)), tail(entries))
        }
    }

    /// Await n EtsReplyMany batch responses, discarding stale EtsReply* messages inline.
    // local
    // !caps: (!io !actors)
    // !unique: acc: (!map str str)
    fn ets_await_reads(n: i64, ref_: i64, dl: i64, acc: HashMap<String, String>) -> Option<HashMap<String, String>> {
        if (n <= 0) {
            acc
        } else {
            let __xar_msg = recv_timeout(ets_batch_wait(dl)); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ets::EtsShardReply::EtsReplyMany(r2, entries) => {
                            if (r2 == ref_) {
                                ets_await_reads(al_wrap((n - 1)), ref_, dl, ets_merge_pairs(acc, entries))
                            } else {
                                ets_await_reads(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_reads(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyVal(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_reads(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyBool(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_reads(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyInt(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_reads(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyKeys(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_reads(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_reads(n, ref_, dl, acc)
                            }
                        }
                    }
                }
            }
        }
    }

    /// Await n EtsReplyOk batch acknowledgements, discarding stale EtsReply* messages inline.
    // local
    // !caps: (!io !actors)
    fn ets_await_writes(n: i64, ref_: i64, dl: i64) -> bool {
        if (n <= 0) {
            true
        } else {
            let __xar_msg = recv_timeout(ets_batch_wait(dl)); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                            if (r2 == ref_) {
                                ets_await_writes(al_wrap((n - 1)), ref_, dl)
                            } else {
                                ets_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyVal(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyBool(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyInt(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyKeys(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyMany(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                ets_await_writes(n, ref_, dl)
                            }
                        }
                    }
                }
            }
        }
    }

    /// Read one snapshot per occupied shard in parallel, omitting missing keys; nil on malformed/dead/timeout.
    // !caps: (!io !actors)
    pub fn ets_get_many(tbl: EtsTable, keys: Vec<String>) -> Option<HashMap<String, String>> {
        if keys.is_none() {
            HashMap::new()
        } else if (!al_truthy(&(ets_valid_keys_p(keys)))) {
            None
        } else {
            let n = etstable_n_shards(tbl);
            let svec = etstable_shard_vec(tbl);
            let me: Pid<EtsShardReply> = self_();
            let ref__2 = ets_fresh_ref();
            let dl = ets_deadline();
            if (n == 1) {
                let sh = svec[0];
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    None
                } else {
                    send(sh, acr_ets::EtsShardCmd::EtsCmdGetMany(keys, me, ref__2, dl));
                    ets_await_reads(1, ref__2, dl, Map::new())
                }
            } else {
                let groups = ets_group_keys(keys, n, etstable_seed(tbl), vec![None; (n) as usize]);
                let sent = ets_send_reads(svec, groups, 0, n, me, ref__2, dl, 0);
                if (sent < 0) {
                    None
                } else {
                    ets_await_reads(sent, ref__2, dl, Map::new())
                }
            }
        }
    }

    /// Write independently across shards in parallel; last duplicate wins. Failure may leave partial writes.
    // !caps: (!io !actors)
    pub fn ets_put_many(tbl: EtsTable, entries: Vec<(String, String)>) -> bool {
        if entries.is_none() {
            true
        } else if (!al_truthy(&(ets_valid_entries_p(entries)))) {
            None
        } else {
            let n = etstable_n_shards(tbl);
            let svec = etstable_shard_vec(tbl);
            let me: Pid<EtsShardReply> = self_();
            let ref__2 = ets_fresh_ref();
            let dl = ets_deadline();
            if (n == 1) {
                let sh = svec[0];
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    None
                } else {
                    send(sh, acr_ets::EtsShardCmd::EtsCmdPutMany(entries, me, ref__2, dl));
                    ets_await_writes(1, ref__2, dl)
                }
            } else {
                let groups = ets_group_entries(entries, n, etstable_seed(tbl), vec![None; (n) as usize]);
                let sent = ets_send_writes(svec, groups, 0, n, me, ref__2, dl, 0);
                if (sent < 0) {
                    None
                } else {
                    ets_await_writes(sent, ref__2, dl)
                }
            }
        }
    }

    /// Fan out an integer query (kind 0 = size, 1 = expire-now) across all live string shards in parallel.
    // local
    // !caps: !actors
    fn ets_fanout_int(svec: Vec<Pid<EtsShardCmd>>, i: i64, n: i64, kind: i64, me: Pid<EtsShardReply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (i >= n) {
            sent
        } else {
            let sh = al_vec_ref(svec, i);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                ets_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref_, dl, sent)
            } else {
                send(
                    sh,
                    if (kind == 0) {
                        acr_ets::EtsShardCmd::EtsCmdSize(me, ref_, dl)
                    } else {
                        acr_ets::EtsShardCmd::EtsCmdExpireNow(me, ref_, dl)
                    }
                );
                ets_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref_, dl, al_wrap((sent + 1)))
            }
        }
    }

    /// Collect and sum n EtsReplyInt responses, discarding stale EtsReply* messages inline.
    // local
    // !caps: (!io !actors)
    fn ets_await_sum(n: i64, ref_: i64, dl: i64, acc: i64) -> i64 {
        if (n <= 0) {
            acc
        } else {
            let __xar_msg = recv_timeout(ets_batch_wait(dl)); // recv-match
            match __xar_msg {
                None => {
                    acc
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ets::EtsShardReply::EtsReplyInt(r2, val) => {
                            if (r2 == ref_) {
                                ets_await_sum(al_wrap((n - 1)), ref_, dl, al_wrap((acc + val)))
                            } else {
                                ets_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyVal(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyBool(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyKeys(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyMany(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_sum(n, ref_, dl, acc)
                            }
                        }
                    }
                }
            }
        }
    }

    /// Return the total number of live entries across all string shards via 1-RTT parallel fan-out.
    // !caps: (!io !actors)
    pub fn ets_size(tbl: EtsTable) -> i64 {
        let me: Pid<EtsShardReply> = self_();
        let ref__2 = ets_fresh_ref();
        let dl = ets_deadline();
        let sent = ets_fanout_int(etstable_shard_vec(tbl), 0, etstable_n_shards(tbl), 0, me, ref__2, dl, 0);
        if (sent <= 0) {
            0
        } else {
            ets_await_sum(sent, ref__2, dl, 0)
        }
    }

    /// Advance every live string shard's timing wheel to now and return total expired entries evicted.
    // !caps: (!io !actors)
    pub fn ets_expire_now(tbl: EtsTable) -> i64 {
        let me: Pid<EtsShardReply> = self_();
        let ref__2 = ets_fresh_ref();
        let dl = ets_deadline();
        let sent = ets_fanout_int(etstable_shard_vec(tbl), 0, etstable_n_shards(tbl), 1, me, ref__2, dl, 0);
        if (sent <= 0) {
            0
        } else {
            ets_await_sum(sent, ref__2, dl, 0)
        }
    }

    /// Fan out EtsCmdKeys across all live string shards in parallel.
    // local
    // !caps: !actors
    fn ets_fanout_keys(svec: Vec<Pid<EtsShardCmd>>, i: i64, n: i64, me: Pid<EtsShardReply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (i >= n) {
            sent
        } else {
            let sh = al_vec_ref(svec, i);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                ets_fanout_keys(svec, al_wrap((i + 1)), n, me, ref_, dl, sent)
            } else {
                send(sh, acr_ets::EtsShardCmd::EtsCmdKeys(me, ref_, dl));
                ets_fanout_keys(svec, al_wrap((i + 1)), n, me, ref_, dl, al_wrap((sent + 1)))
            }
        }
    }

    /// Prepend every element of ks onto acc in O(len ks) without intermediate list copies.
    // local
    fn ets_prepend_keys(ks: Vec<String>, acc: Vec<String>) -> Vec<String> {
        if ks.is_none() {
            acc
        } else {
            ets_prepend_keys(tail(ks), cons(head(ks), acc))
        }
    }

    /// Collect n EtsReplyKeys responses in parallel, discarding stale EtsReply* messages inline.
    // local
    // !caps: (!io !actors)
    fn ets_await_keys(n: i64, ref_: i64, dl: i64, acc: Vec<String>) -> Vec<String> {
        if (n <= 0) {
            acc
        } else {
            let __xar_msg = recv_timeout(ets_batch_wait(dl)); // recv-match
            match __xar_msg {
                None => {
                    acc
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ets::EtsShardReply::EtsReplyKeys(r2, ks) => {
                            if (r2 == ref_) {
                                ets_await_keys(al_wrap((n - 1)), ref_, dl, ets_prepend_keys(ks, acc))
                            } else {
                                ets_await_keys(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyOk(r2) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_keys(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyVal(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_keys(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyBool(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_keys(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyInt(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_keys(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyMany(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_keys(n, ref_, dl, acc)
                            }
                        }
                        acr_ets::EtsShardReply::EtsReplyErr(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                ets_await_keys(n, ref_, dl, acc)
                            }
                        }
                    }
                }
            }
        }
    }

    /// Collect all live string keys across all shards via 1-RTT parallel fan-out.
    // !caps: (!io !actors)
    pub fn ets_keys(tbl: EtsTable) -> Vec<String> {
        let me: Pid<EtsShardReply> = self_();
        let ref__2 = ets_fresh_ref();
        let dl = ets_deadline();
        let sent = ets_fanout_keys(etstable_shard_vec(tbl), 0, etstable_n_shards(tbl), me, ref__2, dl, 0);
        if (sent <= 0) {
            None
        } else {
            ets_await_keys(sent, ref__2, dl, None)
        }
    }

    /// Send stop signal to each string shard actor.
    // local
    // !caps: !actors
    fn ets_stop_vec(svec: Vec<Pid<EtsShardCmd>>, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            send(al_vec_ref(svec, i), acr_ets::EtsShardCmd::EtsCmdStop);
            ets_stop_vec(svec, al_wrap((i + 1)), n)
        }
    }

    /// Delete the entire string ETS table by stopping every shard actor asynchronously.
    // !caps: !actors
    pub fn ets_delete_table(tbl: EtsTable) -> bool {
        ets_stop_vec(etstable_shard_vec(tbl), 0, etstable_n_shards(tbl))
    }

    /// Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
    // !caps: (!io !actors)
    pub fn ets_i64_new_cap(n_shards: i64, init_shard_cap: i64) -> EtsI64Table {
        i64m::ets_i64_new_cap(n_shards, init_shard_cap)
    }

    /// Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
    // !caps: (!io !actors)
    pub fn ets_i64_new(n_shards: i64) -> EtsI64Table {
        i64m::ets_i64_new(n_shards)
    }

    /// Insert or update a persistent i64 key-value pair (cancels any prior TTL).
    // !caps: (!io !actors)
    pub fn ets_i64_put(tbl: EtsI64Table, key: i64, val: i64) -> bool {
        i64m::ets_i64_put(tbl, key, val)
    }

    /// Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
    // !caps: (!io !actors)
    pub fn ets_i64_put_ttl(tbl: EtsI64Table, key: i64, val: i64, ttl_ms: i64) -> bool {
        i64m::ets_i64_put_ttl(tbl, key, val, ttl_ms)
    }

    /// Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
    // !caps: (!io !actors)
    pub fn ets_i64_get(tbl: EtsI64Table, key: i64) -> Option<i64> {
        i64m::ets_i64_get(tbl, key)
    }

    /// Check whether a live i64 key exists in the packed table.
    // !caps: (!io !actors)
    pub fn ets_i64_has(tbl: EtsI64Table, key: i64) -> bool {
        i64m::ets_i64_has(tbl, key)
    }

    /// Delete an i64 key via backward-shift deletion with hysteresis auto-shrink.
    // !caps: (!io !actors)
    pub fn ets_i64_del(tbl: EtsI64Table, key: i64) -> bool {
        i64m::ets_i64_del(tbl, key)
    }

    /// Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
    // !caps: (!io !actors)
    pub fn ets_i64_ttl(tbl: EtsI64Table, key: i64) -> i64 {
        i64m::ets_i64_ttl(tbl, key)
    }

    /// Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
    // !caps: (!io !actors)
    pub fn ets_i64_incr(tbl: EtsI64Table, key: i64, delta: i64) -> Option<i64> {
        i64m::ets_i64_incr(tbl, key, delta)
    }

    /// Write packed i64-vec (keys, vals) across shards in parallel via O(N) chunked scatter.
    // !caps: (!io !actors)
    pub fn ets_i64_put_many(tbl: EtsI64Table, keys: Vec<i64>, vals: Vec<i64>) -> bool {
        i64m::ets_i64_put_many(tbl, keys, vals)
    }

    /// Read packed i64-vec keys across shards in parallel via O(N) chunked scatter.
    // !caps: (!io !actors)
    pub fn ets_i64_get_many(tbl: EtsI64Table, keys: Vec<i64>) -> Option<(Vec<i64>, Vec<i64>)> {
        i64m::ets_i64_get_many(tbl, keys)
    }

    /// Return the total number of live entries across all packed i64 shards via 1-RTT fan-out.
    // !caps: (!io !actors)
    pub fn ets_i64_size(tbl: EtsI64Table) -> i64 {
        i64m::ets_i64_size(tbl)
    }

    /// Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
    // !caps: (!io !actors)
    pub fn ets_i64_expire_now(tbl: EtsI64Table) -> i64 {
        i64m::ets_i64_expire_now(tbl)
    }

    /// Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
    // !caps: !actors
    pub fn ets_i64_delete_table(tbl: EtsI64Table) -> bool {
        i64m::ets_i64_delete_table(tbl)
    }

    /// Self-check: stale EtsReply* / EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
    // !caps: (!io !actors)
    pub fn ets_self_check_stale() -> bool {
        let me_s: Pid<EtsShardReply> = self_();
        let me_t: Pid<Symbol> = self_();
        let st = ets_new(2);
        ets_put(st, "k", "real");
        send(me_t, sym("keep-str"));
        send(me_s, acr_ets::EtsShardReply::EtsReplyVal(1, "stale-1"));
        send(me_s, acr_ets::EtsShardReply::EtsReplyOk(2));
        let g1 = (ets_get(st, "k") == "real");
        let kept = {
            let __xar_msg = recv_timeout(500); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (__xar_m == sym("keep-str")) {
                        true
                    } else {
                        None
                    }
                }
            }
        };
        ets_delete_table(st);
        if al_truthy(&(g1)) {
            (if al_truthy(&(kept)) { i64m::i64_self_check_stale() } else { None })
        } else {
            None
        }
    }

}

