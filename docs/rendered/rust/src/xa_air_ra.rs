// [Alien pure view (rust) | 313 fns, 0 structs | 0 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of physical register names for target register descriptors and ABI pools.
pub type XaAirRaRegList = Vec<String>;

/// Canonical sorted ascending deduplicated integer set used by liveness and CFG passes.
pub type XaAirRaIset = Vec<i64>;

/// Sorted integer position vector used for safepoint, call, and clobber binary searches.
pub type XaAirRaIntVec = Vec<i64>;

/// Register-name to 0-based index map used by target descriptors.
pub type XaAirRaRegIdxMap = HashMap<String, i64>;

/// Integer membership set used by worklists and handler must-spill maps.
pub type XaAirRaIntSet = HashMap<i64, bool>;

/// String/register membership set used for physical register tracking.
pub type XaAirRaStrSet = HashMap<String, bool>;

/// Integer-to-integer map alias (e.g. block order positions, raw slot sizes).
pub type XaAirRaIntMap = HashMap<i64, i64>;

/// Pair of fixnum integers (e.g. `[start . end]` live spans and slot tallies).
pub type XaAirRaIntPair = (i64, i64);

/// Map from vreg ID to its `[start . end]` linear live-interval span pair.
pub type XaAirRaSpanMap = HashMap<i64, XaAirRaIntPair>;

/// Amortized-O(1) two-list FIFO queue `(cons front back)` parameterized by element type.
pub type XaAirRaQueue<A> = (Vec<A>, Vec<A>);

/// Checked strict-less-than comparator function type for polymorphic sorting.
pub type XaAirRaCmp<A> = Box<dyn Fn(A, A) -> bool>;

/// Normalizes a list or vector into a vector for O(1) indexed access in RA passes.
pub fn xa_air_ra_to_vec(xs: Val) -> Vec<Val> {
    if vecp(xs) {
        xs
    } else {
        xa_air_list_to_vec(xs)
    }
}

/// Structural membership predicate over a list using `equal`.
pub fn xa_air_ra_in_list_p<A>(x: A, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_air_ra_in_list_p(x, tail(xs))
    }
}

/// Prepends an element to a list only if an `equal` entry is not already present.
pub fn xa_air_ra_add_unique<A>(x: A, xs: Vec<A>) -> Vec<A> {
    if al_truthy(&(xa_air_ra_in_list_p(x, xs))) {
        xs
    } else {
        cons(x, xs)
    }
}

/// Accumulator loop indexing list elements to their 0-based positions for O(1) class lookup.
pub fn xa_air_ra_map_from_list_loop<A>(xs: Vec<A>, idx: i64, m: HashMap<A, i64>) -> HashMap<A, i64> {
    if xs.is_none() {
        m
    } else {
        xa_air_ra_map_from_list_loop(tail(xs), al_wrap((idx + 1)), map_put(m, head(xs), idx))
    }
}

/// Builds an element-to-index map from a register or symbol list for fast membership tests.
pub fn xa_air_ra_map_from_list<A>(xs: Vec<A>) -> HashMap<A, i64> {
    xa_air_ra_map_from_list_loop(xs, 0, HashMap::new())
}

/// Inserts every item of a list into a boolean set map used by worklists and checks.
pub fn xa_air_ra_wl_set_loop<A>(xs: Vec<A>, m: HashMap<A, bool>) -> HashMap<A, bool> {
    if xs.is_none() {
        m
    } else {
        xa_air_ra_wl_set_loop(tail(xs), map_put(m, head(xs), true))
    }
}

/// Rounds a byte size up to the next multiple of the required stack alignment boundary.
pub fn xa_air_ra_align_up(n: i64, align: i64) -> i64 {
    if ((align <= 1) || (n <= 0)) {
        if (n < 0) {
            0
        } else {
            n
        }
    } else {
        let rem = al_mod(n, align);
        if (rem == 0) {
            n
        } else {
            al_wrap((n + al_wrap((align - rem))))
        }
    }
}

/// Fixnum maximum used for extending live-interval endpoints and frame alignment.
pub fn xa_air_ra_max2(a: i64, b: i64) -> i64 {
    if (a >= b) {
        a
    } else {
        b
    }
}

/// Fixnum minimum used for tracking earliest live-interval start positions.
pub fn xa_air_ra_min2(a: i64, b: i64) -> i64 {
    if (a <= b) {
        a
    } else {
        b
    }
}

/// Two-list FIFO queue: (cons front back)
/// Returns true when both front and back stacks of the amortized-O(1) FIFO queue are empty.
pub fn xa_air_ra_q_empty_p<A>(q: XaAirRaQueue<A>) -> bool {
    (head(q).is_none() && tail(q).is_none())
}

/// Enqueues an item at the back of the two-list FIFO worklist queue in O(1).
pub fn xa_air_ra_q_push<A>(x: A, q: XaAirRaQueue<A>) -> XaAirRaQueue<A> {
    cons(head(q), cons(x, tail(q)))
}

/// Dequeues the head item and returns `(cons item next-queue)`, reversing the back stack when needed.
pub fn xa_air_ra_q_pop<A>(q: XaAirRaQueue<A>) -> (A, XaAirRaQueue<A>) {
    let front = head(q);
    let back = tail(q);
    if (!front.is_none()) {
        cons(head(front), cons(tail(front), back))
    } else {
        let nf = reverse(back);
        cons(head(nf), cons(tail(nf), front))
    }
}

/// Sorted ascending integer lists (deduplicated)
/// Two-pointer merge loop computing the deduplicated union of two sorted integer sets.
pub fn xa_air_ra_iset_union_loop(a: XaAirRaIset, b: XaAirRaIset, acc: XaAirRaIset) -> XaAirRaIset {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else {
        let x = head(a);
        let y = head(b);
        if (x < y) {
            xa_air_ra_iset_union_loop(tail(a), b, cons(x, acc))
        } else if (x > y) {
            xa_air_ra_iset_union_loop(a, tail(b), cons(y, acc))
        } else {
            xa_air_ra_iset_union_loop(tail(a), tail(b), cons(x, acc))
        }
    }
}

/// Computes the sorted set union of two deduplicated integer lists for dataflow liveness.
pub fn xa_air_ra_iset_union(a: XaAirRaIset, b: XaAirRaIset) -> XaAirRaIset {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else {
        xa_air_ra_iset_union_loop(a, b, None)
    }
}

/// Two-pointer merge loop subtracting sorted integer set `b` from `a`.
pub fn xa_air_ra_iset_diff_loop(a: XaAirRaIset, b: XaAirRaIset, acc: XaAirRaIset) -> XaAirRaIset {
    if a.is_none() {
        reverse(acc)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else {
        let x = head(a);
        let y = head(b);
        if (x < y) {
            xa_air_ra_iset_diff_loop(tail(a), b, cons(x, acc))
        } else if (x > y) {
            xa_air_ra_iset_diff_loop(a, tail(b), acc)
        } else {
            xa_air_ra_iset_diff_loop(tail(a), tail(b), acc)
        }
    }
}

/// Computes the sorted set difference `a \ b` used for live-out minus block defs/params.
pub fn xa_air_ra_iset_diff(a: XaAirRaIset, b: XaAirRaIset) -> XaAirRaIset {
    if a.is_none() {
        None
    } else if b.is_none() {
        a
    } else {
        xa_air_ra_iset_diff_loop(a, b, None)
    }
}

/// Merge loop of xa-air-ra-iset-union-diff: `x` the remaining set to keep, `a` the remaining set to filter by the
/// sorted set `b`, `out` the reversed result.
pub fn xa_air_ra_iset_ud_loop(x: XaAirRaIset, a: XaAirRaIset, b: XaAirRaIset, out: XaAirRaIset) -> XaAirRaIset {
    if a.is_none() {
        xa_rev_prepend(out, x)
    } else {
        let v = head(a);
        if (pairp(b) && (head(b) < v)) {
            xa_air_ra_iset_ud_loop(x, a, tail(b), out)
        } else if (pairp(b) && (head(b) == v)) {
            xa_air_ra_iset_ud_loop(x, tail(a), tail(b), out)
        } else if (pairp(x) && (head(x) < v)) {
            xa_air_ra_iset_ud_loop(tail(x), a, b, cons(head(x), out))
        } else if (pairp(x) && (head(x) == v)) {
            xa_air_ra_iset_ud_loop(tail(x), tail(a), b, cons(v, out))
        } else {
            xa_air_ra_iset_ud_loop(x, tail(a), b, cons(v, out))
        }
    }
}

/// Computes `x U (a \ b)` on sorted deduplicated integer sets in one merge pass (the liveness transfer function
/// without the intermediate difference list).
pub fn xa_air_ra_iset_union_diff(x: XaAirRaIset, a: XaAirRaIset, b: XaAirRaIset) -> XaAirRaIset {
    if a.is_none() {
        x
    } else if b.is_none() {
        xa_air_ra_iset_union(x, a)
    } else if x.is_none() {
        xa_air_ra_iset_diff(a, b)
    } else {
        xa_air_ra_iset_ud_loop(x, a, b, None)
    }
}

/// Linear equality check on canonical sorted integer sets for liveness fixpoint detection.
pub fn xa_air_ra_iset_eq_p(a: XaAirRaIset, b: XaAirRaIset) -> bool {
    if (a.is_none() && b.is_none()) {
        true
    } else if (a.is_none() || b.is_none()) {
        None
    } else if (head(a) == head(b)) {
        xa_air_ra_iset_eq_p(tail(a), tail(b))
    } else {
        None
    }
}

/// 60-bit fixnum bitmask helpers (valid for element IDs in 0..59)
/// Computes bitwise `a & ~b` on 60-bit fixnum bitmasks for fast small-CFG liveness.
pub fn xa_air_ra_bm_andnot(a: i64, b: i64) -> i64 {
    (a ^ (a & b))
}

/// Encodes integer IDs into a 60-bit bitmask, returning `-1` if any ID falls outside `0..59`.
pub fn xa_air_ra_bm_from_list_loop(xs: Vec<Val>, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else {
        let x = head(xs);
        if ((!numberp(x)) || (x < 0) || (x >= 60)) {
            -1
        } else {
            xa_air_ra_bm_from_list_loop(tail(xs), (acc | al_wrap((1 << (x & 63)))))
        }
    }
}

/// Extracts set bit indices from a bitmask into an ascending integer list, skipping 8 zero bits at a time.
pub fn xa_air_ra_bm_to_list_loop(m: i64, v: i64, acc: XaAirRaIset) -> XaAirRaIset {
    if (m == 0) {
        reverse(acc)
    } else if ((m & 255) == 0) {
        xa_air_ra_bm_to_list_loop((m >> 8), al_wrap((v + 8)), acc)
    } else if ((m & 15) == 0) {
        xa_air_ra_bm_to_list_loop((m >> 4), al_wrap((v + 4)), acc)
    } else {
        xa_air_ra_bm_to_list_loop((m >> 1), al_wrap((v + 1)), (if (!((m & 1) == 0)) { cons(v, acc) } else { acc }))
    }
}

/// Conses the set bit indices of bitmask `m`, biased by the current bit offset `v`, onto `acc` and returns it
/// unreversed (descending order), for callers that already hold a reversed accumulator.
pub fn xa_air_ra_bm_to_list_rev(m: i64, v: i64, acc: XaAirRaIset) -> XaAirRaIset {
    if (m == 0) {
        acc
    } else if ((m & 255) == 0) {
        xa_air_ra_bm_to_list_rev((m >> 8), al_wrap((v + 8)), acc)
    } else if ((m & 15) == 0) {
        xa_air_ra_bm_to_list_rev((m >> 4), al_wrap((v + 4)), acc)
    } else {
        xa_air_ra_bm_to_list_rev((m >> 1), al_wrap((v + 1)), (if (!((m & 1) == 0)) { cons(v, acc) } else { acc }))
    }
}

/// Converts a 60-bit liveness bitmask back into the canonical sorted integer-set list.
pub fn xa_air_ra_bm_to_list(m: Val) -> XaAirRaIset {
    if (m.is_none() || (m == 0)) {
        None
    } else {
        xa_air_ra_bm_to_list_loop(m, 0, None)
    }
}

/// Tail-recursive bottom-up natural merge sorts (specialized for pair-car and interval-start order)
/// Collects an ascending run of pairs by integer `car` from `xs` after car `prev`, reversed in `acc`;
/// returns `(reversed-run . rest)`.
pub fn xa_air_ra_csort_asc(xs: Val, prev: Val, acc: Val) -> Val {
    if (xs.is_none() || (head(head(xs)) < prev)) {
        cons(acc, xs)
    } else {
        xa_air_ra_csort_asc(tail(xs), head(head(xs)), cons(head(xs), acc))
    }
}

/// Collects a strictly descending run of pairs by integer `car` (accumulated ascending); returns `(run . rest)`.
pub fn xa_air_ra_csort_desc(xs: Val, prev: Val, acc: Val) -> Val {
    if (pairp(xs) && (head(head(xs)) < prev)) {
        xa_air_ra_csort_desc(tail(xs), head(head(xs)), cons(head(xs), acc))
    } else {
        cons(acc, xs)
    }
}

/// Natural runs of a pair list by integer `car`, each ascending, in order.
pub fn xa_air_ra_csort_runs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(tail(xs)) && (head(head(tail(xs))) < head(head(xs)))) {
        let r = xa_air_ra_csort_desc(tail(xs), head(head(xs)), vec![head(xs)]);
        xa_air_ra_csort_runs(tail(r), cons(head(r), acc))
    } else {
        let r = xa_air_ra_csort_asc(tail(xs), head(head(xs)), vec![head(xs)]);
        xa_air_ra_csort_runs(tail(r), cons(reverse(head(r)), acc))
    }
}

/// Stable merge of two pair lists ascending by integer `car` (ties keep `a` first).
pub fn xa_air_ra_csort_merge(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(head(b)) < head(head(a))) {
        xa_air_ra_csort_merge(a, tail(b), cons(head(b), acc))
    } else {
        xa_air_ra_csort_merge(tail(a), b, cons(head(a), acc))
    }
}

/// One pairwise merge pass over the runs.
pub fn xa_air_ra_csort_pass(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_air_ra_csort_pass(tail(tail(runs)), cons(xa_air_ra_csort_merge(head(runs), head(tail(runs)), None), acc))
    }
}

/// Merges the runs until one remains.
pub fn xa_air_ra_csort_outer(runs: Val) -> Val {
    if tail(runs).is_none() {
        head(runs)
    } else {
        xa_air_ra_csort_outer(xa_air_ra_csort_pass(runs, None))
    }
}

/// Stable natural merge sort of pairs by integer `car`, specialized (no comparator call) for the interval walk's
/// vid-keyed hint events.
pub fn xa_air_ra_sort_car(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xa_air_ra_csort_outer(xa_air_ra_csort_runs(xs, None))
    }
}

/// Drops the leading events of `vid`.
pub fn xa_air_ra_ev_drop_eq(evs: Val, vid: Val) -> Val {
    if (pairp(evs) && (head(head(evs)) == vid)) {
        xa_air_ra_ev_drop_eq(tail(evs), vid)
    } else {
        evs
    }
}

/// Value of the first leading event of `vid`, or nil.
pub fn xa_air_ra_ev_first(evs: Val, vid: Val) -> Val {
    if (pairp(evs) && (head(head(evs)) == vid)) {
        tail(head(evs))
    } else {
        None
    }
}

/// Folds the leading tied-hint events of `vid` in program order: `(vid . src)` (a tied def) sets the hint, `(vid src)`
/// (a pure copy) sets it only while unset.
pub fn xa_air_ra_ev_tied(evs: Val, vid: Val, acc: Val) -> Val {
    if (pairp(evs) && (head(head(evs)) == vid)) {
        let x = tail(head(evs));
        xa_air_ra_ev_tied(tail(evs), vid, (if pairp(x) { (if acc.is_none() { head(x) } else { acc }) } else { x }))
    } else {
        acc
    }
}

/// Folds the leading partner events of `vid` in program order into a list of distinct partners (newest first).
pub fn xa_air_ra_ev_uniq(evs: Val, vid: Val, acc: Val) -> Val {
    if (pairp(evs) && (head(head(evs)) == vid)) {
        xa_air_ra_ev_uniq(tail(evs), vid, xa_air_ra_add_unique(tail(head(evs)), acc))
    } else {
        acc
    }
}

/// Merge intervals by (start, vreg ID), keeping the left run first on exact ties. This is the hot merge
/// path; avoid dispatching a comparator closure for each pair of interval heads.
// local
fn xa_air_ra_ivsort_merge(a: Vec<Val>, b: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else {
        let av = head(a);
        let bv = head(b);
        let ap = av[2];
        let bp = bv[2];
        if ((bp < ap) || ((bp == ap) && (bv[0] < av[0]))) {
            xa_air_ra_ivsort_merge(a, tail(b), cons(bv, acc))
        } else {
            xa_air_ra_ivsort_merge(tail(a), b, cons(av, acc))
        }
    }
}

/// Collects an ascending run of intervals (none ordered before its predecessor by (start, vreg ID), the order of
/// xa-air-ra-cmp-iv-start-lt) from `xs` after `prev`, reversed in `acc`; returns `(reversed-run . rest)`.
// local
fn xa_air_ra_ivsort_asc(xs: Val, prev: Val, sp: i64, acc: Val) -> Val {
    if xs.is_none() {
        cons(acc, xs)
    } else {
        let x = head(xs);
        let sx = x[2];
        if ((sx < sp) || ((sx == sp) && (x[0] < prev[0]))) {
            cons(acc, xs)
        } else {
            xa_air_ra_ivsort_asc(tail(xs), x, sx, cons(x, acc))
        }
    }
}

/// Collects a strictly descending run of intervals by (start, vreg ID) (accumulated ascending); returns `(run . rest)`.
// local
fn xa_air_ra_ivsort_desc(xs: Val, prev: Val, sp: i64, acc: Val) -> Val {
    if xs.is_none() {
        cons(acc, xs)
    } else {
        let x = head(xs);
        let sx = x[2];
        if ((sx < sp) || ((sx == sp) && (x[0] < prev[0]))) {
            xa_air_ra_ivsort_desc(tail(xs), x, sx, cons(x, acc))
        } else {
            cons(acc, xs)
        }
    }
}

/// Natural ascending runs of an interval list by (start, vreg ID), in order: xa-air-ra-nat-runs specialized to the
/// interval order so the hot interval sort makes no comparator call per element.
pub fn xa_air_ra_ivsort_runs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x0 = head(xs);
        let rest = tail(xs);
        let s0 = x0[2];
        if (pairp(rest) &&
            al_truthy(&({
                let x1 = head(rest);
                let s1 = x1[2];
                ((s1 < s0) || ((s1 == s0) && (x1[0] < x0[0])))
            }))) {
            let r = xa_air_ra_ivsort_desc(rest, x0, s0, vec![x0]);
            xa_air_ra_ivsort_runs(tail(r), cons(head(r), acc))
        } else {
            let r = xa_air_ra_ivsort_asc(rest, x0, s0, vec![x0]);
            xa_air_ra_ivsort_runs(tail(r), cons(reverse(head(r)), acc))
        }
    }
}

/// Merges adjacent pairs of sorted interval runs for one bottom-up merge-sort level.
pub fn xa_air_ra_msort_pass(runs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        let a = head(runs);
        let tail_2 = tail(runs);
        let b = head(tail_2);
        xa_air_ra_msort_pass(tail(tail_2), cons(xa_air_ra_ivsort_merge(a, b, None), acc))
    }
}

/// Repeatedly merges interval runs until a single fully sorted list remains.
pub fn xa_air_ra_msort_outer(runs: Vec<Val>) -> Vec<Val> {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_air_ra_msort_outer(xa_air_ra_msort_pass(runs, None))
    }
}

/// Stable, tail-recursive bottom-up natural merge sort ordering live intervals by (start, vreg ID).
pub fn xa_air_ra_sort(xs: Vec<Val>, cmp_kind: Val) -> Vec<Val> {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xa_air_ra_msort_outer(xa_air_ra_ivsort_runs(xs, None))
    }
}

/// Collapses adjacent duplicate integers in an already-sorted list.
pub fn xa_air_ra_dedup_sorted_int_loop(xs: XaAirRaIset, prev: i64, has_prev: bool, acc: XaAirRaIset) -> XaAirRaIset {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if (al_truthy(&(has_prev)) && (x == prev)) {
            xa_air_ra_dedup_sorted_int_loop(tail(xs), prev, has_prev, acc)
        } else {
            xa_air_ra_dedup_sorted_int_loop(tail(xs), x, true, cons(x, acc))
        }
    }
}

/// Collects an ascending (non-decreasing) integer run from `xs` after `prev`, reversed in `acc`; returns
/// `(reversed-run . rest)`.
pub fn xa_air_ra_isort_asc(xs: Val, prev: Val, acc: Val) -> Val {
    if (xs.is_none() || (head(xs) < prev)) {
        cons(acc, xs)
    } else {
        xa_air_ra_isort_asc(tail(xs), head(xs), cons(head(xs), acc))
    }
}

/// Collects a strictly descending integer run (accumulated ascending); returns `(run . rest)`.
pub fn xa_air_ra_isort_desc(xs: Val, prev: Val, acc: Val) -> Val {
    if (pairp(xs) && (head(xs) < prev)) {
        xa_air_ra_isort_desc(tail(xs), head(xs), cons(head(xs), acc))
    } else {
        cons(acc, xs)
    }
}

/// Natural ascending runs of an integer list, in order.
pub fn xa_air_ra_isort_runs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(tail(xs)) && (head(tail(xs)) < head(xs))) {
        let r = xa_air_ra_isort_desc(tail(xs), head(xs), vec![head(xs)]);
        xa_air_ra_isort_runs(tail(r), cons(head(r), acc))
    } else {
        let r = xa_air_ra_isort_asc(tail(xs), head(xs), vec![head(xs)]);
        xa_air_ra_isort_runs(tail(r), cons(reverse(head(r)), acc))
    }
}

/// Merge of two ascending integer lists.
pub fn xa_air_ra_isort_merge(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(b) < head(a)) {
        xa_air_ra_isort_merge(a, tail(b), cons(head(b), acc))
    } else {
        xa_air_ra_isort_merge(tail(a), b, cons(head(a), acc))
    }
}

/// One pairwise merge pass over integer runs.
pub fn xa_air_ra_isort_pass(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_air_ra_isort_pass(tail(tail(runs)), cons(xa_air_ra_isort_merge(head(runs), head(tail(runs)), None), acc))
    }
}

/// Merges integer runs until one remains.
pub fn xa_air_ra_isort_outer(runs: Val) -> Val {
    if tail(runs).is_none() {
        head(runs)
    } else {
        xa_air_ra_isort_outer(xa_air_ra_isort_pass(runs, None))
    }
}

/// Ascending natural merge sort of an integer list, specialized (no comparator call) for vreg sets.
pub fn xa_air_ra_isort(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xa_air_ra_isort_outer(xa_air_ra_isort_runs(xs, None))
    }
}

/// Canonicalizes an arbitrary integer list into a sorted, deduplicated integer set.
pub fn xa_air_ra_iset_from_list(xs: XaAirRaIset) -> XaAirRaIset {
    if xs.is_none() {
        None
    } else {
        xa_air_ra_dedup_sorted_int_loop(xa_air_ra_isort(xs), 0, None, None)
    }
}

/// Iterative tail-recursive skew min-heap: node = (vec key val left right)
/// Min-heap ordering comparator breaking key ties deterministically on numeric values.
pub fn xa_air_ra_heap_lt(k1: i64, v1: Val, k2: i64, v2: Val) -> bool {
    if (k1 == k2) {
        if (numberp(v1) && numberp(v2)) {
            (v1 < v2)
        } else {
            None
        }
    } else {
        (k1 < k2)
    }
}

/// Rebuilds skew-heap nodes along the merge spine while swapping children to preserve amortized balance.
pub fn xa_air_ra_heap_up(acc: Val, stk: Vec<Val>) -> Val {
    if stk.is_none() {
        acc
    } else {
        let fr = head(stk);
        xa_air_ra_heap_up(vec![fr[0], fr[1], acc, fr[2]], tail(stk))
    }
}

/// Iteratively descends the right spines of two skew heaps onto an explicit continuation stack.
pub fn xa_air_ra_heap_down(h1: Val, h2: Val, stk: Vec<Val>) -> Val {
    if h1.is_none() {
        xa_air_ra_heap_up(h2, stk)
    } else if h2.is_none() {
        xa_air_ra_heap_up(h1, stk)
    } else if al_truthy(&(xa_air_ra_heap_lt(h1[0], h1[1], h2[0], h2[1]))) {
        xa_air_ra_heap_down(h1[3], h2, cons(vec![h1[0], h1[1], h1[2]], stk))
    } else {
        xa_air_ra_heap_down(h1, h2[3], cons(vec![h2[0], h2[1], h2[2]], stk))
    }
}

/// Merges two skew min-heaps in amortized O(log n) for spill-slot expiration and recycling.
pub fn xa_air_ra_heap_merge(h1: Val, h2: Val) -> Val {
    if h1.is_none() {
        h2
    } else if h2.is_none() {
        h1
    } else {
        xa_air_ra_heap_down(h1, h2, None)
    }
}

/// Inserts a `(key, val)` entry into the skew min-heap by merging a singleton node.
pub fn xa_air_ra_heap_push(h: Val, k: i64, v: Val) -> Vec<Val> {
    xa_air_ra_heap_merge(h, vec![k, v, None, None])
}

/// Reads the minimum key at the root of a non-empty skew min-heap.
pub fn xa_air_ra_heap_min_key(h: Vec<Val>) -> i64 {
    h[0]
}

/// Reads the payload value associated with the root of a non-empty skew min-heap.
pub fn xa_air_ra_heap_min_val(h: Vec<Val>) -> Val {
    h[1]
}

/// Removes the minimum root node by merging its left and right sub-heaps.
pub fn xa_air_ra_heap_pop(h: Vec<Val>) -> Val {
    xa_air_ra_heap_merge(h[2], h[3])
}

/// Binary search on sorted int vector: returns t iff any x in v satisfies lo < x < hi
pub fn xa_air_ra_vec_any_between_loop(v: XaAirRaIntVec, lo: i64, hi: i64, l: i64, r: i64) -> bool {
    if (l > r) {
        None
    } else {
        let mid = (al_wrap((l + r)) >> 1);
        let x = al_vec_ref(v, mid);
        if (x <= lo) {
            xa_air_ra_vec_any_between_loop(v, lo, hi, al_wrap((mid + 1)), r)
        } else if (x >= hi) {
            xa_air_ra_vec_any_between_loop(v, lo, hi, l, al_wrap((mid - 1)))
        } else {
            true
        }
    }
}

/// Entry point checking via binary search whether any sorted position lies strictly inside `(lo, hi)`.
/// Used to detect safepoint, call, and register-clobber crossings over a live interval.
pub fn xa_air_ra_vec_any_between_p(v: Val, lo: i64, hi: i64) -> bool {
    if (v.is_none() || (v.len() == 0) || (al_wrap((lo + 1)) >= hi)) {
        None
    } else {
        xa_air_ra_vec_any_between_loop(v, lo, hi, 0, al_wrap((v.len() - 1)))
    }
}

