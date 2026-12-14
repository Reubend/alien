// [Alien pure view (rust) | 229 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of integer basic-block IDs (e.g., RPO orderings and CFG successor lists).
pub type XaAirOptIntList = Vec<i64>;

/// List of SSA variable names used across DCE and fact-propagation passes.
pub type XaAirOptStrList = Vec<String>;

/// SSA variable live use-count map (`vname -> refcount`) for backward DCE.
pub type XaAirOptUseMap = HashMap<String, i64>;

/// String/SSA-name membership set used by persistent-LCA join intersections.
pub type XaAirOptStrSet = HashMap<String, bool>;

/// Basic-block ID membership set used by RPO and CFG reachability traversals.
pub type XaAirOptIntSet = HashMap<i64, bool>;

/// String-to-string lookup map alias for optimizer metadata passes.
pub type XaAirOptStrMap = HashMap<String, String>;

/// Wraps an integer modulo 2^61 into the signed 61-bit fixnum range [-2^60, 2^60-1].
/// Used by AIR-H constant folding to preserve wrapping h.fx.* arithmetic semantics.
pub fn xa_air_opt_fx_wrap(n: Val) -> i64 {
    if al_truthy(&(xa_air_l_fixnum_fits(n))) {
        n
    } else {
        let m = 2305843009213693952;
        let r = al_mod(n, m);
        if (r >= 1152921504606846976) {
            (r - m)
        } else {
            r
        }
    }
}

/// Tail-recursive helper searching for an exact power-of-two exponent in 1..60, or -1.
pub fn xa_air_opt_pow2_exp_loop(n: Val, p: Val, k: i64) -> i64 {
    if (k > 60) {
        -1
    } else if (n == p) {
        k
    } else if (n < p) {
        -1
    } else {
        xa_air_opt_pow2_exp_loop(n, (p * 2), al_wrap((k + 1)))
    }
}

/// Returns the base-2 exponent for exact powers of two up to 2^60, or -1 otherwise.
/// Used by AIR-L strength reduction to lower constant l.mul into l.shl.
pub fn xa_air_opt_pow2_exp(n: Val) -> i64 {
    if ((!numberp(n)) || (n < 2)) {
        -1
    } else {
        xa_air_opt_pow2_exp_loop(n, 2, 1)
    }
}

/// Computes 2^k via tail-recursive doubling for AIR-L constant left-shift folding.
pub fn xa_air_opt_pow2_val(k: i64, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_air_opt_pow2_val(al_wrap((k - 1)), (acc * 2))
    }
}

/// Unsigned 64-bit less-than comparison on signed two's-complement integers.
/// Used to constant-fold AIR-L unsigned comparisons (l.ult/l.ule/l.ugt/l.uge).
pub fn xa_air_opt_u64_lt(a: Val, b: Val) -> bool {
    if ((a >= 0) && (b < 0)) {
        true
    } else if ((a < 0) && (b >= 0)) {
        None
    } else {
        (a < b)
    }
}

/// Structural (equal) membership check over a list for fact deduplication and CFG queries.
pub fn xa_air_opt_list_has_eq_p(xs: Vec<Val>, item: Val) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == item) {
        true
    } else {
        xa_air_opt_list_has_eq_p(tail(xs), item)
    }
}

/// Inserts a non-nil fact into a deduplicated fact list, leaving duplicates unchanged.
pub fn xa_air_opt_facts_add(facts: Vec<Val>, f: Val) -> Vec<Val> {
    if f.is_none() {
        facts
    } else if al_truthy(&(xa_air_opt_list_has_eq_p(facts, f))) {
        facts
    } else {
        cons(f, facts)
    }
}

/// Unions two fact lists into a single deduplicated fact list.
pub fn xa_air_opt_facts_merge(base: Vec<Val>, extra: Vec<Val>) -> Vec<Val> {
    if extra.is_none() {
        base
    } else {
        xa_air_opt_facts_merge(xa_air_opt_facts_add(base, head(extra)), tail(extra))
    }
}

/// Tail-recursive filter removing attribute or fact entries matching a key (bare or pair).
pub fn xa_air_opt_attrs_del_loop(attrs: Vec<Val>, key: String, acc: Vec<Val>) -> Vec<Val> {
    if attrs.is_none() {
        reverse(acc)
    } else {
        let it = head(attrs);
        if al_truthy(&(if pairp(it) {
            if (head(it).to_string() == key) {
                true
            } else {
                if (key.len() > 0) {
                    if al_truthy(&({
                            let c = al_at(key, 0);
                            ((c == 40) || (c == 39))
                        })) {
                        (it.to_string() == key)
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        } else {
            (it.to_string() == key)
        })) {
            xa_air_opt_attrs_del_loop(tail(attrs), key, acc)
        } else {
            xa_air_opt_attrs_del_loop(tail(attrs), key, cons(it, acc))
        }
    }
}

/// Replaces or prepends a (key val) entry in an attribute list, dropping any prior binding.
pub fn xa_air_opt_attrs_set(attrs: Vec<Val>, key: String, val: Val) -> Vec<Val> {
    cons(vec![key, val], xa_air_opt_attrs_del_loop(attrs, key, None))
}

/// Deletes all entries matching a key from an instruction or block attribute list.
pub fn xa_air_opt_attrs_del(attrs: Vec<Val>, key: String) -> Vec<Val> {
    xa_air_opt_attrs_del_loop(attrs, key, None)
}

/// Persistent-LCA fact-map: (vec hamt log depth)
/// log node: (vec key hamt-at-node prev-log) or nil when depth == 0.
/// Strictly monotonic updates allow O(|delta1| + |delta2|) exact join-point intersection.
pub fn xa_air_opt_fmap_empty() -> Vec<Val> {
    vec![HashMap::new(), None, 0]
}

/// Looks up the proven fact list recorded for an SSA value name in a fact-map.
pub fn xa_air_opt_fmap_get(fm: Vec<Val>, vn: String) -> Vec<Val> {
    fm[0].get(vn)
}

/// Stores a non-empty fact list in a fact-map while maintaining deterministic key order.
pub fn xa_air_opt_fmap_put(fm: Vec<Val>, vn: String, flist: Vec<Val>) -> Vec<Val> {
    if flist.is_none() {
        fm
    } else {
        let m = fm[0];
        let nm = map_put(m, vn, flist);
        let nlog = vec![vn, nm, fm[1]];
        vec![nm, nlog, al_wrap((fm[2] + 1))]
    }
}

/// Records a non-empty fact list for an SSA value only if no entry already exists.
pub fn xa_air_opt_fmap_put_once(fm: Vec<Val>, vn: String, flist: Vec<Val>) -> Vec<Val> {
    if (flist.is_none() || fm[0].contains_key(vn)) {
        fm
    } else {
        xa_air_opt_fmap_put(fm, vn, flist)
    }
}

/// Adds a single fact to an SSA value's entry in a fact-map without introducing duplicates.
pub fn xa_air_opt_fmap_add(fm: Vec<Val>, vn: Val, f: Val) -> Vec<Val> {
    if (vn.is_none() || f.is_none()) {
        fm
    } else {
        let cur = xa_air_opt_fmap_get(fm, vn);
        let nfl = xa_air_opt_facts_add(cur, f);
        if al_eq(nfl, cur) {
            fm
        } else {
            xa_air_opt_fmap_put(fm, vn, nfl)
        }
    }
}

/// Merges every fact from a list into an SSA value's entry in a fact-map.
pub fn xa_air_opt_fmap_add_list(fm: Vec<Val>, vn: Val, flist: Vec<Val>) -> Vec<Val> {
    if flist.is_none() {
        fm
    } else {
        xa_air_opt_fmap_add_list(xa_air_opt_fmap_add(fm, vn, head(flist)), vn, tail(flist))
    }
}

/// Computes the set intersection of two fact lists for conservative CFG join-point merging.
pub fn xa_air_opt_facts_inter_loop(fl1: Vec<Val>, fl2: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if fl1.is_none() {
        reverse(acc)
    } else {
        let f = head(fl1);
        if al_truthy(&(xa_air_opt_list_has_eq_p(fl2, f))) {
            xa_air_opt_facts_inter_loop(tail(fl1), fl2, cons(f, acc))
        } else {
            xa_air_opt_facts_inter_loop(tail(fl1), fl2, acc)
        }
    }
}

/// Walks keys in deterministic order to intersect fact lists common to both predecessor maps.
/// Intersects two fact maps via unordered `map-fold` over `m1` (key-disjoint, order-independent).
// local
fn xa_air_opt_fmap_inter_fold(m1: HashMap<Val, Val>, m2: HashMap<Val, Val>) -> Vec<Val> {
    al_map_fold((|acc, vn, fl1| {
        let fl2 = m2.get(vn);
        if (fl1.is_none() || fl2.is_none()) {
            acc
        } else {
            let common = xa_air_opt_facts_inter_loop(fl1, fl2, None);
            if common.is_none() {
                acc
            } else {
                xa_air_opt_fmap_put(acc, vn, common)
            }
        }
    }), xa_air_opt_fmap_empty(), m1)
}

/// Walk two persistent update logs down to their lowest common ancestor (bounded step cap), collecting `l2` keys in a
/// plain list to avoid HAMT allocations on ancestor or tiny-delta joins.
pub fn xa_air_opt_lca_walk(l1: Val, d1: i64, l2: Val, d2: i64, k1s: XaAirOptStrList, k2s: XaAirOptStrList, steps: i64) -> Vec<Val> {
    if al_eq(l1, l2) {
        vec![true, l1, d1, k1s, k2s]
    } else if (steps >= 512) {
        vec![None, None, 0, None, None]
    } else if (d1 > d2) {
        xa_air_opt_lca_walk(l1[2], al_wrap((d1 - 1)), l2, d2, cons(l1[0], k1s), k2s, al_wrap((steps + 1)))
    } else if (d2 > d1) {
        xa_air_opt_lca_walk(l1, d1, l2[2], al_wrap((d2 - 1)), k1s, cons(l2[0], k2s), al_wrap((steps + 1)))
    } else {
        xa_air_opt_lca_walk(l1[2], al_wrap((d1 - 1)), l2[2], al_wrap((d2 - 1)), cons(l1[0], k1s), cons(l2[0], k2s), al_wrap((steps + 1)))
    }
}

/// Linear membership test for tiny LCA delta lists (<= 4 keys), avoiding map allocation on common if/else joins.
// local
fn xa_air_opt_lca_mem_p(k: String, xs: Val) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == k) {
        true
    } else {
        xa_air_opt_lca_mem_p(k, tail(xs))
    }
}

/// Builds a `!map` membership set from `xs` in place when an LCA delta list exceeds the linear scan threshold.
// local
// !unique: acc: !map, -> !map
fn xa_air_opt_lca_to_set(xs: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xs.is_none() {
        acc
    } else {
        xa_air_opt_lca_to_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// Returns `k2s` unchanged for <= 4 keys (linear scan), else a `!map` set for O(1) lookup.
// local
fn xa_air_opt_lca_k2(k2s: Val) -> Val {
    let t1 = (if pairp(k2s) { tail(k2s) } else { None });
    let t2 = (if pairp(t1) { tail(t1) } else { None });
    let t3 = (if pairp(t2) { tail(t2) } else { None });
    let t4 = (if pairp(t3) { tail(t3) } else { None });
    if t4.is_none() {
        k2s
    } else {
        xa_air_opt_lca_to_set(k2s, HashMap::new())
    }
}

/// Membership test against either a tiny delta list or a hash set produced by `xa-air-opt-lca-k2`.
// local
fn xa_air_opt_lca_has_p(k: String, k2: Val) -> bool {
    if mapp(k2) {
        k2.contains_key(k)
    } else {
        xa_air_opt_lca_mem_p(k, k2)
    }
}

/// Intersects only the delta keys modified since the LCA of two persistent fact-maps.
// !unique: seen: !map
pub fn xa_air_opt_fmap_inter_delta(k1s: XaAirOptStrList, k2: Val, seen: HashMap<Val, Val>, m1: HashMap<Val, Val>, m2: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if k1s.is_none() {
        acc
    } else {
        let vn = head(k1s);
        if ((!(al_truthy(&(xa_air_opt_lca_has_p(vn, k2))))) || seen.contains_key(vn)) {
            xa_air_opt_fmap_inter_delta(tail(k1s), k2, seen, m1, m2, acc)
        } else {
            let fl1 = m1.get(vn);
            let fl2 = m2.get(vn);
            if (fl1.is_none() || fl2.is_none()) {
                xa_air_opt_fmap_inter_delta(tail(k1s), k2, map_put(seen, vn, true), m1, m2, acc)
            } else {
                let common = xa_air_opt_facts_inter_loop(fl1, fl2, None);
                let cur = xa_air_opt_fmap_get(acc, vn);
                if (common.is_none() || (common == cur)) {
                    xa_air_opt_fmap_inter_delta(tail(k1s), k2, map_put(seen, vn, true), m1, m2, acc)
                } else {
                    xa_air_opt_fmap_inter_delta(tail(k1s), k2, map_put(seen, vn, true), m1, m2, xa_air_opt_fmap_put(acc, vn, common))
                }
            }
        }
    }
}

/// Fallback cap only when two maps share no common ancestor within 512 log steps.
pub fn xa_air_opt_join_limit() -> i64 {
    1536
}

/// Intersects two predecessor fact-maps at a CFG join, dropping all facts above xa-air-opt-join-limit.
pub fn xa_air_opt_fmap_inter(fm1: Vec<Val>, fm2: Vec<Val>) -> Vec<Val> {
    if al_eq(fm1, fm2) {
        fm1
    } else {
        let d1 = fm1[2];
        let d2 = fm2[2];
        if ((d1 == 0) || (d2 == 0)) {
            xa_air_opt_fmap_empty()
        } else {
            let m1 = fm1[0];
            let m2 = fm2[0];
            if al_eq(m1, m2) {
                fm1
            } else {
                let lca = xa_air_opt_lca_walk(fm1[1], d1, fm2[1], d2, None, None, 0);
                if al_truthy(&(nth(0, lca))) {
                    let blog = nth(1, lca);
                    let bd = nth(2, lca);
                    let k1s = nth(3, lca);
                    let k2s = nth(4, lca);
                    if (k1s.is_none() && al_eq(blog, fm1[1])) {
                        fm1
                    } else if (k2s.is_none() && al_eq(blog, fm2[1])) {
                        fm2
                    } else if (k1s.is_none() || k2s.is_none()) {
                        if blog.is_none() {
                            xa_air_opt_fmap_empty()
                        } else {
                            vec![blog[1], blog, bd]
                        }
                    } else if tail(k1s).is_none() {
                        let k = head(k1s);
                        let base = (if blog.is_none() { xa_air_opt_fmap_empty() } else { vec![blog[1], blog, bd] });
                        if al_truthy(&(xa_air_opt_lca_mem_p(k, k2s))) {
                            let fl1 = m1.get(k);
                            let fl2 = m2.get(k);
                            if (fl1.is_none() || fl2.is_none()) {
                                base
                            } else {
                                let common = xa_air_opt_facts_inter_loop(fl1, fl2, None);
                                if (common.is_none() || (common == xa_air_opt_fmap_get(base, k))) {
                                    base
                                } else {
                                    xa_air_opt_fmap_put(base, k, common)
                                }
                            }
                        } else {
                            base
                        }
                    } else {
                        xa_air_opt_fmap_inter_delta(k1s, xa_air_opt_lca_k2(k2s), HashMap::new(), m1, m2, (if blog.is_none() { xa_air_opt_fmap_empty() } else { vec![blog[1], blog, bd] }))
                    }
                } else {
                    let n1 = m1.len();
                    let n2 = m2.len();
                    if ((n1 > xa_air_opt_join_limit()) || (n2 > xa_air_opt_join_limit())) {
                        xa_air_opt_fmap_empty()
                    } else if (n1 <= n2) {
                        xa_air_opt_fmap_inter_fold(m1, m2)
                    } else {
                        xa_air_opt_fmap_inter_fold(m2, m1)
                    }
                }
            }
        }
    }
}

/// Persistent-LCA scalar map (for cint-m / shr1-m SSA metadata)
pub fn xa_air_opt_pmap_empty() -> Vec<Val> {
    vec![HashMap::new(), None, 0]
}

/// Looks up a key in a persistent-LCA scalar map, returning `(t . val)` or `nil`.
pub fn xa_air_opt_pmap_get(pm: Vec<Val>, k: String) -> Val {
    xa_sb_get(k, pm[0])
}

/// Tests whether a key is bound in a persistent-LCA scalar map.
pub fn xa_air_opt_pmap_has_p(pm: Vec<Val>, k: String) -> bool {
    pm[0].contains_key(k)
}

/// Inserts a key-value entry into a persistent-LCA scalar map if absent, recording a log node.
pub fn xa_air_opt_pmap_put(pm: Vec<Val>, k: String, v: Val) -> Vec<Val> {
    if pm[0].contains_key(k) {
        pm
    } else {
        xa_air_opt_pmap_add(pm, k, v)
    }
}

/// Extends a persistent scalar map when the caller already proved the key absent.
pub fn xa_air_opt_pmap_add(pm: Vec<Val>, k: String, v: Val) -> Vec<Val> {
    let nm = map_put(pm[0], k, v);
    let nlog = vec![k, nm, pm[1]];
    vec![nm, nlog, al_wrap((pm[2] + 1))]
}

/// Intersects delta keys modified since the LCA of two persistent scalar maps.
// !unique: seen: !map
pub fn xa_air_opt_pmap_inter_delta(k1s: XaAirOptStrList, k2: Val, seen: HashMap<Val, Val>, m1: HashMap<Val, Val>, m2: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if k1s.is_none() {
        acc
    } else {
        let k = head(k1s);
        if ((!(al_truthy(&(xa_air_opt_lca_has_p(k, k2))))) || seen.contains_key(k)) {
            xa_air_opt_pmap_inter_delta(tail(k1s), k2, seen, m1, m2, acc)
        } else {
            let h1 = xa_sb_get(k, m1);
            let h2 = xa_sb_get(k, m2);
            if ((!h1.is_none()) && (!h2.is_none()) && (tail(h1) == tail(h2))) {
                xa_air_opt_pmap_inter_delta(tail(k1s), k2, map_put(seen, k, true), m1, m2, xa_air_opt_pmap_put(acc, k, tail(h1)))
            } else {
                xa_air_opt_pmap_inter_delta(tail(k1s), k2, map_put(seen, k, true), m1, m2, acc)
            }
        }
    }
}

/// Intersects two scalar maps via unordered `map-fold` over `m1` when LCA fallback triggers.
// local
fn xa_air_opt_pmap_inter_fold(m1: HashMap<Val, Val>, m2: HashMap<Val, Val>) -> Vec<Val> {
    al_map_fold((|acc, k, v1| {
        let h2 = xa_sb_get(k, m2);
        if ((!h2.is_none()) && (v1 == tail(h2))) {
            xa_air_opt_pmap_add(acc, k, v1)
        } else {
            acc
        }
    }), xa_air_opt_pmap_empty(), m1)
}

/// Intersects two persistent-LCA scalar maps at a CFG join point.
pub fn xa_air_opt_pmap_inter(pm1: Vec<Val>, pm2: Vec<Val>) -> Vec<Val> {
    if al_eq(pm1, pm2) {
        pm1
    } else {
        let d1 = pm1[2];
        let d2 = pm2[2];
        if ((d1 == 0) || (d2 == 0)) {
            xa_air_opt_pmap_empty()
        } else {
            let m1 = pm1[0];
            let m2 = pm2[0];
            if al_eq(m1, m2) {
                pm1
            } else {
                let lca = xa_air_opt_lca_walk(pm1[1], d1, pm2[1], d2, None, None, 0);
                if al_truthy(&(nth(0, lca))) {
                    let blog = nth(1, lca);
                    let bd = nth(2, lca);
                    let k1s = nth(3, lca);
                    let k2s = nth(4, lca);
                    if (k1s.is_none() && al_eq(blog, pm1[1])) {
                        pm1
                    } else if (k2s.is_none() && al_eq(blog, pm2[1])) {
                        pm2
                    } else if (k1s.is_none() || k2s.is_none()) {
                        if blog.is_none() {
                            xa_air_opt_pmap_empty()
                        } else {
                            vec![blog[1], blog, bd]
                        }
                    } else if tail(k1s).is_none() {
                        let k = head(k1s);
                        let base = (if blog.is_none() { xa_air_opt_pmap_empty() } else { vec![blog[1], blog, bd] });
                        if al_truthy(&(xa_air_opt_lca_mem_p(k, k2s))) {
                            let v1 = m1.get(k);
                            if (v1 == m2.get(k)) {
                                xa_air_opt_pmap_add(base, k, v1)
                            } else {
                                base
                            }
                        } else {
                            base
                        }
                    } else {
                        xa_air_opt_pmap_inter_delta(k1s, xa_air_opt_lca_k2(k2s), HashMap::new(), m1, m2, (if blog.is_none() { xa_air_opt_pmap_empty() } else { vec![blog[1], blog, bd] }))
                    }
                } else {
                    let n1 = m1.len();
                    let n2 = m2.len();
                    if ((n1 > xa_air_opt_join_limit()) || (n2 > xa_air_opt_join_limit())) {
                        xa_air_opt_pmap_empty()
                    } else if (n1 <= n2) {
                        xa_air_opt_pmap_inter_fold(m1, m2)
                    } else {
                        xa_air_opt_pmap_inter_fold(m2, m1)
                    }
                }
            }
        }
    }
}

/// Generic operand substitution (subst maps vname -> operand)
/// Transitively resolves a 'var operand through a substitution map (capped at 64 hops against cycles).
pub fn xa_air_opt_subst_resolve(opnd: Val, subst: Val, steps: Val) -> Val {
    if ((steps >= 64) || (!pairp(opnd)) || (!(al_eq(head(opnd), sym("var"))))) {
        opnd
    } else {
        let rep = subst.get(nth(1, opnd));
        if rep.is_none() {
            opnd
        } else {
            xa_air_opt_subst_resolve(rep, subst, al_wrap((steps + 1)))
        }
    }
}

/// Rewrites a target's edge arguments only when an actual copy substitution is present.
pub fn xa_air_opt_subst_blkref(opnd: Val, subst: Val) -> Val {
    if (pairp(opnd) && al_eq(head(opnd), sym("blk-ref"))) {
        let args = nth(2, opnd);
        let nargs = xa_air_opt_subst_ops_if_changed(args, args, subst);
        if al_eq(args, nargs) {
            opnd
        } else {
            vec![sym("blk-ref"), nth(1, opnd), nargs]
        }
    } else {
        opnd
    }
}

/// Rewrites a single operand ('var, 'blk-ref, or 'sw-arm) through a value-substitution map.
pub fn xa_air_opt_subst_op(opnd: Val, subst: Val) -> Val {
    if (!pairp(opnd)) {
        opnd
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("var")) {
            xa_air_opt_subst_resolve(opnd, subst, 0)
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_opt_subst_blkref(opnd, subst)
        } else if al_eq(tag, sym("sw-arm")) {
            let r0 = xa_air_opt_subst_blkref(nth(2, opnd), subst);
            if al_eq(r0, nth(2, opnd)) {
                opnd
            } else {
                vec![sym("sw-arm"), nth(1, opnd), r0]
            }
        } else {
            opnd
        }
    }
}

/// Copies the known-unchanged prefix onto a reversed operand accumulator without looking up any substitutions.
// local
fn xa_air_opt_subst_ops_prefix_rev(ops: Val, until: Val, acc: Val) -> Val {
    if al_eq(ops, until) {
        acc
    } else {
        xa_air_opt_subst_ops_prefix_rev(tail(ops), until, cons(head(ops), acc))
    }
}

/// Reuses unchanged operands, copying the prefix only at the first replacement.
// local
fn xa_air_opt_subst_ops_if_changed(ops: Val, orig: Val, subst: Val) -> Val {
    if ops.is_none() {
        orig
    } else {
        let op = head(ops);
        let next = xa_air_opt_subst_op(op, subst);
        if al_eq(op, next) {
            xa_air_opt_subst_ops_if_changed(tail(ops), orig, subst)
        } else {
            xa_air_opt_subst_ops(tail(ops), subst, cons(next, xa_air_opt_subst_ops_prefix_rev(orig, ops, None)))
        }
    }
}

/// Applies operand substitution across an instruction or terminator operand list in order.
pub fn xa_air_opt_subst_ops(ops: Val, subst: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_subst_ops(tail(ops), subst, cons(xa_air_opt_subst_op(head(ops), subst), acc))
    }
}

/// True when any `(C P)` term of a `len-lin` fact references a variable in `subst`.
// local
fn xa_air_opt_subst_ll_need_p(terms: Val, subst: Val) -> Val {
    if terms.is_none() {
        None
    } else if (pairp(head(terms)) && pairp(tail(head(terms))) && subst.contains_key(nth(1, head(terms)))) {
        true
    } else {
        xa_air_opt_subst_ll_need_p(tail(terms), subst)
    }
}

/// Rewrite `(C P)` terms of a `len-lin` fact through `subst`, returning `'drop` if any peer folds to a non-var.
// local
fn xa_air_opt_subst_ll_terms(terms: Val, subst: Val, acc: Val) -> Val {
    if terms.is_none() {
        reverse(acc)
    } else {
        let tm = head(terms);
        let p = nth(1, tm);
        let rep = if subst.contains_key(p) {
            xa_air_opt_subst_resolve(vec![sym("var"), p], subst, 0)
        } else {
            vec![sym("var"), p]
        };
        if (pairp(rep) && al_eq(head(rep), sym("var"))) {
            xa_air_opt_subst_ll_terms(tail(terms), subst, cons(vec![nth(0, tm), head(tail(rep))], acc))
        } else {
            sym("drop")
        }
    }
}

/// Checks whether any fact in a list is a `len-of` or `len-lin` referencing a variable in subst.
pub fn xa_air_opt_subst_facts_need_p(facts: Val, subst: Val) -> Val {
    if facts.is_none() {
        None
    } else if (pairp(head(facts)) &&
        (head(head(facts)) == "len-of") &&
        pairp(tail(head(facts))) &&
        subst.contains_key(nth(1, head(facts)))) {
        true
    } else if (pairp(head(facts)) &&
        (head(head(facts)) == "len-lin") &&
        pairp(tail(head(facts))) &&
        al_truthy(&(xa_air_opt_subst_ll_need_p(tail(tail(head(facts))), subst)))) {
        true
    } else {
        xa_air_opt_subst_facts_need_p(tail(facts), subst)
    }
}

/// Rewrites `len-of` and `len-lin` peer references inside a fact list through subst (dropping non-var rewrites).
pub fn xa_air_opt_subst_facts(facts: Val, subst: Val, acc: Val) -> Val {
    if facts.is_none() {
        reverse(acc)
    } else {
        let f = head(facts);
        if (pairp(f) && (head(f) == "len-of") && pairp(tail(f)) && subst.contains_key(nth(1, f))) {
            let rep = xa_air_opt_subst_resolve(vec![sym("var"), nth(1, f)], subst, 0);
            xa_air_opt_subst_facts(tail(facts), subst, if (pairp(rep) && al_eq(head(rep), sym("var"))) {
                cons(vec!["len-of", head(tail(rep))], acc)
            } else {
                acc
            })
        } else if (pairp(f) &&
            (head(f) == "len-lin") &&
            pairp(tail(f)) &&
            al_truthy(&(xa_air_opt_subst_ll_need_p(tail(tail(f)), subst)))) {
            let nts = xa_air_opt_subst_ll_terms(tail(tail(f)), subst, None);
            xa_air_opt_subst_facts(tail(facts), subst, (if al_eq(nts, sym("drop")) { acc } else { cons(cons("len-lin", cons(nth(1, f), nts)), acc) }))
        } else {
            xa_air_opt_subst_facts(tail(facts), subst, cons(f, acc))
        }
    }
}

/// Rewrites an instruction's operands and ("len-of" v) facts via a substitution map, keeping h.refine's first arg a 'var
/// so verifier invariants hold when a refined value folds to a constant.
pub fn xa_air_opt_subst_inst(ins: Val, subst: Val) -> Val {
    if (subst.len() == 0) {
        ins
    } else {
        let args = xa_air_inst_args(ins);
        let facts = xa_air_inst_facts(ins);
        let nargs = xa_air_opt_subst_ops_if_changed(args, args, subst);
        let nfacts = if (pairp(facts) && al_truthy(&(xa_air_opt_subst_facts_need_p(facts, subst)))) {
            xa_air_opt_subst_facts(facts, subst, None)
        } else {
            facts
        };
        if (al_eq(nargs, args) && al_eq(nfacts, facts)) {
            ins
        } else {
            let op = xa_air_inst_op(ins);
            let kept_args = if ((!(al_eq(args, nargs))) &&
                    pairp(nargs) &&
                    ((op == "h.refine") || al_eq(op, sym("h.refine"))) &&
                    (!(al_eq(xa_air_v_op_tag(head(nargs)), sym("var"))))) {
                cons(head(args), tail(nargs))
            } else {
                nargs
            };
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                kept_args,
                nfacts,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        }
    }
}

/// Applies operand substitution to every instruction in a block's instruction vector.
pub fn xa_air_opt_subst_insts_loop(insts: Val, i: Val, n: Val, subst: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_subst_insts_loop(insts, al_wrap((i + 1)), n, subst, cons(xa_air_opt_subst_inst(al_vec_ref(insts, i), subst), acc))
    }
}

