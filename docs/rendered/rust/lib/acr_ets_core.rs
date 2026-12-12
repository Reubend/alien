// [Alien pure view (rust) | 168 fns, 0 structs | 0 effectful]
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

pub mod acr_ets_core {
    // export: ets-fx-max, ets-fx-min, ets-parse-fixnum, ets-counter-add, ets-i64-checked-add, splitmix61, splitmix61-seeded, fastrange60, hash-str60, hash-str60-seeded, hash-str31, ets-shard-idx-str, ets-shard-idx-str-seeded, ets-shard-idx-i64, ets-shard-idx-i64-seeded, ets-pow2-cap, i64t-new, i64t-new-seeded, i64t-cap, i64t-mask, i64t-size, i64t-has0, i64t-val0, i64t-nid0, i64t-set-nid0, i64t-ret0, i64t-seed, i64t-needs-grow-p, i64t-can-grow-p, i64t-should-shrink-p, i64t-shrink-target, i64t-find-slot, i64t-get, i64t-has, i64t-put-no-grow, i64t-put, i64t-resize-copy, i64t-grow-copy, i64t-remap-tnodes, i64t-remap-wheel, i64t-shift-wheel, i64t-shift-tnodes, i64t-del-slot, i64t-del-zero, i64t-del, i64t-keys, strt-side-thresh, strt-new-meta, strt-new-meta-seeded, strt-new-slab, strt-cap, strt-mask, strt-size, strt-used, strt-live, strt-seed, strt-init-slab, strt-big-len, strt-big-live, strt-bfree-len, strt-needs-grow-p, strt-can-grow-meta-p, strt-can-fit-slab-p, strt-can-alloc-big-p, strt-should-shrink-meta-p, strt-shrink-meta-target, strt-should-shrink-slab-p, strt-should-reset-bigs-p, strt-find-slot, strt-get, strt-has, strt-slot-val-at, strt-slot-side-vid, strt-slot-inplace-ok-p, strt-slot-entry-bytes, strt-entry-need, strt-slab-fits-p, strt-slab-should-compact-p, strt-slab-target-cap, strt-compact-slab, strt-shrink-slab, strt-compact-meta, strt-grow-slab, strt-write-slab-val-inplace, strt-write-slab-entry, strt-write-slab-side-entry, strt-meta-update-inplace, strt-meta-write-slot, strt-meta-write-side-slot, strt-meta-alloc-big, strt-meta-free-big, strt-meta-reset-bigs, strt-grow-bigs, strt-grow-bfree, strt-meta-resize-copy, strt-meta-grow-copy, strt-remap-tnodes, strt-remap-wheel, strt-shift-wheel, strt-shift-tnodes, strt-del-slot, strt-keys, strt-read-many

    use acr_ets_wheel as wh;

    /// Largest 61-bit signed fixnum (2^60 - 1).
    pub fn ets_fx_max() -> i64 {
        1152921504606846975
    }

    /// Smallest 61-bit signed fixnum (-2^60).
    pub fn ets_fx_min() -> i64 {
        -1152921504606846976
    }