/// Binary search over sorted int vector index range [l, r): index of the first element strictly greater than `x`
/// (`r` when none is).
pub fn xa_air_ra_vec_first_gt(v: XaAirRaIntVec, x: i64, l: i64, r: i64) -> i64 {
    if (l >= r) {
        l
    } else {
        let mid = (al_wrap((l + r)) >> 1);
        if (al_vec_ref(v, mid) <= x) {
            xa_air_ra_vec_first_gt(v, x, al_wrap((mid + 1)), r)
        } else {
            xa_air_ra_vec_first_gt(v, x, l, mid)
        }
    }
}

/// Membership test on a sorted int vector (nil or empty vectors contain nothing).
pub fn xa_air_ra_vec_has_p(v: Val, x: i64) -> bool {
    if (v.is_none() || (v.len() == 0)) {
        None
    } else {
        let k = xa_air_ra_vec_first_gt(v, al_wrap((x - 1)), 0, v.len());
        ((k < v.len()) && (al_vec_ref(v, k) == x))
    }
}

/// Constructs a target register descriptor with pre-indexed class maps and combined unprotected pools, plus the
/// register numbering the linear scan works in (slots 23..27: index -> name vector, name -> index map, caller-saved
/// mask, and the ten candidate pools as index lists with their masks, see xa-air-ra-lx-cand-code).
pub fn xa_air_ra_mk_target(name: String, root: XaAirRaRegList, rawsave: XaAirRaRegList, scratch: XaAirRaRegList, fp: XaAirRaRegList, fpsave: XaAirRaRegList, pinned: XaAirRaRegList, reserved: XaAirRaRegList, stack_align: i64, args: XaAirRaRegList, rets: XaAirRaRegList) -> Vec<Val> {
    let names = xa_append_fast(root, xa_append_fast(rawsave, xa_append_fast(scratch, xa_append_fast(fp, fpsave))));
    let _lim = if (xa_list_len(names) > 60) {
        panic!("{}", concat("air-ra: more than 60 allocatable registers on ", name))
    } else {
        None
    };
    let idx_m = xa_air_ra_map_from_list(names);
    let pools = vec![
        root,
        xa_append_fast(scratch, root),
        rawsave,
        xa_append_fast(rawsave, root),
        xa_append_fast(scratch, rawsave),
        xa_append_fast(xa_append_fast(scratch, rawsave), root),
        fpsave,
        xa_append_fast(fp, fpsave),
        fp,
        xa_append_fast(root, scratch)
    ];
    let ipools = xa_air_ra_tgt_idx_pools(pools, idx_m, None);
    vec![
        sym("ra-target"),
        name,
        root,
        rawsave,
        scratch,
        fp,
        fpsave,
        pinned,
        reserved,
        stack_align,
        args,
        rets,
        xa_air_ra_map_from_list(root),
        xa_air_ra_map_from_list(rawsave),
        xa_air_ra_map_from_list(scratch),
        xa_air_ra_map_from_list(fp),
        xa_air_ra_map_from_list(fpsave),
        xa_air_ra_map_from_list(pinned),
        xa_air_ra_map_from_list(reserved),
        xa_append_fast(scratch, root),
        xa_append_fast(scratch, rawsave),
        xa_append_fast(fp, fpsave),
        xa_append_fast(scratch, fp),
        xa_air_list_to_vec(names),
        idx_m,
        xa_air_ra_tgt_idx_mask(xa_append_fast(scratch, fp), idx_m, 0),
        xa_air_list_to_vec(ipools),
        xa_air_list_to_vec(xa_air_ra_tgt_pool_masks(ipools, None))
    ]
}

/// Register indices of every name list in `pools`, in order (names outside the numbering are dropped).
pub fn xa_air_ra_tgt_idx_pools(pools: Val, idx_m: Val, acc: Val) -> Val {
    if pools.is_none() {
        reverse(acc)
    } else {
        xa_air_ra_tgt_idx_pools(tail(pools), idx_m, cons(xa_air_ra_tgt_idx_list(head(pools), idx_m, None), acc))
    }
}

/// Register indices of a name list, in order.
pub fn xa_air_ra_tgt_idx_list(regs: Val, idx_m: Val, acc: Val) -> Val {
    if regs.is_none() {
        reverse(acc)
    } else {
        let i = idx_m.get(head(regs));
        xa_air_ra_tgt_idx_list(tail(regs), idx_m, (if i.is_none() { acc } else { cons(i, acc) }))
    }
}

/// Fixnum register mask of a name list.
pub fn xa_air_ra_tgt_idx_mask(regs: Val, idx_m: Val, acc: Val) -> Val {
    if regs.is_none() {
        acc
    } else {
        let i = idx_m.get(head(regs));
        xa_air_ra_tgt_idx_mask(tail(regs), idx_m, (if i.is_none() { acc } else { (acc | al_wrap((1 << (i & 63)))) }))
    }
}

/// Fixnum masks of index lists.
pub fn xa_air_ra_tgt_pool_masks(ipools: Val, acc: Val) -> Val {
    if ipools.is_none() {
        reverse(acc)
    } else {
        xa_air_ra_tgt_pool_masks(tail(ipools), cons(xa_air_ra_idx_list_mask(head(ipools), 0), acc))
    }
}

/// Fixnum mask of a register index list.
pub fn xa_air_ra_idx_list_mask(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_ra_idx_list_mask(tail(xs), (acc | al_wrap((1 << (head(xs) & 63)))))
    }
}

/// Accessor for the target architecture name (e.g. `"x86-64"` or `"aarch64"`).
pub fn xa_air_ra_tgt_name(tgt: Vec<Val>) -> String {
    tgt[1]
}

/// Accessor for callee-saved GPRs scanned as GC roots across safepoints.
pub fn xa_air_ra_tgt_root(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[2]
}

/// Accessor for callee-saved GPRs reserved for raw non-GC integers across calls/safepoints.
pub fn xa_air_ra_tgt_rawsave(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[3]
}

/// Accessor for caller-saved GPRs clobbered across calls and safepoints.
pub fn xa_air_ra_tgt_scratch(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[4]
}

/// Accessor for caller-saved FP/SIMD registers clobbered across calls and safepoints.
pub fn xa_air_ra_tgt_fp(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[5]
}

/// Accessor for callee-saved FP registers preserved across calls and safepoints.
pub fn xa_air_ra_tgt_fpsave(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[6]
}

/// Accessor for dedicated scratch registers reserved for parallel-copy cycle breaking and fixups.
pub fn xa_air_ra_tgt_reserved(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[8]
}

/// Accessor for the target's minimum stack frame alignment in bytes (8 on x86-64, 16 on AArch64).
pub fn xa_air_ra_tgt_stack_align(tgt: Vec<Val>) -> i64 {
    tgt[9]
}

/// Accessor for the ordered integer ABI argument registers used when lowering call uses.
pub fn xa_air_ra_tgt_args(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[10]
}

/// Accessor for the ordered integer ABI return registers used when lowering call/ret defs.
pub fn xa_air_ra_tgt_rets(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[11]
}

/// Accessor for the pre-concatenated `scratch + fp` caller-saved register clobber list.
pub fn xa_air_ra_tgt_all_caller(tgt: Vec<Val>) -> XaAirRaRegList {
    tgt[22]
}

/// Accessor for the allocatable register names by linear-scan register index (root, rawsave, scratch, fp, fpsave).
pub fn xa_air_ra_tgt_reg_names(tgt: Vec<Val>) -> Vec<Val> {
    tgt[23]
}

/// Accessor for the register name -> linear-scan index map.
pub fn xa_air_ra_tgt_reg_idx_map(tgt: Vec<Val>) -> Val {
    tgt[24]
}

/// Accessor for the fixnum mask of the caller-saved registers (scratch and fp) a call or default safepoint clobbers.
pub fn xa_air_ra_tgt_caller_mask(tgt: Vec<Val>) -> i64 {
    tgt[25]
}

/// Accessor for the ten candidate pools as register index lists (see xa-air-ra-lx-cand-code for the numbering).
pub fn xa_air_ra_tgt_idx_pools_vec(tgt: Vec<Val>) -> Vec<Val> {
    tgt[26]
}

/// Accessor for the fixnum masks of the ten candidate pools.
pub fn xa_air_ra_tgt_pool_mask_vec(tgt: Vec<Val>) -> Vec<Val> {
    tgt[27]
}

/// O(1) predicate testing whether a physical register belongs to the target's GC root class.
pub fn xa_air_ra_tgt_is_root_p(tgt: Vec<Val>, r: Val) -> bool {
    tgt[12].contains_key(r)
}

/// O(1) predicate testing whether a physical register belongs to the callee-saved raw GPR class.
pub fn xa_air_ra_tgt_is_rawsave_p(tgt: Vec<Val>, r: Val) -> bool {
    tgt[13].contains_key(r)
}

/// O(1) predicate testing whether a physical register belongs to the caller-saved GPR class.
pub fn xa_air_ra_tgt_is_scratch_p(tgt: Vec<Val>, r: Val) -> bool {
    tgt[14].contains_key(r)
}

/// O(1) predicate testing whether a physical register belongs to the caller-saved FP/SIMD class.
pub fn xa_air_ra_tgt_is_fp_p(tgt: Vec<Val>, r: Val) -> bool {
    tgt[15].contains_key(r)
}

/// O(1) predicate testing whether a physical register belongs to the callee-saved FP class.
pub fn xa_air_ra_tgt_is_fpsave_p(tgt: Vec<Val>, r: Val) -> bool {
    tgt[16].contains_key(r)
}

/// O(1) predicate testing whether a physical register is runtime-pinned and forbidden to RA.
pub fn xa_air_ra_tgt_is_pinned_p(tgt: Vec<Val>, r: Val) -> bool {
    tgt[17].contains_key(r)
}

/// O(1) predicate testing whether a physical register is reserved for lowering temporaries.
pub fn xa_air_ra_tgt_is_reserved_p(tgt: Vec<Val>, r: Val) -> bool {
    tgt[18].contains_key(r)
}

/// Classifies a physical register name into its target register class symbol for legality checks.
pub fn xa_air_ra_tgt_reg_class(tgt: Vec<Val>, r: Val) -> Symbol {
    if al_truthy(&(xa_air_ra_tgt_is_root_p(tgt, r))) {
        sym("root")
    } else if al_truthy(&(xa_air_ra_tgt_is_rawsave_p(tgt, r))) {
        sym("rawsave")
    } else if al_truthy(&(xa_air_ra_tgt_is_scratch_p(tgt, r))) {
        sym("scratch")
    } else if al_truthy(&(xa_air_ra_tgt_is_fp_p(tgt, r))) {
        sym("fp")
    } else if al_truthy(&(xa_air_ra_tgt_is_fpsave_p(tgt, r))) {
        sym("fpsave")
    } else if al_truthy(&(xa_air_ra_tgt_is_pinned_p(tgt, r))) {
        sym("pinned")
    } else if al_truthy(&(xa_air_ra_tgt_is_reserved_p(tgt, r))) {
        sym("reserved")
    } else {
        sym("unknown")
    }
}

/// Shared x86-64 target descriptor builder parameterized by root, volatile-FP, pinned and reserved register sets.
// local
fn xa_air_ra_mk_target_x64(roots: Val, fps: Val, pinned: Val, reserved: Val) -> Val {
    xa_air_ra_mk_target("x86-64", roots, None, vec!["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"], fps, None, pinned, reserved, 8, vec!["rdi", "rsi", "rdx", "rcx", "r8", "r9"], vec!["rax", "rdx", "rcx", "r8"])
}

/// Defines the x86-64 target register descriptor (root `rbx/r14/r15`, pinned `r12/r13/rbp/rsp`, reserved `r11` and
/// the scalar FP scratch `xmm15`, which every SysV caller-saved lowering temporary may clobber without a save).
pub fn xa_air_ra_target_x64() -> Val {
    xa_air_ra_mk_target_x64(vec!["rbx", "r14", "r15"], vec![
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], vec!["r12", "r13", "rbp", "rsp"], vec!["r11", "xmm15"])
}

/// Defines the x86-64 r15-pinned-TC descriptor (x86-64 Android: root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, reserved
/// `r11` and the FP scratch `xmm15`).
pub fn xa_air_ra_target_x64_r15() -> Val {
    xa_air_ra_mk_target_x64(vec!["rbx", "r14"], vec![
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], vec!["r12", "r13", "r15", "rbp", "rsp"], vec!["r11", "xmm15"])
}

/// Defines the Windows x64 descriptor (root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, volatile FP `xmm0..xmm5` only;
/// `xmm15` is callee-saved there, so lowering temporaries keep saving it).
pub fn xa_air_ra_target_win64() -> Val {
    xa_air_ra_mk_target_x64(vec!["rbx", "r14"], vec!["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"], vec!["r12", "r13", "r15", "rbp", "rsp"], vec!["r11"])
}

/// Defines the x86-64 no-heap-regs descriptor unlocking `r12`/`r13` as callee-saved GPRs (`rbx/r14/r15/r12/r13`;
/// reserved `r11` and the FP scratch `xmm15`, as in `xa-air-ra-target-x64`).
pub fn xa_air_ra_target_x64_nhr() -> Val {
    xa_air_ra_mk_target_x64(vec!["rbx", "r14", "r15", "r12", "r13"], vec![
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], vec!["rbp", "rsp"], vec!["r11", "xmm15"])
}

/// Defines the x86-64 r15-pinned-TC no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, reserved `r11`
/// and the FP scratch `xmm15`).
pub fn xa_air_ra_target_x64_r15_nhr() -> Val {
    xa_air_ra_mk_target_x64(vec!["rbx", "r14", "r12", "r13"], vec![
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], vec!["r15", "rbp", "rsp"], vec!["r11", "xmm15"])
}

/// Defines the Windows x64 no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, volatile FP `xmm0..xmm5`;
/// `xmm15` stays callee-saved, as in `xa-air-ra-target-win64`).
pub fn xa_air_ra_target_win64_nhr() -> Val {
    xa_air_ra_mk_target_x64(vec!["rbx", "r14", "r12", "r13"], vec!["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"], vec!["r15", "rbp", "rsp"], vec!["r11"])
}

/// Map an x86-64 RA target descriptor to its matching no-heap-regs twin (unlocking `r12`/`r13`), or unchanged if already unlocked/non-x64.
pub fn xa_air_ra_target_x64_for_nhr(tgt: Val) -> Val {
    if (tgt.is_none() || (!(xa_air_ra_tgt_name(tgt) == "x86-64"))) {
        tgt
    } else if ((!(al_truthy(&(xa_air_ra_tgt_is_pinned_p(tgt, "r12"))))) &&
        (!(al_truthy(&(xa_air_ra_tgt_is_pinned_p(tgt, "r13")))))) {
        tgt
    } else if (xa_list_len(xa_air_ra_tgt_fp(tgt)) <= 6) {
        xa_air_ra_target_win64_nhr()
    } else if al_truthy(&(xa_air_ra_tgt_is_pinned_p(tgt, "r15"))) {
        xa_air_ra_target_x64_r15_nhr()
    } else {
        xa_air_ra_target_x64_nhr()
    }
}

/// Select the appropriate x86-64 RA target descriptor for a canonical target descriptor (or nil for default Linux).
pub fn xa_air_ra_target_for_x64_td(td: Val) -> Val {
    if ((!td.is_none()) && al_truthy(&(xa_tgt_win64_abi_p(td)))) {
        xa_air_ra_target_win64()
    } else if ((!td.is_none()) && al_truthy(&(xa_tgt_tc_r15_p(td)))) {
        xa_air_ra_target_x64_r15()
    } else {
        xa_air_ra_target_x64()
    }
}

/// Defines the AArch64 target register descriptor (root `x19..x22`, rawsave `x23..x25`, fpsave `d8..d15`, reserved `x16/x17`).
pub fn xa_air_ra_target_a64() -> Val {
    xa_air_ra_mk_target("aarch64", vec!["x19", "x20", "x21", "x22"], vec!["x23", "x24", "x25"], vec![
        "x0",
        "x1",
        "x2",
        "x3",
        "x4",
        "x5",
        "x6",
        "x7",
        "x8",
        "x9",
        "x10",
        "x11",
        "x12",
        "x13",
        "x14",
        "x15"
    ], vec![
        "d0",
        "d1",
        "d2",
        "d3",
        "d4",
        "d5",
        "d6",
        "d7",
        "d16",
        "d17",
        "d18",
        "d19",
        "d20",
        "d21",
        "d22",
        "d23",
        "d24",
        "d25",
        "d26",
        "d27",
        "d28",
        "d29"
    ], vec!["d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"], vec!["x26", "x27", "x28", "x29", "x30", "sp", "x18"], vec!["x16", "x17"], 16, vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"], vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])
}

/// vreg: (vec vid name rep-type)
/// Constructs a virtual register record after normalizing its AIR representation type.
pub fn xa_air_ra_mk_vreg(vid: Val, name: Val, rep_type: Val) -> Val {
    vec![vid, name, xa_air_ra_norm_rep(rep_type)]
}

/// Accessor for the dense integer virtual register ID.
pub fn xa_air_ra_vreg_id(v: Val) -> Val {
    v[0]
}

/// Accessor for the source AIR variable name associated with a vreg.
pub fn xa_air_ra_vreg_name(v: Val) -> Val {
    v[1]
}

/// Accessor for the normalized representation string (`"val"`, `"i64"`, `"f64"`, `"ptr"`, `"b1"`, `"simd"`).
pub fn xa_air_ra_vreg_rep(v: Val) -> Val {
    v[2]
}

/// use / def operands
/// Constructs an instruction use operand pairing a vreg ID with its register constraint.
pub fn xa_air_ra_mk_use(vid: Val, constraint: Val) -> Val {
    vec![sym("use"), vid, constraint]
}

/// Constructs an instruction def operand pairing a vreg ID with its register/tied/early constraint.
pub fn xa_air_ra_mk_def(vid: Val, constraint: Val) -> Val {
    vec![sym("def"), vid, constraint]
}

/// minst: (vec op uses defs clobbers flags)
/// flags bitmask: 1=safepoint, 2=call, 4=flag-def, 8=flag-use,
///                16=arena-enter, 32=arena-exit, 64=catch-enter, 128=catch-exit
pub fn xa_air_ra_mk_minst(op: Val, uses: Val, defs: Val, clobbers: Val, flags: Val) -> Val {
    vec![op, uses, defs, clobbers, flags]
}

/// Accessor for the list of physical registers explicitly clobbered by a MIR instruction.
pub fn xa_air_ra_minst_clobbers(mi: Val) -> Val {
    mi[3]
}

/// Accessor for the MIR instruction's effect/control bitmask (safepoint, call, flags, arena, catch).
pub fn xa_air_ra_minst_flags(mi: Val) -> Val {
    mi[4]
}

/// mblk: (vec bid name cold-p params minsts succs edge-copies handler-p)
/// Constructs a standard (non-handler) MIR basic block with its instructions stored as a vector.
pub fn xa_air_ra_mk_mblk(bid: Val, name: Val, cold_p: Val, params: Val, minsts: Val, succs: Val, edge_copies: Val) -> Val {
    vec![bid, name, cold_p, params, xa_air_ra_to_vec(minsts), succs, edge_copies, None]
}

/// Constructs a MIR basic block with an explicit catch-handler flag for must-spill enforcement.
pub fn xa_air_ra_mk_mblk_h(bid: Val, name: Val, cold_p: Val, handler_p: Val, params: Val, minsts: Val, succs: Val, edge_copies: Val) -> Val {
    vec![
        bid,
        name,
        cold_p,
        params,
        xa_air_ra_to_vec(minsts),
        succs,
        edge_copies,
        (!handler_p.is_none())
    ]
}

/// Constructs a MIR basic block with an explicit catch-handler flag and optional `h.catch.enter` target list
/// `((inst-idx . handler-bid) ...)` so arena-CFG analysis snapshots each handler's entry stack at `h.catch.enter`.
/// Every successor of a block built here is a normal successor; one with abnormal catch edges uses
/// xa-air-ra-mk-mblk-hca.
pub fn xa_air_ra_mk_mblk_hc(bid: Val, name: Val, cold_p: Val, handler_p: Val, params: Val, minsts: Val, succs: Val, edge_copies: Val, catch_enters: Val) -> Val {
    if pairp(catch_enters) {
        vec![
            bid,
            name,
            cold_p,
            params,
            xa_air_ra_to_vec(minsts),
            succs,
            edge_copies,
            (!handler_p.is_none()),
            catch_enters
        ]
    } else {
        vec![
            bid,
            name,
            cold_p,
            params,
            xa_air_ra_to_vec(minsts),
            succs,
            edge_copies,
            (!handler_p.is_none())
        ]
    }
}

/// Constructs a MIR basic block whose normal successors `norm-succs` (ascending, a subset of `succs`) are given
/// explicitly, for hand-built fixtures: `succs` minus `norm-succs` are abnormal catch edges, and slot 9 keeps the
/// normal successors only when some successor is reached solely by such an edge.
pub fn xa_air_ra_mk_mblk_hn(bid: Val, name: Val, cold_p: Val, handler_p: Val, params: Val, minsts: Val, succs: Val, norm_succs: Val, edge_copies: Val, catch_enters: Val) -> Val {
    if (!(al_eq(norm_succs, succs) || al_truthy(&(xa_air_ra_iset_eq_p(norm_succs, succs))))) {
        xa_air_ra_mk_mblk_hca(bid, name, cold_p, handler_p, params, minsts, succs, edge_copies, catch_enters, norm_succs)
    } else {
        xa_air_ra_mk_mblk_hc(bid, name, cold_p, handler_p, params, minsts, succs, edge_copies, catch_enters)
    }
}

/// Constructs a MIR basic block carrying both `catch-enters` and the exact normal successor list `norm-succs`
/// (excluding abnormal catch-unwind edges) whenever abnormal edges are present on the block.
pub fn xa_air_ra_mk_mblk_hca(bid: Val, name: Val, cold_p: Val, handler_p: Val, params: Val, minsts: Val, succs: Val, edge_copies: Val, catch_enters: Val, norm_succs: Val) -> Val {
    vec![
        bid,
        name,
        cold_p,
        params,
        xa_air_ra_to_vec(minsts),
        succs,
        edge_copies,
        (!handler_p.is_none()),
        catch_enters,
        norm_succs
    ]
}

/// Accessor for the symbolic/string block label name.
pub fn xa_air_ra_mblk_name(b: Val) -> Val {
    b[1]
}

/// Accessor for the block's SSA parameter vreg IDs.
pub fn xa_air_ra_mblk_params(b: Val) -> Val {
    b[3]
}

/// Accessor for the block's vector of MIR instructions (including its lowered terminator).
pub fn xa_air_ra_mblk_minsts(b: Val) -> Val {
    b[4]
}

/// Returns the ascending `((inst-idx . handler-bid) ...)` list of `h.catch.enter` targets in `b`, or nil.
pub fn xa_air_ra_mblk_catch_enters(b: Val) -> Val {
    if (b.len() > 8) {
        b[8]
    } else {
        None
    }
}

/// Returns true when the block carries an explicit normal-successor list (slot 9) separate from abnormal catch edges.
pub fn xa_air_ra_mblk_has_norm_succs_p(b: Val) -> Val {
    (b.len() > 9)
}

/// Returns the block's normal CFG successor IDs (excluding abnormal catch-unwind edges when slot 9 is populated).
pub fn xa_air_ra_mblk_norm_succs(b: Val) -> Val {
    if (b.len() > 9) {
        b[9]
    } else {
        b[5]
    }
}

/// mfn: (vec 'ra-mfn name vregs blks has-safepoint has-catch attrs)
/// Constructs a MIR function record with vreg and block vectors plus safepoint/catch summary flags.
pub fn xa_air_ra_mk_mfn(name: Val, vregs: Val, blks: Val, has_safepoint: Val, has_catch: Val, attrs: Val) -> Val {
    vec![
        sym("ra-mfn"),
        name,
        xa_air_ra_to_vec(vregs),
        xa_air_ra_to_vec(blks),
        has_safepoint,
        has_catch,
        attrs
    ]
}

/// Accessor for the MIR function's vreg descriptor vector.
pub fn xa_air_ra_mfn_vregs(f: Val) -> Val {
    f[2]
}

/// Accessor for the MIR function's MIR basic block vector.
pub fn xa_air_ra_mfn_blks(f: Val) -> Val {
    f[3]
}

/// Accessor for whether the function contains any safepoint (forcing a GC-counted frame).
pub fn xa_air_ra_mfn_has_safepoint(f: Val) -> Val {
    f[4]
}

/// Canonicalizes AIR value types (including narrow ints, f32/f64, and vector forms) to allocator rep strings.
/// Already-canonical lowercase spellings (the common case) return without allocating a downcased copy.
pub fn xa_air_ra_norm_rep(ty: Val) -> Val {
    if stringp(ty) {
        if (ty == "val") {
            "val"
        } else if (ty == "i64") {
            "i64"
        } else if (ty == "ptr") {
            "ptr"
        } else if (ty == "f64") {
            "f64"
        } else if (ty == "b1") {
            "b1"
        } else {
            xa_air_ra_norm_rep_slow(ty)
        }
    } else if symbolp(ty) {
        xa_air_ra_norm_rep(string_downcase(symbol_to_string(ty)))
    } else if (pairp(ty) && ((head(ty) == sym("vec")) || (head(ty) == sym("v")))) {
        "simd"
    } else {
        "val"
    }
}

/// Case-insensitive fallback of `xa-air-ra-norm-rep` for string types outside the canonical fast path.
pub fn xa_air_ra_norm_rep_slow(ty: Val) -> Val {
    let s = string_downcase(ty);
    if (s == "val") {
        "val"
    } else if ((s == "i64") || (s == "i32") || (s == "i16") || (s == "i8")) {
        "i64"
    } else if ((s == "f64") || (s == "f32")) {
        "f64"
    } else if (s == "ptr") {
        "ptr"
    } else if (s == "b1") {
        "b1"
    } else if (s == "simd") {
        "simd"
    } else {
        "val"
    }
}

/// Maps a normalized rep string into the allocator's four register/spill classes: `val`, `fp`, `simd`, or `raw-int`.
pub fn xa_air_ra_rep_kind(rep: Val) -> Val {
    let nr = xa_air_ra_norm_rep(rep);
    if (nr == "val") {
        sym("val")
    } else if (nr == "f64") {
        sym("fp")
    } else if (nr == "simd") {
        sym("simd")
    } else {
        sym("raw-int")
    }
}

/// Vreg id of AIR variable `nm` in a name table: a name -> id map, or a function value table whose `(vid ty ...)` entries
/// carry the bridge ids (see `xa-air-ra-bridge-vregs-v`); nil when absent.
pub fn xa_air_ra_vmap_get(vmap: Val, nm: Val) -> Val {
    let v = vmap.get(nm);
    if pairp(v) {
        head(v)
    } else {
        v
    }
}

/// Representation of vreg `vid` in a rep table: a vector indexed by vreg id, or a vid -> rep map; nil when absent.
pub fn xa_air_ra_vrep_get(vrep: Val, vid: Val) -> Val {
    if vecp(vrep) {
        if (numberp(vid) && (vid >= 0) && (vid < vrep.len())) {
            al_vec_ref(vrep, vid)
        } else {
            None
        }
    } else {
        vrep.get(vid)
    }
}

/// Bridge vregs for the ordered variables `vars` with no map insert per variable: `(list vmap vrep vregs)` with the same
/// ids as `xa-air-ra-bridge-vregs-loop`, where vrep is the rep vector indexed by vreg id and vmap is `valtbl` itself
/// when its entries already carry every variable's position as their id (a freshly rebuilt table holding exactly the
/// variables), else a name -> id map. Read both through `xa-air-ra-vmap-get` and `xa-air-ra-vrep-get`.
pub fn xa_air_ra_bridge_vregs_v(vars: Val, valtbl: Val) -> Val {
    let r = xa_air_ra_bridge_vregs_scan(vars, valtbl, 0, true, None, None);
    vec![
        if (al_truthy(&(r[0])) && (!valtbl.is_none()) && (valtbl.len() == r[1])) {
            valtbl
        } else {
            xa_air_ra_bridge_vmap_loop(vars, 0, HashMap::new())
        },
        xa_air_list_to_vec(reverse(r[2])),
        xa_air_list_to_vec(reverse(r[3]))
    ]
}

/// One pass of `xa-air-ra-bridge-vregs-v`: `(vec ok n reps-rev vregs-rev)`, `ok` while each variable's value-table
/// entry holds its own position as the id.
pub fn xa_air_ra_bridge_vregs_scan(vars: Val, valtbl: Val, vid: Val, ok: Val, reps: Val, acc: Val) -> Val {
    if vars.is_none() {
        vec![ok, vid, reps, acc]
    } else {
        let nm = head(vars);
        let ent = (if valtbl.is_none() { None } else { valtbl.get(nm) });
        let ty = nth(1, ent);
        let rep = xa_air_ra_norm_rep((if ty.is_none() { "val" } else { ty }));
        xa_air_ra_bridge_vregs_scan(tail(vars), valtbl, al_wrap((vid + 1)), (if al_truthy(&(ok)) { (pairp(ent) && al_eq(head(ent), vid)) } else { None }), cons(rep, reps), cons(vec![vid, nm, rep], acc))
    }
}

/// Name -> vreg id map of the ordered variables `vars` (a later duplicate name keeps the later id).
// !unique: vmap: !map, -> !map
pub fn xa_air_ra_bridge_vmap_loop(vars: Val, vid: Val, vmap: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if vars.is_none() {
        vmap
    } else {
        xa_air_ra_bridge_vmap_loop(tail(vars), al_wrap((vid + 1)), map_put(vmap, head(vars), vid))
    }
}

/// AIR -> Mock-MIR Bridge (xa-air-ra-from-air-fn)
/// Assigns dense sequential vreg IDs to ordered AIR variables and builds name-to-vid and vid-to-rep maps.
pub fn xa_air_ra_bridge_vregs_loop(vars: Val, valtbl: Val, vid: Val, vmap: Val, vrep_m: Val, acc: Val) -> Val {
    if vars.is_none() {
        vec![vmap, vrep_m, xa_air_list_to_vec(reverse(acc))]
    } else {
        let nm = head(vars);
        let ty = nth(1, (if valtbl.is_none() { None } else { valtbl.get(nm) }));
        let rep = xa_air_ra_norm_rep((if ty.is_none() { "val" } else { ty }));
        xa_air_ra_bridge_vregs_loop(tail(vars), valtbl, al_wrap((vid + 1)), map_put(vmap, nm, vid), map_put(vrep_m, vid, rep), cons(vec![vid, nm, rep], acc))
    }
}

/// Maps every AIR block label name to its dense integer block ID.
// !unique: bmap: !map, -> !map
pub fn xa_air_ra_bridge_blk_map_loop(blocks: Val, i: Val, n: Val, bmap: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        bmap
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        let bname = xa_air_blk_name(blk);
        xa_air_ra_bridge_blk_map_loop(blocks, al_wrap((i + 1)), n, map_put(bmap, bname, i))
    }
}