/// Applies operand substitution to all operands and block-reference args of a block terminator.
pub fn xa_air_opt_subst_term(term: Val, subst: Val) -> Val {
    if (term.is_none() || (subst.len() == 0)) {
        term
    } else {
        let args = xa_air_term_args(term);
        let nargs = xa_air_opt_subst_ops_if_changed(args, args, subst);
        if al_eq(nargs, args) {
            term
        } else {
            xa_air_mk_term(xa_air_term_op(term), nargs, xa_air_term_src(term), xa_air_term_attrs(term))
        }
    }
}

/// Reuses unchanged instruction vectors without re-analyzing the unchanged prefix when an edit is found.
pub fn xa_air_opt_subst_insts_if_changed(insts: Vec<Val>, i: i64, n: i64, subst: Val) -> Val {
    if (i >= n) {
        insts
    } else {
        let ins = al_vec_ref(insts, i);
        let next = xa_air_opt_subst_inst(ins, subst);
        if al_eq(ins, next) {
            xa_air_opt_subst_insts_if_changed(insts, al_wrap((i + 1)), n, subst)
        } else {
            xa_air_opt_subst_insts_loop(insts, al_wrap((i + 1)), n, subst, cons(next, xa_air_opt_gvn_prefix(insts, 0, i, None)))
        }
    }
}

/// True when some block parameter carries a `len-of` fact naming a substituted value.
pub fn xa_air_opt_subst_params_need_p(ps: Val, subst: Val) -> Val {
    if ps.is_none() {
        None
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        pairp(tail(tail(head(ps)))) &&
        al_truthy(&(xa_air_opt_subst_facts_need_p(nth(2, head(ps)), subst)))) {
        true
    } else {
        xa_air_opt_subst_params_need_p(tail(ps), subst)
    }
}

/// Block parameters with their `len-of` facts rewritten through subst (the same list when none needs it), so an
/// eliminated or renamed referent never leaves a dangling parameter fact.
pub fn xa_air_opt_subst_params(ps: Val, subst: Val) -> Val {
    if (!(al_truthy(&(xa_air_opt_subst_params_need_p(ps, subst))))) {
        ps
    } else {
        xa_air_opt_subst_params_loop(ps, subst, None)
    }
}

/// Tail-recursive list loop backing xa-air-opt-subst-params.
pub fn xa_air_opt_subst_params_loop(ps: Val, subst: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_air_opt_subst_params_loop(tail(ps), subst, cons(
            if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
                vec![nth(0, p), nth(1, p), xa_air_opt_subst_facts(nth(2, p), subst, None)]
            } else {
                p
            },
            acc
        ))
    }
}

/// Finalizes deferred copy/elision substitutions across every instruction, terminator and block-parameter `len-of`
/// fact in a block vector.
pub fn xa_air_opt_apply_subst_blks(blocks: Val, b: Val, nb: Val, subst: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let ninsts = xa_air_opt_subst_insts_if_changed(insts, 0, insts.len(), subst);
        let nterm = xa_air_opt_subst_term(term, subst);
        let params = xa_air_blk_params(blk);
        let nparams = xa_air_opt_subst_params(params, subst);
        let nblk = if (al_eq(ninsts, insts) && al_eq(nterm, term) && al_eq(nparams, params)) {
            blk
        } else {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                nparams,
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
            )
        };
        xa_air_opt_apply_subst_blks(blocks, al_wrap((b + 1)), nb, subst, cons(nblk, acc))
    }
}

/// Copies all entries of `src` (key list `ks`) into a fresh unique `!map` `dst`.
// !unique: dst: !map, -> !map
pub fn xa_air_copy_to_umap(ks: Val, src: Val, dst: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        dst
    } else {
        xa_air_copy_to_umap(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))
    }
}

/// Unified in-place `!map` builder for `xa-air-opt-rebuild-blks-loop` and `xa-air-opt-rebuild-vt-loop` (`full-p`:
/// renumber blocks + build `blkidx`, else check `bid == b` and return `(valtbl valord)` or `nil`).
// local
// !unique: valtbl: !map, blkidx: !map
fn xa_air_opt_rebuild_u(blocks: Vec<Val>, b: i64, nb: i64, full_p: Val, blk_acc: Val, bparams: Val, cur_b: i64, insts: Val, i: i64, ni: i64, dsts: Val, iop: Val, ifacts: Val, valtbl: HashMap<Val, Val>, valord_rev: Val, vid: i64, blkidx: HashMap<Val, Val>) -> Val {
    if pairp(dsts) {
        let d = head(dsts);
        xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, i, ni, tail(dsts), iop, ifacts, map_put(valtbl, head(d), vec![vid, head(tail(d)), ifacts, cur_b, al_wrap((i - 1)), iop]), cons(head(d), valord_rev), al_wrap((vid + 1)), blkidx)
    } else if pairp(bparams) {
        let p = head(bparams);
        xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, tail(bparams), cur_b, insts, i, ni, None, None, None, map_put(valtbl, head(p), vec![vid, head(tail(p)), nth(2, p), cur_b, -1, "param"]), cons(head(p), valord_rev), al_wrap((vid + 1)), blkidx)
    } else if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if ds.is_none() {
            xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, al_wrap((i + 1)), ni, None, None, None, valtbl, valord_rev, vid, blkidx)
        } else {
            let op = xa_air_inst_op(ins);
            let facts = xa_air_inst_facts(ins);
            let d0 = head(ds);
            if tail(ds).is_none() {
                xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, al_wrap((i + 1)), ni, None, None, None, map_put(valtbl, head(d0), vec![vid, head(tail(d0)), facts, cur_b, i, op]), cons(head(d0), valord_rev), al_wrap((vid + 1)), blkidx)
            } else {
                xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, al_wrap((i + 1)), ni, ds, op, facts, valtbl, valord_rev, vid, blkidx)
            }
        }
    } else if (b >= nb) {
        if al_truthy(&(full_p)) {
            vec![xa_air_list_to_vec(reverse(blk_acc)), valtbl, reverse(valord_rev), blkidx]
        } else {
            vec![valtbl, reverse(valord_rev)]
        }
    } else {
        let blk0 = al_vec_ref(blocks, b);
        let bid = xa_air_blk_id(blk0);
        if ((!al_truthy(&(full_p))) && (!(bid == b))) {
            None
        } else {
            let bname = xa_air_blk_name(blk0);
            let bps = xa_air_blk_params(blk0);
            let is = xa_air_blk_insts(blk0);
            let nblk = if ((!al_truthy(&(full_p))) || (bid == b)) {
                blk0
            } else {
                xa_air_mk_blk(b, bname, bps, is, xa_air_blk_term(blk0), xa_air_blk_attrs(blk0))
            };
            xa_air_opt_rebuild_u(blocks, al_wrap((b + 1)), nb, full_p, (if al_truthy(&(full_p)) { cons(nblk, blk_acc) } else { None }), bps, b, is, 0, is.len(), None, None, None, valtbl, valord_rev, vid, (if al_truthy(&(full_p)) { map_put(blkidx, bname, b) } else { blkidx }))
        }
    }
}

/// Renumbers blocks contiguously from 0 while rebuilding blkidx, valtbl, and valord.
pub fn xa_air_opt_rebuild_blks_loop(blocks: Val, b: Val, nb: Val, blk_acc: Val, valtbl: Val, valord_rev: Val, vid: Val, blkidx: Val) -> Val {
    xa_air_opt_rebuild_u(blocks, b, nb, true, blk_acc, None, b, None, 0, 0, None, None, None, if (valtbl.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(valtbl), valtbl, HashMap::new())
    }, valord_rev, vid, if (blkidx.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(blkidx), blkidx, HashMap::new())
    })
}

/// Reconstructs an AIR function record with fresh valtbl, valord, and blkidx after IR rewrites.
pub fn xa_air_opt_rebuild_fn(fn_: Val, blocks: Val) -> Val {
    let bi = xa_air_opt_rebuild_u(blocks, 0, blocks.len(), true, None, None, 0, None, 0, 0, None, None, None, HashMap::new(), None, 0, HashMap::new());
    xa_air_mk_fn(
        xa_air_fn_name(fn_),
        xa_air_fn_params(fn_),
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        nth(0, bi),
        nth(1, bi),
        nth(2, bi),
        nth(3, bi),
        xa_air_fn_attrs(fn_)
    )
}

/// The valtbl and valord walk of xa-air-opt-rebuild-blks-loop for blocks already numbered by position; returns
/// `(valtbl valord)`, or nil as soon as a block's id differs from its index.
pub fn xa_air_opt_rebuild_vt_loop(blocks: Val, b: i64, nb: i64, valtbl: Val, valord_rev: Val, vid: i64) -> Val {
    xa_air_opt_rebuild_u(blocks, b, nb, None, None, None, b, None, 0, 0, None, None, None, if (valtbl.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(valtbl), valtbl, HashMap::new())
    }, valord_rev, vid, HashMap::new())
}

/// xa-air-opt-rebuild-fn for blocks whose `blkidx` (name -> index) is already known, as after pruning: rebuilds only
/// valtbl and valord, falling back to the full rebuild when a block id does not match its position.
pub fn xa_air_opt_rebuild_fn_bi(fn_: Val, blocks: Val, blkidx: Val) -> Val {
    let vr = xa_air_opt_rebuild_u(blocks, 0, blocks.len(), None, None, None, 0, None, 0, 0, None, None, None, HashMap::new(), None, 0, HashMap::new());
    if vr.is_none() {
        xa_air_opt_rebuild_fn(fn_, blocks)
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            blocks,
            nth(0, vr),
            nth(1, vr),
            blkidx,
            xa_air_fn_attrs(fn_)
        )
    }
}

/// Fast RPO-only CFG helper (skips preds, in-edges, htargets, and idom)
/// Fast fixnum membership check over a short list of block IDs.
pub fn xa_air_opt_int_in_list_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == x) {
        true
    } else {
        xa_air_opt_int_in_list_p(x, tail(xs))
    }
}

/// Populates a hash set from a list of block IDs when a block exceeds the linear dedup threshold.
pub fn xa_air_opt_ints_to_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_air_opt_ints_to_map(tail(xs), map_put(m, head(xs), true))
    }
}

/// Scans terminator or h.catch.enter operands for blk-ref and sw-arm targets, deduplicating in first-seen order.
pub fn xa_air_opt_blk_succs_args(args: Val, blkidx: Val, acc: Val, seen: Val, cnt: Val) -> Val {
    if args.is_none() {
        vec![acc, seen, cnt]
    } else {
        let a = head(args);
        let tag = (if pairp(a) { head(a) } else { None });
        let bid = (if al_eq(tag, sym("blk-ref")) { blkidx.get(nth(1, a)) } else { (if al_eq(tag, sym("sw-arm")) { {
            let bref = nth(2, a);
            if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
                blkidx.get(nth(1, bref))
            } else {
                None
            }
        } } else { None }) });
        if bid.is_none() {
            xa_air_opt_blk_succs_args(tail(args), blkidx, acc, seen, cnt)
        } else if seen.is_none() {
            if al_truthy(&(xa_air_opt_int_in_list_p(bid, acc))) {
                xa_air_opt_blk_succs_args(tail(args), blkidx, acc, None, cnt)
            } else {
                let nacc = cons(bid, acc);
                let ncnt = al_wrap((cnt + 1));
                let nseen = (if (ncnt >= 8) { xa_air_opt_ints_to_map(nacc, HashMap::new()) } else { None });
                xa_air_opt_blk_succs_args(tail(args), blkidx, nacc, nseen, ncnt)
            }
        } else if seen.contains_key(bid) {
            xa_air_opt_blk_succs_args(tail(args), blkidx, acc, seen, cnt)
        } else {
            xa_air_opt_blk_succs_args(tail(args), blkidx, cons(bid, acc), map_put(seen, bid, true), al_wrap((cnt + 1)))
        }
    }
}

/// Scans block instructions for h.catch.enter and h.case targets without allocating per-block maps.
pub fn xa_air_opt_blk_succs_insts(insts: Val, i: Val, n: Val, blkidx: Val, acc: Val, seen: Val, cnt: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        if ((op == "h.catch.enter") ||
            al_eq(op, sym("h.catch.enter")) ||
            (op == "h.case") ||
            al_eq(op, sym("h.case"))) {
            let res = xa_air_opt_blk_succs_args(xa_air_inst_args(ins), blkidx, acc, seen, cnt);
            xa_air_opt_blk_succs_insts(insts, al_wrap((i + 1)), n, blkidx, nth(0, res), nth(1, res), nth(2, res))
        } else {
            xa_air_opt_blk_succs_insts(insts, al_wrap((i + 1)), n, blkidx, acc, seen, cnt)
        }
    }
}

/// Checks whether any instruction in insts[i..n) is an h.case body-level dispatch.
// local
fn xa_air_opt_insts_has_hcase_p(insts: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let op = xa_air_inst_op(al_vec_ref(insts, i));
        if ((op == "h.case") || al_eq(op, sym("h.case"))) {
            true
        } else {
            xa_air_opt_insts_has_hcase_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Checks whether any block in `rpo` contains an h.case instruction whose arm targets must remain live.
pub fn xa_air_opt_rpo_has_hcase_p(rpo: Val, blocks: Vec<Val>) -> bool {
    if rpo.is_none() {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)));
        if al_truthy(&(xa_air_opt_insts_has_hcase_p(insts, 0, insts.len()))) {
            true
        } else {
            xa_air_opt_rpo_has_hcase_p(tail(rpo), blocks)
        }
    }
}

/// True for a packed `f64` / `f32` vector setter routine (in place or copying): it reads only the `f64` payload of its
/// lane value (the third argument) and stores it raw.
pub fn xa_air_opt_fset_rt_p(rtn: Val) -> Val {
    (
        (rtn == "rt_fbip_f64_vec_set") ||
        (
            (rtn == "rt_b_f64_vec_set") ||
            (
                (rtn == "rt_fbip_f32_vec_set") ||
                ((rtn == "rt_b_f32_vec_set") || ((rtn == "rt_ffi_write_f64") || (rtn == "rt_ffi_write_f32")))
            )
        )
    )
}

/// The set `ok` of value names plus every `val` parameter of a reachable non-entry block that each reachable incoming
/// terminator edge feeds a name of the result: the greatest fixpoint over the reachable parameter graph, so a
/// loop-carried parameter fed only by itself and `ok` names joins it while unreachable blocks and dead cycles never do.
/// `bps` maps block names to parameter lists. A function with an `h.case` or `h.catch.enter` (whose targets take values
/// outside terminator edges) or a `handler` block gets `ok` unchanged.
pub fn xa_air_opt_edge_fed_params(blocks: Val, nb: Val, bps: Val, ok: Val) -> Val {
    if ((nb <= 1) ||
        al_truthy(&(xa_air_opt_efp_bail_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        ok
    } else {
        let rpo = xa_air_opt_rpo_dense(blocks, xa_air_opt_efp_bidx(blocks, 0, nb, HashMap::new()), None, None);
        let cs = xa_air_opt_efp_cands(rpo, blocks, ok, HashMap::new());
        if (cs.len() == 0) {
            ok
        } else {
            let inc = xa_air_opt_efp_incoming(rpo, blocks, bps, HashMap::new());
            xa_air_opt_efp_merge(map_keys(cs), xa_air_opt_efp_fix(map_keys(cs), cs, inc, ok, None), ok)
        }
    }
}

/// Block-name to index map over `blocks` from `b` to `nb`.
// local
fn xa_air_opt_efp_bidx(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_opt_efp_bidx(blocks, al_wrap((b + 1)), nb, map_put(acc, xa_air_blk_name(al_vec_ref(blocks, b)), b))
    }
}

/// True when a block of `blocks` from `b` holds an `h.case` or `h.catch.enter`.
// local
fn xa_air_opt_efp_bail_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let ins = xa_air_blk_insts(al_vec_ref(blocks, b));
        al_or(xa_air_opt_insts_has_hcase_p(ins, 0, ins.len()), || xa_air_opt_efp_catch_p(ins, 0))
    })) {
        true
    } else {
        xa_air_opt_efp_bail_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when an instruction of `ins` from `i` is an `h.catch.enter`.
// local
fn xa_air_opt_efp_catch_p(ins: Val, i: Val) -> Val {
    if (i >= ins.len()) {
        None
    } else if ((xa_air_inst_op(al_vec_ref(ins, i))).to_string() == "h.catch.enter") {
        true
    } else {
        xa_air_opt_efp_catch_p(ins, al_wrap((i + 1)))
    }
}

/// The `val` parameters of reachable non-entry blocks in `rpo` not in `ok`, as a set.
// local
fn xa_air_opt_efp_cands(rpo: Val, blocks: Val, ok: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else if (head(rpo) == 0) {
        xa_air_opt_efp_cands(tail(rpo), blocks, ok, acc)
    } else {
        xa_air_opt_efp_cands(tail(rpo), blocks, ok, xa_air_opt_efp_cand_ps(xa_air_blk_params(al_vec_ref(blocks, head(rpo))), ok, acc))
    }
}

/// xa-air-opt-efp-cands over one parameter list.
// local
fn xa_air_opt_efp_cand_ps(ps: Val, ok: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if (((nth(1, head(ps))).to_string() == "val") && (!(ok.contains_key(nth(0, head(ps)))))) {
        xa_air_opt_efp_cand_ps(tail(ps), ok, map_put(acc, nth(0, head(ps)), true))
    } else {
        xa_air_opt_efp_cand_ps(tail(ps), ok, acc)
    }
}

/// Map of each parameter to the operands the terminator edges of reachable blocks `rpo` pass it (`bps`: block parameters).
// local
fn xa_air_opt_efp_incoming(rpo: Val, blocks: Val, bps: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, head(rpo)));
        xa_air_opt_efp_incoming(tail(rpo), blocks, bps, (if term.is_none() { acc } else { xa_air_opt_efp_ops(xa_air_term_args(term), bps, acc) }))
    }
}

/// Adds the edges of a terminator operand list `ops` (`blk-ref`, also inside `sw-arm`) to the incoming map `acc`.
// local
fn xa_air_opt_efp_ops(ops: Val, bps: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
            xa_air_opt_efp_ops(tail(ops), bps, xa_air_opt_efp_edge(nth(2, o), bps.get(nth(1, o)), acc))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_air_opt_efp_ops(cons(nth(2, o), tail(ops)), bps, acc)
        } else {
            xa_air_opt_efp_ops(tail(ops), bps, acc)
        }
    }
}

/// Adds each edge argument of `args` to the incoming operands of its parameter in `ps`; a parameter left without an
/// argument gets a nil operand, which no name matches.
// local
fn xa_air_opt_efp_edge(args: Val, ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        let p = nth(0, head(ps));
        xa_air_opt_efp_edge((if pairp(args) { tail(args) } else { None }), tail(ps), map_put(acc, p, cons((if pairp(args) { head(args) } else { None }), acc.get(p))))
    }
}

/// True when every operand of `ops` is a variable named in `ok` or in the candidate set `cs`.
// local
fn xa_air_opt_efp_all_p(ops: Val, cs: Val, ok: Val) -> Val {
    if ops.is_none() {
        true
    } else if (pairp(head(ops)) &&
        al_eq(head(head(ops)), sym("var")) &&
        (ok.contains_key(nth(1, head(ops))) || cs.contains_key(nth(1, head(ops))))) {
        xa_air_opt_efp_all_p(tail(ops), cs, ok)
    } else {
        None
    }
}

