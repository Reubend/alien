// [Alien pure view (rust) | 107 fns, 8 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_crdt {
    // export: gcounter, pncounter, lwwregister, orset, mventry, mvregister, crdtval, crdtgcounter, crdtpncounter, crdtlww, crdtorset, crdtmvreg, gcounter-new, gcounter-inc, gcounter-value, gcounter-merge, gcounter-encode, gcounter-decode, pncounter-new, pncounter-inc, pncounter-dec, pncounter-value, pncounter-merge, pncounter-encode, pncounter-decode, lww-new, lww-set, lww-get, lww-ts, lww-replica, lww-merge, lww-encode, lww-decode, orset-new, orset-add, orset-remove, orset-contains, orset-elements, orset-merge, orset-encode, orset-decode, mvreg-new, mvreg-set, mvreg-get, mvreg-merge, mvreg-encode, mvreg-decode, crdt-tag-rank, crdt-same-variant, crdt-merge, crdt-encode, crdt-decode, crdt-fx-cap, crdt-mv-max-entries

    /// Grow-only counter mapping replica id to its non-negative local count.
    pub struct GCounter {
        pub counts: HashMap<String, i64>,
    }

    pub fn make_gcounter(counts: HashMap<String, i64>) -> GCounter {
        GCounter { counts }
    }

    /// Positive-negative counter represented as a pair of grow-only counters.
    pub struct PNCounter {
        pub pos: GCounter,
        pub neg: GCounter,
    }

    pub fn make_pncounter(pos: GCounter, neg: GCounter) -> PNCounter {
        PNCounter { pos, neg }
    }

    /// Last-write-wins register carrying a string value, timestamp, and replica id.
    pub struct LWWRegister {
        pub val: String,
        pub ts: i64,
        pub replica: String,
    }

    pub fn make_lwwregister(val: String, ts: i64, replica: String) -> LWWRegister {
        LWWRegister { val, ts, replica }
    }

    /// Observed-remove add-wins set: per-element dot sets, tombstoned dots, and per-replica dot clocks.
    pub struct ORSet {
        pub adds: HashMap<String, HashMap<String, bool>>,
        pub tombstones: HashMap<String, bool>,
        pub clocks: HashMap<String, i64>,
    }

    pub fn make_orset(adds: HashMap<String, HashMap<String, bool>>, tombstones: HashMap<String, bool>, clocks: HashMap<String, i64>) -> ORSet {
        ORSet { adds, tombstones, clocks }
    }

    /// Single causally-tagged value entry inside a multi-value register.
    pub struct MVEntry {
        pub vc: HashMap<String, i64>,
        pub val: String,
    }

    pub fn make_mventry(vc: HashMap<String, i64>, val: String) -> MVEntry {
        MVEntry { vc, val }
    }

    /// Multi-value register holding all mutually concurrent (vector-clock, value) entries.
    pub struct MVRegister {
        pub entries: Vec<MVEntry>,
    }

    pub fn make_mvregister(entries: Vec<MVEntry>) -> MVRegister {
        MVRegister { entries }
    }

    /// Tagged CRDT envelope for uniform wire transport and SWIM anti-entropy gossip.
    #[derive(Debug, Clone, PartialEq)]
    pub enum CrdtVal {
        CrdtGCounter(GCounter),
        CrdtPNCounter(PNCounter),
        CrdtLWW(LWWRegister),
        CrdtORSet(ORSet),
        CrdtMVReg(MVRegister),
    }

    /// Compare two strings bytewise starting at index i; returns t iff a < b.
    // local
    fn str_lt_at(a: String, b: String, i: i64, la: i64, lb: i64) -> bool {
        if ((i == la) && (i == lb)) {
            None
        } else if (i == la) {
            true
        } else if (i == lb) {
            None
        } else {
            let ba = al_at(a, i);
            let bb = al_at(b, i);
            if (ba < bb) {
                true
            } else if (ba > bb) {
                None
            } else {
                str_lt_at(a, b, al_wrap((i + 1)), la, lb)
            }
        }
    }

    /// Strict lexicographic bytewise less-than on strings.
    // local
    fn str_lt(a: String, b: String) -> bool {
        str_lt_at(a, b, 0, a.len(), b.len())
    }

    /// Return the maximum of two fixnums.
    // local
    fn fx_max(a: i64, b: i64) -> i64 {
        if (a > b) {
            a
        } else {
            b
        }
    }

    /// Largest non-negative 61-bit fixnum: every counter, clock, seq and wire integer is bounded by it.
    pub fn crdt_fx_cap() -> i64 {
        1152921504606846975
    }

    /// Maximum number of concurrent MV-Register entries admitted from the wire (bounds quadratic merge work).
    pub fn crdt_mv_max_entries() -> i64 {
        1024
    }

    /// Maximum total vector-clock components across all entries of one wire MV-Register (bounds O(N^2 * K) DoS).
    // local
    fn crdt_mv_max_vc_entries() -> i64 {
        65536
    }

    /// Saturating addition of two non-negative fixnums, clamped at crdt-fx-cap instead of wrapping negative.
    // local
    fn sat_add(a: i64, b: i64) -> i64 {
        if (b > al_wrap((crdt_fx_cap() - a))) {
            crdt_fx_cap()
        } else {
            al_wrap((a + b))
        }
    }

    /// Reverse-append a list of strings onto a tail list.
    // local
    fn rev_append_str(xs: Vec<String>, tail_2: Vec<String>) -> Vec<String> {
        if xs.is_none() {
            tail_2
        } else {
            rev_append_str(tail(xs), cons(head(xs), tail_2))
        }
    }

    /// Merge two ascending lists of strings in O(n) time and O(1) stack.
    // local
    fn merge_str_lists(a: Vec<String>, b: Vec<String>, acc: Vec<String>) -> Vec<String> {
        if a.is_none() {
            rev_append_str(acc, b)
        } else if b.is_none() {
            rev_append_str(acc, a)
        } else if al_truthy(&(str_lt(head(b), head(a)))) {
            merge_str_lists(a, tail(b), cons(head(b), acc))
        } else {
            merge_str_lists(tail(a), b, cons(head(a), acc))
        }
    }

    /// Wrap each string in a singleton run for bottom-up merge sort.
    // local
    fn msort_str_init(xs: Vec<String>, acc: Vec<Vec<String>>) -> Vec<Vec<String>> {
        if xs.is_none() {
            acc
        } else {
            msort_str_init(tail(xs), cons(vec![head(xs)], acc))
        }
    }

    /// Perform one pairwise merge pass over sorted string runs.
    // local
    fn msort_str_pass(runs: Vec<Vec<String>>, acc: Vec<Vec<String>>) -> Vec<Vec<String>> {
        if runs.is_none() {
            acc
        } else if tail(runs).is_none() {
            cons(head(runs), acc)
        } else {
            msort_str_pass(tail(tail(runs)), cons(merge_str_lists(head(runs), head(tail(runs)), None), acc))
        }
    }

    /// Repeatedly merge string runs until a single sorted list remains.
    // local
    fn msort_str_all(runs: Vec<Vec<String>>) -> Vec<String> {
        if runs.is_none() {
            None
        } else if tail(runs).is_none() {
            head(runs)
        } else {
            msort_str_all(msort_str_pass(runs, None))
        }
    }

    /// Sort a list of strings in ascending bytewise order.
    // local
    fn sort_strings(xs: Vec<String>) -> Vec<String> {
        msort_str_all(msort_str_init(xs, None))
    }

    /// Join a reversed list of string chunks into one string in O(N) total time via bytes-concat.
    // local
    fn join_chunks(chunks: Vec<String>, acc: String) -> String {
        if (acc.len() == 0) {
            bytes_concat(reverse(chunks))
        } else {
            bytes_concat(reverse(cons(acc, chunks)))
        }
    }

    /// Pointwise maximum merge of keys from ks in src into dst (keeping only positive entries).
    // local
    fn merge_i64_map_keys(ks: Vec<String>, src: HashMap<String, i64>, dst: HashMap<String, i64>) -> HashMap<String, i64> {
        if ks.is_none() {
            dst
        } else {
            let k = head(ks);
            let sv = al_map_get_or(src, k, 0);
            let dv = al_map_get_or(dst, k, 0);
            let mv = fx_max(sv, dv);
            merge_i64_map_keys(tail(ks), src, (if (mv > 0) { map_put(dst, k, mv) } else { dst }))
        }
    }

    /// Pointwise maximum of two non-negative (map str i64) maps.
    // local
    fn merge_i64_maps(a: HashMap<String, i64>, b: HashMap<String, i64>) -> HashMap<String, i64> {
        merge_i64_map_keys(map_keys(b), b, merge_i64_map_keys(map_keys(a), a, HashMap::new()))
    }

    /// Union keys ks into a (map str bool) set.
    // local
    fn union_bool_keys(ks: Vec<String>, dst: HashMap<String, bool>) -> HashMap<String, bool> {
        if ks.is_none() {
            dst
        } else {
            union_bool_keys(tail(ks), map_put(dst, head(ks), true))
        }
    }

    /// Union two (map str bool) sets.
    // local
    fn union_bool_maps(a: HashMap<String, bool>, b: HashMap<String, bool>) -> HashMap<String, bool> {
        union_bool_keys(map_keys(b), union_bool_keys(map_keys(a), HashMap::new()))
    }

    /// Create an empty grow-only counter with zero count for all replicas.
    pub fn gcounter_new() -> GCounter {
        make_gcounter(HashMap::new())
    }

    /// Increment replica's counter slot by delta, saturating at crdt-fx-cap (non-positive deltas are ignored).
    pub fn gcounter_inc(gc: GCounter, replica: String, delta: i64) -> GCounter {
        if (delta <= 0) {
            gc
        } else {
            let m = gcounter_counts(gc);
            let cur = al_map_get_or(m, replica, 0);
            make_gcounter(map_put(m, replica, sat_add(cur, delta)))
        }
    }

    /// Saturating sum of all values in a counter map over its key list.
    // local
    fn sum_counts_loop(ks: Vec<String>, m: HashMap<String, i64>, acc: i64) -> i64 {
        if ks.is_none() {
            acc
        } else {
            sum_counts_loop(tail(ks), m, sat_add(acc, al_map_get_or(m, head(ks), 0)))
        }
    }

    /// Return the total value of a grow-only counter across all replicas (saturating at crdt-fx-cap).
    pub fn gcounter_value(gc: GCounter) -> i64 {
        let m = gcounter_counts(gc);
        sum_counts_loop(map_keys(m), m, 0)
    }

    /// Semilattice join of two grow-only counters via pointwise maximum.
    pub fn gcounter_merge(a: GCounter, b: GCounter) -> GCounter {
        make_gcounter(merge_i64_maps(gcounter_counts(a), gcounter_counts(b)))
    }

    /// Create an empty positive-negative counter with value 0.
    pub fn pncounter_new() -> PNCounter {
        make_pncounter(gcounter_new(), gcounter_new())
    }

    /// Increment replica's positive counter by delta (non-positive deltas are ignored).
    pub fn pncounter_inc(pn: PNCounter, replica: String, delta: i64) -> PNCounter {
        make_pncounter(gcounter_inc(pncounter_pos(pn), replica, delta), pncounter_neg(pn))
    }

    /// Increment replica's negative counter by delta (non-positive deltas are ignored).
    pub fn pncounter_dec(pn: PNCounter, replica: String, delta: i64) -> PNCounter {
        make_pncounter(pncounter_pos(pn), gcounter_inc(pncounter_neg(pn), replica, delta))
    }

    /// Return the signed net value (pos - neg) of a PN-Counter.
    pub fn pncounter_value(pn: PNCounter) -> i64 {
        al_wrap((gcounter_value(pncounter_pos(pn)) - gcounter_value(pncounter_neg(pn))))
    }

    /// Semilattice join of two PN-Counters by merging pos and neg G-Counters independently.
    pub fn pncounter_merge(a: PNCounter, b: PNCounter) -> PNCounter {
        make_pncounter(
            gcounter_merge(pncounter_pos(a), pncounter_pos(b)),
            gcounter_merge(pncounter_neg(a), pncounter_neg(b))
        )
    }

    /// Create a new LWW-Register with initial value, timestamp, and replica id.
    pub fn lww_new(val: String, ts: i64, replica: String) -> LWWRegister {
        make_lwwregister(val, ts, replica)
    }

    /// Strict total order on LWWRegister: (ts, replica, val) lexicographically.
    // local
    fn lww_lt(a: LWWRegister, b: LWWRegister) -> bool {
        let ta = lwwregister_ts(a);
        let tb = lwwregister_ts(b);
        if (ta < tb) {
            true
        } else if (ta > tb) {
            None
        } else {
            let ra = lwwregister_replica(a);
            let rb = lwwregister_replica(b);
            if al_truthy(&(str_lt(ra, rb))) {
                true
            } else if al_truthy(&(str_lt(rb, ra))) {
                None
            } else {
                str_lt(lwwregister_val(a), lwwregister_val(b))
            }
        }
    }

    /// Semilattice join of two LWW-Registers using deterministic (ts, replica, val) ordering.
    pub fn lww_merge(a: LWWRegister, b: LWWRegister) -> LWWRegister {
        if al_truthy(&(lww_lt(a, b))) {
            b
        } else {
            a
        }
    }

    /// Monotonically update an LWW-Register by merging with a candidate (val, ts, replica) write.
    pub fn lww_set(reg: LWWRegister, val: String, ts: i64, replica: String) -> LWWRegister {
        lww_merge(reg, make_lwwregister(val, ts, replica))
    }

    /// Read the current string value stored in an LWW-Register.
    pub fn lww_get(reg: LWWRegister) -> String {
        lwwregister_val(reg)
    }

    /// Read the winning timestamp stored in an LWW-Register.
    pub fn lww_ts(reg: LWWRegister) -> i64 {
        lwwregister_ts(reg)
    }

    /// Read the winning replica id stored in an LWW-Register.
    pub fn lww_replica(reg: LWWRegister) -> String {
        lwwregister_replica(reg)
    }

    /// Create an empty observed-remove set.
    pub fn orset_new() -> ORSet {
        make_orset(HashMap::new(), HashMap::new(), HashMap::new())
    }

    /// Format a collision-free length-prefixed dot tag "(replica, seq)".
    // local
    fn make_dot(replica: String, seq: i64) -> String {
        concat(replica.len().to_string(), ":", replica, ":", seq.to_string())
    }

    /// Add elem to the OR-Set from replica, minting a fresh (replica, clocks[replica] + 1) dot.
    /// The decoder guarantees every dot is <= its replica clock, so the minted dot is fresh; a
    /// replica whose clock reached crdt-fx-cap cannot mint and the state is returned unchanged.
    pub fn orset_add(s: ORSet, replica: String, elem: String) -> ORSet {
        let clocks = orset_clocks(s);
        let cur_seq = al_map_get_or(clocks, replica, 0);
        if (cur_seq >= crdt_fx_cap()) {
            s
        } else {
            let next_seq = al_wrap((1 + cur_seq));
            let dot = make_dot(replica, next_seq);
            let adds = orset_adds(s);
            let cur_dots = al_map_get_or(adds, elem, HashMap::new());
            let new_dots = map_put(cur_dots, dot, true);
            make_orset(map_put(adds, elem, new_dots), orset_tombstones(s), map_put(clocks, replica, next_seq))
        }
    }

    /// Remove elem from the OR-Set by tombstoning all currently observed dots of elem.
    pub fn orset_remove(s: ORSet, elem: String) -> ORSet {
        let adds = orset_adds(s);
        if adds.contains_key(elem) {
            let edots = adds.get(elem);
            let new_tombs = union_bool_maps(orset_tombstones(s), edots);
            make_orset(adds, new_tombs, orset_clocks(s))
        } else {
            s
        }
    }

    /// Return t iff at least one dot in ds is absent from tombstones.
    // local
    fn any_live_dot(ds: Vec<String>, tombs: HashMap<String, bool>) -> bool {
        if ds.is_none() {
            None
        } else if (!tombs.contains_key(head(ds))) {
            true
        } else {
            any_live_dot(tail(ds), tombs)
        }
    }

    /// Return t iff elem is currently present (has at least one non-tombstoned dot).
    pub fn orset_contains(s: ORSet, elem: String) -> bool {
        let adds = orset_adds(s);
        if adds.contains_key(elem) {
            any_live_dot(map_keys(adds.get(elem)), orset_tombstones(s))
        } else {
            None
        }
    }

    /// Collect all elements in ks that have at least one live dot.
    // local
    fn collect_live_elems(ks: Vec<String>, adds: HashMap<String, HashMap<String, bool>>, tombs: HashMap<String, bool>, acc: Vec<String>) -> Vec<String> {
        if ks.is_none() {
            acc
        } else {
            let e = head(ks);
            let edots = adds.get(e);
            collect_live_elems(tail(ks), adds, tombs, (if al_truthy(&(any_live_dot(map_keys(edots), tombs))) { cons(e, acc) } else { acc }))
        }
    }

    /// Return the sorted list of all elements currently present in the OR-Set.
    pub fn orset_elements(s: ORSet) -> Vec<String> {
        let adds = orset_adds(s);
        sort_strings(collect_live_elems(map_keys(adds), adds, orset_tombstones(s), None))
    }

    /// Merge per-element dot sets from src into dst over keys ks.
    // local
    fn merge_adds_keys(ks: Vec<String>, src: HashMap<String, HashMap<String, bool>>, dst: HashMap<String, HashMap<String, bool>>) -> HashMap<String, HashMap<String, bool>> {
        if ks.is_none() {
            dst
        } else {
            let k = head(ks);
            let sdots = src.get(k);
            let ndots = if dst.contains_key(k) {
                union_bool_maps(dst.get(k), sdots)
            } else {
                union_bool_maps(sdots, HashMap::new())
            };
            merge_adds_keys(tail(ks), src, map_put(dst, k, ndots))
        }
    }

    /// Semilattice join of two OR-Sets: union of adds, union of tombstones, pointwise max of clocks.
    pub fn orset_merge(a: ORSet, b: ORSet) -> ORSet {
        let adds1 = merge_adds_keys(map_keys(orset_adds(a)), orset_adds(a), HashMap::new());
        let adds2 = merge_adds_keys(map_keys(orset_adds(b)), orset_adds(b), adds1);
        let tombs = union_bool_maps(orset_tombstones(a), orset_tombstones(b));
        let clocks = merge_i64_maps(orset_clocks(a), orset_clocks(b));
        make_orset(adds2, tombs, clocks)
    }

    /// Create an empty multi-value register with no concurrent values.
    pub fn mvreg_new() -> MVRegister {
        make_mvregister(None)
    }

    /// Compute the pointwise maximum vector clock across all entries in xs.
    // local
    fn vc_lub_entries(xs: Vec<MVEntry>, acc: HashMap<String, i64>) -> HashMap<String, i64> {
        if xs.is_none() {
            acc
        } else {
            vc_lub_entries(tail(xs), merge_i64_maps(acc, mventry_vc(head(xs))))
        }
    }

    /// Write val from replica, advancing the least upper bound of all observed vector clocks.
    /// A replica whose clock component reached crdt-fx-cap cannot advance; the register is returned unchanged.
    pub fn mvreg_set(reg: MVRegister, replica: String, val: String) -> MVRegister {
        let lub = vc_lub_entries(mvregister_entries(reg), HashMap::new());
        let cur_c = al_map_get_or(lub, replica, 0);
        if (cur_c >= crdt_fx_cap()) {
            reg
        } else {
            make_mvregister(vec![make_mventry(map_put(lub, replica, al_wrap((1 + cur_c))), val)])
        }
    }

    /// Extract the list of values from MVEntry records.
    // local
    fn mv_extract_vals(xs: Vec<MVEntry>, acc: Vec<String>) -> Vec<String> {
        if xs.is_none() {
            acc
        } else {
            mv_extract_vals(tail(xs), cons(mventry_val(head(xs)), acc))
        }
    }

    /// Return the sorted list of all currently concurrent values in the MV-Register.
    pub fn mvreg_get(reg: MVRegister) -> Vec<String> {
        sort_strings(mv_extract_vals(mvregister_entries(reg), None))
    }

    /// Precomputed canonical key and positive vector-clock summary for one MVEntry during normalization.
    pub struct MVPrep {
        pub key: String,
        pub entry: MVEntry,
        pub vc: HashMap<String, i64>,
        pub pairs: Vec<(String, i64)>,
        pub cnt: i64,
        pub sum: i64,
        pub pk: String,
        pub pv: i64,
    }

    pub fn make_mvprep(key: String, entry: MVEntry, vc: HashMap<String, i64>, pairs: Vec<(String, i64)>, cnt: i64, sum: i64, pk: String, pv: i64) -> MVPrep {
        MVPrep { key, entry, vc, pairs, cnt, sum, pk, pv }
    }

    /// Single-pass scan over sorted vector-clock keys building the canonical key string, positive (k . v) pairs,
    /// positive count, saturating sum, and peak component (pk, pv) for O(1) non-domination rejection.
    // local
    fn prep_vc_loop(ks: Vec<String>, vc: HashMap<String, i64>, chunks: Vec<String>, pairs: Vec<(String, i64)>, cnt: i64, sum_2: i64, pk: String, pv: i64) -> (String, Vec<(String, i64)>, i64, i64, String, i64) {
        if ks.is_none() {
            (join_chunks(chunks, ""), pairs, cnt, sum_2, pk, pv)
        } else {
            let k = head(ks);
            let v = al_map_get_or(vc, k, 0);
            let chunk = concat(k.len().to_string(), ":", k, "=", v.to_string(), ";");
            if (v > 0) {
                let better = (v > pv);
                prep_vc_loop(tail(ks), vc, cons(chunk, chunks), cons(cons(k, v), pairs), al_wrap((cnt + 1)), sat_add(sum_2, v), (if al_truthy(&(better)) { k } else { pk }), (if al_truthy(&(better)) { v } else { pv }))
            } else {
                prep_vc_loop(tail(ks), vc, cons(chunk, chunks), pairs, cnt, sum_2, pk, pv)
            }
        }
    }

    /// Precompute canonical key and vector-clock summary for one MVEntry once before sorting and filtering.
    // local
    fn prep_mventry(e: MVEntry) -> MVPrep {
        let vc = mventry_vc(e);
        let v = mventry_val(e);
        let (cks, pairs, cnt, sum_2, pk, pv): (String, Vec<(String, i64)>, i64, i64, String, i64) = prep_vc_loop(sort_strings(map_keys(vc)), vc, None, None, 0, 0, "", 0);
        make_mvprep(
            concat(cks.len().to_string(), ":", cks, v.len().to_string(), ":", v),
            e,
            vc,
            pairs,
            cnt,
            sum_2,
            pk,
            pv
        )
    }

    /// Return t iff every positive (k . v) pair in ps has v <= b[k] (zero map-keys allocation).
    // local
    fn prep_vc_leq(ps: Vec<(String, i64)>, b: HashMap<String, i64>) -> bool {
        if ps.is_none() {
            true
        } else if (tail(head(ps)) > al_map_get_or(b, head(head(ps)), 0)) {
            None
        } else {
            prep_vc_leq(tail(ps), b)
        }
    }

    /// Return t iff prepared entry a is strictly causally dominated by prepared entry b.
    // local
    fn prep_vc_lt(a: MVPrep, b: MVPrep) -> bool {
        let sa = mvprep_sum(a);
        let sb = mvprep_sum(b);
        let pv = mvprep_pv(a);
        if (mvprep_cnt(a) > mvprep_cnt(b)) {
            None
        } else if (sa > sb) {
            None
        } else if ((sa == sb) && (sb < crdt_fx_cap())) {
            None
        } else if ((pv > 0) && (pv > al_map_get_or(mvprep_vc(b), mvprep_pk(a), 0))) {
            None
        } else if (!(al_truthy(&(prep_vc_leq(mvprep_pairs(a), mvprep_vc(b)))))) {
            None
        } else if (sa < sb) {
            true
        } else {
            (!(al_truthy(&(prep_vc_leq(mvprep_pairs(b), mvprep_vc(a))))))
        }
    }

    /// Return t iff prepared entry p is strictly dominated by any entry in all.
    // local
    fn prep_dominated(p: MVPrep, all: Vec<MVPrep>) -> bool {
        if all.is_none() {
            None
        } else if al_truthy(&(prep_vc_lt(p, head(all)))) {
            true
        } else {
            prep_dominated(p, tail(all))
        }
    }

    /// Filter prepared entries xs, keeping only entries not strictly dominated by any entry in all.
    // local
    fn filter_maximal_prep(xs: Vec<MVPrep>, all: Vec<MVPrep>, acc: Vec<MVEntry>) -> Vec<MVEntry> {
        if xs.is_none() {
            acc
        } else {
            let p = head(xs);
            filter_maximal_prep(tail(xs), all, (if al_truthy(&(prep_dominated(p, all))) { acc } else { cons(mvprep_entry(p), acc) }))
        }
    }

    /// Reverse-append MVEntry list onto tail.
    // local
    fn rev_append_mv(xs: Vec<MVEntry>, tail_2: Vec<MVEntry>) -> Vec<MVEntry> {
        if xs.is_none() {
            tail_2
        } else {
            rev_append_mv(tail(xs), cons(head(xs), tail_2))
        }
    }

    /// Reverse-append MVPrep list onto tail.
    // local
    fn rev_append_prep(xs: Vec<MVPrep>, tail_2: Vec<MVPrep>) -> Vec<MVPrep> {
        if xs.is_none() {
            tail_2
        } else {
            rev_append_prep(tail(xs), cons(head(xs), tail_2))
        }
    }

    /// Append two MVEntry lists in O(1) stack via two tail-recursive reverse-appends.
    // local
    fn append_mventries(a: Vec<MVEntry>, b: Vec<MVEntry>) -> Vec<MVEntry> {
        rev_append_mv(rev_append_mv(a, None), b)
    }

    /// Merge two ascending MVPrep lists using precomputed canonical keys (zero key recomputation).
    // local
    fn merge_prep_lists(a: Vec<MVPrep>, b: Vec<MVPrep>, acc: Vec<MVPrep>) -> Vec<MVPrep> {
        if a.is_none() {
            rev_append_prep(acc, b)
        } else if b.is_none() {
            rev_append_prep(acc, a)
        } else if al_truthy(&(str_lt(mvprep_key(head(b)), mvprep_key(head(a))))) {
            merge_prep_lists(a, tail(b), cons(head(b), acc))
        } else {
            merge_prep_lists(tail(a), b, cons(head(a), acc))
        }
    }

    /// Wrap each prepared MVEntry in a singleton run for bottom-up merge sort.
    // local
    fn msort_prep_init(xs: Vec<MVEntry>, acc: Vec<Vec<MVPrep>>) -> Vec<Vec<MVPrep>> {
        if xs.is_none() {
            acc
        } else {
            msort_prep_init(tail(xs), cons(vec![prep_mventry(head(xs))], acc))
        }
    }

    /// Perform one pairwise merge pass over sorted MVPrep runs.
    // local
    fn msort_prep_pass(runs: Vec<Vec<MVPrep>>, acc: Vec<Vec<MVPrep>>) -> Vec<Vec<MVPrep>> {
        if runs.is_none() {
            acc
        } else if tail(runs).is_none() {
            cons(head(runs), acc)
        } else {
            msort_prep_pass(tail(tail(runs)), cons(merge_prep_lists(head(runs), head(tail(runs)), None), acc))
        }
    }

    /// Repeatedly merge MVPrep runs until one sorted list remains.
    // local
    fn msort_prep_all(runs: Vec<Vec<MVPrep>>) -> Vec<MVPrep> {
        if runs.is_none() {
            None
        } else if tail(runs).is_none() {
            head(runs)
        } else {
            msort_prep_all(msort_prep_pass(runs, None))
        }
    }

    /// Deduplicate adjacent equal precomputed keys in a sorted MVPrep list.
    // local
    fn dedup_sorted_prep(xs: Vec<MVPrep>, prev_key: Option<String>, acc: Vec<MVPrep>) -> Vec<MVPrep> {
        if xs.is_none() {
            rev_append_prep(acc, None)
        } else {
            let p = head(xs);
            let k = mvprep_key(p);
            if ((!prev_key.is_none()) && (k == prev_key)) {
                dedup_sorted_prep(tail(xs), prev_key, acc)
            } else {
                dedup_sorted_prep(tail(xs), k, cons(p, acc))
            }
        }
    }

    /// Canonical MV entry set: precompute keys/summaries once, sort, deduplicate, and keep maximal entries.
    // local
    fn mv_normalize(xs: Vec<MVEntry>) -> Vec<MVEntry> {
        if (xs.is_none() || tail(xs).is_none()) {
            xs
        } else {
            let sorted = msort_prep_all(msort_prep_init(xs, None));
            let uniq = dedup_sorted_prep(sorted, None, None);
            let maxed = filter_maximal_prep(uniq, uniq, None);
            rev_append_mv(maxed, None)
        }
    }

    /// Semilattice join of two MV-Registers: maximal undominated (vc, val) entries, sorted and deduplicated.
    pub fn mvreg_merge(a: MVRegister, b: MVRegister) -> MVRegister {
        make_mvregister(mv_normalize(append_mventries(mvregister_entries(a), mvregister_entries(b))))
    }

    /// Encode a string with length prefix "<len>:<bytes>".
    // local
    fn enc_str(s: String) -> String {
        concat(s.len().to_string(), ":", s)
    }

    /// Encode a signed fixnum terminated by ";".
    // local
    fn enc_i64(n: i64) -> String {
        concat(n.to_string(), ";")
    }

    /// Parse canonical unsigned decimal digits from pos up to byte delim (-1 means end of string),
    /// rejecting empty input, leading zeros, and any value above crdt-fx-cap before it can overflow.
    // local
    fn dec_uint_until(s: String, pos: i64, n: i64, delim: i64, acc: i64, ndig: i64) -> Option<(i64, i64)> {
        if (pos >= n) {
            if ((delim == -1) && (ndig > 0)) {
                cons(acc, pos)
            } else {
                None
            }
        } else {
            let b = al_at(s, pos);
            if (b == delim) {
                if (ndig > 0) {
                    cons(acc, al_wrap((pos + 1)))
                } else {
                    None
                }
            } else if ((b >= 48) && (b <= 57)) {
                let d = al_wrap((b - 48));
                if ((ndig == 1) && (acc == 0)) {
                    None
                } else if (acc > al_wrap(al_div(al_wrap((crdt_fx_cap() - d)), 10))) {
                    None
                } else {
                    dec_uint_until(s, al_wrap((pos + 1)), n, delim, al_wrap((al_wrap((acc * 10)) + d)), al_wrap((ndig + 1)))
                }
            } else {
                None
            }
        }
    }

    /// Decode a ";"-terminated canonical signed integer in [-cap, cap] starting at pos ("-0" is rejected).
    // local
    fn dec_i64(s: String, pos: i64) -> Option<(i64, i64)> {
        let n = s.len();
        if (pos >= n) {
            None
        } else if (al_at(s, pos) == 45) {
            let r = dec_uint_until(s, al_wrap((pos + 1)), n, 59, 0, 0);
            if (r.is_none() || (head(r) == 0)) {
                None
            } else {
                cons(al_wrap((0 - head(r))), tail(r))
            }
        } else {
            dec_uint_until(s, pos, n, 59, 0, 0)
        }
    }

    /// Decode a ";"-terminated element count, rejecting counts larger than the bytes remaining after it.
    // local
    fn dec_count(s: String, pos: i64) -> Option<(i64, i64)> {
        let r = dec_uint_until(s, pos, s.len(), 59, 0, 0);
        if (r.is_none() || (head(r) > al_wrap((s.len() - tail(r))))) {
            None
        } else {
            r
        }
    }

    /// Decode a length-prefixed string "<len>:<bytes>" starting at pos, bounds-checked without overflow.
    // local
    fn dec_str(s: String, pos: i64) -> Option<(String, i64)> {
        let n = s.len();
        let lr = dec_uint_until(s, pos, n, 58, 0, 0);
        if lr.is_none() {
            None
        } else {
            let slen = head(lr);
            let start = tail(lr);
            if (slen > al_wrap((n - start))) {
                None
            } else {
                cons(
                    (&s[start..al_wrap((start + slen))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    al_wrap((start + slen))
                )
            }
        }
    }

    /// Return t iff key k may follow prev in a canonical strictly ascending (duplicate-free) key sequence.
    // local
    fn key_follows(prev: Option<String>, k: String) -> bool {
        (if prev.is_none() { true } else { str_lt(prev, k) })
    }

    /// Encode sorted keys of a (map str i64) into chunks.
    // local
    fn enc_i64_map_loop(ks: Vec<String>, m: HashMap<String, i64>, acc: Vec<String>) -> Vec<String> {
        if ks.is_none() {
            acc
        } else {
            let k = head(ks);
            enc_i64_map_loop(tail(ks), m, cons(enc_i64(al_map_get_or(m, k, 0)), cons(enc_str(k), acc)))
        }
    }

    /// Encode a (map str i64) deterministically with count prefix.
    // local
    fn enc_i64_map(m: HashMap<String, i64>) -> String {
        let ks = sort_strings(map_keys(m));
        let chunks = enc_i64_map_loop(ks, m, vec![enc_i64(ks.len())]);
        join_chunks(chunks, "")
    }

    /// Decode rem entries of a canonical (map str i64): strictly ascending keys, values in [1, cap].
    // local
    fn dec_i64_map_loop(s: String, pos: i64, rem: i64, prev: Option<String>, acc: HashMap<String, i64>) -> Option<(HashMap<String, i64>, i64)> {
        if (rem == 0) {
            cons(acc, pos)
        } else {
            let kr = dec_str(s, pos);
            if (kr.is_none() || (!(al_truthy(&(key_follows(prev, head(kr))))))) {
                None
            } else {
                let vr = dec_i64(s, tail(kr));
                if (vr.is_none() || (head(vr) <= 0)) {
                    None
                } else {
                    dec_i64_map_loop(s, tail(vr), al_wrap((rem - 1)), head(kr), map_put(acc, head(kr), head(vr)))
                }
            }
        }
    }

    /// Decode a count-prefixed canonical positive (map str i64) starting at pos.
    // local
    fn dec_i64_map(s: String, pos: i64) -> Option<(HashMap<String, i64>, i64)> {
        let cr = dec_count(s, pos);
        if cr.is_none() {
            None
        } else {
            dec_i64_map_loop(s, tail(cr), head(cr), None, HashMap::new())
        }
    }

    /// Encode sorted keys of a (map str bool) set into chunks.
    // local
    fn enc_bool_map_loop(ks: Vec<String>, acc: Vec<String>) -> Vec<String> {
        if ks.is_none() {
            acc
        } else {
            enc_bool_map_loop(tail(ks), cons(enc_str(head(ks)), acc))
        }
    }

    /// Encode a (map str bool) set deterministically with count prefix.
    // local
    fn enc_bool_map(m: HashMap<String, bool>) -> String {
        let ks = sort_strings(map_keys(m));
        let chunks = enc_bool_map_loop(ks, vec![enc_i64(ks.len())]);
        join_chunks(chunks, "")
    }

    /// Decode rem strictly ascending keys of a (map str bool) set starting at pos.
    // local
    fn dec_bool_map_loop(s: String, pos: i64, rem: i64, prev: Option<String>, acc: HashMap<String, bool>) -> Option<(HashMap<String, bool>, i64)> {
        if (rem == 0) {
            cons(acc, pos)
        } else {
            let kr = dec_str(s, pos);
            if (kr.is_none() || (!(al_truthy(&(key_follows(prev, head(kr))))))) {
                None
            } else {
                dec_bool_map_loop(s, tail(kr), al_wrap((rem - 1)), head(kr), map_put(acc, head(kr), true))
            }
        }
    }

    /// Decode a count-prefixed canonical (map str bool) set starting at pos.
    // local
    fn dec_bool_map(s: String, pos: i64) -> Option<(HashMap<String, bool>, i64)> {
        let cr = dec_count(s, pos);
        if cr.is_none() {
            None
        } else {
            dec_bool_map_loop(s, tail(cr), head(cr), None, HashMap::new())
        }
    }

    /// Check whether wire string s begins with 4-byte magic prefix tag.
    // local
    fn has_magic(s: String, tag: String) -> bool {
        (
            (s.len() >= 4) &&
            ((&s[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == tag)
        )
    }

    /// Encode a GCounter to a canonical wire string.
    pub fn gcounter_encode(gc: GCounter) -> String {
        concat("GC1;", enc_i64_map(gcounter_counts(gc)))
    }

    /// Decode a GCounter from a wire string, returning nil on malformed or non-canonical input.
    pub fn gcounter_decode(s: String) -> Option<GCounter> {
        if (!(al_truthy(&(has_magic(s, "GC1;"))))) {
            None
        } else {
            let r = dec_i64_map(s, 4);
            if ((!r.is_none()) && (tail(r) == s.len())) {
                make_gcounter(head(r))
            } else {
                None
            }
        }
    }

    /// Encode a PNCounter to a canonical wire string.
    pub fn pncounter_encode(pn: PNCounter) -> String {
        concat("PN1;", enc_i64_map(gcounter_counts(pncounter_pos(pn))), enc_i64_map(gcounter_counts(pncounter_neg(pn))))
    }

    /// Decode a PNCounter from a wire string, returning nil on malformed or non-canonical input.
    pub fn pncounter_decode(s: String) -> Option<PNCounter> {
        if (!(al_truthy(&(has_magic(s, "PN1;"))))) {
            None
        } else {
            let r1 = dec_i64_map(s, 4);
            if r1.is_none() {
                None
            } else {
                let r2 = dec_i64_map(s, tail(r1));
                if ((!r2.is_none()) && (tail(r2) == s.len())) {
                    make_pncounter(make_gcounter(head(r1)), make_gcounter(head(r2)))
                } else {
                    None
                }
            }
        }
    }

    /// Encode an LWWRegister to a canonical wire string.
    pub fn lww_encode(reg: LWWRegister) -> String {
        concat("LW1;", enc_str(lwwregister_val(reg)), enc_i64(lwwregister_ts(reg)), enc_str(lwwregister_replica(reg)))
    }

    /// Decode an LWWRegister from a wire string, returning nil on malformed or out-of-range input.
    pub fn lww_decode(s: String) -> Option<LWWRegister> {
        if (!(al_truthy(&(has_magic(s, "LW1;"))))) {
            None
        } else {
            let vr = dec_str(s, 4);
            if vr.is_none() {
                None
            } else {
                let tr = dec_i64(s, tail(vr));
                if tr.is_none() {
                    None
                } else {
                    let rr = dec_str(s, tail(tr));
                    if ((!rr.is_none()) && (tail(rr) == s.len())) {
                        make_lwwregister(head(vr), head(tr), head(rr))
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Encode sorted element->dots entries of an ORSet into chunks.
    // local
    fn enc_orset_adds_loop(ks: Vec<String>, adds: HashMap<String, HashMap<String, bool>>, acc: Vec<String>) -> Vec<String> {
        if ks.is_none() {
            acc
        } else {
            let k = head(ks);
            enc_orset_adds_loop(tail(ks), adds, cons(enc_bool_map(adds.get(k)), cons(enc_str(k), acc)))
        }
    }

    /// Encode an ORSet to a canonical wire string.
    pub fn orset_encode(os: ORSet) -> String {
        let adds = orset_adds(os);
        let ks = sort_strings(map_keys(adds));
        let chunks = enc_orset_adds_loop(ks, adds, vec![enc_i64(ks.len()), "OR1;"]);
        concat(join_chunks(chunks, ""), enc_bool_map(orset_tombstones(os)), enc_i64_map(orset_clocks(os)))
    }

    /// Decode rem element->dots entries (strictly ascending elements, non-empty dot sets) starting at pos.
    // local
    fn dec_orset_adds_loop(s: String, pos: i64, rem: i64, prev: Option<String>, acc: HashMap<String, HashMap<String, bool>>) -> Option<(HashMap<String, HashMap<String, bool>>, i64)> {
        if (rem == 0) {
            cons(acc, pos)
        } else {
            let kr = dec_str(s, pos);
            if (kr.is_none() || (!(al_truthy(&(key_follows(prev, head(kr))))))) {
                None
            } else {
                let dr = dec_bool_map(s, tail(kr));
                if (dr.is_none() || map_keys(head(dr)).is_none()) {
                    None
                } else {
                    dec_orset_adds_loop(s, tail(dr), al_wrap((rem - 1)), head(kr), map_put(acc, head(kr), head(dr)))
                }
            }
        }
    }

    /// Parse a canonical dot "<len>:<replica>:<seq>" into (replica . seq) with seq in [1, cap], or nil.
    // local
    fn parse_dot(d: String) -> Option<(String, i64)> {
        let n = d.len();
        let rr = dec_str(d, 0);
        if (rr.is_none() || (tail(rr) >= n) || (!(al_at(d, tail(rr)) == 58))) {
            None
        } else {
            let sr = dec_uint_until(d, al_wrap((tail(rr) + 1)), n, -1, 0, 0);
            if (sr.is_none() || (head(sr) <= 0)) {
                None
            } else {
                cons(head(rr), head(sr))
            }
        }
    }

    /// Validate one element's dots (canonical, seq <= clocks[replica], not owned by another element),
    /// returning the extended set of owned dots or nil on the first violation.
    // local
    fn check_dots(ds: Vec<String>, clocks: HashMap<String, i64>, seen: HashMap<String, bool>) -> Option<HashMap<String, bool>> {
        if ds.is_none() {
            seen
        } else {
            let d = head(ds);
            let pd = parse_dot(d);
            if pd.is_none() {
                None
            } else if (tail(pd) > al_map_get_or(clocks, head(pd), 0)) {
                None
            } else if seen.contains_key(d) {
                None
            } else {
                check_dots(tail(ds), clocks, map_put(seen, d, true))
            }
        }
    }

    /// Validate the dot sets of every element in ks, returning all owned dots or nil on violation.
    // local
    fn check_elem_dots(ks: Vec<String>, adds: HashMap<String, HashMap<String, bool>>, clocks: HashMap<String, i64>, seen: HashMap<String, bool>) -> Option<HashMap<String, bool>> {
        if ks.is_none() {
            seen
        } else {
            let r = check_dots(map_keys(adds.get(head(ks))), clocks, seen);
            if r.is_none() {
                None
            } else {
                check_elem_dots(tail(ks), adds, clocks, r)
            }
        }
    }

    /// Return t iff every key in ks is present in the set m.
    // local
    fn all_keys_in(ks: Vec<String>, m: HashMap<String, bool>) -> bool {
        if ks.is_none() {
            true
        } else if (!m.contains_key(head(ks))) {
            None
        } else {
            all_keys_in(tail(ks), m)
        }
    }

    /// ORSet clock invariant: dots are canonical, owned by one element, covered by clocks (so orset-add
    /// always mints a fresh dot), and every tombstone is an observed dot.
    // local
    fn orset_wire_valid(adds: HashMap<String, HashMap<String, bool>>, tombs: HashMap<String, bool>, clocks: HashMap<String, i64>) -> bool {
        let seen = check_elem_dots(map_keys(adds), adds, clocks, HashMap::new());
        (if (!seen.is_none()) { all_keys_in(map_keys(tombs), seen) } else { None })
    }

    /// Decode an ORSet from a wire string, returning nil on malformed input or a clock-invariant violation.
    pub fn orset_decode(s: String) -> Option<ORSet> {
        if (!(al_truthy(&(has_magic(s, "OR1;"))))) {
            None
        } else {
            let cr = dec_count(s, 4);
            if cr.is_none() {
                None
            } else {
                let ar = dec_orset_adds_loop(s, tail(cr), head(cr), None, HashMap::new());
                if ar.is_none() {
                    None
                } else {
                    let tr = dec_bool_map(s, tail(ar));
                    if tr.is_none() {
                        None
                    } else {
                        let clr = dec_i64_map(s, tail(tr));
                        if ((!clr.is_none()) &&
                            (tail(clr) == s.len()) &&
                            al_truthy(&(orset_wire_valid(head(ar), head(tr), head(clr))))) {
                            make_orset(head(ar), head(tr), head(clr))
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }

    /// Encode MVEntry list into chunks.
    // local
    fn enc_mv_entries_loop(xs: Vec<MVEntry>, acc: Vec<String>) -> Vec<String> {
        if xs.is_none() {
            acc
        } else {
            let e = head(xs);
            enc_mv_entries_loop(tail(xs), cons(enc_str(mventry_val(e)), cons(enc_i64_map(mventry_vc(e)), acc)))
        }
    }

    /// Encode an MVRegister to a canonical wire string.
    pub fn mvreg_encode(mv: MVRegister) -> String {
        let xs = mvregister_entries(mv);
        let chunks = enc_mv_entries_loop(xs, vec![enc_i64(xs.len()), "MV1;"]);
        join_chunks(chunks, "")
    }

    /// Decode rem MVEntry items (each with a non-empty positive vector clock) under total vc-budget starting at pos.
    // local
    fn dec_mv_entries_loop(s: String, pos: i64, rem: i64, vc_budget: i64, acc: Vec<MVEntry>) -> Option<(Vec<MVEntry>, i64)> {
        if (rem == 0) {
            cons(acc, pos)
        } else {
            let cr = dec_count(s, pos);
            if (cr.is_none() || (head(cr) <= 0) || (head(cr) > vc_budget)) {
                None
            } else {
                let vcr = dec_i64_map_loop(s, tail(cr), head(cr), None, HashMap::new());
                if vcr.is_none() {
                    None
                } else {
                    let vr = dec_str(s, tail(vcr));
                    if vr.is_none() {
                        None
                    } else {
                        dec_mv_entries_loop(s, tail(vr), al_wrap((rem - 1)), al_wrap((vc_budget - head(cr))), cons(make_mventry(head(vcr), head(vr)), acc))
                    }
                }
            }
        }
    }

    /// Decode an MVRegister (at most crdt-mv-max-entries entries and crdt-mv-max-vc-entries total VC components),
    /// normalizing to the canonical maximal antichain so decoded states merge associatively and idempotently.
    pub fn mvreg_decode(s: String) -> Option<MVRegister> {
        if (!(al_truthy(&(has_magic(s, "MV1;"))))) {
            None
        } else {
            let cr = dec_count(s, 4);
            if (cr.is_none() || (head(cr) > crdt_mv_max_entries())) {
                None
            } else {
                let er = dec_mv_entries_loop(s, tail(cr), head(cr), crdt_mv_max_vc_entries(), None);
                if ((!er.is_none()) && (tail(er) == s.len())) {
                    make_mvregister(mv_normalize(head(er)))
                } else {
                    None
                }
            }
        }
    }

    /// Deterministic variant rank (GCounter < PNCounter < LWW < ORSet < MVReg) used to totally order
    /// mismatched CrdtVal variants so crdt-merge stays commutative, associative and idempotent.
    pub fn crdt_tag_rank(v: CrdtVal) -> i64 {
        match v {
            acr_crdt::CrdtVal::CrdtGCounter(_) => {
                0
            }
            acr_crdt::CrdtVal::CrdtPNCounter(_) => {
                1
            }
            acr_crdt::CrdtVal::CrdtLWW(_) => {
                2
            }
            acr_crdt::CrdtVal::CrdtORSet(_) => {
                3
            }
            acr_crdt::CrdtVal::CrdtMVReg(_) => {
                4
            }
        }
    }

    /// Return t iff a and b carry the same CrdtVal variant (so an update is a compatible merge).
    pub fn crdt_same_variant(a: CrdtVal, b: CrdtVal) -> bool {
        (crdt_tag_rank(a) == crdt_tag_rank(b))
    }

    /// Generate a typed join arm per variant; an unexpected second tag keeps the original state.
    // macro
    pub fn crdt_join_variants(a: Val, b: Val, variants: Val) -> Val {
        let arms = (|self_, xs| {
            if xs.is_none() {
                None
            } else {
                let row = head(xs);
                let tag = head(row);
                let join = head(tail(row));
                cons(
                    vec![vec![tag, sym("left")], vec![sym("match"), b, vec![vec![tag, sym("right")], vec![tag, vec![join, sym("left"), sym("right")]]], vec![sym("_"), a]]],
                    self_(self_, tail(xs))
                )
            }
        });
        vec![sym("match"), a, unquote_splicing(arms(arms, variants))]
    }

    /// Merge two states of the same variant with that variant's semilattice join.
    // local
    fn crdt_merge_same(a: CrdtVal, b: CrdtVal) -> CrdtVal {
        crdt_join_variants(a, b, acr_crdt::CrdtVal::CrdtGCounter(gcounter_merge), acr_crdt::CrdtVal::CrdtPNCounter(pncounter_merge), acr_crdt::CrdtVal::CrdtLWW(lww_merge), acr_crdt::CrdtVal::CrdtORSet(orset_merge), acr_crdt::CrdtVal::CrdtMVReg(mvreg_merge))
    }

    /// Join two tagged CrdtVal states as an ordinal sum: same variants merge, otherwise the higher
    /// crdt-tag-rank variant wins, so merge(a, b) == merge(b, a) and every gossip key converges.
    pub fn crdt_merge(a: CrdtVal, b: CrdtVal) -> CrdtVal {
        let ra = crdt_tag_rank(a);
        let rb = crdt_tag_rank(b);
        if (ra < rb) {
            b
        } else if (ra > rb) {
            a
        } else {
            crdt_merge_same(a, b)
        }
    }

    /// Encode any tagged CrdtVal to a canonical self-describing wire string.
    pub fn crdt_encode(v: CrdtVal) -> String {
        match v {
            acr_crdt::CrdtVal::CrdtGCounter(g) => {
                gcounter_encode(g)
            }
            acr_crdt::CrdtVal::CrdtPNCounter(p) => {
                pncounter_encode(p)
            }
            acr_crdt::CrdtVal::CrdtLWW(r) => {
                lww_encode(r)
            }
            acr_crdt::CrdtVal::CrdtORSet(o) => {
                orset_encode(o)
            }
            acr_crdt::CrdtVal::CrdtMVReg(m) => {
                mvreg_encode(m)
            }
        }
    }

    /// Decode any tagged CrdtVal from a self-describing wire string, returning nil on failure.
    pub fn crdt_decode(s: String) -> Option<CrdtVal> {
        if al_truthy(&(has_magic(s, "GC1;"))) {
            let r = gcounter_decode(s);
            if r.is_none() {
                None
            } else {
                acr_crdt::CrdtVal::CrdtGCounter(r)
            }
        } else if al_truthy(&(has_magic(s, "PN1;"))) {
            let r = pncounter_decode(s);
            if r.is_none() {
                None
            } else {
                acr_crdt::CrdtVal::CrdtPNCounter(r)
            }
        } else if al_truthy(&(has_magic(s, "LW1;"))) {
            let r = lww_decode(s);
            if r.is_none() {
                None
            } else {
                acr_crdt::CrdtVal::CrdtLWW(r)
            }
        } else if al_truthy(&(has_magic(s, "OR1;"))) {
            let r = orset_decode(s);
            if r.is_none() {
                None
            } else {
                acr_crdt::CrdtVal::CrdtORSet(r)
            }
        } else if al_truthy(&(has_magic(s, "MV1;"))) {
            let r = mvreg_decode(s);
            if r.is_none() {
                None
            } else {
                acr_crdt::CrdtVal::CrdtMVReg(r)
            }
        } else {
            None
        }
    }

}

