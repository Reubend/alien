// [Alien pure view (rust) | 65 fns, 3 structs | 47 effectful]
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

fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!("Index out of bounds"); } v[lo as usize..hi as usize].to_vec() }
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

pub mod acr_ets_i64 {
    // export: etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, i64-self-check-stale

    use acr_ref as ref_;

    use acr_ets_core as core;

    use acr_ets_wheel as wh;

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
    fn i64_fresh_ref() -> i64 {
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
    fn i64_seed_map(i: i64, m: HashMap<i64, i64>) -> HashMap<i64, i64> {
        if (i >= 32) {
            m
        } else {
            i64_seed_map(al_wrap((i + 1)), map_put(m, i, i))
        }
    }

    /// Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
    // local
    // !caps: (!io !actors)
    fn i64_fresh_seed() -> i64 {
        let perm = al_map_fold((|acc: i64, k: i64, _v: i64| -> i64 {
            (al_wrap((al_wrap((acc * 1105712113983612345)) + al_wrap((k + 31)))) & 1152921504606846975)
        }), 17, i64_seed_map(0, Map::new()));
        let d = sha256(concat(bytes_u64(perm), bytes_u64(sys_time_ns()), bytes_u64(i64_fresh_ref())));
        let s = ((bytes_u56_at(d, 0) | al_wrap(((al_at(d, 7) & 15) << 56))) & 1152921504606846975);
        if (s == 0) {
            712545724962285505
        } else {
            s
        }
    }

    /// Reply messages sent from a packed i64 ETS shard actor back to the calling actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum EtsI64Reply {
        EtsI64ReplyOk(i64),
        EtsI64ReplyVal(i64, Option<i64>),
        EtsI64ReplyBool(i64, bool),
        EtsI64ReplyInt(i64, i64),
        EtsI64ReplyMany(i64, Vec<i64>, Vec<i64>),
        EtsI64ReplyErr(i64, Symbol),
    }