/// Greatest fixpoint: drops from `cs` each candidate of `ks` without incoming edges or with an incoming operand outside
/// `ok` and `cs`, rescanning until a pass drops nothing (`chg`). Returns the final candidate set.
// local
fn xa_air_opt_efp_fix(ks: Val, cs: Val, inc: Val, ok: Val, chg: Val) -> Val {
    if ks.is_none() {
        if al_truthy(&(chg)) {
            xa_air_opt_efp_fix(map_keys(cs), cs, inc, ok, None)
        } else {
            cs
        }
    } else if al_truthy(&({
        let ops = inc.get(head(ks));
        (if pairp(ops) { xa_air_opt_efp_all_p(ops, cs, ok) } else { None })
    })) {
        xa_air_opt_efp_fix(tail(ks), cs, inc, ok, chg)
    } else {
        xa_air_opt_efp_fix(tail(ks), map_del(cs, head(ks)), inc, ok, true)
    }
}

/// `ok` plus the names of `ks` that the final candidate set `cs` holds.
// local
fn xa_air_opt_efp_merge(ks: Val, cs: Val, ok: Val) -> Val {
    if ks.is_none() {
        ok
    } else if cs.contains_key(head(ks)) {
        xa_air_opt_efp_merge(tail(ks), cs, map_put(ok, head(ks), true))
    } else {
        xa_air_opt_efp_merge(tail(ks), cs, ok)
    }
}

/// Checks in O(B) whether any block carries the "handler" attribute (required for h.catch.enter targets).
pub fn xa_air_opt_has_handler_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
        true
    } else {
        xa_air_opt_has_handler_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Successor IDs of terminator operands with at most two distinct `blk-ref` targets (the `jump` / `br` shapes),
/// exactly as xa-air-opt-blk-succs-args lists them, without its bookkeeping tuple; 'slow for a `sw-arm` or a third
/// distinct target.
pub fn xa_air_opt_blk_succs_2(args: Val, blkidx: Val, s1: Val, s2: Val) -> Val {
    if args.is_none() {
        if s1.is_none() {
            None
        } else if s2.is_none() {
            vec![s1]
        } else {
            vec![s1, s2]
        }
    } else {
        let a = head(args);
        let tag = (if pairp(a) { head(a) } else { None });
        if al_eq(tag, sym("blk-ref")) {
            let bid = blkidx.get(nth(1, a));
            if bid.is_none() {
                xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)
            } else if s1.is_none() {
                xa_air_opt_blk_succs_2(tail(args), blkidx, bid, None)
            } else if (bid == s1) {
                xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)
            } else if s2.is_none() {
                xa_air_opt_blk_succs_2(tail(args), blkidx, s1, bid)
            } else if (bid == s2) {
                xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)
            } else {
                sym("slow")
            }
        } else if al_eq(tag, sym("sw-arm")) {
            sym("slow")
        } else {
            xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)
        }
    }
}

/// Collects a block's deduplicated successor IDs from its terminator and (only when scan-insts-p) h.catch.enter ops.
pub fn xa_air_opt_blk_succs_opt(blk: Val, blkidx: Val, scan_insts_p: Val) -> Val {
    let term = (if al_truthy(&(scan_insts_p)) { None } else { xa_air_blk_term(blk) });
    let fast = if (al_truthy(&(scan_insts_p)) || blkidx.is_none() || term.is_none()) {
        sym("slow")
    } else {
        xa_air_opt_blk_succs_2(xa_air_term_args(term), blkidx, None, None)
    };
    if (!(al_eq(fast, sym("slow")))) {
        fast
    } else {
        xa_air_opt_blk_succs_gen(blk, blkidx, scan_insts_p)
    }
}

/// General case of xa-air-opt-blk-succs-opt.
pub fn xa_air_opt_blk_succs_gen(blk: Val, blkidx: Val, scan_insts_p: Val) -> Val {
    if blkidx.is_none() {
        None
    } else {
        let term = xa_air_blk_term(blk);
        let tres = if term.is_none() {
            None
        } else {
            xa_air_opt_blk_succs_args(xa_air_term_args(term), blkidx, None, None, 0)
        };
        let acc0 = (if tres.is_none() { None } else { nth(0, tres) });
        let seen0 = (if tres.is_none() { None } else { nth(1, tres) });
        let cnt0 = (if tres.is_none() { 0 } else { nth(2, tres) });
        let acc = if al_truthy(&(scan_insts_p)) {
            {
                let insts = xa_air_blk_insts(blk);
                xa_air_opt_blk_succs_insts(insts, 0, insts.len(), blkidx, acc0, seen0, cnt0)
            }
        } else {
            acc0
        };
        if (acc.is_none() || tail(acc).is_none()) {
            acc
        } else {
            reverse(acc)
        }
    }
}

/// Collects a block's deduplicated successor IDs directly from its terminator and any h.catch.enter ops.
pub fn xa_air_opt_blk_succs(blk: Val, blkidx: Val) -> Val {
    xa_air_opt_blk_succs_opt(blk, blkidx, true)
}

/// Maps each reachable block ID in an RPO list to its 0-based RPO rank using direct map updates.
// !unique: m: !map, -> !map
pub fn xa_air_opt_build_rpo_num(rpo: Val, idx: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if rpo.is_none() {
        m
    } else {
        xa_air_opt_build_rpo_num(tail(rpo), al_wrap((idx + 1)), map_put(m, head(rpo), idx))
    }
}

/// Fills a dense RPO rank table in place: slot `b` holds block `b`'s rank (-1 when unreachable) and the last slot the
/// number of reachable blocks.
// local
// !unique: v: !i64-vec, -> !i64-vec
fn xa_air_opt_rn_fill(rpo: Val, idx: i64, v: Vec<i64>) -> Vec<i64> {
    if rpo.is_none() {
        i64_vec_set(v, al_wrap((v.len() - 1)), idx)
    } else {
        xa_air_opt_rn_fill(tail(rpo), al_wrap((idx + 1)), i64_vec_set(v, head(rpo), idx))
    }
}

/// RPO rank table of the reachable blocks `rpo` of an `nb`-block CFG: the dense table of xa-air-opt-rn-fill up to the
/// dense cap, else the block -> rank map. Read it only through xa-air-opt-rn-get, -has and -count.
pub fn xa_air_opt_rpo_rank(rpo: Val, nb: i64) -> Val {
    if (nb <= xa_air_opt_dense_cap()) {
        xa_air_opt_rn_fill(rpo, 0, vec![-1; (al_wrap((nb + 1))) as usize])
    } else {
        xa_air_opt_build_rpo_num(rpo, 0, HashMap::new())
    }
}

/// RPO rank of block `b` in a rank table, or nil when `b` is unreachable or not a block of the table's CFG.
pub fn xa_air_opt_rn_get(rn: Val, b: Val) -> Val {
    if i64_vecp(rn) {
        if (numberp(b) && (b >= 0) && (b < al_wrap((rn.len() - 1)))) {
            let r = al_vec_ref(rn, b);
            if (r < 0) {
                None
            } else {
                r
            }
        } else {
            None
        }
    } else {
        rn.get(b)
    }
}

/// True when block `b` is reachable in a rank table.
pub fn xa_air_opt_rn_has(rn: Val, b: Val) -> Val {
    if i64_vecp(rn) {
        (!((xa_air_opt_rn_get(rn, b)).is_none()))
    } else {
        rn.contains_key(b)
    }
}

/// Number of reachable blocks recorded in a rank table.
pub fn xa_air_opt_rn_count(rn: Val) -> Val {
    if i64_vecp(rn) {
        al_vec_ref(rn, al_wrap((rn.len() - 1)))
    } else {
        rn.len()
    }
}

/// The block -> rank map of a rank table, for consumers outside this module (dominator construction).
pub fn xa_air_opt_rn_map(rpo: Val, rn: Val) -> Val {
    if i64_vecp(rn) {
        xa_air_opt_build_rpo_num(rpo, 0, HashMap::new())
    } else {
        rn
    }
}

/// Successor list of block `s`: computed from the block when `succs` is nil, else read from the precomputed table (a
/// vector of successor lists indexed by block id, or a block -> successors map).
pub fn xa_air_opt_succs_at(succs: Val, s: Val, blocks: Val, blkidx: Val, scan_insts_p: Val) -> Val {
    if succs.is_none() {
        xa_air_opt_blk_succs_opt(al_vec_ref(blocks, s), blkidx, scan_insts_p)
    } else if vecp(succs) {
        al_vec_ref(succs, s)
    } else {
        succs.get(s)
    }
}

/// Iterative postorder DFS with dense visitation marks. The current cursor stays in arguments;
/// a saved frame whose last successor is being visited needs only its block ID.
// local
// !unique: seen: !i64-vec
fn xa_air_opt_rpo_dfs_dense(b: Val, edges: Val, parents: Val, seen: Vec<i64>, post: Val, blocks: Val, blkidx: Val, scan_insts_p: Val, succs: Val) -> Val {
    if edges.is_none() {
        let next = cons(b, post);
        if parents.is_none() {
            next
        } else {
            let frame = head(parents);
            if pairp(frame) {
                xa_air_opt_rpo_dfs_dense(head(frame), tail(frame), tail(parents), seen, next, blocks, blkidx, scan_insts_p, succs)
            } else {
                xa_air_opt_rpo_dfs_dense(frame, None, tail(parents), seen, next, blocks, blkidx, scan_insts_p, succs)
            }
        }
    } else {
        let s = head(edges);
        let more = tail(edges);
        if (al_vec_ref(seen, s) == 0) {
            let ss = xa_air_opt_succs_at(succs, s, blocks, blkidx, scan_insts_p);
            xa_air_opt_rpo_dfs_dense(s, ss, cons((if more.is_none() { b } else { cons(b, more) }), parents), i64_vec_set(seen, s, 1), post, blocks, blkidx, scan_insts_p, succs)
        } else {
            xa_air_opt_rpo_dfs_dense(b, more, parents, seen, post, blocks, blkidx, scan_insts_p, succs)
        }
    }
}

/// For large CFGs, build a sparse successor table instead of copying a large visitation vector in Stage 0.
// local
fn xa_air_opt_rpo_succs(blocks: Val, b: Val, nb: Val, blkidx: Val, scan_insts_p: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let ss = xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, scan_insts_p);
        xa_air_opt_rpo_succs(blocks, al_wrap((b + 1)), nb, blkidx, scan_insts_p, (if ss.is_none() { acc } else { map_put(acc, b, ss) }))
    }
}

/// Largest block or value count given a dense in-place `!i64-vec` scratch table: 4000 slots (32000 bytes) stay below the
/// 32 KiB young-generation object limit, and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
pub fn xa_air_opt_dense_cap() -> i64 {
    4000
}

/// Start RPO at entry, with bounded dense scratch space and a sparse fallback for larger CFGs.
pub fn xa_air_opt_rpo_dense(blocks: Val, blkidx: Val, scan_insts_p: Val, succs: Val) -> Val {
    let nb = blocks.len();
    if (nb <= 0) {
        None
    } else {
        let s0 = xa_air_opt_succs_at(succs, 0, blocks, blkidx, scan_insts_p);
        if s0.is_none() {
            vec![0]
        } else if (nb <= xa_air_opt_dense_cap()) {
            xa_air_opt_rpo_dfs_dense(0, s0, None, i64_vec_set(vec![0; (nb) as usize], 0, 1), None, blocks, blkidx, scan_insts_p, succs)
        } else {
            let sm = if succs.is_none() {
                xa_air_opt_rpo_succs(blocks, 1, nb, blkidx, scan_insts_p, map_put(HashMap::new(), 0, s0))
            } else {
                succs
            };
            xa_air_v_dfs_rpo_loop(vec![cons(0, s0)], map_put(HashMap::new(), 0, true), None, sm)
        }
    }
}

/// Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0, skipping instruction scans when no handler exists.
pub fn xa_air_opt_blks_rpo_opt(blocks: Val, blkidx: Val, has_hnd: Val) -> Val {
    let rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, None);
    cons(rpo, xa_air_opt_rpo_rank(rpo, blocks.len()))
}

/// Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0 without full CFG/idom.
pub fn xa_air_opt_blks_rpo(blocks: Val, blkidx: Val) -> Val {
    let has_hnd = xa_air_opt_has_handler_p(blocks, 0, blocks.len());
    xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd)
}

/// Returns the reachable RPO block list and RPO rank map for an AIR function.
pub fn xa_air_opt_fn_rpo(fn_: Val) -> Val {
    xa_air_opt_blks_rpo(xa_air_fn_blocks(fn_), xa_air_fn_blkidx(fn_))
}

/// Builds full CFG tables (succs, preds, in-edges), reachable RPO order, and immediate dominators.
pub fn xa_air_opt_blks_cfg_rpo(blocks: Val, blkidx: Val) -> Val {
    let nb = blocks.len();
    let cfg = xa_air_v_build_cfg_loop(
        blocks,
        0,
        nb,
        blkidx,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    );
    let succs_m = nth(1, cfg);
    let preds_m = nth(2, cfg);
    let s0 = succs_m.get(0);
    let rpo = xa_air_v_dfs_rpo_loop(vec![cons(0, s0)], map_put(HashMap::new(), 0, true), None, succs_m);
    let rpo_num = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
    let idom = xa_air_v_compute_idom_loop(rpo, preds_m, map_put(HashMap::new(), 0, 0), rpo_num);
    vec![cfg, rpo, rpo_num, idom]
}

/// Successor-list vector and predecessor map of blocks `b` down to 0 using `!map`, skipping catch scans without handlers.
// !unique: preds_m: !map
pub fn xa_air_opt_pri_loop(blocks: Val, b: i64, blkidx: Val, has_hnd: Val, succ_acc: Val, preds_m: HashMap<Val, Val>) -> Val {
    if (b < 0) {
        cons(xa_air_list_to_vec(succ_acc), preds_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let tedges = if term.is_none() {
            None
        } else {
            xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None)
        };
        let alledges = if al_truthy(&(has_hnd)) {
            {
                let insts = xa_air_blk_insts(blk);
                let cres = xa_air_v_catch_edges_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, None, None);
                if cres.is_none() {
                    tedges
                } else {
                    xa_append_fast(tedges, head(cres))
                }
            }
        } else {
            tedges
        };
        let succs = xa_air_v_edges_to_succs(alledges, None);
        xa_air_opt_pri_loop(blocks, al_wrap((b - 1)), blkidx, has_hnd, cons(succs, succ_acc), xa_air_opt_add_preds_u(b, succs, preds_m))
    }
}

/// `(preds-m rpo idom)` of xa-air-opt-blks-cfg-rpo (its `(nth 2 (nth 0 r))`, `(nth 1 r)` and `(nth 3 r)`), without the
/// edge, incoming-edge and handler-target tables, and with a dense RPO walk up to the dense cap.
pub fn xa_air_opt_blks_pri(blocks: Val, blkidx: Val) -> Val {
    let nb = blocks.len();
    if (nb > xa_air_opt_dense_cap()) {
        let cr = xa_air_opt_blks_cfg_rpo(blocks, blkidx);
        vec![nth(2, nth(0, cr)), nth(1, cr), nth(3, cr)]
    } else {
        let has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb);
        let sp = xa_air_opt_pri_loop(blocks, al_wrap((nb - 1)), blkidx, has_hnd, None, HashMap::new());
        let preds_m = tail(sp);
        let rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, head(sp));
        let idom = xa_air_opt_idom_dense(rpo, preds_m, nb, xa_air_opt_rpo_rank(rpo, nb));
        vec![preds_m, rpo, idom]
    }
}

/// Returns full CFG, RPO, and immediate-dominator tables for an AIR function.
pub fn xa_air_opt_fn_cfg_rpo(fn_: Val) -> Val {
    xa_air_opt_blks_cfg_rpo(xa_air_fn_blocks(fn_), xa_air_fn_blkidx(fn_))
}

/// Remaps an RPO list of old block IDs through an old-to-new ID table (a map, or the dense table of
/// xa-air-opt-idm-fill), dropping omitted blocks in O(B).
pub fn xa_air_opt_remap_rpo(rpo: Val, id_map: Val, acc: Val) -> Val {
    if rpo.is_none() {
        reverse(acc)
    } else if i64_vecp(id_map) {
        let nid = al_vec_ref(id_map, head(rpo));
        xa_air_opt_remap_rpo(tail(rpo), id_map, (if (nid < 0) { acc } else { cons(nid, acc) }))
    } else {
        let nid = id_map.get(head(rpo));
        xa_air_opt_remap_rpo(tail(rpo), id_map, (if nid.is_none() { acc } else { cons(nid, acc) }))
    }
}

/// Fills the dense old -> new block ID table of a compaction that keeps block 0 and every reachable block not in
/// `absorbed` (nil for none), numbering kept blocks contiguously in index order; -1 marks a dropped block.
// local
// !unique: v: !i64-vec, -> !i64-vec
fn xa_air_opt_idm_fill(b: i64, nb: i64, rpo_num: Val, absorbed: Val, next: i64, v: Vec<i64>) -> Vec<i64> {
    if (b >= nb) {
        v
    } else if (((b == 0) || al_truthy(&(xa_air_opt_rn_has(rpo_num, b)))) &&
        (absorbed.is_none() || (!absorbed.contains_key(b)))) {
        xa_air_opt_idm_fill(al_wrap((b + 1)), nb, rpo_num, absorbed, al_wrap((next + 1)), i64_vec_set(v, b, next))
    } else {
        xa_air_opt_idm_fill(al_wrap((b + 1)), nb, rpo_num, absorbed, next, v)
    }
}

/// Old -> new block ID table for a compaction (see xa-air-opt-idm-fill): dense up to the dense cap, else the map the
/// renumbering loop built.
pub fn xa_air_opt_idm_table(nb: i64, rpo_num: Val, absorbed: Val, id_map: Val) -> Val {
    if (nb <= xa_air_opt_dense_cap()) {
        xa_air_opt_idm_fill(0, nb, rpo_num, absorbed, 0, vec![-1; (nb) as usize])
    } else {
        id_map
    }
}

/// Initial old -> new ID map of a renumbering loop: none when xa-air-opt-idm-table rebuilds a dense table afterwards.
pub fn xa_air_opt_idm_init(nb: i64) -> Val {
    if (nb <= xa_air_opt_dense_cap()) {
        None
    } else {
        HashMap::new()
    }
}

/// Retains entry block 0 and reachable blocks while renumbering contiguously and recording old-to-new IDs in one pass
/// (only into a non-nil `id-map`).
pub fn xa_air_opt_prune_renum_loop(blocks: Val, b: Val, nb: Val, rpo_num: Val, next_id: Val, blk_acc: Val, blkidx: Val, id_map: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(blk_acc)), blkidx, id_map]
    } else if ((b == 0) || al_truthy(&(xa_air_opt_rn_has(rpo_num, b)))) {
        let blk0 = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk0);
        let nblk = if (b == next_id) {
            blk0
        } else {
            xa_air_mk_blk(
                next_id,
                bname,
                xa_air_blk_params(blk0),
                xa_air_blk_insts(blk0),
                xa_air_blk_term(blk0),
                xa_air_blk_attrs(blk0)
            )
        };
        xa_air_opt_prune_renum_loop(blocks, al_wrap((b + 1)), nb, rpo_num, al_wrap((next_id + 1)), cons(nblk, blk_acc), map_put(blkidx, bname, next_id), (if id_map.is_none() { None } else { map_put(id_map, b, next_id) }))
    } else {
        xa_air_opt_prune_renum_loop(blocks, al_wrap((b + 1)), nb, rpo_num, next_id, blk_acc, blkidx, id_map)
    }
}

/// Drops CFG-unreachable blocks via RPO reachability and renumbers surviving blocks in-place, preserving mapped RPO.
pub fn xa_air_opt_prune_unreachable_with_rpo(blocks: Val, blkidx: Val, rr_opt: Val) -> Val {
    let nb = blocks.len();
    if (nb <= 1) {
        vec![blocks, blkidx, None, (if (nb == 1) { vec![0] } else { None })]
    } else {
        let rr0 = (if rr_opt.is_none() { xa_air_opt_blks_rpo(blocks, blkidx) } else { rr_opt });
        let rr = if ((xa_air_opt_rn_count(tail(rr0)) < nb) &&
                al_truthy(&(xa_air_opt_rpo_has_hcase_p(head(rr0), blocks)))) {
            xa_air_opt_blks_rpo_opt(blocks, blkidx, true)
        } else {
            rr0
        };
        let rpo = head(rr);
        let rpo_num = tail(rr);
        if (xa_air_opt_rn_count(rpo_num) == nb) {
            vec![blocks, blkidx, None, rpo]
        } else {
            let pr = xa_air_opt_prune_renum_loop(blocks, 0, nb, rpo_num, 0, None, HashMap::new(), xa_air_opt_idm_init(nb));
            let nrpo = xa_air_opt_remap_rpo(rpo, xa_air_opt_idm_table(nb, rpo_num, None, nth(2, pr)), None);
            vec![nth(0, pr), nth(1, pr), true, nrpo]
        }
    }
}

/// Prunes unreachable blocks without a precomputed RPO, returning `(blocks blkidx changed-p)`.
pub fn xa_air_opt_prune_unreachable_core(blocks: Val, blkidx: Val) -> Val {
    let pr = xa_air_opt_prune_unreachable_with_rpo(blocks, blkidx, None);
    vec![nth(0, pr), nth(1, pr), nth(2, pr)]
}

/// Prunes unreachable blocks from an AIR function and rebuilds metadata when blocks are removed.
pub fn xa_air_opt_prune_unreachable(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let pr = xa_air_opt_prune_unreachable_core(blocks, xa_air_fn_blkidx(fn_));
    if (nth(2, pr)).is_none() {
        fn_
    } else {
        xa_air_opt_rebuild_fn(fn_, nth(0, pr))
    }
}

/// Effect-safe DCE (shared between H and L)
/// Computes an instruction's effects using the descriptor already looked up by the caller.
pub fn xa_air_opt_inst_eff_with_info(inst: Val, info: Vec<Val>) -> i64 {
    let attrs = xa_air_inst_attrs(inst);
    let op_eff = xa_air_v_op_eff(info);
    if attrs.is_none() {
        op_eff
    } else {
        (op_eff | tail(xa_air_v_attr_eff_mask(attrs, 0, None)))
    }
}

/// Computes base and explicit effects; unknown opcodes conservatively have every effect.
pub fn xa_air_opt_inst_eff_mask(inst: Val) -> i64 {
    let info = xa_air_op_info(xa_air_inst_op(inst));
    if info.is_none() {
        511
    } else {
        xa_air_opt_inst_eff_with_info(inst, info)
    }
}

/// Identifies scoping/tagging ops (l.tag, catch/arena enter/exit, h.fuel) that DCE must never remove.
pub fn xa_air_opt_protected_op_p(opstr: String) -> bool {
    (
        (opstr == "l.tag") ||
        (
            (opstr == "h.catch.enter") ||
            (
                (opstr == "h.catch.exit") ||
                ((opstr == "h.arena.enter") || ((opstr == "h.arena.exit") || (opstr == "h.fuel")))
            )
        )
    )
}

/// Fast-path predicate for 0-effect, non-protected AIR-H/AIR-L ops that DCE may drop when unused and unattributed.
pub fn xa_air_opt_dce_pure_fast_p(opstr: Val) -> Val {
    if (opstr.len() < 3) {
        None
    } else {
        let c0 = al_at(opstr, 0);
        let c2 = al_at(opstr, 2);
        if (c0 == 104) {
            (
                ((c2 == 99) && (opstr == "h.const")) ||
                (((c2 == 105) && (opstr == "h.is")) || ((c2 == 110) && (opstr == "h.null?")))
            )
        } else if (!(c0 == 108)) {
            None
        } else if (c2 == 97) {
            ((opstr == "l.add") || (opstr == "l.and"))
        } else if (c2 == 101) {
            (opstr == "l.eq")
        } else if (c2 == 102) {
            (opstr == "l.fix.word")
        } else if (c2 == 103) {
            ((opstr == "l.gt") || (opstr == "l.ge"))
        } else if (c2 == 108) {
            ((opstr == "l.lt") || (opstr == "l.le"))
        } else if (c2 == 109) {
            (opstr == "l.mul")
        } else if (c2 == 110) {
            ((opstr == "l.ne") || ((opstr == "l.neg") || (opstr == "l.not")))
        } else if (c2 == 111) {
            (opstr == "l.or")
        } else if (c2 == 115) {
            (
                (opstr == "l.sub") ||
                (
                    (opstr == "l.shl") ||
                    ((opstr == "l.shr") || ((opstr == "l.sar") || ((opstr == "l.select") || (opstr == "l.sext"))))
                )
            )
        } else if (c2 == 117) {
            ((opstr == "l.ult") || ((opstr == "l.ule") || ((opstr == "l.ugt") || (opstr == "l.uge"))))
        } else if (c2 == 118) {
            (opstr == "l.val.bits")
        } else if (c2 == 120) {
            (opstr == "l.xor")
        } else if (c2 == 122) {
            (opstr == "l.zext")
        } else {
            None
        }
    }
}