    /// Accumulate decimal digits with fixnum-only overflow check before each step; nil on bad input.
    // local
    fn parse_digits(s: String, i: i64, n: i64, acc: i64) -> Option<i64> {
        if (i >= n) {
            acc
        } else {
            let b = al_at(s, i);
            if ((b < 48) || (b > 57)) {
                None
            } else {
                let d = al_wrap((b - 48));
                if (acc > al_wrap(al_div(al_wrap((ets_fx_max() - d)), 10))) {
                    None
                } else {
                    parse_digits(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
                }
            }
        }
    }

    /// Parse an optionally negative decimal string into a 61-bit fixnum, or nil if invalid/out of range.
    pub fn ets_parse_fixnum(s: String) -> Option<i64> {
        let n = s.len();
        let neg = ((n > 0) && (al_at(s, 0) == 45));
        let start = (if al_truthy(&(neg)) { 1 } else { 0 });
        if (start >= n) {
            None
        } else if (s == "-1152921504606846976") {
            ets_fx_min()
        } else {
            let mag = parse_digits(s, start, n, 0);
            if mag.is_none() {
                None
            } else if al_truthy(&(neg)) {
                al_wrap((0 - mag))
            } else {
                mag
            }
        }
    }

    /// Add delta to optional decimal counter text without wrap; returns new i64 or 'badarg/'overflow.
    pub fn ets_counter_add(cur_text: Option<String>, delta: i64) -> AlienVal<(i64, Symbol)> {
        let cur = (if cur_text.is_none() { 0 } else { ets_parse_fixnum(cur_text) });
        if cur.is_none() {
            sym("badarg")
        } else if ((delta > 0) && (cur > al_wrap((ets_fx_max() - delta)))) {
            sym("overflow")
        } else if ((delta < 0) && (cur < al_wrap((ets_fx_min() - delta)))) {
            sym("overflow")
        } else {
            al_wrap((cur + delta))
        }
    }

    /// Checked fixnum addition returning nil on 61-bit overflow instead of wrapping.
    pub fn ets_i64_checked_add(cur: i64, delta: i64) -> Option<i64> {
        if ((delta > 0) && (cur > al_wrap((ets_fx_max() - delta)))) {
            None
        } else if ((delta < 0) && (cur < al_wrap((ets_fx_min() - delta)))) {
            None
        } else {
            al_wrap((cur + delta))
        }
    }

    /// Keyed 2-round 61-bit SplitMix permutation (XOR-keyed before both rounds to resist HashDoS).
    pub fn splitmix61_seeded(x: i64, seed: i64) -> i64 {
        let m = 1152921504606846975;
        let s = al_wrap(((x ^ seed) + 712545724962285505));
        let a = ((s ^ (s >> 30)) & m);
        let b = (al_wrap((a * 1105712113983612345)) & m);
        let c = (al_wrap((((b ^ (b >> 27)) ^ seed) * 346858237876965867)) & m);
        (c ^ (c >> 31))
    }

    /// Unseeded 2-round 61-bit SplitMix hash in [0, 2^60 - 1] for deterministic standalone callers.
    pub fn splitmix61(x: i64) -> i64 {
        splitmix61_seeded(x, 0)
    }

    /// Map non-negative 60-bit hash h60 uniformly into [0, n - 1] via single-multiply Lemire fastrange.
    pub fn fastrange60(h60: i64, n: i64) -> i64 {
        fxmulhi(h60, n)
    }

    /// Keyed allocation-free 60-bit string hash: inline word loads for <= 8 B, seeded XXH32 for > 8 B.
    pub fn hash_str60_seeded(s: String, seed: i64) -> i64 {
        let n = s.len();
        if (n == 0) {
            splitmix61_seeded(0, seed)
        } else if (n <= 3) {
            let w = (al_at(s, 0) | (al_wrap((al_at(s, (n >> 1)) << 8)) | (al_wrap((al_at(s, al_wrap((n - 1))) << 16)) | al_wrap((n << 24)))));
            splitmix61_seeded(w, seed)
        } else if (n <= 8) {
            let m = 1152921504606846975;
            let lo = (bytes_u32_at(s, 0) ^ seed);
            let hi = (bytes_u32_at(s, al_wrap((n - 4))) ^ (seed >> 17));
            let a = (al_wrap((al_wrap((lo + al_wrap((n << 32)))) * 1105712113983612345)) & m);
            let b = (al_wrap((((a ^ (a >> 27)) ^ hi) * 346858237876965867)) & m);
            (b ^ (b >> 31))
        } else {
            let s32 = ((seed ^ 2654435761) & 4294967295);
            splitmix61_seeded((bytes_xxh32(s, 0, n, s32) | al_wrap((n << 32))), seed)
        }
    }

    /// Unseeded 60-bit string hash for deterministic standalone callers.
    pub fn hash_str60(s: String) -> i64 {
        hash_str60_seeded(s, 0)
    }

    /// Extract a non-zero positive 31-bit hash tag in [1, 2^31 - 1] from a 60-bit hash (0 = empty).
    pub fn hash_str31(h60: i64) -> i64 {
        let h = (h60 & 2147483647);
        if (h == 0) {
            1
        } else {
            h
        }
    }

    /// Keyed shard index in [0, n-shards - 1] for a string key using top hash bits via fastrange.
    pub fn ets_shard_idx_str_seeded(key: String, n_shards: i64, seed: i64) -> i64 {
        if (n_shards <= 1) {
            0
        } else {
            fastrange60(hash_str60_seeded(key, seed), n_shards)
        }
    }

    /// Unseeded shard index in [0, n-shards - 1] for a string key.
    pub fn ets_shard_idx_str(key: String, n_shards: i64) -> i64 {
        ets_shard_idx_str_seeded(key, n_shards, 0)
    }

    /// Keyed shard index in [0, n-shards - 1] for an i64 key using top hash bits via fastrange.
    pub fn ets_shard_idx_i64_seeded(key: i64, n_shards: i64, seed: i64) -> i64 {
        if (n_shards <= 1) {
            0
        } else {
            fastrange60(splitmix61_seeded(key, seed), n_shards)
        }
    }

    /// Unseeded shard index in [0, n-shards - 1] for an i64 key.
    pub fn ets_shard_idx_i64(key: i64, n_shards: i64) -> i64 {
        ets_shard_idx_i64_seeded(key, n_shards, 0)
    }

    /// Round n up to a power of two within [16, max-cap], capping at 2^59 so left-shift never wraps 61-bit fixnums.
    // local
    fn pow2_loop(n: i64, p: i64, max_cap: i64) -> i64 {
        if ((p >= n) || (p >= max_cap) || (p >= 576460752303423488)) {
            p
        } else {
            pow2_loop(n, al_wrap((p << 1)), max_cap)
        }
    }

    /// Compute a valid power-of-two table capacity in [16, min(max-cap, 2^59)].
    pub fn ets_pow2_cap(n: i64, max_cap: i64) -> i64 {
        let hi = (if (max_cap < 16) { 16 } else { (if (max_cap > 576460752303423488) { 576460752303423488 } else { max_cap }) });
        pow2_loop((if (n < 16) { 16 } else { n }), 16, hi)
    }

    /// Round non-negative byte size n up to a 64-byte cache-line multiple.
    // local
    fn align64(n: i64) -> i64 {
        al_wrap(((al_wrap((n + 63)) >> 6) << 6))
    }

    /// True iff cyclic backward-shift must move slot cur into hole given home bucket home.
    // local
    fn shift_needed_p(hole: i64, cur: i64, home: i64, mask: i64) -> bool {
        ((al_wrap((hole - home)) & mask) < (al_wrap((cur - home)) & mask))
    }

    /// Header offset: slot capacity (power of two).
    // local
    fn it_off_cap() -> i64 {
        0
    }

    /// Header offset: slot bitmask (cap - 1).
    // local
    fn it_off_mask() -> i64 {
        1
    }

    /// Header offset: live entry count (including key 0 when present).
    // local
    fn it_off_cnt() -> i64 {
        2
    }

    /// Header offset: 1 iff key 0 is stored, else 0.
    // local
    fn it_off_has0() -> i64 {
        3
    }

    /// Header offset: stored value for key 0.
    // local
    fn it_off_val0() -> i64 {
        4
    }

    /// Header offset: timing-wheel node id for key 0 (-1 if none).
    // local
    fn it_off_nid0() -> i64 {
        5
    }

    /// Header offset: scratch return slot 0.
    // local
    fn it_off_ret0() -> i64 {
        6
    }

    /// Header offset: per-table 60-bit HashDoS seed.
    // local
    fn it_off_seed() -> i64 {
        7
    }

    /// Header offset: minimum initial capacity floor preserved across shrink.
    // local
    fn it_off_icap() -> i64 {
        8
    }

    /// Arena offset: start of interleaved [key, val] slots.
    // local
    fn it_off_slots() -> i64 {
        10
    }

    /// Hard maximum slot count for packed i64 tables (10 + 2*8388608 <= 33554432).
    // local
    fn it_max_cap() -> i64 {
        8388608
    }

    /// Allocate a fresh keyed packed i64->i64 table with power-of-two capacity >= init-cap and HashDoS seed.
    // !unique: -> !i64-vec
    pub fn i64t_new_seeded(init_cap: i64, seed: i64) -> Vec<i64> {
        let cap = ets_pow2_cap(init_cap, it_max_cap());
        let v: Vec<i64> = vec![0; (al_wrap((it_off_slots() + al_wrap((cap << 1))))) as usize]; // !unique
        i64_vec_set(
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(i64_vec_set(v, it_off_cap(), cap), it_off_mask(), al_wrap((cap - 1))),
                    it_off_nid0(),
                    -1
                ),
                it_off_seed(),
                seed
            ),
            it_off_icap(),
            cap
        )
    }

    /// Allocate a fresh unseeded packed i64->i64 table (seed = 0) for deterministic standalone callers.
    // !unique: -> !i64-vec
    pub fn i64t_new(init_cap: i64) -> Vec<i64> {
        i64t_new_seeded(init_cap, 0)
    }

    /// Read table slot capacity (power of two).
    pub fn i64t_cap(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_cap())
    }

    /// Read table slot bitmask (cap - 1).
    pub fn i64t_mask(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_mask())
    }

    /// Read total live entry count (including key 0 when present).
    pub fn i64t_size(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_cnt())
    }

    /// Return 1 if key 0 is currently stored, else 0.
    pub fn i64t_has0(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_has0())
    }

    /// Read stored value for key 0 (valid when i64t-has0 is 1).
    pub fn i64t_val0(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_val0())
    }

    /// Read timing-wheel node id for key 0 (-1 if persistent or absent).
    pub fn i64t_nid0(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_nid0())
    }

    /// Update timing-wheel node id for key 0 in place.
    // !unique: tab: !i64-vec, -> !i64-vec
    pub fn i64t_set_nid0(tab: Vec<i64>, nid: i64) -> Vec<i64> {
        i64_vec_set(tab, it_off_nid0(), nid)
    }

    /// Read scratch return slot 0 from the last mutation.
    pub fn i64t_ret0(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_ret0())
    }

    /// Read the 60-bit per-table HashDoS seed stored in tab.
    pub fn i64t_seed(tab: &[i64]) -> i64 {
        al_vec_ref(tab, it_off_seed())
    }

    /// True when inserting a brand-new nonzero key would reach the 75% load threshold.
    pub fn i64t_needs_grow_p(tab: &[i64]) -> bool {
        let nzc = al_wrap((al_vec_ref(tab, it_off_cnt()) - al_vec_ref(tab, it_off_has0())));
        let cap = al_vec_ref(tab, it_off_cap());
        (al_wrap((al_wrap((nzc + 1)) << 2)) >= al_wrap((cap * 3)))
    }

    /// True iff tab can double its slot capacity without exceeding the 8,388,608-slot cap.
    pub fn i64t_can_grow_p(tab: &[i64]) -> bool {
        (al_vec_ref(tab, it_off_cap()) < it_max_cap())
    }

    /// True when load falls to <= 12.5% (or empty) above the initial floor, warranting a hysteresis-safe shrink.
    pub fn i64t_should_shrink_p(tab: &[i64]) -> bool {
        let cap = al_vec_ref(tab, it_off_cap());
        let icap = al_vec_ref(tab, it_off_icap());
        let nzc = al_wrap((al_vec_ref(tab, it_off_cnt()) - al_vec_ref(tab, it_off_has0())));
        ((cap > icap) && ((nzc == 0) || ((cap >= 64) && (al_wrap((nzc << 3)) <= cap))))
    }

    /// Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
    pub fn i64t_shrink_target(tab: &[i64]) -> i64 {
        let icap = al_vec_ref(tab, it_off_icap());
        let nzc = al_wrap((al_vec_ref(tab, it_off_cnt()) - al_vec_ref(tab, it_off_has0())));
        let need = al_wrap((nzc << 2));
        let p = ets_pow2_cap((if (need < 16) { 16 } else { need }), it_max_cap());
        if (p < icap) {
            icap
        } else {
            p
        }
    }

    /// Linear probe for nonzero key: returns slot >= 0 on hit or -(empty_slot + 1) < 0 on miss.
    // local
    fn i64t_probe(tab: &[i64], key: i64, slot: i64, mask: i64) -> i64 {
        let k = al_vec_ref(tab, al_wrap((it_off_slots() + al_wrap((slot << 1)))));
        if (k == key) {
            slot
        } else if (k == 0) {
            al_wrap((-1 - slot))
        } else {
            i64t_probe(tab, key, (al_wrap((slot + 1)) & mask), mask)
        }
    }

    /// Locate key: -2 if key == 0 and present, >= 0 for nonzero hit slot, -1 if absent.
    pub fn i64t_find_slot(tab: &[i64], key: i64) -> i64 {
        if (key == 0) {
            if (al_vec_ref(tab, it_off_has0()) == 1) {
                -2
            } else {
                -1
            }
        } else {
            let mask = al_vec_ref(tab, it_off_mask());
            let seed = al_vec_ref(tab, it_off_seed());
            let r = i64t_probe(tab, key, (splitmix61_seeded(key, seed) & mask), mask);
            if (r >= 0) {
                r
            } else {
                -1
            }
        }
    }

    /// Retrieve value for key in O(1), or nil if absent.
    pub fn i64t_get(tab: &[i64], key: i64) -> Option<i64> {
        if (key == 0) {
            if (al_vec_ref(tab, it_off_has0()) == 1) {
                al_vec_ref(tab, it_off_val0())
            } else {
                None
            }
        } else {
            let mask = al_vec_ref(tab, it_off_mask());
            let seed = al_vec_ref(tab, it_off_seed());
            let r = i64t_probe(tab, key, (splitmix61_seeded(key, seed) & mask), mask);
            if (r >= 0) {
                al_vec_ref(tab, al_wrap((al_wrap((it_off_slots() + al_wrap((r << 1)))) + 1)))
            } else {
                None
            }
        }
    }

    /// Return t iff key is currently stored in tab.
    pub fn i64t_has(tab: &[i64], key: i64) -> bool {
        (!(i64t_find_slot(tab, key) == -1))
    }

    /// Insert a distinct nonzero (key, val) pair into an empty slot during table resize.
    // local
    // !unique: dst: !i64-vec, -> !i64-vec
    fn i64t_rehash_insert(dst: Vec<i64>, key: i64, val: i64, slot: i64, mask: i64) -> Vec<i64> {
        let off = al_wrap((it_off_slots() + al_wrap((slot << 1))));
        if (al_vec_ref(dst, off) == 0) {
            i64_vec_set(i64_vec_set(dst, off, key), al_wrap((off + 1)), val)
        } else {
            i64t_rehash_insert(dst, key, val, (al_wrap((slot + 1)) & mask), mask)
        }
    }

    /// Scan old slots [i..old-cap) and rehash all nonzero entries into dst under seed.
    // local
    // !unique: dst: !i64-vec, -> !i64-vec
    fn i64t_resize_loop(old: &[i64], dst: Vec<i64>, i: i64, old_cap: i64, nmask: i64, seed: i64) -> Vec<i64> {
        if (i >= old_cap) {
            dst
        } else {
            let off = al_wrap((it_off_slots() + al_wrap((i << 1))));
            let k = al_vec_ref(old, off);
            if (k == 0) {
                i64t_resize_loop(old, dst, al_wrap((i + 1)), old_cap, nmask, seed)
            } else {
                let v = al_vec_ref(old, al_wrap((off + 1)));
                i64t_resize_loop(old, i64t_rehash_insert(dst, k, v, (splitmix61_seeded(k, seed) & nmask), nmask), al_wrap((i + 1)), old_cap, nmask, seed)
            }
        }
    }

    /// Allocate a table of capacity ncap and rehash all entries from old (preserving key 0, seed, init-cap).
    // !unique: -> !i64-vec
    pub fn i64t_resize_copy(old: &[i64], ncap: i64) -> Vec<i64> {
        if (ncap > it_max_cap()) {
            panic!("{}", "acr_ets_core: i64 shard capacity exceeded");
        } else {
            let ocap = al_vec_ref(old, it_off_cap());
            let nmask = al_wrap((ncap - 1));
            let seed = al_vec_ref(old, it_off_seed());
            let d0: Vec<i64> = vec![0; (al_wrap((it_off_slots() + al_wrap((ncap << 1))))) as usize]; // !unique
            let d1: Vec<i64> = i64_vec_set(
                i64_vec_set(i64_vec_set(d0, it_off_cap(), ncap), it_off_mask(), nmask),
                it_off_cnt(),
                al_vec_ref(old, it_off_cnt())
            ); // !unique
            let d2: Vec<i64> = i64_vec_set(
                i64_vec_set(
                    i64_vec_set(
                        i64_vec_set(d1, it_off_has0(), al_vec_ref(old, it_off_has0())),
                        it_off_val0(),
                        al_vec_ref(old, it_off_val0())
                    ),
                    it_off_nid0(),
                    al_vec_ref(old, it_off_nid0())
                ),
                it_off_seed(),
                seed
            ); // !unique
            let d3: Vec<i64> = i64_vec_set(d2, it_off_icap(), al_vec_ref(old, it_off_icap())); // !unique
            i64t_resize_loop(old, d3, 0, ocap, nmask, seed)
        }
    }

    /// Allocate a 2x-capacity table and rehash all entries from borrowed old table.
    // !unique: -> !i64-vec
    pub fn i64t_grow_copy(old: &[i64]) -> Vec<i64> {
        let ocap = al_vec_ref(old, it_off_cap());
        if (ocap >= it_max_cap()) {
            panic!("{}", "acr_ets_core: i64 shard capacity exceeded");
        } else {
            i64t_resize_copy(old, al_wrap((ocap << 1)))
        }
    }

    /// Remap TTL node back-index array from old table slots to resized ntab slots.
    // !unique: ntn: !i32-vec, -> !i32-vec
    pub fn i64t_remap_tnodes(old: &[i64], ntab: &[i64], otn: &[i32], ntn: Vec<i32>, i: i64, ocap: i64) -> Vec<i32> {
        if (i >= ocap) {
            ntn
        } else {
            let nid = al_vec_ref(otn, i);
            if (nid < 0) {
                i64t_remap_tnodes(old, ntab, otn, ntn, al_wrap((i + 1)), ocap)
            } else {
                let k = al_vec_ref(old, al_wrap((it_off_slots() + al_wrap((i << 1)))));
                let ns = i64t_find_slot(ntab, k);
                i64t_remap_tnodes(old, ntab, otn, (if (ns >= 0) { i32_vec_set(ntn, ns, nid) } else { ntn }), al_wrap((i + 1)), ocap)
            }
        }
    }

    /// Remap timing-wheel ht-slot back-pointers from old table slots to resized ntab slots.
    // !unique: w: !i64-vec, -> !i64-vec
    pub fn i64t_remap_wheel(old: &[i64], ntab: &[i64], otn: &[i32], w: Vec<i64>, i: i64, ocap: i64) -> Vec<i64> {
        if (i >= ocap) {
            w
        } else {
            let nid = al_vec_ref(otn, i);
            if (nid < 0) {
                i64t_remap_wheel(old, ntab, otn, w, al_wrap((i + 1)), ocap)
            } else {
                let k = al_vec_ref(old, al_wrap((it_off_slots() + al_wrap((i << 1)))));
                let ns = i64t_find_slot(ntab, k);
                i64t_remap_wheel(old, ntab, otn, (if (ns >= 0) { wh::wheel_set_ht(w, nid, ns) } else { w }), al_wrap((i + 1)), ocap)
            }
        }
    }

    /// Insert or update (key, val) assuming capacity already suffices; sets ret0=slot (-2 for key 0).
    // !unique: tab: !i64-vec, -> !i64-vec
    pub fn i64t_put_no_grow(tab: Vec<i64>, key: i64, val: i64) -> Vec<i64> {
        if (key == 0) {
            let was0 = al_vec_ref(tab, it_off_has0());
            let cnt = al_vec_ref(tab, it_off_cnt());
            let t1: Vec<i64> = i64_vec_set(
                i64_vec_set(i64_vec_set(tab, it_off_has0(), 1), it_off_val0(), val),
                it_off_cnt(),
                (if (was0 == 0) { al_wrap((cnt + 1)) } else { cnt })
            ); // !unique
            i64_vec_set(t1, it_off_ret0(), -2)
        } else {
            let mask = al_vec_ref(tab, it_off_mask());
            let seed = al_vec_ref(tab, it_off_seed());
            let r = i64t_probe(&tab, key, (splitmix61_seeded(key, seed) & mask), mask);
            if (r >= 0) {
                let off = al_wrap((it_off_slots() + al_wrap((r << 1))));
                i64_vec_set(i64_vec_set(tab, al_wrap((off + 1)), val), it_off_ret0(), r)
            } else {
                let slot = al_wrap((-1 - r));
                let off = al_wrap((it_off_slots() + al_wrap((slot << 1))));
                let cnt = al_vec_ref(tab, it_off_cnt());
                let t1: Vec<i64> = i64_vec_set(
                    i64_vec_set(i64_vec_set(tab, off, key), al_wrap((off + 1)), val),
                    it_off_cnt(),
                    al_wrap((cnt + 1))
                ); // !unique
                i64_vec_set(t1, it_off_ret0(), slot)
            }
        }
    }

    /// Insert or update (key, val) with automatic 2x growth at 75% load (no grow on update of existing key).
    // !unique: tab: !i64-vec, -> !i64-vec
    pub fn i64t_put(tab: Vec<i64>, key: i64, val: i64) -> Vec<i64> {
        if ((!(key == 0)) && al_truthy(&(i64t_needs_grow_p(&tab)))) {
            let hit = i64t_find_slot(&tab, key);
            if (hit >= 0) {
                i64t_put_no_grow(tab, key, val)
            } else {
                i64t_put_no_grow(i64t_grow_copy(&tab), key, val)
            }
        } else {
            i64t_put_no_grow(tab, key, val)
        }
    }

    /// Pass 1 (TTL active): update timing-wheel ht-slot back-pointers along the backward-shift chain from hole.
    // local
    // !unique: w: !i64-vec, -> !i64-vec
    fn i64t_shift_wheel_loop(tab: &[i64], tn: &[i32], w: Vec<i64>, mask: i64, seed: i64, hole: i64, cur: i64) -> Vec<i64> {
        let k = al_vec_ref(tab, al_wrap((it_off_slots() + al_wrap((cur << 1)))));
        if (k == 0) {
            w
        } else {
            let home = (splitmix61_seeded(k, seed) & mask);
            if al_truthy(&(shift_needed_p(hole, cur, home, mask))) {
                let nid = al_vec_ref(tn, cur);
                let w1: Vec<i64> = (if (nid >= 0) { wh::wheel_set_ht(w, nid, hole) } else { w }); // !unique
                i64t_shift_wheel_loop(tab, tn, w1, mask, seed, cur, (al_wrap((cur + 1)) & mask))
            } else {
                i64t_shift_wheel_loop(tab, tn, w, mask, seed, hole, (al_wrap((cur + 1)) & mask))
            }
        }
    }

    /// Update timing-wheel back-pointers prior to deleting slot hole from tab.
    // !unique: w: !i64-vec, -> !i64-vec
    pub fn i64t_shift_wheel(tab: &[i64], tn: &[i32], w: Vec<i64>, hole: i64) -> Vec<i64> {
        let mask = al_vec_ref(tab, it_off_mask());
        let seed = al_vec_ref(tab, it_off_seed());
        i64t_shift_wheel_loop(tab, tn, w, mask, seed, hole, (al_wrap((hole + 1)) & mask))
    }

    /// Pass 2 (TTL active): shift tnodes entries along the backward-shift chain and clear vacated tail to -1.
    // local
    // !unique: tn: !i32-vec, -> !i32-vec
    fn i64t_shift_tn_loop(tab: &[i64], tn: Vec<i32>, mask: i64, seed: i64, hole: i64, cur: i64) -> Vec<i32> {
        let k = al_vec_ref(tab, al_wrap((it_off_slots() + al_wrap((cur << 1)))));
        if (k == 0) {
            i32_vec_set(tn, hole, -1)
        } else {
            let home = (splitmix61_seeded(k, seed) & mask);
            if al_truthy(&(shift_needed_p(hole, cur, home, mask))) {
                let nid = al_vec_ref(tn, cur);
                i64t_shift_tn_loop(tab, i32_vec_set(tn, hole, nid), mask, seed, cur, (al_wrap((cur + 1)) & mask))
            } else {
                i64t_shift_tn_loop(tab, tn, mask, seed, hole, (al_wrap((cur + 1)) & mask))
            }
        }
    }

    /// Shift TTL node index side array prior to deleting slot hole from tab.
    // !unique: tn: !i32-vec, -> !i32-vec
    pub fn i64t_shift_tnodes(tab: &[i64], tn: Vec<i32>, hole: i64) -> Vec<i32> {
        let mask = al_vec_ref(tab, it_off_mask());
        let seed = al_vec_ref(tab, it_off_seed());
        i64t_shift_tn_loop(tab, tn, mask, seed, hole, (al_wrap((hole + 1)) & mask))
    }

    /// Pass 3: backward-shift [key, val] slots in tab and zero the vacated tail slot (0 tombstones).
    // local
    // !unique: tab: !i64-vec, -> !i64-vec
    fn i64t_shift_tab_loop(tab: Vec<i64>, mask: i64, seed: i64, hole: i64, cur: i64) -> Vec<i64> {
        let coff = al_wrap((it_off_slots() + al_wrap((cur << 1))));
        let k = al_vec_ref(tab, coff);
        if (k == 0) {
            let hoff = al_wrap((it_off_slots() + al_wrap((hole << 1))));
            i64_vec_set(i64_vec_set(tab, hoff, 0), al_wrap((hoff + 1)), 0)
        } else {
            let home = (splitmix61_seeded(k, seed) & mask);
            if al_truthy(&(shift_needed_p(hole, cur, home, mask))) {
                let v = al_vec_ref(tab, al_wrap((coff + 1)));
                let hoff = al_wrap((it_off_slots() + al_wrap((hole << 1))));
                let t1: Vec<i64> = i64_vec_set(i64_vec_set(tab, hoff, k), al_wrap((hoff + 1)), v); // !unique
                i64t_shift_tab_loop(t1, mask, seed, cur, (al_wrap((cur + 1)) & mask))
            } else {
                i64t_shift_tab_loop(tab, mask, seed, hole, (al_wrap((cur + 1)) & mask))
            }
        }
    }

    /// Delete occupied nonzero slot hole via backward-shift deletion and decrement live count.
    // !unique: tab: !i64-vec, -> !i64-vec
    pub fn i64t_del_slot(tab: Vec<i64>, hole: i64) -> Vec<i64> {
        let mask = al_vec_ref(tab, it_off_mask());
        let seed = al_vec_ref(tab, it_off_seed());
        let cnt = al_vec_ref(tab, it_off_cnt());
        let t1: Vec<i64> = i64t_shift_tab_loop(tab, mask, seed, hole, (al_wrap((hole + 1)) & mask)); // !unique
        i64_vec_set(
            i64_vec_set(t1, it_off_cnt(), (if (cnt > 0) { al_wrap((cnt - 1)) } else { 0 })),
            it_off_ret0(),
            1
        )
    }

    /// Delete key 0 if present, clearing has0/val0/nid0 and decrementing count; sets ret0=1 if deleted.
    // !unique: tab: !i64-vec, -> !i64-vec
    pub fn i64t_del_zero(tab: Vec<i64>) -> Vec<i64> {
        if (al_vec_ref(tab, it_off_has0()) == 0) {
            i64_vec_set(tab, it_off_ret0(), 0)
        } else {
            let cnt = al_vec_ref(tab, it_off_cnt());
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(i64_vec_set(i64_vec_set(tab, it_off_has0(), 0), it_off_val0(), 0), it_off_nid0(), -1),
                    it_off_cnt(),
                    (if (cnt > 0) { al_wrap((cnt - 1)) } else { 0 })
                ),
                it_off_ret0(),
                1
            )
        }
    }

    /// Delete key from tab (non-TTL fast path with automatic hysteresis shrink); sets ret0=1 if deleted.
    // !unique: tab: !i64-vec, -> !i64-vec
    pub fn i64t_del(tab: Vec<i64>, key: i64) -> Vec<i64> {
        let t1: Vec<i64> = if (key == 0) {
            i64t_del_zero(tab)
        } else {
            {
                let slot = i64t_find_slot(&tab, key);
                if (slot < 0) {
                    i64_vec_set(tab, it_off_ret0(), 0)
                } else {
                    i64t_del_slot(tab, slot)
                }
            }
        }; // !unique
        if ((al_vec_ref(t1, it_off_ret0()) == 1) && al_truthy(&(i64t_should_shrink_p(&t1)))) {
            i64_vec_set(i64t_resize_copy(&t1, i64t_shrink_target(&t1)), it_off_ret0(), 1)
        } else {
            t1
        }
    }

    /// Collect all live keys in tab into a list (descending scan, O(cap) no reverse).
    // local
    fn i64t_keys_loop(tab: &[i64], i: i64, acc: Vec<i64>) -> Vec<i64> {
        if (i < 0) {
            if (al_vec_ref(tab, it_off_has0()) == 1) {
                cons(0, acc)
            } else {
                acc
            }
        } else {
            let k = al_vec_ref(tab, al_wrap((it_off_slots() + al_wrap((i << 1)))));
            i64t_keys_loop(tab, al_wrap((i - 1)), (if (k == 0) { acc } else { cons(k, acc) }))
        }
    }

    /// Return all live keys stored in tab.
    pub fn i64t_keys(tab: &[i64]) -> Vec<i64> {
        i64t_keys_loop(tab, al_wrap((al_vec_ref(tab, it_off_cap()) - 1)), None)
    }

    /// Header offset: slot capacity (power of two).
    // local
    fn sm_off_cap() -> i64 {
        0
    }

    /// Header offset: slot bitmask (cap - 1).
    // local
    fn sm_off_mask() -> i64 {
        1
    }

    /// Header offset: live entry count.
    // local
    fn sm_off_cnt() -> i64 {
        2
    }

    /// Header offset: slab bump pointer (bytes used).
    // local
    fn sm_off_used() -> i64 {
        3
    }

    /// Header offset: sum of live entry byte footprints in slab.
    // local
    fn sm_off_live() -> i64 {
        4
    }

    /// Header offset: bump high-water mark into side bigs vector.
    // local
    fn sm_off_blen() -> i64 {
        5
    }

    /// Header offset: count of live entries stored in side bigs vector.
    // local
    fn sm_off_blive() -> i64 {
        6
    }

    /// Header offset: per-table 60-bit HashDoS seed.
    // local
    fn sm_off_seed() -> i64 {
        7
    }

    /// Header offset: free-index stack depth in bfree.
    // local
    fn sm_off_bfree() -> i64 {
        8
    }

    /// Header offset: minimum initial slot capacity floor for shrink.
    // local
    fn sm_off_icap() -> i64 {
        9
    }

    /// Header offset: minimum initial slab byte floor for shrink.
    // local
    fn sm_off_islab() -> i64 {
        10
    }

    /// Header offset: scratch return slot 0.
    // local
    fn sm_off_ret0() -> i64 {
        11
    }

    /// Arena offset: start of interleaved [tag, slab_off] slots.
    // local
    fn sm_off_slots() -> i64 {
        12
    }

    /// Hard maximum slot count for string meta tables (12 + 2*8388608 <= 33554432).
    // local
    fn sm_max_cap() -> i64 {
        8388608
    }

    /// Hard maximum byte slab size per shard (256 MiB u8-vec-make limit).
    // local
    fn sm_max_slab() -> i64 {
        268435456
    }

    /// Hard maximum side-arena large-value slots per shard.
    // local
    fn sm_max_bigs() -> i64 {
        8388608
    }

    /// Inline vtag sentinel identifying a zero-copy side-arena value (>= 1024 B) in bigs[vid].
    // local
    fn sm_side_val() -> i64 {
        16382
    }

    /// Inline length sentinel marking an 8-byte slab header for keys >= 16383 B.
    // local
    fn sm_large() -> i64 {
        16383
    }

    /// Byte threshold at or above which string values are stored zero-copy in the side !vec str arena.
    pub fn strt_side_thresh() -> i64 {
        1024
    }

    /// Allocate a zero-initialized keyed string metadata vector with capacity >= init-cap, slab floor, and seed.
    // !unique: -> !i64-vec
    pub fn strt_new_meta_seeded(init_cap: i64, init_slab: i64, seed: i64) -> Vec<i64> {
        let cap = ets_pow2_cap(init_cap, sm_max_cap());
        let isl = align64(if (init_slab < 256) {
            256
        } else {
            (if (init_slab > 4194304) { 4194304 } else { init_slab })
        });
        let m: Vec<i64> = vec![0; (al_wrap((sm_off_slots() + al_wrap((cap << 1))))) as usize]; // !unique
        i64_vec_set(
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(i64_vec_set(m, sm_off_cap(), cap), sm_off_mask(), al_wrap((cap - 1))),
                    sm_off_seed(),
                    seed
                ),
                sm_off_icap(),
                cap
            ),
            sm_off_islab(),
            isl
        )
    }

    /// Allocate an unseeded string metadata vector (seed = 0, slab floor 256 B) for standalone callers.
    // !unique: -> !i64-vec
    pub fn strt_new_meta(init_cap: i64) -> Vec<i64> {
        strt_new_meta_seeded(init_cap, 256, 0)
    }

    /// Allocate an initial 64-byte-aligned byte slab (minimum 256 B, capped at 256 MiB).
    // !unique: -> !u8-vec
    pub fn strt_new_slab(init_bytes: i64) -> Vec<u8> {
        let sz = align64(if (init_bytes < 256) {
            256
        } else {
            (if (init_bytes > sm_max_slab()) { sm_max_slab() } else { init_bytes })
        });
        vec![0; (sz) as usize]
    }

    /// Read string table slot capacity.
    pub fn strt_cap(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_cap())
    }

    /// Read string table slot mask (cap - 1).
    pub fn strt_mask(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_mask())
    }

    /// Read string table live entry count.
    pub fn strt_size(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_cnt())
    }

    /// Read current slab bump pointer (bytes used).
    pub fn strt_used(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_used())
    }

    /// Read current sum of live entry byte footprints in the slab.
    pub fn strt_live(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_live())
    }

    /// Read the 60-bit per-table HashDoS seed stored in meta.
    pub fn strt_seed(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_seed())
    }

    /// Read minimum initial slab byte floor stored in meta.
    pub fn strt_init_slab(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_islab())
    }

    /// Read bump high-water mark of the side large-value vector.
    pub fn strt_big_len(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_blen())
    }

    /// Read count of live values currently stored in the side large-value vector.
    pub fn strt_big_live(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_blive())
    }

    /// Read free-index stack depth in bfree.
    pub fn strt_bfree_len(meta: &[i64]) -> i64 {
        al_vec_ref(meta, sm_off_bfree())
    }

    /// True when inserting one new entry would reach the 75% load threshold.
    pub fn strt_needs_grow_p(meta: &[i64]) -> bool {
        (al_wrap((al_wrap((al_vec_ref(meta, sm_off_cnt()) + 1)) << 2)) >= al_wrap((al_vec_ref(meta, sm_off_cap()) * 3)))
    }

    /// True iff meta can double its slot capacity without exceeding the 8,388,608-slot cap.
    pub fn strt_can_grow_meta_p(meta: &[i64]) -> bool {
        (al_vec_ref(meta, sm_off_cap()) < sm_max_cap())
    }

    /// True iff appending need bytes will fit in slab (directly, via growth, or via compaction) within 256 MiB.
    pub fn strt_can_fit_slab_p(meta: &[i64], slab: &[u8], need: i64) -> bool {
        (
            (al_wrap((al_vec_ref(meta, sm_off_used()) + need)) <= slab.len()) ||
            (
                (al_wrap((al_vec_ref(meta, sm_off_used()) + need)) <= sm_max_slab()) ||
                (al_wrap((al_vec_ref(meta, sm_off_live()) + need)) <= sm_max_slab())
            )
        )
    }

    /// True iff allocating one new side large-value slot will succeed within the 8,388,608-entry cap.
    pub fn strt_can_alloc_big_p(meta: &[i64]) -> bool {
        ((al_vec_ref(meta, sm_off_bfree()) > 0) || (al_vec_ref(meta, sm_off_blen()) < sm_max_bigs()))
    }

    /// True when slot load drops to <= 12.5% (or empty) above initial floor, triggering hysteresis-safe meta shrink.
    pub fn strt_should_shrink_meta_p(meta: &[i64]) -> bool {
        let cap = al_vec_ref(meta, sm_off_cap());
        let icap = al_vec_ref(meta, sm_off_icap());
        let cnt = al_vec_ref(meta, sm_off_cnt());
        ((cap > icap) && ((cnt == 0) || ((cap >= 64) && (al_wrap((cnt << 3)) <= cap))))
    }

    /// Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
    pub fn strt_shrink_meta_target(meta: &[i64]) -> i64 {
        let icap = al_vec_ref(meta, sm_off_icap());
        let need = al_wrap((al_vec_ref(meta, sm_off_cnt()) << 2));
        let p = ets_pow2_cap((if (need < 16) { 16 } else { need }), sm_max_cap());
        if (p < icap) {
            icap
        } else {
            p
        }
    }

    /// True when live slab bytes fall to 0 or <= 25% of slab capacity above init-slab.
    pub fn strt_should_shrink_slab_p(meta: &[i64], slab: &[u8]) -> bool {
        let scap = slab.len();
        let isl = al_vec_ref(meta, sm_off_islab());
        let live = al_vec_ref(meta, sm_off_live());
        ((scap > isl) && ((live == 0) || ((scap >= 4096) && (al_wrap((live << 2)) <= scap))))
    }

    /// True when all side large values have been deleted and the backing vector holds > 32 empty slots.
    pub fn strt_should_reset_bigs_p(meta: &[i64], bigs: &[String]) -> bool {
        ((al_vec_ref(meta, sm_off_blive()) == 0) && (bigs.len() > 32))
    }

    /// Pack (h31, klen, vlen) for an inline (< 1024 B) value into a positive 59-bit slot tag.
    // local
    fn pack_inline_tag(h31: i64, klen: i64, vlen: i64) -> i64 {
        if (klen < sm_large()) {
            (al_wrap((h31 << 28)) | (al_wrap((klen << 14)) | vlen))
        } else {
            (al_wrap((h31 << 28)) | 268435455)
        }
    }

    /// Pack (h31, klen) for a side-arena (>= 1024 B) value into a positive 59-bit slot tag.
    // local
    fn pack_side_tag(h31: i64, klen: i64) -> i64 {
        let kt = (if (klen < sm_large()) { klen } else { sm_large() });
        (al_wrap((h31 << 28)) | (al_wrap((kt << 14)) | sm_side_val()))
    }

    /// True iff tag denotes a large key (>= 16383 B) with a u32 klen header in slab.
    // local
    fn tag_large_key_p(tag: i64) -> bool {
        (((tag >> 14) & sm_large()) == sm_large())
    }

    /// True iff tag denotes a value stored zero-copy in side bigs[vid].
    // local
    fn tag_side_val_p(tag: i64) -> bool {
        ((tag & sm_large()) == sm_side_val())
    }

    /// Extract 31-bit hash tag from slot tag.
    // local
    fn tag_h31(tag: i64) -> i64 {
        (tag >> 28)
    }

    /// Extract inline klen (valid when not tag-large-key-p).
    // local
    fn tag_klen(tag: i64) -> i64 {
        ((tag >> 14) & sm_large())
    }

    /// Extract inline vlen (valid when neither tag-large-key-p nor tag-side-val-p).
    // local
    fn tag_vlen(tag: i64) -> i64 {
        (tag & sm_large())
    }

    /// Total bytes required in slab for a (klen, vlen) entry (side values take only 4 B for u32 vid).
    pub fn strt_entry_need(klen: i64, vlen: i64) -> i64 {
        if (vlen >= strt_side_thresh()) {
            if (klen < sm_large()) {
                al_wrap((klen + 4))
            } else {
                al_wrap((8 + klen))
            }
        } else if (klen < sm_large()) {
            al_wrap((klen + vlen))
        } else {
            al_wrap((8 + al_wrap((klen + vlen))))
        }
    }

    /// Total bytes currently occupied in slab by slot s.
    pub fn strt_slot_entry_bytes(meta: &[i64], slab: &[u8], s: i64) -> i64 {
        let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
        let tag = al_vec_ref(meta, moff);
        let soff = al_vec_ref(meta, al_wrap((moff + 1)));
        if al_truthy(&(tag_side_val_p(tag))) {
            if al_truthy(&(tag_large_key_p(tag))) {
                al_wrap((8 + u8_vec_u32_at(slab, soff)))
            } else {
                al_wrap((tag_klen(tag) + 4))
            }
        } else if al_truthy(&(tag_large_key_p(tag))) {
            al_wrap((8 + al_wrap((u8_vec_u32_at(slab, soff) + u8_vec_u32_at(slab, al_wrap((soff + 4)))))))
        } else {
            al_wrap((tag_klen(tag) + tag_vlen(tag)))
        }
    }

    /// Return side-arena value index vid >= 0 for slot s, or -1 if slot s stores its value inline in slab.
    pub fn strt_slot_side_vid(meta: &[i64], slab: &[u8], s: i64) -> i64 {
        let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
        let tag = al_vec_ref(meta, moff);
        if (!al_truthy(&(tag_side_val_p(tag)))) {
            -1
        } else {
            let soff = al_vec_ref(meta, al_wrap((moff + 1)));
            if al_truthy(&(tag_large_key_p(tag))) {
                u8_vec_u32_at(slab, al_wrap((soff + 4)))
            } else {
                u8_vec_u32_at(slab, al_wrap((soff + tag_klen(tag))))
            }
        }
    }

    /// Materialize n bytes at slab[off..off+n) into an immutable str while borrowing slab (used for <1 KiB only).
    // local
    fn slab_read_str(slab: &[u8], off: i64, n: i64) -> String {
        if (n == 0) {
            ""
        } else if (n == 1) {
            bytes_byte(al_vec_ref(slab, off))
        } else if (n == 4) {
            bytes_u32(u8_vec_u32_at(slab, off))
        } else {
            bytes_from_tvec(al_vec_sub(slab, off, al_wrap((off + n))), 0, n)
        }
    }

    /// Tail-recursive 7-byte u56 chunk comparison for strings longer than 14 bytes.
    // local
    fn slab_eq_long(slab: &[u8], off: i64, s: String, i: i64, n: i64) -> bool {
        if (al_wrap((i + 7)) > n) {
            let tail_2 = al_wrap((n - 7));
            (u8_vec_u56_at(slab, al_wrap((off + tail_2))) == bytes_u56_at(s, tail_2))
        } else if (u8_vec_u56_at(slab, al_wrap((off + i))) == bytes_u56_at(s, i)) {
            slab_eq_long(slab, off, s, al_wrap((i + 7)), n)
        } else {
            None
        }
    }

    /// Zero-allocation inline byte comparison of slab[off..off+n) against str s of length n.
    // local
    fn slab_eq_str(slab: &[u8], off: i64, s: String, n: i64) -> bool {
        if (n == 0) {
            true
        } else if (n == 1) {
            (al_vec_ref(slab, off) == al_at(s, 0))
        } else if (n == 2) {
            (u8_vec_u16_at(slab, off) == bytes_u16_at(s, 0))
        } else if (n == 3) {
            (
                (u8_vec_u16_at(slab, off) == bytes_u16_at(s, 0)) &&
                (al_vec_ref(slab, al_wrap((off + 2))) == al_at(s, 2))
            )
        } else if (n <= 6) {
            let d = al_wrap((n - 4));
            (
                (u8_vec_u32_at(slab, off) == bytes_u32_at(s, 0)) &&
                (u8_vec_u32_at(slab, al_wrap((off + d))) == bytes_u32_at(s, d))
            )
        } else if (n == 7) {
            (u8_vec_u56_at(slab, off) == bytes_u56_at(s, 0))
        } else if (n <= 14) {
            let d = al_wrap((n - 7));
            (
                (u8_vec_u56_at(slab, off) == bytes_u56_at(s, 0)) &&
                (u8_vec_u56_at(slab, al_wrap((off + d))) == bytes_u56_at(s, d))
            )
        } else {
            slab_eq_long(slab, off, s, 0, n)
        }
    }

    /// Check whether occupied slot with (tag, soff) matches (key, klen, h31).
    // local
    fn slot_key_match_p(slab: &[u8], tag: i64, soff: i64, key: String, klen: i64, h31: i64) -> bool {
        if (!(tag_h31(tag) == h31)) {
            None
        } else if al_truthy(&(tag_large_key_p(tag))) {
            if (u8_vec_u32_at(slab, soff) == klen) {
                slab_eq_str(slab, al_wrap((soff + 8)), key, klen)
            } else {
                None
            }
        } else {
            (if (tag_klen(tag) == klen) { slab_eq_str(slab, soff, key, klen) } else { None })
        }
    }

    /// Linear probe for small key (klen < 16383): checks both h31 and klen in one integer compare.
    // local
    fn strt_probe_small(meta: &[i64], slab: &[u8], mask: i64, key: String, klen: i64, want_hk: i64, h31: i64, slot: i64) -> i64 {
        let moff = al_wrap((sm_off_slots() + al_wrap((slot << 1))));
        let tag = al_vec_ref(meta, moff);
        if (tag == 0) {
            al_wrap((-1 - slot))
        } else if (((tag >> 14) == want_hk) &&
            al_truthy(&(slab_eq_str(slab, al_vec_ref(meta, al_wrap((moff + 1))), key, klen)))) {
            slot
        } else {
            strt_probe_small(meta, slab, mask, key, klen, want_hk, h31, (al_wrap((slot + 1)) & mask))
        }
    }

    /// Linear probe for large key (klen >= 16383).
    // local
    fn strt_probe_large(meta: &[i64], slab: &[u8], mask: i64, key: String, klen: i64, h31: i64, slot: i64) -> i64 {
        let moff = al_wrap((sm_off_slots() + al_wrap((slot << 1))));
        let tag = al_vec_ref(meta, moff);
        if (tag == 0) {
            al_wrap((-1 - slot))
        } else if al_truthy(&(slot_key_match_p(slab, tag, al_vec_ref(meta, al_wrap((moff + 1))), key, klen, h31))) {
            slot
        } else {
            strt_probe_large(meta, slab, mask, key, klen, h31, (al_wrap((slot + 1)) & mask))
        }
    }

    /// Locate string key: returns slot >= 0 on hit, or -(empty_slot + 1) < 0 on miss.
    pub fn strt_find_slot(meta: &[i64], slab: &[u8], key: String, h31: i64) -> i64 {
        let mask = al_vec_ref(meta, sm_off_mask());
        let klen = key.len();
        if (klen < sm_large()) {
            strt_probe_small(meta, slab, mask, key, klen, (al_wrap((h31 << 14)) | klen), h31, (h31 & mask))
        } else {
            strt_probe_large(meta, slab, mask, key, klen, h31, (h31 & mask))
        }
    }

    /// Return the stored value at occupied slot s (zero-copy from bigs for >=1 KiB values).
    pub fn strt_slot_val_at(meta: &[i64], slab: &[u8], bigs: &[String], s: i64) -> String {
        let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
        let tag = al_vec_ref(meta, moff);
        let soff = al_vec_ref(meta, al_wrap((moff + 1)));
        if al_truthy(&(tag_side_val_p(tag))) {
            let vid = if al_truthy(&(tag_large_key_p(tag))) {
                u8_vec_u32_at(slab, al_wrap((soff + 4)))
            } else {
                u8_vec_u32_at(slab, al_wrap((soff + tag_klen(tag))))
            };
            al_vec_ref(bigs, vid)
        } else if al_truthy(&(tag_large_key_p(tag))) {
            let kl = u8_vec_u32_at(slab, soff);
            let vl = u8_vec_u32_at(slab, al_wrap((soff + 4)));
            slab_read_str(slab, al_wrap((al_wrap((soff + 8)) + kl)), vl)
        } else {
            slab_read_str(slab, al_wrap((soff + tag_klen(tag))), tag_vlen(tag))
        }
    }

    /// Lookup string key in O(1), returning stored value (zero-copy for >=1 KiB) or nil if absent.
    pub fn strt_get(meta: &[i64], slab: &[u8], bigs: &[String], key: String, h31: i64) -> Option<String> {
        let r = strt_find_slot(meta, slab, key, h31);
        if (r >= 0) {
            strt_slot_val_at(meta, slab, bigs, r)
        } else {
            None
        }
    }

    /// Return t iff string key is present.
    pub fn strt_has(meta: &[i64], slab: &[u8], key: String, h31: i64) -> bool {
        (strt_find_slot(meta, slab, key, h31) >= 0)
    }

    /// True iff updating occupied inline slot s with a small value (<1024 B) fits in place in slab.
    pub fn strt_slot_inplace_ok_p(meta: &[i64], s: i64, new_vlen: i64) -> bool {
        let tag = al_vec_ref(meta, al_wrap((sm_off_slots() + al_wrap((s << 1)))));
        (
            (!al_truthy(&(tag_large_key_p(tag)))) &&
            (
                (!al_truthy(&(tag_side_val_p(tag)))) &&
                ((new_vlen < strt_side_thresh()) && (new_vlen <= tag_vlen(tag)))
            )
        )
    }

    /// Overwrite an existing inline slot's value bytes in place in slab (0 bump advance).
    // !unique: slab: !u8-vec, -> !u8-vec
    pub fn strt_write_slab_val_inplace(meta: &[i64], slab: Vec<u8>, s: i64, val: String) -> Vec<u8> {
        let vl = val.len();
        if (vl == 0) {
            slab
        } else {
            let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
            let kl = tag_klen(al_vec_ref(meta, moff));
            let soff = al_vec_ref(meta, al_wrap((moff + 1)));
            u8_vec_copy_str(slab, al_wrap((soff + kl)), val)
        }
    }

    /// Update meta tag and live byte count after an in-place inline value overwrite at slot s.
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_meta_update_inplace(meta: Vec<i64>, s: i64, h31: i64, new_vlen: i64) -> Vec<i64> {
        let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
        let tag = al_vec_ref(meta, moff);
        let kl = tag_klen(tag);
        let old_vl = tag_vlen(tag);
        let live = al_vec_ref(meta, sm_off_live());
        let nt = pack_inline_tag(h31, kl, new_vlen);
        i64_vec_set(
            i64_vec_set(meta, moff, nt),
            sm_off_live(),
            al_wrap((live - al_wrap((old_vl - new_vlen))))
        )
    }

    /// True iff appending need bytes fits in slab without compaction or growth.
    pub fn strt_slab_fits_p(meta: &[i64], slab: &[u8], need: i64) -> bool {
        (al_wrap((al_vec_ref(meta, sm_off_used()) + need)) <= slab.len())
    }

    /// True iff compacting dead slab bytes (dead >= live or hitting 256 MiB) should run instead of growing.
    pub fn strt_slab_should_compact_p(meta: &[i64], slab: &[u8], need: i64) -> bool {
        let live = al_vec_ref(meta, sm_off_live());
        let used = al_vec_ref(meta, sm_off_used());
        (
            (al_wrap((live + need)) <= sm_max_slab()) &&
            ((al_wrap((used - live)) >= live) || (al_wrap((used + need)) > sm_max_slab()))
        )
    }

    /// Compute 64-byte-aligned slab capacity >= max(256, min-bytes), capped at 256 MiB.
    pub fn strt_slab_target_cap(min_bytes: i64) -> i64 {
        if (min_bytes > sm_max_slab()) {
            panic!("{}", "acr_ets_core: string shard slab capacity exceeded");
        } else {
            let a = align64((if (min_bytes < 256) { 256 } else { min_bytes }));
            if (a > sm_max_slab()) {
                sm_max_slab()
            } else {
                a
            }
        }
    }

    /// Compaction Pass 1: copy all live entries sequentially into fresh nslab while borrowing meta & old-slab.
    // local
    // !unique: nslab: !u8-vec, -> !u8-vec
    fn strt_compact_slab_loop(meta: &[i64], oslab: &[u8], nslab: Vec<u8>, s: i64, cap: i64, cur: i64) -> Vec<u8> {
        if (s >= cap) {
            nslab
        } else {
            let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
            let tag = al_vec_ref(meta, moff);
            if (tag == 0) {
                strt_compact_slab_loop(meta, oslab, nslab, al_wrap((s + 1)), cap, cur)
            } else {
                let soff = al_vec_ref(meta, al_wrap((moff + 1)));
                let eb = strt_slot_entry_bytes(meta, oslab, s);
                let ns1: Vec<u8> = (if (eb > 0) { u8_vec_copy(nslab, cur, oslab, soff, eb) } else { nslab }); // !unique
                strt_compact_slab_loop(meta, oslab, ns1, al_wrap((s + 1)), cap, al_wrap((cur + eb)))
            }
        }
    }

    /// Allocate and populate a compacted slab targeting ~1.25x (live + need) bytes (tight memory footprint).
    // !unique: -> !u8-vec
    pub fn strt_compact_slab(meta: &[i64], oslab: &[u8], need: i64) -> Vec<u8> {
        let live = al_vec_ref(meta, sm_off_live());
        let isl = al_vec_ref(meta, sm_off_islab());
        let req = al_wrap((live + need));
        let pad = al_wrap((req + (req >> 2)));
        let want = (if (pad < isl) { isl } else { pad });
        let tcap = strt_slab_target_cap((if (want > sm_max_slab()) { req } else { want }));
        strt_compact_slab_loop(meta, oslab, vec![0; (tcap) as usize], 0, al_vec_ref(meta, sm_off_cap()), 0)
    }

    /// Allocate and populate a shrunk slab targeting max(init-slab, ~1.5x live bytes) after mass deletes.
    // !unique: -> !u8-vec
    pub fn strt_shrink_slab(meta: &[i64], oslab: &[u8]) -> Vec<u8> {
        let live = al_vec_ref(meta, sm_off_live());
        let isl = al_vec_ref(meta, sm_off_islab());
        let want = al_wrap((live + (live >> 1)));
        let tcap = strt_slab_target_cap((if (want < isl) { isl } else { want }));
        strt_compact_slab_loop(meta, oslab, vec![0; (tcap) as usize], 0, al_vec_ref(meta, sm_off_cap()), 0)
    }

    /// Compaction Pass 2: rewrite each live slot's slab_off to match compacted layout and reset used=live.
    // local
    // !unique: meta: !i64-vec, -> !i64-vec
    fn strt_compact_meta_loop(meta: Vec<i64>, oslab: &[u8], s: i64, cap: i64, cur: i64) -> Vec<i64> {
        if (s >= cap) {
            i64_vec_set(i64_vec_set(meta, sm_off_used(), cur), sm_off_live(), cur)
        } else {
            let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
            let tag = al_vec_ref(meta, moff);
            if (tag == 0) {
                strt_compact_meta_loop(meta, oslab, al_wrap((s + 1)), cap, cur)
            } else {
                let eb = strt_slot_entry_bytes(&meta, oslab, s);
                strt_compact_meta_loop(i64_vec_set(meta, al_wrap((moff + 1)), cur), oslab, al_wrap((s + 1)), cap, al_wrap((cur + eb)))
            }
        }
    }

    /// Rewrite slot offsets in meta after strt-compact-slab or strt-shrink-slab while old slab is borrowed.
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_compact_meta(meta: Vec<i64>, oslab: &[u8]) -> Vec<i64> {
        let cap = al_vec_ref(meta, sm_off_cap());
        strt_compact_meta_loop(meta, oslab, 0, cap, 0)
    }

    /// Grow slab by ~1.5x (up to 256 MiB) and bulk-copy used bytes via u8-vec-copy.
    // !unique: -> !u8-vec
    pub fn strt_grow_slab(slab: &[u8], used: i64, need: i64) -> Vec<u8> {
        let scap = slab.len();
        let g15 = al_wrap((scap + (scap >> 1)));
        let req = al_wrap((used + need));
        let reqp = al_wrap((req + (req >> 3)));
        let want = (if (g15 > reqp) { g15 } else { reqp });
        let ncap = strt_slab_target_cap((if (want > sm_max_slab()) { req } else { want }));
        let ns: Vec<u8> = vec![0; (ncap) as usize]; // !unique
        if (used > 0) {
            u8_vec_copy(ns, 0, slab, 0, used)
        } else {
            ns
        }
    }

    /// Append inline (<1024 B val) (key, val) entry into slab at offset off.
    // !unique: slab: !u8-vec, -> !u8-vec
    pub fn strt_write_slab_entry(slab: Vec<u8>, off: i64, key: String, val: String) -> Vec<u8> {
        let kl = key.len();
        let vl = val.len();
        if (kl < sm_large()) {
            let s1: Vec<u8> = (if (kl > 0) { u8_vec_copy_str(slab, off, key) } else { slab }); // !unique
            if (vl > 0) {
                u8_vec_copy_str(s1, al_wrap((off + kl)), val)
            } else {
                s1
            }
        } else {
            let s0: Vec<u8> = u8_vec_set_u32(u8_vec_set_u32(slab, off, kl), al_wrap((off + 4)), vl); // !unique
            let s1: Vec<u8> = (if (kl > 0) { u8_vec_copy_str(s0, al_wrap((off + 8)), key) } else { s0 }); // !unique
            if (vl > 0) {
                u8_vec_copy_str(s1, al_wrap((al_wrap((off + 8)) + kl)), val)
            } else {
                s1
            }
        }
    }

    /// Append side-arena (>=1024 B val) entry ([key][u32 vid] or [u32 klen][u32 vid][key]) into slab at off.
    // !unique: slab: !u8-vec, -> !u8-vec
    pub fn strt_write_slab_side_entry(slab: Vec<u8>, off: i64, key: String, vid: i64) -> Vec<u8> {
        let kl = key.len();
        if (kl < sm_large()) {
            let s1: Vec<u8> = (if (kl > 0) { u8_vec_copy_str(slab, off, key) } else { slab }); // !unique
            u8_vec_set_u32(s1, al_wrap((off + kl)), vid)
        } else {
            let s0: Vec<u8> = u8_vec_set_u32(u8_vec_set_u32(slab, off, kl), al_wrap((off + 4)), vid); // !unique
            if (kl > 0) {
                u8_vec_copy_str(s0, al_wrap((off + 8)), key)
            } else {
                s0
            }
        }
    }

    /// Write inline-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_meta_write_slot(meta: Vec<i64>, s: i64, h31: i64, klen: i64, vlen: i64, new_off: i64, need: i64, old_bytes: i64, is_new: bool) -> Vec<i64> {
        let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
        let tag = pack_inline_tag(h31, klen, vlen);
        let cnt = al_vec_ref(meta, sm_off_cnt());
        let live = al_vec_ref(meta, sm_off_live());
        let m1: Vec<i64> = i64_vec_set(i64_vec_set(meta, moff, tag), al_wrap((moff + 1)), new_off); // !unique
        let m2: Vec<i64> = i64_vec_set(
            i64_vec_set(m1, sm_off_used(), al_wrap((new_off + need))),
            sm_off_live(),
            al_wrap((al_wrap((live - old_bytes)) + need))
        ); // !unique
        if al_truthy(&(is_new)) {
            i64_vec_set(m2, sm_off_cnt(), al_wrap((cnt + 1)))
        } else {
            m2
        }
    }

    /// Write side-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_meta_write_side_slot(meta: Vec<i64>, s: i64, h31: i64, klen: i64, new_off: i64, need: i64, old_bytes: i64, is_new: bool) -> Vec<i64> {
        let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
        let tag = pack_side_tag(h31, klen);
        let cnt = al_vec_ref(meta, sm_off_cnt());
        let live = al_vec_ref(meta, sm_off_live());
        let m1: Vec<i64> = i64_vec_set(i64_vec_set(meta, moff, tag), al_wrap((moff + 1)), new_off); // !unique
        let m2: Vec<i64> = i64_vec_set(
            i64_vec_set(m1, sm_off_used(), al_wrap((new_off + need))),
            sm_off_live(),
            al_wrap((al_wrap((live - old_bytes)) + need))
        ); // !unique
        if al_truthy(&(is_new)) {
            i64_vec_set(m2, sm_off_cnt(), al_wrap((cnt + 1)))
        } else {
            m2
        }
    }

    /// Update meta counters when allocating one side large-value slot (from bfree if non-empty, else bump).
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_meta_alloc_big(meta: Vec<i64>, from_free: bool) -> Vec<i64> {
        let blive = al_vec_ref(meta, sm_off_blive());
        if al_truthy(&(from_free)) {
            let bf = al_vec_ref(meta, sm_off_bfree());
            i64_vec_set(
                i64_vec_set(meta, sm_off_bfree(), al_wrap((bf - 1))),
                sm_off_blive(),
                al_wrap((blive + 1))
            )
        } else {
            let blen = al_vec_ref(meta, sm_off_blen());
            i64_vec_set(
                i64_vec_set(meta, sm_off_blen(), al_wrap((blen + 1))),
                sm_off_blive(),
                al_wrap((blive + 1))
            )
        }
    }

    /// Update meta counters when freeing one side large-value slot onto bfree.
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_meta_free_big(meta: Vec<i64>) -> Vec<i64> {
        let bf = al_vec_ref(meta, sm_off_bfree());
        let blive = al_vec_ref(meta, sm_off_blive());
        i64_vec_set(
            i64_vec_set(meta, sm_off_bfree(), al_wrap((bf + 1))),
            sm_off_blive(),
            (if (blive > 0) { al_wrap((blive - 1)) } else { 0 })
        )
    }

    /// Reset side-arena bump/freelist counters after reclaiming an empty bigs vector.
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_meta_reset_bigs(meta: Vec<i64>) -> Vec<i64> {
        i64_vec_set(i64_vec_set(meta, sm_off_blen(), 0), sm_off_bfree(), 0)
    }

    /// Copy [i..n) entries from src string vector into fresh dst string vector.
    // local
    // !unique: dst: (!vec str), -> (!vec str)
    fn copy_str_vec(src: &[String], dst: Vec<String>, i: i64, n: i64) -> Vec<String> {
        if (i >= n) {
            dst
        } else {
            copy_str_vec(src, vec_set(dst, i, al_vec_ref(src, i)), al_wrap((i + 1)), n)
        }
    }

    /// Grow side bigs vector by ~1.5x (min 16, max 8,388,608) while preserving indices.
    // !unique: -> (!vec str)
    pub fn strt_grow_bigs(bigs: &[String]) -> Vec<String> {
        let ocap = bigs.len();
        let g15 = (if (ocap < 16) { 16 } else { al_wrap((ocap + (ocap >> 1))) });
        let ncap = (if (g15 > sm_max_bigs()) { sm_max_bigs() } else { g15 });
        copy_str_vec(bigs, vec![""; (ncap) as usize], 0, ocap)
    }

    /// Copy [i..n) entries from src i32-vec into fresh dst i32-vec.
    // local
    // !unique: dst: !i32-vec, -> !i32-vec
    fn copy_i32_vec(src: &[i32], dst: Vec<i32>, i: i64, n: i64) -> Vec<i32> {
        if (i >= n) {
            dst
        } else {
            copy_i32_vec(src, i32_vec_set(dst, i, al_vec_ref(src, i)), al_wrap((i + 1)), n)
        }
    }

    /// Grow bfree i32-vec to match ncap (matching bigs capacity so freeing never overflows bfree).
    // !unique: -> !i32-vec
    pub fn strt_grow_bfree(bfree: &[i32], bfree_len: i64, ncap: i64) -> Vec<i32> {
        copy_i32_vec(bfree, vec![0; (ncap) as usize], 0, bfree_len)
    }

    /// Rehash one (tag, soff) slot into an empty bucket of resized meta dst.
    // local
    // !unique: dst: !i64-vec, -> !i64-vec
    fn strt_rehash_put(dst: Vec<i64>, tag: i64, soff: i64, slot: i64, nmask: i64) -> Vec<i64> {
        let moff = al_wrap((sm_off_slots() + al_wrap((slot << 1))));
        if (al_vec_ref(dst, moff) == 0) {
            i64_vec_set(i64_vec_set(dst, moff, tag), al_wrap((moff + 1)), soff)
        } else {
            strt_rehash_put(dst, tag, soff, (al_wrap((slot + 1)) & nmask), nmask)
        }
    }

    /// Single-pass meta resize loop: rehashes directly from stored h31 without touching slab.
    // local
    // !unique: dst: !i64-vec, -> !i64-vec
    fn strt_meta_resize_loop(old: &[i64], dst: Vec<i64>, i: i64, ocap: i64, nmask: i64) -> Vec<i64> {
        if (i >= ocap) {
            dst
        } else {
            let moff = al_wrap((sm_off_slots() + al_wrap((i << 1))));
            let tag = al_vec_ref(old, moff);
            if (tag == 0) {
                strt_meta_resize_loop(old, dst, al_wrap((i + 1)), ocap, nmask)
            } else {
                let soff = al_vec_ref(old, al_wrap((moff + 1)));
                strt_meta_resize_loop(old, strt_rehash_put(dst, tag, soff, (tag_h31(tag) & nmask), nmask), al_wrap((i + 1)), ocap, nmask)
            }
        }
    }

    /// Allocate a string metadata table of capacity ncap and rehash all entries in one pass (preserving headers).
    // !unique: -> !i64-vec
    pub fn strt_meta_resize_copy(old: &[i64], ncap: i64) -> Vec<i64> {
        if (ncap > sm_max_cap()) {
            panic!("{}", "acr_ets_core: string shard capacity exceeded");
        } else {
            let ocap = al_vec_ref(old, sm_off_cap());
            let nmask = al_wrap((ncap - 1));
            let d0: Vec<i64> = vec![0; (al_wrap((sm_off_slots() + al_wrap((ncap << 1))))) as usize]; // !unique
            let d1: Vec<i64> = i64_vec_set(
                i64_vec_set(i64_vec_set(d0, sm_off_cap(), ncap), sm_off_mask(), nmask),
                sm_off_cnt(),
                al_vec_ref(old, sm_off_cnt())
            ); // !unique
            let d2: Vec<i64> = i64_vec_set(
                i64_vec_set(
                    i64_vec_set(d1, sm_off_used(), al_vec_ref(old, sm_off_used())),
                    sm_off_live(),
                    al_vec_ref(old, sm_off_live())
                ),
                sm_off_blen(),
                al_vec_ref(old, sm_off_blen())
            ); // !unique
            let d3: Vec<i64> = i64_vec_set(
                i64_vec_set(
                    i64_vec_set(d2, sm_off_blive(), al_vec_ref(old, sm_off_blive())),
                    sm_off_seed(),
                    al_vec_ref(old, sm_off_seed())
                ),
                sm_off_bfree(),
                al_vec_ref(old, sm_off_bfree())
            ); // !unique
            let d4: Vec<i64> = i64_vec_set(
                i64_vec_set(d3, sm_off_icap(), al_vec_ref(old, sm_off_icap())),
                sm_off_islab(),
                al_vec_ref(old, sm_off_islab())
            ); // !unique
            strt_meta_resize_loop(old, d4, 0, ocap, nmask)
        }
    }

    /// Allocate a 2x-capacity string metadata table and rehash all entries in one pass.
    // !unique: -> !i64-vec
    pub fn strt_meta_grow_copy(old: &[i64]) -> Vec<i64> {
        let ocap = al_vec_ref(old, sm_off_cap());
        if (ocap >= sm_max_cap()) {
            panic!("{}", "acr_ets_core: string shard capacity exceeded");
        } else {
            strt_meta_resize_copy(old, al_wrap((ocap << 1)))
        }
    }

    /// Find the exact slot in resized nmeta carrying (tag, soff) by probing from (tag-h31 & nmask).
    // local
    fn strt_find_by_soff(nmeta: &[i64], tag: i64, soff: i64, slot: i64, nmask: i64) -> i64 {
        let moff = al_wrap((sm_off_slots() + al_wrap((slot << 1))));
        let nt = al_vec_ref(nmeta, moff);
        if (nt == 0) {
            -1
        } else if ((nt == tag) && (al_vec_ref(nmeta, al_wrap((moff + 1))) == soff)) {
            slot
        } else {
            strt_find_by_soff(nmeta, tag, soff, (al_wrap((slot + 1)) & nmask), nmask)
        }
    }

    /// Remap TTL node back-index array from old meta slots to resized nmeta slots.
    // !unique: ntn: !i32-vec, -> !i32-vec
    pub fn strt_remap_tnodes(old: &[i64], nmeta: &[i64], otn: &[i32], ntn: Vec<i32>, i: i64, ocap: i64) -> Vec<i32> {
        if (i >= ocap) {
            ntn
        } else {
            let nid = al_vec_ref(otn, i);
            if (nid < 0) {
                strt_remap_tnodes(old, nmeta, otn, ntn, al_wrap((i + 1)), ocap)
            } else {
                let moff = al_wrap((sm_off_slots() + al_wrap((i << 1))));
                let tag = al_vec_ref(old, moff);
                let soff = al_vec_ref(old, al_wrap((moff + 1)));
                let nmask = al_vec_ref(nmeta, sm_off_mask());
                let ns = strt_find_by_soff(nmeta, tag, soff, (tag_h31(tag) & nmask), nmask);
                strt_remap_tnodes(old, nmeta, otn, (if (ns >= 0) { i32_vec_set(ntn, ns, nid) } else { ntn }), al_wrap((i + 1)), ocap)
            }
        }
    }

    /// Remap timing-wheel ht-slot back-pointers from old meta slots to resized nmeta slots.
    // !unique: w: !i64-vec, -> !i64-vec
    pub fn strt_remap_wheel(old: &[i64], nmeta: &[i64], otn: &[i32], w: Vec<i64>, i: i64, ocap: i64) -> Vec<i64> {
        if (i >= ocap) {
            w
        } else {
            let nid = al_vec_ref(otn, i);
            if (nid < 0) {
                strt_remap_wheel(old, nmeta, otn, w, al_wrap((i + 1)), ocap)
            } else {
                let moff = al_wrap((sm_off_slots() + al_wrap((i << 1))));
                let tag = al_vec_ref(old, moff);
                let soff = al_vec_ref(old, al_wrap((moff + 1)));
                let nmask = al_vec_ref(nmeta, sm_off_mask());
                let ns = strt_find_by_soff(nmeta, tag, soff, (tag_h31(tag) & nmask), nmask);
                strt_remap_wheel(old, nmeta, otn, (if (ns >= 0) { wh::wheel_set_ht(w, nid, ns) } else { w }), al_wrap((i + 1)), ocap)
            }
        }
    }

    /// Backward-shift Pass 1 (TTL active): update wheel ht-slot back-pointers using unmodified meta.
    // local
    // !unique: w: !i64-vec, -> !i64-vec
    fn strt_sh_wh_loop(meta: &[i64], tn: &[i32], w: Vec<i64>, mask: i64, hole: i64, cur: i64) -> Vec<i64> {
        let tag = al_vec_ref(meta, al_wrap((sm_off_slots() + al_wrap((cur << 1)))));
        if (tag == 0) {
            w
        } else if al_truthy(&(shift_needed_p(hole, cur, (tag_h31(tag) & mask), mask))) {
            let nid = al_vec_ref(tn, cur);
            let w1: Vec<i64> = (if (nid >= 0) { wh::wheel_set_ht(w, nid, hole) } else { w }); // !unique
            strt_sh_wh_loop(meta, tn, w1, mask, cur, (al_wrap((cur + 1)) & mask))
        } else {
            strt_sh_wh_loop(meta, tn, w, mask, hole, (al_wrap((cur + 1)) & mask))
        }
    }

    /// Update timing-wheel ht-slot back-pointers prior to deleting slot hole from string meta.
    // !unique: w: !i64-vec, -> !i64-vec
    pub fn strt_shift_wheel(meta: &[i64], tn: &[i32], w: Vec<i64>, hole: i64) -> Vec<i64> {
        let mask = al_vec_ref(meta, sm_off_mask());
        strt_sh_wh_loop(meta, tn, w, mask, hole, (al_wrap((hole + 1)) & mask))
    }

    /// Backward-shift Pass 2 (TTL active): shift tnodes entries and clear vacated tail to -1.
    // local
    // !unique: tn: !i32-vec, -> !i32-vec
    fn strt_sh_tn_loop(meta: &[i64], tn: Vec<i32>, mask: i64, hole: i64, cur: i64) -> Vec<i32> {
        let tag = al_vec_ref(meta, al_wrap((sm_off_slots() + al_wrap((cur << 1)))));
        if (tag == 0) {
            i32_vec_set(tn, hole, -1)
        } else if al_truthy(&(shift_needed_p(hole, cur, (tag_h31(tag) & mask), mask))) {
            let nid = al_vec_ref(tn, cur);
            strt_sh_tn_loop(meta, i32_vec_set(tn, hole, nid), mask, cur, (al_wrap((cur + 1)) & mask))
        } else {
            strt_sh_tn_loop(meta, tn, mask, hole, (al_wrap((cur + 1)) & mask))
        }
    }

    /// Shift TTL node index side array prior to deleting slot hole from string meta.
    // !unique: tn: !i32-vec, -> !i32-vec
    pub fn strt_shift_tnodes(meta: &[i64], tn: Vec<i32>, hole: i64) -> Vec<i32> {
        let mask = al_vec_ref(meta, sm_off_mask());
        strt_sh_tn_loop(meta, tn, mask, hole, (al_wrap((hole + 1)) & mask))
    }

    /// Backward-shift Pass 3: shift [tag, slab_off] slots in meta and zero vacated tail (0 tombstones).
    // local
    // !unique: meta: !i64-vec, -> !i64-vec
    fn strt_sh_meta_loop(meta: Vec<i64>, mask: i64, hole: i64, cur: i64) -> Vec<i64> {
        let coff = al_wrap((sm_off_slots() + al_wrap((cur << 1))));
        let tag = al_vec_ref(meta, coff);
        if (tag == 0) {
            let hoff = al_wrap((sm_off_slots() + al_wrap((hole << 1))));
            i64_vec_set(i64_vec_set(meta, hoff, 0), al_wrap((hoff + 1)), 0)
        } else if al_truthy(&(shift_needed_p(hole, cur, (tag_h31(tag) & mask), mask))) {
            let soff = al_vec_ref(meta, al_wrap((coff + 1)));
            let hoff = al_wrap((sm_off_slots() + al_wrap((hole << 1))));
            let m1: Vec<i64> = i64_vec_set(i64_vec_set(meta, hoff, tag), al_wrap((hoff + 1)), soff); // !unique
            strt_sh_meta_loop(m1, mask, cur, (al_wrap((cur + 1)) & mask))
        } else {
            strt_sh_meta_loop(meta, mask, hole, (al_wrap((cur + 1)) & mask))
        }
    }

    /// Delete occupied string slot hole via backward-shift and decrement cnt and slab-live.
    // !unique: meta: !i64-vec, -> !i64-vec
    pub fn strt_del_slot(meta: Vec<i64>, slab: &[u8], hole: i64) -> Vec<i64> {
        let eb = strt_slot_entry_bytes(&meta, slab, hole);
        let mask = al_vec_ref(meta, sm_off_mask());
        let cnt = al_vec_ref(meta, sm_off_cnt());
        let live = al_vec_ref(meta, sm_off_live());
        let m1: Vec<i64> = strt_sh_meta_loop(meta, mask, hole, (al_wrap((hole + 1)) & mask)); // !unique
        i64_vec_set(
            i64_vec_set(m1, sm_off_cnt(), (if (cnt > 0) { al_wrap((cnt - 1)) } else { 0 })),
            sm_off_live(),
            (if (live > eb) { al_wrap((live - eb)) } else { 0 })
        )
    }

    /// Materialize the stored key string at occupied slot s.
    // local
    fn strt_slot_key_at(meta: &[i64], slab: &[u8], s: i64) -> String {
        let moff = al_wrap((sm_off_slots() + al_wrap((s << 1))));
        let tag = al_vec_ref(meta, moff);
        let soff = al_vec_ref(meta, al_wrap((moff + 1)));
        if al_truthy(&(tag_large_key_p(tag))) {
            slab_read_str(slab, al_wrap((soff + 8)), u8_vec_u32_at(slab, soff))
        } else {
            slab_read_str(slab, soff, tag_klen(tag))
        }
    }

    /// Collect all live string keys in descending slot order (O(cap), no sort or reverse).
    // local
    fn strt_keys_loop(meta: &[i64], slab: &[u8], i: i64, acc: Vec<String>) -> Vec<String> {
        if (i < 0) {
            acc
        } else if (al_vec_ref(meta, al_wrap((sm_off_slots() + al_wrap((i << 1))))) == 0) {
            strt_keys_loop(meta, slab, al_wrap((i - 1)), acc)
        } else {
            strt_keys_loop(meta, slab, al_wrap((i - 1)), cons(strt_slot_key_at(meta, slab, i), acc))
        }
    }

    /// Return all live string keys currently stored in the hybrid table.
    pub fn strt_keys(meta: &[i64], slab: &[u8]) -> Vec<String> {
        strt_keys_loop(meta, slab, al_wrap((al_vec_ref(meta, sm_off_cap()) - 1)), None)
    }

    /// Read all present keys from a batch list into (key . val) pairs using the table's HashDoS seed.
    pub fn strt_read_many(meta: &[i64], slab: &[u8], bigs: &[String], keys: Vec<String>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if keys.is_none() {
            acc
        } else {
            let k = head(keys);
            let v = strt_get(meta, slab, bigs, k, hash_str31(hash_str60_seeded(k, strt_seed(meta))));
            strt_read_many(meta, slab, bigs, tail(keys), (if v.is_none() { acc } else { cons(cons(k, v), acc) }))
        }
    }

}