    /// Command messages accepted by each packed i64 ETS shard actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum EtsI64Cmd {
        EtsI64CmdPut(i64, i64, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdPutTtl(i64, i64, i64, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdGet(i64, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdHas(i64, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdDel(i64, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdTtl(i64, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdIncr(i64, i64, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdSize(Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdExpireNow(Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdPutMany(Vec<i64>, Vec<i64>, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdGetMany(Vec<i64>, Pid<EtsI64Reply>, i64, i64),
        EtsI64CmdStop,
    }

    /// Sharded packed i64->i64 ETS table handle with O(1) flat shard vector and per-table HashDoS seed.
    pub struct EtsI64Table {
        pub shards: Vec<Pid<EtsI64Cmd>>,
        pub n_shards: i64,
        pub seed: i64,
    }

    pub fn make_etsi64table(shards: Vec<Pid<EtsI64Cmd>>, n_shards: i64, seed: i64) -> EtsI64Table {
        EtsI64Table { shards, n_shards, seed }
    }

    /// Milliseconds a request may wait in a shard queue before it is dropped unapplied.
    // local
    fn i64_timeout_ms() -> i64 {
        10000
    }

    /// Absolute deadline for a new request in nanoseconds.
    // local
    // !caps: !io
    fn i64_deadline() -> i64 {
        al_wrap((sys_time_ns() + al_wrap((i64_timeout_ms() * 1000000))))
    }

    /// Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
    // local
    fn i64_wait_ms() -> i64 {
        al_wrap((i64_timeout_ms() + 2000))
    }

    /// Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
    // local
    // !caps: !io
    fn i64_batch_wait(deadline: i64) -> i64 {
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
    fn i64_expired_p(deadline: i64) -> bool {
        ((deadline > 0) && (sys_time_ns() > deadline))
    }

    /// Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
    // local
    // !caps: !io
    fn i64_expired_with_p(deadline: i64, now_ns: i64) -> bool {
        if (deadline <= 0) {
            None
        } else {
            let t_ns = (if (now_ns > 0) { now_ns } else { sys_time_ns() });
            (t_ns > deadline)
        }
    }

    /// Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
    // local
    fn i64_calc_exp(now_ms: i64, ttl_ms: i64) -> i64 {
        let mx = core::ets_fx_max();
        if (ttl_ms > al_wrap((mx - now_ms))) {
            mx
        } else {
            al_wrap((now_ms + ttl_ms))
        }
    }

    /// Count how many keys in ks are currently present in tab.
    // local
    fn i64_count_hits(tab: &[i64], ks: Vec<i64>, i: i64, n: i64, acc: i64) -> i64 {
        if (i >= n) {
            acc
        } else {
            i64_count_hits(tab, ks, al_wrap((i + 1)), n, (if al_truthy(&(core::i64t_has(tab, al_vec_ref(ks, i)))) { al_wrap((acc + 1)) } else { acc }))
        }
    }

    /// Fill found-keys vector from present keys in ks.
    // local
    // !unique: dst: !i64-vec
    fn i64_fill_fkeys(tab: &[i64], ks: Vec<i64>, i: i64, n: i64, dst: Vec<i64>, j: i64) -> Vec<i64> {
        if (i >= n) {
            dst
        } else {
            let k = al_vec_ref(ks, i);
            if al_truthy(&(core::i64t_has(tab, k))) {
                i64_fill_fkeys(tab, ks, al_wrap((i + 1)), n, i64_vec_set(dst, j, k), al_wrap((j + 1)))
            } else {
                i64_fill_fkeys(tab, ks, al_wrap((i + 1)), n, dst, j)
            }
        }
    }

    /// Fill found-vals vector matching found-keys.
    // local
    // !unique: dst: !i64-vec
    fn i64_fill_fvals(tab: &[i64], fks: Vec<i64>, i: i64, n: i64, dst: Vec<i64>) -> Vec<i64> {
        if (i >= n) {
            dst
        } else {
            let v = core::i64t_get(tab, al_vec_ref(fks, i));
            i64_fill_fvals(tab, fks, al_wrap((i + 1)), n, i64_vec_set(dst, i, (if v.is_none() { 0 } else { v })))
        }
    }

    /// True iff inserting key into tab can succeed without exceeding the 8,388,608-slot shard cap.
    // local
    fn i64_can_insert_p(tab: &[i64], key: i64) -> bool {
        if (key == 0) {
            true
        } else {
            if (!al_truthy(&(core::i64t_needs_grow_p(tab)))) {
                true
            } else {
                (if (core::i64t_find_slot(tab, key) >= 0) { true } else { core::i64t_can_grow_p(tab) })
            }
        }
    }

    /// Apply packed i64-vec batch in fast non-TTL mode with capacity check per entry.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec
    fn i64_fast_put_many(tab: Vec<i64>, ks: Vec<i64>, vs: Vec<i64>, i: i64, n: i64, from: Pid<EtsI64Reply>, ref_: i64) -> Symbol {
        if (i >= n) {
            send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(ref_));
            i64_shard_loop_fast(tab)
        } else {
            let k = al_vec_ref(ks, i);
            if (!(al_truthy(&(i64_can_insert_p(&tab, k))))) {
                send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref_, sym("capacity")));
                i64_shard_loop_fast(tab)
            } else {
                i64_fast_put_many(core::i64t_put(tab, k, al_vec_ref(vs, i)), ks, vs, al_wrap((i + 1)), n, from, ref_)
            }
        }
    }

    /// Zero-TTL-overhead packed i64 shard TCO loop (1 register); promotes on first EtsI64CmdPutTtl.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec
    fn i64_shard_loop_fast(tab: Vec<i64>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_ets_i64::EtsI64Cmd::EtsI64CmdGet(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(ref__2, core::i64t_get(tab, key)));
                }
                i64_shard_loop_fast(tab)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdPut(key, val, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    i64_shard_loop_fast(tab)
                } else if (!(al_truthy(&(i64_can_insert_p(&tab, key))))) {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref__2, sym("capacity")));
                    i64_shard_loop_fast(tab)
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(ref__2));
                    i64_shard_loop_fast(core::i64t_put(tab, key, val))
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdHas(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(ref__2, core::i64t_has(tab, key)));
                }
                i64_shard_loop_fast(tab)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdDel(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    i64_shard_loop_fast(tab)
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(ref__2));
                    i64_shard_loop_fast(core::i64t_del(tab, key))
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdIncr(key, delta, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    i64_shard_loop_fast(tab)
                } else {
                    let cur_opt = core::i64t_get(tab, key);
                    let nxt = core::ets_i64_checked_add((if cur_opt.is_none() { 0 } else { cur_opt }), delta);
                    if nxt.is_none() {
                        send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref__2, sym("overflow")));
                        i64_shard_loop_fast(tab)
                    } else if (cur_opt.is_none() && (!(al_truthy(&(i64_can_insert_p(&tab, key)))))) {
                        send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref__2, sym("capacity")));
                        i64_shard_loop_fast(tab)
                    } else {
                        send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref__2, nxt));
                        i64_shard_loop_fast(core::i64t_put(tab, key, nxt))
                    }
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdPutMany(ks, vs, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    i64_shard_loop_fast(tab)
                } else {
                    i64_fast_put_many(tab, ks, vs, 0, ks.len(), from, ref__2)
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdGetMany(ks, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    None;
                } else {
                    let kn = ks.len();
                    let hits = i64_count_hits(&tab, ks, 0, kn, 0);
                    let fks = i64_fill_fkeys(&tab, ks, 0, kn, vec![0; (hits) as usize], 0);
                    let fvs = i64_fill_fvals(&tab, fks, 0, hits, vec![0; (hits) as usize]);
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(ref__2, fks, fvs));
                }
                i64_shard_loop_fast(tab)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdSize(from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref__2, core::i64t_size(tab)));
                }
                i64_shard_loop_fast(tab)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdTtl(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    None;
                } else {
                    send(
                        from,
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(
                            ref__2,
                            (if al_truthy(&(core::i64t_has(tab, key))) { -1 } else { -2 })
                        )
                    );
                }
                i64_shard_loop_fast(tab)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdExpireNow(from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref__2, 0));
                }
                i64_shard_loop_fast(tab)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdPutTtl(key, val, ttl_ms, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_p(dl))) {
                    i64_shard_loop_fast(tab)
                } else if (ttl_ms <= 0) {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(ref__2));
                    i64_shard_loop_fast(core::i64t_del(tab, key))
                } else {
                    let nms = al_wrap(al_div(sys_time_ns(), 1000000));
                    let tcap = core::i64t_cap(tab);
                    i64_ttl_put(tab, vec![-1; (tcap) as usize], wh::wheel_new(nms, 16), key, val, true, i64_calc_exp(nms, ttl_ms), from, ref__2)
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdStop => {
                sym("stopped")
            }
            _ => {
                i64_shard_loop_fast(tab)
            }
        }
    }

    /// Shrink i64 TTL-mode shard if load fell to <= 12.5%, remapping tnodes and wheel back-pointers.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_maybe_shrink(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>) -> Symbol {
        if al_truthy(&(core::i64t_should_shrink_p(tab))) {
            let ocap = core::i64t_cap(tab);
            let ncap = core::i64t_shrink_target(tab);
            let ntab: Vec<i64> = core::i64t_resize_copy(tab, ncap); // !unique
            let ntn: Vec<i32> = core::i64t_remap_tnodes(tab, ntab, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
            let nw: Vec<i64> = core::i64t_remap_wheel(tab, ntab, tn, w, 0, ocap); // !unique
            i64_shard_loop_ttl(ntab, ntn, nw)
        } else {
            i64_shard_loop_ttl(tab, tn, w)
        }
    }

    /// Drain all due entries from wheel W-EXP-HEAD in an i64 TTL shard, shrink if needed, then dispatch cmd.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_drain(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>, cmd: EtsI64Cmd, now_ns: i64, now_ms: i64, evicted: i64) -> Symbol {
        if (wh::wheel_exp_head(w) < 0) {
            if al_truthy(&(core::i64t_should_shrink_p(tab))) {
                let ocap = core::i64t_cap(tab);
                let ncap = core::i64t_shrink_target(tab);
                let ntab: Vec<i64> = core::i64t_resize_copy(tab, ncap); // !unique
                let ntn: Vec<i32> = core::i64t_remap_tnodes(tab, ntab, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
                let nw: Vec<i64> = core::i64t_remap_wheel(tab, ntab, tn, w, 0, ocap); // !unique
                i64_ttl_dispatch(ntab, ntn, nw, cmd, now_ns, now_ms, evicted)
            } else {
                i64_ttl_dispatch(tab, tn, w, cmd, now_ns, now_ms, evicted)
            }
        } else {
            let w1: Vec<i64> = wh::wheel_pop_expired(w); // !unique
            let hole = wh::wheel_ret0(w1);
            if (hole == -2) {
                i64_ttl_drain(core::i64t_del_zero(tab), tn, w1, cmd, now_ns, now_ms, al_wrap((evicted + 1)))
            } else if ((hole < 0) || (hole >= core::i64t_cap(tab))) {
                i64_ttl_drain(tab, tn, w1, cmd, now_ns, now_ms, evicted)
            } else {
                let tn0: Vec<i32> = i32_vec_set(tn, hole, -1); // !unique
                let w2: Vec<i64> = core::i64t_shift_wheel(tab, tn0, w1, hole); // !unique
                let tn1: Vec<i32> = core::i64t_shift_tnodes(tab, tn0, hole); // !unique
                let tab1: Vec<i64> = core::i64t_del_slot(tab, hole); // !unique
                i64_ttl_drain(tab1, tn1, w2, cmd, now_ns, now_ms, al_wrap((evicted + 1)))
            }
        }
    }

    /// Complete an i64 TTL-mode put after any needed growth, reply Ok, and loop.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_put_finish(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>, key: i64, val: i64, with_ttl: bool, exp_ms: i64, from: Pid<EtsI64Reply>, ref_: i64) -> Symbol {
        let tab1: Vec<i64> = core::i64t_put_no_grow(tab, key, val); // !unique
        let slot = core::i64t_ret0(tab1);
        send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(ref_));
        if (slot == -2) {
            let old_nid = core::i64t_nid0(tab1);
            if al_truthy(&(with_ttl)) {
                let w1: Vec<i64> = wh::wheel_schedule(w, old_nid, -2, exp_ms); // !unique
                let tab2: Vec<i64> = core::i64t_set_nid0(tab1, wh::wheel_ret0(w1)); // !unique
                i64_shard_loop_ttl(tab2, tn, w1)
            } else if (old_nid >= 0) {
                let w1: Vec<i64> = wh::wheel_cancel(w, old_nid); // !unique
                let tab2: Vec<i64> = core::i64t_set_nid0(tab1, -1); // !unique
                i64_shard_loop_ttl(tab2, tn, w1)
            } else {
                i64_shard_loop_ttl(tab1, tn, w)
            }
        } else if al_truthy(&(with_ttl)) {
            let old_nid = al_vec_ref(tn, slot);
            let w1: Vec<i64> = wh::wheel_schedule(w, old_nid, slot, exp_ms); // !unique
            let tn1: Vec<i32> = i32_vec_set(tn, slot, wh::wheel_ret0(w1)); // !unique
            i64_shard_loop_ttl(tab1, tn1, w1)
        } else if (al_vec_ref(tn, slot) >= 0) {
            let old_nid = al_vec_ref(tn, slot);
            let w1: Vec<i64> = wh::wheel_cancel(w, old_nid); // !unique
            let tn1: Vec<i32> = i32_vec_set(tn, slot, -1); // !unique
            i64_shard_loop_ttl(tab1, tn1, w1)
        } else {
            i64_shard_loop_ttl(tab1, tn, w)
        }
    }

    /// Put or put-ttl in i64 TTL mode with atomic capacity pre-check, 2x growth, and wheel/tnodes remap.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_put(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>, key: i64, val: i64, with_ttl: bool, exp_ms: i64, from: Pid<EtsI64Reply>, ref_: i64) -> Symbol {
        let hit = core::i64t_find_slot(tab, key);
        let has_nid = (if (hit == -2) { (core::i64t_nid0(tab) >= 0) } else { (if (hit >= 0) { (al_vec_ref(tn, hit) >= 0) } else { None }) });
        let needs_grow = if (!(key == 0)) {
            (if al_truthy(&(core::i64t_needs_grow_p(tab))) { (hit == -1) } else { None })
        } else {
            None
        };
        if ((al_truthy(&(with_ttl)) &&
                (!al_truthy(&(has_nid))) &&
                (!al_truthy(&(wh::wheel_can_alloc_p(w))))) ||
            (al_truthy(&(needs_grow)) && (!al_truthy(&(core::i64t_can_grow_p(tab)))))) {
            send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref_, sym("capacity")));
            i64_shard_loop_ttl(tab, tn, w)
        } else if al_truthy(&(needs_grow)) {
            let ocap = core::i64t_cap(tab);
            let ntab: Vec<i64> = core::i64t_grow_copy(tab); // !unique
            let ncap = core::i64t_cap(ntab);
            let ntn: Vec<i32> = core::i64t_remap_tnodes(tab, ntab, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
            let nw: Vec<i64> = core::i64t_remap_wheel(tab, ntab, tn, w, 0, ocap); // !unique
            i64_ttl_put_finish(ntab, ntn, nw, key, val, with_ttl, exp_ms, from, ref_)
        } else {
            i64_ttl_put_finish(tab, tn, w, key, val, with_ttl, exp_ms, from, ref_)
        }
    }

    /// Delete i64 key in TTL mode via backward-shift, cancelling any active TTL and shrinking if sparse.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_del(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>, key: i64, from: Pid<EtsI64Reply>, ref_: i64) -> Symbol {
        let slot = core::i64t_find_slot(tab, key);
        send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(ref_));
        if (slot == -1) {
            i64_shard_loop_ttl(tab, tn, w)
        } else if (slot == -2) {
            let old_nid = core::i64t_nid0(tab);
            if (old_nid >= 0) {
                i64_ttl_maybe_shrink(core::i64t_del_zero(tab), tn, wh::wheel_cancel(w, old_nid))
            } else {
                i64_ttl_maybe_shrink(core::i64t_del_zero(tab), tn, w)
            }
        } else {
            let old_nid = al_vec_ref(tn, slot);
            let w1: Vec<i64> = (if (old_nid >= 0) { wh::wheel_cancel(w, old_nid) } else { w }); // !unique
            let tn0: Vec<i32> = i32_vec_set(tn, slot, -1); // !unique
            let w2: Vec<i64> = core::i64t_shift_wheel(tab, tn0, w1, slot); // !unique
            let tn1: Vec<i32> = core::i64t_shift_tnodes(tab, tn0, slot); // !unique
            let tab1: Vec<i64> = core::i64t_del_slot(tab, slot); // !unique
            i64_ttl_maybe_shrink(tab1, tn1, w2)
        }
    }

    /// Atomically increment i64 counter in TTL mode with capacity pre-check, preserving any existing TTL.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_incr(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>, key: i64, delta: i64, from: Pid<EtsI64Reply>, ref_: i64) -> Symbol {
        let cur_opt = core::i64t_get(tab, key);
        let nxt = core::ets_i64_checked_add((if cur_opt.is_none() { 0 } else { cur_opt }), delta);
        let needs_grow = if cur_opt.is_none() {
            (if (!(key == 0)) { core::i64t_needs_grow_p(tab) } else { None })
        } else {
            None
        };
        if nxt.is_none() {
            send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref_, sym("overflow")));
            i64_shard_loop_ttl(tab, tn, w)
        } else if (al_truthy(&(needs_grow)) && (!al_truthy(&(core::i64t_can_grow_p(tab))))) {
            send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref_, sym("capacity")));
            i64_shard_loop_ttl(tab, tn, w)
        } else if al_truthy(&(needs_grow)) {
            send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref_, nxt));
            let ocap = core::i64t_cap(tab);
            let ntab: Vec<i64> = core::i64t_grow_copy(tab); // !unique
            let ncap = core::i64t_cap(ntab);
            let ntn: Vec<i32> = core::i64t_remap_tnodes(tab, ntab, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
            let nw: Vec<i64> = core::i64t_remap_wheel(tab, ntab, tn, w, 0, ocap); // !unique
            i64_shard_loop_ttl(core::i64t_put_no_grow(ntab, key, nxt), ntn, nw)
        } else {
            send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref_, nxt));
            i64_shard_loop_ttl(core::i64t_put_no_grow(tab, key, nxt), tn, w)
        }
    }

    /// Apply packed i64-vec batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_put_many(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>, ks: Vec<i64>, vs: Vec<i64>, i: i64, n: i64, from: Pid<EtsI64Reply>, ref_: i64) -> Symbol {
        if (i >= n) {
            send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(ref_));
            i64_shard_loop_ttl(tab, tn, w)
        } else {
            let k = al_vec_ref(ks, i);
            let v = al_vec_ref(vs, i);
            if ((!(k == 0)) &&
                al_truthy(&(core::i64t_needs_grow_p(tab))) &&
                (core::i64t_find_slot(tab, k) < 0)) {
                if (!al_truthy(&(core::i64t_can_grow_p(tab)))) {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(ref_, sym("capacity")));
                    i64_shard_loop_ttl(tab, tn, w)
                } else {
                    let ocap = core::i64t_cap(tab);
                    let ntab: Vec<i64> = core::i64t_grow_copy(tab); // !unique
                    let ncap = core::i64t_cap(ntab);
                    let ntn: Vec<i32> = core::i64t_remap_tnodes(tab, ntab, tn, vec![-1; (ncap) as usize], 0, ocap); // !unique
                    let nw: Vec<i64> = core::i64t_remap_wheel(tab, ntab, tn, w, 0, ocap); // !unique
                    i64_ttl_put_many(ntab, ntn, nw, ks, vs, i, n, from, ref_)
                }
            } else {
                let tab1: Vec<i64> = core::i64t_put_no_grow(tab, k, v); // !unique
                let slot = core::i64t_ret0(tab1);
                if ((slot == -2) && (core::i64t_nid0(tab1) >= 0)) {
                    let nid = core::i64t_nid0(tab1);
                    let w1: Vec<i64> = wh::wheel_cancel(w, nid); // !unique
                    let tab2: Vec<i64> = core::i64t_set_nid0(tab1, -1); // !unique
                    i64_ttl_put_many(tab2, tn, w1, ks, vs, al_wrap((i + 1)), n, from, ref_)
                } else if ((slot >= 0) && (al_vec_ref(tn, slot) >= 0)) {
                    let nid = al_vec_ref(tn, slot);
                    let w1: Vec<i64> = wh::wheel_cancel(w, nid); // !unique
                    let tn1: Vec<i32> = i32_vec_set(tn, slot, -1); // !unique
                    i64_ttl_put_many(tab1, tn1, w1, ks, vs, al_wrap((i + 1)), n, from, ref_)
                } else {
                    i64_ttl_put_many(tab1, tn, w, ks, vs, al_wrap((i + 1)), n, from, ref_)
                }
            }
        }
    }

    /// Compute remaining TTL in ms for an i64 key in TTL mode (>0 expiring, -1 persistent, -2 absent).
    // local
    fn i64_ttl_of(tab: &[i64], tn: &[i32], w: &[i64], key: i64, now_ms: i64) -> i64 {
        let slot = core::i64t_find_slot(tab, key);
        if (slot == -1) {
            -2
        } else {
            let nid = (if (slot == -2) { core::i64t_nid0(tab) } else { al_vec_ref(tn, slot) });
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

    /// Dispatch one validated packed i64 shard command in TTL mode after due expirations have drained.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_ttl_dispatch(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>, cmd: EtsI64Cmd, now_ns: i64, now_ms: i64, evicted: i64) -> Symbol {
        match cmd {
            acr_ets_i64::EtsI64Cmd::EtsI64CmdPut(key, val, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    i64_shard_loop_ttl(tab, tn, w)
                } else {
                    i64_ttl_put(tab, tn, w, key, val, None, 0, from, ref__2)
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdPutTtl(key, val, ttl_ms, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    i64_shard_loop_ttl(tab, tn, w)
                } else if (ttl_ms <= 0) {
                    i64_ttl_del(tab, tn, w, key, from, ref__2)
                } else {
                    let nms = (if (now_ns > 0) { now_ms } else { al_wrap(al_div(sys_time_ns(), 1000000)) });
                    let w1: Vec<i64> = wh::wheel_advance(w, nms); // !unique
                    let wcur = wh::wheel_cur(w1);
                    let eff_ms = (if (nms < wcur) { wcur } else { nms });
                    i64_ttl_put(tab, tn, w1, key, val, true, i64_calc_exp(eff_ms, ttl_ms), from, ref__2)
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdGet(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(ref__2, core::i64t_get(tab, key)));
                }
                i64_shard_loop_ttl(tab, tn, w)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdHas(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(ref__2, core::i64t_has(tab, key)));
                }
                i64_shard_loop_ttl(tab, tn, w)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdDel(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    i64_shard_loop_ttl(tab, tn, w)
                } else {
                    i64_ttl_del(tab, tn, w, key, from, ref__2)
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdTtl(key, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    let nms = (if (now_ns > 0) { now_ms } else { al_wrap(al_div(sys_time_ns(), 1000000)) });
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref__2, i64_ttl_of(&tab, &tn, &w, key, nms)));
                }
                i64_shard_loop_ttl(tab, tn, w)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdIncr(key, delta, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    i64_shard_loop_ttl(tab, tn, w)
                } else {
                    i64_ttl_incr(tab, tn, w, key, delta, from, ref__2)
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdSize(from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref__2, core::i64t_size(tab)));
                }
                i64_shard_loop_ttl(tab, tn, w)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdExpireNow(from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(ref__2, evicted));
                }
                i64_shard_loop_ttl(tab, tn, w)
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdPutMany(ks, vs, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    i64_shard_loop_ttl(tab, tn, w)
                } else {
                    i64_ttl_put_many(tab, tn, w, ks, vs, 0, ks.len(), from, ref__2)
                }
            }
            acr_ets_i64::EtsI64Cmd::EtsI64CmdGetMany(ks, from, ref__2, dl) => {
                if al_truthy(&(i64_expired_with_p(dl, now_ns))) {
                    None;
                } else {
                    let kn = ks.len();
                    let hits = i64_count_hits(&tab, ks, 0, kn, 0);
                    let fks = i64_fill_fkeys(&tab, ks, 0, kn, vec![0; (hits) as usize], 0);
                    let fvs = i64_fill_fvals(&tab, fks, 0, hits, vec![0; (hits) as usize]);
                    send(from, acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(ref__2, fks, fvs));
                }
                i64_shard_loop_ttl(tab, tn, w)
            }
            _ => {
                i64_shard_loop_ttl(tab, tn, w)
            }
        }
    }

    /// TTL-mode packed i64 shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
    // local
    // !caps: (!io !actors)
    // !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
    fn i64_shard_loop_ttl(tab: Vec<i64>, tn: Vec<i32>, w: Vec<i64>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_ets_i64::EtsI64Cmd::EtsI64CmdStop => {
                sym("stopped")
            }
            cmd => {
                if (wh::wheel_live(w) > 0) {
                    let now_ns = sys_time_ns();
                    let now_ms = al_wrap(al_div(now_ns, 1000000));
                    let w1: Vec<i64> = wh::wheel_advance(w, now_ms); // !unique
                    if (wh::wheel_exp_cnt(w1) > 0) {
                        i64_ttl_drain(tab, tn, w1, cmd, now_ns, now_ms, 0)
                    } else {
                        i64_ttl_dispatch(tab, tn, w1, cmd, now_ns, now_ms, 0)
                    }
                } else {
                    i64_ttl_dispatch(tab, tn, w, cmd, 0, 0, 0)
                }
            }
        }
    }

    /// Spawn keyed packed i64 shard actors into a flat vector.
    // local
    // !caps: (!io !actors)
    // !unique: sv: (!vec (pid etsi64cmd))
    fn i64_spawn_shards(i: i64, n: i64, cap: i64, sseed: i64, sv: Vec<Pid<EtsI64Cmd>>) -> Vec<Pid<EtsI64Cmd>> {
        if (i >= n) {
            sv
        } else {
            let p: Pid<EtsI64Cmd> = spawn(
                (|| {
                    i64_shard_loop_fast(core::i64t_new_seeded(cap, sseed))
                }),
                None
            );
            i64_spawn_shards(al_wrap((i + 1)), n, cap, sseed, vec_set(sv, i, p))
        }
    }

    /// Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
    // !caps: (!io !actors)
    pub fn ets_i64_new_cap(n_shards: i64, init_shard_cap: i64) -> EtsI64Table {
        let n = (if (n_shards < 1) { 1 } else { n_shards });
        let cap = core::ets_pow2_cap(init_shard_cap, 8388608);
        let seed = i64_fresh_seed();
        let sseed = core::splitmix61_seeded(seed, 712545724962285505);
        let p0: Pid<EtsI64Cmd> = spawn(
            (|| {
                i64_shard_loop_fast(core::i64t_new_seeded(cap, sseed))
            }),
            None
        );
        let sv = i64_spawn_shards(1, n, cap, sseed, vec![p0; (n) as usize]);
        make_etsi64table(sv, n, seed)
    }

    /// Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
    // !caps: (!io !actors)
    pub fn ets_i64_new(n_shards: i64) -> EtsI64Table {
        ets_i64_new_cap(n_shards, 16)
    }

    /// Route an i64 key to its shard actor pid in O(1) via keyed SplitMix61 + Lemire fastrange.
    // local
    fn i64_shard_for(tbl: EtsI64Table, key: i64) -> Pid<EtsI64Cmd> {
        al_vec_ref(etsi64table_shards(tbl), core::ets_shard_idx_i64_seeded(key, etsi64table_n_shards(tbl), etsi64table_seed(tbl)))
    }

    /// Clamp one liveness-probe receive slice against remaining deadline ms.
    // local
    fn i64_slice_ms(rem: i64, slice: i64) -> i64 {
        if (rem <= 0) {
            0
        } else if (rem < slice) {
            rem
        } else {
            slice
        }
    }

    /// Await EtsI64ReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn i64_await_ok(sh: Pid<EtsI64Cmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> bool {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = i64_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        i64_await_ok(sh, ref_, dl, ns, i64_slice_ms(rem, ns))
                    } else {
                        i64_await_ok(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(r2) => {
                        if (r2 == ref_) {
                            true
                        } else {
                            i64_await_ok(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_ok(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_ok(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_ok(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(r2, _, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_ok(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_ok(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Await EtsI64ReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn i64_await_val(sh: Pid<EtsI64Cmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> Option<i64> {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = i64_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        i64_await_val(sh, ref_, dl, ns, i64_slice_ms(rem, ns))
                    } else {
                        i64_await_val(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(r2, val) => {
                        if (r2 == ref_) {
                            val
                        } else {
                            i64_await_val(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(r2) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_val(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_val(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_val(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(r2, _, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_val(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_val(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Await EtsI64ReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn i64_await_bool(sh: Pid<EtsI64Cmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> bool {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = i64_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        i64_await_bool(sh, ref_, dl, ns, i64_slice_ms(rem, ns))
                    } else {
                        i64_await_bool(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(r2, flag) => {
                        if (r2 == ref_) {
                            flag
                        } else {
                            i64_await_bool(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(r2) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_bool(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_bool(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_bool(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(r2, _, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_bool(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_bool(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Await EtsI64ReplyInt (or EtsI64ReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
    // local
    // !caps: (!io !actors)
    fn i64_await_int(sh: Pid<EtsI64Cmd>, ref_: i64, dl: i64, slice: i64, wait_ms: i64) -> Option<i64> {
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                if (slice <= 0) {
                    None
                } else {
                    let rem = i64_batch_wait(dl);
                    if (rem <= 0) {
                        None
                    } else if al_truthy(&(__acr_rt_pid_alive(sh))) {
                        let ns = (if (slice < 250) { al_wrap((slice * 2)) } else { 250 });
                        i64_await_int(sh, ref_, dl, ns, i64_slice_ms(rem, ns))
                    } else {
                        i64_await_int(sh, ref_, dl, 0, 0)
                    }
                }
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(r2, num) => {
                        if (r2 == ref_) {
                            num
                        } else {
                            i64_await_int(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_int(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(r2) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_int(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_int(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(r2, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_int(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                    acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(r2, _, _) => {
                        if (r2 == ref_) {
                            None
                        } else {
                            i64_await_int(sh, ref_, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice))
                        }
                    }
                }
            }
        }
    }

    /// Insert or update a persistent i64 key-value pair (cancels any prior TTL).
    // !caps: (!io !actors)
    pub fn ets_i64_put(tbl: EtsI64Table, key: i64, val: i64) -> bool {
        let sh = i64_shard_for(tbl, key);
        if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
            None
        } else {
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdPut(key, val, me, ref__2, dl));
            i64_await_ok(sh, ref__2, dl, 25, 25)
        }
    }

    /// Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
    // !caps: (!io !actors)
    pub fn ets_i64_put_ttl(tbl: EtsI64Table, key: i64, val: i64, ttl_ms: i64) -> bool {
        let sh = i64_shard_for(tbl, key);
        if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
            None
        } else {
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdPutTtl(key, val, ttl_ms, me, ref__2, dl));
            i64_await_ok(sh, ref__2, dl, 25, 25)
        }
    }

    /// Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
    // !caps: (!io !actors)
    pub fn ets_i64_get(tbl: EtsI64Table, key: i64) -> Option<i64> {
        let sh = i64_shard_for(tbl, key);
        if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
            None
        } else {
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdGet(key, me, ref__2, dl));
            i64_await_val(sh, ref__2, dl, 25, 25)
        }
    }

    /// Check whether a live i64 key exists in the packed table.
    // !caps: (!io !actors)
    pub fn ets_i64_has(tbl: EtsI64Table, key: i64) -> bool {
        let sh = i64_shard_for(tbl, key);
        if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
            None
        } else {
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdHas(key, me, ref__2, dl));
            i64_await_bool(sh, ref__2, dl, 25, 25)
        }
    }

    /// Delete an i64 key via backward-shift deletion.
    // !caps: (!io !actors)
    pub fn ets_i64_del(tbl: EtsI64Table, key: i64) -> bool {
        let sh = i64_shard_for(tbl, key);
        if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
            None
        } else {
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdDel(key, me, ref__2, dl));
            i64_await_ok(sh, ref__2, dl, 25, 25)
        }
    }

    /// Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
    // !caps: (!io !actors)
    pub fn ets_i64_ttl(tbl: EtsI64Table, key: i64) -> i64 {
        let sh = i64_shard_for(tbl, key);
        if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
            -2
        } else {
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            let _s = send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdTtl(key, me, ref__2, dl));
            let res = i64_await_int(sh, ref__2, dl, 25, 25);
            if res.is_none() {
                -2
            } else {
                res
            }
        }
    }

    /// Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
    // !caps: (!io !actors)
    pub fn ets_i64_incr(tbl: EtsI64Table, key: i64, delta: i64) -> Option<i64> {
        let sh = i64_shard_for(tbl, key);
        if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
            None
        } else {
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdIncr(key, delta, me, ref__2, dl));
            i64_await_int(sh, ref__2, dl, 25, 25)
        }
    }

    /// Compute keyed shard index for each key in O(N) into sids[i].
    // local
    // !unique: sids: !i32-vec
    fn i64_assign_sids(ks: Vec<i64>, i: i64, n: i64, ns: i64, seed: i64, sids: Vec<i32>) -> Vec<i32> {
        if (i >= n) {
            sids
        } else {
            i64_assign_sids(ks, al_wrap((i + 1)), n, ns, seed, i32_vec_set(sids, i, core::ets_shard_idx_i64_seeded(al_vec_ref(ks, i), ns, seed)))
        }
    }

    /// Tally per-shard counts from precomputed sids in O(N).
    // local
    // !unique: cnts: !i32-vec
    fn i64_tally_sids(sids: Vec<i32>, i: i64, n: i64, cnts: Vec<i32>) -> Vec<i32> {
        if (i >= n) {
            cnts
        } else {
            let s = al_vec_ref(sids, i);
            let c = al_vec_ref(cnts, s);
            i64_tally_sids(sids, al_wrap((i + 1)), n, i32_vec_set(cnts, s, al_wrap((c + 1))))
        }
    }

    /// Compute exclusive prefix sums of cnts[0..ns) into offs[0..ns] in O(ns).
    // local
    // !unique: offs: !i32-vec
    fn i64_prefix_sums(cnts: Vec<i32>, i: i64, ns: i64, acc: i64, offs: Vec<i32>) -> Vec<i32> {
        if (i >= ns) {
            i32_vec_set(offs, ns, acc)
        } else {
            i64_prefix_sums(cnts, al_wrap((i + 1)), ns, al_wrap((acc + al_vec_ref(cnts, i))), i32_vec_set(offs, i, acc))
        }
    }

    /// Compute write destination index for each input slot in O(N) into pos[0..n) preserving input order.
    // local
    // !unique: cur: !i32-vec, pos: !i32-vec
    fn i64_plan_pos(sids: Vec<i32>, i: i64, n: i64, cur: Vec<i32>, pos: Vec<i32>) -> Vec<i32> {
        if (i >= n) {
            pos
        } else {
            let s = al_vec_ref(sids, i);
            let p = al_vec_ref(cur, s);
            i64_plan_pos(sids, al_wrap((i + 1)), n, i32_vec_set(cur, s, al_wrap((p + 1))), i32_vec_set(pos, i, p))
        }
    }

    /// Scatter src i64-vec into dst according to precomputed destination positions pos in O(N).
    // local
    // !unique: dst: !i64-vec
    fn i64_scatter_vec(src: Vec<i64>, pos: Vec<i32>, i: i64, n: i64, dst: Vec<i64>) -> Vec<i64> {
        if (i >= n) {
            dst
        } else {
            i64_scatter_vec(src, pos, al_wrap((i + 1)), n, i64_vec_set(dst, al_vec_ref(pos, i), al_vec_ref(src, i)))
        }
    }

    /// Send one shard's [lo..hi) range as <= 65536-lane put-many chunks to stay under ACR message caps.
    // local
    // !caps: !actors
    fn i64_send_put_range(sh: Pid<EtsI64Cmd>, pks: Vec<i64>, pvs: Vec<i64>, lo: i64, hi: i64, me: Pid<EtsI64Reply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (lo >= hi) {
            sent
        } else {
            let end = (if (al_wrap((hi - lo)) > 65536) { al_wrap((lo + 65536)) } else { hi });
            send(
                sh,
                acr_ets_i64::EtsI64Cmd::EtsI64CmdPutMany(
                    al_vec_sub(&(pks), lo, end),
                    al_vec_sub(&(pvs), lo, end),
                    me,
                    ref_,
                    dl
                )
            );
            i64_send_put_range(sh, pks, pvs, end, hi, me, ref_, dl, al_wrap((sent + 1)))
        }
    }

    /// Send packed put-many slices from pre-partitioned flat buffers; returns sent count or -1 if dead.
    // local
    // !caps: !actors
    fn i64_send_put_slices(svec: Vec<Pid<EtsI64Cmd>>, pks: Vec<i64>, pvs: Vec<i64>, offs: Vec<i32>, sid: i64, ns: i64, me: Pid<EtsI64Reply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (sid >= ns) {
            sent
        } else {
            let lo = al_vec_ref(offs, sid);
            let hi = al_vec_ref(offs, al_wrap((sid + 1)));
            if (lo >= hi) {
                i64_send_put_slices(svec, pks, pvs, offs, al_wrap((sid + 1)), ns, me, ref_, dl, sent)
            } else {
                let sh = al_vec_ref(svec, sid);
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    -1
                } else {
                    let s1 = i64_send_put_range(sh, pks, pvs, lo, hi, me, ref_, dl, sent);
                    i64_send_put_slices(svec, pks, pvs, offs, al_wrap((sid + 1)), ns, me, ref_, dl, s1)
                }
            }
        }
    }

    /// Await n EtsI64ReplyOk acknowledgements from a batch put.
    // local
    // !caps: (!io !actors)
    fn i64_await_writes(n: i64, ref_: i64, dl: i64) -> bool {
        if (n <= 0) {
            true
        } else {
            let __xar_msg = recv_timeout(i64_batch_wait(dl)); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(r2) => {
                            if (r2 == ref_) {
                                i64_await_writes(al_wrap((n - 1)), ref_, dl)
                            } else {
                                i64_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(r2, _, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_writes(n, ref_, dl)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_writes(n, ref_, dl)
                            }
                        }
                    }
                }
            }
        }
    }

    /// Write packed i64-vec (keys, vals) across shards in parallel via O(N) scatter; failure may leave partial writes.
    // !caps: (!io !actors)
    pub fn ets_i64_put_many(tbl: EtsI64Table, keys: Vec<i64>, vals: Vec<i64>) -> bool {
        let n = keys.len();
        if (!(n == vals.len())) {
            None
        } else if (n == 0) {
            true
        } else {
            let ns = etsi64table_n_shards(tbl);
            let svec = etsi64table_shards(tbl);
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            if (ns == 1) {
                let sh = svec[0];
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    None
                } else {
                    let sent = if (n <= 65536) {
                        {
                            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdPutMany(keys, vals, me, ref__2, dl));
                            1
                        }
                    } else {
                        i64_send_put_range(sh, keys, vals, 0, n, me, ref__2, dl, 0)
                    };
                    i64_await_writes(sent, ref__2, dl)
                }
            } else {
                let sids = i64_assign_sids(keys, 0, n, ns, etsi64table_seed(tbl), vec![0; (n) as usize]);
                let cnts = i64_tally_sids(sids, 0, n, vec![0; (ns) as usize]);
                let offs = i64_prefix_sums(cnts, 0, ns, 0, vec![0; (al_wrap((ns + 1))) as usize]);
                let pos = i64_plan_pos(sids, 0, n, al_vec_sub(&(offs), 0, ns), vec![0; (n) as usize]);
                let pks = i64_scatter_vec(keys, pos, 0, n, vec![0; (n) as usize]);
                let pvs = i64_scatter_vec(vals, pos, 0, n, vec![0; (n) as usize]);
                let sent = i64_send_put_slices(svec, pks, pvs, offs, 0, ns, me, ref__2, dl, 0);
                if (sent < 0) {
                    None
                } else {
                    i64_await_writes(sent, ref__2, dl)
                }
            }
        }
    }

    /// Send one shard's [lo..hi) range as <= 65536-lane get-many chunks to stay under ACR message caps.
    // local
    // !caps: !actors
    fn i64_send_get_range(sh: Pid<EtsI64Cmd>, pks: Vec<i64>, lo: i64, hi: i64, me: Pid<EtsI64Reply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (lo >= hi) {
            sent
        } else {
            let end = (if (al_wrap((hi - lo)) > 65536) { al_wrap((lo + 65536)) } else { hi });
            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdGetMany(al_vec_sub(&(pks), lo, end), me, ref_, dl));
            i64_send_get_range(sh, pks, end, hi, me, ref_, dl, al_wrap((sent + 1)))
        }
    }

    /// Send packed get-many slices from pre-partitioned flat buffer; returns sent count or -1 if dead.
    // local
    // !caps: !actors
    fn i64_send_get_slices(svec: Vec<Pid<EtsI64Cmd>>, pks: Vec<i64>, offs: Vec<i32>, sid: i64, ns: i64, me: Pid<EtsI64Reply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (sid >= ns) {
            sent
        } else {
            let lo = al_vec_ref(offs, sid);
            let hi = al_vec_ref(offs, al_wrap((sid + 1)));
            if (lo >= hi) {
                i64_send_get_slices(svec, pks, offs, al_wrap((sid + 1)), ns, me, ref_, dl, sent)
            } else {
                let sh = al_vec_ref(svec, sid);
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    -1
                } else {
                    let s1 = i64_send_get_range(sh, pks, lo, hi, me, ref_, dl, sent);
                    i64_send_get_slices(svec, pks, offs, al_wrap((sid + 1)), ns, me, ref_, dl, s1)
                }
            }
        }
    }

    /// Copy all lanes of src into dst starting at off.
    // local
    // !unique: dst: !i64-vec, -> !i64-vec
    fn i64_blit(src: Vec<i64>, i: i64, n: i64, dst: Vec<i64>, off: i64) -> Vec<i64> {
        if (i >= n) {
            dst
        } else {
            i64_blit(src, al_wrap((i + 1)), n, i64_vec_set(dst, al_wrap((off + i)), al_vec_ref(src, i)), off)
        }
    }

    /// Concatenate a list of packed i64-vec chunks into one flat i64-vec.
    // local
    // !unique: dst: !i64-vec
    fn i64_concat_chunks(chunks: Vec<Vec<i64>>, dst: Vec<i64>, off: i64) -> Vec<i64> {
        if chunks.is_none() {
            dst
        } else {
            let c = head(chunks);
            let cn = c.len();
            i64_concat_chunks(tail(chunks), i64_blit(c, 0, cn, dst, off), al_wrap((off + cn)))
        }
    }

    /// Await n EtsI64ReplyMany chunks and merge into (found-keys . found-vals).
    // local
    // !caps: (!io !actors)
    fn i64_await_reads(n: i64, ref_: i64, dl: i64, kcs: Vec<Vec<i64>>, vcs: Vec<Vec<i64>>, tot: i64) -> Option<(Vec<i64>, Vec<i64>)> {
        if (n <= 0) {
            cons(
                i64_concat_chunks(kcs, vec![0; (tot) as usize], 0),
                i64_concat_chunks(vcs, vec![0; (tot) as usize], 0)
            )
        } else {
            let __xar_msg = recv_timeout(i64_batch_wait(dl)); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(r2, fks, fvs) => {
                            if (r2 == ref_) {
                                i64_await_reads(al_wrap((n - 1)), ref_, dl, cons(fks, kcs), cons(fvs, vcs), al_wrap((tot + fks.len())))
                            } else {
                                i64_await_reads(n, ref_, dl, kcs, vcs, tot)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(r2) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_reads(n, ref_, dl, kcs, vcs, tot)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_reads(n, ref_, dl, kcs, vcs, tot)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_reads(n, ref_, dl, kcs, vcs, tot)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_reads(n, ref_, dl, kcs, vcs, tot)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(r2, _) => {
                            if (r2 == ref_) {
                                None
                            } else {
                                i64_await_reads(n, ref_, dl, kcs, vcs, tot)
                            }
                        }
                    }
                }
            }
        }
    }

    /// Read packed i64-vec keys across shards in parallel via O(N) scatter, returning (found-keys . found-vals).
    // !caps: (!io !actors)
    pub fn ets_i64_get_many(tbl: EtsI64Table, keys: Vec<i64>) -> Option<(Vec<i64>, Vec<i64>)> {
        let n = keys.len();
        if (n == 0) {
            cons(vec![0; (0) as usize], vec![0; (0) as usize])
        } else {
            let ns = etsi64table_n_shards(tbl);
            let svec = etsi64table_shards(tbl);
            let me: Pid<EtsI64Reply> = self_();
            let ref__2 = i64_fresh_ref();
            let dl = i64_deadline();
            if (ns == 1) {
                let sh = svec[0];
                if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                    None
                } else {
                    let sent = if (n <= 65536) {
                        {
                            send(sh, acr_ets_i64::EtsI64Cmd::EtsI64CmdGetMany(keys, me, ref__2, dl));
                            1
                        }
                    } else {
                        i64_send_get_range(sh, keys, 0, n, me, ref__2, dl, 0)
                    };
                    i64_await_reads(sent, ref__2, dl, None, None, 0)
                }
            } else {
                let sids = i64_assign_sids(keys, 0, n, ns, etsi64table_seed(tbl), vec![0; (n) as usize]);
                let cnts = i64_tally_sids(sids, 0, n, vec![0; (ns) as usize]);
                let offs = i64_prefix_sums(cnts, 0, ns, 0, vec![0; (al_wrap((ns + 1))) as usize]);
                let pos = i64_plan_pos(sids, 0, n, al_vec_sub(&(offs), 0, ns), vec![0; (n) as usize]);
                let pks = i64_scatter_vec(keys, pos, 0, n, vec![0; (n) as usize]);
                let sent = i64_send_get_slices(svec, pks, offs, 0, ns, me, ref__2, dl, 0);
                if (sent < 0) {
                    None
                } else {
                    i64_await_reads(sent, ref__2, dl, None, None, 0)
                }
            }
        }
    }

    /// Fan out an integer query (kind 0 = size, 1 = expire-now) across all live i64 shards.
    // local
    // !caps: !actors
    fn i64_fanout_int(svec: Vec<Pid<EtsI64Cmd>>, i: i64, n: i64, kind: i64, me: Pid<EtsI64Reply>, ref_: i64, dl: i64, sent: i64) -> i64 {
        if (i >= n) {
            sent
        } else {
            let sh = al_vec_ref(svec, i);
            if (!al_truthy(&(__acr_rt_pid_alive(sh)))) {
                i64_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref_, dl, sent)
            } else {
                send(
                    sh,
                    if (kind == 0) {
                        acr_ets_i64::EtsI64Cmd::EtsI64CmdSize(me, ref_, dl)
                    } else {
                        acr_ets_i64::EtsI64Cmd::EtsI64CmdExpireNow(me, ref_, dl)
                    }
                );
                i64_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref_, dl, al_wrap((sent + 1)))
            }
        }
    }

    /// Collect and sum n EtsI64ReplyInt responses.
    // local
    // !caps: (!io !actors)
    fn i64_await_sum(n: i64, ref_: i64, dl: i64, acc: i64) -> i64 {
        if (n <= 0) {
            acc
        } else {
            let __xar_msg = recv_timeout(i64_batch_wait(dl)); // recv-match
            match __xar_msg {
                None => {
                    acc
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyInt(r2, val) => {
                            if (r2 == ref_) {
                                i64_await_sum(al_wrap((n - 1)), ref_, dl, al_wrap((acc + val)))
                            } else {
                                i64_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyOk(r2) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                i64_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                i64_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyBool(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                i64_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyMany(r2, _, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                i64_await_sum(n, ref_, dl, acc)
                            }
                        }
                        acr_ets_i64::EtsI64Reply::EtsI64ReplyErr(r2, _) => {
                            if (r2 == ref_) {
                                acc
                            } else {
                                i64_await_sum(n, ref_, dl, acc)
                            }
                        }
                    }
                }
            }
        }
    }

    /// Return the total number of live entries across all packed i64 shards via 1-RTT parallel fan-out.
    // !caps: (!io !actors)
    pub fn ets_i64_size(tbl: EtsI64Table) -> i64 {
        let me: Pid<EtsI64Reply> = self_();
        let ref__2 = i64_fresh_ref();
        let dl = i64_deadline();
        let sent = i64_fanout_int(etsi64table_shards(tbl), 0, etsi64table_n_shards(tbl), 0, me, ref__2, dl, 0);
        if (sent <= 0) {
            0
        } else {
            i64_await_sum(sent, ref__2, dl, 0)
        }
    }

    /// Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
    // !caps: (!io !actors)
    pub fn ets_i64_expire_now(tbl: EtsI64Table) -> i64 {
        let me: Pid<EtsI64Reply> = self_();
        let ref__2 = i64_fresh_ref();
        let dl = i64_deadline();
        let sent = i64_fanout_int(etsi64table_shards(tbl), 0, etsi64table_n_shards(tbl), 1, me, ref__2, dl, 0);
        if (sent <= 0) {
            0
        } else {
            i64_await_sum(sent, ref__2, dl, 0)
        }
    }

    /// Send stop signal to each packed i64 shard actor.
    // local
    // !caps: !actors
    fn i64_stop_vec(svec: Vec<Pid<EtsI64Cmd>>, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            send(al_vec_ref(svec, i), acr_ets_i64::EtsI64Cmd::EtsI64CmdStop);
            i64_stop_vec(svec, al_wrap((i + 1)), n)
        }
    }

    /// Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
    // !caps: !actors
    pub fn ets_i64_delete_table(tbl: EtsI64Table) -> bool {
        i64_stop_vec(etsi64table_shards(tbl), 0, etsi64table_n_shards(tbl))
    }

    /// Self-check: stale EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
    // !caps: (!io !actors)
    pub fn i64_self_check_stale() -> bool {
        let me_i: Pid<EtsI64Reply> = self_();
        let me_t: Pid<Symbol> = self_();
        let it = ets_i64_new(2);
        ets_i64_put(it, 7, 777);
        send(me_t, sym("keep-i64"));
        send(me_i, acr_ets_i64::EtsI64Reply::EtsI64ReplyVal(3, 999));
        let g = (ets_i64_get(it, 7) == 777);
        let kept = {
            let __xar_msg = recv_timeout(500); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (__xar_m == sym("keep-i64")) {
                        true
                    } else {
                        None
                    }
                }
            }
        };
        ets_i64_delete_table(it);
        (if al_truthy(&(g)) { kept } else { None })
    }

}