/// Tests effects only after all destinations are known dead; retain every original DCE exclusion.
// local
fn xa_air_opt_dce_dead_effects_p(inst: Val, single: Val) -> Val {
    let op = xa_air_inst_op(inst);
    let opstr = (if stringp(op) { op } else { op.to_string() });
    al_or(
        if al_truthy(&(single)) {
            (if xa_air_inst_attrs(inst).is_none() { xa_air_opt_dce_pure_fast_p(opstr) } else { None })
        } else {
            None
        },
        || (
            (!al_truthy(&(xa_air_opt_protected_op_p(opstr)))) &&
            ((xa_air_opt_inst_eff_mask(inst) & 510) == 0)
        )
    )
}

/// Checks whether an instruction is dead and effect-safe to drop: non-protected, no non-read
/// effects (mask & 510 == 0), at least one destination, and zero remaining destination uses.
pub fn xa_air_opt_dce_droppable_p(inst: Val, uses_m: XaAirOptUseMap) -> bool {
    let dsts = xa_air_inst_dsts(inst);
    if dsts.is_none() {
        None
    } else if tail(dsts).is_none() {
        if (!uses_m.contains_key(head(head(dsts)))) {
            xa_air_opt_dce_dead_effects_p(inst, true)
        } else {
            None
        }
    } else {
        if al_truthy(&(xa_air_opt_all_dsts_unused_p(dsts, uses_m))) {
            xa_air_opt_dce_dead_effects_p(inst, None)
        } else {
            None
        }
    }
}

/// Verifies that none of an instruction's destination SSA names appear in the live use-count map.
pub fn xa_air_opt_all_dsts_unused_p(dsts: Vec<Val>, uses_m: XaAirOptUseMap) -> bool {
    if dsts.is_none() {
        true
    } else if uses_m.contains_key(xa_air_v_dst_name(head(dsts))) {
        None
    } else {
        xa_air_opt_all_dsts_unused_p(tail(dsts), uses_m)
    }
}

/// Counts uses directly from a worklist, without projecting a second list of SSA names.
pub fn xa_air_opt_count_uses_ops(wl: Vec<Val>, uses_m: XaAirOptUseMap) -> XaAirOptUseMap {
    if wl.is_none() {
        uses_m
    } else {
        let op = head(wl);
        let rem = tail(wl);
        if (!pairp(op)) {
            xa_air_opt_count_uses_ops(rem, uses_m)
        } else {
            let tag = head(op);
            if al_eq(tag, sym("var")) {
                let v = head(tail(op));
                let c0 = uses_m.get(v);
                xa_air_opt_count_uses_ops(rem, map_put(uses_m, v, (if c0.is_none() { 1 } else { al_wrap((c0 + 1)) })))
            } else if al_eq(tag, sym("blk-ref")) {
                let args = nth(2, op);
                xa_air_opt_count_uses_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), uses_m)
            } else if al_eq(tag, sym("sw-arm")) {
                let bref = nth(2, op);
                if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
                    let args = nth(2, bref);
                    xa_air_opt_count_uses_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), uses_m)
                } else {
                    xa_air_opt_count_uses_ops(rem, uses_m)
                }
            } else {
                xa_air_opt_count_uses_ops(rem, uses_m)
            }
        }
    }
}

/// Increments use counts in the live use-count map for each SSA variable referenced by an op.
pub fn xa_air_opt_inc_vars_uses(vars: XaAirOptStrList, uses_m: XaAirOptUseMap) -> XaAirOptUseMap {
    if vars.is_none() {
        uses_m
    } else {
        let v = head(vars);
        let c0 = uses_m.get(v);
        let c = (if c0.is_none() { 1 } else { al_wrap((c0 + 1)) });
        xa_air_opt_inc_vars_uses(tail(vars), map_put(uses_m, v, c))
    }
}

/// Decrements operand use counts when DCE drops an instruction, deleting entries that hit zero
/// so newly dead upstream definitions are exposed within the same backward sweep.
pub fn xa_air_opt_dec_vars_uses(vars: XaAirOptStrList, uses_m: XaAirOptUseMap) -> XaAirOptUseMap {
    if vars.is_none() {
        uses_m
    } else {
        let v = head(vars);
        let c = uses_m.get(v);
        if c.is_none() {
            xa_air_opt_dec_vars_uses(tail(vars), uses_m)
        } else {
            xa_air_opt_dec_vars_uses(tail(vars), (if (c <= 1) { map_del(uses_m, v) } else { map_put(uses_m, v, al_wrap((c - 1))) }))
        }
    }
}

/// Accumulates SSA variable use counts across all instructions in a basic block without intermediate list allocation.
pub fn xa_air_opt_count_uses_insts(insts: Vec<Val>, i: i64, n: i64, uses_m: XaAirOptUseMap) -> XaAirOptUseMap {
    if (i >= n) {
        uses_m
    } else {
        xa_air_opt_count_uses_insts(insts, al_wrap((i + 1)), n, xa_air_opt_count_uses_ops(xa_air_inst_args(al_vec_ref(insts, i)), uses_m))
    }
}

/// Computes whole-function SSA variable use counts across all instructions and terminators.
pub fn xa_air_opt_count_uses_blks(blocks: Vec<Val>, b: i64, nb: i64, uses_m: XaAirOptUseMap) -> XaAirOptUseMap {
    if (b >= nb) {
        uses_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let u1 = xa_air_opt_count_uses_insts(insts, 0, insts.len(), uses_m);
        let u2 = (if term.is_none() { u1 } else { xa_air_opt_count_uses_ops(xa_air_term_args(term), u1) });
        xa_air_opt_count_uses_blks(blocks, al_wrap((b + 1)), nb, u2)
    }
}

/// Decrements SSA variable use counts directly from an operand worklist (descending into blk-ref and sw-arm args)
/// without allocating an intermediate var list, deleting entries that hit zero to expose upstream dead ops immediately.
pub fn xa_air_opt_dec_uses_ops(wl: Vec<Val>, uses_m: XaAirOptUseMap) -> XaAirOptUseMap {
    if wl.is_none() {
        uses_m
    } else {
        let op = head(wl);
        let rem = tail(wl);
        if (!pairp(op)) {
            xa_air_opt_dec_uses_ops(rem, uses_m)
        } else {
            let tag = head(op);
            if al_eq(tag, sym("var")) {
                let v = head(tail(op));
                let c = uses_m.get(v);
                if c.is_none() {
                    xa_air_opt_dec_uses_ops(rem, uses_m)
                } else {
                    xa_air_opt_dec_uses_ops(rem, (if (c <= 1) { map_del(uses_m, v) } else { map_put(uses_m, v, al_wrap((c - 1))) }))
                }
            } else if al_eq(tag, sym("blk-ref")) {
                let args = nth(2, op);
                xa_air_opt_dec_uses_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), uses_m)
            } else if al_eq(tag, sym("sw-arm")) {
                let bref = nth(2, op);
                if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
                    let args = nth(2, bref);
                    xa_air_opt_dec_uses_ops((if rem.is_none() { args } else { xa_rev_prepend(args, rem) }), uses_m)
                } else {
                    xa_air_opt_dec_uses_ops(rem, uses_m)
                }
            } else {
                xa_air_opt_dec_uses_ops(rem, uses_m)
            }
        }
    }
}

/// Sweeps a block's instructions backwards, deleting dead effect-safe ops and updating use counts.
/// Skips the untouched suffix until the first deletion, then builds only the shortened vector.
pub fn xa_air_opt_dce_filter_rev(insts: Vec<Val>, i: i64, uses_m: XaAirOptUseMap, acc: Vec<Val>, changed: bool) -> Vec<Val> {
    if (i < 0) {
        vec![(if al_truthy(&(changed)) { xa_air_list_to_vec(acc) } else { insts }), uses_m, changed]
    } else {
        let ins = al_vec_ref(insts, i);
        if al_truthy(&(xa_air_opt_dce_droppable_p(ins, uses_m))) {
            xa_air_opt_dce_filter_rev(insts, al_wrap((i - 1)), xa_air_opt_dec_uses_ops(xa_air_inst_args(ins), uses_m), if al_truthy(&(changed)) {
                acc
            } else {
                xa_air_opt_dce_copy_suffix(insts, al_wrap((i + 1)), al_wrap((insts.len() - 1)), None)
            }, true)
        } else {
            xa_air_opt_dce_filter_rev(insts, al_wrap((i - 1)), uses_m, (if al_truthy(&(changed)) { cons(ins, acc) } else { None }), changed)
        }
    }
}

/// Copies the already-checked suffix only when a DCE deletion requires a new vector.
pub fn xa_air_opt_dce_copy_suffix(insts: Vec<Val>, start: i64, i: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i < start) {
        acc
    } else {
        xa_air_opt_dce_copy_suffix(insts, start, al_wrap((i - 1)), cons(al_vec_ref(insts, i), acc))
    }
}

/// Runs one reverse-RPO backward DCE sweep over blocks so cascading dead chains collapse in one pass.
pub fn xa_air_opt_dce_rev_rpo_blks(rev_rpo: XaAirOptIntList, blocks: Vec<Val>, uses_m: XaAirOptUseMap, blks_m: HashMap<Val, Val>, changed: bool) -> Vec<Val> {
    if rev_rpo.is_none() {
        vec![blks_m, uses_m, changed]
    } else {
        let b = head(rev_rpo);
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        if (n == 0) {
            xa_air_opt_dce_rev_rpo_blks(tail(rev_rpo), blocks, uses_m, blks_m, changed)
        } else {
            let fr = xa_air_opt_dce_filter_rev(insts, al_wrap((n - 1)), uses_m, None, None);
            let ninsts = nth(0, fr);
            let uses1 = nth(1, fr);
            let bchg = nth(2, fr);
            let nblks_m = if bchg.is_none() {
                blks_m
            } else {
                map_put(blks_m, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ninsts,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ))
            };
            xa_air_opt_dce_rev_rpo_blks(tail(rev_rpo), blocks, uses1, nblks_m, (if al_truthy(&(changed)) { changed } else { bchg }))
        }
    }
}

/// Runs one backward DCE sweep in reverse block-index order, rebuilding the block vector directly.
pub fn xa_air_opt_dce_rev_idx_blks(blocks: Vec<Val>, b: i64, uses_m: XaAirOptUseMap, acc: Vec<Val>, changed: bool) -> (Val, Val) {
    if (b < 0) {
        cons(xa_air_list_to_vec(acc), changed)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        if (n == 0) {
            xa_air_opt_dce_rev_idx_blks(blocks, al_wrap((b - 1)), uses_m, cons(blk, acc), changed)
        } else {
            let fr = xa_air_opt_dce_filter_rev(insts, al_wrap((n - 1)), uses_m, None, None);
            let ninsts = nth(0, fr);
            let uses1 = nth(1, fr);
            let bchg = nth(2, fr);
            let nblk = if bchg.is_none() {
                blk
            } else {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ninsts,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            };
            xa_air_opt_dce_rev_idx_blks(blocks, al_wrap((b - 1)), uses1, cons(nblk, acc), (if al_truthy(&(changed)) { changed } else { bchg }))
        }
    }
}

/// Iterates reverse-index DCE up to a fixed pass limit until reaching a fixed point.
pub fn xa_air_opt_dce_loop_st(blocks: Vec<Val>, rem_iters: i64, any_changed: bool) -> (Val, Val) {
    if (rem_iters <= 0) {
        cons(blocks, any_changed)
    } else {
        let nb = blocks.len();
        let uses_m = xa_air_opt_count_uses_blks(blocks, 0, nb, HashMap::new());
        let pr = xa_air_opt_dce_rev_idx_blks(blocks, al_wrap((nb - 1)), uses_m, None, None);
        if tail(pr).is_none() {
            cons(blocks, any_changed)
        } else {
            xa_air_opt_dce_loop_st(head(pr), al_wrap((rem_iters - 1)), true)
        }
    }
}

/// Runs bounded reverse-index DCE and returns only the resulting block vector.
pub fn xa_air_opt_dce_loop(blocks: Vec<Val>, rem_iters: i64) -> Vec<Val> {
    head(xa_air_opt_dce_loop_st(blocks, rem_iters, None))
}

/// Fact matching & disjointness helpers shared by AIR-H, GVN and AIR-L.
/// Converts an AIR-H check kind name into its canonical fact form ("fix" or ("kind" k)).
pub fn xa_air_opt_h_kind_to_fact(k: Val) -> Val {
    if (k == "fix") {
        "fix"
    } else if (!xa_air_kind_info(k).is_none()) {
        vec!["kind", k]
    } else {
        None
    }
}

/// Extracts the low-3-bit runtime value tag (0..7) implied by a single fact, or -1 if unknown.
pub fn xa_air_opt_h_fact_tag(f: Val) -> Val {
    if (f == "fix") {
        0
    } else if (pairp(f) && (head(f) == "tag")) {
        nth(1, f)
    } else if (pairp(f) && (head(f) == "kind")) {
        let ki = xa_air_kind_info(nth(1, f));
        if ki.is_none() {
            -1
        } else {
            nth(1, ki)
        }
    } else {
        -1
    }
}

/// Returns the first concrete runtime value tag implied by a fact list, or -1 if none.
pub fn xa_air_opt_h_facts_known_tag(flist: Val) -> Val {
    if flist.is_none() {
        -1
    } else {
        let tg = xa_air_opt_h_fact_tag(head(flist));
        if (tg >= 0) {
            tg
        } else {
            xa_air_opt_h_facts_known_tag(tail(flist))
        }
    }
}

/// Extracts the first explicit ("kind" k) entry from a fact list, or nil if absent.
pub fn xa_air_opt_h_facts_known_kind(flist: Val) -> Val {
    if flist.is_none() {
        None
    } else {
        let f = head(flist);
        if (pairp(f) && (head(f) == "kind")) {
            nth(1, f)
        } else {
            xa_air_opt_h_facts_known_kind(tail(flist))
        }
    }
}

/// Normalizes shorthand AIR-H kind aliases (str/sym/clo/struct) to canonical kind names.
pub fn xa_air_opt_h_kind_norm(k: Val) -> Val {
    if (k == "str") {
        "string"
    } else if (k == "sym") {
        "symbol"
    } else if (k == "clo") {
        "closure"
    } else if (k == "struct") {
        "vec"
    } else {
        k
    }
}

/// Checks whether a kind belongs to the vec family (vec, raw-f64-struct, or raw-i64-struct).
pub fn xa_air_opt_h_vec_subkind_p(k: Val) -> Val {
    let kn = xa_air_opt_h_kind_norm(k);
    ((kn == "vec") || ((kn == "raw-f64-struct") || (kn == "raw-i64-struct")))
}

/// Maps a normalized AIR-H kind name to its runtime 3-bit value tag, or -1 if union/unknown.
pub fn xa_air_opt_h_kind_tag(k: Val) -> Val {
    let kn = xa_air_opt_h_kind_norm(k);
    if (kn == "fix") {
        0
    } else if (kn == "nil") {
        7
    } else {
        let ki = xa_air_kind_info(kn);
        if ki.is_none() {
            -1
        } else {
            nth(1, ki)
        }
    }
}

/// Verifies that a kind name is recognized (concrete tag or number/list union) before claiming disjointness.
pub fn xa_air_opt_h_known_kind_p(k: Val) -> Val {
    let kn = xa_air_opt_h_kind_norm(k);
    ((kn == "number") || ((kn == "list") || (xa_air_opt_h_kind_tag(kn) >= 0)))
}

/// Tests whether a proven kind satisfies a target kind check, respecting vec/list/number subkinds.
pub fn xa_air_opt_h_kind_satisfy_p(kk: Val, kind: Val) -> Val {
    let k1 = xa_air_opt_h_kind_norm(kk);
    let k2 = xa_air_opt_h_kind_norm(kind);
    if (k1 == k2) {
        true
    } else if (k2 == "vec") {
        xa_air_opt_h_vec_subkind_p(k1)
    } else if (k2 == "list") {
        ((k1 == "pair") || (k1 == "nil"))
    } else if (k2 == "number") {
        ((k1 == "fix") || ((k1 == "bigint") || (k1 == "f64")))
    } else {
        None
    }
}

/// Tests whether a single proven fact ("fix", tag, or kind) entails a target kind check.
pub fn xa_air_opt_h_fact_satisfy_p(f: Val, kind: Val) -> Val {
    let k2 = xa_air_opt_h_kind_norm(kind);
    if (f == "fix") {
        ((k2 == "fix") || (k2 == "number"))
    } else if (pairp(f) && (head(f) == "tag")) {
        let tg = nth(1, f);
        if (tg == 0) {
            ((k2 == "fix") || (k2 == "number"))
        } else if (tg == 1) {
            ((k2 == "pair") || (k2 == "list"))
        } else if (tg == 2) {
            (k2 == "string")
        } else if (tg == 3) {
            (k2 == "symbol")
        } else if (tg == 4) {
            (k2 == "closure")
        } else if (tg == 6) {
            ((k2 == "bigint") || (k2 == "number"))
        } else if (tg == 7) {
            ((k2 == "list") || (k2 == "nil"))
        } else {
            None
        }
    } else if (pairp(f) && (head(f) == "kind")) {
        xa_air_opt_h_kind_satisfy_p(nth(1, f), k2)
    } else {
        None
    }
}

/// Checks if any fact on a value proves a target kind, enabling h.check elision and h.is true-folding.
pub fn xa_air_opt_h_facts_satisfy_p(flist: Val, kind: Val) -> Val {
    if flist.is_none() {
        None
    } else if al_truthy(&(xa_air_opt_h_fact_satisfy_p(head(flist), kind))) {
        true
    } else {
        xa_air_opt_h_facts_satisfy_p(tail(flist), kind)
    }
}

/// Tests whether two recognized AIR-H kinds are provably disjoint (handling union kinds and tag-5 subkinds)
/// so h.is can safely fold to false.
pub fn xa_air_opt_h_kind_disjoint_p(kk: Val, kind: Val) -> Val {
    let k1 = xa_air_opt_h_kind_norm(kk);
    let k2 = xa_air_opt_h_kind_norm(kind);
    if ((!al_truthy(&(xa_air_opt_h_known_kind_p(k1)))) ||
        (!al_truthy(&(xa_air_opt_h_known_kind_p(k2))))) {
        None
    } else if (k1 == k2) {
        None
    } else if (k2 == "vec") {
        (!al_truthy(&(xa_air_opt_h_vec_subkind_p(k1))))
    } else if (k1 == "vec") {
        (!al_truthy(&(xa_air_opt_h_vec_subkind_p(k2))))
    } else if (k2 == "number") {
        (!((k1 == "fix") || (k1 == "bigint") || (k1 == "f64")))
    } else if (k1 == "number") {
        (!((k2 == "fix") || (k2 == "bigint") || (k2 == "f64")))
    } else if (k2 == "list") {
        (!((k1 == "pair") || (k1 == "nil")))
    } else if (k1 == "list") {
        (!((k2 == "pair") || (k2 == "nil")))
    } else {
        let tg1 = xa_air_opt_h_kind_tag(k1);
        let tg2 = xa_air_opt_h_kind_tag(k2);
        if ((tg1 < 0) || (tg2 < 0)) {
            None
        } else if (!(tg1 == tg2)) {
            true
        } else if (tg1 == 5) {
            (!(k1 == k2))
        } else {
            None
        }
    }
}