/// Resolves an AIR block's formal parameter names to their assigned MIR vreg IDs.
pub fn xa_air_ra_bridge_param_vids(params: Val, vmap: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let nm = xa_air_v_param_name(head(params));
        let vid = xa_air_ra_vmap_get(vmap, nm);
        xa_air_ra_bridge_param_vids(tail(params), vmap, (if vid.is_none() { acc } else { cons(vid, acc) }))
    }
}

/// Builds a block-indexed vector of formal parameter vreg ID lists for edge-copy construction.
pub fn xa_air_ra_bridge_blk_param_vids_loop(blocks: Val, i: Val, n: Val, vmap: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        xa_air_ra_bridge_blk_param_vids_loop(blocks, al_wrap((i + 1)), n, vmap, cons(xa_air_ra_bridge_param_vids(xa_air_blk_params(blk), vmap, None), acc))
    }
}

/// Classifies high-level AIR heap/runtime ops that may trigger GC and therefore act as safepoints.
pub fn xa_air_ra_bridge_is_h_gc_op_p(opstr: Val) -> Val {
    (
        (opstr == "h.cons") ||
        (
            (opstr == "h.vec.new") ||
            (
                (opstr == "h.vec.set") ||
                (
                    (opstr == "h.vec.set.reuse") ||
                    (
                        (opstr == "h.map.put") ||
                        (
                            (opstr == "h.map.put.reuse") ||
                            (
                                (opstr == "h.rev.reuse") ||
                                (
                                    (opstr == "h.str.cat") ||
                                    (
                                        (opstr == "h.struct.new") ||
                                        (
                                            (opstr == "h.clo.new") ||
                                            (
                                                (opstr == "h.f64.box") ||
                                                (
                                                    (opstr == "h.add") ||
                                                    (
                                                        (opstr == "h.sub") ||
                                                        (
                                                            (opstr == "h.mul") ||
                                                            (
                                                                (opstr == "h.div") ||
                                                                (
                                                                    (opstr == "h.mod") ||
                                                                    (
                                                                        (opstr == "h.equal") ||
                                                                        (
                                                                            (opstr == "l.alloc") ||
                                                                            (
                                                                                (opstr == "l.alloc.fill") ||
                                                                                (
                                                                                    (opstr == "h.car") ||
                                                                                    (
                                                                                        (opstr == "h.cdr") ||
                                                                                        ((opstr == "h.vec.ref") || ((opstr == "h.map.get") || (opstr == "h.catch.exit")))
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Classifies AIR comparison and overflow-arithmetic ops that define hardware condition flags.
pub fn xa_air_ra_bridge_is_flag_def_op_p(opstr: Val) -> Val {
    (
        (opstr == "l.add.ovf") ||
        (
            (opstr == "l.sub.ovf") ||
            (
                (opstr == "l.mul.ovf") ||
                (
                    (opstr == "l.add.c") ||
                    (
                        (opstr == "l.sub.c") ||
                        (
                            (opstr == "l.eq") ||
                            (
                                (opstr == "l.ne") ||
                                (
                                    (opstr == "l.lt") ||
                                    (
                                        (opstr == "l.le") ||
                                        (
                                            (opstr == "l.gt") ||
                                            (
                                                (opstr == "l.ge") ||
                                                (
                                                    (opstr == "l.ult") ||
                                                    (
                                                        (opstr == "l.ule") ||
                                                        (
                                                            (opstr == "l.ugt") ||
                                                            (
                                                                (opstr == "l.uge") ||
                                                                (
                                                                    (opstr == "l.fcmp") ||
                                                                    (
                                                                        (opstr == "h.is") ||
                                                                        (
                                                                            (opstr == "h.null?") ||
                                                                            (
                                                                                (opstr == "h.lt") ||
                                                                                (
                                                                                    (opstr == "h.le") ||
                                                                                    ((opstr == "h.gt") || ((opstr == "h.ge") || ((opstr == "h.eq") || (opstr == "h.ne"))))
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Classifies AIR binary ops lowered to destructive two-address x86-64 instructions needing a tied def.
pub fn xa_air_ra_bridge_is_x64_2addr_p(opstr: Val) -> Val {
    (
        (opstr == "l.add") ||
        (
            (opstr == "l.sub") ||
            (
                (opstr == "l.and") ||
                (
                    (opstr == "l.or") ||
                    (
                        (opstr == "l.xor") ||
                        (
                            (opstr == "l.shl") ||
                            (
                                (opstr == "l.shr") ||
                                (
                                    (opstr == "l.sar") ||
                                    (
                                        (opstr == "l.add.ovf") ||
                                        (
                                            (opstr == "l.sub.ovf") ||
                                            (
                                                (opstr == "l.add.c") ||
                                                (
                                                    (opstr == "l.sub.c") ||
                                                    (
                                                        (opstr == "h.fx.add") ||
                                                        (
                                                            (opstr == "h.fx.sub") ||
                                                            (
                                                                (opstr == "h.fx.and") ||
                                                                (
                                                                    (opstr == "h.fx.or") ||
                                                                    (
                                                                        (opstr == "h.fx.xor") ||
                                                                        (
                                                                            (opstr == "l.fadd") ||
                                                                            (
                                                                                (opstr == "l.fsub") ||
                                                                                ((opstr == "l.fmul") || ((opstr == "l.fdiv") || ((opstr == "l.fmin") || (opstr == "l.fmax"))))
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Resolves an AIR instruction's destination names to their MIR vreg IDs.
pub fn xa_air_ra_bridge_dst_vids(dsts: Val, vmap: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        let vid = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(head(dsts)));
        xa_air_ra_bridge_dst_vids(tail(dsts), vmap, (if vid.is_none() { acc } else { cons(vid, acc) }))
    }
}

/// Build uses preserving raw argument positions!
/// For calls: handles closure arg0 (`clo-reg`) + separate GPR vs FP arg register indices.
pub fn xa_air_ra_bridge_build_uses_raw(raw_args: Val, raw_idx: Val, vmap: Val, vrep_m: Val, opstr: Val, target: Val, call_p: Val, clo_call_p: Val, x64_p: Val, gidx: Val, fidx: Val, acc: Val) -> Val {
    if raw_args.is_none() {
        reverse(acc)
    } else {
        let a = head(raw_args);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
            xa_air_ra_bridge_build_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, gidx, fidx, acc)
        } else {
            let vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
            if vid.is_none() {
                xa_air_ra_bridge_build_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, gidx, fidx, acc)
            } else {
                let rep0 = xa_air_ra_vrep_get(vrep_m, vid);
                let rep = (if rep0.is_none() { "val" } else { rep0 });
                let rk = xa_air_ra_rep_kind(rep);
                let targs = xa_air_ra_tgt_args(target);
                let tfp = xa_air_ra_tgt_fp(target);
                let clo_reg = (if al_truthy(&(x64_p)) { "r10" } else { "x9" });
                let sdiv_p = ((opstr == "l.sdiv") || ((opstr == "l.udiv") || ((opstr == "l.srem") || (opstr == "l.urem"))));
                let mulh_p = ((opstr == "l.mulh") || (opstr == "l.umulh"));
                let shift_p = ((opstr == "l.shl") || ((opstr == "l.shr") || (opstr == "l.sar")));
                let con = (if (al_truthy(&(clo_call_p)) && (raw_idx == 0)) { vec![sym("fixed"), clo_reg] } else { (if al_truthy(&(call_p)) { (if al_eq(rk, sym("fp")) { if ((fidx < 8) && (fidx < xa_list_len(tfp))) {
                    vec![sym("fixed"), nth(fidx, tfp)]
                } else {
                    sym("fp")
                } } else { (if al_eq(rk, sym("simd")) { sym("fp") } else { (if (gidx < xa_list_len(targs)) { vec![sym("fixed"), nth(gidx, targs)] } else { sym("any") }) }) }) } else { (if (al_truthy(&(x64_p)) && (al_truthy(&(sdiv_p)) || al_truthy(&(mulh_p))) && (raw_idx == 0)) { vec![sym("fixed"), "rax"] } else { (if (al_truthy(&(x64_p)) && al_truthy(&(sdiv_p)) && (raw_idx == 1)) { sym("scratch") } else { (if (al_truthy(&(x64_p)) && al_truthy(&(shift_p)) && (raw_idx == 1)) { vec![sym("fixed"), "rcx"] } else { (if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) { sym("fp") } else { sym("any") }) }) }) }) }) });
                let gidx1 = if (al_truthy(&(call_p)) &&
                        (!(al_truthy(&(clo_call_p)) && (raw_idx == 0))) &&
                        (!(al_eq(rk, sym("fp")))) &&
                        (!(al_eq(rk, sym("simd"))))) {
                    al_wrap((gidx + 1))
                } else {
                    gidx
                };
                let fidx1 = (if (al_truthy(&(call_p)) && al_eq(rk, sym("fp"))) { al_wrap((fidx + 1)) } else { fidx });
                xa_air_ra_bridge_build_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, gidx1, fidx1, cons(xa_air_ra_mk_use(vid, con), acc))
            }
        }
    }
}

/// Build defs separating GPR vs FP return regs and checking raw arg0 for tied0
pub fn xa_air_ra_bridge_build_defs(dvids: Val, idx: Val, vrep_m: Val, opstr: Val, target: Val, call_p: Val, ret_p: Val, tied0_ok: Val, x64_p: Val, gidx: Val, fidx: Val, acc: Val) -> Val {
    if dvids.is_none() {
        reverse(acc)
    } else {
        let vid = head(dvids);
        let rep0 = xa_air_ra_vrep_get(vrep_m, vid);
        let rep = (if rep0.is_none() { "val" } else { rep0 });
        let rk = xa_air_ra_rep_kind(rep);
        let trets = xa_air_ra_tgt_rets(target);
        let tfp = xa_air_ra_tgt_fp(target);
        let sdiv_p = ((opstr == "l.sdiv") || (opstr == "l.udiv"));
        let srem_p = ((opstr == "l.srem") || (opstr == "l.urem"));
        let mulh_p = ((opstr == "l.mulh") || (opstr == "l.umulh"));
        let con = (if ((idx == 0) && al_truthy(&(x64_p)) && al_truthy(&(sdiv_p))) { vec![sym("fixed"), "rax"] } else { (if ((idx == 0) && al_truthy(&(x64_p)) && (al_truthy(&(srem_p)) || al_truthy(&(mulh_p)))) { vec![sym("fixed"), "rdx"] } else { (if ((idx == 0) && al_truthy(&(tied0_ok))) { vec![sym("tied"), 0] } else { (if (al_truthy(&(call_p)) || al_truthy(&(ret_p))) { (if al_eq(rk, sym("fp")) { if ((fidx < 8) && (fidx < xa_list_len(tfp))) {
            vec![sym("fixed"), nth(fidx, tfp)]
        } else {
            sym("fp")
        } } else { (if al_eq(rk, sym("simd")) { sym("fp") } else { (if (gidx < xa_list_len(trets)) { vec![sym("fixed"), nth(gidx, trets)] } else { sym("any") }) }) }) } else { (if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) { sym("fp") } else { sym("any") }) }) }) }) });
        let gidx1 = if ((al_truthy(&(call_p)) || al_truthy(&(ret_p))) &&
                (!(al_eq(rk, sym("fp")))) &&
                (!(al_eq(rk, sym("simd"))))) {
            al_wrap((gidx + 1))
        } else {
            gidx
        };
        let fidx1 = if ((al_truthy(&(call_p)) || al_truthy(&(ret_p))) && al_eq(rk, sym("fp"))) {
            al_wrap((fidx + 1))
        } else {
            fidx
        };
        xa_air_ra_bridge_build_defs(tail(dvids), al_wrap((idx + 1)), vrep_m, opstr, target, call_p, ret_p, tied0_ok, x64_p, gidx1, fidx1, cons(xa_air_ra_mk_def(vid, con), acc))
    }
}

/// Checks whether raw argument 0 is a variable operand so x86-64 two-address ops can legally tie def0 to use0.
pub fn xa_air_ra_bridge_raw_arg0_var_p(raw_args: Val) -> Val {
    (pairp(raw_args) && al_eq(xa_air_v_op_tag(head(raw_args)), sym("var")))
}

/// Lowers one AIR instruction into a MIR instruction with ABI constraints, clobber sets, and effect flags.
pub fn xa_air_ra_bridge_inst(ins: Val, vmap: Val, vrep_m: Val, target: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let opstr = op.to_string();
    let x64_p = (xa_air_ra_tgt_name(target) == "x86-64");
    let raw_args = xa_air_inst_args(ins);
    let def_vids = xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, None);
    let attrs = xa_air_inst_attrs(ins);
    let in_nurs_p = if al_truthy(&(x64_p)) {
        if (opstr == "call.rt") {
            if al_truthy(&({
                    let cn = xa_air_v_callee_name(raw_args);
                    ((cn == "rt_w1d_in_nursery") || (cn == "rt_w1d_vec_writable"))
                })) {
                ((xa_list_len(raw_args) == 2) && (xa_list_len(def_vids) == 1))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let call_p = (if (!al_truthy(&(in_nurs_p))) { xa_air_v_any_call_op_p(opstr) } else { None });
    let ext_call_p = (opstr == "call.ext");
    let ext_raw_p = (opstr == "call.ext.raw");
    let clo_call_p = ((opstr == "call.clo") || (opstr == "h.mv.call"));
    let ng_attr = xa_air_v_get_attr(attrs, "nogc");
    let aeres = xa_air_v_attr_eff_mask(attrs, 0, None);
    let nogc_call_p = if al_truthy(&(ext_raw_p)) {
        ext_raw_p
    } else {
        (
            (opstr == "call.rt") &&
            (
                (!ng_attr.is_none()) &&
                (
                    (!tail(ng_attr).is_none()) &&
                    (((tail(aeres) & 28) == 0) && (xa_air_v_has_attr_p(attrs, "safepoint")).is_none())
                )
            )
        )
    };
    let arena_enter_p = (opstr == "h.arena.enter");
    let arena_exit_p = (opstr == "h.arena.exit");
    let catch_enter_p = (opstr == "h.catch.enter");
    let catch_exit_p = (opstr == "h.catch.exit");
    let safepoint_p = al_or(
        (if al_truthy(&(call_p)) { (!al_truthy(&(nogc_call_p))) } else { None }),
        || if al_truthy(&(arena_exit_p)) {
            arena_exit_p
        } else {
            if al_truthy(&(catch_enter_p)) {
                catch_enter_p
            } else {
                (if al_truthy(&(catch_exit_p)) { catch_exit_p } else { xa_air_ra_bridge_is_h_gc_op_p(opstr) })
            }
        }
    );
    let flag_def_p = xa_air_ra_bridge_is_flag_def_op_p(opstr);
    let flag_use_p = (opstr == "l.select");
    let f0 = (if al_truthy(&(safepoint_p)) { 1 } else { 0 });
    let f1 = (if al_truthy(&(call_p)) { (f0 | 2) } else { f0 });
    let f2 = (if al_truthy(&(flag_def_p)) { (f1 | 4) } else { f1 });
    let f3 = (if al_truthy(&(flag_use_p)) { (f2 | 8) } else { f2 });
    let f4 = (if al_truthy(&(arena_enter_p)) { (f3 | 16) } else { f3 });
    let f5 = (if al_truthy(&(arena_exit_p)) { (f4 | 32) } else { f4 });
    let f6 = (if al_truthy(&(catch_enter_p)) { (f5 | 64) } else { f5 });
    let flags = (if al_truthy(&(catch_exit_p)) { (f6 | 128) } else { f6 });
    let sdiv_p = ((opstr == "l.sdiv") || ((opstr == "l.udiv") || ((opstr == "l.srem") || (opstr == "l.urem"))));
    let mul_clob_p = (
        (opstr == "l.mulh") ||
        (
            (opstr == "l.umulh") ||
            ((opstr == "l.mul.ovf") || ((opstr == "h.fx.div") || (opstr == "h.fx.mod")))
        )
    );
    let sys_p = (opstr == "l.sys");
    let isa_p = (opstr == "l.isa");
    let isa_kind = if al_truthy(&(isa_p)) {
        {
            let ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
            if ((!ka.is_none()) && stringp(tail(ka))) {
                tail(ka)
            } else {
                ""
            }
        }
    } else {
        ""
    };
    let clobbers = (if al_truthy(&(ext_call_p)) { append(xa_air_ra_tgt_all_caller(target), xa_air_ra_tgt_root(target)) } else { (if (al_truthy(&(call_p)) ||
        al_truthy(&(arena_exit_p)) ||
        al_truthy(&(safepoint_p)) ||
        al_truthy(&(arena_enter_p))) { xa_air_ra_tgt_all_caller(target) } else { (if al_truthy(&(in_nurs_p)) { vec!["r10", "flags"] } else { (if (al_truthy(&(x64_p)) && al_truthy(&(isa_p))) { vec!["rax", "rcx", "rdx", "flags"] } else { (if (al_truthy(&(isa_p)) && ((isa_kind == "a64-hvc0") || (isa_kind == "a64-smc0"))) { cons("flags", xa_air_ra_tgt_all_caller(target)) } else { (if (al_truthy(&(isa_p)) && ((isa_kind == "a64-rndr") || (isa_kind == "a64-rndrrs"))) { cons("flags", xa_air_ra_tgt_scratch(target)) } else { (if al_truthy(&(isa_p)) { xa_air_ra_tgt_scratch(target) } else { (if (al_truthy(&(x64_p)) && al_truthy(&(sys_p))) { vec!["rax", "rcx", "r11"] } else { (if al_truthy(&(sys_p)) { xa_air_ra_tgt_scratch(target) } else { (if (al_truthy(&(x64_p)) && (al_truthy(&(sdiv_p)) || al_truthy(&(mul_clob_p)))) { vec!["rax", "rdx"] } else { None }) }) }) }) }) }) }) }) }) });
    let uses = xa_air_ra_bridge_build_uses_raw(raw_args, 0, vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, 0, 0, None);
    let tied0_ok = if al_truthy(&(x64_p)) {
        if al_truthy(&(xa_air_ra_bridge_is_x64_2addr_p(opstr))) {
            if al_truthy(&(xa_air_ra_bridge_raw_arg0_var_p(raw_args))) {
                (pairp(uses) && pairp(def_vids))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let defs = xa_air_ra_bridge_build_defs(def_vids, 0, vrep_m, opstr, target, call_p, None, tied0_ok, x64_p, 0, 0, None);
    let mop = if ((opstr == "l.fix.word") &&
            al_truthy(&({
                let ta = xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0");
                ((!ta.is_none()) && (!tail(ta).is_none()))
            }))) {
        "l.fix.word.t0"
    } else {
        opstr
    };
    xa_air_ra_mk_minst(mop, uses, defs, clobbers, flags)
}

/// Lowers all body instructions of an AIR block into an ordered list of MIR instructions.
pub fn xa_air_ra_bridge_insts_loop(insts: Val, i: Val, n: Val, vmap: Val, vrep_m: Val, target: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_ra_bridge_insts_loop(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, cons(xa_air_ra_bridge_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target), acc))
    }
}

/// Zips successor block parameter vregs with branch variable arguments to form `(dst . src)` edge-copy pairs.
pub fn xa_air_ra_bridge_edge_pairs(params: Val, args: Val, vmap: Val, acc: Val) -> Val {
    if (params.is_none() || args.is_none()) {
        reverse(acc)
    } else {
        let pvid = head(params);
        let aop = head(args);
        if al_eq(xa_air_v_op_tag(aop), sym("var")) {
            let vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop));
            if vid.is_none() {
                xa_air_ra_bridge_edge_pairs(tail(params), tail(args), vmap, acc)
            } else {
                xa_air_ra_bridge_edge_pairs(tail(params), tail(args), vmap, cons(cons(pvid, vid), acc))
            }
        } else {
            xa_air_ra_bridge_edge_pairs(tail(params), tail(args), vmap, acc)
        }
    }
}

/// Extracts successor block IDs and edge-copy lists from branch/switch target operands.
pub fn xa_air_ra_bridge_blk_refs_loop(xs: Val, bmap: Val, bpvids: Val, vmap: Val, succs_acc: Val, ec_acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(succs_acc), reverse(ec_acc))
    } else {
        let it = head(xs);
        let bref = (if al_eq(xa_air_v_op_tag(it), sym("sw-arm")) { xa_air_v_op_arg2(it) } else { it });
        if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) {
            let bname = xa_air_v_op_arg1(bref);
            let bargs = xa_air_v_op_arg2(bref);
            let sbid = bmap.get(bname);
            if sbid.is_none() {
                xa_air_ra_bridge_blk_refs_loop(tail(xs), bmap, bpvids, vmap, succs_acc, ec_acc)
            } else {
                let sparams = (if (vecp(bpvids) && (sbid < bpvids.len())) { al_vec_ref(bpvids, sbid) } else { None });
                let pairs = xa_air_ra_bridge_edge_pairs(sparams, bargs, vmap, None);
                xa_air_ra_bridge_blk_refs_loop(tail(xs), bmap, bpvids, vmap, cons(sbid, succs_acc), (if pairs.is_none() { ec_acc } else { cons(vec![sbid, pairs], ec_acc) }))
            }
        } else {
            xa_air_ra_bridge_blk_refs_loop(tail(xs), bmap, bpvids, vmap, succs_acc, ec_acc)
        }
    }
}

/// Scans block body instructions for `h.case` dispatch ops to collect their target successors and edge copies.
pub fn xa_air_ra_bridge_hcase_refs_insts(insts: Val, i: Val, n: Val, bmap: Val, bpvids: Val, vmap: Val, succs_acc: Val, ec_acc: Val) -> Val {
    if (i >= n) {
        cons(succs_acc, ec_acc)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let opstr = xa_air_inst_op(ins).to_string();
        if (opstr == "h.case") {
            let refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(ins), bmap, bpvids, vmap, None, None);
            xa_air_ra_bridge_hcase_refs_insts(insts, al_wrap((i + 1)), n, bmap, bpvids, vmap, xa_append_fast(succs_acc, head(refs)), xa_append_fast(ec_acc, tail(refs)))
        } else {
            xa_air_ra_bridge_hcase_refs_insts(insts, al_wrap((i + 1)), n, bmap, bpvids, vmap, succs_acc, ec_acc)
        }
    }
}

/// Compute catch handler targets & active catch stack per block on air-fn
/// Simulates `h.catch.enter`/`h.catch.exit` stack updates across a block and records abnormal edges to active handlers.
pub fn xa_air_ra_bridge_catch_step_insts(insts: Val, i: Val, n: Val, bmap: Val, cstk: Val, abn_acc: Val, htargets_acc: Val, pushed_full: Val) -> Val {
    if (i >= n) {
        vec![cstk, abn_acc, htargets_acc]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let opstr = xa_air_inst_op(ins).to_string();
        if (opstr == "h.catch.enter") {
            let refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(ins), bmap, vec![], HashMap::new(), None, None);
            let hid = (if pairp(head(refs)) { head(head(refs)) } else { None });
            if hid.is_none() {
                xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, abn_acc, htargets_acc, pushed_full)
            } else {
                xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cons(hid, cstk), cons(hid, abn_acc), cons(vec![hid, cstk], htargets_acc), None)
            }
        } else if (opstr == "h.catch.exit") {
            xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, (if pairp(cstk) { tail(cstk) } else { None }), abn_acc, htargets_acc, None)
        } else {
            let throw_p = al_or(
                xa_air_v_any_call_op_p(opstr),
                || al_or(
                    xa_air_ra_bridge_is_h_gc_op_p(opstr),
                    || ((opstr == "h.arena.enter") || (opstr == "h.arena.exit"))
                )
            );
            if (al_truthy(&(throw_p)) && pairp(cstk)) {
                if al_truthy(&(pushed_full)) {
                    xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, abn_acc, htargets_acc, true)
                } else {
                    xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, xa_append_fast(cstk, abn_acc), htargets_acc, true)
                }
            } else {
                xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, abn_acc, htargets_acc, pushed_full)
            }
        }
    }
}

/// Collects normal CFG successors of an AIR block for forward catch-stack propagation.
pub fn xa_air_ra_bridge_catch_succs(blocks: Val, blk: Val, bmap: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let term = xa_air_blk_term(blk);
    let hr = xa_air_ra_bridge_hcase_refs_insts(insts, 0, xa_air_v_ninsts(insts), bmap, vec![], HashMap::new(), None, None);
    let tr = if term.is_none() {
        cons(None, None)
    } else {
        xa_air_ra_bridge_blk_refs_loop(xa_air_term_args(term), bmap, vec![], HashMap::new(), None, None)
    };
    xa_air_ra_iset_from_list(xa_append_fast(head(hr), head(tr)))
}

/// Seeds unvisited successor blocks onto the catch-stack BFS worklist with the outgoing catch stack.
pub fn xa_air_ra_bridge_catch_wl_push(targets: Val, cstk: Val, cstk_in: Val, q: Val, vis: Val) -> Val {
    if targets.is_none() {
        vec![cstk_in, q, vis]
    } else {
        let tb = head(targets);
        if (!vis.contains_key(tb)) {
            xa_air_ra_bridge_catch_wl_push(tail(targets), cstk, map_put(cstk_in, tb, cstk), xa_air_ra_q_push(tb, q), map_put(vis, tb, true))
        } else {
            xa_air_ra_bridge_catch_wl_push(tail(targets), cstk, cstk_in, q, vis)
        }
    }
}

/// Enqueues newly discovered catch handler blocks with the enclosing catch stack active before `h.catch.enter`.
pub fn xa_air_ra_bridge_catch_prop_handlers(htargets: Val, cstk_in: Val, q: Val, vis: Val) -> Val {
    if htargets.is_none() {
        vec![cstk_in, q, vis]
    } else {
        let h = head(htargets);
        let res = xa_air_ra_bridge_catch_wl_push(vec![nth(0, h)], nth(1, h), cstk_in, q, vis);
        xa_air_ra_bridge_catch_prop_handlers(tail(htargets), nth(0, res), nth(1, res), nth(2, res))
    }
}

/// Runs forward BFS over the AIR CFG to compute abnormal control-flow edges from throwing blocks to active handlers.
pub fn xa_air_ra_bridge_catch_wl(q: Val, vis: Val, blocks: Val, bmap: Val, cstk_in: Val, abn_edges_m: Val) -> Val {
    if al_truthy(&(xa_air_ra_q_empty_p(q))) {
        abn_edges_m
    } else {
        let pop = xa_air_ra_q_pop(q);
        let bid = head(pop);
        let q1 = tail(pop);
        let blk = xa_air_v_blk_at(blocks, bid);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let tm_op = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let stk0 = cstk_in.get(bid);
        let sr = xa_air_ra_bridge_catch_step_insts(insts, 0, xa_air_v_ninsts(insts), bmap, stk0, None, None, None);
        let stk1 = nth(0, sr);
        let abn0 = nth(1, sr);
        let htargets = nth(2, sr);
        let abn2 = if (pairp(stk1) && ((tm_op == "h.catch-ret") || (tm_op == "trap"))) {
            xa_append_fast(stk1, abn0)
        } else {
            abn0
        };
        let abn_m1 = if abn2.is_none() {
            abn_edges_m
        } else {
            map_put(abn_edges_m, bid, xa_air_ra_iset_from_list(abn2))
        };
        let succs = xa_air_ra_bridge_catch_succs(blocks, blk, bmap);
        let pr1 = xa_air_ra_bridge_catch_wl_push(succs, stk1, cstk_in, q1, vis);
        let pr2 = xa_air_ra_bridge_catch_prop_handlers(htargets, nth(0, pr1), nth(1, pr1), nth(2, pr1));
        xa_air_ra_bridge_catch_wl(nth(1, pr2), nth(2, pr2), blocks, bmap, nth(0, pr2), abn_m1)
    }
}

/// Scans AIR block body instructions for `h.catch.enter` sites and returns `(inst-idx . handler-bid)` pairs in order.
pub fn xa_air_ra_bridge_catch_enters_insts(insts: Val, i: Val, n: Val, bmap: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins);
        if (al_eq(op, sym("h.catch.enter")) || (op == "h.catch.enter")) {
            let refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(ins), bmap, vec![], HashMap::new(), None, None);
            let hid = (if pairp(head(refs)) { head(head(refs)) } else { None });
            xa_air_ra_bridge_catch_enters_insts(insts, al_wrap((i + 1)), n, bmap, (if hid.is_none() { acc } else { cons(cons(i, hid), acc) }))
        } else {
            xa_air_ra_bridge_catch_enters_insts(insts, al_wrap((i + 1)), n, bmap, acc)
        }
    }
}

/// Returns true if any MIR instruction in a list has at least one bit set from the given flags mask.
pub fn xa_air_ra_bridge_any_flag_p(minsts: Val, mask: Val) -> Val {
    if minsts.is_none() {
        None
    } else if (!((head(minsts)[4] & mask) == 0)) {
        true
    } else {
        xa_air_ra_bridge_any_flag_p(tail(minsts), mask)
    }
}

/// Lowers every AIR block (body, terminator, normal/abnormal successors, edge copies) and tracks function-wide safepoint/catch flags.
pub fn xa_air_ra_bridge_blocks_loop(blocks: Val, i: Val, n: Val, bmap: Val, bpvids: Val, vmap: Val, vrep_m: Val, abn_edges_m: Val, target: Val, blk_acc: Val, sp_p: Val, catch_p: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(blk_acc)), sp_p, catch_p]
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        let bname = xa_air_blk_name(blk);
        let battrs = xa_air_blk_attrs(blk);
        let cold_p = al_or(xa_air_v_has_attr_p(battrs, "cold"), || xa_air_v_has_attr_p(battrs, "pwf-cold"));
        let handler_p = xa_air_v_has_attr_p(battrs, "handler");
        let params = al_vec_ref(bpvids, i);
        let insts = xa_air_blk_insts(blk);
        let minsts_body = xa_air_ra_bridge_insts_loop(insts, 0, xa_air_v_ninsts(insts), vmap, vrep_m, target, None);
        let tm = xa_air_blk_term(blk);
        let tm_op = xa_air_term_op(tm).to_string();
        let tm_args = xa_air_term_args(tm);
        let tcall_p = xa_air_v_tailcall_op_p(tm_op);
        let clo_tcall_p = (tm_op == "tailcall.clo");
        let ret_p = (tm_op == "ret");
        let br_p = (tm_op == "br");
        let cret_p = (tm_op == "h.catch-ret");
        let user_trap_p = ((tm_op == "trap") && (pairp(tm_args) && (xa_air_v_op_arg1(head(tm_args)) == "user")));
        let x64_p = (xa_air_ra_tgt_name(target) == "x86-64");
        let tm_uses = xa_air_ra_bridge_build_uses_raw(tm_args, 0, vmap, vrep_m, tm_op, target, (if al_truthy(&(ret_p)) { ret_p } else { tcall_p }), clo_tcall_p, x64_p, 0, 0, None);
        let tm_flags = ((if al_truthy(&(br_p)) { 8 } else { 0 }) | (if (al_truthy(&(cret_p)) || al_truthy(&(user_trap_p))) { 1 } else { 0 }));
        let tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, None, None, tm_flags);
        let minsts = xa_append_fast(minsts_body, vec![tm_minst]);
        let hcase_refs = xa_air_ra_bridge_hcase_refs_insts(insts, 0, xa_air_v_ninsts(insts), bmap, bpvids, vmap, None, None);
        let trefs = xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, None, None);
        let abn_succs = abn_edges_m.get(i);
        let norm_succs = xa_air_ra_iset_from_list(xa_append_fast(head(hcase_refs), head(trefs)));
        let succs = (if abn_succs.is_none() { norm_succs } else { xa_air_ra_iset_union(abn_succs, norm_succs) });
        let ecs = xa_append_fast(tail(hcase_refs), tail(trefs));
        let has_ce = xa_air_ra_bridge_any_flag_p(minsts_body, 64);
        let ce_targets = if al_truthy(&(has_ce)) {
            xa_air_ra_bridge_catch_enters_insts(insts, 0, xa_air_v_ninsts(insts), bmap, None)
        } else {
            None
        };
        let blk_catch = if al_truthy(&(handler_p)) {
            handler_p
        } else {
            if al_truthy(&(has_ce)) {
                has_ce
            } else {
                al_or(xa_air_ra_bridge_any_flag_p(minsts, 128), || cret_p)
            }
        };
        let blk_sp = (if al_truthy(&(blk_catch)) { blk_catch } else { xa_air_ra_bridge_any_flag_p(minsts, 1) });
        let mblk = if abn_succs.is_none() {
            xa_air_ra_mk_mblk_hc(i, bname, cold_p, handler_p, params, minsts, succs, ecs, ce_targets)
        } else {
            xa_air_ra_mk_mblk_hca(i, bname, cold_p, handler_p, params, minsts, succs, ecs, ce_targets, norm_succs)
        };
        xa_air_ra_bridge_blocks_loop(blocks, al_wrap((i + 1)), n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, cons(mblk, blk_acc), (if al_truthy(&(sp_p)) { sp_p } else { blk_sp }), (if al_truthy(&(catch_p)) { catch_p } else { blk_catch }))
    }
}

/// Fast pre-check detecting whether any AIR block has the `handler` attribute so non-catching functions skip catch BFS.
pub fn xa_air_ra_blocks_have_handler_p(blocks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler"))) {
        true
    } else {
        xa_air_ra_blocks_have_handler_p(blocks, al_wrap((i + 1)), n)
    }
}

/// Top-level AIR-to-MIR bridge producing a complete `ra-mfn` ready for RPO, liveness, and register allocation.
pub fn xa_air_ra_from_air_fn(air_fn: Val, target: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_fn);
    let nblks = xa_air_v_nblks(blocks);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let vars = xa_air_v_ordered_vars(air_fn);
    let vr = xa_air_ra_bridge_vregs_loop(vars, valtbl, 0, HashMap::new(), HashMap::new(), None);
    let vmap = nth(0, vr);
    let vrep_m = nth(1, vr);
    let vregs = nth(2, vr);
    let bmap = xa_air_ra_bridge_blk_map_loop(blocks, 0, nblks, HashMap::new());
    let bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, 0, nblks, vmap, None);
    let abn_edges_m = if ((nblks == 0) || (!(al_truthy(&(xa_air_ra_blocks_have_handler_p(blocks, 0, nblks)))))) {
        HashMap::new()
    } else {
        xa_air_ra_bridge_catch_wl(xa_air_ra_q_push(0, cons(None, None)), map_put(HashMap::new(), 0, true), blocks, bmap, map_put(HashMap::new(), 0, None), HashMap::new())
    };
    let bres = xa_air_ra_bridge_blocks_loop(blocks, 0, nblks, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, None, None, None);
    xa_air_ra_mk_mfn(xa_air_fn_name(air_fn), vregs, nth(0, bres), nth(1, bres), nth(2, bres), xa_air_fn_attrs(air_fn))
}

/// Returns true if `needle` occurs anywhere inside `hay` (non-allocating native substring search).
pub fn xa_air_ra_str_has_p(hay: Val, needle: Val) -> Val {
    (string_find(hay, needle, 0) >= 0)
}

/// True when all bytes of `s` from index `i` to `n` are ASCII digits `0..9`.
pub fn xa_air_ra_all_digits_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xa_air_ra_all_digits_p(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Fast negative filter for compiler-generated `<2..3 lowercase letters>_<digits>` block names (such as `lb_0`,
/// `cth_1`, `cel_2`, `thn_0`, `els_1`, `ifj_3`, `and_2`, `or_3`, `entry`) that cannot contain slow/err/trap/oob/fail.
pub fn xa_air_ra_cold_name_p(nm: Val) -> Val {
    let n = nm.len();
    if (n < 3) {
        None
    } else if ((n == 5) && (nm == "entry")) {
        None
    } else if ((n >= 4) && (al_at(nm, 2) == 95) && al_truthy(&(xa_air_ra_all_digits_p(nm, 3, n)))) {
        None
    } else if ((n >= 5) &&
        (al_at(nm, 3) == 95) &&
        al_truthy(&(xa_air_ra_all_digits_p(nm, 4, n))) &&
        al_truthy(&({
            let c0 = al_at(nm, 0);
            ((!(c0 == 101)) && ((!(c0 == 69)) && ((!(c0 == 111)) && (!(c0 == 79)))))
        }))) {
        None
    } else {
        let low = string_downcase(nm);
        al_or(
            xa_air_ra_str_has_p(low, "slow"),
            || al_or(
                xa_air_ra_str_has_p(low, "err"),
                || al_or(
                    xa_air_ra_str_has_p(low, "trap"),
                    || al_or(xa_air_ra_str_has_p(low, "oob"), || xa_air_ra_str_has_p(low, "fail"))
                )
            )
        )
    }
}

/// Heuristically identifies cold blocks (cold/handler attr, trap/tailcall terminator, or slow/err/oob label) to defer in layout.
pub fn xa_air_ra_rpo_cold_blk_p(blk: Val) -> Val {
    al_or(
        blk[2],
        || al_or(
            blk[7],
            || {
                let minsts = blk[4];
                let nm = minsts.len();
                let tm_op = (if (nm > 0) { (al_vec_ref(minsts, al_wrap((nm - 1))))[0] } else { "" });
                al_or(
                    xa_air_v_tailcall_op_p(tm_op),
                    || if (tm_op == "trap") {
                        true
                    } else {
                        {
                            let bn = blk[1];
                            xa_air_ra_cold_name_p((if stringp(bn) { bn } else { bn.to_string() }))
                        }
                    }
                )
            }
        )
    )
}

/// Evaluates `xa-air-ra-rpo-cold-blk-p` once per block into a vector so successor ordering never re-derives it per edge.
pub fn xa_air_ra_rpo_cold_vec_loop(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ra_rpo_cold_vec_loop(blks, al_wrap((i + 1)), n, cons(xa_air_ra_rpo_cold_blk_p(al_vec_ref(blks, i)), acc))
    }
}

/// Orders DFS successors with cold blocks pushed first so reverse postorder places hot paths before cold paths
/// (`cold-v` holds the precomputed per-block cold predicate).
pub fn xa_air_ra_rpo_split_succs(succs: Val, cold_v: Val, hot_acc: Val, cold_acc: Val) -> Val {
    if succs.is_none() {
        xa_append_fast(reverse(cold_acc), reverse(hot_acc))
    } else {
        let s = head(succs);
        let cold_p = (if (s >= 0) { (if (s < cold_v.len()) { al_vec_ref(cold_v, s) } else { None }) } else { None });
        if al_truthy(&(cold_p)) {
            xa_air_ra_rpo_split_succs(tail(succs), cold_v, hot_acc, cons(s, cold_acc))
        } else {
            xa_air_ra_rpo_split_succs(tail(succs), cold_v, cons(s, hot_acc), cold_acc)
        }
    }
}

/// Block-id sets for the DFS walks: a fixnum bitmask when the function has at most 60 blocks, else a persistent
/// i64-vec of 32-bit words (an update copies only nblks/32 words, no map node).
pub fn xa_air_ra_bset_new(nblks: Val) -> Val {
    if (nblks <= 60) {
        0
    } else {
        vec![0; (al_wrap(((nblks >> 5) + 1))) as usize]
    }
}

/// True when block `b` is in block set `bs`.
pub fn xa_air_ra_bset_has(bs: Val, b: Val) -> Val {
    if numberp(bs) {
        (!((bs & al_wrap((1 << (b & 63)))) == 0))
    } else {
        (!((al_vec_ref(bs, (b >> 5)) & al_wrap((1 << ((b & 31) & 63)))) == 0))
    }
}

/// Block set `bs` with `b` added.
pub fn xa_air_ra_bset_add(bs: Val, b: Val) -> Val {
    if numberp(bs) {
        (bs | al_wrap((1 << (b & 63))))
    } else {
        let w = (b >> 5);
        i64_vec_set(bs, w, (al_vec_ref(bs, w) | al_wrap((1 << ((b & 31) & 63)))))
    }
}

/// Block set `bs` with `b` removed.
pub fn xa_air_ra_bset_del(bs: Val, b: Val) -> Val {
    if numberp(bs) {
        xa_air_ra_bm_andnot(bs, al_wrap((1 << (b & 63))))
    } else {
        let w = (b >> 5);
        i64_vec_set(bs, w, xa_air_ra_bm_andnot(al_vec_ref(bs, w), al_wrap((1 << ((b & 31) & 63)))))
    }
}

/// Returns the DFS stack depth (frames at/below `hd`, higher = deeper inner loop) of loop header `hd`, or 0 if absent.
/// Higher depth identifies an inner loop header so inner-loop bodies stay contiguous in RPO layout.
// local
fn xa_air_ra_rpo_hd_depth(frames: Val, hd: Val) -> Val {
    if frames.is_none() {
        0
    } else if (head(head(frames)) == hd) {
        xa_list_len(frames)
    } else {
        xa_air_ra_rpo_hd_depth(tail(frames), hd)
    }
}

/// Finds loop headers and in-loop path edges by an explicit-stack DFS from entry, recording each edge's innermost
/// enclosing header depth in `heads` (`parent -> ((child . depth) ...)`).
pub fn xa_air_ra_rpo_heads_loop(stk: Val, blks: Val, nblks: Val, vis: Val, onstk: Val, heads: Val) -> Val {
    if stk.is_none() {
        heads
    } else {
        let top = head(stk);
        let rem_stk = tail(stk);
        let bid = head(top);
        let rem_succs = tail(top);
        if rem_succs.is_none() {
            xa_air_ra_rpo_heads_loop(rem_stk, blks, nblks, vis, xa_air_ra_bset_del(onstk, bid), heads)
        } else {
            let s = head(rem_succs);
            let nstk = cons(cons(bid, tail(rem_succs)), rem_stk);
            if ((s < 0) || (s >= nblks)) {
                xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, heads)
            } else if al_truthy(&(xa_air_ra_bset_has(onstk, s))) {
                let d = xa_air_ra_rpo_hd_depth(nstk, s);
                let nh = xa_air_ra_rpo_mark_path(nstk, s, d, heads);
                xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, nh)
            } else if al_truthy(&(xa_air_ra_bset_has(vis, s))) {
                xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, heads)
            } else {
                xa_air_ra_rpo_heads_loop(cons(cons(s, (al_vec_ref(blks, s))[5]), nstk), blks, nblks, xa_air_ra_bset_add(vis, s), xa_air_ra_bset_add(onstk, s), heads)
            }
        }
    }
}

/// Recorded innermost loop depth for edge `(* -> s)` in alist `al`, or 0 when outside all loops.
// local
fn xa_air_ra_rpo_edge_depth(s: Val, al: Val) -> Val {
    if al.is_none() {
        0
    } else if (head(head(al)) == s) {
        tail(head(al))
    } else {
        xa_air_ra_rpo_edge_depth(s, tail(al))
    }
}

/// Splits successors into `(cold-list . hot-list)` preserving original order in each partition.
// local
fn xa_air_ra_rpo_part_cold(succs: Val, cold_v: Val, cold_acc: Val, hot_acc: Val) -> Val {
    if succs.is_none() {
        cons(reverse(cold_acc), reverse(hot_acc))
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < cold_v.len()) && al_truthy(&(al_vec_ref(cold_v, s)))) {
            xa_air_ra_rpo_part_cold(tail(succs), cold_v, cons(s, cold_acc), hot_acc)
        } else {
            xa_air_ra_rpo_part_cold(tail(succs), cold_v, cold_acc, cons(s, hot_acc))
        }
    }
}

/// DFS successor order of block `bid`: cold successors first, then hot ones ordered by ascending innermost loop depth
/// so reverse postorder keeps inner loop bodies contiguous right after their header and before exit/outer-loop paths.
pub fn xa_air_ra_rpo_order_succs(bid: Val, blks: Val, cold_v: Val, heads: Val, nblks: Val) -> Val {
    let part = xa_air_ra_rpo_part_cold((al_vec_ref(blks, bid))[5], cold_v, None, None);
    let cold = head(part);
    let hot = tail(part);
    let hot1 = if (pairp(hot) && pairp(tail(hot)) && heads.contains_key(bid)) {
        xa_air_ra_rpo_sort_hot(hot, heads.get(bid), None)
    } else {
        hot
    };
    if cold.is_none() {
        hot1
    } else {
        xa_append_fast(cold, hot1)
    }
}

/// Iterative explicit-stack DFS building reverse postorder over reachable CFG blocks.
pub fn xa_air_ra_rpo_dfs_loop(stk: Val, blks: Val, cold_v: Val, heads: Val, nblks: Val, vis: Val, rpo: Val) -> Val {
    if stk.is_none() {
        cons(vis, rpo)
    } else {
        let top = head(stk);
        let rem_stk = tail(stk);
        let bid = head(top);
        let rem_succs = tail(top);
        if rem_succs.is_none() {
            xa_air_ra_rpo_dfs_loop(rem_stk, blks, cold_v, heads, nblks, vis, cons(bid, rpo))
        } else {
            let s = head(rem_succs);
            let nstk = cons(cons(bid, tail(rem_succs)), rem_stk);
            if ((s >= 0) && (s < nblks) && (!(al_truthy(&(xa_air_ra_bset_has(vis, s)))))) {
                let ssuccs = xa_air_ra_rpo_order_succs(s, blks, cold_v, heads, nblks);
                xa_air_ra_rpo_dfs_loop(cons(cons(s, ssuccs), nstk), blks, cold_v, heads, nblks, xa_air_ra_bset_add(vis, s), rpo)
            } else {
                xa_air_ra_rpo_dfs_loop(nstk, blks, cold_v, heads, nblks, vis, rpo)
            }
        }
    }
}

/// Appends RPO traversals of any unreachable blocks after reachable blocks so every block gets a linear span.
pub fn xa_air_ra_rpo_unreached_loop(i: Val, nblks: Val, blks: Val, cold_v: Val, heads: Val, vis: Val, acc: Val) -> Val {
    if (i >= nblks) {
        acc
    } else if (!(al_truthy(&(xa_air_ra_bset_has(vis, i))))) {
        let ssuccs = xa_air_ra_rpo_order_succs(i, blks, cold_v, heads, nblks);
        let res = xa_air_ra_rpo_dfs_loop(vec![cons(i, ssuccs)], blks, cold_v, heads, nblks, xa_air_ra_bset_add(vis, i), None);
        xa_air_ra_rpo_unreached_loop(al_wrap((i + 1)), nblks, blks, cold_v, heads, head(res), xa_append_fast(acc, tail(res)))
    } else {
        xa_air_ra_rpo_unreached_loop(al_wrap((i + 1)), nblks, blks, cold_v, heads, vis, acc)
    }
}

/// Computes the linear block order for interval numbering with entry block 0 first and cold/unreachable blocks last.
pub fn xa_air_ra_rpo_order(mfn: Val) -> Val {
    let blks = mfn[3];
    xa_air_ra_rpo_order_cv(mfn, xa_air_ra_rpo_cold_vec_loop(blks, 0, blks.len(), None))
}

/// In-place block set of `nblks` (more than 60) blocks holding block 0.
// local
// !unique: -> !i64-vec
fn xa_air_ra_bset_u0(nblks: Val) -> Vec<i64> {
    i64_vec_set(vec![0; (al_wrap(((nblks >> 5) + 1))) as usize], 0, 1)
}

/// xa-air-ra-rpo-heads-loop over in-place block sets (`vis`, `onstk`: unique bsets of more than 60 blocks).
// local
// !unique: vis: !i64-vec, onstk: !i64-vec
fn xa_air_ra_rpo_heads_loop_u(stk: Val, blks: Val, nblks: Val, vis: Vec<i64>, onstk: Vec<i64>, heads: Val) -> Val {
    if stk.is_none() {
        heads
    } else {
        let top = head(stk);
        let rem_stk = tail(stk);
        let bid = head(top);
        let rem_succs = tail(top);
        if rem_succs.is_none() {
            xa_air_ra_rpo_heads_loop_u(rem_stk, blks, nblks, vis, i64_vec_set(
                onstk,
                (bid >> 5),
                xa_air_ra_bm_andnot(al_vec_ref(onstk, (bid >> 5)), al_wrap((1 << ((bid & 31) & 63))))
            ), heads)
        } else {
            let s = head(rem_succs);
            let nstk = cons(cons(bid, tail(rem_succs)), rem_stk);
            if ((s < 0) || (s >= nblks)) {
                xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, heads)
            } else if (!((al_vec_ref(onstk, (s >> 5)) & al_wrap((1 << ((s & 31) & 63)))) == 0)) {
                let d = xa_air_ra_rpo_hd_depth(nstk, s);
                let nh = xa_air_ra_rpo_mark_path(nstk, s, d, heads);
                xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, nh)
            } else if (!((al_vec_ref(vis, (s >> 5)) & al_wrap((1 << ((s & 31) & 63)))) == 0)) {
                xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, heads)
            } else {
                xa_air_ra_rpo_heads_loop_u(cons(cons(s, (al_vec_ref(blks, s))[5]), nstk), blks, nblks, i64_vec_set(vis, (s >> 5), (al_vec_ref(vis, (s >> 5)) | al_wrap((1 << ((s & 31) & 63))))), i64_vec_set(onstk, (s >> 5), (al_vec_ref(onstk, (s >> 5)) | al_wrap((1 << ((s & 31) & 63))))), heads)
            }
        }
    }
}

/// xa-air-ra-rpo-dfs-loop then xa-air-ra-rpo-unreached-loop over an in-place visited set `vis` (more than 60 blocks):
/// a finished traversal `rpo` is appended to `acc`, then the next unvisited block from `i` on starts another; returns
/// the whole order.
// local
// !unique: vis: !i64-vec
fn xa_air_ra_rpo_dfs_all_u(stk: Val, i: Val, blks: Val, cold_v: Val, heads: Val, nblks: Val, vis: Vec<i64>, rpo: Val, acc: Val) -> Val {
    if stk.is_none() {
        let acc1 = (if rpo.is_none() { acc } else { xa_append_fast(acc, rpo) });
        if (i >= nblks) {
            acc1
        } else if ((al_vec_ref(vis, (i >> 5)) & al_wrap((1 << ((i & 31) & 63)))) == 0) {
            xa_air_ra_rpo_dfs_all_u(vec![cons(i, xa_air_ra_rpo_order_succs(i, blks, cold_v, heads, nblks))], al_wrap((i + 1)), blks, cold_v, heads, nblks, i64_vec_set(vis, (i >> 5), (al_vec_ref(vis, (i >> 5)) | al_wrap((1 << ((i & 31) & 63))))), None, acc1)
        } else {
            xa_air_ra_rpo_dfs_all_u(None, al_wrap((i + 1)), blks, cold_v, heads, nblks, vis, None, acc1)
        }
    } else {
        let top = head(stk);
        let rem_stk = tail(stk);
        let bid = head(top);
        let rem_succs = tail(top);
        if rem_succs.is_none() {
            xa_air_ra_rpo_dfs_all_u(rem_stk, i, blks, cold_v, heads, nblks, vis, cons(bid, rpo), acc)
        } else {
            let s = head(rem_succs);
            let nstk = cons(cons(bid, tail(rem_succs)), rem_stk);
            if ((s >= 0) &&
                (s < nblks) &&
                ((al_vec_ref(vis, (s >> 5)) & al_wrap((1 << ((s & 31) & 63)))) == 0)) {
                xa_air_ra_rpo_dfs_all_u(cons(cons(s, xa_air_ra_rpo_order_succs(s, blks, cold_v, heads, nblks)), nstk), i, blks, cold_v, heads, nblks, i64_vec_set(vis, (s >> 5), (al_vec_ref(vis, (s >> 5)) | al_wrap((1 << ((s & 31) & 63))))), rpo, acc)
            } else {
                xa_air_ra_rpo_dfs_all_u(nstk, i, blks, cold_v, heads, nblks, vis, rpo, acc)
            }
        }
    }
}

/// xa-air-ra-rpo-order with the per-block cold predicates `cold-v` already computed (in-place visited and on-stack
/// sets above 60 blocks).
pub fn xa_air_ra_rpo_order_cv(mfn: Val, cold_v: Val) -> Val {
    let blks = mfn[3];
    let nblks = blks.len();
    if (nblks == 0) {
        None
    } else if (nblks > 60) {
        let heads = xa_air_ra_rpo_heads_loop_u(vec![cons(0, blks[0][5])], blks, nblks, xa_air_ra_bset_u0(nblks), xa_air_ra_bset_u0(nblks), HashMap::new());
        let s0 = xa_air_ra_rpo_order_succs(0, blks, cold_v, heads, nblks);
        xa_air_ra_rpo_dfs_all_u(vec![cons(0, s0)], 1, blks, cold_v, heads, nblks, xa_air_ra_bset_u0(nblks), None, None)
    } else {
        let s00 = xa_air_ra_bset_add(xa_air_ra_bset_new(nblks), 0);
        let heads = xa_air_ra_rpo_heads_loop(vec![cons(0, blks[0][5])], blks, nblks, s00, s00, HashMap::new());
        let s0 = xa_air_ra_rpo_order_succs(0, blks, cold_v, heads, nblks);
        let res0 = xa_air_ra_rpo_dfs_loop(vec![cons(0, s0)], blks, cold_v, heads, nblks, s00, None);
        let reach_rpo = tail(res0);
        let all_rpo = xa_air_ra_rpo_unreached_loop(1, nblks, blks, cold_v, heads, head(res0), reach_rpo);
        all_rpo
    }
}

/// Fills `pv[b]` with the position of block `b` in the order `ord` (from position `k`); ids outside `pv` are skipped.
// local
// !unique: pv: !i64-vec, -> !i64-vec
fn xa_air_ra_ld_pos_fill(ord: Val, k: i64, pv: Vec<i64>) -> Vec<i64> {
    if ord.is_none() {
        pv
    } else {
        let b = head(ord);
        xa_air_ra_ld_pos_fill(tail(ord), al_wrap((k + 1)), (if ((b >= 0) && (b < pv.len())) { i64_vec_set(pv, b, k) } else { pv }))
    }
}

/// Conses the retreating edges `(h . b)` of block `b` (position `bp`) to its successors `succs` onto `acc`.
pub fn xa_air_ra_ld_edges_succs(succs: Val, b: Val, bp: Val, posv: Val, n: Val, acc: Val) -> Val {
    if succs.is_none() {
        acc
    } else {
        let s = head(succs);
        xa_air_ra_ld_edges_succs(tail(succs), b, bp, posv, n, if ((s >= 0) && (s < n) && (al_vec_ref(posv, s) >= 0) && (al_vec_ref(posv, s) <= bp)) {
            cons(cons(s, b), acc)
        } else {
            acc
        })
    }
}

/// Retreating edges `(header . latch)` of the blocks of `ord`, consed onto `acc`.
pub fn xa_air_ra_ld_edges(ord: Val, blks: Val, posv: Val, n: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        let b = head(ord);
        xa_air_ra_ld_edges(tail(ord), blks, posv, n, xa_air_ra_ld_edges_succs((al_vec_ref(blks, b))[5], b, al_vec_ref(posv, b), posv, n, acc))
    }
}

/// Conses the predecessor entries `pv[base + k]` for `k` in [k, e) (xa-air-ra-liv-preds-pv) onto `stk`.
pub fn xa_air_ra_ld_preds(pv: Val, base: Val, k: Val, e: Val, stk: Val) -> Val {
    if (k >= e) {
        stk
    } else {
        xa_air_ra_ld_preds(pv, base, al_wrap((k + 1)), e, cons(al_vec_ref(pv, al_wrap((base + k))), stk))
    }
}

/// Natural-loop walk of header `h` (position `hp`) over the vector `dm` (`dm[b]`: depth, `dm[n + b]`: the last
/// header walk that reached b, plus one): pops `stk`, and a block first reached in this walk, not above h in the
/// order, gains one depth level and, unless it is h, pushes its predecessors (table `pv`).
// local
// !unique: dm: !i64-vec, -> !i64-vec
fn xa_air_ra_ld_walk(stk: Val, h: i64, hp: i64, posv: Val, pv: Val, n: i64, dm: Vec<i64>) -> Vec<i64> {
    if stk.is_none() {
        dm
    } else {
        let b = head(stk);
        if ((al_vec_ref(dm, al_wrap((n + b))) == al_wrap((h + 1))) || (al_vec_ref(posv, b) < hp)) {
            xa_air_ra_ld_walk(tail(stk), h, hp, posv, pv, n, dm)
        } else {
            let d = al_vec_ref(dm, b);
            xa_air_ra_ld_walk(if (b == h) {
                tail(stk)
            } else {
                xa_air_ra_ld_preds(pv, al_wrap((2 * n)), xa_air_ra_lp_start(pv, b), al_vec_ref(pv, b), tail(stk))
            }, h, hp, posv, pv, n, i64_vec_set(i64_vec_set(dm, al_wrap((n + b)), al_wrap((h + 1))), b, al_wrap((d + 1))))
        }
    }
}

/// The leading latches of header `h` in the header-sorted edges `hl`, consed onto `acc`: `(latches . rest)`.
pub fn xa_air_ra_ld_latches(hl: Val, h: Val, acc: Val) -> Val {
    if (pairp(hl) && (head(head(hl)) == h)) {
        xa_air_ra_ld_latches(tail(hl), h, cons(tail(head(hl)), acc))
    } else {
        cons(acc, hl)
    }
}

/// One natural-loop walk per header of the header-sorted retreating edges `hl`, started from its latches.
// local
// !unique: dm: !i64-vec, -> !i64-vec
fn xa_air_ra_ld_groups(hl: Val, posv: Val, pv: Val, n: i64, dm: Vec<i64>) -> Vec<i64> {
    if hl.is_none() {
        dm
    } else {
        let h = head(head(hl));
        let g = xa_air_ra_ld_latches(hl, h, vec![h]);
        xa_air_ra_ld_groups(tail(g), posv, pv, n, xa_air_ra_ld_walk(head(g), h, al_vec_ref(posv, h), posv, pv, n, dm))
    }
}

/// Natural-loop nesting depth of every block of `blks` laid out in `ord`: an i64-vec whose slot b is block b's depth
/// (the slots past the block count are walk scratch), or nil when the order has no retreating edge (no loop).
pub fn xa_air_ra_loop_depths(ord: Val, blks: Val) -> Val {
    let n = blks.len();
    let posv = xa_air_ra_ld_pos_fill(ord, 0, vec![-1; (n) as usize]);
    let hl = xa_air_ra_ld_edges(ord, blks, posv, n, None);
    if hl.is_none() {
        None
    } else {
        xa_air_ra_ld_groups(xa_air_ra_sort_car(hl), posv, xa_air_ra_liv_preds_pv(blks, n), n, vec![0; (al_wrap((2 * n))) as usize])
    }
}

/// Block indices named by the `blk-ref` and `sw-arm` operands of `args` (`bm`: block name -> index), consed onto `acc`.
pub fn xa_air_ra_xc_refs(args: Val, bm: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        let r = (if al_eq(tag, sym("blk-ref")) { a } else { (if al_eq(tag, sym("sw-arm")) { xa_air_v_op_arg2(a) } else { None }) });
        let id = if (pairp(r) && al_eq(xa_air_v_op_tag(r), sym("blk-ref"))) {
            bm.get(xa_air_v_op_arg1(r))
        } else {
            None
        };
        xa_air_ra_xc_refs(tail(args), bm, (if id.is_none() { acc } else { cons(id, acc) }))
    }
}

/// True for the call ops x86-64 MIR turns into cold safepoints in a cold block (xa-be-x64-mir-cold-call).
pub fn xa_air_ra_xc_call_op_p(op: Val) -> Val {
    ((op == "call") || ((op == "call.u") || ((op == "call.rt") || (op == "call.clo"))))
}

/// Scans instructions [i, n) of a block: `(vec refs ncalls region-p)`, the block references of their operands consed
/// onto `refs`, the number of calls added to `ncalls`, and whether a catch or arena region opens.
pub fn xa_air_ra_xc_scan(insts: Val, i: Val, n: Val, bm: Val, refs: Val, ncalls: Val, region: Val) -> Val {
    if (i >= n) {
        vec![refs, ncalls, region]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let call_p = xa_air_ra_xc_call_op_p(op);
        xa_air_ra_xc_scan(insts, al_wrap((i + 1)), n, bm, xa_air_ra_xc_refs(xa_air_inst_args(ins), bm, refs), (if al_truthy(&(call_p)) { al_wrap((ncalls + 1)) } else { ncalls }), if al_truthy(&(region)) {
            region
        } else {
            ((op == "h.catch.enter") || (op == "h.arena.enter"))
        })
    }
}

/// `(vec succs calls region-p)` of AIR blocks [i, n): successor index lists (a superset of the CFG edges: every block
/// reference of the terminator and the instructions), per-block call counts (0 for a block ending in `trap` or
/// `unreachable`, whose calls never resume), and whether a region or handler exists.
pub fn xa_air_ra_xc_blocks(blocks: Val, i: Val, n: Val, bm: Val, succs: Val, calls: Val, region: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(succs)), reverse(calls), region]
    } else {
        let blk = al_vec_ref(blocks, i);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let sc = xa_air_ra_xc_scan(insts, 0, xa_air_v_ninsts(insts), bm, xa_air_ra_xc_refs((if tm.is_none() { None } else { xa_air_term_args(tm) }), bm, None), 0, None);
        let top = (if tm.is_none() { "trap" } else { xa_air_term_op(tm).to_string() });
        let trap_p = ((top == "trap") || (top == "unreachable"));
        let ba = xa_air_blk_attrs(blk);
        xa_air_ra_xc_blocks(blocks, al_wrap((i + 1)), n, bm, cons(sc[0], succs), cons((if al_truthy(&(trap_p)) { 0 } else { sc[1] }), calls), if al_truthy(&(region)) {
            region
        } else {
            al_or(sc[2], || (if pairp(ba) { xa_air_v_has_attr_p(ba, "handler") } else { None }))
        })
    }
}

/// Adds block `b` to the predecessor list of each successor in `ss` (`preds`: index -> list, one entry per edge).
pub fn xa_air_ra_xc_add_preds(ss: Val, b: Val, preds: Val) -> Val {
    if ss.is_none() {
        preds
    } else {
        xa_air_ra_xc_add_preds(tail(ss), b, map_put(preds, head(ss), cons(b, preds.get(head(ss)))))
    }
}

/// `(preds . degs)` of the successor vector `sv` from index i: predecessor lists and out-degrees by block index.
pub fn xa_air_ra_xc_preds(sv: Val, i: Val, n: Val, preds: Val, degs: Val) -> Val {
    if (i >= n) {
        cons(preds, degs)
    } else {
        xa_air_ra_xc_preds(sv, al_wrap((i + 1)), n, xa_air_ra_xc_add_preds(al_vec_ref(sv, i), i, preds), map_put(degs, i, xa_list_len(al_vec_ref(sv, i))))
    }
}

/// Lowers the out-degree of every predecessor in `ps` and queues the ones left with none: `(degs . q)`.
pub fn xa_air_ra_xc_dec(ps: Val, degs: Val, q: Val) -> Val {
    if ps.is_none() {
        cons(degs, q)
    } else {
        let k = al_wrap((degs.get(head(ps)) - 1));
        xa_air_ra_xc_dec(tail(ps), map_put(degs, head(ps), k), (if (k == 0) { cons(head(ps), q) } else { q }))
    }
}

/// Peels from the successor-free blocks queued in `q` every block whose successors all peel: the result `b -> t` holds
/// exactly the blocks that reach no cycle (and so belong to no loop).
pub fn xa_air_ra_xc_peel(q: Val, preds: Val, degs: Val, done: Val) -> Val {
    if q.is_none() {
        done
    } else if done.contains_key(head(q)) {
        xa_air_ra_xc_peel(tail(q), preds, degs, done)
    } else {
        let r = xa_air_ra_xc_dec(preds.get(head(q)), degs, tail(q));
        xa_air_ra_xc_peel(tail(r), preds, head(r), map_put(done, head(q), true))
    }
}

/// Block indices in [i, n) whose out-degree in `degs` is 0 (`want-p`) or with no `done` entry (otherwise).
pub fn xa_air_ra_xc_pick(degs: Val, done: Val, want_p: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else if al_truthy(&((if al_truthy(&(want_p)) { (degs.get(i) == 0) } else { (!done.contains_key(i)) }))) {
        xa_air_ra_xc_pick(degs, done, want_p, al_wrap((i + 1)), n, cons(i, acc))
    } else {
        xa_air_ra_xc_pick(degs, done, want_p, al_wrap((i + 1)), n, acc)
    }
}

/// Blocks reached from the worklist `wl` along the successor vector `sv`, added to `seen` (`b -> t`).
pub fn xa_air_ra_xc_reach(wl: Val, sv: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else if seen.contains_key(head(wl)) {
        xa_air_ra_xc_reach(tail(wl), sv, seen)
    } else {
        xa_air_ra_xc_reach(xa_rev_prepend(al_vec_ref(sv, head(wl)), tail(wl)), sv, map_put(seen, head(wl), true))
    }
}

/// In-degree map `b -> k` of blocks [i, n) from the predecessor lists `preds`.
pub fn xa_air_ra_xc_indeg(preds: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_ra_xc_indeg(preds, al_wrap((i + 1)), n, map_put(m, i, xa_list_len(preds.get(i))))
    }
}

/// Forward peel from the predecessor-free blocks queued in `q`: every block whose predecessors all peel. The result
/// `b -> t` holds exactly the blocks that no cycle reaches (the region ahead of every loop).
pub fn xa_air_ra_xc_fpeel(q: Val, sv: Val, indeg: Val, acc: Val) -> Val {
    if q.is_none() {
        acc
    } else if acc.contains_key(head(q)) {
        xa_air_ra_xc_fpeel(tail(q), sv, indeg, acc)
    } else {
        let r = xa_air_ra_xc_dec(al_vec_ref(sv, head(q)), indeg, tail(q));
        xa_air_ra_xc_fpeel(tail(r), sv, head(r), map_put(acc, head(q), true))
    }
}

/// The worklist `ks` followed by the successors (in `sv`) of each of its blocks.
pub fn xa_air_ra_xc_with_succs(ks: Val, sv: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_ra_xc_with_succs(tail(ks), sv, cons(head(ks), xa_rev_prepend(al_vec_ref(sv, head(ks)), acc)))
    }
}

/// Exit-region (`done`) blocks reached from the worklist `wl` along `sv` without leaving the exit region, added to `seen`.
pub fn xa_air_ra_xc_reach_in(wl: Val, sv: Val, done: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else if (seen.contains_key(head(wl)) || (!done.contains_key(head(wl)))) {
        xa_air_ra_xc_reach_in(tail(wl), sv, done, seen)
    } else {
        xa_air_ra_xc_reach_in(xa_rev_prepend(al_vec_ref(sv, head(wl)), tail(wl)), sv, done, map_put(seen, head(wl), true))
    }
}

/// Exit-region blocks some path from the entry reaches without passing a loop: those reached, inside the exit region,
/// from the blocks no cycle reaches (`preds`: predecessor lists, `sv`: successor vector).
pub fn xa_air_ra_xc_bypass(sv: Val, preds: Val, n: Val, done: Val) -> Val {
    let ahead = xa_air_ra_xc_fpeel(xa_air_ra_xc_pick(xa_air_ra_xc_indeg(preds, 0, n, HashMap::new()), None, true, 0, n, None), sv, xa_air_ra_xc_indeg(preds, 0, n, HashMap::new()), HashMap::new());
    xa_air_ra_xc_reach_in(xa_air_ra_xc_with_succs(map_keys(ahead), sv, None), sv, done, HashMap::new())
}

/// `(marks . ncalls)`: marks (`acc`: index -> t) each non-entry, not yet cold block of [i, n) with calls (`calls`, the
/// per-block counts from index i) that reaches no cycle (`done`) and is reached only through one (`seen` holds it,
/// `byp` does not), and their calls.
pub fn xa_air_ra_xc_cands(blocks: Val, i: Val, n: Val, calls: Val, done: Val, seen: Val, byp: Val, acc: Val, k: Val) -> Val {
    if (i >= n) {
        cons(acc, k)
    } else {
        let ba = xa_air_blk_attrs(al_vec_ref(blocks, i));
        let ok = (
            (i > 0) &&
            (
                (head(calls) > 0) &&
                (
                    done.contains_key(i) &&
                    (
                        seen.contains_key(i) &&
                        ((!byp.contains_key(i)) && (!(pairp(ba) && al_truthy(&(xa_air_v_has_attr_p(ba, "cold"))))))
                    )
                )
            )
        );
        xa_air_ra_xc_cands(blocks, al_wrap((i + 1)), n, tail(calls), done, seen, byp, (if al_truthy(&(ok)) { map_put(acc, i, true) } else { acc }), (if al_truthy(&(ok)) { al_wrap((k + head(calls))) } else { k }))
    }
}

/// Adds the names of the (name type) entries `ps` (block parameters or instruction destinations) to the set `d`.
pub fn xa_air_ra_xc_name_set(ps: Val, d: Val) -> Val {
    if ps.is_none() {
        d
    } else {
        xa_air_ra_xc_name_set(tail(ps), map_put(d, xa_air_v_param_name(head(ps)), true))
    }
}

/// The set `d` plus every name defined in the `done` blocks of [i, n): the values the exit region computes itself.
pub fn xa_air_ra_xc_region_defs(blocks: Val, i: Val, n: Val, done: Val, d: Val) -> Val {
    if (i >= n) {
        d
    } else if (!done.contains_key(i)) {
        xa_air_ra_xc_region_defs(blocks, al_wrap((i + 1)), n, done, d)
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, i));
        xa_air_ra_xc_region_defs(blocks, al_wrap((i + 1)), n, done, xa_air_ra_xc_inst_defs(insts, 0, xa_air_v_ninsts(insts), xa_air_ra_xc_name_set(xa_air_blk_params(al_vec_ref(blocks, i)), d)))
    }
}

/// The set `d` plus the destination names of instructions [i, n).
pub fn xa_air_ra_xc_inst_defs(insts: Val, i: Val, n: Val, d: Val) -> Val {
    if (i >= n) {
        d
    } else {
        xa_air_ra_xc_inst_defs(insts, al_wrap((i + 1)), n, xa_air_ra_xc_name_set(xa_air_inst_dsts(xa_air_v_inst_at(insts, i)), d))
    }
}

/// True when a name of `vs` is a raw (neither `val` nor SIMD) value from outside the exit region; `dv` is `(defs .
/// valtbl)`, the names the region defines and the function's value table.
pub fn xa_air_ra_xc_any_out_p(vs: Val, dv: Val) -> Val {
    if vs.is_none() {
        None
    } else if ((!head(dv).contains_key(head(vs))) &&
        al_truthy(&({
            let ty = xa_air_v_val_type(head(vs), tail(dv));
            let r = xa_air_ra_norm_rep((if ty.is_none() { "val" } else { ty }));
            (!((r == "val") || (r == "simd")))
        }))) {
        true
    } else {
        xa_air_ra_xc_any_out_p(tail(vs), dv)
    }
}

/// Index just past the first call among instructions [i, n), or n without one.
pub fn xa_air_ra_xc_after_call(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        n
    } else if al_truthy(&(xa_air_ra_xc_call_op_p((xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string()))) {
        al_wrap((i + 1))
    } else {
        xa_air_ra_xc_after_call(insts, al_wrap((i + 1)), n)
    }
}

/// True when block `blk` reads a raw value from outside the exit region (`dv`, xa-air-ra-xc-any-out-p) from
/// instruction `i` on, or in its terminator.
pub fn xa_air_ra_xc_blk_out_p(blk: Val, i: Val, dv: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    al_or(
        xa_air_ra_xc_insts_out_p(insts, i, xa_air_v_ninsts(insts), dv),
        || (if (!tm.is_none()) { xa_air_ra_xc_any_out_p(xa_air_v_term_vars(tm), dv) } else { None })
    )
}

/// True when an instruction of [i, n) reads a raw value from outside the exit region (`dv`).
pub fn xa_air_ra_xc_insts_out_p(insts: Val, i: Val, n: Val, dv: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_ra_xc_any_out_p(xa_air_v_inst_vars(xa_air_v_inst_at(insts, i)), dv))) {
        true
    } else {
        xa_air_ra_xc_insts_out_p(insts, al_wrap((i + 1)), n, dv)
    }
}

/// True when an exit-region (`done`) block of the worklist `wl`, or one it reaches, reads a raw value from outside the
/// exit region (`dv`).
pub fn xa_air_ra_xc_reach_out_p(wl: Val, blocks: Val, sv: Val, done: Val, dv: Val, seen: Val) -> Val {
    if wl.is_none() {
        None
    } else if (seen.contains_key(head(wl)) || (!done.contains_key(head(wl)))) {
        xa_air_ra_xc_reach_out_p(tail(wl), blocks, sv, done, dv, seen)
    } else if al_truthy(&(xa_air_ra_xc_blk_out_p(al_vec_ref(blocks, head(wl)), 0, dv))) {
        true
    } else {
        xa_air_ra_xc_reach_out_p(xa_rev_prepend(al_vec_ref(sv, head(wl)), tail(wl)), blocks, sv, done, dv, map_put(seen, head(wl), true))
    }
}

/// `(marks . ncalls)` restricted to the candidates `ks` (calls per block in the vector `cv`) after whose first call a
/// raw value from outside the exit region (`dv`) is read, in the block or in exit blocks it reaches.
pub fn xa_air_ra_xc_gainers(ks: Val, blocks: Val, sv: Val, done: Val, dv: Val, cv: Val, acc: Val, k: Val) -> Val {
    if ks.is_none() {
        cons(acc, k)
    } else {
        let b = head(ks);
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let g = al_or(
            xa_air_ra_xc_blk_out_p(al_vec_ref(blocks, b), xa_air_ra_xc_after_call(insts, 0, xa_air_v_ninsts(insts)), dv),
            || xa_air_ra_xc_reach_out_p(al_vec_ref(sv, b), blocks, sv, done, dv, HashMap::new())
        );
        xa_air_ra_xc_gainers(tail(ks), blocks, sv, done, dv, cv, (if al_truthy(&(g)) { map_put(acc, b, true) } else { acc }), (if al_truthy(&(g)) { al_wrap((k + al_vec_ref(cv, b))) } else { k }))
    }
}

/// Blocks [i, n) as a vector, with "cold" added to the attributes of the blocks marked in `mk`.
pub fn xa_air_ra_xc_mark(blocks: Val, i: Val, n: Val, mk: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, i);
        xa_air_ra_xc_mark(blocks, al_wrap((i + 1)), n, mk, cons(
            if mk.contains_key(i) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_blk_term(blk),
                    cons("cold", xa_air_blk_attrs(blk))
                )
            } else {
                blk
            },
            acc
        ))
    }
}

/// True for the targets whose cold-block calls become cold safepoints: x86-64 when `r12` is pinned (the no-heap-regs twin
/// descriptors unpin it) and AArch64, whose no-heap-regs exclusion is per call (xa-be-a64-mir-cold-call).
pub fn xa_air_ra_tgt_cold_calls_p(target: Val) -> Val {
    let nm = xa_air_ra_tgt_name(target);
    al_or(
        (if (nm == "x86-64") { xa_air_ra_tgt_is_pinned_p(target, "r12") } else { None }),
        || (nm == "aarch64")
    )
}

/// `air-fn` with its loop-exit call blocks that gain marked `cold` (section 3c) on targets with cold-safepoint calls
/// (xa-air-ra-tgt-cold-calls-p), or `air-fn` itself when there are none, they hold more than 2 calls, or it has a
/// handler, catch or arena region.
pub fn xa_air_ra_xc_mark_exit_calls(air_fn: Val, target: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_fn);
    let n = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((n < 2) || (!al_truthy(&(xa_air_ra_tgt_cold_calls_p(target))))) {
        air_fn
    } else {
        let bi0 = xa_air_fn_blkidx(air_fn);
        let bmap = if (mapp(bi0) && (bi0.len() == n)) {
            bi0
        } else {
            xa_air_ra_bridge_blk_map_loop(blocks, 0, n, HashMap::new())
        };
        if (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, n, bmap))))) {
            air_fn
        } else {
            let bi = xa_air_ra_xc_blocks(blocks, 0, n, bmap, None, None, None);
            let pd = if al_truthy(&(bi[2])) {
                None
            } else {
                xa_air_ra_xc_preds(bi[0], 0, n, HashMap::new(), HashMap::new())
            };
            let done = if pd.is_none() {
                None
            } else {
                xa_air_ra_xc_peel(xa_air_ra_xc_pick(tail(pd), None, true, 0, n, None), head(pd), tail(pd), HashMap::new())
            };
            let cands = if (done.is_none() || (done.len() == n)) {
                cons(HashMap::new(), 0)
            } else {
                xa_air_ra_xc_cands(blocks, 0, n, bi[1], done, xa_air_ra_xc_reach(xa_air_ra_xc_pick(None, done, None, 0, n, None), bi[0], HashMap::new()), xa_air_ra_xc_bypass(bi[0], head(pd), n, done), HashMap::new(), 0)
            };
            let mk = if (head(cands).len() == 0) {
                cands
            } else {
                xa_air_ra_xc_gainers(map_keys(head(cands)), blocks, bi[0], done, cons(xa_air_ra_xc_region_defs(blocks, 0, n, done, HashMap::new()), xa_air_fn_valtbl(air_fn)), xa_air_list_to_vec(bi[1]), HashMap::new(), 0)
            };
            if ((head(mk).len() == 0) || (tail(mk) > 2)) {
                air_fn
            } else {
                xa_air_mk_fn(
                    xa_air_fn_name(air_fn),
                    xa_air_fn_params(air_fn),
                    xa_air_fn_rets(air_fn),
                    xa_air_fn_effects(air_fn),
                    xa_air_fn_caps(air_fn),
                    xa_air_ra_xc_mark(blocks, 0, n, head(mk), None),
                    xa_air_fn_valtbl(air_fn),
                    xa_air_fn_valord(air_fn),
                    xa_air_fn_blkidx(air_fn),
                    xa_air_fn_attrs(air_fn)
                )
            }
        }
    }
}

/// Copy-coalescing register hint (index) for `iv`: among the registers of its edge-copy partners (the sources copied
/// into this block parameter, then the parameters it is copied into) that `iv` fits in, the one held by the most
/// partners (each partner sharing it turns one edge copy into a self-move; a source live only up to its block's end-1
/// never meets the parameter's ranges); -1 when none qualifies.
pub fn xa_air_ra_lx_partner(iv: Val, cmask: Val, active: Val, rs: Val, s: Val, cm: Val, loc_map: Val, idx_m: Val) -> Val {
    let ein = xa_air_ra_iv_ein(iv);
    let eout = xa_air_ra_iv_eout(iv);
    if (ein.is_none() && eout.is_none()) {
        -1
    } else {
        let locs = if eout.is_none() {
            xa_air_ra_lx_partner_idxs(ein, loc_map, idx_m, None)
        } else {
            xa_air_ra_lx_partner_idxs(eout, loc_map, idx_m, (if ein.is_none() { None } else { xa_air_ra_lx_partner_idxs(ein, loc_map, idx_m, None) }))
        };
        if locs.is_none() {
            -1
        } else {
            let eligible = xa_air_ra_bm_andnot(cmask, cm);
            if (eligible == 0) {
                -1
            } else if tail(locs).is_none() {
                let i = head(locs);
                if ((!((eligible & al_wrap((1 << (i & 63)))) == 0)) &&
                    al_truthy(&(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s)))) {
                    i
                } else {
                    -1
                }
            } else {
                let counts = if (nth(8, locs)).is_none() {
                    locs
                } else {
                    {
                        let a: Vec<i64> = vec![0; (active.len()) as usize]; // !unique
                        xa_air_ra_lx_partner_hist(locs, a)
                    }
                };
                xa_air_ra_lx_partner_best(reverse(locs), counts, eligible, active, rs, s, -1, 0)
            }
        }
    }
}

/// Prepends the register indices of the partners `ps` held in registers to `acc`.
pub fn xa_air_ra_lx_partner_idxs(ps: Val, loc_map: Val, idx_m: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let l = loc_map.get(head(ps));
        let i = (if stringp(l) { idx_m.get(l) } else { None });
        xa_air_ra_lx_partner_idxs(tail(ps), loc_map, idx_m, (if i.is_none() { acc } else { cons(i, acc) }))
    }
}

/// Number of occurrences of register index `x` in a short partner list.
pub fn xa_air_ra_lx_count_eq(x: Val, xs: Val, k: Val) -> Val {
    if xs.is_none() {
        k
    } else if (x == head(xs)) {
        xa_air_ra_lx_count_eq(x, tail(xs), al_wrap((k + 1)))
    } else {
        xa_air_ra_lx_count_eq(x, tail(xs), k)
    }
}

/// Count a large fan-in once in a dense register-indexed histogram. The vector is unique while building it.
// local
// !unique: counts: !i64-vec, -> !i64-vec
fn xa_air_ra_lx_partner_hist(ps: Val, counts: Vec<i64>) -> Vec<i64> {
    if ps.is_none() {
        counts
    } else {
        let i = head(ps);
        let n = al_vec_ref(counts, i);
        xa_air_ra_lx_partner_hist(tail(ps), i64_vec_set(counts, i, al_wrap((n + 1))))
    }
}

/// Visit only the first occurrence of each eligible register. A strict count comparison preserves
/// the original edge order as the tie breaker, including when some candidate registers do not fit.
pub fn xa_air_ra_lx_partner_best(ps: Val, all: Val, eligible: Val, active: Val, rs: Val, s: Val, best: Val, best_k: Val) -> Val {
    if (ps.is_none() || (eligible == 0)) {
        best
    } else {
        let i = head(ps);
        let bit = al_wrap((1 << (i & 63)));
        if ((eligible & bit) == 0) {
            xa_air_ra_lx_partner_best(tail(ps), all, eligible, active, rs, s, best, best_k)
        } else {
            let k = (if pairp(all) { xa_air_ra_lx_count_eq(i, all, 0) } else { al_vec_ref(all, i) });
            let rest_mask = al_wrap((eligible - bit));
            if ((k > best_k) && al_truthy(&(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s)))) {
                xa_air_ra_lx_partner_best(tail(ps), all, rest_mask, active, rs, s, i, k)
            } else {
                xa_air_ra_lx_partner_best(tail(ps), all, rest_mask, active, rs, s, best, best_k)
            }
        }
    }
}

/// Key of the edge copy `dst <- src` in the edge-copy weight map (both vreg IDs below 2^24).
pub fn xa_air_ra_ecw_key(d: Val, s: Val) -> Val {
    (al_wrap((d << 24)) | s)
}

/// Adds weight `w` to every `(dst . src)` pair of `pairs` in the edge-copy weight map `m`.
pub fn xa_air_ra_ecw_pairs(pairs: Val, w: Val, m: Val) -> Val {
    if pairs.is_none() {
        m
    } else {
        let k = xa_air_ra_ecw_key(head(head(pairs)), tail(head(pairs)));
        let c = m.get(k);
        xa_air_ra_ecw_pairs(tail(pairs), w, map_put(m, k, (if c.is_none() { w } else { al_wrap((c + w)) })))
    }
}

/// Adds the edge copies `ecs` (`(succ pairs)` entries of one block) at weight `w`.
pub fn xa_air_ra_ecw_ecs(ecs: Val, w: Val, m: Val) -> Val {
    if ecs.is_none() {
        m
    } else {
        xa_air_ra_ecw_ecs(tail(ecs), w, xa_air_ra_ecw_pairs(nth(1, head(ecs)), w, m))
    }
}

/// Edge-copy weight map over the blocks of `ord` (loop depths `dv`): each copy weighs its source block's spill weight.
pub fn xa_air_ra_ecw_blks(ord: Val, blks: Val, dv: Val, m: Val) -> Val {
    if ord.is_none() {
        m
    } else {
        let blk = al_vec_ref(blks, head(ord));
        xa_air_ra_ecw_blks(tail(ord), blks, dv, if blk[6].is_none() {
            m
        } else {
            xa_air_ra_ecw_ecs(blk[6], xa_air_ra_w_blk_bw(blk, head(ord), dv), m)
        })
    }
}

/// Extends linear-scan context `cx` with slot 14 (edge-copy weights), slot 15 (partner-before-tie flag on non-x86-64),
/// slots 16 and 17 (tie-children and edge-copy maps), and slot 18 (hot-end position excluding cold tail blocks for
/// active-range spill density).
pub fn xa_air_ra_lx_loop_cx(cx: Val, target: Val, ord: Val, blks: Val, blk_spans: Val, nv: Val, ivs: Val) -> Val {
    if ((nv >= 16777216) || (!(al_truthy(&(xa_air_ra_has_any_ecs_p(ord, blks)))))) {
        cx
    } else {
        let ch = xa_air_ra_chain_maps(ivs, HashMap::new(), HashMap::new());
        vec![
            cx[0],
            cx[1],
            cx[2],
            cx[3],
            cx[4],
            cx[5],
            cx[6],
            cx[7],
            cx[8],
            cx[9],
            cx[10],
            cx[11],
            cx[12],
            cx[13],
            xa_air_ra_ecw_blks(ord, blks, xa_air_ra_loop_depths(ord, blks), HashMap::new()),
            (!(xa_air_ra_tgt_name(target) == "x86-64")),
            head(ch),
            tail(ch),
            xa_air_ra_hot_end(ord, blks, blk_spans, -1)
        ]
    }
}

/// `(children . eouts)` of the intervals `ivs`: vreg -> the vregs whose primary or commutative tie hint names it, and
/// vreg -> the block parameters it is edge-copied into (only for vregs with some).
pub fn xa_air_ra_chain_maps(ivs: Val, ch: Val, eo: Val) -> Val {
    if ivs.is_none() {
        cons(ch, eo)
    } else {
        let iv = head(ivs);
        let vid = iv[0];
        let t0 = iv[7];
        let t2 = xa_air_ra_iv_tied2(iv);
        let ch1 = (if numberp(t0) { map_put(ch, t0, cons(vid, ch.get(t0))) } else { ch });
        let ch2 = (if (numberp(t2) && (!(t2 == t0))) { map_put(ch1, t2, cons(vid, ch1.get(t2))) } else { ch1 });
        let out = xa_air_ra_iv_eout(iv);
        xa_air_ra_chain_maps(tail(ivs), ch2, (if out.is_none() { eo } else { map_put(eo, vid, out) }))
    }
}

/// Lookahead coalescing hint for `iv`: the register of the heaviest already-allocated block parameter reachable from `iv`
/// via tie hints and multi-hop edge-copy chains (breadth first, up to 12 visits) that `iv` fits in and is eligible; -1 if none.
pub fn xa_air_ra_lx_chain_partner(iv: Val, cmask: Val, active: Val, rs: Val, s: Val, cm: Val, loc_map: Val, idx_m: Val, cx: Val) -> Val {
    if (cx.len() < 18) {
        -1
    } else {
        let eligible = xa_air_ra_bm_andnot(cmask, cm);
        if (eligible == 0) {
            -1
        } else {
            xa_air_ra_lx_chain_partner_core(iv, iv[0], eligible, active, rs, s, loc_map, idx_m, cx)
        }
    }
}

/// Breadth-first walk of xa-air-ra-lx-chain-partner over queue `q` (then `nq`), skipping visited vregs in `seen`.
pub fn xa_air_ra_chain_walk(q: Val, nq: Val, seen: Val, k: Val, ch: Val, eo: Val, ecw: Val, eligible: Val, active: Val, rs: Val, s: Val, loc_map: Val, idx_m: Val) -> Val {
    if (k <= 0) {
        -1
    } else if q.is_none() {
        if nq.is_none() {
            -1
        } else {
            xa_air_ra_chain_walk(reverse(nq), None, seen, k, ch, eo, ecw, eligible, active, rs, s, loc_map, idx_m)
        }
    } else if al_truthy(&(xa_air_ra_memq_int(head(q), seen))) {
        xa_air_ra_chain_walk(tail(q), nq, seen, k, ch, eo, ecw, eligible, active, rs, s, loc_map, idx_m)
    } else {
        let v = head(q);
        let outs = eo.get(v);
        let r = xa_air_ra_chain_fit(outs, v, ecw, eligible, active, rs, s, loc_map, idx_m, -1, 0);
        if (r >= 0) {
            r
        } else {
            xa_air_ra_chain_walk(tail(q), xa_rev_prepend(ch.get(v), xa_rev_prepend(outs, nq)), cons(v, seen), al_wrap((k - 1)), ch, eo, ecw, eligible, active, rs, s, loc_map, idx_m)
        }
    }
}

/// Heaviest eligible register held by an allocated parameter in `ps` (copied from `src`) that ranges `rs` fit in, or -1.
pub fn xa_air_ra_chain_fit(ps: Val, src: Val, ecw: Val, eligible: Val, active: Val, rs: Val, s: Val, loc_map: Val, idx_m: Val, best: Val, best_w: Val) -> Val {
    if ps.is_none() {
        best
    } else {
        let q = head(ps);
        let l = loc_map.get(q);
        let i = (if stringp(l) { idx_m.get(l) } else { None });
        let w0 = (if ecw.is_none() { 1 } else { ecw.get(xa_air_ra_ecw_key(q, src)) });
        let w = (if w0.is_none() { 1 } else { w0 });
        if ((!i.is_none()) &&
            (w > best_w) &&
            (!((eligible & al_wrap((1 << (i & 63)))) == 0)) &&
            al_truthy(&(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s)))) {
            xa_air_ra_chain_fit(tail(ps), src, ecw, eligible, active, rs, s, loc_map, idx_m, i, w)
        } else {
            xa_air_ra_chain_fit(tail(ps), src, ecw, eligible, active, rs, s, loc_map, idx_m, best, best_w)
        }
    }
}

/// True when the context ranks edge-copy partners above soft copy hints (xa-air-ra-lx-loop-cx slot 15).
pub fn xa_air_ra_lx_partner_first_p(cx: Val) -> Val {
    (if (cx.len() > 15) { cx[15] } else { None })
}

/// Edge-copy partner register (xa-air-ra-lx-partner-w) taken ahead of the tie hints, or -1: on AArch64 any partner
/// (xa-air-ra-lx-partner-first-p), elsewhere only a callee-saved one for an interval live across a call or cold
/// safepoint, which a caller-saved tie register would make the save plan store and reload around every such call.
pub fn xa_air_ra_lx_partner_pre(iv: Val, cmask: Val, active: Val, rs: Val, s: Val, cm: Val, loc_map: Val, idx_m: Val, cx: Val) -> Val {
    if al_truthy(&(xa_air_ra_lx_partner_first_p(cx))) {
        xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
    } else if ((cx.len() < 15) || (!al_truthy(&(xa_air_ra_iv_crosses_any_p(iv))))) {
        -1
    } else {
        let p = xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
        if ((p >= 0) && ((cx[10] & al_wrap((1 << (p & 63)))) == 0)) {
            p
        } else {
            -1
        }
    }
}

/// Adds weight `w` to register index `i` in the first-seen ordered `(idx . weight)` list `acc` (`out`: the entries
/// already passed, reversed), appending a new entry for an unseen index.
pub fn xa_air_ra_pw_bump(acc: Val, i: Val, w: Val, out: Val) -> Val {
    if acc.is_none() {
        xa_rev_prepend(out, vec![cons(i, w)])
    } else if (head(head(acc)) == i) {
        xa_rev_prepend(out, cons(cons(i, al_wrap((tail(head(acc)) + w))), tail(acc)))
    } else {
        xa_air_ra_pw_bump(tail(acc), i, w, cons(head(acc), out))
    }
}

/// Accumulates the eligible registers of the partners `ps` of `vid` with their edge weights (`in-p`: `ps` are the
/// sources copied into `vid`, else the parameters `vid` is copied into); a copy missing from `ecw` weighs 1.
pub fn xa_air_ra_pw_add(ps: Val, vid: Val, in_p: Val, loc_map: Val, idx_m: Val, ecw: Val, eligible: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let q = head(ps);
        let l = loc_map.get(q);
        let i = (if stringp(l) { idx_m.get(l) } else { None });
        xa_air_ra_pw_add(tail(ps), vid, in_p, loc_map, idx_m, ecw, eligible, if (i.is_none() || ((eligible & al_wrap((1 << (i & 63)))) == 0)) {
            acc
        } else {
            {
                let w = ecw.get((if al_truthy(&(in_p)) { xa_air_ra_ecw_key(vid, q) } else { xa_air_ra_ecw_key(q, vid) }));
                xa_air_ra_pw_bump(acc, i, (if w.is_none() { 1 } else { w }), None)
            }
        })
    }
}

/// Heaviest register of the first-seen ordered `(idx . weight)` list `ws` that `rs` fits in (the earliest on ties),
/// or -1.
pub fn xa_air_ra_pw_best(ws: Val, active: Val, rs: Val, s: Val, best: Val, best_w: Val) -> Val {
    if ws.is_none() {
        best
    } else if ((tail(head(ws)) > best_w) &&
        al_truthy(&(xa_air_ra_lx_fits_p(al_vec_ref(active, head(head(ws))), rs, s)))) {
        xa_air_ra_pw_best(tail(ws), active, rs, s, head(head(ws)), tail(head(ws)))
    } else {
        xa_air_ra_pw_best(tail(ws), active, rs, s, best, best_w)
    }
}

/// Edge-weighted copy-coalescing hint (register index) for `iv`: among the eligible registers of its allocated edge-copy
/// partners that it fits in, the one whose partners' copies carry the largest total edge weight (ties keep the
/// xa-air-ra-lx-partner order); xa-air-ra-lx-partner itself without a weight map; -1 when none qualifies.
pub fn xa_air_ra_lx_partner_w(iv: Val, cmask: Val, active: Val, rs: Val, s: Val, cm: Val, loc_map: Val, idx_m: Val, cx: Val) -> Val {
    let ecw = (if (cx.len() > 14) { cx[14] } else { None });
    let ein = xa_air_ra_iv_ein(iv);
    let eout = xa_air_ra_iv_eout(iv);
    if (ein.is_none() && eout.is_none()) {
        -1
    } else if ecw.is_none() {
        xa_air_ra_lx_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m)
    } else {
        let eligible = xa_air_ra_bm_andnot(cmask, cm);
        let vid = iv[0];
        if (eligible == 0) {
            -1
        } else {
            let ws = xa_air_ra_pw_add(eout, vid, None, loc_map, idx_m, ecw, eligible, xa_air_ra_pw_add(ein, vid, true, loc_map, idx_m, ecw, eligible, None));
            xa_air_ra_pw_best(ws, active, rs, s, -1, 0)
        }
    }
}

/// Free candidate (xa-air-ra-lx-pick-free) that avoids a fresh callee-saved register: when the first free candidate
/// is callee-saved (outside the caller mask, context slot 10) and not yet used (state slot 4), a free callee-saved
/// register already used by another interval (its prologue save is paid anyway) is taken instead. Interval candidates
/// are tried in their pool order, so caller-saved registers still come first and call-free leaf functions gain no
/// saves; -1 when no candidate is free.
/// Free candidate register index for `iv`, taking `used` mask directly (zero `st` boxing).
pub fn xa_air_ra_lx_pick_free_cs_u(cands: Val, active: Val, rs: Val, s: Val, cm: Val, cx: Val, used: i64, vid: Val) -> Val {
    let r = xa_air_ra_lx_pick_free(cands, active, rs, s, cm, cx[11], vid);
    let bit = (if (r < 0) { 0 } else { al_wrap((1 << (r & 63))) });
    if ((bit == 0) || (!((cx[10] & bit) == 0)) || (!((used & bit) == 0))) {
        r
    } else {
        let r2 = xa_air_ra_lx_free_pass(
            cands,
            active,
            rs,
            s,
            (cm | al_wrap((-1 - xa_air_ra_bm_andnot(used, cx[10])))),
            None,
            vid
        );
        if (r2 >= 0) {
            r2
        } else {
            r
        }
    }
}

pub fn xa_air_ra_lx_pick_free_cs(cands: Val, active: Val, rs: Val, s: Val, cm: Val, cx: Val, st: Val, vid: Val) -> Val {
    xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, st[4], vid)
}