/// Tests whether a single fact rules out a queried kind while keeping generic tag-5 heap objects conservative.
pub fn xa_air_opt_h_fact_disjoint_p(f: Val, kind: Val) -> Val {
    let k2 = xa_air_opt_h_kind_norm(kind);
    if (f == "fix") {
        xa_air_opt_h_kind_disjoint_p("fix", k2)
    } else if (pairp(f) && (head(f) == "kind")) {
        xa_air_opt_h_kind_disjoint_p(nth(1, f), k2)
    } else if (pairp(f) && (head(f) == "tag")) {
        let tg = nth(1, f);
        if (tg == 0) {
            xa_air_opt_h_kind_disjoint_p("fix", k2)
        } else if (tg == 1) {
            xa_air_opt_h_kind_disjoint_p("pair", k2)
        } else if (tg == 2) {
            xa_air_opt_h_kind_disjoint_p("string", k2)
        } else if (tg == 3) {
            xa_air_opt_h_kind_disjoint_p("symbol", k2)
        } else if (tg == 4) {
            xa_air_opt_h_kind_disjoint_p("closure", k2)
        } else if (tg == 6) {
            xa_air_opt_h_kind_disjoint_p("bigint", k2)
        } else if (tg == 7) {
            xa_air_opt_h_kind_disjoint_p("nil", k2)
        } else if (tg == 5) {
            if (k2 == "list") {
                true
            } else if (k2 == "number") {
                None
            } else {
                let ktg = xa_air_opt_h_kind_tag(k2);
                ((ktg >= 0) && (!(ktg == 5)))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when masked header subtag `k` denotes a fixed-length vector whose element count lives at byte offset +3.
pub fn xa_air_opt_dp_vec_subtag_p(k: Val) -> Val {
    ((k == 104) || ((k == 248) || ((k == 136) || ((k == 56) || ((k == 88) || (k == 184))))))
}

/// Keep only GC-/call-invariant entries (`s104:`, `ref:`, and `shl3:`) from dom-prop `ptr-m` across merges and calls.
pub fn xa_air_opt_dp_keep_ptr_inv(ks: Val, ptr_m: Val, out: Val) -> Val {
    if ks.is_none() {
        out
    } else {
        let k = head(ks);
        xa_air_opt_dp_keep_ptr_inv(tail(ks), ptr_m, if (stringp(k) &&
                (((k.len() >= 5) &&
                        (al_truthy(&(string_eq_at(k, 0, "s104:"))) || al_truthy(&(string_eq_at(k, 0, "shl3:"))))) ||
                    ((k.len() >= 4) && al_truthy(&(string_eq_at(k, 0, "ref:")))))) {
            map_put(out, k, ptr_m.get(k))
        } else {
            out
        })
    }
}

/// Retain immutable `"vl:"` (fixed-length vector element count) keys across dominator merges without extending `"vb:"` live ranges across loops.
pub fn xa_air_opt_dp_keep_vl(add_m: Val) -> Val {
    al_map_fold((|out, k, v| {
        if (stringp(k) &&
            (k.len() >= 3) &&
            (al_truthy(&(string_eq_at(k, 0, "vl:"))) || al_truthy(&(string_eq_at(k, 0, "vb:"))))) {
            map_put(out, k, v)
        } else {
            out
        }
    }), HashMap::new(), add_m)
}

/// Propagate non-negative `srng` bounds from `(l.shl base 3)` (`"shl3:<v>" -> base` in `ptr-m`) back to `base`.
/// Sound because `"shl3:"` is recorded only for fit61 `base` (`base * 8` cannot wrap signed i64).
pub fn xa_air_opt_l_dp_srng_unshl3_var(opnd: Val, ptr_m: Val, srng: Val) -> Val {
    if ((ptr_m.len() == 0) || (!(al_eq(xa_air_v_op_tag(opnd), sym("var"))))) {
        srng
    } else {
        let vn = xa_air_v_op_arg1(opnd);
        let base = ptr_m.get(concat("shl3:", vn));
        let rv = (if base.is_none() { None } else { srng.get(vn) });
        if rv.is_none() {
            srng
        } else {
            let lo = head(rv);
            let hi = tail(rv);
            let blo = if ((!lo.is_none()) && (lo >= 0) && (lo <= 1152921504606846968)) {
                (al_wrap((lo + 7)) >> 3)
            } else {
                None
            };
            let bhi = (if ((!hi.is_none()) && (hi >= 0) && (hi <= 1152921504606846975)) { (hi >> 3) } else { None });
            if (blo.is_none() && bhi.is_none()) {
                srng
            } else {
                xa_air_opt_l_dp_srng_tighten(srng, base, blo, bhi)
            }
        }
    }
}

/// Apply `xa-air-opt-l-dp-srng-edge` and project any tightened `shl3:` bounds back to their unshifted base vars.
pub fn xa_air_opt_l_dp_srng_edge_shl(cinfo: Val, pol: Val, valtbl: Val, ptr_m: Val, srng: Val) -> Val {
    let s1 = xa_air_opt_l_dp_srng_edge(cinfo, pol, valtbl, srng);
    if (al_eq(s1, srng) || (ptr_m.len() == 0)) {
        s1
    } else {
        xa_air_opt_l_dp_srng_unshl3_var(nth(2, cinfo), ptr_m, xa_air_opt_l_dp_srng_unshl3_var(nth(1, cinfo), ptr_m, s1))
    }
}

/// True when runtime routine `rtn` returns a packed fixed-length vector with identical subtag and element count as arg 0.
/// Plain `rt_{fbip,b}_vec_set` are excluded because `rt_vec_set_raw` converts raw structs (subtags 120/152) to subtag 104.
pub fn xa_air_opt_dp_len_pres_rt_p(rtn: Val) -> Val {
    (
        stringp(rtn) &&
        (
            (rtn == "rt_fbip_u8_vec_set") ||
            (
                (rtn == "rt_b_u8_vec_set") ||
                (
                    (rtn == "rt_fbip_u8_vec_set_u16") ||
                    (
                        (rtn == "rt_b_u8_vec_set_u16") ||
                        (
                            (rtn == "rt_fbip_u8_vec_set_u32") ||
                            (
                                (rtn == "rt_b_u8_vec_set_u32") ||
                                (
                                    (rtn == "rt_fbip_u8_vec_set_u56") ||
                                    (
                                        (rtn == "rt_b_u8_vec_set_u56") ||
                                        (
                                            (rtn == "rt_fbip_u8_vec_copy") ||
                                            (
                                                (rtn == "rt_b_u8_vec_copy") ||
                                                (
                                                    (rtn == "rt_fbip_u8_vec_fill") ||
                                                    (
                                                        (rtn == "rt_b_u8_vec_fill") ||
                                                        (
                                                            (rtn == "rt_fbip_u8_vec_copy_str") ||
                                                            (
                                                                (rtn == "rt_b_u8_vec_copy_str") ||
                                                                (
                                                                    (rtn == "rt_fbip_i64_vec_set") ||
                                                                    (
                                                                        (rtn == "rt_b_i64_vec_set") ||
                                                                        (
                                                                            (rtn == "rt_fbip_f64_vec_set") ||
                                                                            (
                                                                                (rtn == "rt_b_f64_vec_set") ||
                                                                                (
                                                                                    (rtn == "rt_fbip_i32_vec_set") ||
                                                                                    ((rtn == "rt_b_i32_vec_set") || ((rtn == "rt_fbip_f32_vec_set") || (rtn == "rt_b_f32_vec_set")))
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

/// Resolve `v` through `ref:` in `pm` (returns `v` when absent).
pub fn xa_air_opt_dp_ref_get(v: Val, pm: Val) -> Val {
    let r = (if (pm.len() > 0) { pm.get(concat("ref:", v)) } else { None });
    if r.is_none() {
        v
    } else {
        r
    }
}

/// Sole `blk-ref` edge argument list from block `pid` to block named `tname`, else nil.
pub fn xa_air_opt_dp_pred_eargs(pid: Val, tname: Val, blocks: Val) -> Val {
    let tm = xa_air_blk_term(al_vec_ref(blocks, pid));
    let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if ((op == "jump") &&
        pairp(as_) &&
        al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")) &&
        (xa_air_v_op_arg1(head(as_)) == tname)) {
        xa_air_v_op_arg2(head(as_))
    } else if ((op == "br") && pairp(as_) && pairp(tail(as_)) && pairp(tail(tail(as_)))) {
        let t1 = nth(1, as_);
        let f1 = nth(2, as_);
        let mt = (al_eq(xa_air_v_op_tag(t1), sym("blk-ref")) && (xa_air_v_op_arg1(t1) == tname));
        let mf = (al_eq(xa_air_v_op_tag(f1), sym("blk-ref")) && (xa_air_v_op_arg1(f1) == tname));
        if (al_truthy(&(mt)) && (!al_truthy(&(mf)))) {
            xa_air_v_op_arg2(t1)
        } else if (al_truthy(&(mf)) && (!al_truthy(&(mt)))) {
            xa_air_v_op_arg2(f1)
        } else {
            None
        }
    } else {
        None
    }
}

/// Common dominating `ref:` root for parameter index `j` across all predecessors `ps` (using `exit-m`), or nil.
pub fn xa_air_opt_dp_join_param_root(ps: Val, j: Val, tname: Val, blocks: Val, exit_m: Val, root: Val) -> Val {
    if ps.is_none() {
        root
    } else {
        let pid = head(ps);
        let est = exit_m.get(pid);
        let ea = (if est.is_none() { None } else { xa_air_opt_dp_pred_eargs(pid, tname, blocks) });
        let arg = (if (pairp(ea) && (j < xa_list_len(ea))) { nth(j, ea) } else { None });
        if (!(pairp(arg) && al_eq(xa_air_v_op_tag(arg), sym("var")))) {
            None
        } else {
            let r = xa_air_opt_dp_ref_get(xa_air_v_op_arg1(arg), al_at(est, 4));
            if (root.is_none() || (root == r)) {
                xa_air_opt_dp_join_param_root(tail(ps), j, tname, blocks, exit_m, r)
            } else {
                None
            }
        }
    }
}

/// Bind `ref:<param> -> root` in `pm` for `val` parameters of DAG join `blk` whose preds agree on a known `st0` root.
pub fn xa_air_opt_dp_join_refs(params: Val, j: Val, ps: Val, tname: Val, blocks: Val, exit_m: Val, pm: Val, am: Val) -> Val {
    if params.is_none() {
        pm
    } else {
        let p = head(params);
        let ty = xa_air_v_param_type(p).to_string();
        let r = if (ty == "val") {
            xa_air_opt_dp_join_param_root(ps, j, tname, blocks, exit_m, None)
        } else {
            None
        };
        let ok = ((!r.is_none()) && (pm.contains_key(concat("s104:", r)) || am.contains_key(concat("vl:", r))));
        xa_air_opt_dp_join_refs(tail(params), al_wrap((j + 1)), ps, tname, blocks, exit_m, (if al_truthy(&(ok)) { map_put(pm, concat("ref:", xa_air_v_param_name(p)), r) } else { pm }), am)
    }
}

/// Bind `ref:<param> -> root(arg)` in `pm` for single-predecessor `val` block parameters.
pub fn xa_air_opt_dp_bind_param_refs(params: Val, ea: Val, pm: Val) -> Val {
    if (params.is_none() || ea.is_none()) {
        pm
    } else {
        let p = head(params);
        let a = head(ea);
        xa_air_opt_dp_bind_param_refs(tail(params), tail(ea), if ((xa_air_v_param_type(p).to_string() == "val") && al_eq(xa_air_v_op_tag(a), sym("var"))) {
            map_put(pm, concat("ref:", xa_air_v_param_name(p)), xa_air_opt_dp_ref_get(xa_air_v_op_arg1(a), pm))
        } else {
            pm
        })
    }
}

/// True when `ins` is a pure, non-trapping, non-pinned, GC-free instruction safe to clone inside a PWF store chain.
// local
fn xa_air_pwf_chain_inst_p(ins: Val) -> Val {
    let op = xa_air_pwf_op(ins);
    let ds = xa_air_inst_dsts(ins);
    if al_truthy(&(xa_air_pwf_safe_op_p(op))) {
        (
            (!al_truthy(&(xa_air_r1_pinned_inst_p(ins)))) &&
            (
                (!((op == "l.sdiv") || (op == "l.srem") || (op == "l.udiv") || (op == "l.urem"))) &&
                (ds.is_none() || tail(ds).is_none())
            )
        )
    } else {
        None
    }
}

/// True when every instruction in `insts[i..n)` satisfies `xa-air-pwf-chain-inst-p`.
// local
fn xa_air_pwf_chain_insts_ok_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_pwf_chain_inst_p(xa_air_v_inst_at(insts, i)))) {
        xa_air_pwf_chain_insts_ok_p(insts, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Target `(tid . args)` of unconditional `(jump (blk-ref name args))` with exact arity `nargs`, else nil.
// local
fn xa_air_pwf_jump_tgt(blk: Val, blkidx: Val, nargs: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if ((!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "jump") &&
        (xa_list_len(ta) == 1) &&
        al_eq(xa_air_v_op_tag(head(ta)), sym("blk-ref")) &&
        (xa_list_len(xa_air_v_op_arg2(head(ta))) == nargs)) {
        cons(blkidx.get(xa_air_v_op_arg1(head(ta))), xa_air_v_op_arg2(head(ta)))
    } else {
        None
    }
}

/// Fast-store tail `(j-id . p-extra-or-nil)` of site `s`: accepts 1-block `P -> J(v)` or 2-block `P -> P2 -> J(v)`.
// local
fn xa_air_pwf_p_tail(p: Val, v: Val, blocks: Val, blkidx: Val, preds: Val, irr: Val) -> Val {
    let jp1 = xa_air_pwf_jump_tgt(al_vec_ref(blocks, p), blkidx, 1);
    if (pairp(jp1) && numberp(head(jp1)) && (xa_air_pwf_var(head(tail(jp1))) == v)) {
        cons(head(jp1), None)
    } else {
        let jp0 = xa_air_pwf_jump_tgt(al_vec_ref(blocks, p), blkidx, 0);
        let p2 = (if (pairp(jp0) && numberp(head(jp0))) { head(jp0) } else { None });
        let ep = (if (p2.is_none() || irr.contains_key(p2)) { None } else { xa_air_pwf_sole_pred(preds, p2) });
        let b2 = (if (pairp(ep) && (nth(0, ep) == p)) { al_vec_ref(blocks, p2) } else { None });
        let jp2 = (if b2.is_none() { None } else { xa_air_pwf_jump_tgt(b2, blkidx, 1) });
        if (pairp(jp2) &&
            numberp(head(jp2)) &&
            (xa_air_pwf_var(head(tail(jp2))) == v) &&
            xa_air_blk_params(b2).is_none() &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "handler"))))) &&
            al_truthy(&(xa_air_pwf_chain_insts_ok_p(xa_air_blk_insts(b2), 0, xa_air_v_ninsts(xa_air_blk_insts(b2)))))) {
            cons(head(jp2), p2)
        } else {
            None
        }
    }
}

/// Join info `(j-id j-param p-extra-or-nil)` of site `s` when `P` (1 or 2 blocks) and `F` join into 2-pred val-param `J`.
// local
fn xa_air_pwf_site_join(s: Val, blocks: Val, blkidx: Val, preds: Val, irr: Val) -> Val {
    let p = nth(2, s);
    let f = nth(3, s);
    let v = nth(4, s);
    let pt = xa_air_pwf_p_tail(p, v, blocks, blkidx, preds, irr);
    let jf = xa_air_pwf_jump_tgt(al_vec_ref(blocks, f), blkidx, 1);
    if (pairp(pt) && pairp(jf) && numberp(head(jf)) && (head(pt) == head(jf))) {
        let j = head(pt);
        let jb = al_vec_ref(blocks, j);
        let ps = xa_air_blk_params(jb);
        let es = preds.get(j);
        if ((xa_list_len(ps) == 1) &&
            (xa_air_v_param_type(head(ps)).to_string() == "val") &&
            (xa_list_len(es) == 2) &&
            (!irr.contains_key(j)) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(jb), "handler")))))) {
            vec![j, xa_air_v_param_name(head(ps)), tail(pt)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Next site `(s2 j-in j-out p2-extra-or-nil)` linked after `s` through `J` (and optional `J -> H2`), else nil.
// local
fn xa_air_pwf_chain_next(s: Val, blocks: Val, blkidx: Val, preds: Val, irr: Val, uses: Val, hsite: Val) -> Val {
    let jn = xa_air_pwf_site_join(s, blocks, blkidx, preds, irr);
    if jn.is_none() {
        None
    } else {
        let j = nth(0, jn);
        let vj = nth(1, jn);
        let jb = al_vec_ref(blocks, j);
        let ji = xa_air_blk_insts(jb);
        let jni = xa_air_v_ninsts(ji);
        let s2a = hsite.get(j);
        let h2 = (if (!s2a.is_none()) { j } else { (if al_truthy(&(xa_air_pwf_chain_insts_ok_p(ji, 0, jni))) { {
            let jt = xa_air_pwf_jump_tgt(jb, blkidx, 0);
            let t0 = (if pairp(jt) { head(jt) } else { None });
            let ep = (if (numberp(t0) && (!irr.contains_key(t0))) { xa_air_pwf_sole_pred(preds, t0) } else { None });
            if (numberp(t0) &&
                (!hsite.get(t0).is_none()) &&
                pairp(ep) &&
                (nth(0, ep) == j) &&
                (xa_air_blk_params(al_vec_ref(blocks, t0))).is_none() &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, t0)), "handler")))))) {
                t0
            } else {
                None
            }
        } } else { None }) });
        let s2 = (if h2.is_none() { None } else { hsite.get(h2) });
        if (s2.is_none() ||
            (h2 == nth(0, s)) ||
            (!(nth(4, s2) == vj)) ||
            (!(al_eq(nth(5, s2), nth(5, s)))) ||
            irr.contains_key(nth(2, s2)) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, nth(2, s2))), "handler")))) {
            None
        } else {
            let jn2 = xa_air_pwf_site_join(s2, blocks, blkidx, preds, irr);
            let hb2 = al_vec_ref(blocks, h2);
            let hi2 = xa_air_blk_insts(hb2);
            let hn2 = xa_air_v_ninsts(hi2);
            let k2 = xa_air_pwf_sb_tail(hi2, xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb2)))), uses);
            let pi2 = xa_air_blk_insts(al_vec_ref(blocks, nth(2, s2)));
            if ((!jn2.is_none()) &&
                (!(nth(0, jn2) == j)) &&
                al_truthy(&(xa_air_pwf_chain_insts_ok_p(hi2, 0, al_wrap((hn2 - k2))))) &&
                al_truthy(&(xa_air_pwf_chain_insts_ok_p(pi2, 0, xa_air_v_ninsts(pi2))))) {
                vec![s2, j, nth(0, jn2), nth(2, jn2)]
            } else {
                None
            }
        }
    }
}

/// Map `h -> site` for all sites.
// local
fn xa_air_pwf_hsite_map(sites: Val, m: Val) -> Val {
    if sites.is_none() {
        m
    } else {
        xa_air_pwf_hsite_map(tail(sites), map_put(m, nth(0, head(sites)), head(sites)))
    }
}

/// Build edge maps `(next-m . prev-m)` over `sites` keyed by site `h`.
// local
fn xa_air_pwf_chain_edges(sites: Val, blocks: Val, blkidx: Val, preds: Val, irr: Val, uses: Val, hsite: Val, nm: Val, pm: Val) -> Val {
    if sites.is_none() {
        cons(nm, pm)
    } else {
        let s = head(sites);
        let nx = xa_air_pwf_chain_next(s, blocks, blkidx, preds, irr, uses, hsite);
        if nx.is_none() {
            xa_air_pwf_chain_edges(tail(sites), blocks, blkidx, preds, irr, uses, hsite, nm, pm)
        } else {
            xa_air_pwf_chain_edges(tail(sites), blocks, blkidx, preds, irr, uses, hsite, map_put(nm, nth(0, s), nx), map_put(pm, nth(0, head(nx)), true))
        }
    }
}

/// Follow chain links from `s` into `((s j-in j-out p2-extra) ...)`, returning list in order.
// local
fn xa_air_pwf_chain_walk(s: Val, nm: Val, seen: Val, acc: Val) -> Val {
    let nx = nm.get(nth(0, s));
    if (nx.is_none() || seen.contains_key(nth(0, head(nx)))) {
        reverse(acc)
    } else {
        xa_air_pwf_chain_walk(head(nx), nm, map_put(seen, nth(0, head(nx)), true), cons(nx, acc))
    }
}

/// Block IDs belonging to tail steps `steps` (`((s_i j_prev j_out p_extra) ...)`), deduplicated for local-use counting.
// local
fn xa_air_pwf_chain_blks(steps: Val, acc: Val) -> Val {
    if steps.is_none() {
        acc
    } else {
        let st = head(steps);
        let s = nth(0, st);
        let jp = nth(1, st);
        let px = nth(3, st);
        let h = nth(0, s);
        let acc0 = (if px.is_none() { acc } else { cons(px, acc) });
        let acc1 = cons(h, cons(nth(1, s), cons(nth(2, s), cons(nth(3, s), acc0))));
        let acc2 = (if (jp == h) { acc1 } else { cons(jp, acc1) });
        xa_air_pwf_chain_blks(tail(steps), xa_rev_prepend(nth(6, s), acc2))
    }
}

/// True when every dst defined in `insts[i..n)` has all function uses inside `lu`.
// local
fn xa_air_pwf_chain_noesc_insts(insts: Val, i: Val, n: Val, uses: Val, lu: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let d = xa_air_pwf_dst(xa_air_v_inst_at(insts, i));
        if ((!d.is_none()) && (!(uses.get(d) == lu.get(d)))) {
            None
        } else {
            xa_air_pwf_chain_noesc_insts(insts, al_wrap((i + 1)), n, uses, lu)
        }
    }
}

/// True when no SSA value defined in cloned `J_prev`/`H_i`/`P_i`/`P_extra` of `steps` escapes outside `lu`.
// local
fn xa_air_pwf_chain_noesc_p(steps: Val, blocks: Val, uses: Val, lu: Val) -> Val {
    if steps.is_none() {
        true
    } else {
        let st = head(steps);
        let s = nth(0, st);
        let jp = nth(1, st);
        let px = nth(3, st);
        let h = nth(0, s);
        let ji = (if (jp == h) { None } else { xa_air_blk_insts(al_vec_ref(blocks, jp)) });
        let hb = al_vec_ref(blocks, h);
        let hi = xa_air_blk_insts(hb);
        let hn = xa_air_v_ninsts(hi);
        let k = xa_air_pwf_sb_tail(hi, xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb)))), uses);
        let pi = xa_air_blk_insts(al_vec_ref(blocks, nth(2, s)));
        let pxi = (if px.is_none() { None } else { xa_air_blk_insts(al_vec_ref(blocks, px)) });
        if ((uses.get(nth(4, s)) == lu.get(nth(4, s))) &&
            (ji.is_none() ||
                al_truthy(&(xa_air_pwf_chain_noesc_insts(ji, 0, xa_air_v_ninsts(ji), uses, lu)))) &&
            al_truthy(&(xa_air_pwf_chain_noesc_insts(hi, 0, al_wrap((hn - k)), uses, lu))) &&
            al_truthy(&(xa_air_pwf_chain_noesc_insts(pi, 0, xa_air_v_ninsts(pi), uses, lu))) &&
            (pxi.is_none() ||
                al_truthy(&(xa_air_pwf_chain_noesc_insts(pxi, 0, xa_air_v_ninsts(pxi), uses, lu))))) {
            xa_air_pwf_chain_noesc_p(tail(steps), blocks, uses, lu)
        } else {
            None
        }
    }
}

/// Clone `insts[i..n)` with fresh `pfc_*` destinations, operand map `sub`, and rewritten `len-of` facts, returning `(rev-acc sub fl)`.
// local
fn xa_air_pwf_clone_insts(insts: Val, i: Val, n: Val, sub: Val, fl: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![acc, sub, fl]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), sub, None);
        let fs = xa_air_inst_facts(ins);
        let nfs = if (pairp(fs) && al_truthy(&(xa_air_opt_subst_facts_need_p(fs, sub)))) {
            xa_air_opt_subst_facts(fs, sub, None)
        } else {
            fs
        };
        if ds.is_none() {
            xa_air_pwf_clone_insts(insts, al_wrap((i + 1)), n, sub, fl, cons(
                xa_air_mk_inst(None, xa_air_inst_op(ins), nargs, nfs, xa_air_inst_src(ins), xa_air_inst_attrs(ins)),
                acc
            ))
        } else {
            let d0 = head(ds);
            let old = xa_air_v_dst_name(d0);
            let fr = xa_air_pwf_fresh("pfc_", fl);
            let nw = head(fr);
            let ni = xa_air_mk_inst(
                vec![vec![nw, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                nargs,
                nfs,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_pwf_clone_insts(insts, al_wrap((i + 1)), n, map_put(sub, old, vec![sym("var"), nw]), tail(fr), cons(ni, acc))
        }
    }
}

/// Append cloned `J_prev`/`H_i`/`P_i`/`P_extra` instructions of `steps` onto `acc` (reversed), mapping `v_i -> v0`.
// local
fn xa_air_pwf_fuse_steps(steps: Val, blocks: Val, uses: Val, v0: Val, sub: Val, fl: Val, acc: Val, last_j: Val) -> Val {
    if steps.is_none() {
        vec![acc, fl, last_j]
    } else {
        let st = head(steps);
        let s = nth(0, st);
        let jp = nth(1, st);
        let px = nth(3, st);
        let h = nth(0, s);
        let sub0 = map_put(sub, nth(4, s), vec![sym("var"), v0]);
        let r0 = if (jp == h) {
            vec![acc, sub0, fl]
        } else {
            {
                let ji = xa_air_blk_insts(al_vec_ref(blocks, jp));
                xa_air_pwf_clone_insts(ji, 0, xa_air_v_ninsts(ji), sub0, fl, acc)
            }
        };
        let hb = al_vec_ref(blocks, h);
        let hi = xa_air_blk_insts(hb);
        let hn = xa_air_v_ninsts(hi);
        let k = xa_air_pwf_sb_tail(hi, xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb)))), uses);
        let r1 = xa_air_pwf_clone_insts(hi, 0, al_wrap((hn - k)), nth(1, r0), nth(2, r0), nth(0, r0));
        let pi = xa_air_blk_insts(al_vec_ref(blocks, nth(2, s)));
        let r2 = xa_air_pwf_clone_insts(pi, 0, xa_air_v_ninsts(pi), nth(1, r1), nth(2, r1), nth(0, r1));
        let r3 = if px.is_none() {
            r2
        } else {
            {
                let pxi = xa_air_blk_insts(al_vec_ref(blocks, px));
                xa_air_pwf_clone_insts(pxi, 0, xa_air_v_ninsts(pxi), nth(1, r2), nth(2, r2), nth(0, r2))
            }
        };
        xa_air_pwf_fuse_steps(tail(steps), blocks, uses, v0, nth(1, r3), nth(2, r3), nth(0, r3), nth(2, st))
    }
}

/// Fuse straight-line chains (`>= 3` sites) in `sites` into single check-free fast-path blocks (`(hmap . fl)`).
// local
fn xa_air_pwf_fuse_loop(sites: Val, blocks: Val, blkidx: Val, preds: Val, irr: Val, uses: Val, nm: Val, pm: Val, hmap: Val, fl: Val) -> Val {
    if sites.is_none() {
        cons(hmap, fl)
    } else {
        let s = head(sites);
        let h = nth(0, s);
        if (pm.contains_key(h) || (!nm.contains_key(h))) {
            xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
        } else {
            let steps = xa_air_pwf_chain_walk(s, nm, map_put(HashMap::new(), h, true), None);
            if (xa_list_len(steps) < 2) {
                xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
            } else {
                let cbs = xa_air_pwf_chain_blks(steps, None);
                let lu = xa_air_pwf_local_uses(blocks, cbs, HashMap::new());
                let jn1 = xa_air_pwf_site_join(s, blocks, blkidx, preds, irr);
                if (jn1.is_none() || (!(al_truthy(&(xa_air_pwf_chain_noesc_p(steps, blocks, uses, lu)))))) {
                    xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
                } else {
                    let p1 = (if (nth(2, jn1)).is_none() { nth(2, s) } else { nth(2, jn1) });
                    let pb1 = al_vec_ref(blocks, p1);
                    let pi1 = xa_air_blk_insts(pb1);
                    let v0 = nth(4, s);
                    let init_acc = xa_air_opt_licm_vec_to_list(pi1, al_wrap((xa_air_v_ninsts(pi1) - 1)), None);
                    let fr = xa_air_pwf_fuse_steps(steps, blocks, uses, v0, HashMap::new(), fl, reverse(init_acc), -1);
                    let jk = nth(2, fr);
                    let nterm = xa_air_mk_term(
                        "jump",
                        vec![vec![sym("blk-ref"), xa_air_blk_name(al_vec_ref(blocks, jk)), vec![vec![sym("var"), v0]]]],
                        xa_air_term_src(xa_air_blk_term(pb1)),
                        None
                    );
                    let np1 = xa_air_mk_blk(
                        p1,
                        xa_air_blk_name(pb1),
                        xa_air_blk_params(pb1),
                        xa_air_list_to_vec(reverse(nth(0, fr))),
                        nterm,
                        xa_air_blk_attrs(pb1)
                    );
                    let hm1 = map_put(xa_air_pwf_cold_ids(cbs, blocks, hmap), p1, np1);
                    xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hm1, nth(1, fr))
                }
            }
        }
    }
}

/// Fuse straight-line chains of `>= 3` inline FBIP updates on one container into a single check-free fast block
/// (slow path falls through the untouched original chain, marked `"pwf-cold"`). Returns `fn` unchanged if none match.
pub fn xa_air_pwf_fuse_chains(fn_: Val, blocks: Val, nb: Val, blkidx: Val, preds: Val, irr: Val, uses: Val, sites: Val) -> Val {
    let hsite = xa_air_pwf_hsite_map(sites, HashMap::new());
    let ep = xa_air_pwf_chain_edges(sites, blocks, blkidx, preds, irr, uses, hsite, HashMap::new(), HashMap::new());
    if (head(ep).len() == 0) {
        fn_
    } else {
        let fr = xa_air_pwf_fuse_loop(sites, blocks, blkidx, preds, irr, uses, head(ep), tail(ep), HashMap::new(), vec![0, None, xa_air_fn_valtbl(fn_), blkidx, HashMap::new()]);
        if (head(fr).len() == 0) {
            fn_
        } else {
            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_pwf_assemble(blocks, 0, nb, head(fr), None, None)))
        }
    }
}

/// Loop BCE fixtures: a tagged-IV vector loop (versioned), a loop-varying vector (kept), a long exit continuation
/// reading header values (exit repair), and a shared exit path (cloned with the header's dominator subtree).
pub fn xa_air_opt_loop_st_bce_src() -> Val {
    concat("  (func lp_bce ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) (jump (hdr i acc)))\n", "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header) (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.lt x lim)) (br c body done)) (block body ()\n", "      (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t)) (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ix ln)) (br ok rd oob)) (block rd ()\n", "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11))) (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba)) (= (s i64) (l.add ab ws)) (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na))) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret ba)))\n", "  (func lp_var ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0) v)))\n", "    (block hdr ((i i64) (acc i64) (cv val ((kind i64-vec)))) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) cv (i 3))) (= (ok b1) (l.ult i ln))\n", "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) cv i (i 8) (i 11)))\n", "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2 w))) (block oob () (attrs cold)\n", "      (trap (sym bounds))) (block done () (ret acc)))\n", "  (func lp_exit ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln)) (br ok rd oob)) (block rd ()\n", "      (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (= (r i64) (l.add acc i)) (jump (lc0 r)))\n", xa_air_opt_loop_st_chain(0, 44, ""), "    (block fin ((r2 i64)) (ret r2))) (func lp_pass ((v val ((kind i64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln))\n", "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (z b1) (l.eq e (i 0)))\n", "      (br z pass cont)) (block pass () (jump done)) (block cont () (= (a2 i64) (l.add acc e))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done ()\n", "      (ret acc)))\n")
}

/// A chain of `n` pass-through blocks `lc<k>` forwarding one `i64` to `fin`, so the exit continuation of `lp_exit` is
/// too large to clone and the exit-parameter repair runs instead.
pub fn xa_air_opt_loop_st_chain(k: i64, n: i64, acc: Val) -> Val {
    if (k >= n) {
        acc
    } else {
        let nxt = (if (al_wrap((k + 1)) == n) { "fin" } else { concat("lc", number_to_string(al_wrap((k + 1)))) });
        xa_air_opt_loop_st_chain(al_wrap((k + 1)), n, concat(acc, concat("    (block lc", concat(number_to_string(k), concat(" ((x", concat(number_to_string(k), concat(" i64))\n      (jump (", concat(nxt, concat(" x", concat(number_to_string(k), ")))\n"))))))))))
    }
}

/// Strength-reduction and unrolling fixtures: `i * 24` beside a store (reduced, not unrolled), the variant `i * i`
/// beside a store (kept), a tiny pure loop (unrolled 4x), and a zero-step loop (untouched).
pub fn xa_air_opt_loop_st_sr_src() -> Val {
    concat("  (func lp_lsr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n", "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (tm i64) (l.mul i (i 24))) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n", "  (func lp_sqr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n", "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (tm i64) (l.mul i i)) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n", "  (func lp_unroll ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n", "  (func lp_step0 ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n", "      (= (i2 i64) (l.add i (i 0))) (jump (hdr i2 a2))) (block done ()\n", "      (ret acc)))\n")
}

/// Writable-versioning fixtures (inverted `l.ge` guards): an f64 fill through an inline setter site on a
/// loop-carried vector (versioned, its sandbox, ownership and bounds checks forced in the fast clone), the same fill
/// with an allocation in the body (bounds versioned, ownership checks kept), the fill over constant bounds 0..100 with
/// a loop-invariant `l.fadd` (the short-trip test folds, so LICM hoists the invariant into the dispatch's second block,
/// which ACR revocation must keep), and an i64 IV read loop with `j + 2` and `m - i` indices (both checks versioned).
pub fn xa_air_opt_loop_st_wf_src() -> Val {
    concat(xa_air_opt_loop_st_fill("lp_wf", "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))", "(jump (hdr v i))", "(= (lim i64) (l.val.bits n))", "lim", "(= (fv f64) (l.cvt.f64.i64 ix))", ""), xa_air_opt_loop_st_fill("lp_wfa", "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))", "(jump (hdr v i))", "(= (lim i64) (l.val.bits n))", "lim", "(= (fv f64) (l.cvt.f64.i64 ix))", "(= (junk ptr) (l.alloc (i 16) (i 4312))) (l.store (type f64) junk (i 8) fv) (= (jv val) (l.tag junk (i 5)))"), xa_air_opt_loop_st_fill("lp_const", "(v val ((kind f64-vec))) (scale f64)", "(= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr v z))", "", "(i 100)", "(= (fv0 f64) (l.cvt.f64.i64 ix)) (= (fv1 f64) (l.fadd scale (f 1.25))) (= (fv f64) (l.fmul fv0 fv1))", ""), xa_air_opt_loop_st_scaled_src(), xa_air_opt_loop_st_r4_src(), "  (func lp_off ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (m i64) (n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n))\n", "      (br c done body)) (block body () (= (j i64) (l.add i (i 2))) (= (ln i64) (l.load (type i64) v (i 3)))\n", "      (= (ok b1) (l.ult j ln)) (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v j (i 8) (i 11)))\n", "      (= (k i64) (l.sub m i)) (= (ok2 b1) (l.ult k ln)) (br ok2 rd2 oob)) (block rd2 ()\n", "      (= (e2 i64) (l.loadx (type i64) v k (i 8) (i 11))) (= (a2 i64) (l.add acc e)) (= (a3 i64) (l.add a2 e2))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a3))) (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc))) (func lp_big ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read write trap div noreturn) loop-opt) (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (tm i64) (l.mul i (i -8116567392432202711)))\n", "      (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2) (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2))) (block done ()\n", "      (ret acc)))\n")
}

/// f64 fill fixture `name` (xa-air-opt-loop-st-wf-src) through an inline setter site: parameters `ps`, entry text
/// `ent`, header limit operand `lim` defined by `ld`, value text `fv` defining `fv`, and extra in-place block text `st`.
pub fn xa_air_opt_loop_st_fill(name: Val, ps: Val, ent: Val, ld: Val, lim: Val, fv: Val, st: Val) -> Val {
    concat("  (func ", name, " (", ps, ") -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry (", ps, ")\n      ", ent, ")\n", "    (block hdr ((out val ((kind f64-vec))) (bi val (fix))) (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi)) ", ld, "\n", "      (= (c b1) (l.ge x ", lim, "))\n", "      (br c done body))\n", "    (block body ()\n", "      (= (ix i64) (l.sar x (i 3))) ", fv, "\n", "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n", "      (= (sok b1) (l.ne sb (i 2)))\n", "      (br sok probe slow))\n", "    (block probe ()\n", "      (= (vw i64) (l.val.bits out))\n", "      (= (ob i64) (l.sub vw (i 5)))\n", "      (= (own i64) (call.rt (sym rt_w1d_vec_writable) ob))\n", "      (= (wok b1) (l.ne own (i 0)))\n", "      (br wok bnd slow))\n", "    (block bnd ()\n", "      (= (ln i64) (l.load (type i64) out (i 3)))\n", "      (= (inb b1) (l.ult ix ln))\n", "      (br inb st slow))\n", "    (block st ()\n      ", st, "\n", "      (l.storex (type f64) out ix (i 8) (i 11) fv)\n", "      (jump (join out)))\n", "    (block slow () (attrs cold)\n", "      (= (bx ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) bx (i 8) fv)\n", "      (= (bv val) (l.tag bx (i 5)))\n", "      (= (r val) (call.rt (sym rt_fbip_f64_vec_set) out bi bv))\n", "      (jump (join r)))\n", "    (block join ((o2 val))\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (jump (hdr o2 nx)))\n", "    (block done ()\n", "      (ret out)))\n")
}

/// A read checked on its raw tagged index against the length shifted left by 3, as packed reads lower: still versioned.
pub fn xa_air_opt_loop_st_scaled_src() -> Val {
    concat("  (func lp_scaled ((v val ((kind f64-vec))) (n val (fix))) -> (f64)\n", "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind f64-vec))) (n val (fix)))\n", "      (= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr z (f 0.0))))\n", "    (block hdr ((bi val (fix)) (acc f64)) (attrs loop-header) (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.ge x lim)) (br c done body)) (block body ()\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ln8 i64) (l.shl ln (i 3))) (= (ok b1) (l.ult x ln8))\n", "      (br ok rd oob)) (block rd () (= (e f64) (l.loadx (type f64) v x (i 1) (i 11)))\n", "      (= (a2 f64) (l.fadd acc e)) (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (jump (hdr nx a2))) (block oob () (attrs cold) (trap (sym bounds))) (block done ()\n", "      (ret acc)))\n")
}

/// Guard-form fixtures: a two-latch radix-4-style loop (separated inner loop, IV guard below an invariant spine exit,
/// nested invariant offsets `b + j + q`, invariant stride `3 * j * s`), an `l.eq` guard with an invariant index, and an
/// inclusive offset guard `i + 2 <= n` over two coalesced reads: all versioned.
pub fn xa_air_opt_loop_st_r4_src() -> Val {
    concat("  (func lp_r4 ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64))\n", "      (jump (hdr (i 0) (i 0) (i 0))))\n", "    (block hdr ((b i64) (j i64) (acc i64)) (attrs loop-header) (= (c0 b1) (l.ge b n)) (br c0 done sp))\n", "    (block sp () (= (c1 b1) (l.lt j q)) (br c1 body nxt))\n", "    (block body () (= (i0 i64) (l.add b j)) (= (i1 i64) (l.add i0 q)) (= (i2 i64) (l.add i1 q))\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok0 b1) (l.ult i0 ln)) (br ok0 r0 oob))\n", "    (block r0 () (= (e0 i64) (l.loadx (type i64) v i0 (i 8) (i 11))) (= (ok1 b1) (l.ult i1 ln)) (br ok1 r1 oob))\n", "    (block r1 () (= (e1 i64) (l.loadx (type i64) v i1 (i 8) (i 11))) (= (ok2 b1) (l.ult i2 ln)) (br ok2 r2 oob))\n", "    (block r2 () (= (e2 i64) (l.loadx (type i64) v i2 (i 8) (i 11))) (= (k i64) (l.mul j s))\n", "      (= (k3 i64) (l.mul k (i 3))) (= (lw i64) (l.load (type i64) w (i 3))) (= (ok3 b1) (l.ult k3 lw)) (br ok3 r3 oob))\n", "    (block r3 () (= (e3 i64) (l.loadx (type i64) w k3 (i 8) (i 11))) (= (a1 i64) (l.add acc e0))\n", "      (= (a2 i64) (l.add a1 e1)) (= (a3 i64) (l.add a2 e2)) (= (a4 i64) (l.add a3 e3)) (= (j2 i64) (l.add j (i 1)))\n", "      (jump (hdr b j2 a4)))\n", "    (block nxt () (= (b2 i64) (l.add b q)) (jump (hdr b2 (i 0) acc)))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc)))\n", xa_air_opt_loop_st_g2("lp_eq", "(= (c b1) (l.eq i n)) (br c done body)", "m", "(= (i2 i64) (l.add i (i 1)))", "(i 0)"), xa_air_opt_loop_st_g2("lp_inc", "(= (i2 i64) (l.add i (i 2))) (= (c b1) (l.le i2 n)) (br c body done)", "i", "", "(i 0)"), xa_air_opt_loop_st_g2("lp_lmax", "(= (c b1) (l.le i (i 1152921504606846975))) (br c body done)", "i", "(= (i2 i64) (l.add i (i 1)))", "m"), xa_air_opt_loop_st_g2("lp_lmin", "(= (i2 i64) (l.add i (i 1))) (= (c b1) (l.le i2 (i -1152921504606846976))) (br c body done)", "i", "", "m"), "  (func lp_tagent ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) -> (i64)\n", "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n", "    (block entry ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) (attrs loop-header)\n", "      (= (ab i64) (l.val.bits a)) (= (at i64) (l.and ab (i 7))) (= (isfix b1) (l.eq at (i 0)))\n", "      (br isfix (entry a v base n) (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n", "    (block body () (= (bits i64) (l.val.bits a)) (= (off i64) (l.sub bits base)) (= (idx i64) (l.add i off))\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult idx ln)) (br ok rd oob))\n", "    (block rd () (= (e i64) (l.loadx (type i64) v idx (i 8) (i 11))) (= (junk ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type i64) junk (i 8) e) (= (jv val) (l.tag junk (i 5)))\n", "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2)))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc)))\n")
}

/// i64 read loop `name` of xa-air-opt-loop-st-r4-src from IV value `i0`: header text `hd`, reads at `ia` and `ia + 1`,
/// and the latch passing `i2` (defined by `nx` unless the header defines it).
pub fn xa_air_opt_loop_st_g2(name: Val, hd: Val, ia: Val, nx: Val, i0: Val) -> Val {
    concat("  (func ", name, " ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (m i64) (n i64)) (jump (hdr ", i0, " (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) ", hd, ")\n", "    (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ", ia, " ln)) (br ok rd oob))\n", "    (block rd () (= (e i64) (l.loadx (type i64) v ", ia, " (i 8) (i 11))) (= (j i64) (l.add ", ia, " (i 1)))\n", "      (= (ok2 b1) (l.ult j ln)) (br ok2 rd2 oob))\n", "    (block rd2 () (= (e2 i64) (l.loadx (type i64) v j (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n", "      (= (a3 i64) (l.add a2 e2)) ", nx, " (jump (hdr i2 a3)))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc)))\n")
}

/// Number of instructions with opcode `op` in insts[i..n).
pub fn xa_air_opt_loop_st_nop_insts(insts: Val, i: i64, n: i64, op: Val, acc: i64) -> Val {
    if (i >= n) {
        acc
    } else if (xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))) == op) {
        xa_air_opt_loop_st_nop_insts(insts, al_wrap((i + 1)), n, op, al_wrap((acc + 1)))
    } else {
        xa_air_opt_loop_st_nop_insts(insts, al_wrap((i + 1)), n, op, acc)
    }
}

/// Number of instructions with opcode `op` (a string) or blocks with attribute `op` (a symbol) in blocks b..nb-1.
pub fn xa_air_opt_loop_st_count(blocks: Val, b: i64, nb: i64, op: Val, acc: i64) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_opt_loop_st_count(blocks, al_wrap((b + 1)), nb, op, xa_air_opt_loop_st_blk_count(al_vec_ref(blocks, b), op, acc))
    }
}

/// Adds one block's share of xa-air-opt-loop-st-count to a count.
pub fn xa_air_opt_loop_st_blk_count(blk: Val, op: Val, acc: i64) -> Val {
    if stringp(op) {
        xa_air_opt_loop_st_nop_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), op, acc)
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), op.to_string()))) {
        al_wrap((acc + 1))
    } else {
        acc
    }
}

/// Count of `op` (see xa-air-opt-loop-st-count) in function `fname` of module `m`, or -1 when it is missing.
pub fn xa_air_opt_loop_st_n(m: Val, fname: Val, op: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if fn_.is_none() {
        -1
    } else {
        xa_air_opt_loop_st_count(xa_air_fn_blocks(fn_), 0, xa_air_fn_blocks(fn_).len(), op, 0)
    }
}

/// P9 loop-v2 fixtures: nested loop `kind`+`len-of` propagation, affine reverse scan `n-1-i`, and direct `f64-vec` sub map.
pub fn xa_air_opt_loop_st_v2_src() -> Val {
    concat("  (func lp_nested ((v val ((kind i64-vec))) (rows i64) (cols i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (rows i64) (cols i64))\n", "      (= (ln0 i64) (l.load (type i64) v (i 3)) (facts (len-of v))) (jump (ohdr (i 0) (i 0) v ln0)))\n", "    (block ohdr ((r i64) (acc i64) (ov val) (oln i64)) (attrs loop-header) (= (oc b1) (l.lt r rows))\n", "      (br oc op_in odone)) (block op_in () (= (base i64) (l.mul r cols)) (jump (ihdr (i 0) acc ov oln)))\n", "    (block ihdr ((c i64) (iacc i64) (iv val) (iln i64)) (attrs loop-header) (= (ic b1) (l.lt c cols))\n", "      (br ic ibody idon)) (block ibody () (= (idx i64) (l.add base c)) (= (ok b1) (l.ult idx iln))\n", "      (br ok ird ioob)) (block ird () (= (e i64) (l.loadx (type i64) iv idx (i 8) (i 11)))\n", "      (= (ia2 i64) (l.add iacc e)) (= (c2 i64) (l.add c (i 1))) (jump (ihdr c2 ia2 iv iln)))\n", "    (block ioob () (attrs cold) (trap (sym bounds))) (block idon () (= (r2 i64) (l.add r (i 1)))\n", "      (jump (ohdr r2 iacc ov oln))) (block odone () (ret acc)))\n", "  (func lp_rev ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (n i64)) (= (nm1 i64) (l.sub n (i 1))) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (ri i64) (l.sub nm1 i)) (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ri ln))\n", "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v ri (i 8) (i 11)))\n", "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold)\n", "      (trap (sym bounds))) (block done () (ret acc)))\n", "  (func lp_fsub ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write trap div noreturn) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0)))) (block hdr ((i i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n", "    (block body () (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (xb f64) (l.loadx (type f64) b i (i 8) (i 11))) (= (df f64) (l.fsub xa xb))\n", "      (l.storex (type f64) d i (i 8) (i 11) df) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2))) (block done ()\n", "      (ret d)))\n")
}

/// Parses the fixtures, runs the loop pass and verifies both modules: returns (m0 m verify-in verify-out), or the
/// parse error message.
pub fn xa_air_opt_loop_st_mod() -> Val {
    let src = concat("(air-module loop_st (attrs privileged)\n", concat(xa_air_opt_loop_st_bce_src(), concat(xa_air_opt_loop_st_sr_src(), concat(xa_air_opt_loop_st_v2_src(), concat(xa_air_opt_loop_st_wf_src(), concat(xa_air_opt_lv_st_src(), ")\n"))))));
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        tail(pr)
    } else {
        let m = xa_air_opt_loop_mod(tail(pr));
        let v0 = xa_air_verify_mod_opts(tail(pr), true);
        let v1 = xa_air_verify_mod_opts(m, true);
        vec![tail(pr), m, (!head(v0).is_none()), (!head(v1).is_none())]
    }
}

/// Debugging entry (`alien-compiler --call xa-air-opt-loop-dump --file-arg f.air`): the loop pass applied to an AIR
/// module text, printed back, or the parse error.
pub fn xa_air_opt_loop_dump(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        tail(pr)
    } else {
        xa_air_print_mod(xa_air_opt_loop_mod(tail(pr)))
    }
}

/// The `lp_bce` fixture without its `loop-opt` attribute is returned unchanged.
pub fn xa_air_opt_loop_st_noattr(m0: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m0, "lp_bce");
    let bare = if fn_.is_none() {
        None
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            None
        )
    };
    ((!bare.is_none()) && al_eq(xa_air_opt_loop_fn(bare), bare))
}

/// True when adding `extra-attr` to fixture `fname` prevents `xa-air-opt-loop-fn` from emitting `op`.
pub fn xa_air_opt_loop_st_attr_novec(m0: Val, fname: Val, extra_attr: Val, op: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m0, fname);
    let fn1 = if fn_.is_none() {
        None
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            cons(extra_attr, xa_air_fn_attrs(fn_))
        )
    };
    let out = (if fn1.is_none() { None } else { xa_air_opt_loop_fn(fn1) });
    (
        (!out.is_none()) &&
        (xa_air_opt_loop_st_count(xa_air_fn_blocks(out), 0, xa_air_fn_blocks(out).len(), op, 0) == 0)
    )
}

/// Runs the loop-pass self-test: versioned, reduced and unrolled fixtures change as expected, the negative ones stay,
/// and the transformed module passes the privileged AIR verifier. Returns nil on success or the failing check names.
pub fn xa_air_opt_loop_selftest() -> Val {
    let r = xa_air_opt_loop_st_mod();
    if (!pairp(r)) {
        vec![concat("loop-parse: ", r.to_string())]
    } else {
        let m0 = nth(0, r);
        let m = nth(1, r);
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_licm_st_check(nth(2, r), "loop-fixture-verify"),
                xa_air_opt_licm_st_check(nth(3, r), "loop-out-verify"),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_bce", "l.ult") == 1), "loop-bce-check-gone"),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_bce", sym("loop-header")) == 3),
                    "loop-bce-versioned-unrolled"
                ),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_bce", "v.add") == 1), "loop-bce-vec-add"),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_var", sym("loop-header")) == 1),
                    "loop-bce-variant-vec"
                ),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_exit", "l.ult") == 1), "loop-bce-exit-repair"),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_exit", sym("loop-header")) == 3),
                    "loop-bce-exit-versioned"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_exit", "v.add") == 1),
                    "loop-bce-exit-vec-add"
                ),
                xa_air_opt_licm_st_check(xa_air_opt_loop_st_noattr(m0), "loop-no-attr"),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_pass", sym("loop-header")) == 2),
                    "loop-bce-shared-exit-cloned"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_pass", "l.ult") == 1),
                    "loop-bce-shared-exit-check-gone"
                ),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_lsr", "l.mul") == 0), "loop-lsr-mul-reduced"),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_lsr", sym("loop-header")) == 1),
                    "loop-lsr-no-unroll"
                ),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_sqr", "l.mul") == 1), "loop-lsr-variant-kept"),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_unroll", sym("loop-header")) == 5),
                    "loop-unroll-4x"
                ),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_unroll", "l.mul") == 5), "loop-unroll-body"),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "lp_step0"), xa_air_opt_licm_st_find_fn(m0, "lp_step0")),
                    "loop-step0-untouched"
                ),
                xa_air_opt_licm_st_check(
                    (xa_air_opt_loop_st_n(m, "lp_nested", "l.ult") == 1),
                    "loop-nested-len-prop-bce"
                ),
                xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_rev", "l.ult") == 1), "loop-affine-rev-bce"),
                xa_air_opt_licm_st_check(
                    if (xa_air_opt_loop_st_n(m, "lp_fsub", "v.sub") == 2) {
                        xa_air_opt_lv_st_dual_ok(m, "lp_fsub", 2, 1)
                    } else {
                        None
                    },
                    "loop-vec-fsub"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_loop_st_attr_novec(m0, "lp_bce", "no-loop-vec", "v.add"),
                    "loop-novec-red"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_loop_st_attr_novec(m0, "lp_fsub", "no-loop-vec", "v.sub"),
                    "loop-novec-map"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_loop_st_attr_novec(m0, "lp_fsub", "acr-preempt", "v.sub"),
                    "loop-acr-nomap"
                ),
                xa_air_opt_loop_st_wf_checks(m),
                xa_air_opt_lv_st_checks(m)
            ],
            None
        )
    }
}