/// True when the AIR-L instruction `op dsts args` is an `f64` constant (`(l.bitcast (type f64) (i bits))`) that one
/// register instruction rebuilds on `tname`, cheaper than a stack reload: `+0.0` (all bits clear, never `-0.0`) on both
/// targets (x86-64 `pxor`, AArch64 `movi`) and on AArch64 every `fmov` 8-bit immediate (0.5, 1.0, -1.25, ...).
pub fn xa_air_ra_remat_f64_p(op: Val, dsts: Val, args: Val, tname: Val) -> Val {
    if (op == "l.bitcast") {
        if pairp(dsts) {
            if tail(dsts).is_none() {
                if ((nth(1, head(dsts))).to_string() == "f64") {
                    if pairp(args) {
                        if pairp(tail(args)) {
                            if tail(tail(args)).is_none() {
                                if pairp(head(args)) {
                                    if al_eq(head(head(args)), sym("imm-type")) {
                                        if pairp(tail(head(args))) {
                                            if ((nth(1, head(args))).to_string() == "f64") {
                                                {
                                                    let b = nth(1, args);
                                                    if pairp(b) {
                                                        if al_eq(head(b), sym("imm-i")) {
                                                            if pairp(tail(b)) {
                                                                {
                                                                    let bits = nth(1, b);
                                                                    (
                                                                        (bits == 0) ||
                                                                        (
                                                                            (tname == "aarch64") &&
                                                                            (
                                                                                numberp(bits) &&
                                                                                (
                                                                                    (!f64p(bits)) &&
                                                                                    ((bits >= 0) && ((bits < (4294967296 * 4294967296)) && (xa_be_a64_fmov_imm8(bits) >= 0)))
                                                                                )
                                                                            )
                                                                        )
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

/// The pre-allocation split set `split` (name -> t) without its `f64` constants (`defs`: name -> defining instruction)
/// unless `target` is x86-64: there an `f64` live across a call or safepoint always takes a stack slot, while AArch64
/// keeps it in a callee-saved FP register whose one save beats a rebuild at every use (a spill still triggers the
/// spill-driven retry, xa-air-ra-remat-fn).
pub fn xa_air_ra_remat_presplit_keep(split: Val, defs: Val, target: Val) -> Val {
    if (xa_air_ra_tgt_name(target) == "x86-64") {
        split
    } else {
        xa_air_ra_remat_keep_val(map_keys(split), defs, split)
    }
}

/// `split` without the names of `ks` whose definition in `defs` is not an `h.const`.
pub fn xa_air_ra_remat_keep_val(ks: Val, defs: Val, split: Val) -> Val {
    if ks.is_none() {
        split
    } else if (xa_air_inst_op(defs.get(head(ks))).to_string() == "h.const") {
        xa_air_ra_remat_keep_val(tail(ks), defs, split)
    } else {
        xa_air_ra_remat_keep_val(tail(ks), defs, map_del(split, head(ks)))
    }
}

/// AArch64 coalescing preference kind of a single-def AIR-L op (first character after `l.` is `c`), in the encoding of
/// xa-air-ra-op-hint-kind: 3 (prefer the first operand's register, then the second's) for the three-address integer and
/// float ALU ops and 1 for the unary ones, so a value updated in a loop keeps its register when its old value dies at the
/// update and the backedge copy becomes a self-move; else 0. Only a preference: the operands need no tie.
pub fn xa_air_ra_a64_hint_kind(op: Val, c: Val) -> Val {
    if (c == 97) {
        if ((op == "l.add") || (op == "l.and")) {
            3
        } else {
            0
        }
    } else if (c == 115) {
        if ((op == "l.sub") || (op == "l.shl") || (op == "l.shr") || (op == "l.sar")) {
            3
        } else {
            0
        }
    } else if (c == 111) {
        if (op == "l.or") {
            3
        } else {
            0
        }
    } else if (c == 120) {
        if (op == "l.xor") {
            3
        } else {
            0
        }
    } else if (c == 109) {
        if (op == "l.mul") {
            3
        } else {
            0
        }
    } else if (c == 110) {
        if ((op == "l.not") || (op == "l.neg")) {
            1
        } else {
            0
        }
    } else if (c == 102) {
        if ((op == "l.fadd") ||
            (op == "l.fsub") ||
            (op == "l.fmul") ||
            (op == "l.fdiv") ||
            (op == "l.fmin") ||
            (op == "l.fmax")) {
            3
        } else {
            0
        }
    } else {
        0
    }
}

/// AIR-L remat fixture: `+0.0` and `fmov`-immediate `f64` constants (k of them past the first two) live across two calls.
pub fn xa_air_ra_bs_remat_f64_src(k: Val) -> Val {
    concat("(func rm_f64 ((x val) (w f64)) -> (f64) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((x val) (w f64)) (= (z0 f64) (l.bitcast (type f64) (i 0))) ", "(= (z1 f64) (l.bitcast (type f64) (i 4607182418800017408))) ", xa_air_ra_bs_rf64_defs(0, k, ""), "(= (r1 val) (call g x)) (= (a0 f64) (l.fadd w z0)) (= (r2 val) (call g r1)) (= (b0 f64) (l.fmul a0 z1)) ", xa_air_ra_bs_rf64_uses(0, k, ""), "(= (c f64) (l.fadd b", k.to_string(), " z0)) (ret c)))")
}

/// Definitions `q<i> = 0.5 * (i + 2)` (exact `fmov` immediates for i < 14) for i in [i, k).
pub fn xa_air_ra_bs_rf64_defs(i: Val, k: Val, acc: Val) -> Val {
    if (i >= k) {
        acc
    } else {
        xa_air_ra_bs_rf64_defs(al_wrap((i + 1)), k, concat(acc, "(= (q", i.to_string(), " f64) (l.bitcast (type f64) (i ", xa_air_ra_bs_rf64_bits(i).to_string(), "))) "))
    }
}

/// IEEE-754 bits of `0.5 * (i + 2)` for 0 <= i < 14 (1.0 through 7.5).
pub fn xa_air_ra_bs_rf64_bits(i: Val) -> Val {
    nth(
        i,
        vec![
            4607182418800017408,
            4609434218613702656,
            4611686018427387904,
            4612811918334230528,
            4613937818241073152,
            4615063718147915776,
            4616189618054758400,
            4617315517961601024,
            4617878467915022336,
            4618441417868443648,
            4619004367821864960,
            4619567317775286272,
            4620130267728707584,
            4620693217682128896
        ]
    )
}

/// Uses `b<i+1> = b<i> + q<i>` after the calls for i in [i, k).
pub fn xa_air_ra_bs_rf64_uses(i: Val, k: Val, acc: Val) -> Val {
    if (i >= k) {
        acc
    } else {
        xa_air_ra_bs_rf64_uses(al_wrap((i + 1)), k, concat(acc, "(= (b", (al_wrap((i + 1))).to_string(), " f64) (l.fadd b", i.to_string(), " q", i.to_string(), ")) "))
    }
}

/// True when no rematerializable `f64` constant of the final function `fn1` (allocation `ra1` of `mfn1`) lives in a
/// stack slot.
pub fn xa_air_ra_bs_rf64_none_left_p(fn1: Val, mfn1: Val, ra1: Val, target: Val) -> Val {
    let sc = xa_air_ra_remat_scan_blks(
        xa_air_fn_blocks(fn1),
        0,
        xa_air_fn_blocks(fn1).len(),
        xa_air_ra_tgt_name(target),
        HashMap::new(),
        HashMap::new()
    );
    ((xa_air_ra_remat_spilled(
        mfn1[2],
        0,
        mfn1[2].len(),
        xa_air_ra_res_loc_map(ra1),
        nth(0, sc),
        HashMap::new(),
        HashMap::new()
    )).len() == 0)
}

/// One target's `f64` remat check through the backend allocation `rm` (xa-be-x64-ra-remat / xa-be-a64-ra-remat):
/// the function was split, the frame is strictly smaller than the unsplit allocation's, the post-RA checker accepts it
/// and no cheap `f64` constant is left in a stack slot.
pub fn xa_air_ra_bs_rf64_ok_p(air_fn: Val, mir0: Val, rm: Val, target: Val) -> Val {
    let ra0 = xa_air_ra_allocate(nth(0, mir0), target);
    let mfn1 = nth(0, nth(1, rm));
    let ra1 = nth(2, rm);
    if (!(al_eq(nth(0, rm), air_fn))) {
        if (xa_air_ra_res_total_frame_bytes(ra1) < xa_air_ra_res_total_frame_bytes(ra0)) {
            if (!((head(xa_air_ra_check_result(mfn1, target, ra1))).is_none())) {
                xa_air_ra_bs_rf64_none_left_p(nth(0, rm), mfn1, ra1, target)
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

/// Bench-suite group: x86-64 splits `+0.0` across calls before allocation (no callee-saved FP register), AArch64 keeps
/// the two-constant fixture in callee-saved FP registers (unsplit) and rematerializes the spilled `fmov` immediates of
/// the 12-constant fixture by the spill-driven retry, both with a clean post-RA check and a smaller frame.
pub fn xa_air_ra_bs_remat_f64(tx64: Val, ta64: Val) -> Val {
    let f0 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(0)))));
    let f12 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(12)))));
    if al_truthy(&(xa_air_ra_bs_rf64_ok_p(f0, xa_be_x64_build_mir(f0, tx64), xa_be_x64_ra_remat(f0, None, true, tx64, None), tx64))) {
        if al_eq(xa_air_ra_remat_presplit(f0, ta64), f0) {
            xa_air_ra_bs_rf64_ok_p(f12, xa_be_a64_build_mir_with_scan(f12, ta64, None), xa_be_a64_ra_remat(f12, None, true, ta64, None), ta64)
        } else {
            None
        }
    } else {
        None
    }
}

/// AIR-L loop-coalescing fixture 1: four `val` accumulators updated through raw arithmetic and re-tagged with
/// `l.fix.word`, so every update can stay in its loop parameter's register.
pub fn xa_air_ra_bs_lc_src1() -> Val {
    concat("(func lc ((n val) (i val) (a val) (b val) (c val)) -> (val) (attrs (effects div)) ", "(block entry ((n val) (i val) (a val) (b val) (c val)) (jump hd i a b c)) ", "(block hd ((i1 val) (a1 val) (b1 val) (c1 val)) (attrs loop-header) ", "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) ", "(block body () (= (la i64) (l.val.bits a1)) (= (lb i64) (l.val.bits b1)) (= (lc i64) (l.val.bits c1)) ", "(= (ni i64) (l.add li (i 8))) (= (na i64) (l.add la li)) (= (nb i64) (l.xor lb (i 16))) ", "(= (nc i64) (l.sub lc (i 24))) (= (vc val) (l.fix.word nc) (attr tag0 t)) ", "(= (vb val) (l.fix.word nb) (attr tag0 t)) (= (va val) (l.fix.word na) (attr tag0 t)) ", "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va vb vc)) ", "(block ex () (= (r1 i64) (l.val.bits a1)) (= (r2 i64) (l.val.bits b1)) (= (r3 i64) (l.add r1 r2)) ", "(= (r val) (l.fix.word r3)) (ret r)))")
}

/// AIR-L loop-coalescing fixture 2: a loop join whose parameter is fed by a hot fast path and two cold runtime calls (both
/// results in the return register), so the edge weights, not the partner count, steer the parameter to the hot value.
pub fn xa_air_ra_bs_lc_src2() -> Val {
    concat("(func lj ((n val) (i val) (a val)) -> (val) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((n val) (i val) (a val)) (jump hd i a)) ", "(block hd ((i1 val) (a1 val)) (attrs loop-header) ", "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) ", "(block body () (= (la i64) (l.val.bits a1)) (= (sh i64) (l.shl la (i 1))) (= (ov b1) (l.lt sh la)) ", "(br ov cold1 chk)) ", "(block chk () (= (z b1) (l.eq sh (i 0))) (br z cold2 hot)) ", "(block hot () (= (vf val) (l.fix.word sh) (attr tag0 t)) (jump join vf)) ", "(block cold1 () (attrs cold) (= (vb val) (call.rt (sym rt_i64_to_val) sh)) (jump join vb)) ", "(block cold2 () (attrs cold) (= (vc val) (call.rt (sym rt_i64_to_val) la)) (jump join vc)) ", "(block join ((p val)) (= (lp i64) (l.val.bits p)) (= (na i64) (l.and lp (i 65528))) ", "(= (ni i64) (l.add li (i 8))) (= (va val) (l.fix.word na) (attr tag0 t)) ", "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va)) ", "(block ex () (ret a1)))")
}

/// True when the vregs named `a` and `b` share one register in the backend allocation `rm` (`(air-fn mir-res ra-res)`).
pub fn xa_air_ra_bs_lc_same_p(rm: Val, a: Val, b: Val) -> Val {
    let vmap = nth(1, nth(1, rm));
    let lm = xa_air_ra_res_loc_map(nth(2, rm));
    let la = lm.get(xa_air_ra_vmap_get(vmap, a));
    (stringp(la) && (la == lm.get(xa_air_ra_vmap_get(vmap, b))))
}

/// One target's loop-coalescing check of the backend allocation `rm` of a fixture: the post-RA checker accepts it,
/// the allocator sees the loop, the hot loop blocks need at most `max-movs` register moves and (when `a` is a name) vregs `a` and `b` share a register.
pub fn xa_air_ra_bs_lc_ok_p(rm: Val, target: Val, max_movs: Val, a: Val, b: Val) -> Val {
    let mfn = nth(0, nth(1, rm));
    let res = nth(2, rm);
    if (!((head(xa_air_ra_check_result(mfn, target, res))).is_none())) {
        if (!((xa_air_ra_loop_depths(xa_air_ra_res_order(res), mfn[3])).is_none())) {
            if (nth(1, xa_air_ra_loop_stats_res(mfn, res, xa_air_ra_ls_fw(rm, target))) <= max_movs) {
                (if a.is_none() { true } else { xa_air_ra_bs_lc_same_p(rm, a, b) })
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

/// Bench-suite group: the loop accumulators of fixture 1 keep their registers across the backedge (x86-64: only the
/// induction update, whose old value is still read, moves; AArch64: one move), and the join parameter of fixture 2
/// shares the hot path's register (the moves go to the cold call edges) on both targets.
pub fn xa_air_ra_bs_loop_coalesce(tx64: Val, ta64: Val) -> Val {
    let f1 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_lc_src1()))));
    let f2 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_lc_src2()))));
    if al_truthy(&(xa_air_ra_bs_lc_ok_p(xa_be_x64_ra_remat(f1, None, true, tx64, None), tx64, 2, None, None))) {
        if al_truthy(&(xa_air_ra_bs_lc_ok_p(xa_be_a64_ra_remat(f1, None, true, ta64, None), ta64, 1, None, None))) {
            if al_truthy(&(xa_air_ra_bs_lc_ok_p(xa_be_x64_ra_remat(f2, None, true, tx64, None), tx64, 2, "p", "sh"))) {
                xa_air_ra_bs_lc_ok_p(xa_be_a64_ra_remat(f2, None, true, ta64, None), ta64, 4, "p", "sh")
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

/// Loop depth of block `b` under the depth vector `dv` (nil: no loop), 0 for a cold block.
pub fn xa_air_ra_ls_depth(blks: Val, dv: Val, b: Val) -> Val {
    if (dv.is_none() || al_truthy(&((al_vec_ref(blks, b))[2]))) {
        0
    } else {
        al_vec_ref(dv, b)
    }
}

/// `(total . in-loop)` edge-copy moves of the resolved parallel copies `pcs` (`(bid succ movs)` entries).
pub fn xa_air_ra_ls_edge_movs(pcs: Val, blks: Val, dv: Val, tot: Val, lp: Val) -> Val {
    if pcs.is_none() {
        cons(tot, lp)
    } else {
        let pc = head(pcs);
        let k = xa_list_len(nth(2, pc));
        let in_p = (
            (xa_air_ra_ls_depth(blks, dv, nth(0, pc)) > 0) &&
            (xa_air_ra_ls_depth(blks, dv, nth(1, pc)) > 0)
        );
        xa_air_ra_ls_edge_movs(tail(pcs), blks, dv, al_wrap((tot + k)), (if al_truthy(&(in_p)) { al_wrap((lp + k)) } else { lp }))
    }
}

/// Operands of `opnds` whose vreg lives in a stack slot of `loc-map`, added to `acc`.
pub fn xa_air_ra_ls_slot_opnds(opnds: Val, loc_map: Val, acc: Val) -> Val {
    if opnds.is_none() {
        acc
    } else {
        xa_air_ra_ls_slot_opnds(tail(opnds), loc_map, if al_truthy(&(xa_air_ra_any_slot_p(loc_map.get(head(opnds)[1])))) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Register moves operand constraints of `opnds` (uses, or defs with uses `uses`) need under `loc-map`: a fixed
/// register other than the location, or a tied def away from its source.
pub fn xa_air_ra_ls_con_movs(opnds: Val, uses: Val, loc_map: Val, acc: Val) -> Val {
    if opnds.is_none() {
        acc
    } else {
        let o = head(opnds);
        let con = o[2];
        let loc = loc_map.get(o[1]);
        let k = (if (!pairp(con)) { 0 } else { (if al_eq(head(con), sym("fixed")) { (if (loc == nth(1, con)) { 0 } else { 1 }) } else { (if (al_eq(head(con), sym("tied")) && numberp(nth(1, con)) && (nth(1, con) < xa_list_len(uses))) { (if (loc == loc_map.get((nth(nth(1, con), uses))[1])) { 0 } else { 1 }) } else { 0 }) }) });
        xa_air_ra_ls_con_movs(tail(opnds), uses, loc_map, al_wrap((acc + k)))
    }
}

/// 1 when the single-def re-typing instruction `mi` (lowered to a register move) moves between two different
/// locations under `lx` = `#(loc-map fw)`, else 0. An `l.fix.word` counts when `fw` is t (x86-64: two-address, so a
/// different destination costs a move) or holds its def (AArch64: a proven tag makes it a plain move, else one `and`).
pub fn xa_air_ra_ls_copy_mov(mi: Val, lx: Val) -> Val {
    let op = mi[0];
    let uses = mi[1];
    let defs = mi[2];
    let lm = lx[0];
    let fw = lx[1];
    if (pairp(uses) &&
        tail(uses).is_none() &&
        pairp(defs) &&
        tail(defs).is_none() &&
        (al_truthy(&(xa_air_ra_copy_op_p(op))) ||
            ((op == "l.fix.word") &&
                (al_eq(fw, true) || ((!fw.is_none()) && fw.contains_key(head(defs)[1]))))) &&
        (!(lm.get(head(uses)[1]) == lm.get(head(defs)[1])))) {
        1
    } else {
        0
    }
}

/// `(moves . slot-refs)` of the instructions `minsts[i..n)` added to `acc`: constraint and copy moves, and stack-slot
/// operand references (`lx` as in xa-air-ra-ls-copy-mov).
pub fn xa_air_ra_ls_slot_insts(minsts: Val, i: Val, n: Val, lx: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let mi = al_vec_ref(minsts, i);
        let uses = mi[1];
        let defs = mi[2];
        let lm = lx[0];
        let mv = al_wrap((xa_air_ra_ls_copy_mov(mi, lx) + xa_air_ra_ls_con_movs(defs, uses, lm, xa_air_ra_ls_con_movs(uses, uses, lm, 0))));
        xa_air_ra_ls_slot_insts(minsts, al_wrap((i + 1)), n, lx, cons(
            al_wrap((head(acc) + mv)),
            xa_air_ra_ls_slot_opnds(defs, lm, xa_air_ra_ls_slot_opnds(uses, lm, tail(acc)))
        ))
    }
}

/// `(moves . slot-refs)` (xa-air-ra-ls-slot-insts) inside the hot loop blocks of `ord`.
pub fn xa_air_ra_ls_slot_refs(ord: Val, blks: Val, dv: Val, lx: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        let b = head(ord);
        xa_air_ra_ls_slot_refs(tail(ord), blks, dv, lx, if (xa_air_ra_ls_depth(blks, dv, b) > 0) {
            {
                let mis = (al_vec_ref(blks, b))[4];
                xa_air_ra_ls_slot_insts(mis, 0, mis.len(), lx, acc)
            }
        } else {
            acc
        })
    }
}

/// Execution-weighted move cost of an allocation: every edge-copy move, constraint or copy move and stack-slot operand
/// reference of `ord`'s blocks times its block's spill weight (xa-air-ra-w-blk-bw), with edge copies `pcs`.
pub fn xa_air_ra_ls_wcost(ord: Val, blks: Val, dv: Val, lx: Val, pcs: Val, acc: Val) -> Val {
    if pairp(pcs) {
        let pc = head(pcs);
        xa_air_ra_ls_wcost(ord, blks, dv, lx, tail(pcs), al_wrap((acc + al_wrap((xa_list_len(nth(2, pc)) * xa_air_ra_w_blk_bw(al_vec_ref(blks, nth(0, pc)), nth(0, pc), dv))))))
    } else if ord.is_none() {
        acc
    } else {
        let b = head(ord);
        let blk = al_vec_ref(blks, b);
        let mis = blk[4];
        let r = xa_air_ra_ls_slot_insts(mis, 0, mis.len(), lx, cons(0, 0));
        xa_air_ra_ls_wcost(tail(ord), blks, dv, lx, None, al_wrap((acc + al_wrap((al_wrap((head(r) + tail(r))) * xa_air_ra_w_blk_bw(blk, b, dv))))))
    }
}

/// Vreg IDs (under the MIR name map `vmap`) of the `l.fix.word` definitions of `insts[i..n)` with a proven tag
/// (`tag0`), added to `m`.
pub fn xa_air_ra_ls_tag0_insts(insts: Val, i: Val, n: Val, vmap: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let vid = if ((xa_air_inst_op(ins).to_string() == "l.fix.word") &&
                pairp(dsts) &&
                al_truthy(&(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")))) {
            xa_air_ra_vmap_get(vmap, nth(0, head(dsts)))
        } else {
            None
        };
        xa_air_ra_ls_tag0_insts(insts, al_wrap((i + 1)), n, vmap, (if numberp(vid) { map_put(m, vid, true) } else { m }))
    }
}

/// xa-air-ra-ls-tag0-insts over every block of `blocks` from `b`.
pub fn xa_air_ra_ls_tag0(blocks: Val, b: Val, vmap: Val, m: Val) -> Val {
    if (b >= blocks.len()) {
        m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_ra_ls_tag0(blocks, al_wrap((b + 1)), vmap, xa_air_ra_ls_tag0_insts(insts, 0, insts.len(), vmap, m))
    }
}

/// Number of vregs `vregs[i..n)` placed in a stack slot.
pub fn xa_air_ra_ls_n_slots(vregs: Val, i: Val, n: Val, loc_map: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_ra_ls_n_slots(vregs, al_wrap((i + 1)), n, loc_map, if al_truthy(&(xa_air_ra_any_slot_p(loc_map.get((al_vec_ref(vregs, i))[0])))) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Statistics `(edge-movs loop-movs loop-slot-refs slots callee-saves frame-bytes wcost)` of allocation `res` of `mfn`
/// (MIR-level estimates: an instruction may count both a copy and a constraint move, and an operand per reference):
/// all edge-copy moves; the register moves inside hot loop blocks (their outgoing edge copies, unmet fixed and tied
/// constraints and re-typing copies between two registers); the stack-slot operand references there (reloads and spill
/// stores); the stack-slot vregs; the callee-saved registers saved; the frame size; the weighted cost xa-air-ra-ls-wcost
/// (`fw`: the `l.fix.word` move rule of xa-air-ra-ls-copy-mov).
pub fn xa_air_ra_loop_stats_res(mfn: Val, res: Val, fw: Val) -> Val {
    let blks = mfn[3];
    let vregs = mfn[2];
    let ord = xa_air_ra_res_order(res);
    let dv = xa_air_ra_loop_depths(ord, blks);
    let lm = xa_air_ra_res_loc_map(res);
    let lx = vec![lm, fw];
    let em = xa_air_ra_ls_edge_movs(xa_air_ra_res_parcopies(res), blks, dv, 0, 0);
    let sr = xa_air_ra_ls_slot_refs(ord, blks, dv, lx, cons(0, 0));
    vec![
        head(em),
        al_wrap((tail(em) + head(sr))),
        tail(sr),
        xa_air_ra_ls_n_slots(vregs, 0, vregs.len(), lm, 0),
        al_wrap((xa_list_len(xa_air_ra_res_saved_roots(res)) + al_wrap((xa_list_len(xa_air_ra_res_saved_rawsave(res)) + xa_list_len(xa_air_ra_res_saved_fpsave(res)))))),
        xa_air_ra_res_total_frame_bytes(res),
        xa_air_ra_ls_wcost(ord, blks, dv, lx, xa_air_ra_res_parcopies(res), 0)
    ]
}

/// Per-target statistics of AIR-L function `fn` through the backend rematerializing allocations.
pub fn xa_air_ra_loop_stats_fn(fn_: Val, tx: Val, ta: Val) -> Val {
    let rx = xa_be_x64_ra_remat(fn_, None, None, tx, None);
    let ra = xa_be_a64_ra_remat(fn_, None, None, ta, None);
    vec![
        xa_air_fn_name(fn_),
        cons(sym("x64"), xa_air_ra_loop_stats_res(nth(0, nth(1, rx)), nth(2, rx), xa_air_ra_ls_fw(rx, tx))),
        cons(sym("a64"), xa_air_ra_loop_stats_res(nth(0, nth(1, ra)), nth(2, ra), xa_air_ra_ls_fw(ra, ta)))
    ]
}

/// The `l.fix.word` move rule (xa-air-ra-ls-copy-mov) of the backend allocation `rm` (`(air-fn mir-res ra-res)`) on
/// `target`: t on x86-64, else the proven-tag definitions of its final function.
pub fn xa_air_ra_ls_fw(rm: Val, target: Val) -> Val {
    if (xa_air_ra_tgt_name(target) == "x86-64") {
        true
    } else {
        xa_air_ra_ls_tag0(xa_air_fn_blocks(nth(0, rm)), 0, nth(1, nth(1, rm)), HashMap::new())
    }
}

/// Statistics of the `func` forms of `forms` whose names do not start with `xa-` (the embedded standard library).
pub fn xa_air_ra_loop_stats_forms(forms: Val, tx: Val, ta: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else if (pairp(head(forms)) &&
        (xa_air_ident_str(head(head(forms))) == "func") &&
        (!(al_truthy(&(xa_air_ra_parcopy_starts_with_p(xa_air_ident_str(nth(1, head(forms))), "xa-")))))) {
        let pr = xa_air_parse_func(head(forms));
        xa_air_ra_loop_stats_forms(tail(forms), tx, ta, cons(
            if al_truthy(&(head(pr))) {
                xa_air_ra_loop_stats_fn(tail(pr), tx, ta)
            } else {
                vec![xa_air_ident_str(nth(1, head(forms))), sym("error"), tail(pr)]
            },
            acc
        ))
    } else {
        xa_air_ra_loop_stats_forms(tail(forms), tx, ta, acc)
    }
}

/// `--call xa-air-ra-loop-stats --aln-file-arg <air-l>`: per-function loop allocation statistics of an AIR-L module
/// dump (`alien --emit-air-l`, or bare `func` forms), one `(name (x64 ...) (a64 ...))` entry each (fields as
/// xa-air-ra-loop-stats-res), or `(name error msg)` for a function that does not parse.
pub fn xa_air_ra_loop_stats(forms: Val) -> Val {
    let fs = (if (pairp(forms) && pairp(head(forms)) && (xa_air_ident_str(head(head(forms))) == "air-module")) { tail(head(forms)) } else { (if pairp(forms) { forms } else { None }) });
    xa_air_ra_loop_stats_forms(fs, xa_air_ra_target_x64(), xa_air_ra_target_a64(), None)
}

/// Updates `(child . depth)` in alist `al` to keep the maximum enclosing loop depth for `child`.
// local
fn xa_air_ra_rpo_alist_max(al: Val, child: Val, depth: Val, acc: Val) -> Val {
    if al.is_none() {
        cons(cons(child, depth), acc)
    } else if (head(head(al)) == child) {
        xa_rev_prepend(
            acc,
            cons(cons(child, (if (depth > tail(head(al))) { depth } else { tail(head(al)) })), tail(al))
        )
    } else {
        xa_air_ra_rpo_alist_max(tail(al), child, depth, cons(head(al), acc))
    }
}

/// Marks every `(parent -> child)` DFS-path edge from backedge source down to loop header `hd` with `hd`'s depth.
// local
fn xa_air_ra_rpo_mark_path(frames: Val, hd: Val, depth: Val, heads: Val) -> Val {
    if (frames.is_none() || (depth <= 0) || (head(head(frames)) == hd) || tail(frames).is_none()) {
        heads
    } else {
        let child = head(head(frames));
        let parent = head(head(tail(frames)));
        let cur = heads.get(parent);
        xa_air_ra_rpo_mark_path(tail(frames), hd, depth, map_put(heads, parent, xa_air_ra_rpo_alist_max(cur, child, depth, None)))
    }
}

/// Inserts successor `s` (of loop depth `ds`) into `acc` sorted stably by ascending loop depth.
// local
fn xa_air_ra_rpo_ins_depth(s: Val, ds: Val, al: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(cons(s, acc))
    } else if (ds < xa_air_ra_rpo_edge_depth(head(xs), al)) {
        xa_rev_prepend(acc, cons(s, xs))
    } else {
        xa_air_ra_rpo_ins_depth(s, ds, al, tail(xs), cons(head(xs), acc))
    }
}

/// Sorts hot successors stably by ascending innermost loop depth (outer/exit first in DFS -> inner body first in RPO).
// local
fn xa_air_ra_rpo_sort_hot(ss: Val, al: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let s = head(ss);
        xa_air_ra_rpo_sort_hot(tail(ss), al, xa_air_ra_rpo_ins_depth(s, xa_air_ra_rpo_edge_depth(s, al), al, acc, None))
    }
}

/// Builds full per-register occupancy lists `(end . (ranges . iv))` from all register-assigned intervals in `ivs`.
pub fn xa_air_ra_lx_refill_occ(ivs: Val, loc_map: Val, idx_m: Val, occ: Val) -> Val {
    if ivs.is_none() {
        occ
    } else {
        let iv = head(ivs);
        let s = iv[2];
        let loc = (if (s < 0) { None } else { loc_map.get(iv[0]) });
        let i = (if stringp(loc) { idx_m.get(loc) } else { None });
        xa_air_ra_lx_refill_occ(tail(ivs), loc_map, idx_m, if i.is_none() {
            occ
        } else {
            vec_set(occ, i, cons(cons(iv[3], cons(xa_air_ra_iv_ranges(iv), iv)), al_vec_ref(occ, i)))
        })
    }
}

/// Tags each spilled interval with negated spill weight so `xa-air-ra-sort-car` orders heaviest spills first.
// local
fn xa_air_ra_lx_refill_tag(spills: Val, wm: Val, acc: Val) -> Val {
    if spills.is_none() {
        xa_air_ra_sort_car(acc)
    } else {
        let iv = head(spills);
        xa_air_ra_lx_refill_tag(tail(spills), wm, cons(cons(al_wrap((0 - xa_air_ra_iv_weight(iv[0], wm))), iv), acc))
    }
}

/// Picks the first register in `cands` present in `elig` whose full occupancy list in `occ` does not meet `rs`, or -1.
// local
fn xa_air_ra_lx_refill_pick(cands: Val, elig: i64, occ: Val, rs: Val) -> i64 {
    if cands.is_none() {
        -1
    } else {
        let r = head(cands);
        if ((!((elig & al_wrap((1 << (r & 63)))) == 0)) &&
            al_truthy(&(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, r), rs)))) {
            r
        } else {
            xa_air_ra_lx_refill_pick(tail(cands), elig, occ, rs)
        }
    }
}

/// Retries spilled intervals against full occupancy after eviction freed earlier holes (preferring zero-new-save regs).
// local
fn xa_air_ra_lx_refill_loop(pairs: Val, cx: Val, loc_map: Val, occ: Val, used: i64, rem: Val) -> Val {
    if pairs.is_none() {
        vec![loc_map, rem, used, occ]
    } else {
        let p = head(pairs);
        let w = al_wrap((0 - head(p)));
        let iv = tail(p);
        let s = iv[2];
        let code0 = (if (s < 0) { None } else { xa_air_ra_lx_cand_code(iv, cx[3]) });
        if code0.is_none() {
            xa_air_ra_lx_refill_loop(tail(pairs), cx, loc_map, occ, used, cons(iv, rem))
        } else {
            let rs = xa_air_ra_iv_ranges(iv);
            let rp = cx[12];
            let val_p = (code0 == 1);
            let hot = if al_truthy(&(val_p)) {
                (if (!rp.is_none()) { xa_air_ra_raw_hot_p(rp, rs) } else { None })
            } else {
                None
            };
            let code = (if al_truthy(&(hot)) { 9 } else { code0 });
            let cands = al_vec_ref(cx[6], code);
            let pmask = cx[7];
            let cmask = (if al_truthy(&(hot)) { pmask[1] } else { (if (al_truthy(&(val_p)) && cx[13].contains_key(xa_air_ra_iv_class(iv))) { xa_air_ra_bm_andnot(pmask[1], pmask[0]) } else { al_vec_ref(pmask, code) }) });
            let elig = xa_air_ra_bm_andnot(cmask, xa_air_ra_lx_clob_mask(iv, cx));
            let elig1 = (elig & (cx[10] | used));
            let fi = xa_air_ra_lx_cand_idx(iv[6], cx[5], elig1);
            let tl = (if iv[7].is_none() { None } else { loc_map.get(iv[7]) });
            let ti = (if stringp(tl) { xa_air_ra_lx_cand_idx(tl, cx[5], elig1) } else { -1 });
            let pi = if (elig1 == 0) {
                -1
            } else {
                xa_air_ra_lx_partner_w(iv, elig1, occ, rs, s, 0, loc_map, cx[5], cx)
            };
            let r0 = (if ((fi >= 0) && al_truthy(&(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, fi), rs)))) { fi } else { (if ((ti >= 0) && al_truthy(&(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, ti), rs)))) { ti } else { (if (pi >= 0) { pi } else { (if (!(elig1 == 0)) { xa_air_ra_lx_refill_pick(cands, elig1, occ, rs) } else { -1 }) }) }) });
            let r = if ((r0 < 0) && (w >= 40) && (!(elig == elig1))) {
                xa_air_ra_lx_refill_pick(cands, elig, occ, rs)
            } else {
                r0
            };
            if (r < 0) {
                xa_air_ra_lx_refill_loop(tail(pairs), cx, loc_map, occ, used, cons(iv, rem))
            } else {
                xa_air_ra_lx_refill_loop(tail(pairs), cx, map_put(loc_map, iv[0], al_vec_ref(cx[4], r)), vec_set(occ, r, cons(cons(iv[3], cons(rs, iv)), al_vec_ref(occ, r))), (used | al_wrap((1 << (r & 63)))), rem)
            }
        }
    }
}

/// Post-scan spill refill and edge-copy recoalescing: refills spills freed by eviction and recoalesces edge-copy
/// intervals into already-used partner registers (running recoalesce-only when eviction did not run and edges exist).
pub fn xa_air_ra_lx_refill_spills(sorted_ivs: Val, cx: Val, st: Val) -> Val {
    let spills = st[2];
    let wm = st[3];
    if (spills.is_none() || vecp(wm)) {
        if (cx.len() > 16) {
            xa_air_ra_lx_recoal_only(sorted_ivs, cx, st)
        } else {
            st
        }
    } else {
        let n = cx[4].len();
        let occ = xa_air_ra_lx_refill_occ(sorted_ivs, st[0], cx[5], xa_air_list_to_vec(xa_air_ra_lx_nils(n, None)));
        let hk = xa_air_ra_lx_refill_split(xa_air_ra_lx_refill_tag(spills, wm, None), 256, None);
        let res0 = xa_air_ra_lx_refill_loop(head(hk), cx, st[0], occ, st[4], None);
        let res = vec![nth(0, res0), xa_air_ra_lx_refill_rest(tail(hk), nth(1, res0)), nth(2, res0), nth(3, res0)];
        let lm1 = xa_air_ra_lx_recoal_loop(sorted_ivs, cx, nth(0, res), nth(3, res), nth(2, res));
        vec![lm1, st[1], nth(1, res), wm, nth(2, res), st[5]]
    }
}

/// True when AIR-L instruction `ins` is an x86-64 RIP-relative global constant (`imm-t`, `imm-sym`, or empty `imm-str`).
// local
fn xa_air_ra_remat_rip_p(ins: Val) -> Val {
    if (!ins.is_none()) {
        if (xa_air_inst_op(ins).to_string() == "h.const") {
            {
                let args = xa_air_inst_args(ins);
                if pairp(args) {
                    if pairp(head(args)) {
                        {
                            let tag = head(head(args));
                            (al_eq(tag, sym("imm-t")) || (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-str"))))
                        }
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
    } else {
        None
    }
}

/// True when any name in `ks` maps in `defs` to a RIP-relative global constant.
// local
fn xa_air_ra_remat_any_rip_p(ks: Val, defs: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xa_air_ra_remat_rip_p(defs.get(head(ks))))) {
        true
    } else {
        xa_air_ra_remat_any_rip_p(tail(ks), defs)
    }
}

/// Drops all RIP-relative global constants from `split` (preserving immediates and f64 zero).
// local
fn xa_air_ra_remat_drop_rips(ks: Val, defs: Val, split: Val) -> Val {
    if ks.is_none() {
        split
    } else if al_truthy(&(xa_air_ra_remat_rip_p(defs.get(head(ks))))) {
        xa_air_ra_remat_drop_rips(tail(ks), defs, map_del(split, head(ks)))
    } else {
        xa_air_ra_remat_drop_rips(tail(ks), defs, split)
    }
}

/// Increments use counts in `cnts` for every variable in `vns` present in `rips`.
// local
fn xa_air_ra_remat_bump_uses(vns: Val, rips: Val, cnts: Val) -> Val {
    if vns.is_none() {
        cnts
    } else {
        let vn = head(vns);
        xa_air_ra_remat_bump_uses(tail(vns), rips, if rips.contains_key(vn) {
            {
                let c = cnts.get(vn);
                map_put(cnts, vn, (if c.is_none() { 1 } else { al_wrap((c + 1)) }))
            }
        } else {
            cnts
        })
    }
}

/// Counts uses of RIP-relative candidates across instructions `i..n` of one block.
// local
fn xa_air_ra_remat_cnt_insts(insts: Val, i: i64, n: i64, rips: Val, cnts: Val) -> Val {
    if (i >= n) {
        cnts
    } else {
        xa_air_ra_remat_cnt_insts(insts, al_wrap((i + 1)), n, rips, xa_air_ra_remat_bump_uses(xa_air_ra_remat_all_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), rips, cnts))
    }
}

/// Counts uses of RIP-relative candidates across blocks `b..nb`.
// local
fn xa_air_ra_remat_cnt_blks(blocks: Val, b: i64, nb: i64, rips: Val, cnts: Val) -> Val {
    if (b >= nb) {
        cnts
    } else {
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        let c1 = xa_air_ra_remat_cnt_insts(is, 0, is.len(), rips, cnts);
        let tm = xa_air_blk_term(blk);
        xa_air_ra_remat_cnt_blks(blocks, al_wrap((b + 1)), nb, rips, if tm.is_none() {
            c1
        } else {
            xa_air_ra_remat_bump_uses(xa_air_ra_remat_all_vars(xa_air_term_args(tm), None), rips, c1)
        })
    }
}

/// Drops RIP-relative candidates from `split` whose use count in `cnts` exceeds `max-uses`.
// local
fn xa_air_ra_remat_prune_rip_uses(ks: Val, defs: Val, cnts: Val, max_uses: i64, split: Val) -> Val {
    if ks.is_none() {
        split
    } else if (al_truthy(&(xa_air_ra_remat_rip_p(defs.get(head(ks))))) &&
        al_truthy(&({
            let c = cnts.get(head(ks));
            ((!c.is_none()) && (c > max_uses))
        }))) {
        xa_air_ra_remat_prune_rip_uses(tail(ks), defs, cnts, max_uses, map_del(split, head(ks)))
    } else {
        xa_air_ra_remat_prune_rip_uses(tail(ks), defs, cnts, max_uses, split)
    }
}

/// Filters `split` for x86-64 pre-allocation splitting: keeps RIP-relative symbol/t constants only in loop-free
/// functions and with at most 3 uses (preventing loop-sinking and code bloat while freeing callee-saved roots across calls).
pub fn xa_air_ra_remat_presplit_keep_blks(split: Val, defs: Val, target: Val, air_fn: Val) -> Val {
    if (!(xa_air_ra_tgt_name(target) == "x86-64")) {
        xa_air_ra_remat_keep_val(map_keys(split), defs, split)
    } else {
        let ks = map_keys(split);
        if (!(al_truthy(&(xa_air_ra_remat_any_rip_p(ks, defs))))) {
            split
        } else {
            let blocks = xa_air_fn_blocks(air_fn);
            let nb = blocks.len();
            let bi0 = xa_air_fn_blkidx(air_fn);
            let bmap = if (mapp(bi0) && (bi0.len() == nb)) {
                bi0
            } else {
                xa_air_ra_bridge_blk_map_loop(blocks, 0, nb, HashMap::new())
            };
            if al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, bmap))) {
                xa_air_ra_remat_drop_rips(ks, defs, split)
            } else {
                xa_air_ra_remat_prune_rip_uses(ks, defs, xa_air_ra_remat_cnt_blks(blocks, 0, nb, split, HashMap::new()), 3, split)
            }
        }
    }
}

/// True when `op dsts args` is a spilled-only rematerializable `i64` constant `(l.add (i K) (i 0))` (any 64-bit `K` on
/// x86-64 via single-insn `mov`/`movabs`; 16-bit single-insn `movz`/`movn` range on AArch64).
pub fn xa_air_ra_remat_i64_p(op: Val, dsts: Val, args: Val, tname: Val) -> Val {
    if (op == "l.add") {
        if pairp(dsts) {
            if tail(dsts).is_none() {
                if ((nth(1, head(dsts))).to_string() == "i64") {
                    if pairp(args) {
                        if pairp(tail(args)) {
                            if tail(tail(args)).is_none() {
                                if pairp(head(args)) {
                                    if al_eq(head(head(args)), sym("imm-i")) {
                                        if pairp(tail(head(args))) {
                                            if pairp(nth(1, args)) {
                                                if al_eq(head(nth(1, args)), sym("imm-i")) {
                                                    if pairp(tail(nth(1, args))) {
                                                        if (nth(1, nth(1, args)) == 0) {
                                                            {
                                                                let k = nth(1, head(args));
                                                                (numberp(k) && ((!f64p(k)) && ((tname == "x86-64") || ((k >= -65536) && (k < 65536)))))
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

/// True when `ins` is a wide 64-bit `i64` constant (needs 10-byte `movabs` on x86-64).
// local
fn xa_air_ra_remat_wide_i64_p(ins: Val) -> Val {
    if (!ins.is_none()) {
        if (xa_air_inst_op(ins).to_string() == "l.add") {
            {
                let args = xa_air_inst_args(ins);
                if pairp(args) {
                    if pairp(head(args)) {
                        if al_eq(head(head(args)), sym("imm-i")) {
                            {
                                let k = nth(1, head(args));
                                ((k < -2147483648) || (k >= 2147483648))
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Drops wide 64-bit `i64` constants with more than `max-uses` uses from `split` to avoid code bloat.
// local
fn xa_air_ra_remat_prune_wide_i64(ks: Val, defs: Val, cnts: Val, max_uses: i64, split: Val) -> Val {
    if ks.is_none() {
        split
    } else if (al_truthy(&(xa_air_ra_remat_wide_i64_p(defs.get(head(ks))))) &&
        al_truthy(&({
            let c = cnts.get(head(ks));
            ((!c.is_none()) && (c > max_uses))
        }))) {
        xa_air_ra_remat_prune_wide_i64(tail(ks), defs, cnts, max_uses, map_del(split, head(ks)))
    } else {
        xa_air_ra_remat_prune_wide_i64(tail(ks), defs, cnts, max_uses, split)
    }
}

/// True when any key of `ks` maps in `defs` to a wide 64-bit `i64` constant.
// local
fn xa_air_ra_remat_any_wide_i64_p(ks: Val, defs: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xa_air_ra_remat_wide_i64_p(defs.get(head(ks))))) {
        true
    } else {
        xa_air_ra_remat_any_wide_i64_p(tail(ks), defs)
    }
}

/// Prunes high-fanout wide 64-bit `i64` constants (> 8 uses) from spill-driven rematerialization set `split`.
pub fn xa_air_ra_remat_filter_i64(blocks: Val, nb: i64, defs: Val, split: Val) -> Val {
    let ks = map_keys(split);
    if (!(al_truthy(&(xa_air_ra_remat_any_wide_i64_p(ks, defs))))) {
        split
    } else {
        xa_air_ra_remat_prune_wide_i64(ks, defs, xa_air_ra_remat_cnt_blks(blocks, 0, nb, split, HashMap::new()), 8, split)
    }
}

/// Builds a map `vid -> t` for intervals in `ivs` that cross a call or safepoint.
// local
fn xa_air_ra_rvb_cross_map(ivs: Val, m: Val) -> Val {
    if ivs.is_none() {
        m
    } else {
        let iv = head(ivs);
        xa_air_ra_rvb_cross_map(tail(ivs), (if al_truthy(&(xa_air_ra_iv_crosses_any_p(iv))) { map_put(m, iv[0], true) } else { m }))
    }
}

/// Collects x86-64 GPR-resident `val` regs (`rm`), `i64` GPR/crossing-`'spill` locs (`vloc`), and whether any `i64` spilled.
// local
fn xa_air_ra_rvb_locs(vregs: Val, i: i64, n: i64, loc_map: Val, cm: Val, rm: Val, vloc: Val, i64sp: Val) -> Val {
    if (i >= n) {
        vec![rm, vloc, i64sp]
    } else {
        let vr = al_vec_ref(vregs, i);
        let vid = vr[0];
        let rep = vr[2];
        let nm = vr[1];
        let loc = loc_map.get(vid);
        let sp = (if (rep == "i64") { xa_air_ra_any_slot_p(loc) } else { None });
        xa_air_ra_rvb_locs(vregs, al_wrap((i + 1)), n, loc_map, cm, (if ((rep == "val") && stringp(loc)) { map_put(rm, nm, loc) } else { rm }), (if ((rep == "i64") && stringp(loc)) { map_put(vloc, nm, loc) } else { (if (al_truthy(&(sp)) && cm.contains_key(vid)) { map_put(vloc, nm, sym("spill")) } else { vloc }) }), (if al_truthy(&(i64sp)) { i64sp } else { sp }))
    }
}

/// Scans block `b`'s instructions for `(l.val.bits fix_var)` copies (root-split GPR or spilled `i64`), nil on arena ops.
// local
fn xa_air_ra_rvb_scan_insts(insts: Val, i: i64, n: i64, b: i64, valtbl: Val, rm: Val, vloc: Val, defs: Val, bad: Val, vbd: Val, dup: Val) -> Val {
    if (i >= n) {
        cons(vbd, dup)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if ((op == "h.arena.enter") || (op == "h.arena.exit")) {
            None
        } else {
            let ds = xa_air_inst_dsts(ins);
            let as_ = xa_air_inst_args(ins);
            let hit = if (op == "l.val.bits") {
                if pairp(ds) {
                    if tail(ds).is_none() {
                        if ((nth(1, head(ds))).to_string() == "i64") {
                            if pairp(as_) {
                                if tail(as_).is_none() {
                                    if pairp(head(as_)) {
                                        if al_eq(head(head(as_)), sym("var")) {
                                            {
                                                let y = nth(0, head(ds));
                                                let x = nth(1, head(as_));
                                                let ly = vloc.get(y);
                                                let rx = rm.get(x);
                                                let rt = ((rx == "rbx") || ((rx == "r14") || (rx == "r15")));
                                                let ent = (if rx.is_none() { None } else { xa_air_v_val_entry(x, valtbl) });
                                                if (!rx.is_none()) {
                                                    if (!ly.is_none()) {
                                                        if al_truthy(&(if al_eq(ly, sym("spill")) {
                                                                true
                                                            } else {
                                                                (if al_truthy(&(rt)) { (!(ly == rx)) } else { None })
                                                            })) {
                                                            if (!defs.contains_key(x)) {
                                                                if (!defs.contains_key(y)) {
                                                                    if (!bad.contains_key(y)) {
                                                                        (if (!ent.is_none()) { xa_air_v_has_fact_p(nth(2, ent), "fix") } else { None })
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
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            if (!al_truthy(&(hit))) {
                xa_air_ra_rvb_scan_insts(insts, al_wrap((i + 1)), n, b, valtbl, rm, vloc, defs, bad, vbd, dup)
            } else {
                let y = nth(0, head(ds));
                xa_air_ra_rvb_scan_insts(insts, al_wrap((i + 1)), n, b, valtbl, rm, vloc, defs, bad, (if dup.contains_key(y) { vbd } else { (if vbd.contains_key(y) { map_del(vbd, y) } else { map_put(vbd, y, cons(b, ins)) }) }), (if vbd.contains_key(y) { map_put(dup, y, true) } else { dup }))
            }
        }
    }
}

/// Scans blocks `b..nb` for GPR-resident `(l.val.bits fix_var)` copies, returning nil if any block uses arenas.
// local
fn xa_air_ra_rvb_scan_blks(blocks: Val, b: i64, nb: i64, valtbl: Val, rm: Val, vloc: Val, defs: Val, bad: Val, vbd: Val, dup: Val) -> Val {
    if (b >= nb) {
        vbd
    } else {
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_ra_rvb_scan_insts(is, 0, is.len(), b, valtbl, rm, vloc, defs, bad, vbd, dup);
        if r.is_none() {
            None
        } else {
            xa_air_ra_rvb_scan_blks(blocks, al_wrap((b + 1)), nb, valtbl, rm, vloc, defs, bad, head(r), tail(r))
        }
    }
}

/// Updates `(count . cross-blk-p)` in `uc` for uses in `vns` inside block `b`.
// local
fn xa_air_ra_rvb_bump(vns: Val, b: i64, vbd: Val, uc: Val) -> Val {
    if vns.is_none() {
        uc
    } else {
        let vn = head(vns);
        xa_air_ra_rvb_bump(tail(vns), b, vbd, if (!vbd.contains_key(vn)) {
            uc
        } else {
            {
                let cur = uc.get(vn);
                let xb = (!(b == head(vbd.get(vn))));
                map_put(uc, vn, if cur.is_none() {
                    cons(1, xb)
                } else {
                    cons(al_wrap((head(cur) + 1)), al_or(tail(cur), || xb))
                })
            }
        })
    }
}

/// Counts uses and cross-block flag for `vbd` across `insts[i..n)` of block `b`.
// local
fn xa_air_ra_rvb_cnt_insts(insts: Val, i: i64, n: i64, b: i64, vbd: Val, uc: Val) -> Val {
    if (i >= n) {
        uc
    } else {
        xa_air_ra_rvb_cnt_insts(insts, al_wrap((i + 1)), n, b, vbd, xa_air_ra_rvb_bump(xa_air_ra_remat_all_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), b, vbd, uc))
    }
}

/// Counts uses and cross-block flag for `vbd` across blocks `b..nb`.
// local
fn xa_air_ra_rvb_cnt_blks(blocks: Val, b: i64, nb: i64, vbd: Val, uc: Val) -> Val {
    if (b >= nb) {
        uc
    } else {
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let u1 = xa_air_ra_rvb_cnt_insts(is, 0, is.len(), b, vbd, uc);
        xa_air_ra_rvb_cnt_blks(blocks, al_wrap((b + 1)), nb, vbd, if tm.is_none() {
            u1
        } else {
            xa_air_ra_rvb_bump(xa_air_ra_remat_all_vars(xa_air_term_args(tm), None), b, vbd, u1)
        })
    }
}

/// Returns the list of cross-block `l.val.bits` candidate names from `ks` with 1..6 uses.
// local
fn xa_air_ra_rvb_pick(ks: Val, vbd: Val, uc: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let c = uc.get(k);
        xa_air_ra_rvb_pick(tail(ks), vbd, uc, (if ((!c.is_none()) && al_truthy(&(tail(c))) && (head(c) <= 6)) { cons(k, acc) } else { acc }))
    }
}

/// Installs picked `l.val.bits` candidates into `(defs . split)`.
// local
fn xa_air_ra_rvb_install(ks: Val, vbd: Val, defs: Val, split: Val) -> Val {
    if ks.is_none() {
        cons(defs, split)
    } else {
        let k = head(ks);
        xa_air_ra_rvb_install(tail(ks), vbd, map_put(defs, k, tail(vbd.get(k))), map_put(split, k, true))
    }
}

/// On x86-64 `i64`-spilling arena-free loops, rematerializes cross-block `(l.val.bits fix_var)` copies that either
/// hold a duplicate scratch GPR beside a root-GPR `val` or spill across a call/safepoint while their `val` is in a GPR.
pub fn xa_air_ra_remat_vb_x64(blocks: Val, nb: i64, valtbl: Val, vregs: Val, ra_res: Val, defs: Val, bad: Val, split0: Val) -> Val {
    let ivinfo = xa_air_ra_res_ivinfo(ra_res);
    let cm = if ivinfo.is_none() {
        HashMap::new()
    } else {
        xa_air_ra_rvb_cross_map(xa_air_ra_ivinfo_ivs(ivinfo), HashMap::new())
    };
    let ls = xa_air_ra_rvb_locs(vregs, 0, vregs.len(), xa_air_ra_res_loc_map(ra_res), cm, HashMap::new(), HashMap::new(), None);
    let rm = nth(0, ls);
    let vloc = nth(1, ls);
    let i64sp = nth(2, ls);
    if ((!al_truthy(&(i64sp))) || (rm.len() == 0)) {
        cons(defs, split0)
    } else {
        let vbd = xa_air_ra_rvb_scan_blks(blocks, 0, nb, valtbl, rm, vloc, defs, bad, HashMap::new(), HashMap::new());
        if (vbd.is_none() || (vbd.len() == 0)) {
            cons(defs, split0)
        } else {
            let uc = xa_air_ra_rvb_cnt_blks(blocks, 0, nb, vbd, HashMap::new());
            let picked = xa_air_ra_rvb_pick(map_keys(vbd), vbd, uc, None);
            if picked.is_none() {
                cons(defs, split0)
            } else {
                xa_air_ra_rvb_install(picked, vbd, defs, split0)
            }
        }
    }
}

/// End position of the last non-cold block in `ord`, or -1 when `blk-spans` is nil or every block is cold.
pub fn xa_air_ra_hot_end(ord: Val, blks: Val, blk_spans: Val, hi: i64) -> i64 {
    if (ord.is_none() || blk_spans.is_none()) {
        hi
    } else if al_truthy(&((al_vec_ref(blks, head(ord)))[2])) {
        xa_air_ra_hot_end(tail(ord), blks, blk_spans, hi)
    } else {
        let sp = blk_spans.get(head(ord));
        xa_air_ra_hot_end(tail(ord), blks, blk_spans, (if sp.is_none() { hi } else { xa_air_ra_max2(hi, tail(sp)) }))
    }
}

/// Core lookahead walk for `xa-air-ra-lx-chain-partner`, restricting non-crossing multi-hop edge-copy chains to caller-saved.
// local
fn xa_air_ra_lx_chain_partner_core(iv: Val, vid: Val, eligible: Val, active: Val, rs: Val, s: Val, loc_map: Val, idx_m: Val, cx: Val) -> Val {
    let ch = cx[16];
    let eo = cx[17];
    let q_ch = ch.get(vid);
    let r0 = if q_ch.is_none() {
        -1
    } else {
        xa_air_ra_chain_walk(q_ch, None, vec![vid], 12, ch, eo, cx[14], eligible, active, rs, s, loc_map, idx_m)
    };
    if (r0 >= 0) {
        r0
    } else {
        let q_eo = eo.get(vid);
        let e_elig = (if al_truthy(&(xa_air_ra_iv_crosses_any_p(iv))) { eligible } else { (eligible & cx[10]) });
        if ((e_elig == 0) || q_eo.is_none()) {
            -1
        } else {
            xa_air_ra_chain_walk(q_eo, None, vec![vid], 12, ch, eo, cx[14], e_elig, active, rs, s, loc_map, idx_m)
        }
    }
}

/// Stably partitions one contiguous same-start run (`s >= 0`) so intervals with outgoing edge-copy partners come first.
// local
fn xa_air_ra_prio_run(xs: Val, s: i64, hi: Val, lo: Val) -> Val {
    if (pairp(xs) && (head(xs)[2] == s)) {
        let iv = head(xs);
        if (!xa_air_ra_iv_eout(iv).is_none()) {
            xa_air_ra_prio_run(tail(xs), s, cons(iv, hi), lo)
        } else {
            xa_air_ra_prio_run(tail(xs), s, hi, cons(iv, lo))
        }
    } else {
        cons(xa_rev_prepend(hi, reverse(lo)), xs)
    }
}

/// Reorders ties at equal start positions (`s >= 0`) so partnered block params allocate before un-partnered siblings.
pub fn xa_air_ra_prio_same_start(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (tail(xs).is_none() || (head(xs)[2] < 0) || (!(head(xs)[2] == head(tail(xs))[2]))) {
        xa_air_ra_prio_same_start(tail(xs), cons(head(xs), acc))
    } else {
        let pr = xa_air_ra_prio_run(xs, head(xs)[2], None, None);
        xa_air_ra_prio_same_start(tail(pr), xa_rev_prepend(head(pr), acc))
    }
}

/// Total active positions in ascending closed ranges `rs` at or after `from-s`.
pub fn xa_air_ra_ranges_len_from(rs: Val, from_s: i64, acc: i64) -> i64 {
    if rs.is_none() {
        acc
    } else {
        let r = head(rs);
        let hi = tail(r);
        if (hi < from_s) {
            xa_air_ra_ranges_len_from(tail(rs), from_s, acc)
        } else {
            let lo = (if (head(r) < from_s) { from_s } else { head(r) });
            xa_air_ra_ranges_len_from(tail(rs), from_s, al_wrap((acc + al_wrap((al_wrap((hi - lo)) + 1)))))
        }
    }
}

/// Smoothed spill density `w * 1024 / (16 + max(0, rlen))` over active register-time `rlen`.
pub fn xa_air_ra_density_len(w: i64, rlen: i64) -> i64 {
    if (w <= 0) {
        0
    } else {
        al_wrap(al_div(al_wrap((w * 1024)), (if (rlen > 0) { al_wrap((16 + rlen)) } else { 16 })))
    }
}

/// Eviction density of lone conflict `ent` over remaining hot active time from `s` (clamped at `hot-end`), or -1 when
/// too valuable: cold non-loop raw-int non-ptr victims (`w < 100`) yield to loop-live intervals (`iv-w >= 100`) by
/// density `ow`; cheaper victims evict on lower density; heavier ones need >= 32x range & < 0.25x density.
pub fn xa_air_ra_evict_one_w(ent: Val, s: i64, hot_end: i64, iv_len: i64, iv_d: i64, iv_w: i64, weight_m: Val) -> i64 {
    let other = tail(tail(ent));
    let w = xa_air_ra_iv_weight(other[0], weight_m);
    let olen = xa_air_ra_ranges_len_hot(head(tail(ent)), s, hot_end);
    let ow = xa_air_ra_density_len(w, olen);
    if ((w < 100) &&
        (iv_w >= 100) &&
        al_eq(xa_air_ra_rep_kind(other[1]), sym("raw-int")) &&
        (!(other[1] == "ptr")) &&
        (!((other.len() > 4) && al_truthy(&(other[4]))))) {
        ow
    } else if ((w < iv_w) && ((ow < iv_d) || ((olen >= iv_len) && (ow <= iv_d)))) {
        ow
    } else if ((w <= al_wrap((iv_w * 2))) && (olen >= al_wrap((iv_len * 32))) && (al_wrap((ow * 4)) < iv_d)) {
        ow
    } else {
        -1
    }
}

/// Direct unit checks for fused-b1 zeroing, pwf_ ordering, x86-64 l.add const decay, and 32x/0.25x eviction bounds.
pub fn xa_air_ra_weight_evict_selftest() -> Val {
    let m0 = vec![
        vec!["l.add", None, vec![vec![sym("def"), 0, sym("any")]], None, 0],
        vec!["l.ult", vec![vec![sym("use"), 0, sym("any")]], vec![vec![sym("def"), 1, sym("any")]], None, 0],
        vec!["br", vec![vec![sym("use"), 1, sym("any")]], None, None, 0]
    ];
    let m1 = vec![
        vec![
            "l.add",
            vec![vec![sym("use"), 0, sym("any")], vec![sym("use"), 2, sym("any")]],
            vec![vec![sym("def"), 3, sym("any")]],
            None,
            0
        ]
    ];
    let m2 = vec![
        vec![
            "l.add",
            vec![
                vec![sym("use"), 2, sym("any")],
                vec![sym("use"), 2, sym("any")],
                vec![sym("use"), 2, sym("any")],
                vec![sym("use"), 2, sym("any")]
            ],
            None,
            None,
            0
        ],
        vec!["l.eq", vec![vec![sym("use"), 0, sym("any")]], vec![vec![sym("def"), 2, sym("any")]], None, 0],
        vec!["br", vec![vec![sym("use"), 2, sym("any")]], None, None, 0]
    ];
    let blks = vec![
        vec![0, "e", None, None, m0, vec![1], None, None],
        vec![1, "l", None, None, m1, vec![1, 2], None, None],
        vec![2, "x", None, None, m2, None, None, None]
    ];
    let vrs = vec![vec![0, "c0", "i64"], vec![1, "b0", "b1"], vec![2, "pwf_0", "b1"], vec![3, "t", "i64"]];
    let wx = xa_air_ra_compute_weights_tgt(vec![0, 1, 2], blks, vrs, vec![sym("ra-target"), "x86-64"]);
    let wa = xa_air_ra_compute_weights(vec![0, 1, 2], blks, vrs);
    let wm300 = map_put(HashMap::new(), 0, 300);
    let wm500 = map_put(HashMap::new(), 0, 500);
    let e200 = cons(209, cons(vec![cons(10, 209)], vec![0, "i64", 10, 209]));
    let e400 = cons(409, cons(vec![cons(10, 409)], vec![0, "i64", 10, 409]));
    vec![
        (wx[0] == 8),
        (wa[0] == 130),
        (wx[1] == 0),
        (wa[1] == 0),
        (wx[2] == 20),
        (xa_air_ra_evict_one_w(e200, 10, 500, 10, 7876, 200, wm300) == -1),
        (xa_air_ra_evict_one_w(e400, 10, 500, 10, 7876, 200, wm300) == 738),
        (xa_air_ra_evict_one_w(e400, 10, 500, 10, 7876, 200, wm500) == -1),
        (xa_air_ra_evict_one_w(e400, 10, 500, 10, 2000, 200, wm300) == -1)
    ]
}