/// Writable-versioning, offset-index and BigInt-immediate checks over the transformed fixtures, plus the ACR
/// revocation of the versioned fill: nil when all pass, else the failure list.
pub fn xa_air_opt_loop_st_wf_checks(m: Val) -> Val {
    let wf = xa_air_opt_licm_st_find_fn(m, "lp_wf");
    let uf = (if wf.is_none() { None } else { xa_air_opt_loop_unforce_fn(wf) });
    let um = if uf.is_none() {
        None
    } else {
        xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), vec![uf], xa_air_mod_attrs(m))
    };
    let cf = xa_air_opt_licm_st_find_fn(m, "lp_const");
    let ucf = (if cf.is_none() { None } else { xa_air_opt_loop_unforce_fn(cf) });
    let ucm = if ucf.is_none() {
        None
    } else {
        xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), vec![ucf], xa_air_mod_attrs(m))
    };
    xa_air_opt_licm_st_fails(
        vec![
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_wf", sym("lv-wdisp")) == 1),
                "loop-wf-dispatch"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_wf", sym("lv-wfh")) == 1),
                "loop-wf-fast-header"
            ),
            xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_wf", "l.ult") == 1), "loop-wf-bounds-forced"),
            xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_wf", "call.rt") == 3), "loop-wf-probe-forced"),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_wfa", sym("lv-wdisp")) == 0),
                "loop-wf-alloc-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_wfa", "l.ult") == 1),
                "loop-wf-alloc-bounds-forced"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_wfa", "call.rt") == 4),
                "loop-wf-alloc-probes-kept"
            ),
            xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(m, "lp_off", "l.ult") == 2), "loop-bce-offset-forms"),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_off", sym("loop-header")) >= 2),
                "loop-bce-offset-versioned"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_big", "l.mul") == 1),
                "loop-lsr-bigint-imm-kept"
            ),
            xa_air_opt_licm_st_check(
                (
                    (xa_air_opt_loop_st_n(m, "lp_r4", "l.ult") == 4) &&
                    (xa_air_opt_loop_st_n(m, "lp_r4", sym("loop-header")) == 2)
                ),
                "loop-bce-r4-split-spine"
            ),
            xa_air_opt_licm_st_check(
                (
                    (xa_air_opt_loop_st_n(m, "lp_eq", "l.ult") == 2) &&
                    (xa_air_opt_loop_st_n(m, "lp_eq", sym("loop-header")) == 2)
                ),
                "loop-bce-eq-guard"
            ),
            xa_air_opt_licm_st_check(
                (
                    (xa_air_opt_loop_st_n(m, "lp_inc", "l.ult") == 2) &&
                    (xa_air_opt_loop_st_n(m, "lp_inc", sym("loop-header")) == 2)
                ),
                "loop-bce-incl-offset-guard"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_lmax", sym("loop-header")) == 1),
                "loop-bce-limit-max-no-wrap"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_lmin", sym("loop-header")) == 1),
                "loop-bce-limit-min-no-wrap"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_tagent", sym("loop-header")) == 2),
                "loop-entry-tag-test-not-proof"
            ),
            xa_air_opt_licm_st_check(
                (
                    (!um.is_none()) &&
                    (
                        (xa_air_opt_loop_st_n(um, "lp_wf", sym("lv-wfh")) == 0) &&
                        (
                            (xa_air_opt_loop_st_n(um, "lp_wf", "call.rt") == 2) &&
                            (!((head(xa_air_verify_mod_opts(um, true))).is_none()))
                        )
                    )
                ),
                "loop-wf-acr-revoked"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_scaled", "l.ult") == 1),
                "loop-bce-scaled-form"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_scaled", sym("loop-header")) >= 2),
                "loop-bce-scaled-versioned"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(m, "lp_const", sym("lv-wdisp")) == 1),
                "loop-wf-const-dispatch"
            ),
            xa_air_opt_licm_st_check(
                (
                    (!ucm.is_none()) &&
                    (
                        (xa_air_opt_loop_st_n(ucm, "lp_const", sym("lv-wfh")) == 0) &&
                        (
                            (xa_air_opt_loop_st_n(ucm, "lp_const", "l.fadd") == 1) &&
                            (!((head(xa_air_verify_mod_opts(ucm, true))).is_none()))
                        )
                    )
                ),
                "loop-wf-const-acr-revoked"
            )
        ],
        None
    )
}

/// Build local `vname -> ins` map over instructions `insts[i..n)` of one block.
// local
fn xa_air_opt_licm_blk_dmap(insts: Val, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        xa_air_opt_licm_blk_dmap(insts, al_wrap((i + 1)), n, (if (pairp(dsts) && tail(dsts).is_none()) { map_put(m, nth(0, head(dsts)), ins) } else { m }))
    }
}

/// Worklist walk over `l.and` / `l.zext` / `l.ne 0` conjunction terms in `dmap`, returning `(ge0 . ltm)`.
// local
fn xa_air_opt_licm_conj_facts(wl: Val, dmap: Val, ge0: Val, ltm: Val, steps: i64) -> Val {
    if (wl.is_none() || (steps <= 0)) {
        cons(ge0, ltm)
    } else {
        let vn = head(wl);
        let rest = tail(wl);
        if (!dmap.contains_key(vn)) {
            xa_air_opt_licm_conj_facts(rest, dmap, ge0, ltm, al_wrap((steps - 1)))
        } else {
            let ins = dmap.get(vn);
            let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
            let as_ = xa_air_inst_args(ins);
            if ((op == "l.ne") &&
                (xa_list_len(as_) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) &&
                (xa_air_opt_loop_imm(nth(1, as_)) == 0)) {
                xa_air_opt_licm_conj_facts(cons(nth(1, nth(0, as_)), rest), dmap, ge0, ltm, al_wrap((steps - 1)))
            } else if ((op == "l.zext") &&
                (xa_list_len(as_) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_))))) {
                xa_air_opt_licm_conj_facts(cons(nth(1, nth(1, as_)), rest), dmap, ge0, ltm, al_wrap((steps - 1)))
            } else if ((op == "l.and") &&
                (xa_list_len(as_) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_))))) {
                xa_air_opt_licm_conj_facts(cons(nth(1, nth(0, as_)), cons(nth(1, nth(1, as_)), rest)), dmap, ge0, ltm, al_wrap((steps - 1)))
            } else if ((op == "l.ge") &&
                (xa_list_len(as_) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) &&
                al_truthy(&({
                    let k = xa_air_opt_loop_imm(nth(1, as_));
                    (numberp(k) && (k >= 0))
                }))) {
                xa_air_opt_licm_conj_facts(rest, dmap, map_put(ge0, nth(1, nth(0, as_)), true), ltm, al_wrap((steps - 1)))
            } else if ((op == "l.lt") &&
                (xa_list_len(as_) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) &&
                al_truthy(&({
                    let k = xa_air_opt_loop_imm(nth(1, as_));
                    (numberp(k) && (k > 0))
                }))) {
                let v = nth(1, nth(0, as_));
                let k = xa_air_opt_loop_imm(nth(1, as_));
                let old = ltm.get(v);
                xa_air_opt_licm_conj_facts(rest, dmap, ge0, map_put(ltm, v, (if (numberp(old) && (old < k)) { old } else { k })), al_wrap((steps - 1)))
            } else if ((op == "l.ult") &&
                (xa_list_len(as_) == 2) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) &&
                al_truthy(&({
                    let k = xa_air_opt_loop_imm(nth(1, as_));
                    (numberp(k) && (k > 0))
                }))) {
                let v = nth(1, nth(0, as_));
                let k = xa_air_opt_loop_imm(nth(1, as_));
                let old = ltm.get(v);
                xa_air_opt_licm_conj_facts(rest, dmap, map_put(ge0, v, true), map_put(ltm, v, (if (numberp(old) && (old < k)) { old } else { k })), al_wrap((steps - 1)))
            } else {
                xa_air_opt_licm_conj_facts(rest, dmap, ge0, ltm, al_wrap((steps - 1)))
            }
        }
    }
}

/// Intersect `ge0` and `ltm` into `v -> K` (strictly proven `0 <= v < K`).
// local
fn xa_air_opt_licm_ib_join(ks: Val, ge0: Val, ltm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let v = head(ks);
        xa_air_opt_licm_ib_join(tail(ks), ge0, ltm, (if ge0.contains_key(v) { map_put(acc, v, ltm.get(v)) } else { acc }))
    }
}

/// Extract `idx-vname -> K` (`0 <= idx < K`) proven on the sole true-arm predecessor edge entering non-entry `pre`.
// local
fn xa_air_opt_licm_cstr_ib_pre(pre: Val, preds_m: Val, blocks: Val, bm: Val) -> Val {
    if (!(numberp(pre) && (pre > 0))) {
        None
    } else {
        let ps = preds_m.get(pre);
        if (!(pairp(ps) && tail(ps).is_none())) {
            None
        } else {
            let dp = head(ps);
            let pre_nm = xa_air_blk_name(al_vec_ref(blocks, pre));
            let dblk = al_vec_ref(blocks, dp);
            let term = xa_air_blk_term(dblk);
            let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
            if (!((!(dp == pre)) &&
                (!term.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") &&
                (xa_list_len(targs) == 3) &&
                al_truthy(&(xa_air_opt_licm_var_p(nth(0, targs)))) &&
                (nth(1, nth(1, targs)) == pre_nm) &&
                (!(nth(1, nth(2, targs)) == pre_nm)))) {
                None
            } else {
                let dins = bm.get(dp);
                let dmap = xa_air_opt_licm_blk_dmap(dins, 0, dins.len(), HashMap::new());
                let gl = xa_air_opt_licm_conj_facts(vec![nth(1, nth(0, targs))], dmap, HashMap::new(), HashMap::new(), 64);
                let ib = xa_air_opt_licm_ib_join(map_keys(tail(gl)), head(gl), tail(gl), HashMap::new());
                if (ib.len() == 0) {
                    None
                } else {
                    ib
                }
            }
        }
    }
}

/// Collect immutable constant string `(attr slen K)` definitions in `insts[i..n)` into `s-vname -> K`.
// local
fn xa_air_opt_licm_cstr_slens_insts(insts: Val, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(insts, i);
        let sl = if al_truthy(&(xa_air_opt_licm_dconst_p(ins))) {
            xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen")
        } else {
            None
        };
        xa_air_opt_licm_cstr_slens_insts(insts, al_wrap((i + 1)), n, if (numberp(sl) && (sl > 0)) {
            map_put(m, nth(0, head(xa_air_inst_dsts(ins))), sl)
        } else {
            m
        })
    }
}

/// Collect immutable constant string lengths across loop blocks `bids`.
// local
fn xa_air_opt_licm_cstr_slens_blks(bids: Val, bm: Val, m: Val) -> Val {
    if bids.is_none() {
        m
    } else {
        let insts = bm.get(head(bids));
        xa_air_opt_licm_cstr_slens_blks(tail(bids), bm, xa_air_opt_licm_cstr_slens_insts(insts, 0, insts.len(), m))
    }
}

/// Build `(cons ib-m slen-m)` when `pre` has proven constant-bound index guards and loop uses immutable const strings.
pub fn xa_air_opt_licm_cstr_ctx(pre: Val, bids: Val, preds_m: Val, blocks: Val, bm: Val) -> Val {
    let ib = xa_air_opt_licm_cstr_ib_pre(pre, preds_m, blocks, bm);
    if ib.is_none() {
        None
    } else {
        let sl0 = xa_air_opt_licm_cstr_slens_blks(bids, bm, HashMap::new());
        let sl1 = (if numberp(pre) { xa_air_opt_licm_cstr_slens_blks(vec![pre], bm, sl0) } else { sl0 });
        if (sl1.len() == 0) {
            None
        } else {
            cons(ib, sl1)
        }
    }
}

/// True when `(l.loadx (type i8) s idx (i 1) (i 14))` reads an immutable constant string at a preheader-proven in-bounds index.
pub fn xa_air_opt_licm_cstr_loadx_ok_p(args: Val, cx: Val) -> Val {
    let ccx = cx[12];
    if (ccx.is_none() || (!(xa_list_len(args) == 5))) {
        None
    } else {
        let ty = nth(0, args);
        let s = nth(1, args);
        let ix = nth(2, args);
        let sc = nth(3, args);
        let off = nth(4, args);
        if (!(pairp(ty) &&
            al_eq(head(ty), sym("imm-type")) &&
            (nth(1, ty) == "i8") &&
            al_truthy(&(xa_air_opt_licm_var_p(s))) &&
            al_truthy(&(xa_air_opt_licm_var_p(ix))) &&
            (xa_air_opt_loop_imm(sc) == 1) &&
            (xa_air_opt_loop_imm(off) == 14))) {
            None
        } else {
            let slen = tail(ccx).get(xa_air_opt_licm_resolve(nth(1, s), cx[8], 0));
            let k = head(ccx).get(xa_air_opt_licm_resolve(nth(1, ix), cx[8], 0));
            (numberp(slen) && (numberp(k) && ((k > 0) && (k <= slen))))
        }
    }
}

/// True when `v` has a `(kind strbuf)` fact in `valtbl`.
// local
fn xa_air_sbb_strbuf_p(v: Val, valtbl: Val) -> Val {
    xa_air_sbb_has_kind_p(xa_air_v_val_facts(v, valtbl), "strbuf")
}

// local
fn xa_air_sbb_has_kind_p(fs: Val, k: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        ((nth(1, head(fs))).to_string() == k)) {
        true
    } else {
        xa_air_sbb_has_kind_p(tail(fs), k)
    }
}

/// Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
/// Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
// local
fn xa_air_sbb_match_cap(cblk: Val, blkidx: Val, valtbl: Val, need_sb_p: Val) -> Val {
    let insts = xa_air_blk_insts(cblk);
    let tm = xa_air_blk_term(cblk);
    if ((!(insts.len() == 4)) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let i0 = insts[0];
        let i1 = insts[1];
        let i2 = insts[2];
        let i3 = insts[3];
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        let a3 = xa_air_inst_args(i3);
        let d0 = xa_air_inst_dsts(i0);
        let d1 = xa_air_inst_dsts(i1);
        let d2 = xa_air_inst_dsts(i2);
        let d3 = xa_air_inst_dsts(i3);
        let tas = xa_air_term_args(tm);
        if (!((xa_air_inst_op(i0).to_string() == "l.load") &&
            (xa_air_inst_op(i1).to_string() == "l.load") &&
            (xa_air_inst_op(i2).to_string() == "l.add") &&
            (xa_air_inst_op(i3).to_string() == "l.ule") &&
            pairp(d0) &&
            pairp(d1) &&
            pairp(d2) &&
            pairp(d3) &&
            (xa_list_len(a0) == 3) &&
            (xa_list_len(a1) == 3) &&
            (xa_list_len(a2) == 2) &&
            (xa_list_len(a3) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, a0))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, a1))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, a0)) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, a1)) == 11) &&
            (xa_air_v_op_arg1(nth(1, a0)) == xa_air_v_op_arg1(nth(1, a1))) &&
            ((!al_truthy(&(need_sb_p))) ||
                al_truthy(&(xa_air_sbb_strbuf_p(xa_air_v_op_arg1(nth(1, a0)), valtbl)))) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a2)) == xa_air_v_dst_name(head(d0))) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(nth(1, a2))) &&
            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a3)) == xa_air_v_dst_name(head(d2))) &&
            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a3)) == xa_air_v_dst_name(head(d1))) &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(d3))) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(2, tas))).is_none())) {
            None
        } else {
            let fid = blkidx.get(xa_air_v_op_arg1(nth(1, tas)));
            let a = xa_air_v_op_arg1(nth(1, a2));
            if ((!fid.is_none()) && (a >= 1) && (a <= 8)) {
                vec![
                    xa_air_blk_id(cblk),
                    xa_air_v_op_arg1(nth(1, a0)),
                    xa_air_v_dst_name(head(d0)),
                    xa_air_v_dst_name(head(d1)),
                    a,
                    fid,
                    xa_air_v_op_arg1(nth(2, tas)),
                    xa_air_v_dst_name(head(d2)),
                    xa_air_v_dst_name(head(d3))
                ]
            } else {
                None
            }
        }
    }
}

/// True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
// local
fn xa_air_sbb_imm_str_p(v: Val, valtbl: Val) -> Val {
    xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(v, valtbl))
}

/// True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
// local
fn xa_air_sbb_uses_none_p(as_: Val, forbid: Val) -> Val {
    if as_.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
        forbid.contains_key(xa_air_v_op_arg1(head(as_)))) {
        None
    } else {
        xa_air_sbb_uses_none_p(tail(as_), forbid)
    }
}

/// Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
/// or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
// local
fn xa_air_sbb_match_fast(fblk: Val, cap: Val, blkidx: Val, valtbl: Val, extra_forb: Val) -> Val {
    let sb = cap[1];
    let ln = cap[2];
    let f0 = (if extra_forb.is_none() { HashMap::new() } else { extra_forb });
    let forb = map_put(map_put(map_put(map_put(map_put(f0, sb, true), ln, true), cap[3], true), cap[7], true), cap[8], true);
    let insts = xa_air_blk_insts(fblk);
    let n = insts.len();
    let tm = xa_air_blk_term(fblk);
    if ((n < 3) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "jump"))) {
        None
    } else {
        let sx = al_vec_ref(insts, al_wrap((n - 3)));
        let ad = al_vec_ref(insts, al_wrap((n - 2)));
        let st = al_vec_ref(insts, al_wrap((n - 1)));
        let sxa = xa_air_inst_args(sx);
        let ada = xa_air_inst_args(ad);
        let sta = xa_air_inst_args(st);
        let add = xa_air_inst_dsts(ad);
        let tas = xa_air_term_args(tm);
        let jref = if (pairp(tas) && tail(tas).is_none() && al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))) {
            head(tas)
        } else {
            None
        };
        let jargs = (if jref.is_none() { None } else { xa_air_v_op_arg2(jref) });
        let jn = xa_list_len(jargs);
        if (!((xa_air_inst_op(sx).to_string() == "l.storex") &&
            (xa_list_len(sxa) == 6) &&
            al_eq(xa_air_v_op_tag(nth(1, sxa)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, sxa)) == sb) &&
            al_eq(xa_air_v_op_tag(nth(2, sxa)), sym("var")) &&
            (xa_air_v_op_arg1(nth(2, sxa)) == ln) &&
            al_eq(xa_air_v_op_tag(nth(3, sxa)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, sxa)) == 1) &&
            al_eq(xa_air_v_op_tag(nth(4, sxa)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(4, sxa)) == 19) &&
            al_truthy(&(xa_air_sbb_uses_none_p(vec![nth(5, sxa)], forb))) &&
            (xa_air_inst_op(ad).to_string() == "l.add") &&
            pairp(add) &&
            (xa_list_len(ada) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, ada)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, ada)) == ln) &&
            al_eq(xa_air_v_op_tag(nth(1, ada)), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(nth(1, ada))) &&
            (xa_air_inst_op(st).to_string() == "l.store") &&
            (xa_list_len(sta) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, sta)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, sta))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, sta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, sta)) == sb) &&
            al_eq(xa_air_v_op_tag(nth(2, sta)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, sta)) == 3) &&
            al_eq(xa_air_v_op_tag(nth(3, sta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(3, sta)) == xa_air_v_dst_name(head(add))) &&
            (!jref.is_none()) &&
            ((jn == 1) || (jn == 2)) &&
            al_eq(xa_air_v_op_tag(nth(0, jargs)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, jargs)) == sb) &&
            ((jn == 1) ||
                (al_eq(xa_air_v_op_tag(nth(1, jargs)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, jargs)) == 1))) &&
            al_truthy(&(xa_air_sbb_pure_slice_p(insts, 0, al_wrap((n - 3)), forb, valtbl))))) {
            None
        } else {
            let jid = blkidx.get(xa_air_v_op_arg1(jref));
            let w = xa_air_v_op_arg1(nth(1, ada));
            if ((!jid.is_none()) && (w >= 1) && (w <= 8)) {
                vec![
                    reverse(xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 3)), None)),
                    sx,
                    w,
                    jid,
                    (jn == 2),
                    tm,
                    xa_air_v_dst_name(head(add))
                ]
            } else {
                None
            }
        }
    }
}

/// True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
/// that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
// local
fn xa_air_sbb_pure_slice_p(insts: Vec<Val>, i: i64, n: i64, forbid: Val, valtbl: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ok_op = (if ((op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.mul") ||
            (op == "l.and") ||
            (op == "l.or") ||
            (op == "l.xor") ||
            (op == "l.shl") ||
            (op == "l.shr") ||
            (op == "l.sar") ||
            (op == "l.zext") ||
            (op == "l.sext") ||
            (op == "l.trunc") ||
            (op == "l.bswap") ||
            (op == "l.val.bits") ||
            (op == "l.fix.word") ||
            (op == "h.const")) { true } else { (if ((op == "l.loadx") &&
            pairp(as_) &&
            pairp(tail(as_)) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_inst_attrs(ins), "volatile"))))) &&
            al_truthy(&(xa_air_sbb_imm_str_p(xa_air_v_op_arg1(nth(1, as_)), valtbl)))) { true } else { None }) });
        if (al_truthy(&(ok_op)) && al_truthy(&(xa_air_sbb_uses_none_p(as_, forbid)))) {
            xa_air_sbb_pure_slice_p(insts, al_wrap((i + 1)), n, forbid, valtbl)
        } else {
            None
        }
    }
}

/// Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
/// to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
// local
fn xa_air_sbb_match_join(jblk: Val, pwf_p: Val, blkidx: Val, valtbl: Val, extra_forb: Val) -> Val {
    let ps = xa_air_blk_params(jblk);
    let insts = xa_air_blk_insts(jblk);
    let n = insts.len();
    let tm = xa_air_blk_term(jblk);
    if (tm.is_none() || (!(xa_list_len(ps) == (if al_truthy(&(pwf_p)) { 2 } else { 1 })))) {
        None
    } else {
        let sb_p = xa_air_v_dst_name(nth(0, ps));
        let pwf_nm = (if al_truthy(&(pwf_p)) { xa_air_v_dst_name(nth(1, ps)) } else { None });
        let f0 = (if extra_forb.is_none() { HashMap::new() } else { extra_forb });
        let forb = if pwf_nm.is_none() {
            map_put(f0, sb_p, true)
        } else {
            map_put(map_put(f0, sb_p, true), pwf_nm, true)
        };
        let top = xa_air_term_op(tm).to_string();
        let tas = xa_air_term_args(tm);
        if (al_truthy(&(pwf_p)) &&
            (top == "br") &&
            (n >= 1) &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(2, tas))).is_none()) {
            let last = al_vec_ref(insts, al_wrap((n - 1)));
            let la = xa_air_inst_args(last);
            let ld = xa_air_inst_dsts(last);
            let c2id = blkidx.get(xa_air_v_op_arg1(nth(2, tas)));
            if ((!c2id.is_none()) &&
                (xa_air_inst_op(last).to_string() == "l.eq") &&
                pairp(ld) &&
                (xa_air_v_dst_name(head(ld)) == xa_air_v_op_arg1(nth(0, tas))) &&
                (xa_list_len(la) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, la)) == pwf_nm) &&
                al_eq(xa_air_v_op_tag(nth(1, la)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, la)) == 0) &&
                al_truthy(&(xa_air_sbb_pure_slice_p(insts, 0, al_wrap((n - 1)), forb, valtbl)))) {
                vec![
                    xa_air_blk_id(jblk),
                    sb_p,
                    reverse(xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 1)), None)),
                    c2id,
                    xa_air_v_dst_name(head(ld)),
                    pwf_nm
                ]
            } else {
                None
            }
        } else if ((top == "jump") &&
            (xa_list_len(tas) == 1) &&
            al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) &&
            xa_air_v_op_arg2(head(tas)).is_none() &&
            al_truthy(&(xa_air_sbb_pure_slice_p(insts, 0, n, forb, valtbl)))) {
            let c2id = blkidx.get(xa_air_v_op_arg1(head(tas)));
            if c2id.is_none() {
                None
            } else {
                vec![
                    xa_air_blk_id(jblk),
                    sb_p,
                    reverse(xa_air_opt_gvn_prefix(insts, 0, n, None)),
                    c2id,
                    None,
                    pwf_nm
                ]
            }
        } else {
            None
        }
    }
}

/// Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
// local
fn xa_air_sbb_chain(cid: Val, exp_sb: Val, blocks: Val, blkidx: Val, pred_cnt: Val, valtbl: Val, cforb: Val, seen: Val, rem: i64, acc: Val) -> Val {
    if ((rem <= 0) || seen.contains_key(cid)) {
        reverse(acc)
    } else {
        let cap = xa_air_sbb_match_cap(al_vec_ref(blocks, cid), blkidx, valtbl, exp_sb.is_none());
        if (cap.is_none() || ((!exp_sb.is_none()) && (!(cap[1] == exp_sb)))) {
            reverse(acc)
        } else {
            let fid = cap[5];
            let cf1 = map_put(map_put((if cforb.is_none() { HashMap::new() } else { cforb }), cap[7], true), cap[8], true);
            let cf2 = (if exp_sb.is_none() { cf1 } else { map_put(map_put(cf1, cap[2], true), cap[3], true) });
            let fst = if (pred_cnt.get(fid) == 1) {
                xa_air_sbb_match_fast(al_vec_ref(blocks, fid), cap, blkidx, valtbl, cf2)
            } else {
                None
            };
            if fst.is_none() {
                reverse(acc)
            } else {
                let jid = fst[3];
                let cf3 = map_put(cf2, fst[6], true);
                let jn = if (rem > 1) {
                    xa_air_sbb_match_join(al_vec_ref(blocks, jid), fst[4], blkidx, valtbl, cf3)
                } else {
                    None
                };
                if jn.is_none() {
                    reverse(cons(vec![cap, fst, None], acc))
                } else {
                    let c2 = nth(3, jn);
                    if (xa_air_sbb_match_cap(al_vec_ref(blocks, c2), blkidx, valtbl, None)).is_none() {
                        reverse(cons(vec![cap, fst, None], acc))
                    } else {
                        xa_air_sbb_chain(c2, nth(1, jn), blocks, blkidx, pred_cnt, valtbl, cf3, map_put(seen, cid, true), al_wrap((rem - 1)), cons(vec![cap, fst, jn], acc))
                    }
                }
            }
        }
    }
}

/// Add all defs from instruction list `is` into set `m`.
// local
fn xa_air_sbb_add_defs(is: Val, m: Val) -> Val {
    if is.is_none() {
        m
    } else {
        let ds = xa_air_inst_dsts(head(is));
        xa_air_sbb_add_defs(tail(is), (if pairp(ds) { map_put(m, xa_air_v_dst_name(head(ds)), true) } else { m }))
    }
}

/// Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
/// before `J_k`) and internal defined SSA vars of chain `ch`.
// local
fn xa_air_sbb_add_cold(blk: Val, blkidx: Val, bset: Val, depth: i64) -> Val {
    if ((depth <= 0) || blk.is_none()) {
        bset
    } else {
        let id = xa_air_blk_id(blk);
        if bset.contains_key(id) {
            bset
        } else {
            let b1 = map_put(bset, id, true);
            let tm = xa_air_blk_term(blk);
            let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            if (((op == "jump") || (op == "br")) && pairp(tas)) {
                xa_air_sbb_add_cold_refs(tas, blkidx, b1, al_wrap((depth - 1)))
            } else {
                b1
            }
        }
    }
}

// local
fn xa_air_sbb_add_cold_refs(tas: Val, blkidx: Val, bset: Val, depth: i64) -> Val {
    if tas.is_none() {
        bset
    } else {
        let a = head(tas);
        let tid = (if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) { blkidx.get(xa_air_v_op_arg1(a)) } else { None });
        xa_air_sbb_add_cold_refs(tail(tas), blkidx, (if (tid.is_none() || bset.contains_key(tid)) { bset } else { map_put(bset, tid, true) }), depth)
    }
}

// local
fn xa_air_sbb_chain_sets(ch: Val, blocks: Val, blkidx: Val, bset: Val, dset: Val, first_p: Val) -> Val {
    if ch.is_none() {
        cons(bset, dset)
    } else {
        let e = head(ch);
        let cap = nth(0, e);
        let fst = nth(1, e);
        let jn = nth(2, e);
        let b1 = map_put(bset, cap[5], true);
        let d0 = map_put(map_put(map_put(dset, fst[6], true), cap[7], true), cap[8], true);
        let d0b = (if al_truthy(&(first_p)) { d0 } else { map_put(map_put(d0, cap[2], true), cap[3], true) });
        let d1 = xa_air_sbb_add_defs(fst[0], d0b);
        if (jn.is_none() || tail(ch).is_none()) {
            xa_air_sbb_chain_sets(tail(ch), blocks, blkidx, b1, d1, None)
        } else {
            let jid = nth(0, jn);
            let jblk = al_vec_ref(blocks, jid);
            let jtm = xa_air_blk_term(jblk);
            let jtas = (if jtm.is_none() { None } else { xa_air_term_args(jtm) });
            let pwf_id = if ((xa_air_term_op(jtm).to_string() == "br") &&
                    (xa_list_len(jtas) == 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, jtas)), sym("blk-ref"))) {
                blkidx.get(xa_air_v_op_arg1(nth(1, jtas)))
            } else {
                None
            };
            let c2 = nth(0, head(tail(ch)));
            let c2id = c2[0];
            let g2id = blkidx.get(c2[6]);
            let b2 = map_put(map_put(b1, jid, true), c2id, true);
            let b3 = (if g2id.is_none() { b2 } else { map_put(b2, g2id, true) });
            let b4 = if pwf_id.is_none() {
                b3
            } else {
                xa_air_sbb_add_cold(al_vec_ref(blocks, pwf_id), blkidx, b3, 2)
            };
            let peq = nth(4, jn);
            let pnm = nth(5, jn);
            let d1b = map_put(d1, nth(1, jn), true);
            let d1c = (if pnm.is_none() { d1b } else { map_put(d1b, pnm, true) });
            let d2 = xa_air_sbb_add_defs(nth(2, jn), (if peq.is_none() { d1c } else { map_put(d1c, peq, true) }));
            xa_air_sbb_chain_sets(tail(ch), blocks, blkidx, b4, d2, None)
        }
    }
}

/// Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
// local
fn xa_air_sbb_clone_insts(is: Val, pfx: Val, vm: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if is.is_none() {
        vec![acc, vm, taken]
    } else {
        let ins = head(is);
        let ds = xa_air_inst_dsts(ins);
        let nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), vm, None);
        let has_d = (pairp(ds) && tail(ds).is_none());
        let onm = (if al_truthy(&(has_d)) { xa_air_v_dst_name(head(ds)) } else { None });
        let nnm = if al_truthy(&(has_d)) {
            xa_air_opt_loop_fresh_blk(concat(pfx, onm), "_", 0, valtbl, taken)
        } else {
            None
        };
        let tk1 = (if al_truthy(&(has_d)) { map_put(taken, nnm, true) } else { taken });
        let nds = (if al_truthy(&(has_d)) { vec![vec![nnm, xa_air_v_dst_type(head(ds))]] } else { ds });
        let nins = xa_air_mk_inst(
            nds,
            xa_air_inst_op(ins),
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_air_sbb_clone_insts(tail(is), pfx, (if al_truthy(&(has_d)) { map_put(vm, onm, vec![sym("var"), nnm]) } else { vm }), valtbl, tk1, cons(nins, acc))
    }
}

/// Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
// local
fn xa_air_sbb_build_body(ch: Val, sb: Val, ln: Val, off: i64, need: i64, pfx: Val, vm: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    let e = head(ch);
    let cap = nth(0, e);
    let fst = nth(1, e);
    let jn = nth(2, e);
    let cl1 = xa_air_sbb_clone_insts(fst[0], pfx, vm, valtbl, taken, acc);
    let vm1 = nth(1, cl1);
    let tk1 = nth(2, cl1);
    let sx = fst[1];
    let sxa = xa_air_inst_args(sx);
    let vop = head(xa_air_opt_subst_ops(vec![nth(5, sxa)], vm1, None));
    let nsx = xa_air_mk_inst(
        None,
        "l.storex",
        vec![
            nth(0, sxa),
            vec![sym("var"), sb],
            vec![sym("var"), ln],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), al_wrap((19 + off))],
            vop
        ],
        xa_air_inst_facts(sx),
        xa_air_inst_src(sx),
        xa_air_inst_attrs(sx)
    );
    let a = cap[4];
    let w = fst[2];
    let need1 = {
        let c = al_wrap((off + a));
        if (c > need) {
            c
        } else {
            need
        }
    };
    let off1 = al_wrap((off + w));
    let acc1 = cons(nsx, nth(0, cl1));
    if tail(ch).is_none() {
        let ln_end = xa_air_opt_loop_fresh_blk(concat(pfx, "ln_end"), "_", 0, valtbl, tk1);
        let tk2 = map_put(tk1, ln_end, true);
        let iad = xa_air_mk_inst(
            vec![vec![ln_end, "i64"]],
            "l.add",
            vec![vec![sym("var"), ln], vec![sym("imm-i"), off1]],
            None,
            None,
            None
        );
        let ist = xa_air_mk_inst(
            None,
            "l.store",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), sb],
                vec![sym("imm-i"), 3],
                vec![sym("var"), ln_end]
            ],
            None,
            None,
            None
        );
        let ltm = fst[5];
        let jref = head(xa_air_term_args(ltm));
        let njargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(jref), vm1, None);
        let ntm = xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), xa_air_v_op_arg1(jref), njargs]],
            xa_air_term_src(ltm),
            xa_air_term_attrs(ltm)
        );
        vec![cons(ist, cons(iad, acc1)), off1, need1, ntm, tk2]
    } else {
        let vm2 = map_put(vm1, nth(1, jn), vec![sym("var"), sb]);
        let cl2 = xa_air_sbb_clone_insts(nth(2, jn), pfx, vm2, valtbl, tk1, acc1);
        xa_air_sbb_build_body(tail(ch), sb, ln, off1, need1, pfx, nth(1, cl2), valtbl, nth(2, cl2), nth(0, cl2))
    }
}

/// Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
// local
fn xa_air_sbb_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, valtbl: Val, taken: Val, skip_m: Val, edits: Val, extra: Val, seq: i64) -> Val {
    if (b >= nb) {
        vec![edits, reverse(extra)]
    } else if skip_m.contains_key(b) {
        xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
    } else {
        let ch = xa_air_sbb_chain(b, None, blocks, blkidx, pred_cnt, valtbl, None, HashMap::new(), 16, None);
        if (xa_list_len(ch) < 2) {
            xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
        } else {
            let last_jid = (nth(1, head(reverse(ch))))[3];
            let sets = xa_air_sbb_chain_sets(ch, blocks, blkidx, map_put(HashMap::new(), b, true), HashMap::new(), true);
            let bset = map_del(head(sets), last_jid);
            if (!(al_truthy(&(xa_air_sbb_no_escape_p(blocks, 0, nb, bset, tail(sets)))))) {
                xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
            } else {
                let c0 = nth(0, head(ch));
                let sb = c0[1];
                let ln = c0[2];
                let cp = c0[3];
                let cblk = al_vec_ref(blocks, b);
                let cinsts = xa_air_blk_insts(cblk);
                let pfx = concat(xa_air_opt_loop_fresh_blk("sbb", "_", seq, valtbl, taken), "_");
                let bf_nm = xa_air_opt_loop_fresh_blk("sbb_f", "", seq, blkidx, taken);
                let bs_nm = xa_air_opt_loop_fresh_blk("sbb_s", "", seq, blkidx, map_put(taken, bf_nm, true));
                let tk2 = map_put(map_put(taken, bf_nm, true), bs_nm, true);
                let bd = xa_air_sbb_build_body(ch, sb, ln, 0, 0, pfx, HashMap::new(), valtbl, tk2, None);
                let need = bd[2];
                let tk3 = bd[4];
                let le_nm = xa_air_opt_loop_fresh_blk(concat(pfx, "le"), "_", 0, valtbl, tk3);
                let rm_nm = xa_air_opt_loop_fresh_blk(concat(pfx, "rm"), "_", 0, valtbl, map_put(tk3, le_nm, true));
                let ok_nm = xa_air_opt_loop_fresh_blk(
                    concat(pfx, "ok"),
                    "_",
                    0,
                    valtbl,
                    map_put(map_put(tk3, le_nm, true), rm_nm, true)
                );
                let c1_nm = xa_air_opt_loop_fresh_blk(
                    "sbb_c",
                    "",
                    seq,
                    blkidx,
                    map_put(map_put(map_put(tk3, le_nm, true), rm_nm, true), ok_nm, true)
                );
                let tk4 = map_put(map_put(map_put(map_put(tk3, le_nm, true), rm_nm, true), ok_nm, true), c1_nm, true);
                let nc_insts = xa_air_list_to_vec(
                    vec![
                        cinsts[0],
                        cinsts[1],
                        xa_air_mk_inst(
                            vec![vec![le_nm, "b1"]],
                            "l.ule",
                            vec![vec![sym("var"), ln], vec![sym("var"), cp]],
                            None,
                            None,
                            None
                        )
                    ]
                );
                let nc_blk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(cblk),
                    xa_air_blk_params(cblk),
                    nc_insts,
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), le_nm], vec![sym("blk-ref"), c1_nm, None], vec![sym("blk-ref"), bs_nm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(cblk)
                );
                let c1_blk = xa_air_mk_blk(
                    -1,
                    c1_nm,
                    None,
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_inst(
                                vec![vec![rm_nm, "i64"]],
                                "l.sub",
                                vec![vec![sym("var"), cp], vec![sym("var"), ln]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![ok_nm, "b1"]],
                                "l.ule",
                                vec![vec![sym("imm-i"), need], vec![sym("var"), rm_nm]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), ok_nm], vec![sym("blk-ref"), bf_nm, None], vec![sym("blk-ref"), bs_nm, None]],
                        None,
                        None
                    ),
                    None
                );
                let bf_blk = xa_air_mk_blk(-1, bf_nm, None, xa_air_list_to_vec(reverse(bd[0])), bd[3], None);
                let bs_blk = xa_air_mk_blk(
                    -1,
                    bs_nm,
                    None,
                    xa_air_list_to_vec(vec![cinsts[2], cinsts[3]]),
                    xa_air_blk_term(cblk),
                    vec!["cold"]
                );
                let skip1 = xa_air_sbb_mark_chain(ch, skip_m);
                xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, tk4, skip1, map_put(edits, b, nc_blk), cons(bs_blk, cons(bf_blk, cons(c1_blk, extra))), al_wrap((seq + 1)))
            }
        }
    }
}

// local
fn xa_air_sbb_mark_chain(ch: Val, m: Val) -> Val {
    if ch.is_none() {
        m
    } else {
        xa_air_sbb_mark_chain(tail(ch), map_put(m, (nth(0, head(ch)))[0], true))
    }
}

/// Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
pub fn xa_air_opt_sb_batch_fn(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 6) ||
        al_truthy(&(xa_air_v_has_attr_p(attrs, "opt-size"))) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_))))) {
        xa_air_opt_sar3_cancel_fn(fn_)
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
        let res = xa_air_sbb_scan(blocks, 0, nb, blkidx, pred_cnt, valtbl, HashMap::new(), HashMap::new(), HashMap::new(), None, 0);
        let edits = nth(0, res);
        let extra = nth(1, res);
        if extra.is_none() {
            xa_air_opt_sar3_cancel_fn(fn_)
        } else {
            let merged = xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None);
            xa_air_opt_sar3_cancel_fn(xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(fn_, xa_air_opt_l_append_blks(merged, 0, nb, extra, None))))
        }
    }
}

/// Pure zero-alloc zero-fuel read-only runtime callees safe inside read-only PWF/PTW helpers (`ro-fns`).
pub fn xa_air_pwf_ro_rt_ok_p(rtn: Val) -> Val {
    if stringp(rtn) {
        al_or(
            string_eq_at(rtn, 0, "rt_err_"),
            || al_or(
                string_eq_at(rtn, 0, "rt_prim_oob"),
                || al_or(
                    string_eq_at(rtn, 0, "rt_w1d_err_"),
                    || (
                        (rtn == "rt_sb_stack_err") ||
                        (
                            (rtn == "rt_b_u8_vec_ref") ||
                            (
                                (rtn == "rt_b_i32_vec_ref") ||
                                (
                                    (rtn == "rt_b_u8_vec_u16_at") ||
                                    (
                                        (rtn == "rt_b_u8_vec_u32_at") ||
                                        (
                                            (rtn == "rt_b_u8_vec_u56_at") ||
                                            (
                                                (rtn == "rt_b_u8_vec_len") ||
                                                (
                                                    (rtn == "rt_b_i32_vec_len") ||
                                                    ((rtn == "rt_b_i64_vec_len") || ((rtn == "rt_b_f64_vec_len") || (rtn == "rt_b_f32_vec_len")))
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
    } else {
        None
    }
}

/// Scan block instructions for strict zero-store zero-alloc read-only purity; returns `(ok . callees)`.
pub fn xa_air_pwf_ro_scan_insts(insts: Val, i: Val, n: Val, cs: Val) -> Val {
    if (i >= n) {
        cons(true, cs)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        if al_truthy(&(xa_air_pwf_ro_op_p(op))) {
            xa_air_pwf_ro_scan_insts(insts, al_wrap((i + 1)), n, cs)
        } else if ((op == "call.rt") &&
            pairp(args) &&
            al_truthy(&(xa_air_pwf_ro_rt_ok_p(xa_air_v_callee_name(args))))) {
            xa_air_pwf_ro_scan_insts(insts, al_wrap((i + 1)), n, cs)
        } else if ((op == "call") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_pwf_ro_scan_insts(insts, al_wrap((i + 1)), n, cons(xa_air_v_op_arg1(head(args)).to_string(), cs))
        } else {
            cons(None, None)
        }
    }
}

/// Scan all blocks of a function for zero-store zero-alloc read-only purity; returns `(ok . callees)`.
pub fn xa_air_pwf_ro_scan_blks(blocks: Val, b: Val, nb: Val, cs: Val) -> Val {
    if (b >= nb) {
        cons(true, cs)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
            cons(None, None)
        } else {
            let ir = xa_air_pwf_ro_scan_insts(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), cs);
            if (!al_truthy(&(head(ir)))) {
                cons(None, None)
            } else if ((top == "jump") ||
                (top == "br") ||
                (top == "switch") ||
                (top == "ret") ||
                (top == "trap") ||
                (top == "unreachable")) {
                xa_air_pwf_ro_scan_blks(blocks, al_wrap((b + 1)), nb, tail(ir))
            } else if ((top == "tailcall") && pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
                xa_air_pwf_ro_scan_blks(blocks, al_wrap((b + 1)), nb, cons(xa_air_v_op_arg1(head(targs)).to_string(), tail(ir)))
            } else {
                cons(None, None)
            }
        }
    }
}

/// Collect candidate read-only functions mapping `name -> callee-list` (excluding `"acr-preempt"`).
pub fn xa_air_pwf_ro_cands(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = (if vecp(blks) { blks.len() } else { 0 });
        let ok0 = ((nb > 0) && (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "acr-preempt"))))));
        let sr = (if al_truthy(&(ok0)) { xa_air_pwf_ro_scan_blks(blks, 0, nb, None) } else { cons(None, None) });
        xa_air_pwf_ro_cands(tail(fns), if al_truthy(&(head(sr))) {
            map_put(acc, xa_air_fn_name(fn_).to_string(), tail(sr))
        } else {
            acc
        })
    }
}

/// True when every callee name in `cs` is present in candidate map `m`.
pub fn xa_air_pwf_ro_cs_in_p(cs: Val, m: Val) -> Val {
    if cs.is_none() {
        true
    } else if (!m.contains_key(head(cs))) {
        None
    } else {
        xa_air_pwf_ro_cs_in_p(tail(cs), m)
    }
}

/// Single pruning round of the read-only callee greatest fixed point; returns `(m1 . changed)`.
pub fn xa_air_pwf_ro_prune(ks: Val, m: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(m, chg)
    } else {
        let nm = head(ks);
        if al_truthy(&(xa_air_pwf_ro_cs_in_p(m.get(nm), m))) {
            xa_air_pwf_ro_prune(tail(ks), m, chg)
        } else {
            xa_air_pwf_ro_prune(tail(ks), map_del(m, nm), true)
        }
    }
}

/// Compute the transitive greatest fixed point of strictly read-only zero-alloc zero-store functions.
pub fn xa_air_pwf_ro_fns_gfp(fns: Val) -> Val {
    xa_air_pwf_ro_gfp_loop(xa_air_pwf_ro_cands(fns, HashMap::new()), 16)
}

/// Iterate read-only candidate pruning until convergence (bounded to `rounds`, dropping all if unclosed).
pub fn xa_air_pwf_ro_gfp_loop(m: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        HashMap::new()
    } else {
        let pr = xa_air_pwf_ro_prune(map_keys(m), m, None);
        if al_truthy(&(tail(pr))) {
            xa_air_pwf_ro_gfp_loop(head(pr), al_wrap((rounds - 1)))
        } else {
            head(pr)
        }
    }
}

/// Record caller `vps` param indices passed into any required `cplist` slot of a single call's `cargs`.
pub fn xa_air_ptw_mark_cargs(cplist: Val, cargs: Val, vps: Val, used: Val) -> Val {
    if cplist.is_none() {
        used
    } else {
        let ca = nth(head(head(cplist)), cargs);
        let cv = (if ca.is_none() { None } else { xa_air_pwf_var(ca) });
        xa_air_ptw_mark_cargs(tail(cplist), cargs, vps, xa_air_ptw_mark_vp(vps, cv, used))
    }
}

/// Mark matching `(pidx . pnm)` entry in `vps` when `cv` equals `pnm`.
pub fn xa_air_ptw_mark_vp(vps: Val, cv: Val, used: Val) -> Val {
    if (vps.is_none() || cv.is_none()) {
        used
    } else if (tail(head(vps)) == cv) {
        map_put(used, head(head(vps)), true)
    } else {
        xa_air_ptw_mark_vp(tail(vps), cv, used)
    }
}

/// Collect caller `vps` param indices forwarded to any candidate callee's required `plist` slots.
pub fn xa_air_ptw_caller_used(cs: Val, cands: Val, vps: Val, used: Val) -> Val {
    if cs.is_none() {
        used
    } else {
        let c = head(cs);
        let cr = cands.get(head(tail(c)));
        xa_air_ptw_caller_used(tail(cs), cands, vps, (if cr.is_none() { used } else { xa_air_ptw_mark_cargs(cr[1], tail(tail(c)), vps, used) }))
    }
}

/// Filter `vps` in original parameter order to entries whose index is present in `used`.
pub fn xa_air_ptw_filter_vps(vps: Val, used: Val, acc: Val) -> Val {
    if vps.is_none() {
        reverse(acc)
    } else {
        xa_air_ptw_filter_vps(tail(vps), used, (if used.contains_key(head(head(vps))) { cons(head(vps), acc) } else { acc }))
    }
}

/// Infer minimal required writable `plist` for a caller when `sites` is empty, avoiding false checks on read-only params.
pub fn xa_air_ptw_infer_caller_pl(cs: Val, cands: Val, vps: Val, pl0: Val, sites: Val, nnp: Val) -> Val {
    if (pairp(sites) || (!pairp(tail(vps)))) {
        if ((nnp > xa_list_len(pl0)) && (xa_list_len(vps) >= nnp)) {
            vps
        } else {
            pl0
        }
    } else {
        let sub = xa_air_ptw_filter_vps(vps, xa_air_ptw_caller_used(cs, cands, vps, HashMap::new()), None);
        if pairp(sub) {
            sub
        } else if ((nnp > xa_list_len(pl0)) && (xa_list_len(vps) >= nnp)) {
            vps
        } else {
            pl0
        }
    }
}

/// Propagate `ref:`/`lbv:` on single-pred params (`bps` = nil) or loop-invariant header params (`bps` = back-edge preds).
pub fn xa_air_opt_dp_bind_rel(params: Val, ea: Val, j: i64, bps: Val, tname: Val, blocks: Val, pm0: Val, pm: Val) -> Val {
    if (params.is_none() || ea.is_none()) {
        pm
    } else {
        let pn = xa_air_v_param_name(head(params));
        let a = head(ea);
        let ok = if (xa_air_v_param_type(head(params)).to_string() == "val") {
            if al_eq(xa_air_v_op_tag(a), sym("var")) {
                (if bps.is_none() { true } else { xa_air_opt_dp_all_be_id_p(bps, j, pn, tname, blocks) })
            } else {
                None
            }
        } else {
            None
        };
        let av = (if al_truthy(&(ok)) { xa_air_v_op_arg1(a) } else { None });
        let pm1 = if av.is_none() {
            pm
        } else {
            map_put(pm, concat("ref:", pn), xa_air_opt_dp_ref_get(av, pm0))
        };
        let lbv = (if av.is_none() { None } else { pm0.get(concat("lbv:", av)) });
        let pm2 = (if lbv.is_none() { pm1 } else { map_put(pm1, concat("lbv:", pn), lbv) });
        xa_air_opt_dp_bind_rel(tail(params), tail(ea), al_wrap((j + 1)), bps, tname, blocks, pm0, pm2)
    }
}

/// True when every back-edge pred in `bps` passes `(var pn)` unchanged at param index `j` of `tname`.
// local
fn xa_air_opt_dp_all_be_id_p(bps: Val, j: i64, pn: Val, tname: Val, blocks: Val) -> Val {
    if bps.is_none() {
        true
    } else {
        let ea = xa_air_opt_dp_pred_eargs(head(bps), tname, blocks);
        if pairp(ea) {
            if (j < xa_list_len(ea)) {
                if (nth(j, ea) == vec![sym("var"), pn]) {
                    xa_air_opt_dp_all_be_id_p(tail(bps), j, pn, tname, blocks)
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
}

