// [Alien pure view (rust) | 234 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Extracts all vreg IDs from a MIR operand list for per-block use/def scanning.
pub fn xa_air_ra_liv_opnds_vids(opnds: Val, acc: Val) -> Val {
    if opnds.is_none() {
        acc
    } else {
        xa_air_ra_liv_opnds_vids(tail(opnds), cons(head(opnds)[1], acc))
    }
}

/// Records upward-exposed uses directly from MIR use operands without allocating an intermediate vid list.
pub fn xa_air_ra_liv_scan_use_opnds(opnds: Val, def_m: Val, use_m: Val, use_acc: Val) -> Val {
    if opnds.is_none() {
        cons(use_m, use_acc)
    } else {
        let v = head(opnds)[1];
        if ((!def_m.contains_key(v)) && (!use_m.contains_key(v))) {
            xa_air_ra_liv_scan_use_opnds(tail(opnds), def_m, map_put(use_m, v, true), cons(v, use_acc))
        } else {
            xa_air_ra_liv_scan_use_opnds(tail(opnds), def_m, use_m, use_acc)
        }
    }
}

/// Records block definitions directly from MIR def operands without allocating an intermediate vid list.
pub fn xa_air_ra_liv_scan_def_opnds(opnds: Val, def_m: Val, def_acc: Val) -> Val {
    if opnds.is_none() {
        cons(def_m, def_acc)
    } else {
        let v = head(opnds)[1];
        if (!def_m.contains_key(v)) {
            xa_air_ra_liv_scan_def_opnds(tail(opnds), map_put(def_m, v, true), cons(v, def_acc))
        } else {
            xa_air_ra_liv_scan_def_opnds(tail(opnds), def_m, def_acc)
        }
    }
}

/// Computes a block's sorted `(use-set . def-set)` summary by scanning its MIR instructions forward.
pub fn xa_air_ra_liv_blk_ud_insts(minsts: Val, i: Val, n: Val, use_m: Val, def_m: Val, use_acc: Val, def_acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc))
    } else {
        let mi = al_vec_ref(minsts, i);
        let r1 = xa_air_ra_liv_scan_use_opnds(mi[1], def_m, use_m, use_acc);
        let r2 = xa_air_ra_liv_scan_def_opnds(mi[2], def_m, def_acc);
        xa_air_ra_liv_blk_ud_insts(minsts, al_wrap((i + 1)), n, head(r1), head(r2), tail(r1), tail(r2))
    }
}

/// Prepends the use operands of `opnds` not defined earlier in the block (`defs`, a plain list) to `acc`.
pub fn xa_air_ra_liv_small_uses(opnds: Val, defs: Val, acc: Val) -> Val {
    if opnds.is_none() {
        acc
    } else {
        let v = head(opnds)[1];
        xa_air_ra_liv_small_uses(tail(opnds), defs, (if al_truthy(&(xa_air_l_dual_has_ix_p(v, defs))) { acc } else { cons(v, acc) }))
    }
}

/// Small-block form of xa-air-ra-liv-blk-ud-insts with plain lists for the def set (a short block's linear membership
/// test beats map updates); the final sorted sets are identical.
pub fn xa_air_ra_liv_small_ud_insts(minsts: Val, i: Val, n: Val, use_acc: Val, def_acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc))
    } else {
        let mi = al_vec_ref(minsts, i);
        xa_air_ra_liv_small_ud_insts(minsts, al_wrap((i + 1)), n, xa_air_ra_liv_small_uses(mi[1], def_acc, use_acc), xa_air_ra_liv_opnds_vids(mi[2], def_acc))
    }
}

/// Bitset form of xa-air-ra-liv-scan-use-opnds over vreg ids `0..lim-1` (`use-s` / `def-s`: block sets, see
/// xa-air-ra-bset-has); returns `(use-s . use-acc)`, or nil at an operand id that is not a fixnum in range.
pub fn xa_air_ra_liv_bs_scan_uses(opnds: Val, lim: Val, def_s: Val, use_s: Val, use_acc: Val) -> Val {
    if opnds.is_none() {
        cons(use_s, use_acc)
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= lim)) {
            None
        } else if (al_truthy(&(xa_air_ra_bset_has(def_s, v))) || al_truthy(&(xa_air_ra_bset_has(use_s, v)))) {
            xa_air_ra_liv_bs_scan_uses(tail(opnds), lim, def_s, use_s, use_acc)
        } else {
            xa_air_ra_liv_bs_scan_uses(tail(opnds), lim, def_s, xa_air_ra_bset_add(use_s, v), cons(v, use_acc))
        }
    }
}

/// Bitset form of xa-air-ra-liv-scan-def-opnds; returns `(def-s . def-acc)`, or nil at an out-of-range operand id.
pub fn xa_air_ra_liv_bs_scan_defs(opnds: Val, lim: Val, def_s: Val, def_acc: Val) -> Val {
    if opnds.is_none() {
        cons(def_s, def_acc)
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= lim)) {
            None
        } else if al_truthy(&(xa_air_ra_bset_has(def_s, v))) {
            xa_air_ra_liv_bs_scan_defs(tail(opnds), lim, def_s, def_acc)
        } else {
            xa_air_ra_liv_bs_scan_defs(tail(opnds), lim, xa_air_ra_bset_add(def_s, v), cons(v, def_acc))
        }
    }
}

/// Bitset form of xa-air-ra-liv-blk-ud-insts (a set update copies lim/32 words instead of a map path); nil when an
/// operand id falls outside `0..lim-1`.
pub fn xa_air_ra_liv_bs_ud_insts(minsts: Val, i: Val, n: Val, lim: Val, use_s: Val, def_s: Val, use_acc: Val, def_acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc))
    } else {
        let mi = al_vec_ref(minsts, i);
        let r1 = xa_air_ra_liv_bs_scan_uses(mi[1], lim, def_s, use_s, use_acc);
        if r1.is_none() {
            None
        } else {
            let r2 = xa_air_ra_liv_bs_scan_defs(mi[2], lim, def_s, def_acc);
            if r2.is_none() {
                None
            } else {
                xa_air_ra_liv_bs_ud_insts(minsts, al_wrap((i + 1)), n, lim, head(r1), head(r2), tail(r1), tail(r2))
            }
        }
    }
}

/// A block's sorted `(use-set . def-set)`: lists for blocks of at most 12 instructions, beyond them block sets over the
/// vreg ids `0..lim-1` when `lim` is positive and every operand id is in range, else maps.
pub fn xa_air_ra_liv_blk_ud(minsts: Val, lim: Val) -> Val {
    let n = minsts.len();
    if (n <= 12) {
        xa_air_ra_liv_small_ud_insts(minsts, 0, n, None, None)
    } else {
        let r = if (lim > 0) {
            xa_air_ra_liv_bs_ud_insts(minsts, 0, n, lim, xa_air_ra_bset_new(lim), xa_air_ra_bset_new(lim), None, None)
        } else {
            None
        };
        if r.is_none() {
            xa_air_ra_liv_blk_ud_insts(minsts, 0, n, HashMap::new(), HashMap::new(), None, None)
        } else {
            r
        }
    }
}

/// Collects source vreg IDs read by outgoing SSA edge copies on a single CFG edge.
pub fn xa_air_ra_liv_ec_srcs(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        xa_air_ra_liv_ec_srcs(tail(pairs), cons(tail(head(pairs)), acc))
    }
}

/// Value of integer key `k` in association list `al`, or nil.
pub fn xa_air_ra_alist_get_int(k: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == k) {
        tail(head(al))
    } else {
        xa_air_ra_alist_get_int(k, tail(al))
    }
}

/// Association list `al` with integer key `k` bound to `v` (an existing binding is replaced where it stands).
pub fn xa_air_ra_alist_put_int(k: Val, v: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        cons(cons(k, v), reverse(acc))
    } else if (head(head(al)) == k) {
        xa_rev_prepend(acc, cons(cons(k, v), tail(al)))
    } else {
        xa_air_ra_alist_put_int(k, v, tail(al), cons(head(al), acc))
    }
}

/// Builds a per-successor association list of sorted edge-copy source vreg sets for a block (a block has few
/// successors, so a list beats a map).
pub fn xa_air_ra_liv_ec_map_loop(ecs: Val, ec_map: Val) -> Val {
    if ecs.is_none() {
        ec_map
    } else {
        let e = head(ecs);
        let sbid = nth(0, e);
        let srcs = xa_air_ra_iset_from_list(xa_air_ra_liv_ec_srcs(nth(1, e), None));
        let prev = xa_air_ra_alist_get_int(sbid, ec_map);
        let merged = (if prev.is_none() { srcs } else { xa_air_ra_iset_union(prev, srcs) });
        xa_air_ra_liv_ec_map_loop(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, ec_map, None))
    }
}

/// Total length of the successor lists of blocks `i..n-1`: an upper bound on the predecessor entries.
pub fn xa_air_ra_lp_nsucc(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_ra_lp_nsucc(blks, al_wrap((i + 1)), n, al_wrap((acc + xa_list_len((al_vec_ref(blks, i))[5]))))
    }
}

/// Counts block `b1 - 1` once in `pv[s]` for each in-range successor `s` of `succs`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
fn xa_air_ra_lp_count_succs(succs: Val, b1: Val, n: Val, pv: Vec<i64>) -> Vec<i64> {
    if succs.is_none() {
        pv
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < n) && (!(al_vec_ref(pv, al_wrap((n + s))) == b1))) {
            xa_air_ra_lp_count_succs(tail(succs), b1, n, i64_vec_set(i64_vec_set(pv, s, al_wrap((al_vec_ref(pv, s) + 1))), al_wrap((n + s)), b1))
        } else {
            xa_air_ra_lp_count_succs(tail(succs), b1, n, pv)
        }
    }
}

/// Predecessor counts from the successor lists of blocks `i..n-1`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
fn xa_air_ra_lp_count(blks: Val, i: Val, n: Val, pv: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        pv
    } else {
        xa_air_ra_lp_count(blks, al_wrap((i + 1)), n, xa_air_ra_lp_count_succs((al_vec_ref(blks, i))[5], al_wrap((i + 1)), n, pv))
    }
}

/// Replaces the counts of blocks `i..n-1` by their first entry index (`acc`: the running total), clearing the scratch.
// local
// !unique: pv: !i64-vec, -> !i64-vec
fn xa_air_ra_lp_starts(pv: Vec<i64>, i: Val, n: Val, acc: Val) -> Vec<i64> {
    if (i >= n) {
        pv
    } else {
        let c = al_vec_ref(pv, i);
        xa_air_ra_lp_starts(i64_vec_set(i64_vec_set(pv, i, acc), al_wrap((n + i)), 0), al_wrap((i + 1)), n, al_wrap((acc + c)))
    }
}

/// Appends block `b1 - 1` to the entries of each in-range successor `s` of `succs` (`pv[s]`: its next free entry).
// local
// !unique: pv: !i64-vec, -> !i64-vec
fn xa_air_ra_lp_fill_succs(succs: Val, b1: Val, n: Val, pv: Vec<i64>) -> Vec<i64> {
    if succs.is_none() {
        pv
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < n) && (!(al_vec_ref(pv, al_wrap((n + s))) == b1))) {
            let k = al_vec_ref(pv, s);
            xa_air_ra_lp_fill_succs(tail(succs), b1, n, i64_vec_set(
                i64_vec_set(
                    i64_vec_set(pv, al_wrap((al_wrap((2 * n)) + k)), al_wrap((b1 - 1))),
                    s,
                    al_wrap((k + 1))
                ),
                al_wrap((n + s)),
                b1
            ))
        } else {
            xa_air_ra_lp_fill_succs(tail(succs), b1, n, pv)
        }
    }
}

/// Fills the predecessor entries from the successor lists of blocks `i..n-1`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
fn xa_air_ra_lp_fill(blks: Val, i: Val, n: Val, pv: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        pv
    } else {
        xa_air_ra_lp_fill(blks, al_wrap((i + 1)), n, xa_air_ra_lp_fill_succs((al_vec_ref(blks, i))[5], al_wrap((i + 1)), n, pv))
    }
}

/// Prepends `(s . b)` for each in-range successor `s` of `succs` (block `b`) not already listed earlier in `succs`
/// (`seen`: the successors emitted for `b` so far).
pub fn xa_air_ra_lp_edges_succs(succs: Val, b: Val, n: Val, seen: Val, acc: Val) -> Val {
    if succs.is_none() {
        acc
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < n) && (!(al_truthy(&(xa_air_l_dual_has_ix_p(s, seen)))))) {
            xa_air_ra_lp_edges_succs(tail(succs), b, n, cons(s, seen), cons(cons(s, b), acc))
        } else {
            xa_air_ra_lp_edges_succs(tail(succs), b, n, seen, acc)
        }
    }
}

/// The `(succ . pred)` CFG edges of blocks `i..n-1` in ascending predecessor order (reversed in `acc` until done).
pub fn xa_air_ra_lp_edges(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_ra_lp_edges(blks, al_wrap((i + 1)), n, xa_air_ra_lp_edges_succs((al_vec_ref(blks, i))[5], i, n, None, acc))
    }
}

/// Predecessors of the edges `es` (sorted by successor), in order, consed onto `tail`.
pub fn xa_air_ra_lp_dat(es: Val, acc: Val, tail_2: Val) -> Val {
    if es.is_none() {
        xa_rev_prepend(acc, tail_2)
    } else {
        xa_air_ra_lp_dat(tail(es), cons(tail(head(es)), acc), tail_2)
    }
}

/// Entry end offsets of blocks `s..n-1` from the edges `es` sorted by successor (`k`: the running end, `acc`: the reversed
/// ends so far), consed onto `tail`.
pub fn xa_air_ra_lp_ends(es: Val, s: Val, n: Val, k: Val, acc: Val, tail_2: Val) -> Val {
    if (s >= n) {
        xa_rev_prepend(acc, tail_2)
    } else if (pairp(es) && (head(head(es)) == s)) {
        xa_air_ra_lp_ends(tail(es), s, n, al_wrap((k + 1)), acc, tail_2)
    } else {
        xa_air_ra_lp_ends(es, al_wrap((s + 1)), n, k, cons(k, acc), tail_2)
    }
}

/// Predecessor table of the `n` blocks of `blks` (see the section comment).
pub fn xa_air_ra_liv_preds_pv(blks: Val, n: Val) -> Val {
    let nsucc = xa_air_ra_lp_nsucc(blks, 0, n, 0);
    if ((nsucc > 6) && (al_wrap((al_wrap((2 * n)) + nsucc)) <= 4000)) {
        xa_air_ra_lp_fill(blks, 0, n, xa_air_ra_lp_starts(xa_air_ra_lp_count(blks, 0, n, vec![0; (al_wrap((al_wrap((2 * n)) + nsucc))) as usize]), 0, n, 0))
    } else {
        let es = xa_air_ra_sort_car(xa_air_ra_lp_edges(blks, 0, n, None));
        (xa_air_ra_lp_ends(es, 0, n, 0, None, xa_air_ra_pa_rep(0, n, xa_air_ra_lp_dat(es, None, None)))).clone()
    }
}

/// Index (relative to `2 * nblks`) of the first predecessor entry of block `b` in table `pv`.
pub fn xa_air_ra_lp_start(pv: Val, b: Val) -> Val {
    if (b == 0) {
        0
    } else {
        al_vec_ref(pv, al_wrap((b - 1)))
    }
}

/// In-place fill of a fresh block-set word vector with the blocks of `bs` (the word form of xa-air-ra-bset-add).
// local
// !unique: w: !i64-vec, -> !i64-vec
fn xa_air_ra_bset_fill(bs: Val, w: Vec<i64>) -> Vec<i64> {
    if bs.is_none() {
        w
    } else {
        let b = head(bs);
        let k = (b >> 5);
        xa_air_ra_bset_fill(tail(bs), i64_vec_set(w, k, (al_vec_ref(w, k) | al_wrap((1 << ((b & 31) & 63))))))
    }
}

/// Persistent block-indexed arrays of the general liveness solver: a vector of 32-slot chunk vectors, so an update
/// copies one chunk and the chunk vector instead of a map path. `n` nil entries, all chunks sharing one empty chunk.
pub fn xa_air_ra_pa_new(n: Val) -> Val {
    xa_air_list_to_vec(xa_air_ra_pa_rep(xa_air_list_to_vec(xa_air_w13b_n_nils(32, None)), (al_wrap((n + 31)) >> 5), None))
}

/// `k` copies of `x` consed onto `acc`.
pub fn xa_air_ra_pa_rep(x: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_air_ra_pa_rep(x, al_wrap((k - 1)), cons(x, acc))
    }
}

/// Entry `i` of persistent array `pa`.
pub fn xa_air_ra_pa_ref(pa: Val, i: Val) -> Val {
    al_vec_ref(al_vec_ref(pa, (i >> 5)), (i & 31))
}

/// Persistent array `pa` with entry `i` set to `v`.
pub fn xa_air_ra_pa_set(pa: Val, i: Val, v: Val) -> Val {
    let c = (i >> 5);
    vec_set(pa, c, vec_set(al_vec_ref(pa, c), (i & 31), v))
}

/// Block-indexed vector of the entries `[i, n)` of persistent array `pa`.
pub fn xa_air_ra_pa_to_vec(pa: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ra_pa_to_vec(pa, al_wrap((i + 1)), n, cons(xa_air_ra_pa_ref(pa, i), acc))
    }
}

/// Precomputes per-block use, def, param and edge-copy tables before the general liveness worklist (`lim`: the vreg id
/// bound of the block-set use/def scan, 0 for maps).
pub fn xa_air_ra_liv_precompute_loop(blks: Val, i: Val, nblks: Val, lim: Val, use_acc: Val, def_acc: Val, param_acc: Val, ec_acc: Val) -> Val {
    if (i >= nblks) {
        vec![
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc))
        ]
    } else {
        let blk = al_vec_ref(blks, i);
        let minsts = blk[4];
        let ud = xa_air_ra_liv_blk_ud(minsts, lim);
        let p_iset = xa_air_ra_iset_from_list(blk[3]);
        let ec_map = xa_air_ra_liv_ec_map_loop(blk[6], None);
        xa_air_ra_liv_precompute_loop(blks, al_wrap((i + 1)), nblks, lim, cons(head(ud), use_acc), cons(tail(ud), def_acc), cons(p_iset, param_acc), cons(ec_map, ec_acc))
    }
}

/// Initial queued-block set of the liveness worklists holding the blocks of `bs`: a fixnum bitmask for at most 60
/// blocks, else a block-set word vector (xa-air-ra-bset-has).
pub fn xa_air_ra_liv_wl_init(bs: Val, nblks: Val) -> Val {
    if (nblks <= 60) {
        xa_air_ra_bm_from_list_loop(bs, 0)
    } else {
        xa_air_ra_bset_fill(bs, vec![0; (al_wrap(((nblks >> 5) + 1))) as usize])
    }
}

/// Enqueues the predecessor entries `pv[base + k]` (`k` in [k, e)) not already in the queued-block set `in-wl`; returns
/// `(cons q in-wl)`.
pub fn xa_air_ra_liv_q_push_pv(pv: Val, base: Val, k: Val, e: Val, q: Val, in_wl: Val) -> Val {
    if (k >= e) {
        cons(q, in_wl)
    } else {
        let b = al_vec_ref(pv, al_wrap((base + k)));
        if al_truthy(&(xa_air_ra_bset_has(in_wl, b))) {
            xa_air_ra_liv_q_push_pv(pv, base, al_wrap((k + 1)), e, q, in_wl)
        } else {
            xa_air_ra_liv_q_push_pv(pv, base, al_wrap((k + 1)), e, xa_air_ra_q_push(b, q), xa_air_ra_bset_add(in_wl, b))
        }
    }
}

/// Evaluates `live-out(B) = U_{S in succs(B)} ((live-in(S) \ params(S)) U ec-srcs(B->S))` on sorted integer sets
/// (`live-in`: a persistent array, xa-air-ra-pa-ref).
pub fn xa_air_ra_liv_compute_out(succs: Val, nblks: Val, live_in: Val, param_vec: Val, ec_map: Val, acc: Val) -> Val {
    if succs.is_none() {
        acc
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < nblks)) {
            let s_in = xa_air_ra_pa_ref(live_in, s);
            let ec_srcs = xa_air_ra_alist_get_int(s, ec_map);
            let acc1 = if s_in.is_none() {
                acc
            } else {
                xa_air_ra_iset_union_diff(acc, s_in, al_vec_ref(param_vec, s))
            };
            xa_air_ra_liv_compute_out(tail(succs), nblks, live_in, param_vec, ec_map, (if ec_srcs.is_none() { acc1 } else { xa_air_ra_iset_union(acc1, ec_srcs) }))
        } else {
            xa_air_ra_liv_compute_out(tail(succs), nblks, live_in, param_vec, ec_map, acc)
        }
    }
}

/// Backward chaotic worklist computing sorted-set `live-in`/`live-out` fixpoints (persistent arrays) with an iteration
/// cap against DoS; predecessors come from the table `pv`, queued blocks are the block set `in-wl`.
pub fn xa_air_ra_liv_wl_loop(q: Val, in_wl: Val, blks: Val, nblks: Val, use_vec: Val, def_vec: Val, param_vec: Val, ec_vec: Val, pv: Val, live_in: Val, live_out: Val, iters: Val, max_iters: Val) -> Val {
    if al_truthy(&(xa_air_ra_q_empty_p(q))) {
        vec![live_in, live_out, iters, None]
    } else if ((max_iters > 0) && (iters >= max_iters)) {
        vec![live_in, live_out, iters, true]
    } else {
        let pop = xa_air_ra_q_pop(q);
        let bid = head(pop);
        let q1 = tail(pop);
        let in_wl1 = xa_air_ra_bset_del(in_wl, bid);
        let blk = al_vec_ref(blks, bid);
        let new_out = xa_air_ra_liv_compute_out(blk[5], nblks, live_in, param_vec, al_vec_ref(ec_vec, bid), None);
        let old_in = xa_air_ra_pa_ref(live_in, bid);
        let old_out = xa_air_ra_pa_ref(live_out, bid);
        let out_same = xa_air_ra_iset_eq_p(old_out, new_out);
        let keep_in = (if al_truthy(&(out_same)) { (!old_in.is_none()) } else { None });
        let new_in = if al_truthy(&(keep_in)) {
            old_in
        } else {
            xa_air_ra_iset_union_diff(al_vec_ref(use_vec, bid), new_out, al_vec_ref(def_vec, bid))
        };
        let live_out1 = (if al_truthy(&(out_same)) { live_out } else { xa_air_ra_pa_set(live_out, bid, new_out) });
        if (al_truthy(&(keep_in)) || al_truthy(&(xa_air_ra_iset_eq_p(old_in, new_in)))) {
            xa_air_ra_liv_wl_loop(q1, in_wl1, blks, nblks, use_vec, def_vec, param_vec, ec_vec, pv, live_in, live_out1, al_wrap((iters + 1)), max_iters)
        } else {
            let pr = xa_air_ra_liv_q_push_pv(pv, al_wrap((2 * nblks)), xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), q1, in_wl1);
            xa_air_ra_liv_wl_loop(head(pr), tail(pr), blks, nblks, use_vec, def_vec, param_vec, ec_vec, pv, xa_air_ra_pa_set(live_in, bid, new_in), live_out1, al_wrap((iters + 1)), max_iters)
        }
    }
}

/// Accumulates upward-exposed uses into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
pub fn xa_air_ra_liv_bm_scan_uses(opnds: Val, def_bm: Val, use_bm: Val) -> Val {
    if opnds.is_none() {
        use_bm
    } else if (use_bm < 0) {
        -1
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= 60)) {
            -1
        } else {
            let bit = al_wrap((1 << (v & 63)));
            if ((def_bm & bit) == 0) {
                xa_air_ra_liv_bm_scan_uses(tail(opnds), def_bm, (use_bm | bit))
            } else {
                xa_air_ra_liv_bm_scan_uses(tail(opnds), def_bm, use_bm)
            }
        }
    }
}

/// Accumulates block definitions into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
pub fn xa_air_ra_liv_bm_scan_defs(opnds: Val, def_bm: Val) -> Val {
    if opnds.is_none() {
        def_bm
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= 60)) {
            -1
        } else {
            xa_air_ra_liv_bm_scan_defs(tail(opnds), (def_bm | al_wrap((1 << (v & 63)))))
        }
    }
}

/// Scans one block's instructions into `(use-bm def-bm has-arena)` bitmasks, returning `nil` if any vreg ID >= 60.
pub fn xa_air_ra_liv_bm_blk_ud_insts(minsts: Val, i: Val, n: Val, use_bm: Val, def_bm: Val, has_a: Val) -> Val {
    if (i >= n) {
        vec![use_bm, def_bm, has_a]
    } else {
        let mi = al_vec_ref(minsts, i);
        let ha = (if al_truthy(&(has_a)) { has_a } else { (!((mi[4] & 16) == 0)) });
        let ubm = xa_air_ra_liv_bm_scan_uses(mi[1], def_bm, use_bm);
        if (ubm < 0) {
            None
        } else {
            let dbm = xa_air_ra_liv_bm_scan_defs(mi[2], def_bm);
            if (dbm < 0) {
                None
            } else {
                xa_air_ra_liv_bm_blk_ud_insts(minsts, al_wrap((i + 1)), n, ubm, dbm, ha)
            }
        }
    }
}

/// Encodes outgoing edge-copy source vregs into a 60-bit bitmask for the fast liveness path.
pub fn xa_air_ra_liv_bm_ec_srcs(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let v = tail(head(pairs));
        if ((!numberp(v)) || (v < 0) || (v >= 60)) {
            -1
        } else {
            xa_air_ra_liv_bm_ec_srcs(tail(pairs), (acc | al_wrap((1 << (v & 63)))))
        }
    }
}

/// Builds a per-successor association list of edge-copy source bitmasks (`(vec)` when the block has no edge copies),
/// returning `nil` if fallback to general sets is needed.
pub fn xa_air_ra_liv_bm_ec_map_loop(ecs: Val, ec_map: Val) -> Val {
    if ecs.is_none() {
        if ec_map.is_none() {
            vec![]
        } else {
            ec_map
        }
    } else {
        let e = head(ecs);
        let sbid = nth(0, e);
        let srcs = xa_air_ra_liv_bm_ec_srcs(nth(1, e), 0);
        if (srcs < 0) {
            None
        } else {
            let prev = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(sbid, ec_map) });
            let merged = (if prev.is_none() { srcs } else { (prev | srcs) });
            xa_air_ra_liv_bm_ec_map_loop(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, (if vecp(ec_map) { None } else { ec_map }), None))
        }
    }
}

/// Precomputes bitmask use/def/param/edge-copy tables and arena presence for small-vreg functions; returns
/// `(use-vec def-vec param-vec ec-vec has-arena)` or nil when an id needs the general solver.
pub fn xa_air_ra_liv_bm_precompute_loop(blks: Val, i: Val, nblks: Val, use_acc: Val, def_acc: Val, param_acc: Val, ec_acc: Val, has_a: Val) -> Val {
    if (i >= nblks) {
        vec![
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    } else {
        let blk = al_vec_ref(blks, i);
        let minsts = blk[4];
        let ud = xa_air_ra_liv_bm_blk_ud_insts(minsts, 0, minsts.len(), 0, 0, has_a);
        if ud.is_none() {
            None
        } else {
            let p_bm = xa_air_ra_bm_from_list_loop(blk[3], 0);
            if (p_bm < 0) {
                None
            } else {
                let ec_map = xa_air_ra_liv_bm_ec_map_loop(blk[6], None);
                if ec_map.is_none() {
                    None
                } else {
                    xa_air_ra_liv_bm_precompute_loop(blks, al_wrap((i + 1)), nblks, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))
                }
            }
        }
    }
}

/// Initial bitmask-solver state: `2W*n + n + W` zeros with the queued flags of `bs` set when `wl` is -1.
// local
// !unique: -> !i64-vec
fn xa_air_ra_liv_st_new(bs: Val, wl: Val, w: Val, n: Val) -> Vec<i64> {
    let st: Vec<i64> = vec![0; (al_wrap((al_wrap((al_wrap((al_wrap((2 * w)) * n)) + n)) + w))) as usize]; // !unique
    if (wl < 0) {
        xa_air_ra_liv_st_flags(bs, al_wrap((al_wrap((2 * w)) * n)), st)
    } else {
        st
    }
}

/// Sets the queued flags (base slot `base`) of the blocks of `bs`.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_st_flags(bs: Val, base: Val, st: Vec<i64>) -> Vec<i64> {
    if bs.is_none() {
        st
    } else {
        xa_air_ra_liv_st_flags(tail(bs), base, i64_vec_set(st, al_wrap((base + head(bs))), 1))
    }
}

/// Initial queued set `wl` of a bitmask solver: the fixnum mask of `bs` for at most 60 blocks, else -1 (flags in `st`).
pub fn xa_air_ra_liv_st_wl(bs: Val, nblks: Val) -> Val {
    if (nblks <= 60) {
        let b0 = xa_air_ra_bm_from_list_loop(bs, 0);
        if (b0 < 0) {
            -1
        } else {
            b0
        }
    } else {
        -1
    }
}

/// 60-bit live-out of a block: ORs `(live-in(S) & ~params(S)) | ec-srcs(B->S)` over its successors `succs` into the
/// scratch slot `st[3n]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bm_out(succs: Val, n: Val, param_vec: Val, ec_map: Val, acc: Val, st: Vec<i64>) -> Vec<i64> {
    if succs.is_none() {
        i64_vec_set(st, al_wrap((3 * n)), acc)
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < n)) {
            let ec0 = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(s, ec_map) });
            let edge_live = (xa_air_ra_bm_andnot(al_vec_ref(st, s), al_vec_ref(param_vec, s)) | (if ec0.is_none() { 0 } else { ec0 }));
            xa_air_ra_liv_bm_out(tail(succs), n, param_vec, ec_map, (acc | edge_live), st)
        } else {
            xa_air_ra_liv_bm_out(tail(succs), n, param_vec, ec_map, acc, st)
        }
    }
}

/// 60-bit worklist (see the section comment): one state read per successor and at most two writes per work item.
// local
// !unique: st: !i64-vec
fn xa_air_ra_liv_bm_wl_loop(q: Val, wl: Val, k: Val, e: Val, blks: Val, n: Val, use_vec: Val, def_vec: Val, param_vec: Val, ec_vec: Val, pv: Val, st: Vec<i64>, iters: Val, max_iters: Val) -> Val {
    if (k < e) {
        let b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)));
        if (wl >= 0) {
            let bit = al_wrap((1 << (b & 63)));
            if ((wl & bit) == 0) {
                xa_air_ra_liv_bm_wl_loop(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            } else {
                xa_air_ra_liv_bm_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            }
        } else if (al_vec_ref(st, al_wrap((al_wrap((2 * n)) + b))) == 0) {
            xa_air_ra_liv_bm_wl_loop(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, i64_vec_set(st, al_wrap((al_wrap((2 * n)) + b)), 1), iters, max_iters)
        } else {
            xa_air_ra_liv_bm_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
        }
    } else if al_truthy(&(xa_air_ra_q_empty_p(q))) {
        vec![st, iters, None]
    } else if ((max_iters > 0) && (iters >= max_iters)) {
        vec![st, iters, true]
    } else {
        let pop = xa_air_ra_q_pop(q);
        let bid = head(pop);
        let q1 = tail(pop);
        let st1: Vec<i64> = (if (wl < 0) { i64_vec_set(st, al_wrap((al_wrap((2 * n)) + bid)), 0) } else { st }); // !unique
        let st2: Vec<i64> = xa_air_ra_liv_bm_out((al_vec_ref(blks, bid))[5], n, param_vec, al_vec_ref(ec_vec, bid), 0, st1); // !unique
        let new_out = al_vec_ref(st2, al_wrap((3 * n)));
        let new_in = (al_vec_ref(use_vec, bid) | xa_air_ra_bm_andnot(new_out, al_vec_ref(def_vec, bid)));
        let same_in = (new_in == al_vec_ref(st2, bid));
        let st3: Vec<i64> = if (al_truthy(&(same_in)) && (new_out == al_vec_ref(st2, al_wrap((n + bid))))) {
            st2
        } else {
            i64_vec_set(i64_vec_set(st2, bid, new_in), al_wrap((n + bid)), new_out)
        }; // !unique
        let wl1 = (if (wl < 0) { wl } else { xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))) });
        if al_truthy(&(same_in)) {
            xa_air_ra_liv_bm_wl_loop(q1, wl1, 0, 0, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st3, al_wrap((iters + 1)), max_iters)
        } else {
            xa_air_ra_liv_bm_wl_loop(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st3, al_wrap((iters + 1)), max_iters)
        }
    }
}

/// Decodes the live-in and live-out masks of blocks [i, n) of a 60-bit solver state `st` in one pass.
pub fn xa_air_ra_liv_bm_decode(i: Val, n: Val, st: Val, ins: Val, outs: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(ins)), xa_air_list_to_vec(reverse(outs)))
    } else {
        xa_air_ra_liv_bm_decode(al_wrap((i + 1)), n, st, cons(xa_air_ra_bm_to_list(al_vec_ref(st, i)), ins), cons(xa_air_ra_bm_to_list(al_vec_ref(st, al_wrap((n + i)))), outs))
    }
}

/// General unbounded-vreg backward liveness solver using sorted integer sets and a bounded FIFO worklist.
pub fn xa_air_ra_liveness_general(mfn: Val, order: Val, max_iters: Val) -> Val {
    let blks = mfn[3];
    let nblks = blks.len();
    let vregs = mfn[2];
    let nv = vregs.len();
    let lim = if ((nv <= 1024) && al_truthy(&(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, nv)))) {
        nv
    } else {
        0
    };
    let pre = xa_air_ra_liv_precompute_loop(blks, 0, nblks, lim, None, None, None, None);
    let init_front = reverse(order);
    let eff_max = (if (numberp(max_iters) && (max_iters > 0)) { max_iters } else { al_wrap((nblks * 32)) });
    let res = xa_air_ra_liv_wl_loop(cons(init_front, None), xa_air_ra_liv_wl_init(init_front, nblks), blks, nblks, nth(0, pre), nth(1, pre), nth(2, pre), nth(3, pre), xa_air_ra_liv_preds_pv(blks, nblks), xa_air_ra_pa_new(nblks), xa_air_ra_pa_new(nblks), 0, eff_max);
    vec![
        xa_air_ra_pa_to_vec(nth(0, res), 0, nblks, None),
        xa_air_ra_pa_to_vec(nth(1, res), 0, nblks, None),
        nth(2, res),
        nth(3, res),
        true
    ]
}

/// Checks whether all vregs carry valid IDs in `0..lim-1` so a fixed-width bitmask liveness solver applies.
pub fn xa_air_ra_liv_vregs_lim_ok_p(vregs: Val, i: Val, n: Val, lim: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let vid = (al_vec_ref(vregs, i))[0];
        if (numberp(vid) && (vid >= 0) && (vid < lim)) {
            xa_air_ra_liv_vregs_lim_ok_p(vregs, al_wrap((i + 1)), n, lim)
        } else {
            None
        }
    }
}

/// 2-word (120-bit) bitmask liveness helpers for functions with 61..120 vregs.
/// Scans instruction use operands into a 2-word `(lo . hi)` use bitmask, skipping vregs already defined in the block.
pub fn xa_air_ra_liv_bm2_scan_uses(opnds: Val, d0: Val, d1: Val, u0: Val, u1: Val) -> Val {
    if opnds.is_none() {
        cons(u0, u1)
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= 120)) {
            None
        } else if (v < 60) {
            let bit = al_wrap((1 << (v & 63)));
            xa_air_ra_liv_bm2_scan_uses(tail(opnds), d0, d1, (if ((d0 & bit) == 0) { (u0 | bit) } else { u0 }), u1)
        } else {
            let bit = al_wrap((1 << (al_wrap((v - 60)) & 63)));
            xa_air_ra_liv_bm2_scan_uses(tail(opnds), d0, d1, u0, (if ((d1 & bit) == 0) { (u1 | bit) } else { u1 }))
        }
    }
}

/// Scans instruction def operands into a 2-word `(lo . hi)` def bitmask.
pub fn xa_air_ra_liv_bm2_scan_defs(opnds: Val, d0: Val, d1: Val) -> Val {
    if opnds.is_none() {
        cons(d0, d1)
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= 120)) {
            None
        } else if (v < 60) {
            xa_air_ra_liv_bm2_scan_defs(tail(opnds), (d0 | al_wrap((1 << (v & 63)))), d1)
        } else {
            xa_air_ra_liv_bm2_scan_defs(tail(opnds), d0, (d1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))))
        }
    }
}

/// Computes 2-word `(use-pair def-pair has-arena)` for one block's instructions.
pub fn xa_air_ra_liv_bm2_blk_ud(minsts: Val, i: Val, n: Val, u0: Val, u1: Val, d0: Val, d1: Val, has_a: Val) -> Val {
    if (i >= n) {
        vec![cons(u0, u1), cons(d0, d1), has_a]
    } else {
        let mi = al_vec_ref(minsts, i);
        let ha = (if al_truthy(&(has_a)) { has_a } else { (!((mi[4] & 16) == 0)) });
        let ur = xa_air_ra_liv_bm2_scan_uses(mi[1], d0, d1, u0, u1);
        if ur.is_none() {
            None
        } else {
            let dr = xa_air_ra_liv_bm2_scan_defs(mi[2], d0, d1);
            if dr.is_none() {
                None
            } else {
                xa_air_ra_liv_bm2_blk_ud(minsts, al_wrap((i + 1)), n, head(ur), tail(ur), head(dr), tail(dr), ha)
            }
        }
    }
}

/// Encodes a list of vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
pub fn xa_air_ra_bm2_from_list(xs: Val, w0: Val, w1: Val) -> Val {
    if xs.is_none() {
        cons(w0, w1)
    } else {
        let v = head(xs);
        if ((!numberp(v)) || (v < 0) || (v >= 120)) {
            None
        } else if (v < 60) {
            xa_air_ra_bm2_from_list(tail(xs), (w0 | al_wrap((1 << (v & 63)))), w1)
        } else {
            xa_air_ra_bm2_from_list(tail(xs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))))
        }
    }
}

/// Encodes edge-copy source vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
pub fn xa_air_ra_liv_bm2_ec_srcs(pairs: Val, w0: Val, w1: Val) -> Val {
    if pairs.is_none() {
        cons(w0, w1)
    } else {
        let v = tail(head(pairs));
        if ((!numberp(v)) || (v < 0) || (v >= 120)) {
            None
        } else if (v < 60) {
            xa_air_ra_liv_bm2_ec_srcs(tail(pairs), (w0 | al_wrap((1 << (v & 63)))), w1)
        } else {
            xa_air_ra_liv_bm2_ec_srcs(tail(pairs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))))
        }
    }
}

/// Builds a per-successor assoc list of 2-word edge-copy source bitmasks, or nil if out-of-range.
pub fn xa_air_ra_liv_bm2_ec_map(ecs: Val, ec_map: Val) -> Val {
    if ecs.is_none() {
        if ec_map.is_none() {
            vec![]
        } else {
            ec_map
        }
    } else {
        let e = head(ecs);
        let sbid = nth(0, e);
        let srcs = xa_air_ra_liv_bm2_ec_srcs(nth(1, e), 0, 0);
        if srcs.is_none() {
            None
        } else {
            let prev = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(sbid, ec_map) });
            let merged = (if prev.is_none() { srcs } else { cons((head(prev) | head(srcs)), (tail(prev) | tail(srcs))) });
            xa_air_ra_liv_bm2_ec_map(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, (if vecp(ec_map) { None } else { ec_map }), None))
        }
    }
}

/// Precomputes 2-word bitmask tables and arena presence across all blocks; returns
/// `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
pub fn xa_air_ra_liv_bm2_precompute(blks: Val, i: Val, nblks: Val, use_acc: Val, def_acc: Val, param_acc: Val, ec_acc: Val, has_a: Val) -> Val {
    if (i >= nblks) {
        vec![
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    } else {
        let blk = al_vec_ref(blks, i);
        let minsts = blk[4];
        let ud = xa_air_ra_liv_bm2_blk_ud(minsts, 0, minsts.len(), 0, 0, 0, 0, has_a);
        if ud.is_none() {
            None
        } else {
            let p_bm = xa_air_ra_bm2_from_list(blk[3], 0, 0);
            if p_bm.is_none() {
                None
            } else {
                let ec_map = xa_air_ra_liv_bm2_ec_map(blk[6], None);
                if ec_map.is_none() {
                    None
                } else {
                    xa_air_ra_liv_bm2_precompute(blks, al_wrap((i + 1)), nblks, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))
                }
            }
        }
    }
}

/// 120-bit live-out of a block over its successors `succs` (live-in words `st[2s]`, `st[2s+1]`) into the scratch
/// slots `st[5n]`, `st[5n+1]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bm2_out(succs: Val, n: Val, param_vec: Val, ec_map: Val, a0: Val, a1: Val, st: Vec<i64>) -> Vec<i64> {
    if succs.is_none() {
        i64_vec_set(i64_vec_set(st, al_wrap((5 * n)), a0), al_wrap((al_wrap((5 * n)) + 1)), a1)
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < n)) {
            let sp = al_vec_ref(param_vec, s);
            let ec = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(s, ec_map) });
            let e0 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((2 * s))), head(sp)) | (if ec.is_none() { 0 } else { head(ec) }));
            let e1 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((al_wrap((2 * s)) + 1))), tail(sp)) | (if ec.is_none() { 0 } else { tail(ec) }));
            xa_air_ra_liv_bm2_out(tail(succs), n, param_vec, ec_map, (a0 | e0), (a1 | e1), st)
        } else {
            xa_air_ra_liv_bm2_out(tail(succs), n, param_vec, ec_map, a0, a1, st)
        }
    }
}

/// 120-bit worklist (see the bitmask solver section comment, W = 2).
// local
// !unique: st: !i64-vec
fn xa_air_ra_liv_bm2_wl_loop(q: Val, wl: Val, k: Val, e: Val, blks: Val, n: Val, use_vec: Val, def_vec: Val, param_vec: Val, ec_vec: Val, pv: Val, st: Vec<i64>, iters: Val, max_iters: Val) -> Val {
    if (k < e) {
        let b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)));
        if (wl >= 0) {
            let bit = al_wrap((1 << (b & 63)));
            if ((wl & bit) == 0) {
                xa_air_ra_liv_bm2_wl_loop(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            } else {
                xa_air_ra_liv_bm2_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            }
        } else if (al_vec_ref(st, al_wrap((al_wrap((4 * n)) + b))) == 0) {
            xa_air_ra_liv_bm2_wl_loop(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, i64_vec_set(st, al_wrap((al_wrap((4 * n)) + b)), 1), iters, max_iters)
        } else {
            xa_air_ra_liv_bm2_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
        }
    } else if al_truthy(&(xa_air_ra_q_empty_p(q))) {
        vec![st, iters, None]
    } else if ((max_iters > 0) && (iters >= max_iters)) {
        vec![st, iters, true]
    } else {
        let pop = xa_air_ra_q_pop(q);
        let bid = head(pop);
        let q1 = tail(pop);
        let st1: Vec<i64> = (if (wl < 0) { i64_vec_set(st, al_wrap((al_wrap((4 * n)) + bid)), 0) } else { st }); // !unique
        let st2: Vec<i64> = xa_air_ra_liv_bm2_out((al_vec_ref(blks, bid))[5], n, param_vec, al_vec_ref(ec_vec, bid), 0, 0, st1); // !unique
        let no0 = al_vec_ref(st2, al_wrap((5 * n)));
        let no1 = al_vec_ref(st2, al_wrap((al_wrap((5 * n)) + 1)));
        let uv = al_vec_ref(use_vec, bid);
        let dv = al_vec_ref(def_vec, bid);
        let ni0 = (head(uv) | xa_air_ra_bm_andnot(no0, head(dv)));
        let ni1 = (tail(uv) | xa_air_ra_bm_andnot(no1, tail(dv)));
        let ib = al_wrap((2 * bid));
        let ob = al_wrap((al_wrap((2 * n)) + ib));
        let in_same = ((ni0 == al_vec_ref(st2, ib)) && (ni1 == al_vec_ref(st2, al_wrap((ib + 1)))));
        let out_same = ((no0 == al_vec_ref(st2, ob)) && (no1 == al_vec_ref(st2, al_wrap((ob + 1)))));
        let st3: Vec<i64> = if al_truthy(&(out_same)) {
            st2
        } else {
            i64_vec_set(i64_vec_set(st2, ob, no0), al_wrap((ob + 1)), no1)
        }; // !unique
        let st4: Vec<i64> = if al_truthy(&(in_same)) {
            st3
        } else {
            i64_vec_set(i64_vec_set(st3, ib, ni0), al_wrap((ib + 1)), ni1)
        }; // !unique
        let wl1 = (if (wl < 0) { wl } else { xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))) });
        if al_truthy(&(in_same)) {
            xa_air_ra_liv_bm2_wl_loop(q1, wl1, 0, 0, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)
        } else {
            xa_air_ra_liv_bm2_wl_loop(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)
        }
    }
}

/// Decodes the 2-word sets of blocks [i, n) at word base `base` of a 120-bit solver state `st` into canonical
/// ascending integer-set lists (a block vector).
pub fn xa_air_ra_liv_bm2_decode(st: Val, base: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let k = al_wrap((base + al_wrap((2 * i))));
        xa_air_ra_liv_bm2_decode(st, base, al_wrap((i + 1)), n, cons(
            reverse(
                xa_air_ra_bm_to_list_rev(
                    al_vec_ref(st, al_wrap((k + 1))),
                    60,
                    xa_air_ra_bm_to_list_rev(al_vec_ref(st, k), 0, None)
                )
            ),
            acc
        ))
    }
}

/// 4-word (240-bit) bitmask liveness helpers for functions with 121..240 vregs (zero inner loops).
/// Scans use operands into a 4-word `(vec u0 u1 u2 u3)` bitmask, skipping vregs already defined in the block.
pub fn xa_air_ra_liv_bm4_scan_uses(opnds: Val, d0: Val, d1: Val, d2: Val, d3: Val, u0: Val, u1: Val, u2: Val, u3: Val) -> Val {
    if opnds.is_none() {
        vec![u0, u1, u2, u3]
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= 240)) {
            None
        } else if (v < 120) {
            if (v < 60) {
                let bit = al_wrap((1 << (v & 63)));
                xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, (if ((d0 & bit) == 0) { (u0 | bit) } else { u0 }), u1, u2, u3)
            } else {
                let bit = al_wrap((1 << (al_wrap((v - 60)) & 63)));
                xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, u0, (if ((d1 & bit) == 0) { (u1 | bit) } else { u1 }), u2, u3)
            }
        } else if (v < 180) {
            let bit = al_wrap((1 << (al_wrap((v - 120)) & 63)));
            xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, u0, u1, (if ((d2 & bit) == 0) { (u2 | bit) } else { u2 }), u3)
        } else {
            let bit = al_wrap((1 << (al_wrap((v - 180)) & 63)));
            xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, u0, u1, u2, (if ((d3 & bit) == 0) { (u3 | bit) } else { u3 }))
        }
    }
}

/// Scans def operands into a 4-word `(vec d0 d1 d2 d3)` bitmask.
pub fn xa_air_ra_liv_bm4_scan_defs(opnds: Val, d0: Val, d1: Val, d2: Val, d3: Val) -> Val {
    if opnds.is_none() {
        vec![d0, d1, d2, d3]
    } else {
        let v = head(opnds)[1];
        if ((!numberp(v)) || (v < 0) || (v >= 240)) {
            None
        } else if (v < 120) {
            if (v < 60) {
                xa_air_ra_liv_bm4_scan_defs(tail(opnds), (d0 | al_wrap((1 << (v & 63)))), d1, d2, d3)
            } else {
                xa_air_ra_liv_bm4_scan_defs(tail(opnds), d0, (d1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))), d2, d3)
            }
        } else if (v < 180) {
            xa_air_ra_liv_bm4_scan_defs(tail(opnds), d0, d1, (d2 | al_wrap((1 << (al_wrap((v - 120)) & 63)))), d3)
        } else {
            xa_air_ra_liv_bm4_scan_defs(tail(opnds), d0, d1, d2, (d3 | al_wrap((1 << (al_wrap((v - 180)) & 63)))))
        }
    }
}

/// Computes 4-word `(use-vec def-vec has-arena)` for one block's instructions.
pub fn xa_air_ra_liv_bm4_blk_ud(minsts: Val, i: Val, n: Val, u0: Val, u1: Val, u2: Val, u3: Val, d0: Val, d1: Val, d2: Val, d3: Val, has_a: Val) -> Val {
    if (i >= n) {
        vec![vec![u0, u1, u2, u3], vec![d0, d1, d2, d3], has_a]
    } else {
        let mi = al_vec_ref(minsts, i);
        let ha = (if al_truthy(&(has_a)) { has_a } else { (!((mi[4] & 16) == 0)) });
        let ur = xa_air_ra_liv_bm4_scan_uses(mi[1], d0, d1, d2, d3, u0, u1, u2, u3);
        if ur.is_none() {
            None
        } else {
            let dr = xa_air_ra_liv_bm4_scan_defs(mi[2], d0, d1, d2, d3);
            if dr.is_none() {
                None
            } else {
                xa_air_ra_liv_bm4_blk_ud(minsts, al_wrap((i + 1)), n, ur[0], ur[1], ur[2], ur[3], dr[0], dr[1], dr[2], dr[3], ha)
            }
        }
    }
}

/// Encodes integer IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
pub fn xa_air_ra_bm4_from_list(xs: Val, w0: Val, w1: Val, w2: Val, w3: Val) -> Val {
    if xs.is_none() {
        vec![w0, w1, w2, w3]
    } else {
        let v = head(xs);
        if ((!numberp(v)) || (v < 0) || (v >= 240)) {
            None
        } else if (v < 120) {
            if (v < 60) {
                xa_air_ra_bm4_from_list(tail(xs), (w0 | al_wrap((1 << (v & 63)))), w1, w2, w3)
            } else {
                xa_air_ra_bm4_from_list(tail(xs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))), w2, w3)
            }
        } else if (v < 180) {
            xa_air_ra_bm4_from_list(tail(xs), w0, w1, (w2 | al_wrap((1 << (al_wrap((v - 120)) & 63)))), w3)
        } else {
            xa_air_ra_bm4_from_list(tail(xs), w0, w1, w2, (w3 | al_wrap((1 << (al_wrap((v - 180)) & 63)))))
        }
    }
}

/// Encodes edge-copy source vreg IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
pub fn xa_air_ra_liv_bm4_ec_srcs(pairs: Val, w0: Val, w1: Val, w2: Val, w3: Val) -> Val {
    if pairs.is_none() {
        vec![w0, w1, w2, w3]
    } else {
        let v = tail(head(pairs));
        if ((!numberp(v)) || (v < 0) || (v >= 240)) {
            None
        } else if (v < 120) {
            if (v < 60) {
                xa_air_ra_liv_bm4_ec_srcs(tail(pairs), (w0 | al_wrap((1 << (v & 63)))), w1, w2, w3)
            } else {
                xa_air_ra_liv_bm4_ec_srcs(tail(pairs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))), w2, w3)
            }
        } else if (v < 180) {
            xa_air_ra_liv_bm4_ec_srcs(tail(pairs), w0, w1, (w2 | al_wrap((1 << (al_wrap((v - 120)) & 63)))), w3)
        } else {
            xa_air_ra_liv_bm4_ec_srcs(tail(pairs), w0, w1, w2, (w3 | al_wrap((1 << (al_wrap((v - 180)) & 63)))))
        }
    }
}

/// Builds a per-successor assoc list of 4-word edge-copy source bitmasks, or nil if out-of-range.
pub fn xa_air_ra_liv_bm4_ec_map(ecs: Val, ec_map: Val) -> Val {
    if ecs.is_none() {
        if ec_map.is_none() {
            vec![]
        } else {
            ec_map
        }
    } else {
        let e = head(ecs);
        let sbid = nth(0, e);
        let srcs = xa_air_ra_liv_bm4_ec_srcs(nth(1, e), 0, 0, 0, 0);
        if srcs.is_none() {
            None
        } else {
            let prev = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(sbid, ec_map) });
            let merged = if prev.is_none() {
                srcs
            } else {
                vec![(prev[0] | srcs[0]), (prev[1] | srcs[1]), (prev[2] | srcs[2]), (prev[3] | srcs[3])]
            };
            xa_air_ra_liv_bm4_ec_map(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, (if vecp(ec_map) { None } else { ec_map }), None))
        }
    }
}

/// Precomputes 4-word bitmask tables and arena presence across all blocks; returns
/// `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
pub fn xa_air_ra_liv_bm4_precompute(blks: Val, i: Val, nblks: Val, use_acc: Val, def_acc: Val, param_acc: Val, ec_acc: Val, has_a: Val) -> Val {
    if (i >= nblks) {
        vec![
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    } else {
        let blk = al_vec_ref(blks, i);
        let minsts = blk[4];
        let ud = xa_air_ra_liv_bm4_blk_ud(minsts, 0, minsts.len(), 0, 0, 0, 0, 0, 0, 0, 0, has_a);
        if ud.is_none() {
            None
        } else {
            let p_bm = xa_air_ra_bm4_from_list(blk[3], 0, 0, 0, 0);
            if p_bm.is_none() {
                None
            } else {
                let ec_map = xa_air_ra_liv_bm4_ec_map(blk[6], None);
                if ec_map.is_none() {
                    None
                } else {
                    xa_air_ra_liv_bm4_precompute(blks, al_wrap((i + 1)), nblks, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))
                }
            }
        }
    }
}

/// 240-bit live-out of a block over its successors `succs` (live-in words `st[4s..4s+3]`) into the scratch slots
/// `st[9n..9n+3]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bm4_out(succs: Val, n: Val, param_vec: Val, ec_map: Val, a0: Val, a1: Val, a2: Val, a3: Val, st: Vec<i64>) -> Vec<i64> {
    if succs.is_none() {
        let x = al_wrap((9 * n));
        i64_vec_set(
            i64_vec_set(i64_vec_set(i64_vec_set(st, x, a0), al_wrap((x + 1)), a1), al_wrap((x + 2)), a2),
            al_wrap((x + 3)),
            a3
        )
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < n)) {
            let sp = al_vec_ref(param_vec, s);
            let ec = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(s, ec_map) });
            let b = al_wrap((4 * s));
            let e0 = (xa_air_ra_bm_andnot(al_vec_ref(st, b), sp[0]) | (if ec.is_none() { 0 } else { ec[0] }));
            let e1 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((b + 1))), sp[1]) | (if ec.is_none() { 0 } else { ec[1] }));
            let e2 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((b + 2))), sp[2]) | (if ec.is_none() { 0 } else { ec[2] }));
            let e3 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((b + 3))), sp[3]) | (if ec.is_none() { 0 } else { ec[3] }));
            xa_air_ra_liv_bm4_out(tail(succs), n, param_vec, ec_map, (a0 | e0), (a1 | e1), (a2 | e2), (a3 | e3), st)
        } else {
            xa_air_ra_liv_bm4_out(tail(succs), n, param_vec, ec_map, a0, a1, a2, a3, st)
        }
    }
}

/// 240-bit worklist (see the bitmask solver section comment, W = 4).
// local
// !unique: st: !i64-vec
fn xa_air_ra_liv_bm4_wl_loop(q: Val, wl: Val, k: Val, e: Val, blks: Val, n: Val, use_vec: Val, def_vec: Val, param_vec: Val, ec_vec: Val, pv: Val, st: Vec<i64>, iters: Val, max_iters: Val) -> Val {
    if (k < e) {
        let b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)));
        if (wl >= 0) {
            let bit = al_wrap((1 << (b & 63)));
            if ((wl & bit) == 0) {
                xa_air_ra_liv_bm4_wl_loop(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            } else {
                xa_air_ra_liv_bm4_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            }
        } else if (al_vec_ref(st, al_wrap((al_wrap((8 * n)) + b))) == 0) {
            xa_air_ra_liv_bm4_wl_loop(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, i64_vec_set(st, al_wrap((al_wrap((8 * n)) + b)), 1), iters, max_iters)
        } else {
            xa_air_ra_liv_bm4_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
        }
    } else if al_truthy(&(xa_air_ra_q_empty_p(q))) {
        vec![st, iters, None]
    } else if ((max_iters > 0) && (iters >= max_iters)) {
        vec![st, iters, true]
    } else {
        let pop = xa_air_ra_q_pop(q);
        let bid = head(pop);
        let q1 = tail(pop);
        let st1: Vec<i64> = (if (wl < 0) { i64_vec_set(st, al_wrap((al_wrap((8 * n)) + bid)), 0) } else { st }); // !unique
        let st2: Vec<i64> = xa_air_ra_liv_bm4_out((al_vec_ref(blks, bid))[5], n, param_vec, al_vec_ref(ec_vec, bid), 0, 0, 0, 0, st1); // !unique
        let x = al_wrap((9 * n));
        let no0 = al_vec_ref(st2, x);
        let no1 = al_vec_ref(st2, al_wrap((x + 1)));
        let no2 = al_vec_ref(st2, al_wrap((x + 2)));
        let no3 = al_vec_ref(st2, al_wrap((x + 3)));
        let uv = al_vec_ref(use_vec, bid);
        let dv = al_vec_ref(def_vec, bid);
        let ni0 = (uv[0] | xa_air_ra_bm_andnot(no0, dv[0]));
        let ni1 = (uv[1] | xa_air_ra_bm_andnot(no1, dv[1]));
        let ni2 = (uv[2] | xa_air_ra_bm_andnot(no2, dv[2]));
        let ni3 = (uv[3] | xa_air_ra_bm_andnot(no3, dv[3]));
        let ib = al_wrap((4 * bid));
        let ob = al_wrap((al_wrap((4 * n)) + ib));
        let in_same = (
            (ni0 == al_vec_ref(st2, ib)) &&
            (
                (ni1 == al_vec_ref(st2, al_wrap((ib + 1)))) &&
                ((ni2 == al_vec_ref(st2, al_wrap((ib + 2)))) && (ni3 == al_vec_ref(st2, al_wrap((ib + 3)))))
            )
        );
        let out_same = (
            (no0 == al_vec_ref(st2, ob)) &&
            (
                (no1 == al_vec_ref(st2, al_wrap((ob + 1)))) &&
                ((no2 == al_vec_ref(st2, al_wrap((ob + 2)))) && (no3 == al_vec_ref(st2, al_wrap((ob + 3)))))
            )
        );
        let st3: Vec<i64> = if al_truthy(&(out_same)) {
            st2
        } else {
            i64_vec_set(
                i64_vec_set(i64_vec_set(i64_vec_set(st2, ob, no0), al_wrap((ob + 1)), no1), al_wrap((ob + 2)), no2),
                al_wrap((ob + 3)),
                no3
            )
        }; // !unique
        let st4: Vec<i64> = if al_truthy(&(in_same)) {
            st3
        } else {
            i64_vec_set(
                i64_vec_set(i64_vec_set(i64_vec_set(st3, ib, ni0), al_wrap((ib + 1)), ni1), al_wrap((ib + 2)), ni2),
                al_wrap((ib + 3)),
                ni3
            )
        }; // !unique
        let wl1 = (if (wl < 0) { wl } else { xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))) });
        if al_truthy(&(in_same)) {
            xa_air_ra_liv_bm4_wl_loop(q1, wl1, 0, 0, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)
        } else {
            xa_air_ra_liv_bm4_wl_loop(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)
        }
    }
}

/// Decodes the 4-word sets of blocks [i, n) at word base `base` of a 240-bit solver state `st` into canonical
/// ascending integer-set lists (a block vector).
pub fn xa_air_ra_liv_bm4_decode(st: Val, base: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let k = al_wrap((base + al_wrap((4 * i))));
        xa_air_ra_liv_bm4_decode(st, base, al_wrap((i + 1)), n, cons(
            reverse(
                xa_air_ra_bm_to_list_rev(
                    al_vec_ref(st, al_wrap((k + 3))),
                    180,
                    xa_air_ra_bm_to_list_rev(
                        al_vec_ref(st, al_wrap((k + 2))),
                        120,
                        xa_air_ra_bm_to_list_rev(
                            al_vec_ref(st, al_wrap((k + 1))),
                            60,
                            xa_air_ra_bm_to_list_rev(al_vec_ref(st, k), 0, None)
                        )
                    )
                )
            ),
            acc
        ))
    }
}

/// General-solver liveness of `mfn` reporting the arena presence `has-a` found by a bitmask precompute (the fallback of
/// the bitmask solvers for functions whose state vector would exceed the in-place size cap).
pub fn xa_air_ra_liveness_general_ha(mfn: Val, order: Val, max_iters: Val, has_a: Val) -> Val {
    let g = xa_air_ra_liveness_general(mfn, order, max_iters);
    vec![nth(0, g), nth(1, g), nth(2, g), nth(3, g), has_a]
}

/// Stage-0 macro expanding one fixed-width (W = 2/4 words) bitmask liveness branch with zero indirection.
// macro
pub fn xa_air_ra_liv_bm_dispatch(w: Val, max_blks: Val, pre_fn: Val, wl_fn: Val, dec_fn: Val) -> Val {
    let pre = sym("pre#");
    let front = sym("front#");
    let wl = sym("wl#");
    let eff = sym("eff#");
    let res = sym("res#");
    let st = sym("st#");
    vec![sym("let"), vec![vec![pre, vec![pre_fn, sym("blks"), 0, sym("nblks"), None, None, None, None, None]]], vec![sym("cond"), vec![vec![sym("null"), pre], vec![sym("xa-air-ra-liveness-general"), sym("mfn"), sym("order"), sym("max-iters")]], vec![vec![sym("fx>"), sym("nblks"), max_blks], vec![sym("xa-air-ra-liveness-general-ha"), sym("mfn"), sym("order"), sym("max-iters"), vec![sym("nth"), 4, pre]]], vec![true, vec![sym("let*"), vec![vec![front, vec![sym("reverse"), sym("order")]], vec![wl, vec![sym("xa-air-ra-liv-st-wl"), front, sym("nblks")]], vec![eff, vec![sym("if"), vec![sym("and"), vec![sym("numberp"), sym("max-iters")], vec![sym("fx>"), sym("max-iters"), 0]], sym("max-iters"), vec![sym("fx*"), sym("nblks"), 32]]], vec![res, vec![wl_fn, vec![sym("cons"), front, None], wl, 0, 0, sym("blks"), sym("nblks"), vec![sym("nth"), 0, pre], vec![sym("nth"), 1, pre], vec![sym("nth"), 2, pre], vec![sym("nth"), 3, pre], vec![sym("xa-air-ra-liv-preds-pv"), sym("blks"), sym("nblks")], vec![sym("xa-air-ra-liv-st-new"), front, wl, w, sym("nblks")], 0, eff]], vec![st, vec![sym("nth"), 0, res]]], vec![sym("list"), vec![dec_fn, st, 0, 0, sym("nblks"), None], vec![dec_fn, st, vec![sym("fx*"), w, sym("nblks")], 0, sym("nblks"), None], vec![sym("nth"), 1, res], vec![sym("nth"), 2, res], vec![sym("nth"), 4, pre]]]]]]
}

/// Sets bit `v` in `(nw+1)`-word `!i64-vec` `bv` (slot `nw` marks out-of-range); returns updated `bv`.
// local
// !unique: bv: !i64-vec, -> !i64-vec
fn xa_air_ra_bmn_set(bv: Vec<i64>, v: Val, nw: i64, lim: i64) -> Vec<i64> {
    if ((!numberp(v)) || (v < 0) || (v >= lim)) {
        i64_vec_set(bv, nw, 1)
    } else {
        let w = al_wrap(al_div(v, 60));
        let b = al_wrap((v - al_wrap((w * 60))));
        i64_vec_set(bv, w, (al_vec_ref(bv, w) | al_wrap((1 << (b & 63)))))
    }
}

/// Fused single-function `!i64-vec` block use/def scanner (keeps both `uv` and `dv` uniquely owned without borrows).
// local
// !unique: uv: !i64-vec, dv: !i64-vec
fn xa_air_ra_liv_bmn_blk_ud(minsts: Val, i: i64, n: i64, nw: i64, lim: i64, uops: Val, dops: Val, uv: Vec<i64>, dv: Vec<i64>, has_a: Val) -> Val {
    if pairp(uops) {
        let v = head(uops)[1];
        if ((!numberp(v)) || (v < 0) || (v >= lim)) {
            xa_air_ra_liv_bmn_blk_ud(minsts, i, n, nw, lim, tail(uops), dops, i64_vec_set(uv, nw, 1), dv, has_a)
        } else {
            let w = al_wrap(al_div(v, 60));
            let bit = al_wrap((1 << (al_wrap((v - al_wrap((w * 60)))) & 63)));
            xa_air_ra_liv_bmn_blk_ud(minsts, i, n, nw, lim, tail(uops), dops, if ((al_vec_ref(dv, w) & bit) == 0) {
                i64_vec_set(uv, w, (al_vec_ref(uv, w) | bit))
            } else {
                uv
            }, dv, has_a)
        }
    } else if pairp(dops) {
        xa_air_ra_liv_bmn_blk_ud(minsts, i, n, nw, lim, None, tail(dops), uv, xa_air_ra_bmn_set(dv, head(dops)[1], nw, lim), has_a)
    } else if (i >= n) {
        if ((al_vec_ref(uv, nw) == 0) && (al_vec_ref(dv, nw) == 0)) {
            vec![uv, dv, has_a]
        } else {
            None
        }
    } else {
        let mi = al_vec_ref(minsts, i);
        xa_air_ra_liv_bmn_blk_ud(minsts, al_wrap((i + 1)), n, nw, lim, mi[1], mi[2], uv, dv, (if al_truthy(&(has_a)) { has_a } else { (!((mi[4] & 16) == 0)) }))
    }
}

/// Encodes vreg list `xs` into an `(nw+1)`-word `!i64-vec` (slot `nw` flags OOB).
// local
// !unique: bv: !i64-vec, -> !i64-vec
fn xa_air_ra_bmn_from_list(xs: Val, nw: i64, lim: i64, bv: Vec<i64>) -> Vec<i64> {
    if xs.is_none() {
        bv
    } else {
        xa_air_ra_bmn_from_list(tail(xs), nw, lim, xa_air_ra_bmn_set(bv, head(xs), nw, lim))
    }
}

/// Encodes edge-copy source vreg IDs into `(nw+1)`-word `!i64-vec` `bv` (slot `nw` flags OOB).
// local
// !unique: bv: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bmn_ec_srcs(pairs: Val, nw: i64, lim: i64, bv: Vec<i64>) -> Vec<i64> {
    if pairs.is_none() {
        bv
    } else {
        xa_air_ra_liv_bmn_ec_srcs(tail(pairs), nw, lim, xa_air_ra_bmn_set(bv, tail(head(pairs)), nw, lim))
    }
}

/// Bitwise-ORs `nw` words of `b` into `!i64-vec` `a`.
// local
// !unique: a: !i64-vec, -> !i64-vec
fn xa_air_ra_bmn_or_into(w: i64, nw: i64, a: Vec<i64>, b: Val) -> Vec<i64> {
    if (w >= nw) {
        a
    } else {
        xa_air_ra_bmn_or_into(al_wrap((w + 1)), nw, i64_vec_set(a, w, (al_vec_ref(a, w) | al_vec_ref(b, w))), b)
    }
}

/// Builds a per-successor assoc list of `nw`-word edge-copy source `i64-vec`s, or nil on out-of-range.
// local
fn xa_air_ra_liv_bmn_ec_map(ecs: Val, nw: i64, lim: i64, ec_map: Val) -> Val {
    if ecs.is_none() {
        if ec_map.is_none() {
            vec![]
        } else {
            ec_map
        }
    } else {
        let e = head(ecs);
        let sbid = nth(0, e);
        let srcs: Vec<i64> = xa_air_ra_liv_bmn_ec_srcs(nth(1, e), nw, lim, vec![0; (al_wrap((nw + 1))) as usize]); // !unique
        if (!(al_vec_ref(srcs, nw) == 0)) {
            None
        } else {
            let prev = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(sbid, ec_map) });
            let merged = (if prev.is_none() { srcs } else { xa_air_ra_bmn_or_into(0, nw, srcs, prev) });
            xa_air_ra_liv_bmn_ec_map(tail(ecs), nw, lim, xa_air_ra_alist_put_int(sbid, merged, (if vecp(ec_map) { None } else { ec_map }), None))
        }
    }
}

/// Precomputes `nw`-word bitmask tables and arena presence across all blocks.
// local
fn xa_air_ra_liv_bmn_pre(blks: Val, i: i64, nblks: i64, nw: i64, lim: i64, use_acc: Val, def_acc: Val, param_acc: Val, ec_acc: Val, has_a: Val) -> Val {
    if (i >= nblks) {
        vec![
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    } else {
        let blk = al_vec_ref(blks, i);
        let minsts = blk[4];
        let ud = xa_air_ra_liv_bmn_blk_ud(minsts, 0, minsts.len(), nw, lim, None, None, vec![0; (al_wrap((nw + 1))) as usize], vec![0; (al_wrap((nw + 1))) as usize], has_a);
        if ud.is_none() {
            None
        } else {
            let p_bm = xa_air_ra_bmn_from_list(blk[3], nw, lim, vec![0; (al_wrap((nw + 1))) as usize]);
            if (!(al_vec_ref(p_bm, nw) == 0)) {
                None
            } else {
                let ec_map = xa_air_ra_liv_bmn_ec_map(blk[6], nw, lim, None);
                if ec_map.is_none() {
                    None
                } else {
                    xa_air_ra_liv_bmn_pre(blks, al_wrap((i + 1)), nblks, nw, lim, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))
                }
            }
        }
    }
}

/// Zeros `nw` scratch words starting at `scr` in `!i64-vec` `st`.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bmn_zero(j: i64, nw: i64, scr: i64, st: Vec<i64>) -> Vec<i64> {
    if (j >= nw) {
        st
    } else {
        xa_air_ra_liv_bmn_zero(al_wrap((j + 1)), nw, scr, i64_vec_set(st, al_wrap((scr + j)), 0))
    }
}

/// ORs one successor's `(live-in(s) & ~param(s)) | ec(b->s)` into scratch `[scr, scr + nw)`.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bmn_or_succ(j: i64, nw: i64, sbase: i64, scr: i64, sp: Val, ec: Val, st: Vec<i64>) -> Vec<i64> {
    if (j >= nw) {
        st
    } else {
        let e = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((sbase + j))), al_vec_ref(sp, j)) | (if ec.is_none() { 0 } else { al_vec_ref(ec, j) }));
        let cur = al_vec_ref(st, al_wrap((scr + j)));
        let nv = (cur | e);
        xa_air_ra_liv_bmn_or_succ(al_wrap((j + 1)), nw, sbase, scr, sp, ec, (if (nv == cur) { st } else { i64_vec_set(st, al_wrap((scr + j)), nv) }))
    }
}

/// Accumulates `nw`-word live-out over successors `succs` into scratch `[scr, scr + nw)`.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bmn_out(succs: Val, n: i64, nw: i64, scr: i64, param_vec: Val, ec_map: Val, st: Vec<i64>) -> Vec<i64> {
    if succs.is_none() {
        st
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < n)) {
            let sp = al_vec_ref(param_vec, s);
            let ec = (if vecp(ec_map) { None } else { xa_air_ra_alist_get_int(s, ec_map) });
            xa_air_ra_liv_bmn_out(tail(succs), n, nw, scr, param_vec, ec_map, xa_air_ra_liv_bmn_or_succ(0, nw, al_wrap((nw * s)), scr, sp, ec, st))
        } else {
            xa_air_ra_liv_bmn_out(tail(succs), n, nw, scr, param_vec, ec_map, st)
        }
    }
}

/// Commits scratch live-out and recomputes live-in for block `bid`, setting `st[scr]` to 1 iff live-in changed.
// local
// !unique: st: !i64-vec, -> !i64-vec
fn xa_air_ra_liv_bmn_commit(j: i64, nw: i64, ib: i64, ob: i64, scr: i64, uv: Val, dv: Val, chg: i64, st: Vec<i64>) -> Vec<i64> {
    if (j >= nw) {
        i64_vec_set(st, scr, chg)
    } else {
        let no = al_vec_ref(st, al_wrap((scr + j)));
        let ni = (al_vec_ref(uv, j) | xa_air_ra_bm_andnot(no, al_vec_ref(dv, j)));
        let oi = al_vec_ref(st, al_wrap((ib + j)));
        let oo = al_vec_ref(st, al_wrap((ob + j)));
        let st1: Vec<i64> = (if (no == oo) { st } else { i64_vec_set(st, al_wrap((ob + j)), no) }); // !unique
        let st2: Vec<i64> = (if (ni == oi) { st1 } else { i64_vec_set(st1, al_wrap((ib + j)), ni) }); // !unique
        xa_air_ra_liv_bmn_commit(al_wrap((j + 1)), nw, ib, ob, scr, uv, dv, (if (ni == oi) { chg } else { 1 }), st2)
    }
}

/// General `nw`-word FIFO worklist liveness solver (same termination/truncation contract as 60/120/240-bit solvers).
// local
// !unique: st: !i64-vec
fn xa_air_ra_liv_bmn_wl(q: Val, wl: Val, k: i64, e: i64, cx: Val, st: Vec<i64>, iters: i64) -> Val {
    let blks = cx[0];
    let n = cx[1];
    let nw = cx[2];
    let fbase = cx[3];
    let scr = cx[4];
    let pv = cx[9];
    let max_iters = cx[10];
    if (k < e) {
        let b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)));
        if (wl >= 0) {
            let bit = al_wrap((1 << (b & 63)));
            if ((wl & bit) == 0) {
                xa_air_ra_liv_bmn_wl(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, cx, st, iters)
            } else {
                xa_air_ra_liv_bmn_wl(q, wl, al_wrap((k + 1)), e, cx, st, iters)
            }
        } else if (al_vec_ref(st, al_wrap((fbase + b))) == 0) {
            xa_air_ra_liv_bmn_wl(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, cx, i64_vec_set(st, al_wrap((fbase + b)), 1), iters)
        } else {
            xa_air_ra_liv_bmn_wl(q, wl, al_wrap((k + 1)), e, cx, st, iters)
        }
    } else if al_truthy(&(xa_air_ra_q_empty_p(q))) {
        vec![st, iters, None]
    } else if ((max_iters > 0) && (iters >= max_iters)) {
        vec![st, iters, true]
    } else {
        let pop = xa_air_ra_q_pop(q);
        let bid = head(pop);
        let q1 = tail(pop);
        let st1: Vec<i64> = (if (wl < 0) { i64_vec_set(st, al_wrap((fbase + bid)), 0) } else { st }); // !unique
        let st2: Vec<i64> = xa_air_ra_liv_bmn_out((al_vec_ref(blks, bid))[5], n, nw, scr, cx[7], al_vec_ref(cx[8], bid), xa_air_ra_liv_bmn_zero(0, nw, scr, st1)); // !unique
        let ib = al_wrap((nw * bid));
        let ob = al_wrap((al_wrap((nw * n)) + ib));
        let st3: Vec<i64> = xa_air_ra_liv_bmn_commit(0, nw, ib, ob, scr, al_vec_ref(cx[5], bid), al_vec_ref(cx[6], bid), 0, st2); // !unique
        let chg = al_vec_ref(st3, scr);
        let wl1 = (if (wl < 0) { wl } else { xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))) });
        if (chg == 0) {
            xa_air_ra_liv_bmn_wl(q1, wl1, 0, 0, cx, st3, al_wrap((iters + 1)))
        } else {
            xa_air_ra_liv_bmn_wl(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), cx, st3, al_wrap((iters + 1)))
        }
    }
}

/// Decodes `nw` words at `[k, k + nw)` into a reversed ascending integer list.
// local
fn xa_air_ra_liv_bmn_dec_words(st: Val, k: i64, w: i64, nw: i64, acc: Val) -> Val {
    if (w >= nw) {
        acc
    } else {
        xa_air_ra_liv_bmn_dec_words(st, k, al_wrap((w + 1)), nw, xa_air_ra_bm_to_list_rev(al_vec_ref(st, al_wrap((k + w))), al_wrap((60 * w)), acc))
    }
}

/// Decodes `nw`-word sets of blocks `[i, n)` at word base `base` into canonical ascending integer-set lists.
// local
fn xa_air_ra_liv_bmn_decode(st: Val, base: i64, nw: i64, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ra_liv_bmn_decode(st, base, nw, al_wrap((i + 1)), n, cons(
            reverse(xa_air_ra_liv_bmn_dec_words(st, al_wrap((base + al_wrap((nw * i)))), 0, nw, None)),
            acc
        ))
    }
}

/// General `nw`-word bitmask liveness driver for `240 < nv <= 2400` when state size fits within 4000 slots.
// local
fn xa_air_ra_liveness_bmn(mfn: Val, blks: Val, nblks: i64, nw: i64, order: Val, max_iters: Val) -> Val {
    let lim = al_wrap((60 * nw));
    let pre = xa_air_ra_liv_bmn_pre(blks, 0, nblks, nw, lim, None, None, None, None, None);
    if pre.is_none() {
        xa_air_ra_liveness_general(mfn, order, max_iters)
    } else {
        let front = reverse(order);
        let wl = xa_air_ra_liv_st_wl(front, nblks);
        let eff = (if (numberp(max_iters) && (max_iters > 0)) { max_iters } else { al_wrap((nblks * 32)) });
        let fbase = al_wrap((al_wrap((2 * nw)) * nblks));
        let cx = vec![
            blks,
            nblks,
            nw,
            fbase,
            al_wrap((fbase + nblks)),
            nth(0, pre),
            nth(1, pre),
            nth(2, pre),
            nth(3, pre),
            xa_air_ra_liv_preds_pv(blks, nblks),
            eff
        ];
        let res = xa_air_ra_liv_bmn_wl(cons(front, None), wl, 0, 0, cx, xa_air_ra_liv_st_new(front, wl, nw, nblks), 0);
        let st = nth(0, res);
        vec![
            xa_air_ra_liv_bmn_decode(st, 0, nw, 0, nblks, None),
            xa_air_ra_liv_bmn_decode(st, al_wrap((nw * nblks)), nw, 0, nblks, None),
            nth(1, res),
            nth(2, res),
            nth(4, pre)
        ]
    }
}

/// Top-level liveness entry point dispatching to 60-bit, 120-bit, 240-bit, or general W-word bitmask solvers before
/// falling back to sorted integer sets; returns `(live-in live-out iters truncated-p has-arena-p)`.
pub fn xa_air_ra_liveness(mfn: Val, order: Val, max_iters: Val) -> Val {
    let blks = mfn[3];
    let nblks = blks.len();
    let vregs = mfn[2];
    let nv = vregs.len();
    if (nblks == 0) {
        vec![vec![], vec![], 0, None, None]
    } else if ((nv <= 60) && al_truthy(&(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, 60)))) {
        let pre = xa_air_ra_liv_bm_precompute_loop(blks, 0, nblks, None, None, None, None, None);
        if pre.is_none() {
            xa_air_ra_liveness_general(mfn, order, max_iters)
        } else if (nblks > 1333) {
            xa_air_ra_liveness_general_ha(mfn, order, max_iters, nth(4, pre))
        } else {
            let init_front = reverse(order);
            let wl = xa_air_ra_liv_st_wl(init_front, nblks);
            let eff_max = (if (numberp(max_iters) && (max_iters > 0)) { max_iters } else { al_wrap((nblks * 32)) });
            let res = xa_air_ra_liv_bm_wl_loop(cons(init_front, None), wl, 0, 0, blks, nblks, nth(0, pre), nth(1, pre), nth(2, pre), nth(3, pre), xa_air_ra_liv_preds_pv(blks, nblks), xa_air_ra_liv_st_new(init_front, wl, 1, nblks), 0, eff_max);
            let sets = xa_air_ra_liv_bm_decode(0, nblks, nth(0, res), None, None);
            vec![head(sets), tail(sets), nth(1, res), nth(2, res), nth(4, pre)]
        }
    } else if ((nv <= 120) && al_truthy(&(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, 120)))) {
        xa_air_ra_liv_bm_dispatch(2, 799, xa_air_ra_liv_bm2_precompute, xa_air_ra_liv_bm2_wl_loop, xa_air_ra_liv_bm2_decode)
    } else if ((nv <= 240) && al_truthy(&(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, 240)))) {
        xa_air_ra_liv_bm_dispatch(4, 443, xa_air_ra_liv_bm4_precompute, xa_air_ra_liv_bm4_wl_loop, xa_air_ra_liv_bm4_decode)
    } else if ((nv <= 2400) &&
        al_truthy(&({
            let nw = al_wrap(al_div(al_wrap((nv + 59)), 60));
            if (al_wrap((al_wrap((al_wrap((al_wrap((2 * nw)) * nblks)) + nblks)) + nw)) <= 4000) {
                xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, al_wrap((60 * nw)))
            } else {
                None
            }
        }))) {
        xa_air_ra_liveness_bmn(mfn, blks, nblks, al_wrap(al_div(al_wrap((nv + 59)), 60)), order, max_iters)
    } else {
        xa_air_ra_liveness_general(mfn, order, max_iters)
    }
}

/// Accessor for the virtual register ID of a live interval.
pub fn xa_air_ra_iv_vid(iv: Val) -> Val {
    iv[0]
}

/// Accessor for the first linear program position where the interval is live (`-1` if unreferenced).
pub fn xa_air_ra_iv_start(iv: Val) -> Val {
    iv[2]
}

/// Accessor for crossed call, safepoint and clobber positions. Checked intervals carry a list; allocator records
/// carry nil, `crossed` or `csp` (includes a cold safepoint); `span` means only the linear span is known.
pub fn xa_air_ra_iv_xp(iv: Val) -> Val {
    if (iv.len() > 11) {
        iv[11]
    } else {
        sym("span")
    }
}

/// Accessor for the vregs edge-copied into this interval's block parameter (its copy sources), or nil.
pub fn xa_air_ra_iv_ein(iv: Val) -> Val {
    if (iv.len() > 12) {
        iv[12]
    } else {
        None
    }
}

/// Accessor for the block parameters this interval's vreg is edge-copied into, or nil.
pub fn xa_air_ra_iv_eout(iv: Val) -> Val {
    if (iv.len() > 13) {
        iv[13]
    } else {
        None
    }
}

/// Accessor for the exact live ranges `((lo . hi) ...)` (ascending, disjoint, closed), or the single span range when the
/// record carries none (single-block and fast-allocator intervals).
pub fn xa_air_ra_iv_ranges(iv: Val) -> Val {
    let rs = (if (iv.len() > 14) { iv[14] } else { None });
    if rs.is_none() {
        vec![cons(iv[2], iv[3])]
    } else {
        rs
    }
}

/// Accessor for the copy-class root: the single-def vreg whose bits this pure re-typing copy holds, or nil.
pub fn xa_air_ra_iv_croot(iv: Val) -> Val {
    if (iv.len() > 15) {
        iv[15]
    } else {
        None
    }
}

/// Secondary tie of an interval (x86-64 commutative ops): the second operand, whose register the destination takes
/// when the first operand's is busy (the backend then operates on it in place), or nil.
pub fn xa_air_ra_iv_tied2(iv: Val) -> Val {
    if (iv.len() > 17) {
        iv[17]
    } else {
        None
    }
}

/// Copy-class identity of an interval: its class root when it is a pure copy, else its own vreg ID.
pub fn xa_air_ra_iv_class(iv: Val) -> Val {
    let r = xa_air_ra_iv_croot(iv);
    if r.is_none() {
        iv[0]
    } else {
        r
    }
}

/// Accessor for the list of all built live intervals inside an `ra-ivinfo` bundle.
pub fn xa_air_ra_ivinfo_ivs(info: Val) -> Val {
    info[1]
}

/// Accessor for the list of `(start . end)` hardware condition-flag live ranges.
pub fn xa_air_ra_ivinfo_flag_ranges(info: Val) -> Val {
    info[2]
}

/// Accessor for the ordered list of linear safepoint instruction positions.
pub fn xa_air_ra_ivinfo_safepoints(info: Val) -> Val {
    info[3]
}

/// Accessor for the ordered list of linear non-tail call instruction positions.
pub fn xa_air_ra_ivinfo_calls(info: Val) -> Val {
    info[4]
}

/// Accessor for explicit `(pos . reg-list)` clobber records collected during interval numbering.
pub fn xa_air_ra_ivinfo_clobbers(info: Val) -> Val {
    info[5]
}

/// Accessor for `(ae-pos res-vids closing-rid)` descriptors driving arena-exit root scrubbing.
pub fn xa_air_ra_ivinfo_arena_exits(info: Val) -> Val {
    info[6]
}

/// Accessor for the map from block ID to `(blk-start . blk-end)` linear position bounds.
pub fn xa_air_ra_ivinfo_blk_spans(info: Val) -> Val {
    info[7]
}

/// Accessor for linear positions where a MIR op illegally clobbers live hardware flags.
pub fn xa_air_ra_ivinfo_flag_clobs(info: Val) -> Val {
    info[9]
}

/// Accessor for the ascending cold-safepoint positions (nil for bundles built before the full interval walk).
pub fn xa_air_ra_ivinfo_csps(info: Val) -> Val {
    if (info.len() > 10) {
        info[10]
    } else {
        None
    }
}

/// Accessor for the soft fixed-operand uses `(reg pos . vid)` of non-call instructions, latest first (nil for bundles
/// built without the interval walk).
pub fn xa_air_ra_ivinfo_soft(info: Val) -> Val {
    if (info.len() > 11) {
        info[11]
    } else {
        None
    }
}

/// Accessor for the clobber structure built with the intervals for a target (records in compact crossing form with
/// clobber masks), or nil for the checker's bundles.
pub fn xa_air_ra_ivinfo_clob_map(info: Val) -> Val {
    if (info.len() > 12) {
        info[12]
    } else {
        None
    }
}

/// Assign unique deterministic integer region IDs (1, 2, ...) to each arena-enter site (bid . idx)
/// Packs a `(bid, inst-idx)` arena-enter coordinate into a unique integer map key.
pub fn xa_air_ra_arena_id_key(bid: Val, idx: Val) -> Val {
    al_wrap((al_wrap((bid * 65536)) + idx))
}

/// Scans one block's instructions and assigns sequential positive region IDs to each `h.arena.enter` site.
pub fn xa_air_ra_assign_arena_ids_insts(minsts: Val, i: Val, n: Val, bid: Val, next_rid: Val, id_map: Val) -> Val {
    if (i >= n) {
        cons(next_rid, id_map)
    } else {
        let fl = (al_vec_ref(minsts, i))[4];
        if (!((fl & 16) == 0)) {
            xa_air_ra_assign_arena_ids_insts(minsts, al_wrap((i + 1)), n, bid, al_wrap((next_rid + 1)), map_put(id_map, xa_air_ra_arena_id_key(bid, i), next_rid))
        } else {
            xa_air_ra_assign_arena_ids_insts(minsts, al_wrap((i + 1)), n, bid, next_rid, id_map)
        }
    }
}

/// Assigns deterministic integer arena region IDs across all blocks of a MIR function.
pub fn xa_air_ra_assign_arena_ids_blks(blks: Val, i: Val, n: Val, next_rid: Val, id_map: Val) -> Val {
    if (i >= n) {
        id_map
    } else {
        let blk = al_vec_ref(blks, i);
        let minsts = blk[4];
        let r = xa_air_ra_assign_arena_ids_insts(minsts, 0, minsts.len(), i, next_rid, id_map);
        xa_air_ra_assign_arena_ids_blks(blks, al_wrap((i + 1)), n, head(r), tail(r))
    }
}

/// Forward CFG propagation of explicit arena region stack (list of enclosing rid ints, innermost at car).
/// Steps enclosing arena and catch stacks through a block's instructions, snapshotting `(hid astk cstk)` at each
/// `h.catch.enter` site (`ce-rem`: ascending `(inst-idx . handler-bid)`); returns `(vec astk cstk snapshots)`.
pub fn xa_air_ra_arena_blk_step(minsts: Val, i: Val, n: Val, bid: Val, id_map: Val, astk: Val, cstk: Val, ce_rem: Val, h_acc: Val) -> Val {
    if (i >= n) {
        vec![astk, cstk, reverse(h_acc)]
    } else {
        let fl = xa_air_ra_minst_flags(al_vec_ref(minsts, i));
        let ce_hit = (pairp(ce_rem) && (head(head(ce_rem)) == i));
        let ce_next = (if al_truthy(&(ce_hit)) { tail(ce_rem) } else { ce_rem });
        let h_acc1 = (if al_truthy(&(ce_hit)) { cons(vec![tail(head(ce_rem)), astk, cstk], h_acc) } else { h_acc });
        let cstk1 = (if al_truthy(&(ce_hit)) { cons(tail(head(ce_rem)), cstk) } else { (if (!((fl & 128) == 0)) { (if pairp(cstk) { tail(cstk) } else { None }) } else { cstk }) });
        let astk1 = (if (!((fl & 16) == 0)) { {
            let rid0 = id_map.get(xa_air_ra_arena_id_key(bid, i));
            let rid = (if rid0.is_none() { 1 } else { rid0 });
            cons(rid, astk)
        } } else { (if (!((fl & 32) == 0)) { (if pairp(astk) { tail(astk) } else { None }) } else { astk }) });
        xa_air_ra_arena_blk_step(minsts, al_wrap((i + 1)), n, bid, id_map, astk1, cstk1, ce_next, h_acc1)
    }
}

/// Propagates handler entry arena and catch stacks captured at `h.catch.enter` sites to unvisited handlers.
pub fn xa_air_ra_arena_prop_handlers(h_edges: Val, nblks: Val, arena_in: Val, cstk_in: Val, q: Val, vis: Val) -> Val {
    if h_edges.is_none() {
        vec![arena_in, cstk_in, q, vis]
    } else {
        let he = head(h_edges);
        let s = nth(0, he);
        let h_astk = nth(1, he);
        let h_cstk = nth(2, he);
        if ((s >= 0) && (s < nblks) && (!vis.contains_key(s))) {
            xa_air_ra_arena_prop_handlers(tail(h_edges), nblks, map_put(arena_in, s, h_astk), map_put(cstk_in, s, h_cstk), xa_air_ra_q_push(s, q), map_put(vis, s, true))
        } else {
            xa_air_ra_arena_prop_handlers(tail(h_edges), nblks, arena_in, cstk_in, q, vis)
        }
    }
}

/// Propagates a block's exit arena and catch stacks to unvisited normal CFG successors on the BFS queue. Its
/// abnormal catch edges are not among them: their handlers enter with the snapshot of their own `h.catch.enter`.
pub fn xa_air_ra_arena_prop_succs(succs: Val, out_astk: Val, out_cstk: Val, nblks: Val, arena_in: Val, cstk_in: Val, q: Val, vis: Val) -> Val {
    if succs.is_none() {
        vec![arena_in, cstk_in, q, vis]
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < nblks) && (!vis.contains_key(s))) {
            xa_air_ra_arena_prop_succs(tail(succs), out_astk, out_cstk, nblks, map_put(arena_in, s, out_astk), map_put(cstk_in, s, out_cstk), xa_air_ra_q_push(s, q), map_put(vis, s, true))
        } else {
            xa_air_ra_arena_prop_succs(tail(succs), out_astk, out_cstk, nblks, arena_in, cstk_in, q, vis)
        }
    }
}

/// Forward CFG BFS computing each reachable block's entry arena region stack and active catch stack.
pub fn xa_air_ra_arena_wl_loop(q: Val, vis: Val, blks: Val, nblks: Val, id_map: Val, arena_in: Val, cstk_in: Val) -> Val {
    if al_truthy(&(xa_air_ra_q_empty_p(q))) {
        cons(arena_in, cstk_in)
    } else {
        let pop = xa_air_ra_q_pop(q);
        let bid = head(pop);
        let q1 = tail(pop);
        let blk = al_vec_ref(blks, bid);
        let in_astk = arena_in.get(bid);
        let in_cstk = cstk_in.get(bid);
        let minsts = xa_air_ra_mblk_minsts(blk);
        let step = xa_air_ra_arena_blk_step(minsts, 0, minsts.len(), bid, id_map, in_astk, in_cstk, xa_air_ra_mblk_catch_enters(blk), None);
        let r1 = xa_air_ra_arena_prop_handlers(step[2], nblks, arena_in, cstk_in, q1, vis);
        let res = xa_air_ra_arena_prop_succs(xa_air_ra_mblk_norm_succs(blk), step[0], step[1], nblks, r1[0], r1[1], r1[2], r1[3]);
        xa_air_ra_arena_wl_loop(res[2], res[3], blks, nblks, id_map, res[0], res[1])
    }
}

/// True when two arena region stacks are the same list of region ids.
pub fn xa_air_ra_arena_stk_eq_p(a: Val, b: Val) -> Val {
    if a.is_none() {
        b.is_none()
    } else if b.is_none() {
        None
    } else if (!(head(a) == head(b))) {
        None
    } else {
        xa_air_ra_arena_stk_eq_p(tail(a), tail(b))
    }
}

/// True when target block `s` is in range and was either never reached by the forward pass or reached with a
/// different region stack than `stk`, leaving its entry region undetermined.
pub fn xa_air_ra_arena_snap_conflict_p(s: Val, stk: Val, nblks: Val, arena_in: Val) -> Val {
    (
        (s >= 0) &&
        (
            (s < nblks) &&
            (
                (!arena_in.contains_key(s)) ||
                (!(al_truthy(&(xa_air_ra_arena_stk_eq_p(arena_in.get(s), stk)))))
            )
        )
    )
}

/// Returns the first handler block id whose `h.catch.enter` snapshot disagrees with its recorded entry stack, or nil.
pub fn xa_air_ra_arena_hsnap_conflict_blk(hsnaps: Val, nblks: Val, arena_in: Val) -> Val {
    if hsnaps.is_none() {
        None
    } else {
        let he = head(hsnaps);
        let s = nth(0, he);
        if al_truthy(&(xa_air_ra_arena_snap_conflict_p(s, nth(1, he), nblks, arena_in))) {
            s
        } else {
            xa_air_ra_arena_hsnap_conflict_blk(tail(hsnaps), nblks, arena_in)
        }
    }
}

/// Returns the first normal successor block id whose recorded entry stack is missing or disagrees with `stk`, or nil.
/// A jump, branch or back edge into a handler is checked like any other edge; an abnormal catch edge is not in the
/// list, since its unwind leaves from inside the block and xa-air-ra-arena-hsnap-conflict-blk settles its snapshot.
pub fn xa_air_ra_arena_succ_conflict_blk(succs: Val, stk: Val, nblks: Val, arena_in: Val) -> Val {
    if succs.is_none() {
        None
    } else {
        let s = head(succs);
        if ((s < 0) || (s >= nblks)) {
            xa_air_ra_arena_succ_conflict_blk(tail(succs), stk, nblks, arena_in)
        } else if ((!arena_in.contains_key(s)) ||
            (!(al_truthy(&(xa_air_ra_arena_stk_eq_p(arena_in.get(s), stk)))))) {
            s
        } else {
            xa_air_ra_arena_succ_conflict_blk(tail(succs), stk, nblks, arena_in)
        }
    }
}

/// Returns the target block id of the first merge reached with two different arena region stacks, else nil.
/// Checks `h.catch.enter` snapshots and normal edges (xa-air-ra-mblk-norm-succs) strictly over reached blocks, so an
/// unreachable `h.catch.enter` exempts nothing and no normal edge into a handler is skipped.
pub fn xa_air_ra_arena_conflict_blk(blks: Val, i: Val, nblks: Val, id_map: Val, arena_in: Val, cstk_in: Val) -> Val {
    if (i >= nblks) {
        None
    } else if (!arena_in.contains_key(i)) {
        xa_air_ra_arena_conflict_blk(blks, al_wrap((i + 1)), nblks, id_map, arena_in, cstk_in)
    } else {
        let blk = al_vec_ref(blks, i);
        let minsts = xa_air_ra_mblk_minsts(blk);
        let step = xa_air_ra_arena_blk_step(minsts, 0, minsts.len(), i, id_map, arena_in.get(i), cstk_in.get(i), xa_air_ra_mblk_catch_enters(blk), None);
        let hc = xa_air_ra_arena_hsnap_conflict_blk(step[2], nblks, arena_in);
        if (!hc.is_none()) {
            hc
        } else {
            let sc = xa_air_ra_arena_succ_conflict_blk(xa_air_ra_mblk_norm_succs(blk), step[0], nblks, arena_in);
            if (!sc.is_none()) {
                sc
            } else {
                xa_air_ra_arena_conflict_blk(blks, al_wrap((i + 1)), nblks, id_map, arena_in, cstk_in)
            }
        }
    }
}

/// Runs the forward region pass over a MIR block vector and returns `(id-map arena-in conflict-bid cstk-in)` without
/// refusing anything, so the allocator can raise the refusal while self-tests and checkers inspect conflicts cleanly.
pub fn xa_air_ra_arena_cfg_probe(blks: Val) -> Val {
    let nblks = blks.len();
    if (nblks == 0) {
        vec![HashMap::new(), HashMap::new(), None, HashMap::new()]
    } else {
        let id_map = xa_air_ra_assign_arena_ids_blks(blks, 0, nblks, 1, HashMap::new());
        if (id_map.len() == 0) {
            vec![id_map, HashMap::new(), None, HashMap::new()]
        } else {
            let init_q = xa_air_ra_q_push(0, cons(None, None));
            let init_vis = map_put(HashMap::new(), 0, true);
            let wl = xa_air_ra_arena_wl_loop(init_q, init_vis, blks, nblks, id_map, map_put(HashMap::new(), 0, None), map_put(HashMap::new(), 0, None));
            let arena_in = head(wl);
            let cstk_in = tail(wl);
            vec![
                id_map,
                arena_in,
                xa_air_ra_arena_conflict_blk(blks, 0, nblks, id_map, arena_in, cstk_in),
                cstk_in
            ]
        }
    }
}

/// Builds the `(id-map . arena-in)` arena region context needed to tag arena-born vregs and exit sites, raising
/// when an edge disagrees about its target's stack. Guessing the first stack seen leaves dead roots of the other
/// region rooted into rewound memory, and widening every region into one lets the fast allocator zero live values.
pub fn xa_air_ra_compute_arena_cfg(blks: Val, order: Val) -> Val {
    let pr = xa_air_ra_arena_cfg_probe(blks);
    let bid = nth(2, pr);
    if bid.is_none() {
        cons(nth(0, pr), nth(1, pr))
    } else {
        panic!("{}", concat("air-ra: ambiguous arena region stack at block ", concat(bid.to_string(), concat(" (", concat((xa_air_ra_mblk_name(al_vec_ref(blks, bid))).to_string(), "): it is reached with two different enclosing with-arena regions")))));
    }
}

/// Marks non-parameter vregs live-in to any catch handler block as must-spill so unwinding restores them safely.
pub fn xa_air_ra_compute_must_spill_loop(blks: Val, ord: Val, live_in: Val, m: Val) -> Val {
    if ord.is_none() {
        m
    } else {
        let bid = head(ord);
        let blk = al_vec_ref(blks, bid);
        if al_truthy(&(blk[7])) {
            let lin = al_vec_ref(live_in, bid);
            let ps = xa_air_ra_iset_from_list(blk[3]);
            let nonp = xa_air_ra_iset_diff(lin, ps);
            xa_air_ra_compute_must_spill_loop(blks, tail(ord), live_in, xa_air_ra_wl_set_loop(nonp, m))
        } else {
            xa_air_ra_compute_must_spill_loop(blks, tail(ord), live_in, m)
        }
    }
}

/// Widens a vreg's `[start, end]` linear span to include `pos`, initializing it if first seen.
pub fn xa_air_ra_iv_extend_span(vid: i64, pos: i64, spans: XaAirRaSpanMap) -> XaAirRaSpanMap {
    let sp = spans.get(vid);
    if sp.is_none() {
        map_put(spans, vid, cons(pos, pos))
    } else {
        let s0 = head(sp);
        let e0 = tail(sp);
        if ((pos >= s0) && (pos <= e0)) {
            spans
        } else {
            map_put(spans, vid, cons(xa_air_ra_min2(s0, pos), xa_air_ra_max2(e0, pos)))
        }
    }
}

/// Records a vreg's span start at its first sighting; the forward interval walk visits positions in non-decreasing
/// order, so the first sighting is the minimum (span ends are found by the reverse pass `xa-air-ra-iv-rev-blks`).
pub fn xa_air_ra_iv_note_start(vid: i64, pos: i64, starts: XaAirRaIntMap) -> XaAirRaIntMap {
    if starts.contains_key(vid) {
        starts
    } else {
        map_put(starts, vid, pos)
    }
}

/// Start update for an early-clobber def at `ipos`: the only event that can sit below an already-recorded start,
/// namely a normal def (`ipos+1`) of the same vreg listed earlier in the same instruction; keeps the minimum.
pub fn xa_air_ra_iv_note_start_min(vid: Val, pos: Val, starts: Val) -> Val {
    let cur = starts.get(vid);
    if (cur.is_none() || (pos < cur)) {
        map_put(starts, vid, pos)
    } else {
        starts
    }
}

/// Records span starts for every vreg ID in a list (such as block live-in or live-out sets) at `pos`.
pub fn xa_air_ra_iv_note_start_vids(vids: XaAirRaIset, pos: i64, starts: XaAirRaIntMap) -> XaAirRaIntMap {
    if vids.is_none() {
        starts
    } else {
        xa_air_ra_iv_note_start_vids(tail(vids), pos, xa_air_ra_iv_note_start(head(vids), pos, starts))
    }
}

/// Records span starts (when `st-p`) for an instruction's use operands at `ipos` and prepends a `(vid . reg)` event
/// to `fixed-ev` per fixed-register use (the first one per vreg in program order becomes its preference).
pub fn xa_air_ra_iv_extend_uses(uses: Val, ipos: Val, st_p: Val, spans: Val, fixed_ev: Val) -> Val {
    if uses.is_none() {
        cons(spans, fixed_ev)
    } else {
        let u = head(uses);
        let vid = u[1];
        let con = u[2];
        let sp1 = (if al_truthy(&(st_p)) { xa_air_ra_iv_note_start(vid, ipos, spans) } else { spans });
        let fe1 = if (pairp(con) && al_eq(head(con), sym("fixed"))) {
            cons(cons(vid, nth(1, con)), fixed_ev)
        } else {
            fixed_ev
        };
        xa_air_ra_iv_extend_uses(tail(uses), ipos, st_p, sp1, fe1)
    }
}

/// Records span starts (when `st-p`) for def operands (at `ipos` for early-clobber, `ipos+1` otherwise), fixed and
/// tied hint events (`(vid . reg)`, `(vid . src)`), and arena metadata.
pub fn xa_air_ra_iv_extend_defs(defs: Val, uses: Val, ipos: Val, cur_rid: Val, st_p: Val, spans: Val, fixed_ev: Val, tied_ev: Val, arena_m: Val) -> Val {
    if defs.is_none() {
        vec![spans, fixed_ev, tied_ev, arena_m]
    } else {
        let d = head(defs);
        let vid = d[1];
        let con = d[2];
        let dpos = (if al_eq(con, sym("early")) { ipos } else { al_wrap((ipos + 1)) });
        let sp1 = (if (!al_truthy(&(st_p))) { spans } else { (if al_eq(con, sym("early")) { xa_air_ra_iv_note_start_min(vid, dpos, spans) } else { xa_air_ra_iv_note_start(vid, dpos, spans) }) });
        let fm1 = if (pairp(con) && al_eq(head(con), sym("fixed"))) {
            cons(cons(vid, nth(1, con)), fixed_ev)
        } else {
            fixed_ev
        };
        let tm1 = if (pairp(con) && al_eq(head(con), sym("tied")) && pairp(tail(con))) {
            {
                let uidx = nth(1, con);
                if (numberp(uidx) && (uidx >= 0) && (uidx < xa_list_len(uses))) {
                    cons(cons(vid, (nth(uidx, uses))[1]), tied_ev)
                } else {
                    tied_ev
                }
            }
        } else {
            tied_ev
        };
        let am1 = (if (!cur_rid.is_none()) { map_put(arena_m, vid, cur_rid) } else { arena_m });
        xa_air_ra_iv_extend_defs(tail(defs), uses, ipos, cur_rid, st_p, sp1, fm1, tm1, am1)
    }
}

/// Tags a block's formal parameter vregs with the innermost enclosing arena region ID active on block entry.
pub fn xa_air_ra_iv_mark_vids_arena(vids: Val, rid: Val, arena_m: Val) -> Val {
    if (vids.is_none() || rid.is_none()) {
        arena_m
    } else {
        xa_air_ra_iv_mark_vids_arena(tail(vids), rid, map_put(arena_m, head(vids), rid))
    }
}

/// True when no operand of `opnds` carries a pair constraint (`(fixed r)` / `(tied k)`), so the interval walk has no
/// hint to record for them.
pub fn xa_air_ra_opnds_plain_p(opnds: Val) -> Val {
    if opnds.is_none() {
        true
    } else if pairp(head(opnds)[2]) {
        None
    } else {
        xa_air_ra_opnds_plain_p(tail(opnds))
    }
}

/// Prepends `(reg pos . vid)` for every fixed-register use among `uses` at `ipos` (soft fixed-operand clobbers of a
/// non-call instruction, see xa-air-ra-clob-map-with-soft).
pub fn xa_air_ra_walk_soft_uses(uses: Val, ipos: Val, acc: Val) -> Val {
    if uses.is_none() {
        acc
    } else {
        let u = head(uses);
        let con = u[2];
        xa_air_ra_walk_soft_uses(tail(uses), ipos, if (pairp(con) && al_eq(head(con), sym("fixed"))) {
            cons(cons(nth(1, con), cons(ipos, u[1])), acc)
        } else {
            acc
        })
    }
}

/// Linearly numbers one block's instructions (2 slots per inst) while tracking spans, fixed/tied hint events (newest
/// first), flag ranges/clobbers, safepoints, calls, arena exits, and (fused into the same pass) cold-safepoint positions
/// `csp-acc`, soft fixed-operand uses `soft-acc`, defined vregs `dlist` and the candidate pure copies `cand-l`.
// local
fn xa_air_ra_iv_walk_insts(minsts: Vec<Val>, i: i64, n: i64, blk_start: i64, bid: i64, id_map: Val, astk: Val, st_p: Val, spans: Val, fixed_ev: Val, tied_ev: Val, arena_m: Val, cand: Val, flag_open: Val, fr_acc: Val, sp_acc: Val, call_acc: Val, clob_acc: Val, ae_acc: Val, fclob_acc: Val, csp_acc: Val, soft_acc: Val, dlist: Val, cand_l: Val, x64_p: Val, cold_p: Val, tied2_ev: Val) -> Val {
    if (i >= n) {
        let blk_end = al_wrap((blk_start + al_wrap((2 * al_wrap((n + 1))))));
        let fr_acc1 = (if flag_open.is_none() { fr_acc } else { cons(cons(flag_open, blk_end), fr_acc) });
        vec![
            blk_end,
            spans,
            fixed_ev,
            tied_ev,
            arena_m,
            fr_acc1,
            sp_acc,
            call_acc,
            clob_acc,
            ae_acc,
            fclob_acc,
            cand,
            csp_acc,
            soft_acc,
            dlist,
            cand_l,
            tied2_ev
        ]
    } else {
        let mi = al_vec_ref(minsts, i);
        let clobs = mi[3];
        let fl = mi[4];
        if ((fl == 0) && clobs.is_none() && astk.is_none()) {
            let ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))));
            let uses = mi[1];
            let defs = mi[2];
            let ur = if (uses.is_none() ||
                    ((!al_truthy(&(st_p))) &&
                        al_truthy(&((if tail(uses).is_none() { (!pairp(head(uses)[2])) } else { xa_air_ra_opnds_plain_p(uses) }))))) {
                None
            } else {
                xa_air_ra_iv_extend_uses(uses, ipos, st_p, spans, fixed_ev)
            };
            let sp1 = (if ur.is_none() { spans } else { head(ur) });
            let fm1 = (if (ur.is_none() || al_truthy(&(cold_p))) { fixed_ev } else { tail(ur) });
            let dr = if (defs.is_none() ||
                    ((!al_truthy(&(st_p))) &&
                        al_truthy(&((if tail(defs).is_none() { (!pairp(head(defs)[2])) } else { xa_air_ra_opnds_plain_p(defs) }))))) {
                None
            } else {
                xa_air_ra_iv_extend_defs(defs, uses, ipos, None, st_p, sp1, fm1, tied_ev, arena_m)
            };
            let one_def = (pairp(defs) && tail(defs).is_none());
            let ohk = if (al_truthy(&(one_def)) && pairp(uses)) {
                xa_air_ra_op_hint_kind(mi[0], x64_p, tail(uses).is_none())
            } else {
                0
            };
            let copy_p = (ohk == 4);
            let hk0 = (if al_truthy(&(copy_p)) { 0 } else { ohk });
            let hk = (if (hk0 == 0) { 0 } else { (if (!pairp(head(defs)[2])) { hk0 } else { (if ((hk0 == 2) && pairp(tail(uses))) { 2 } else { 0 }) }) });
            let tm1 = (if dr.is_none() { tied_ev } else { dr[2] });
            let tm2 = if (al_truthy(&(copy_p)) || (hk == 1) || (hk == 3)) {
                xa_air_ra_iv_copy_hint(uses, defs, tm1)
            } else {
                tm1
            };
            let t2e = if ((hk >= 2) && pairp(tail(uses)) && (!(head(uses)[1] == head(tail(uses))[1]))) {
                cons(cons(head(defs)[1], head(tail(uses))[1]), tied2_ev)
            } else {
                tied2_ev
            };
            let cand_new_p = (if al_truthy(&(copy_p)) { (!(head(defs)[1] == head(uses)[1])) } else { None });
            xa_air_ra_iv_walk_insts(minsts, al_wrap((i + 1)), n, blk_start, bid, id_map, astk, st_p, (if dr.is_none() { sp1 } else { dr[0] }), (if dr.is_none() { fm1 } else { dr[1] }), tm2, (if dr.is_none() { arena_m } else { dr[3] }), (if al_truthy(&(cand_new_p)) { map_put(cand, head(defs)[1], head(uses)[1]) } else { cand }), flag_open, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, (if ur.is_none() { soft_acc } else { xa_air_ra_walk_soft_uses(uses, ipos, soft_acc) }), (if defs.is_none() { dlist } else { (if al_truthy(&(one_def)) { cons(head(defs)[1], dlist) } else { xa_air_ra_liv_opnds_vids(defs, dlist) }) }), (if al_truthy(&(cand_new_p)) { cons(head(defs)[1], cand_l) } else { cand_l }), x64_p, cold_p, t2e)
        } else {
            xa_air_ra_iv_walk_inst_full(minsts, i, n, blk_start, bid, id_map, astk, st_p, spans, fixed_ev, tied_ev, arena_m, cand, flag_open, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, soft_acc, dlist, cand_l, x64_p, cold_p, tied2_ev)
        }
    }
}

/// Slow path of xa-air-ra-iv-walk-insts for an instruction with flags, clobbers or an open arena: also tracks calls,
/// safepoints, flag ranges, flag clobbers, arena regions and arena exits, then continues the walk at the next instruction.
// local
fn xa_air_ra_iv_walk_inst_full(minsts: Vec<Val>, i: i64, n: i64, blk_start: i64, bid: i64, id_map: Val, astk: Val, st_p: Val, spans: Val, fixed_ev: Val, tied_ev: Val, arena_m: Val, cand: Val, flag_open: Val, fr_acc: Val, sp_acc: Val, call_acc: Val, clob_acc: Val, ae_acc: Val, fclob_acc: Val, csp_acc: Val, soft_acc: Val, dlist: Val, cand_l: Val, x64_p: Val, cold_p: Val, tied2_ev: Val) -> Val {
    let mi = al_vec_ref(minsts, i);
    let clobs = mi[3];
    let fl = mi[4];
    let ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))));
    let uses = mi[1];
    let defs = mi[2];
    let tcall_p = (if ((fl & 3) == 0) { None } else { xa_air_v_tailcall_op_p(mi[0]) });
    let sp_p = ((!al_truthy(&(tcall_p))) && ((!((fl & 1) == 0)) && ((fl & 256) == 0)));
    let rcall_p = ((!al_truthy(&(tcall_p))) && (!((fl & 2) == 0)));
    let call_p = (if al_truthy(&(rcall_p)) { ((fl & 256) == 0) } else { None });
    let fdef_p = (!((fl & 4) == 0));
    let fuse_p = (!((fl & 8) == 0));
    let aenter_p = (!((fl & 16) == 0));
    let aexit_p = (!((fl & 32) == 0));
    let fclob_acc1 = if ((!flag_open.is_none()) &&
            (!al_truthy(&(fuse_p))) &&
            (al_truthy(&(fdef_p)) ||
                al_truthy(&(rcall_p)) ||
                (pairp(clobs) && al_truthy(&(xa_air_ra_in_list_p("flags", clobs)))))) {
        cons(ipos, fclob_acc)
    } else {
        fclob_acc
    };
    let fr_acc1 = if (al_truthy(&(fuse_p)) && (!flag_open.is_none())) {
        cons(cons(flag_open, ipos), fr_acc)
    } else {
        fr_acc
    };
    let flag_open1 = (if al_truthy(&(fdef_p)) { ipos } else { (if al_truthy(&(fuse_p)) { None } else { flag_open }) });
    let closing_rid = (if (al_truthy(&(aexit_p)) && pairp(astk)) { head(astk) } else { None });
    let astk_after_exit = (if (al_truthy(&(aexit_p)) && pairp(astk)) { tail(astk) } else { astk });
    let def_rid = (if pairp(astk_after_exit) { head(astk_after_exit) } else { None });
    let ur = if (uses.is_none() ||
            ((!al_truthy(&(st_p))) &&
                ((al_truthy(&(cold_p)) && (!((fl & 2) == 0))) ||
                    al_truthy(&((if tail(uses).is_none() { (!pairp(head(uses)[2])) } else { xa_air_ra_opnds_plain_p(uses) })))))) {
        None
    } else {
        xa_air_ra_iv_extend_uses(uses, ipos, st_p, spans, fixed_ev)
    };
    let sp1 = (if ur.is_none() { spans } else { head(ur) });
    let fm1 = (if (ur.is_none() || al_truthy(&(cold_p))) { fixed_ev } else { tail(ur) });
    let dr = if (defs.is_none() ||
            ((!al_truthy(&(st_p))) &&
                def_rid.is_none() &&
                al_truthy(&((if tail(defs).is_none() { (!pairp(head(defs)[2])) } else { xa_air_ra_opnds_plain_p(defs) }))))) {
        None
    } else {
        xa_air_ra_iv_extend_defs(defs, uses, ipos, def_rid, st_p, sp1, fm1, tied_ev, arena_m)
    };
    let one_def = (pairp(defs) && tail(defs).is_none());
    let ohk = if (al_truthy(&(one_def)) && pairp(uses)) {
        xa_air_ra_op_hint_kind(mi[0], x64_p, tail(uses).is_none())
    } else {
        0
    };
    let copy_p = (ohk == 4);
    let hk0 = (if al_truthy(&(copy_p)) { 0 } else { ohk });
    let hk = (if (hk0 == 0) { 0 } else { (if (!pairp(head(defs)[2])) { hk0 } else { (if ((hk0 == 2) && pairp(tail(uses))) { 2 } else { 0 }) }) });
    let sp2 = (if dr.is_none() { sp1 } else { dr[0] });
    let fm2 = (if dr.is_none() { fm1 } else { dr[1] });
    let tm1 = (if dr.is_none() { tied_ev } else { dr[2] });
    let tm2 = if (al_truthy(&(copy_p)) || (hk == 1) || (hk == 3)) {
        xa_air_ra_iv_copy_hint(uses, defs, tm1)
    } else {
        tm1
    };
    let t2e = if ((hk >= 2) && pairp(tail(uses)) && (!(head(uses)[1] == head(tail(uses))[1]))) {
        cons(cons(head(defs)[1], head(tail(uses))[1]), tied2_ev)
    } else {
        tied2_ev
    };
    let cand_new_p = (if al_truthy(&(copy_p)) { (!(head(defs)[1] == head(uses)[1])) } else { None });
    let cand1 = (if al_truthy(&(cand_new_p)) { map_put(cand, head(defs)[1], head(uses)[1]) } else { cand });
    let am2 = (if dr.is_none() { arena_m } else { dr[3] });
    let astk_next = if al_truthy(&(aenter_p)) {
        {
            let rid0 = id_map.get(xa_air_ra_arena_id_key(bid, i));
            let rid = (if rid0.is_none() { 1 } else { rid0 });
            cons(rid, astk_after_exit)
        }
    } else {
        astk_after_exit
    };
    let sp_acc1 = (if al_truthy(&(sp_p)) { cons(ipos, sp_acc) } else { sp_acc });
    let call_acc1 = (if al_truthy(&(call_p)) { cons(ipos, call_acc) } else { call_acc });
    let clob_acc1 = (if clobs.is_none() { clob_acc } else { cons(cons(ipos, clobs), clob_acc) });
    let ae_acc1 = if al_truthy(&(aexit_p)) {
        cons(vec![ipos, xa_air_ra_liv_opnds_vids(defs, None), closing_rid], ae_acc)
    } else {
        ae_acc
    };
    let csp_acc1 = (if ((fl & 256) == 0) { csp_acc } else { cons(ipos, csp_acc) });
    let soft_acc1 = if ((!((fl & 2) == 0)) || ur.is_none()) {
        soft_acc
    } else {
        xa_air_ra_walk_soft_uses(uses, ipos, soft_acc)
    };
    let dlist1 = (if defs.is_none() { dlist } else { (if al_truthy(&(one_def)) { cons(head(defs)[1], dlist) } else { xa_air_ra_liv_opnds_vids(defs, dlist) }) });
    xa_air_ra_iv_walk_insts(minsts, al_wrap((i + 1)), n, blk_start, bid, id_map, astk_next, st_p, sp2, fm2, tm2, am2, cand1, flag_open1, fr_acc1, sp_acc1, call_acc1, clob_acc1, ae_acc1, fclob_acc1, csp_acc1, soft_acc1, dlist1, (if al_truthy(&(cand_new_p)) { cons(head(defs)[1], cand_l) } else { cand_l }), x64_p, cold_p, t2e)
}

/// Fused single-dispatch hint classification for a single-def instruction: 4 for pure re-typing copies (when 1 use),
/// 1 for `l.fix.word` (a move or an in-place tag mask on both targets) and x86-64 unary in-place ops, the AArch64
/// preferences of xa-air-ra-a64-hint-kind, 2 for x86-64 commutative ALU ops, 3 for x86-64 l.mul, else 0.
pub fn xa_air_ra_op_hint_kind(op: Val, x64_p: Val, one_use_p: Val) -> Val {
    let n = op.len();
    if ((n < 4) || (!(al_at(op, 0) == 108)) || (!(al_at(op, 1) == 46))) {
        0
    } else {
        let c = al_at(op, 2);
        if (al_truthy(&(one_use_p)) &&
            (n >= 10) &&
            (((c == 118) && ((op == "l.val.bits") || (op == "l.val.from.i64"))) ||
                ((c == 102) && (op == "l.fix.word.t0")) ||
                ((c == 105) && (op == "l.i64.to.ptr")) ||
                ((c == 112) && (op == "l.ptr.to.i64")))) {
            4
        } else if (al_truthy(&(one_use_p)) && (c == 102) && (op == "l.fix.word")) {
            1
        } else if (!al_truthy(&(x64_p))) {
            xa_air_ra_a64_hint_kind(op, c)
        } else if (c == 97) {
            if ((op == "l.add") || (op == "l.and")) {
                2
            } else {
                0
            }
        } else if (c == 111) {
            if (op == "l.or") {
                2
            } else {
                0
            }
        } else if (c == 120) {
            if (op == "l.xor") {
                2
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
        } else if (c == 98) {
            if (op == "l.bswap") {
                1
            } else {
                0
            }
        } else {
            0
        }
    }
}

/// Returns true for AIR-L ops that only re-type a register (the backend lowers them to a move or nothing).
pub fn xa_air_ra_copy_op_p(op: Val) -> Val {
    (
        (op.len() >= 10) &&
        (
            (al_at(op, 0) == 108) &&
            (
                (op == "l.i64.to.ptr") ||
                (
                    (op == "l.ptr.to.i64") ||
                    ((op == "l.val.bits") || ((op == "l.val.from.i64") || (op == "l.fix.word.t0")))
                )
            )
        )
    )
}

/// Records a coalescing preference for a re-typing op with one def and one use: the def prefers the source's
/// register, which linear scan can reuse when the source's interval ends at this instruction (no move). Prepends a
/// `(dv uv)` event, which applies only while the def has no tied hint yet (see xa-air-ra-ev-tied).
pub fn xa_air_ra_iv_copy_hint(uses: Val, defs: Val, tied_ev: Val) -> Val {
    let dv = head(defs)[1];
    let uv = head(uses)[1];
    if (numberp(dv) && numberp(uv) && (uv >= 0)) {
        cons(cons(dv, vec![uv]), tied_ev)
    } else {
        tied_ev
    }
}

/// Walks blocks in RPO order to assign linear positions and accumulate span starts (when `st-p`), instruction
/// metadata, the candidate pure copies `cand` (`d -> u`, see xa-air-ra-cc-roots; `cand-l` lists their defs), cold
/// safepoints, soft fixed-operand uses, the defined vregs (parameters included) for copy-class def counting and, for
/// x86-64 (`x64-p`), two-address hints (secondary ties in `tied2-ev`).
pub fn xa_air_ra_iv_walk_blks(ord: Val, blks: Val, live_in: Val, live_out: Val, id_map: Val, arena_in: Val, cur_pos: Val, st_p: Val, spans: Val, fixed_ev: Val, tied_ev: Val, arena_m: Val, cand: Val, fr_acc: Val, sp_acc: Val, call_acc: Val, clob_acc: Val, ae_acc: Val, fclob_acc: Val, blk_spans: Val, csp_acc: Val, soft_acc: Val, dlist: Val, cand_l: Val, x64_p: Val, tied2_ev: Val) -> Val {
    if ord.is_none() {
        vec![
            spans,
            fixed_ev,
            tied_ev,
            arena_m,
            reverse(fr_acc),
            reverse(sp_acc),
            reverse(call_acc),
            reverse(clob_acc),
            reverse(ae_acc),
            reverse(fclob_acc),
            blk_spans,
            cand,
            reverse(csp_acc),
            soft_acc,
            dlist,
            cand_l,
            cur_pos,
            tied2_ev
        ]
    } else {
        let bid = head(ord);
        let blk = al_vec_ref(blks, bid);
        let blk_start = cur_pos;
        let params = blk[3];
        let minsts = blk[4];
        let astk = (if (arena_in.len() == 0) { None } else { arena_in.get(bid) });
        let in_rid = (if pairp(astk) { head(astk) } else { None });
        let sp1 = if al_truthy(&(st_p)) {
            xa_air_ra_iv_note_start_vids(params, blk_start, xa_air_ra_iv_note_start_vids(al_vec_ref(live_in, bid), blk_start, spans))
        } else {
            spans
        };
        let am0 = xa_air_ra_iv_mark_vids_arena(params, in_rid, arena_m);
        let wres = xa_air_ra_iv_walk_insts(minsts, 0, minsts.len(), blk_start, bid, id_map, astk, st_p, sp1, fixed_ev, tied_ev, am0, cand, None, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, soft_acc, xa_rev_prepend(params, dlist), cand_l, x64_p, blk[2], tied2_ev);
        let blk_end = wres[0];
        let sp2 = if al_truthy(&(st_p)) {
            xa_air_ra_iv_note_start_vids(al_vec_ref(live_out, bid), blk_end, wres[1])
        } else {
            wres[1]
        };
        let bs1 = map_put(blk_spans, bid, cons(blk_start, blk_end));
        xa_air_ra_iv_walk_blks(tail(ord), blks, live_in, live_out, id_map, arena_in, blk_end, st_p, sp2, wres[2], wres[3], wres[4], wres[11], wres[5], wres[6], wres[7], wres[8], wres[9], wres[10], bs1, wres[12], wres[13], wres[14], wres[15], x64_p, wres[16])
    }
}

/// Records a vreg's final `(start . end)` span at its first sighting in the reverse walk (= its last forward position).
pub fn xa_air_ra_iv_note_end(vid: Val, pos: Val, starts: Val, spans: Val) -> Val {
    if spans.contains_key(vid) {
        spans
    } else {
        map_put(spans, vid, cons(starts.get(vid), pos))
    }
}

/// Reverse-walk span ends for every vreg ID in a list at `pos`.
pub fn xa_air_ra_iv_note_end_vids(vids: Val, pos: Val, starts: Val, spans: Val) -> Val {
    if vids.is_none() {
        spans
    } else {
        xa_air_ra_iv_note_end_vids(tail(vids), pos, starts, xa_air_ra_iv_note_end(head(vids), pos, starts, spans))
    }
}

/// Reverse-walk span ends for MIR operands sitting at `pos` (instruction uses).
pub fn xa_air_ra_iv_note_end_uses(uses: Val, pos: Val, starts: Val, spans: Val) -> Val {
    if uses.is_none() {
        spans
    } else {
        xa_air_ra_iv_note_end_uses(tail(uses), pos, starts, xa_air_ra_iv_note_end(head(uses)[1], pos, starts, spans))
    }
}

/// Reverse-walk end update for a normal def at `ipos+1`: the only event that can sit above an already-recorded end,
/// namely an early-clobber def (`ipos`) of the same vreg listed earlier in the same instruction; keeps the maximum.
pub fn xa_air_ra_iv_note_end_max(vid: Val, pos: Val, starts: Val, spans: Val) -> Val {
    let cur = spans.get(vid);
    if cur.is_none() {
        map_put(spans, vid, cons(starts.get(vid), pos))
    } else if (tail(cur) < pos) {
        map_put(spans, vid, cons(head(cur), pos))
    } else {
        spans
    }
}

/// Reverse-walk span ends for def operands (`ipos` for early-clobber, `ipos+1` otherwise).
pub fn xa_air_ra_iv_note_end_defs(defs: Val, ipos: Val, starts: Val, spans: Val) -> Val {
    if defs.is_none() {
        spans
    } else {
        let d = head(defs);
        xa_air_ra_iv_note_end_defs(tail(defs), ipos, starts, if al_eq(d[2], sym("early")) {
            xa_air_ra_iv_note_end(d[1], ipos, starts, spans)
        } else {
            xa_air_ra_iv_note_end_max(d[1], al_wrap((ipos + 1)), starts, spans)
        })
    }
}

/// Visits one block's instructions last-to-first (defs before uses) recording span ends.
pub fn xa_air_ra_iv_rev_insts(minsts: Val, i: Val, blk_start: Val, starts: Val, spans: Val) -> Val {
    if (i < 0) {
        spans
    } else {
        let ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))));
        let mi = al_vec_ref(minsts, i);
        let s1 = xa_air_ra_iv_note_end_defs(mi[2], ipos, starts, spans);
        xa_air_ra_iv_rev_insts(minsts, al_wrap((i - 1)), blk_start, starts, xa_air_ra_iv_note_end_uses(mi[1], ipos, starts, s1))
    }
}

/// Reverse of the forward interval walk over `rord` (reversed block order): live-out, instructions, params
/// (`blk-start+1`), live-in; yields each vreg's `(min . max)` position span with one map insert per vreg.
pub fn xa_air_ra_iv_rev_blks(rord: Val, blks: Val, live_in: Val, live_out: Val, blk_spans: Val, starts: Val, spans: Val) -> Val {
    if rord.is_none() {
        spans
    } else {
        let bid = head(rord);
        let blk = al_vec_ref(blks, bid);
        let bs = blk_spans.get(bid);
        let blk_start = head(bs);
        let minsts = blk[4];
        let s1 = xa_air_ra_iv_note_end_vids(al_vec_ref(live_out, bid), tail(bs), starts, spans);
        let s2 = xa_air_ra_iv_rev_insts(minsts, al_wrap((minsts.len() - 1)), blk_start, starts, s1);
        let s3 = xa_air_ra_iv_note_end_vids(blk[3], al_wrap((blk_start + 1)), starts, s2);
        xa_air_ra_iv_rev_blks(tail(rord), blks, live_in, live_out, blk_spans, starts, xa_air_ra_iv_note_end_vids(al_vec_ref(live_in, bid), blk_start, starts, s3))
    }
}

/// Sorted, deduplicated positions of every instruction that is a call, a safepoint or declares register clobbers.
pub fn xa_air_ra_xp_positions(sp_list: Val, call_list: Val, clob_list: Val) -> Val {
    xa_air_ra_iset_union(
        xa_air_ra_iset_union(xa_air_ra_ensure_iset(sp_list), xa_air_ra_ensure_iset(call_list)),
        xa_air_ra_ensure_iset(xa_air_wproof_term_idxs(clob_list, None))
    )
}

/// Merges position kinds: bit 0 is a safepoint, bit 1 a call, bit 2 a cold safepoint, and bit 3 any crossing.
/// The last bit preserves explicit-clobber-only positions in the compact interval record.
pub fn xa_air_ra_xp_kinds(ips: Val, sps: Val, calls: Val, csps: Val, acc: Val) -> Val {
    if ips.is_none() {
        reverse(acc)
    } else {
        let p = head(ips);
        let s1 = xa_macho_adv_ints(sps, p);
        let c1 = xa_macho_adv_ints(calls, p);
        let k1 = xa_macho_adv_ints(csps, p);
        xa_air_ra_xp_kinds(tail(ips), s1, c1, k1, cons(
            (((if (pairp(s1) && (head(s1) == p)) { 9 } else { 8 }) | (if (pairp(c1) && (head(c1) == p)) { 2 } else { 0 })) | (if (pairp(k1) && (head(k1) == p)) { 4 } else { 0 })),
            acc
        ))
    }
}

/// Collects the positions ipv[k..] below `hi`, OR-ing their kind bits; returns `(bits . positions-reversed)`.
pub fn xa_air_ra_xp_range_scan(hi: Val, ipv: Val, kv: Val, k: Val, n: Val, bits: Val, acc: Val) -> Val {
    if ((k >= n) || (al_vec_ref(ipv, k) >= hi)) {
        cons(bits, acc)
    } else {
        xa_air_ra_xp_range_scan(hi, ipv, kv, al_wrap((k + 1)), n, (bits | al_vec_ref(kv, k)), cons(al_vec_ref(ipv, k), acc))
    }
}

/// Crossing scan of one vreg over its ascending live ranges `rs`: the interesting positions strictly inside a range.
/// Returns `(kind-bits . positions)`, positions ascending.
pub fn xa_air_ra_xp_ranges(rs: Val, ipv: Val, kv: Val, n: Val, bits: Val, acc: Val) -> Val {
    if rs.is_none() {
        cons(bits, reverse(acc))
    } else {
        let r = xa_air_ra_xp_range_scan(tail(head(rs)), ipv, kv, xa_air_ra_vec_first_gt(ipv, head(head(rs)), 0, n), n, bits, acc);
        xa_air_ra_xp_ranges(tail(rs), ipv, kv, n, head(r), tail(r))
    }
}

/// Builds the crossing context `(vec ipv kv)` (interesting positions and their kind bits) from the interval walk
/// results, or nil when the function has no call, safepoint or clobbering instruction. Cold-safepoint positions
/// (`csp-list`) get kind bit 4.
pub fn xa_air_ra_xp_context(sp_list: Val, call_list: Val, clob_list: Val, csp_list: Val) -> Val {
    let sps = xa_air_ra_ensure_iset(sp_list);
    let calls = xa_air_ra_ensure_iset(call_list);
    let csps = xa_air_ra_ensure_iset(csp_list);
    let ips = xa_air_ra_iset_union(xa_air_ra_xp_positions(sps, calls, clob_list), csps);
    if ips.is_none() {
        None
    } else {
        vec![xa_air_list_to_vec(ips), xa_air_list_to_vec(xa_air_ra_xp_kinds(ips, sps, calls, csps, None))]
    }
}

/// Linear positions of the cold-safepoint instructions (MIR flag 256: GC and caller-saved clobbers only on an
/// out-of-line slow path whose live caller-saved registers the backend saves per the RA save plan), ascending.
pub fn xa_air_ra_csp_positions(ord: Val, blks: Val, blk_spans: Val, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else {
        let bid = head(ord);
        let bs = blk_spans.get(bid);
        let minsts = (al_vec_ref(blks, bid))[4];
        xa_air_ra_csp_positions(tail(ord), blks, blk_spans, (if bs.is_none() { acc } else { xa_air_ra_csp_insts(minsts, 0, minsts.len(), head(bs), acc) }))
    }
}

/// Prepends the positions of one block's cold-safepoint instructions (reversed accumulation).
pub fn xa_air_ra_csp_insts(minsts: Val, i: Val, n: Val, blk_start: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_ra_csp_insts(minsts, al_wrap((i + 1)), n, blk_start, if (((al_vec_ref(minsts, i))[4] & 256) == 0) {
            acc
        } else {
            cons(al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1)))))), acc)
        })
    }
}

/// Whether `val` spills may take GC slots: only when the frame is counted anyway, exactly the frame finalizer's test
/// minus its own GC-slot term. Cold safepoints are left out: a GC-capable one already sets the MIR has-safepoint flag,
/// and a nogc one keeps the frame uncounted, so a GC-slot spill there would force a counted frame on an `r12`/`r13`
/// unlocked no-heap-regs function.
pub fn xa_air_ra_allow_gc_spill_p(mfn: Val, catch_p: Val, sps: Val) -> Val {
    if (!mfn[4].is_none()) {
        true
    } else {
        al_or((if al_truthy(&(catch_p)) { (!mfn[5].is_none()) } else { None }), || (!sps.is_none()))
    }
}

/// Prepends the partner events of one edge-copy list (`(dst . src)` to `ein`, `(src . dst)` to `eout`; self-copies
/// skipped).
pub fn xa_air_ra_ec_partner_pairs(pairs: Val, ein: Val, eout: Val) -> Val {
    if pairs.is_none() {
        cons(ein, eout)
    } else {
        let d = head(head(pairs));
        let sv = tail(head(pairs));
        if (d == sv) {
            xa_air_ra_ec_partner_pairs(tail(pairs), ein, eout)
        } else {
            xa_air_ra_ec_partner_pairs(tail(pairs), cons(cons(d, sv), ein), cons(cons(sv, d), eout))
        }
    }
}

/// Prepends the partner events of every pair of one block's outgoing edge-copy lists.
pub fn xa_air_ra_ec_partner_ecs(ecs: Val, ein: Val, eout: Val) -> Val {
    if ecs.is_none() {
        cons(ein, eout)
    } else {
        let r = xa_air_ra_ec_partner_pairs(nth(1, head(ecs)), ein, eout);
        xa_air_ra_ec_partner_ecs(tail(ecs), head(r), tail(r))
    }
}

/// Edge-copy partner events over the block order, each list sorted by vid (program order kept per vid): `(ein . eout)`
/// with `(param . vreg copied into it)` and `(vreg . param it is copied into)` events (copy-coalescing hints for linear
/// scan, folded per vreg by xa-air-ra-ev-uniq).
pub fn xa_air_ra_ec_partner_maps(ord: Val, blks: Val, ein: Val, eout: Val) -> Val {
    if ord.is_none() {
        cons(xa_air_ra_sort_car(reverse(ein)), xa_air_ra_sort_car(reverse(eout)))
    } else {
        let r = xa_air_ra_ec_partner_ecs((al_vec_ref(blks, head(ord)))[6], ein, eout);
        xa_air_ra_ec_partner_maps(tail(ord), blks, head(r), tail(r))
    }
}

/// Prepends range [lo, hi] to the ascending ranges `rest` (all after it), merging when the first one starts at hi+1.
pub fn xa_air_ra_rng_add(lo: Val, hi: Val, rest: Val) -> Val {
    if (pairp(rest) && (al_wrap((hi + 1)) >= head(head(rest)))) {
        cons(cons(lo, xa_air_ra_max2(hi, tail(head(rest)))), tail(rest))
    } else {
        cons(cons(lo, hi), rest)
    }
}

/// Opens a run of `vid` ending at `hi` (its last position in the current block).
pub fn xa_air_ra_rng_open(vid: Val, hi: Val, rng: Val) -> Val {
    let ent = rng.get(vid);
    if ent.is_none() {
        map_put(rng, vid, vec![true, hi, None, hi])
    } else if al_truthy(&(ent[0])) {
        rng
    } else {
        map_put(rng, vid, vec![true, hi, ent[2], ent[3]])
    }
}

/// Closes `vid`'s open run at `lo`; with no open run, adds [lo, hi0] (a dead def or parameter) unless already covered.
pub fn xa_air_ra_rng_close(vid: Val, lo: Val, hi0: Val, rng: Val) -> Val {
    let ent = rng.get(vid);
    if ent.is_none() {
        map_put(rng, vid, vec![None, 0, vec![cons(lo, hi0)], hi0])
    } else if al_truthy(&(ent[0])) {
        map_put(rng, vid, vec![None, 0, xa_air_ra_rng_add(lo, ent[1], ent[2]), ent[3]])
    } else if (pairp(ent[2]) && (head(head(ent[2])) <= lo) && (hi0 <= tail(head(ent[2])))) {
        rng
    } else {
        map_put(rng, vid, vec![None, 0, xa_air_ra_rng_add(lo, hi0, ent[2]), ent[3]])
    }
}

/// Removes key `k` from a small association list `al` (preserving order of remaining entries).
pub fn xa_air_ra_alist_del_int(k: Val, al: Val, acc: Val) -> Val {
    if al.is_none() {
        reverse(acc)
    } else if (head(head(al)) == k) {
        xa_rev_prepend(acc, tail(al))
    } else {
        xa_air_ra_alist_del_int(k, tail(al), cons(head(al), acc))
    }
}

/// Looks up `vid` in hybrid block-local map `lm` (nil, small assoc list, or map).
pub fn xa_air_ra_lm_get(lm: Val, vid: Val) -> Val {
    if lm.is_none() {
        None
    } else if pairp(lm) {
        xa_air_ra_alist_get_int(vid, lm)
    } else {
        lm.get(vid)
    }
}

/// Inserts absent `vid -> pos` into hybrid block-local map `lm` (promoting to map past 16 entries).
pub fn xa_air_ra_lm_put(lm: Val, nlm: Val, vid: Val, pos: Val) -> Val {
    if (lm.is_none() || pairp(lm)) {
        if (nlm < 16) {
            cons(cons(vid, pos), lm)
        } else {
            map_put(xa_be_leaf_ut_al_map(lm, HashMap::new()), vid, pos)
        }
    } else {
        map_put(lm, vid, pos)
    }
}

/// Deletes `vid` from hybrid block-local map `lm`.
pub fn xa_air_ra_lm_del(lm: Val, vid: Val) -> Val {
    if lm.is_none() {
        None
    } else if pairp(lm) {
        xa_air_ra_alist_del_int(vid, lm, None)
    } else {
        map_del(lm, vid)
    }
}

/// Returns all keys currently held in hybrid block-local map `lm`.
pub fn xa_air_ra_lm_keys(lm: Val) -> Val {
    if lm.is_none() {
        None
    } else if pairp(lm) {
        xa_ffi_cstr_saved_regs(lm, None)
    } else {
        map_keys(lm)
    }
}

/// Backward walk over one block, closing defs before opening uses at each instruction. Keep both
/// operand cursors to load each MIR instruction once. `i` counts instructions not yet loaded.
// local
fn xa_air_ra_rngl_insts(minsts: Vec<Val>, i: i64, defs: Val, uses: Val, ipos: i64, rng: Val, lm: Val, nlm: Val, lout: Val) -> Val {
    if pairp(defs) {
        let d = head(defs);
        let vid = d[1];
        let p = (if al_eq(d[2], sym("early")) { ipos } else { al_wrap((ipos + 1)) });
        let h = (if (nlm == 0) { None } else { xa_air_ra_lm_get(lm, vid) });
        if h.is_none() {
            xa_air_ra_rngl_insts(minsts, i, tail(defs), uses, ipos, xa_air_ra_rng_close(vid, p, p, rng), lm, nlm, lout)
        } else {
            xa_air_ra_rngl_insts(minsts, i, tail(defs), uses, ipos, rng, xa_air_ra_lm_del(lm, vid), al_wrap((nlm - 1)), cons(cons(vid, cons(p, h)), lout))
        }
    } else if pairp(uses) {
        let vid = head(uses)[1];
        if ((nlm > 0) && (!((xa_air_ra_lm_get(lm, vid)).is_none()))) {
            xa_air_ra_rngl_insts(minsts, i, None, tail(uses), ipos, rng, lm, nlm, lout)
        } else {
            let ent = rng.get(vid);
            if ((!ent.is_none()) && al_truthy(&(ent[0]))) {
                xa_air_ra_rngl_insts(minsts, i, None, tail(uses), ipos, rng, lm, nlm, lout)
            } else {
                xa_air_ra_rngl_insts(minsts, i, None, tail(uses), ipos, rng, xa_air_ra_lm_put(lm, nlm, vid, ipos), al_wrap((nlm + 1)), lout)
            }
        }
    } else if (i <= 0) {
        vec![rng, lm, nlm, lout]
    } else {
        let j = al_wrap((i - 1));
        let mi = al_vec_ref(minsts, j);
        xa_air_ra_rngl_insts(minsts, j, mi[2], mi[1], al_wrap((ipos - 2)), rng, lm, nlm, lout)
    }
}

/// Closes the runs of the block parameters `ps` at block start `bs` (a never-sighted one covers [bs, bs+1]); returns
/// `(vec rng lm nlm lout)`.
pub fn xa_air_ra_rngl_params(ps: Val, bs: Val, rng: Val, lm: Val, nlm: Val, lout: Val) -> Val {
    if ps.is_none() {
        vec![rng, lm, nlm, lout]
    } else {
        let v = head(ps);
        let h = (if (nlm == 0) { None } else { xa_air_ra_lm_get(lm, v) });
        if h.is_none() {
            xa_air_ra_rngl_params(tail(ps), bs, xa_air_ra_rng_close(v, bs, al_wrap((bs + 1)), rng), lm, nlm, lout)
        } else {
            xa_air_ra_rngl_params(tail(ps), bs, rng, xa_air_ra_lm_del(lm, v), al_wrap((nlm - 1)), cons(cons(v, cons(bs, h)), lout))
        }
    }
}

/// Moves the local run of `vid` opened at `h` into `rng` (it continues into the previous block).
pub fn xa_air_ra_rngl_transfer(vid: Val, h: Val, rng: Val) -> Val {
    let ent = rng.get(vid);
    if ent.is_none() {
        map_put(rng, vid, vec![true, h, None, h])
    } else {
        map_put(rng, vid, vec![true, h, ent[2], xa_air_ra_max2(h, ent[3])])
    }
}

/// Closes at `bs` the runs of the live-in vregs `a` that are not live out of the previous block (local runs emit a
/// segment; parameters are already closed); returns `(vec rng lout nloc)`, `nloc` counting the local runs closed.
pub fn xa_air_ra_rngl_close_ins(a: Val, bs: Val, params: Val, rng: Val, lm: Val, lout: Val, nloc: Val) -> Val {
    if a.is_none() {
        vec![rng, lout, nloc]
    } else {
        let v = head(a);
        let h = (if lm.is_none() { None } else { xa_air_ra_lm_get(lm, v) });
        if (!h.is_none()) {
            xa_air_ra_rngl_close_ins(tail(a), bs, params, rng, lm, cons(cons(v, cons(bs, h)), lout), al_wrap((nloc + 1)))
        } else if ((!params.is_none()) && al_truthy(&(xa_air_l_dual_has_ix_p(v, params)))) {
            xa_air_ra_rngl_close_ins(tail(a), bs, params, rng, lm, lout, nloc)
        } else {
            xa_air_ra_rngl_close_ins(tail(a), bs, params, xa_air_ra_rng_close(v, bs, bs, rng), lm, lout, nloc)
        }
    }
}

/// Opens runs for every vreg of `vids` at `hi`.
pub fn xa_air_ra_rng_open_vids(vids: Val, hi: Val, rng: Val) -> Val {
    if vids.is_none() {
        rng
    } else {
        xa_air_ra_rng_open_vids(tail(vids), hi, xa_air_ra_rng_open(head(vids), hi, rng))
    }
}

/// Fast-path block boundary when `lm` is empty and the block has no parameters (zero `lm` or `params` checks).
pub fn xa_air_ra_rngl_boundary_fast(a: Val, b: Val, bs: Val, hi: Val, rng: Val) -> Val {
    if a.is_none() {
        xa_air_ra_rng_open_vids(b, hi, rng)
    } else if b.is_none() {
        xa_air_ra_rngl_close_ins_fast(a, bs, rng)
    } else if (head(a) == head(b)) {
        xa_air_ra_rngl_boundary_fast(tail(a), tail(b), bs, hi, rng)
    } else if (head(a) < head(b)) {
        xa_air_ra_rngl_boundary_fast(tail(a), b, bs, hi, xa_air_ra_rng_close(head(a), bs, bs, rng))
    } else {
        xa_air_ra_rngl_boundary_fast(a, tail(b), bs, hi, xa_air_ra_rng_open(head(b), hi, rng))
    }
}

/// Fast-path close of live-in vregs `a` at `bs` when `lm` and `params` are both empty.
pub fn xa_air_ra_rngl_close_ins_fast(a: Val, bs: Val, rng: Val) -> Val {
    if a.is_none() {
        rng
    } else {
        xa_air_ra_rngl_close_ins_fast(tail(a), bs, xa_air_ra_rng_close(head(a), bs, bs, rng))
    }
}

/// Block boundary at `bs`: merges the sorted live-in set `a` of the block starting there (local runs `lm`) with the
/// sorted live-out set `b` of the block before it (ending at `hi` + 1). A run in both stays open (a local one moves into
/// `rng`), one only live-in closes at `bs`, a vreg only live-out opens a run at `hi`. Returns `(vec rng lout nloc)`.
pub fn xa_air_ra_rngl_boundary(a: Val, b: Val, bs: Val, hi: Val, params: Val, rng: Val, lm: Val, lout: Val, nloc: Val) -> Val {
    if a.is_none() {
        vec![xa_air_ra_rng_open_vids(b, hi, rng), lout, nloc]
    } else if b.is_none() {
        xa_air_ra_rngl_close_ins(a, bs, params, rng, lm, lout, nloc)
    } else if (head(a) == head(b)) {
        let v = head(a);
        let h = (if lm.is_none() { None } else { xa_air_ra_lm_get(lm, v) });
        if (!h.is_none()) {
            xa_air_ra_rngl_boundary(tail(a), tail(b), bs, hi, params, xa_air_ra_rngl_transfer(v, h, rng), lm, lout, al_wrap((nloc + 1)))
        } else if ((!params.is_none()) && al_truthy(&(xa_air_l_dual_has_ix_p(v, params)))) {
            xa_air_ra_rngl_boundary(tail(a), tail(b), bs, hi, params, xa_air_ra_rng_open(v, hi, rng), lm, lout, nloc)
        } else {
            xa_air_ra_rngl_boundary(tail(a), tail(b), bs, hi, params, rng, lm, lout, nloc)
        }
    } else if (head(a) < head(b)) {
        let v = head(a);
        let h = (if lm.is_none() { None } else { xa_air_ra_lm_get(lm, v) });
        if (!h.is_none()) {
            xa_air_ra_rngl_boundary(tail(a), b, bs, hi, params, rng, lm, cons(cons(v, cons(bs, h)), lout), al_wrap((nloc + 1)))
        } else if ((!params.is_none()) && al_truthy(&(xa_air_l_dual_has_ix_p(v, params)))) {
            xa_air_ra_rngl_boundary(tail(a), b, bs, hi, params, rng, lm, lout, nloc)
        } else {
            xa_air_ra_rngl_boundary(tail(a), b, bs, hi, params, xa_air_ra_rng_close(v, bs, bs, rng), lm, lout, nloc)
        }
    } else {
        xa_air_ra_rngl_boundary(a, tail(b), bs, hi, params, xa_air_ra_rng_open(head(b), hi, rng), lm, lout, nloc)
    }
}

/// Local runs of `ks` (keys of `lm`) not in the sorted live-in set `ins` (only with inconsistent liveness): they stay
/// open into the previous block (moved into `rng`), or close at position 0 after the entry block (`entry-p`, segments).
pub fn xa_air_ra_rngl_leftovers(ks: Val, ins: Val, lm: Val, entry_p: Val, rng: Val, lout: Val) -> Val {
    if ks.is_none() {
        cons(rng, lout)
    } else if al_truthy(&(xa_air_l_dual_has_ix_p(head(ks), ins))) {
        xa_air_ra_rngl_leftovers(tail(ks), ins, lm, entry_p, rng, lout)
    } else if al_truthy(&(entry_p)) {
        xa_air_ra_rngl_leftovers(tail(ks), ins, lm, entry_p, rng, cons(cons(head(ks), cons(0, xa_air_ra_lm_get(lm, head(ks)))), lout))
    } else {
        xa_air_ra_rngl_leftovers(tail(ks), ins, lm, entry_p, xa_air_ra_rngl_transfer(head(ks), xa_air_ra_lm_get(lm, head(ks)), rng), lout)
    }
}

/// Walks `rord`, the reversed linear block order (instructions, parameters, then the boundary with the block before),
/// threading the range map `rng` and the local segments `lout`; returns `(rng . lout)`.
pub fn xa_air_ra_rng_blks(rord: Val, blks: Val, live_in: Val, live_out: Val, blk_spans: Val, rng: Val, lout: Val) -> Val {
    if rord.is_none() {
        cons(rng, lout)
    } else {
        let bid = head(rord);
        let bs = head(blk_spans.get(bid));
        let blk = al_vec_ref(blks, bid);
        let minsts = blk[4];
        let n = minsts.len();
        let params = blk[3];
        let r1 = if (n == 0) {
            vec![rng, None, 0, lout]
        } else {
            xa_air_ra_rngl_insts(minsts, n, None, None, al_wrap((bs + al_wrap((2 * al_wrap((n + 1)))))), rng, None, 0, lout)
        };
        let r2 = if params.is_none() {
            r1
        } else {
            xa_air_ra_rngl_params(params, bs, r1[0], r1[1], r1[2], r1[3])
        };
        let rng2 = r2[0];
        let lm = r2[1];
        let nlm = r2[2];
        let lout2 = r2[3];
        let ins = al_vec_ref(live_in, bid);
        let nxt = tail(rord);
        if ((nlm == 0) && params.is_none()) {
            let rng3 = if nxt.is_none() {
                xa_air_ra_rngl_close_ins_fast(ins, bs, rng2)
            } else {
                xa_air_ra_rngl_boundary_fast(ins, al_vec_ref(live_out, head(nxt)), bs, al_wrap((bs - 1)), rng2)
            };
            xa_air_ra_rng_blks(nxt, blks, live_in, live_out, blk_spans, rng3, lout2)
        } else {
            let r3 = if nxt.is_none() {
                xa_air_ra_rngl_close_ins(ins, bs, params, rng2, lm, lout2, 0)
            } else {
                xa_air_ra_rngl_boundary(ins, al_vec_ref(live_out, head(nxt)), bs, al_wrap((bs - 1)), params, rng2, lm, lout2, 0)
            };
            let r4 = if (r3[2] < nlm) {
                xa_air_ra_rngl_leftovers(xa_air_ra_lm_keys(lm), ins, lm, nxt.is_none(), r3[0], r3[1])
            } else {
                cons(r3[0], r3[1])
            };
            xa_air_ra_rng_blks(nxt, blks, live_in, live_out, blk_spans, head(r4), tail(r4))
        }
    }
}

/// Live ranges of a multi-block function (see the section comment): `(rng . segs)`, the range map of the runs crossing
/// a block boundary and the block-local segments `(vid lo . hi)` sorted by vid (ascending positions per vid).
pub fn xa_air_ra_rng_build(rord: Val, blks: Val, live_in: Val, live_out: Val, blk_spans: Val) -> Val {
    let b0 = head(rord);
    let r = xa_air_ra_rng_blks(rord, blks, live_in, live_out, blk_spans, xa_air_ra_rng_open_vids(al_vec_ref(live_out, b0), al_wrap((tail(blk_spans.get(b0)) - 1)), HashMap::new()), None);
    cons(head(r), xa_air_ra_sort_car(tail(r)))
}

/// Opens runs in `rh` for every vreg of `vids` at `hi`, initializing `emax` (`rh[nv+v]`) if not yet higher.
// local
// !unique: rh: !i64-vec, -> !i64-vec
fn xa_air_ra_rngd_open_vids(vids: Val, hi: i64, nv: i64, rh: Vec<i64>) -> Vec<i64> {
    if vids.is_none() {
        rh
    } else {
        let v = head(vids);
        if (al_vec_ref(rh, v) >= 0) {
            xa_air_ra_rngd_open_vids(tail(vids), hi, nv, rh)
        } else {
            let rh1: Vec<i64> = i64_vec_set(rh, v, hi); // !unique
            let ek = al_wrap((nv + v));
            xa_air_ra_rngd_open_vids(tail(vids), hi, nv, (if (al_vec_ref(rh1, ek) < hi) { i64_vec_set(rh1, ek, hi) } else { rh1 }))
        }
    }
}

/// Closes live-in vregs `a` at `bs` (entry boundary, skipping `params` already closed by `xa-air-ra-rngd-params`).
// local
// !unique: rh: !i64-vec, rr: !vec
fn xa_air_ra_rngd_close_ins(a: Val, bs: i64, params: Val, nv: i64, nxt: Val, ctx: Val, rh: Vec<i64>, rr: Vec<Val>) -> Val {
    if a.is_none() {
        xa_air_ra_rngd_blks(nxt, nv, ctx, rh, rr)
    } else {
        let v = head(a);
        if ((!params.is_none()) && al_truthy(&(xa_air_l_dual_has_ix_p(v, params)))) {
            xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, rh, rr)
        } else {
            let oh = al_vec_ref(rh, v);
            if (oh >= 0) {
                xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, i64_vec_set(rh, v, -1), vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v))))
            } else {
                let rs = al_vec_ref(rr, v);
                if (pairp(rs) && (head(head(rs)) <= bs) && (bs <= tail(head(rs)))) {
                    xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, rh, rr)
                } else {
                    let ek = al_wrap((nv + v));
                    xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, (if (al_vec_ref(rh, ek) < bs) { i64_vec_set(rh, ek, bs) } else { rh }), vec_set(rr, v, xa_air_ra_rng_add(bs, bs, rs)))
                }
            }
        }
    }
}

/// Merges sorted live-in `a` and predecessor live-out `b` at block boundary `bs` (previous block ends at `hi = bs - 1`).
// local
// !unique: rh: !i64-vec, rr: !vec
fn xa_air_ra_rngd_boundary(a: Val, b: Val, bs: i64, hi: i64, params: Val, nv: i64, nxt: Val, ctx: Val, rh: Vec<i64>, rr: Vec<Val>) -> Val {
    if a.is_none() {
        xa_air_ra_rngd_blks(nxt, nv, ctx, xa_air_ra_rngd_open_vids(b, hi, nv, rh), rr)
    } else if b.is_none() {
        xa_air_ra_rngd_close_ins(a, bs, params, nv, nxt, ctx, rh, rr)
    } else if (head(a) == head(b)) {
        let v = head(a);
        if ((!params.is_none()) &&
            al_truthy(&(xa_air_l_dual_has_ix_p(v, params))) &&
            (al_vec_ref(rh, v) < 0)) {
            let rh1: Vec<i64> = i64_vec_set(rh, v, hi); // !unique
            let ek = al_wrap((nv + v));
            xa_air_ra_rngd_boundary(tail(a), tail(b), bs, hi, params, nv, nxt, ctx, (if (al_vec_ref(rh1, ek) < hi) { i64_vec_set(rh1, ek, hi) } else { rh1 }), rr)
        } else {
            xa_air_ra_rngd_boundary(tail(a), tail(b), bs, hi, params, nv, nxt, ctx, rh, rr)
        }
    } else if (head(a) < head(b)) {
        let v = head(a);
        if ((!params.is_none()) && al_truthy(&(xa_air_l_dual_has_ix_p(v, params)))) {
            xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr)
        } else {
            let oh = al_vec_ref(rh, v);
            if (oh >= 0) {
                xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, i64_vec_set(rh, v, -1), vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v))))
            } else {
                let rs = al_vec_ref(rr, v);
                if (pairp(rs) && (head(head(rs)) <= bs) && (bs <= tail(head(rs)))) {
                    xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr)
                } else {
                    let ek = al_wrap((nv + v));
                    xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, (if (al_vec_ref(rh, ek) < bs) { i64_vec_set(rh, ek, bs) } else { rh }), vec_set(rr, v, xa_air_ra_rng_add(bs, bs, rs)))
                }
            }
        }
    } else {
        let v = head(b);
        if (al_vec_ref(rh, v) >= 0) {
            xa_air_ra_rngd_boundary(a, tail(b), bs, hi, params, nv, nxt, ctx, rh, rr)
        } else {
            let rh1: Vec<i64> = i64_vec_set(rh, v, hi); // !unique
            let ek = al_wrap((nv + v));
            xa_air_ra_rngd_boundary(a, tail(b), bs, hi, params, nv, nxt, ctx, (if (al_vec_ref(rh1, ek) < hi) { i64_vec_set(rh1, ek, hi) } else { rh1 }), rr)
        }
    }
}

/// Dispatches to entry close-ins or inter-block boundary after closing block parameters.
// local
// !unique: rh: !i64-vec, rr: !vec
fn xa_air_ra_rngd_after_params(nv: i64, bctx: Val, ctx: Val, rh: Vec<i64>, rr: Vec<Val>) -> Val {
    let bs = bctx[0];
    let params = bctx[1];
    let nxt = bctx[2];
    let ins = al_vec_ref(ctx[1], bctx[3]);
    if nxt.is_none() {
        xa_air_ra_rngd_close_ins(ins, bs, params, nv, nxt, ctx, rh, rr)
    } else {
        xa_air_ra_rngd_boundary(ins, al_vec_ref(ctx[2], head(nxt)), bs, al_wrap((bs - 1)), params, nv, nxt, ctx, rh, rr)
    }
}

/// Closes block parameters `ps` at `[bs, bs+1]` in `rh`/`rr` and continues to the block boundary.
// local
// !unique: rh: !i64-vec, rr: !vec
fn xa_air_ra_rngd_params(ps: Val, bs: i64, nv: i64, bctx: Val, ctx: Val, rh: Vec<i64>, rr: Vec<Val>) -> Val {
    if ps.is_none() {
        xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr)
    } else {
        let v = head(ps);
        let oh = al_vec_ref(rh, v);
        if (oh >= 0) {
            xa_air_ra_rngd_params(tail(ps), bs, nv, bctx, ctx, i64_vec_set(rh, v, -1), vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v))))
        } else {
            let rs = al_vec_ref(rr, v);
            let hi0 = al_wrap((bs + 1));
            if (pairp(rs) && (head(head(rs)) <= bs) && (hi0 <= tail(head(rs)))) {
                xa_air_ra_rngd_params(tail(ps), bs, nv, bctx, ctx, rh, rr)
            } else {
                let ek = al_wrap((nv + v));
                xa_air_ra_rngd_params(tail(ps), bs, nv, bctx, ctx, (if (al_vec_ref(rh, ek) < hi0) { i64_vec_set(rh, ek, hi0) } else { rh }), vec_set(rr, v, xa_air_ra_rng_add(bs, hi0, rs)))
            }
        }
    }
}

/// Walks one block's instructions backward, updating `rh` and `rr` directly in place (zero HAMT or local-map churn).
// local
// !unique: rh: !i64-vec, rr: !vec
fn xa_air_ra_rngd_insts(minsts: Vec<Val>, i: i64, defs: Val, uses: Val, ipos: i64, nv: i64, bctx: Val, ctx: Val, rh: Vec<i64>, rr: Vec<Val>) -> Val {
    if pairp(defs) {
        let d = head(defs);
        let vid = d[1];
        let p = (if al_eq(d[2], sym("early")) { ipos } else { al_wrap((ipos + 1)) });
        let oh = al_vec_ref(rh, vid);
        if (oh >= 0) {
            xa_air_ra_rngd_insts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, i64_vec_set(rh, vid, -1), vec_set(rr, vid, xa_air_ra_rng_add(p, oh, al_vec_ref(rr, vid))))
        } else {
            let rs = al_vec_ref(rr, vid);
            if (pairp(rs) && (head(head(rs)) <= p) && (p <= tail(head(rs)))) {
                xa_air_ra_rngd_insts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, rh, rr)
            } else {
                let ek = al_wrap((nv + vid));
                xa_air_ra_rngd_insts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, (if (al_vec_ref(rh, ek) < p) { i64_vec_set(rh, ek, p) } else { rh }), vec_set(rr, vid, xa_air_ra_rng_add(p, p, rs)))
            }
        }
    } else if pairp(uses) {
        let vid = head(uses)[1];
        if (al_vec_ref(rh, vid) >= 0) {
            xa_air_ra_rngd_insts(minsts, i, None, tail(uses), ipos, nv, bctx, ctx, rh, rr)
        } else {
            let rh1: Vec<i64> = i64_vec_set(rh, vid, ipos); // !unique
            let ek = al_wrap((nv + vid));
            xa_air_ra_rngd_insts(minsts, i, None, tail(uses), ipos, nv, bctx, ctx, (if (al_vec_ref(rh1, ek) < ipos) { i64_vec_set(rh1, ek, ipos) } else { rh1 }), rr)
        }
    } else if (i <= 0) {
        let params = bctx[1];
        if params.is_none() {
            xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr)
        } else {
            xa_air_ra_rngd_params(params, bctx[0], nv, bctx, ctx, rh, rr)
        }
    } else {
        let j = al_wrap((i - 1));
        let mi = al_vec_ref(minsts, j);
        xa_air_ra_rngd_insts(minsts, j, mi[2], mi[1], al_wrap((ipos - 2)), nv, bctx, ctx, rh, rr)
    }
}

/// Walks reversed block order `rord` threading in-place `rh` (`!i64-vec`) and `rr` (`!vec`); returns `(vec 'dense nv rh rr)`.
// local
// !unique: rh: !i64-vec, rr: !vec
fn xa_air_ra_rngd_blks(rord: Val, nv: i64, ctx: Val, rh: Vec<i64>, rr: Vec<Val>) -> Val {
    if rord.is_none() {
        vec![sym("dense"), nv, rh, rr]
    } else {
        let bid = head(rord);
        let nxt = tail(rord);
        let bs = head(ctx[3].get(bid));
        let blk = al_vec_ref(ctx[0], bid);
        let minsts = blk[4];
        let n = minsts.len();
        let params = blk[3];
        let bctx = vec![bs, params, nxt, bid];
        if (n > 0) {
            xa_air_ra_rngd_insts(minsts, n, None, None, al_wrap((bs + al_wrap((2 * al_wrap((n + 1)))))), nv, bctx, ctx, rh, rr)
        } else if params.is_none() {
            xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr)
        } else {
            xa_air_ra_rngd_params(params, bs, nv, bctx, ctx, rh, rr)
        }
    }
}

/// Dense live-range builder for functions with `nv <= 4000` dense vreg IDs: returns `((vec 'dense nv rh rr) . nil)`.
pub fn xa_air_ra_rngd_build(rord: Val, blks: Val, live_in: Val, live_out: Val, blk_spans: Val, nv: Val) -> Val {
    let b0 = head(rord);
    let ctx = vec![blks, live_in, live_out, blk_spans];
    let rh0: Vec<i64> = xa_air_ra_rngd_open_vids(al_vec_ref(live_out, b0), al_wrap((tail(blk_spans.get(b0)) - 1)), nv, vec![-1; (al_wrap((2 * nv))) as usize]); // !unique
    cons(xa_air_ra_rngd_blks(rord, nv, ctx, rh0, apply(vec, xa_air_w13b_n_nils(nv, None))), None)
}

/// Dense equivalent of `xa-air-ra-rng-join` reading directly from `(vec 'dense nv rh rr)` in O(1).
pub fn xa_air_ra_rng_join_dense(dr: Val, vid: Val) -> Val {
    let nv = dr[1];
    let rh = dr[2];
    let em = al_vec_ref(rh, al_wrap((nv + vid)));
    if (em < 0) {
        None
    } else {
        let oh = al_vec_ref(rh, vid);
        let rs = al_vec_ref(dr[3], vid);
        cons((if (oh >= 0) { xa_air_ra_rng_add(0, oh, rs) } else { rs }), em)
    }
}

/// Union of two ascending range lists, merging overlapping or adjacent (hi + 1 >= lo) ranges.
pub fn xa_air_ra_rng_union(a: Val, b: Val, acc: Val) -> Val {
    if (a.is_none() && b.is_none()) {
        reverse(acc)
    } else {
        let take_a = (b.is_none() || (pairp(a) && (head(head(a)) <= head(head(b)))));
        let r = (if al_truthy(&(take_a)) { head(a) } else { head(b) });
        xa_air_ra_rng_union((if al_truthy(&(take_a)) { tail(a) } else { a }), (if al_truthy(&(take_a)) { b } else { tail(b) }), if (pairp(acc) && (al_wrap((tail(head(acc)) + 1)) >= head(r))) {
            cons(cons(head(head(acc)), xa_air_ra_max2(tail(head(acc)), tail(r))), tail(acc))
        } else {
            cons(r, acc)
        })
    }
}

/// The leading local segments of `vid` in `segs` as an ascending range list (in reverse in `acc` until done).
pub fn xa_air_ra_lseg_take(segs: Val, vid: Val, acc: Val) -> Val {
    if (pairp(segs) && (head(head(segs)) == vid)) {
        xa_air_ra_lseg_take(tail(segs), vid, cons(tail(head(segs)), acc))
    } else {
        reverse(acc)
    }
}

/// Largest end of the ranges `rs`, at least `m`.
pub fn xa_air_ra_ranges_max_hi(rs: Val, m: Val) -> Val {
    if rs.is_none() {
        m
    } else {
        xa_air_ra_ranges_max_hi(tail(rs), xa_air_ra_max2(m, tail(head(rs))))
    }
}

/// Ranges and last position `(rs . emax)` of a vreg from its range map entry `rent` (or nil) and its block-local
/// segments `locs` (an ascending range list, or nil).
pub fn xa_air_ra_rng_join(rent: Val, locs: Val) -> Val {
    if locs.is_none() {
        if rent.is_none() {
            None
        } else {
            cons(xa_air_ra_rng_final(rent), rent[3])
        }
    } else if rent.is_none() {
        if tail(locs).is_none() {
            cons(locs, tail(head(locs)))
        } else {
            let u = xa_air_ra_rng_union(locs, None, None);
            cons(u, xa_air_ra_ranges_max_hi(u, -1))
        }
    } else {
        cons(
            xa_air_ra_rng_union(xa_air_ra_rng_final(rent), locs, None),
            xa_air_ra_ranges_max_hi(locs, rent[3])
        )
    }
}

/// Final ascending ranges of a range map entry (a still-open run closes at position 0).
pub fn xa_air_ra_rng_final(ent: Val) -> Val {
    if al_truthy(&(ent[0])) {
        xa_air_ra_rng_add(0, ent[1], ent[2])
    } else {
        ent[2]
    }
}

/// True when some range of `rs` holds position `p` strictly inside it (the vreg is live across an instruction at `p`).
pub fn xa_air_ra_ranges_across_p(rs: Val, p: Val) -> Val {
    if rs.is_none() {
        None
    } else if (head(head(rs)) >= p) {
        None
    } else if (tail(head(rs)) > p) {
        true
    } else {
        xa_air_ra_ranges_across_p(tail(rs), p)
    }
}

/// Initializes zero counts for both ends of every candidate copy in `ds` so `cc-count-list` uses one lookup per def.
pub fn xa_air_ra_cc_want(ds: Val, cand: Val, m: Val) -> Val {
    if ds.is_none() {
        m
    } else {
        xa_air_ra_cc_want(tail(ds), cand, map_put(map_put(m, head(ds), 0), cand.get(head(ds)), 0))
    }
}

/// Definition counts of the tracked vregs (pre-seeded to 0 in `cnt`) among the defined vregs `dlist`.
pub fn xa_air_ra_cc_count_list(dlist: Val, cnt: Val) -> Val {
    if dlist.is_none() {
        cnt
    } else {
        let v = head(dlist);
        let c = cnt.get(v);
        xa_air_ra_cc_count_list(tail(dlist), (if c.is_none() { cnt } else { map_put(cnt, v, al_wrap((c + 1))) }))
    }
}

/// Definition count of tracked vreg `v` in `cnt`, a map or a dense i64-vec (-1 for an untracked id); nil if untracked.
pub fn xa_air_ra_cc_cnt(cnt: Val, v: Val) -> Val {
    if i64_vecp(cnt) {
        let c = al_vec_ref(cnt, v);
        if (c < 0) {
            None
        } else {
            c
        }
    } else {
        cnt.get(v)
    }
}

/// True when candidate `d` is a qualifying pure copy: it and its source are each defined exactly once.
pub fn xa_air_ra_cc_valid_p(d: Val, cand: Val, cnt: Val) -> Val {
    let u = cand.get(d);
    ((!u.is_none()) && ((xa_air_ra_cc_cnt(cnt, d) == 1) && (xa_air_ra_cc_cnt(cnt, u) == 1)))
}

/// Class root of qualifying copy `v`: follows copy sources while they qualify, at most `k` hops (the checker's
/// xa-air-ra-chk-cc-follow bound); nil when the chain is longer, which leaves the copy a class of its own.
pub fn xa_air_ra_cc_follow(v: Val, cand: Val, cnt: Val, k: Val) -> Val {
    if (!(al_truthy(&(xa_air_ra_cc_valid_p(v, cand, cnt))))) {
        v
    } else if (k <= 0) {
        None
    } else {
        xa_air_ra_cc_follow(cand.get(v), cand, cnt, al_wrap((k - 1)))
    }
}

/// Prepends root events `(d . root)` for the qualifying copies among `ds` (copies whose root lies more than 64 hops away
/// get none).
pub fn xa_air_ra_cc_roots_loop(ds: Val, cand: Val, cnt: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else if al_truthy(&(xa_air_ra_cc_valid_p(head(ds), cand, cnt))) {
        let r = xa_air_ra_cc_follow(head(ds), cand, cnt, 64);
        xa_air_ra_cc_roots_loop(tail(ds), cand, cnt, (if r.is_none() { acc } else { cons(cons(head(ds), r), acc) }))
    } else {
        xa_air_ra_cc_roots_loop(tail(ds), cand, cnt, acc)
    }
}

/// True when every candidate copy def of `ds` and its source (`cand`) is a fixnum vreg id in `0..n-1`, so the
/// definition counts fit a dense vector.
pub fn xa_air_ra_ccd_ok_p(ds: Val, cand: Val, n: Val) -> Val {
    if ds.is_none() {
        true
    } else {
        let d = head(ds);
        let u = cand.get(head(ds));
        if (numberp(d) && (d >= 0) && (d < n) && numberp(u) && (u >= 0) && (u < n)) {
            xa_air_ra_ccd_ok_p(tail(ds), cand, n)
        } else {
            None
        }
    }
}

/// Dense xa-air-ra-cc-want: seeds the counts of both ends of every candidate copy of `ds` to 0 (untracked ids hold -1).
// local
// !unique: cnt: !i64-vec, -> !i64-vec
fn xa_air_ra_ccd_want(ds: Val, cand: Val, cnt: Vec<i64>) -> Vec<i64> {
    if ds.is_none() {
        cnt
    } else {
        xa_air_ra_ccd_want(tail(ds), cand, i64_vec_set(i64_vec_set(cnt, head(ds), 0), cand.get(head(ds)), 0))
    }
}

/// Dense xa-air-ra-cc-count-list: counts the definitions in `dlist` of the tracked vreg ids below `n`, in place.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
fn xa_air_ra_ccd_count(dlist: Val, n: Val, cnt: Vec<i64>) -> Vec<i64> {
    if dlist.is_none() {
        cnt
    } else {
        let v = head(dlist);
        if (numberp(v) && (v >= 0) && (v < n) && (al_vec_ref(cnt, v) >= 0)) {
            xa_air_ra_ccd_count(tail(dlist), n, i64_vec_set(cnt, v, al_wrap((al_vec_ref(cnt, v) + 1))))
        } else {
            xa_air_ra_ccd_count(tail(dlist), n, cnt)
        }
    }
}

/// Materializes only the single-definition copy links. Subsequent walks need no map lookups or count checks.
// local
// !unique: links: !i64-vec, -> !i64-vec
fn xa_air_ra_ccd_links(ds: Val, cand: Val, cnt: Vec<i64>, links: Vec<i64>) -> Vec<i64> {
    if ds.is_none() {
        links
    } else {
        let d = head(ds);
        let u = cand.get(d);
        xa_air_ra_ccd_links(tail(ds), cand, cnt, if ((al_vec_ref(cnt, d) == 1) && (al_vec_ref(cnt, u) == 1)) {
            i64_vec_set(links, d, u)
        } else {
            links
        })
    }
}

/// Same 64-hop cutoff as the checker, including cycles and exactly-64-hop paths to a terminal root.
// local
fn xa_air_ra_ccd_follow(v: i64, links: Vec<i64>, k: i64) -> i64 {
    let u = al_vec_ref(links, v);
    if (u < 0) {
        v
    } else if (k <= 0) {
        -1
    } else {
        xa_air_ra_ccd_follow(u, links, al_wrap((k - 1)))
    }
}

/// Looks up qualifying copy roots in the dense link table; emits events in the same order as the sparse walk.
// local
fn xa_air_ra_ccd_roots(ds: Val, links: Vec<i64>, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        let d = head(ds);
        let u = al_vec_ref(links, d);
        let r = (if (u < 0) { -1 } else { xa_air_ra_ccd_follow(u, links, 63) });
        xa_air_ra_ccd_roots(tail(ds), links, (if (r < 0) { acc } else { cons(cons(d, r), acc) }))
    }
}

/// Unsorted dense copy-class root events of the candidate copies `ds` (sources in `cand`, defined vregs `defs`, ids
/// below `n`); the entry point the dense-vs-sparse parity self-test uses to reach the private dense walkers.
pub fn xa_air_ra_ccd_dense_roots(cand: Val, ds: Val, defs: Val, n: Val) -> Val {
    let cnt = xa_air_ra_ccd_count(defs, n, xa_air_ra_ccd_want(ds, cand, vec![-1; (n) as usize]));
    xa_air_ra_ccd_roots(ds, xa_air_ra_ccd_links(ds, cand, cnt, vec![-1; (n) as usize]), None)
}

/// Copy-class roots as vid-sorted `(vid . root)` events from the candidate copies `cand` (`d -> u`: a copy op with one
/// def and one use, collected by the interval walk with their defs in `cand-l`). Use dense tables only for in-range IDs
/// and sufficiently many candidates to amortize initialization; preserve the sparse walk for all other cases.
pub fn xa_air_ra_cc_roots(cand: Val, cand_l: Val, dlist: Val, n: Val) -> Val {
    if cand_l.is_none() {
        None
    } else {
        xa_air_ra_sort_car(
            if ((n <= 4000) && al_truthy(&(xa_air_ra_ccd_ok_p(cand_l, cand, n)))) {
                {
                    let cnt = xa_air_ra_ccd_count(dlist, n, xa_air_ra_ccd_want(cand_l, cand, vec![-1; (n) as usize]));
                    if pairp(tail(tail(tail(tail(cand_l))))) {
                        xa_air_ra_ccd_roots(cand_l, xa_air_ra_ccd_links(cand_l, cand, cnt, vec![-1; (n) as usize]), None)
                    } else {
                        xa_air_ra_cc_roots_loop(cand_l, cand, cnt, None)
                    }
                }
            } else {
                xa_air_ra_cc_roots_loop(cand_l, cand, xa_air_ra_cc_count_list(dlist, xa_air_ra_cc_want(cand_l, cand, HashMap::new())), None)
            }
        )
    }
}

/// Next sparse-table level from `v`: `w[i] = v[i] | v[i + half]` for i in [0, n - half).
pub fn xa_air_ra_st_level(v: Val, half: Val, i: Val, n: Val, acc: Val) -> Val {
    if (al_wrap((i + half)) >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ra_st_level(v, half, al_wrap((i + 1)), n, cons((al_vec_ref(v, i) | al_vec_ref(v, al_wrap((i + half)))), acc))
    }
}

/// Remaining levels from `prev` (level j-1, `half` = 2^(j-1)) while the next one is non-empty.
pub fn xa_air_ra_st_build_loop(prev: Val, half: Val, acc: Val) -> Val {
    if (half >= prev.len()) {
        reverse(acc)
    } else {
        let w = xa_air_ra_st_level(prev, half, 0, prev.len(), None);
        xa_air_ra_st_build_loop(w, al_wrap((half * 2)), cons(w, acc))
    }
}

/// Range-OR sparse table of fixnum vector `v`: a vector of levels, level j holding the OR of each window of 2^j elements.
pub fn xa_air_ra_st_build(v: Val) -> Val {
    xa_air_list_to_vec(xa_air_ra_st_build_loop(v, 1, vec![v]))
}

/// floor(log2 n) for n >= 1.
pub fn xa_air_ra_ilog2(n: Val, acc: Val) -> Val {
    if (n <= 1) {
        acc
    } else {
        xa_air_ra_ilog2((n >> 1), al_wrap((acc + 1)))
    }
}

/// OR of the table's base elements [lo, hi) (lo < hi) from two overlapping power-of-two windows,
/// fast-pathing lengths 1 and 2 without computing ilog2.
pub fn xa_air_ra_st_query(st: Val, lo: Val, hi: Val) -> Val {
    let d = al_wrap((hi - lo));
    if (d == 1) {
        al_vec_ref(st[0], lo)
    } else if (d == 2) {
        let lv0 = st[0];
        (al_vec_ref(lv0, lo) | al_vec_ref(lv0, al_wrap((lo + 1))))
    } else {
        let j = xa_air_ra_ilog2(d, 0);
        let lv = al_vec_ref(st, j);
        (al_vec_ref(lv, lo) | al_vec_ref(lv, al_wrap((hi - al_wrap((1 << (j & 63)))))))
    }
}

/// Packs kind bits (low 4 bits) and clobber register mask (bits 4..) per interesting position into one 61-bit fixnum.
pub fn xa_air_ra_xq_packed_vals(ipv: Val, kv: Val, k: Val, n: Val, csp_v: Val, pos_mask: Val, caller: Val, acc: Val) -> Val {
    if (k >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let p = al_vec_ref(ipv, k);
        let m0 = (if al_truthy(&(xa_air_ra_vec_has_p(csp_v, p))) { caller } else { 0 });
        let pm = (if pos_mask.is_none() { None } else { pos_mask.get(p) });
        let mk = (if pm.is_none() { m0 } else { (m0 | pm) });
        xa_air_ra_xq_packed_vals(ipv, kv, al_wrap((k + 1)), n, csp_v, pos_mask, caller, cons((al_wrap((mk << 4)) | al_vec_ref(kv, k)), acc))
    }
}

/// Clobber masks of the interesting positions `ipv[k..n)`: every caller-saved register at a call or default safepoint
/// (`csp-v`), plus the registers explicitly clobbered there (`pos-mask`, nil when none).
pub fn xa_air_ra_xq_pos_masks(ipv: Val, k: Val, n: Val, csp_v: Val, pos_mask: Val, caller: Val, acc: Val) -> Val {
    if (k >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let p = al_vec_ref(ipv, k);
        let m0 = (if al_truthy(&(xa_air_ra_vec_has_p(csp_v, p))) { caller } else { 0 });
        let pm = (if pos_mask.is_none() { None } else { pos_mask.get(p) });
        xa_air_ra_xq_pos_masks(ipv, al_wrap((k + 1)), n, csp_v, pos_mask, caller, cons((if pm.is_none() { m0 } else { (m0 | pm) }), acc))
    }
}

/// Fills the next-position table in place for positions `p..maxp`: `nv[p]` is the index of the first interesting
/// position of `ipv` above `p`.
// local
// !unique: nv: !i64-vec, -> !i64-vec
fn xa_air_ra_xq_next_fill(nv: Vec<i64>, ipv: Val, n: Val, k: Val, p: Val, maxp: Val) -> Vec<i64> {
    if (p > maxp) {
        nv
    } else if ((k < n) && (al_vec_ref(ipv, k) <= p)) {
        xa_air_ra_xq_next_fill(nv, ipv, n, al_wrap((k + 1)), p, maxp)
    } else {
        xa_air_ra_xq_next_fill(i64_vec_set(nv, p, k), ipv, n, k, al_wrap((p + 1)), maxp)
    }
}

/// Compact crossing context `(vec ipv n table-a table-b nil next-v)`, `next-v` an i64-vec: when the target has <= 56
/// numbered registers (both x86-64 and AArch64), packs `(mask << 4) | kind` into one sparse table (`table-b = nil`) to
/// halve build/query work.
pub fn xa_air_ra_xq_context(xpc: Val, clob_map: Val, target: Val, maxp: Val) -> Val {
    let ipv = xpc[0];
    let kv = xpc[1];
    let n = ipv.len();
    let exp_m = clob_map[2];
    let pos_mask = if (exp_m.len() == 0) {
        None
    } else {
        xa_air_ra_lx_pos_masks(map_keys(exp_m), exp_m, xa_air_ra_tgt_reg_idx_map(target), HashMap::new())
    };
    let csp_v = clob_map[1];
    let caller = xa_air_ra_tgt_caller_mask(target);
    let next_v = xa_air_ra_xq_next_fill(vec![0; ((if (maxp < 0) { 0 } else { al_wrap((maxp + 1)) })) as usize], ipv, n, 0, 0, maxp);
    if (xa_air_ra_tgt_reg_names(target).len() <= 56) {
        vec![
            ipv,
            n,
            xa_air_ra_st_build(xa_air_ra_xq_packed_vals(ipv, kv, 0, n, csp_v, pos_mask, caller, None)),
            None,
            None,
            next_v
        ]
    } else {
        vec![
            ipv,
            n,
            xa_air_ra_st_build(kv),
            xa_air_ra_st_build(xa_air_ra_xq_pos_masks(ipv, 0, n, csp_v, pos_mask, caller, None)),
            None,
            next_v
        ]
    }
}

/// Queries the packed `(mask << 4) | kind` sparse table over ascending live ranges, accumulating OR in `acc`.
pub fn xa_air_ra_xq_ranges_packed(rs: Val, nv: Val, pt: Val, acc: Val) -> Val {
    if rs.is_none() {
        if (acc == 0) {
            None
        } else {
            cons((acc & 15), (acc >> 4))
        }
    } else {
        let r0 = head(rs);
        let lo = head(r0);
        let hi = tail(r0);
        if (al_wrap((hi - lo)) < 2) {
            xa_air_ra_xq_ranges_packed(tail(rs), nv, pt, acc)
        } else {
            let k0 = al_vec_ref(nv, lo);
            let k1 = al_vec_ref(nv, al_wrap((hi - 1)));
            xa_air_ra_xq_ranges_packed(tail(rs), nv, pt, (if (k0 < k1) { (acc | xa_air_ra_st_query(pt, k0, k1)) } else { acc }))
        }
    }
}

/// Queries the kinds and clobber mask strictly inside the live ranges; returns `(bits . mask)` or nil.
/// When `mt` is nil, `kt` is a single packed `(mask << 4) | kind` sparse table.
pub fn xa_air_ra_xq_ranges(rs: Val, nv: Val, kt: Val, mt: Val, bits: Val, mask: Val) -> Val {
    if mt.is_none() {
        if (pairp(rs) && tail(rs).is_none()) {
            let r0 = head(rs);
            let lo = head(r0);
            let hi = tail(r0);
            if (al_wrap((hi - lo)) < 2) {
                None
            } else {
                let k0 = al_vec_ref(nv, lo);
                let k1 = al_vec_ref(nv, al_wrap((hi - 1)));
                if (k0 < k1) {
                    let pv = xa_air_ra_st_query(kt, k0, k1);
                    if (pv == 0) {
                        None
                    } else {
                        cons((pv & 15), (pv >> 4))
                    }
                } else {
                    None
                }
            }
        } else {
            xa_air_ra_xq_ranges_packed(rs, nv, kt, 0)
        }
    } else if rs.is_none() {
        if (bits == 0) {
            None
        } else {
            cons(bits, mask)
        }
    } else {
        let lo = head(head(rs));
        let hi = tail(head(rs));
        if (al_wrap((hi - lo)) < 2) {
            xa_air_ra_xq_ranges(tail(rs), nv, kt, mt, bits, mask)
        } else {
            let k0 = al_vec_ref(nv, lo);
            let k1 = al_vec_ref(nv, al_wrap((hi - 1)));
            if (k0 < k1) {
                xa_air_ra_xq_ranges(tail(rs), nv, kt, mt, (bits | xa_air_ra_st_query(kt, k0, k1)), (mask | xa_air_ra_st_query(mt, k0, k1)))
            } else {
                xa_air_ra_xq_ranges(tail(rs), nv, kt, mt, bits, mask)
            }
        }
    }
}

/// Cold-safepoint positions of the sorted vector `cv` strictly inside the ascending ranges `rs`, ascending.
pub fn xa_air_ra_xq_csps(rs: Val, cv: Val, acc: Val) -> Val {
    if rs.is_none() {
        reverse(acc)
    } else {
        xa_air_ra_xq_csps(tail(rs), cv, xa_air_ra_xq_csps_scan(cv, xa_air_ra_vec_first_gt(cv, head(head(rs)), 0, cv.len()), tail(head(rs)), acc))
    }
}

/// Prepends the positions `cv[k..]` below `hi`.
pub fn xa_air_ra_xq_csps_scan(cv: Val, k: Val, hi: Val, acc: Val) -> Val {
    if ((k >= cv.len()) || (al_vec_ref(cv, k) >= hi)) {
        acc
    } else {
        xa_air_ra_xq_csps_scan(cv, al_wrap((k + 1)), hi, cons(al_vec_ref(cv, k), acc))
    }
}

/// True when the interval is live across some call, safepoint or clobbering instruction (compact, list or span form).
pub fn xa_air_ra_iv_crosses_any_p(iv: Val) -> Val {
    (!xa_air_ra_iv_xp(iv).is_none())
}

/// Folds vid-sorted hint events into a map `vid -> hint` (`kind`: 'first, 'tied, 'uniq or 'segs; the fallback for vregs
/// whose ids are not their indices).
pub fn xa_air_ra_ev_to_map(evs: Val, kind: Val, m: Val) -> Val {
    if evs.is_none() {
        m
    } else {
        let vid = head(head(evs));
        let v = (if al_eq(kind, sym("tied")) { xa_air_ra_ev_tied(evs, vid, None) } else { (if al_eq(kind, sym("uniq")) { xa_air_ra_ev_uniq(evs, vid, None) } else { (if al_eq(kind, sym("segs")) { xa_air_ra_lseg_take(evs, vid, None) } else { xa_air_ra_ev_first(evs, vid) }) }) });
        xa_air_ra_ev_to_map(xa_air_ra_ev_drop_eq(evs, vid), kind, (if v.is_none() { m } else { map_put(m, vid, v) }))
    }
}

/// Materializes the final list of interval records with hole-aware safepoint/call crossing flags and crossed positions
/// (compact form with a clobber mask when `xq-mode` is set: `xq` the compact context, or nil without interesting
/// positions; such records also carry the secondary tie in slot 17). The fixed/tied/edge-copy/copy-root/secondary-tie
/// hints `fe te ie oe ce t2e` and the local range segments `le` are vid-sorted event lists zipped in vreg order while
/// `zip-p` (returning 'restart at the first vreg whose id is not its index), else maps of the folded hints.
// local
fn xa_air_ra_iv_build_list_loop(vregs: Vec<Val>, i: i64, n: i64, spans: Val, arena_m: Val, must_spill_m: Val, xpc: Val, rng: Val, has_arena: Val, has_ms: Val, xq_mode: Val, xq: Val, zip_p: Val, fe: Val, te: Val, ie: Val, oe: Val, ce: Val, le: Val, t2e: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let vr = al_vec_ref(vregs, i);
        let vid = vr[0];
        let rep = vr[2];
        let l_p = (if al_truthy(&(zip_p)) { (pairp(le) && (head(head(le)) == vid)) } else { None });
        let locs = (if al_truthy(&(l_p)) { xa_air_ra_lseg_take(le, vid, None) } else { (if al_truthy(&(zip_p)) { None } else { le.get(vid) }) });
        let rj = (if rng.is_none() { None } else { (if vecp(rng) { xa_air_ra_rng_join_dense(rng, vid) } else { xa_air_ra_rng_join(rng.get(vid), locs) }) });
        let rr = (if rj.is_none() { None } else { head(rj) });
        let sph = (if rng.is_none() { spans.get(vid) } else { None });
        let s = (if pairp(rr) { head(head(rr)) } else { (if sph.is_none() { -1 } else { head(sph) }) });
        let e = (if pairp(rr) { tail(rj) } else { (if sph.is_none() { -1 } else { tail(sph) }) });
        let rs = (if pairp(rr) { rr } else { (if (s < 0) { None } else { vec![cons(s, e)] }) });
        let xr = (if al_truthy(&(xq_mode)) { if (xq.is_none() || (s < 0)) {
            None
        } else {
            xa_air_ra_xq_ranges(rs, xq[5], xq[2], xq[3], 0, 0)
        } } else { (if (xpc.is_none() || (s < 0)) { cons(0, None) } else { {
            let ipv = xpc[0];
            xa_air_ra_xp_ranges(rs, ipv, xpc[1], ipv.len(), 0, None)
        } }) });
        let kbits = (if xr.is_none() { 0 } else { head(xr) });
        let cross_sp = (!((kbits & 1) == 0));
        let cross_call = (
            (!((kbits & 2) == 0)) ||
            ((!((kbits & 4) == 0)) && al_eq(xa_air_ra_rep_kind(rep), sym("simd")))
        );
        let xp = if al_truthy(&(xq_mode)) {
            (if xr.is_none() { None } else { (if ((kbits & 4) == 0) { sym("crossed") } else { sym("csp") }) })
        } else {
            tail(xr)
        };
        let f_p = (if al_truthy(&(zip_p)) { (pairp(fe) && (head(head(fe)) == vid)) } else { None });
        let t_p = (if al_truthy(&(zip_p)) { (pairp(te) && (head(head(te)) == vid)) } else { None });
        let i_p = (if al_truthy(&(zip_p)) { (pairp(ie) && (head(head(ie)) == vid)) } else { None });
        let o_p = (if al_truthy(&(zip_p)) { (pairp(oe) && (head(head(oe)) == vid)) } else { None });
        let c_p = (if al_truthy(&(zip_p)) { (pairp(ce) && (head(head(ce)) == vid)) } else { None });
        let fh = (if al_truthy(&(f_p)) { tail(head(fe)) } else { (if al_truthy(&(zip_p)) { None } else { fe.get(vid) }) });
        let th = (if al_truthy(&(t_p)) { xa_air_ra_ev_tied(te, vid, None) } else { (if al_truthy(&(zip_p)) { None } else { te.get(vid) }) });
        let ah = (if al_truthy(&(has_arena)) { arena_m.get(vid) } else { None });
        let msh = (if al_truthy(&(has_ms)) { must_spill_m.contains_key(vid) } else { None });
        let ein = (if al_truthy(&(i_p)) { xa_air_ra_ev_uniq(ie, vid, None) } else { (if al_truthy(&(zip_p)) { None } else { ie.get(vid) }) });
        let eout = (if al_truthy(&(o_p)) { xa_air_ra_ev_uniq(oe, vid, None) } else { (if al_truthy(&(zip_p)) { None } else { oe.get(vid) }) });
        let cr = (if al_truthy(&(c_p)) { tail(head(ce)) } else { (if al_truthy(&(zip_p)) { None } else { ce.get(vid) }) });
        let t2_p = (if al_truthy(&(zip_p)) { (pairp(t2e) && (head(head(t2e)) == vid)) } else { None });
        let t2 = (if al_truthy(&(t2_p)) { tail(head(t2e)) } else { (if al_truthy(&(zip_p)) { None } else { t2e.get(vid) }) });
        if (al_truthy(&(zip_p)) && (!(vid == i))) {
            sym("restart")
        } else {
            xa_air_ra_iv_build_list_loop(vregs, al_wrap((i + 1)), n, spans, arena_m, must_spill_m, xpc, rng, has_arena, has_ms, xq_mode, xq, zip_p, (if al_truthy(&(f_p)) { xa_air_ra_ev_drop_eq(tail(fe), vid) } else { fe }), (if al_truthy(&(t_p)) { xa_air_ra_ev_drop_eq(tail(te), vid) } else { te }), (if al_truthy(&(i_p)) { xa_air_ra_ev_drop_eq(tail(ie), vid) } else { ie }), (if al_truthy(&(o_p)) { xa_air_ra_ev_drop_eq(tail(oe), vid) } else { oe }), (if al_truthy(&(c_p)) { xa_air_ra_ev_drop_eq(tail(ce), vid) } else { ce }), (if al_truthy(&(l_p)) { xa_air_ra_ev_drop_eq(tail(le), vid) } else { le }), (if al_truthy(&(t2_p)) { xa_air_ra_ev_drop_eq(tail(t2e), vid) } else { t2e }), cons(
                if al_truthy(&(xq_mode)) {
                    vec![
                        vid,
                        rep,
                        s,
                        e,
                        cross_sp,
                        cross_call,
                        fh,
                        th,
                        ah,
                        msh,
                        None,
                        xp,
                        ein,
                        eout,
                        rs,
                        cr,
                        (if xr.is_none() { 0 } else { tail(xr) }),
                        t2
                    ]
                } else {
                    vec![vid, rep, s, e, cross_sp, cross_call, fh, th, ah, msh, None, xp, ein, eout, rs, cr]
                },
                acc
            ))
        }
    }
}

/// Builds full `ra-ivinfo` (intervals, flag ranges, safepoints, calls, clobbers, arena exits), with a fast single-block bypass.
pub fn xa_air_ra_build_intervals_core(mfn: Val, order: Val, live_in: Val, live_out: Val, single_blk_p: Val) -> Val {
    xa_air_ra_build_intervals_tgt(mfn, order, live_in, live_out, single_blk_p, None)
}

/// xa-air-ra-build-intervals-core for the allocator of `target` (nil: the checker's explicit records): the records get
/// the compact crossing form with clobber masks and the bundle carries the clobber structure (slot 12).
/// When `has-arena-p` is nil, skips the whole-function arena-CFG scan.
pub fn xa_air_ra_build_intervals_tgt_opt(mfn: Val, order: Val, live_in: Val, live_out: Val, single_blk_p: Val, target: Val, has_arena_p: Val) -> Val {
    let vregs = mfn[2];
    let nv = vregs.len();
    let blks = mfn[3];
    let acfg = (if (!al_truthy(&(has_arena_p))) { cons(HashMap::new(), HashMap::new()) } else { (if al_truthy(&(single_blk_p)) { {
        let minsts0 = blks[0][4];
        cons(
            tail(xa_air_ra_assign_arena_ids_insts(minsts0, 0, minsts0.len(), 0, 1, HashMap::new())),
            HashMap::new()
        )
    } } else { xa_air_ra_compute_arena_cfg(blks, order) }) });
    let id_map = head(acfg);
    let arena_in = tail(acfg);
    let must_spill_m = if (al_truthy(&(single_blk_p)) || mfn[5].is_none()) {
        HashMap::new()
    } else {
        xa_air_ra_compute_must_spill_loop(blks, order, live_in, HashMap::new())
    };
    let x64_p = ((!target.is_none()) && (xa_air_ra_tgt_name(target) == "x86-64"));
    let wres = xa_air_ra_iv_walk_blks(order, blks, live_in, live_out, id_map, arena_in, 0, single_blk_p, HashMap::new(), None, None, HashMap::new(), HashMap::new(), None, None, None, None, None, None, HashMap::new(), None, None, None, None, x64_p, None);
    let arena_m = wres[3];
    let fr_list = wres[4];
    let sp_list = wres[5];
    let call_list = wres[6];
    let clob_list = wres[7];
    let ae_list = wres[8];
    let fclob_list = wres[9];
    let blk_spans = wres[10];
    let rngs = (if al_truthy(&(single_blk_p)) { None } else { (if ((!target.is_none()) &&
        (nv > 0) &&
        (nv <= 4000) &&
        al_truthy(&(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, nv)))) { xa_air_ra_rngd_build(reverse(order), blks, live_in, live_out, blk_spans, nv) } else { xa_air_ra_rng_build(reverse(order), blks, live_in, live_out, blk_spans) }) });
    let rng = (if al_truthy(&(single_blk_p)) { None } else { head(rngs) });
    let segs = (if al_truthy(&(single_blk_p)) { None } else { tail(rngs) });
    let spans1 = if al_truthy(&(single_blk_p)) {
        xa_air_ra_iv_rev_blks(reverse(order), blks, live_in, live_out, blk_spans, wres[0], HashMap::new())
    } else {
        None
    };
    let csp_list = wres[12];
    let xpc = xa_air_ra_xp_context(sp_list, call_list, clob_list, csp_list);
    let clob_map = if target.is_none() {
        None
    } else {
        xa_air_ra_build_clob_map(target, sp_list, call_list, clob_list)
    };
    let xq = if (target.is_none() || xpc.is_none()) {
        None
    } else {
        xa_air_ra_xq_context(xpc, clob_map, target, wres[16])
    };
    let ecp = if al_truthy(&(single_blk_p)) {
        cons(None, None)
    } else {
        xa_air_ra_ec_partner_maps(order, blks, None, None)
    };
    let fixed_ev = xa_air_ra_sort_car(reverse(wres[1]));
    let tied_ev = xa_air_ra_sort_car(reverse(wres[2]));
    let tied2_ev = xa_air_ra_sort_car(reverse(wres[17]));
    let croots = xa_air_ra_cc_roots(wres[11], wres[15], wres[14], nv);
    let has_arena = (arena_m.len() > 0);
    let has_ms = (must_spill_m.len() > 0);
    let ivs0 = xa_air_ra_iv_build_list_loop(vregs, 0, nv, spans1, arena_m, must_spill_m, xpc, rng, has_arena, has_ms, (!target.is_none()), xq, true, fixed_ev, tied_ev, head(ecp), tail(ecp), croots, segs, tied2_ev, None);
    let ivs = if al_eq(ivs0, sym("restart")) {
        xa_air_ra_iv_build_list_loop(vregs, 0, nv, spans1, arena_m, must_spill_m, xpc, rng, has_arena, has_ms, (!target.is_none()), xq, None, xa_air_ra_ev_to_map(fixed_ev, sym("first"), HashMap::new()), xa_air_ra_ev_to_map(tied_ev, sym("tied"), HashMap::new()), xa_air_ra_ev_to_map(head(ecp), sym("uniq"), HashMap::new()), xa_air_ra_ev_to_map(tail(ecp), sym("uniq"), HashMap::new()), xa_air_ra_ev_to_map(croots, sym("first"), HashMap::new()), xa_air_ra_ev_to_map(segs, sym("segs"), HashMap::new()), xa_air_ra_ev_to_map(tied2_ev, sym("first"), HashMap::new()), None)
    } else {
        ivs0
    };
    vec![
        sym("ra-ivinfo"),
        ivs,
        fr_list,
        sp_list,
        call_list,
        clob_list,
        ae_list,
        blk_spans,
        must_spill_m,
        fclob_list,
        csp_list,
        wres[13],
        clob_map
    ]
}

/// Compatibility wrapper for `xa-air-ra-build-intervals-tgt-opt` with arena scanning enabled.
pub fn xa_air_ra_build_intervals_tgt(mfn: Val, order: Val, live_in: Val, live_out: Val, single_blk_p: Val, target: Val) -> Val {
    xa_air_ra_build_intervals_tgt_opt(mfn, order, live_in, live_out, single_blk_p, target, true)
}

/// Multi-block interval-construction entry point wrapping `xa-air-ra-build-intervals-core`.
pub fn xa_air_ra_build_intervals(mfn: Val, order: Val, live_in: Val, live_out: Val) -> Val {
    xa_air_ra_build_intervals_core(mfn, order, live_in, live_out, None)
}

/// Active positions of ascending ranges `rs` within [from-s, lim], ignoring cold-tail positions past `lim` for hot values.
// local
fn xa_air_ra_ranges_len_lim(rs: Val, from_s: i64, lim: i64, acc: i64) -> i64 {
    if rs.is_none() {
        acc
    } else {
        let r = head(rs);
        let lo0 = head(r);
        let hi0 = tail(r);
        if (lo0 > lim) {
            acc
        } else if (hi0 < from_s) {
            xa_air_ra_ranges_len_lim(tail(rs), from_s, lim, acc)
        } else {
            let lo = (if (lo0 < from_s) { from_s } else { lo0 });
            let hi = (if (hi0 > lim) { lim } else { hi0 });
            xa_air_ra_ranges_len_lim(tail(rs), from_s, lim, al_wrap((acc + al_wrap((al_wrap((hi - lo)) + 1)))))
        }
    }
}

/// Hot active register-time of `rs` from `from-s` onward: clamps at `hot-end` for hot intervals, full length for cold ones.
pub fn xa_air_ra_ranges_len_hot(rs: Val, from_s: i64, hot_end: i64) -> i64 {
    if ((hot_end >= 0) && (from_s <= hot_end)) {
        xa_air_ra_ranges_len_lim(rs, from_s, hot_end, 0)
    } else {
        xa_air_ra_ranges_len_from(rs, from_s, 0)
    }
}

/// Collects all unexpired occupancy records in `occ` whose live ranges intersect `rs`.
pub fn xa_air_ra_lx_conflicts(occ: Val, rs: Val, s: i64, acc: Val) -> Val {
    if occ.is_none() {
        acc
    } else if ((head(head(occ)) >= s) && al_truthy(&(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs)))) {
        xa_air_ra_lx_conflicts(tail(occ), rs, s, cons(head(occ), acc))
    } else {
        xa_air_ra_lx_conflicts(tail(occ), rs, s, acc)
    }
}

/// Sums weight, hot active length from `s`, max span end, and `ptr`/safepoint-crossing flag across conflicts in `occ`.
// local
fn xa_air_ra_evict_many_loop(occ: Val, rs: Val, s: i64, hot_end: i64, weight_m: Val, wsum: i64, lsum: i64, mend: i64, keep: Val) -> Val {
    if occ.is_none() {
        vec![wsum, lsum, mend, keep]
    } else if ((head(head(occ)) >= s) && al_truthy(&(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs)))) {
        let ent = head(occ);
        let other = tail(tail(ent));
        let w = xa_air_ra_iv_weight(other[0], weight_m);
        let rl = xa_air_ra_ranges_len_hot(head(tail(ent)), s, hot_end);
        let k1 = if al_truthy(&(keep)) {
            keep
        } else {
            al_or(
                (if (other.len() > 4) { other[4] } else { None }),
                || ((other[1] == "ptr") || (!(al_eq(xa_air_ra_rep_kind(other[1]), sym("raw-int")))))
            )
        };
        xa_air_ra_evict_many_loop(tail(occ), rs, s, hot_end, weight_m, al_wrap((wsum + w)), al_wrap((lsum + rl)), xa_air_ra_max2(mend, head(ent)), k1)
    } else {
        xa_air_ra_evict_many_loop(tail(occ), rs, s, hot_end, weight_m, wsum, lsum, mend, keep)
    }
}

/// Multi-occupant eviction score for `occ` (only called on `'many` conflicts); returns `(density . max-end)` or nil.
pub fn xa_air_ra_evict_many(occ: Val, rs: Val, s: i64, hot_end: i64, iv_d: i64, iv_w: i64, weight_m: Val) -> Val {
    let sm = xa_air_ra_evict_many_loop(occ, rs, s, hot_end, weight_m, 0, 0, -1, None);
    let ws = sm[0];
    let ow = xa_air_ra_density_len(ws, sm[1]);
    if (((ws < 100) && (iv_w >= 100) && (!al_truthy(&(sm[3])))) || ((ws < iv_w) && (ow < iv_d))) {
        cons(ow, sm[2])
    } else {
        None
    }
}

/// Fallback step of `xa-air-ra-lx-find-evict` checking `'many` conflicts before advancing to `(cdr cands)`.
// local
fn xa_air_ra_lx_find_evict_rest(ent: Val, i: Val, cands: Val, active: Val, rs: Val, s: Val, cm: Val, hot_end: Val, iv_len: Val, iv_d: Val, iv_w: Val, weight_m: Val, best: Val, best_w: Val, best_end: Val) -> Val {
    let sc = if al_eq(ent, sym("many")) {
        xa_air_ra_evict_many(al_vec_ref(active, i), rs, s, hot_end, iv_d, iv_w, weight_m)
    } else {
        None
    };
    if ((!sc.is_none()) &&
        ((best < 0) || (head(sc) < best_w) || ((head(sc) == best_w) && (tail(sc) > best_end)))) {
        xa_air_ra_lx_find_evict(
            tail(cands),
            active,
            rs,
            s,
            cm,
            hot_end,
            iv_len,
            iv_d,
            iv_w,
            weight_m,
            i,
            head(sc),
            tail(sc)
        )
    } else {
        xa_air_ra_lx_find_evict(
            tail(cands),
            active,
            rs,
            s,
            cm,
            hot_end,
            iv_len,
            iv_d,
            iv_w,
            weight_m,
            best,
            best_w,
            best_end
        )
    }
}

/// Removes all conflicting occupancy records `confs` from `loc-map` and `occ` and prepends their intervals to `spills`.
pub fn xa_air_ra_lx_evict_drop(confs: Val, loc_map: Val, occ: Val, spills: Val) -> Val {
    if confs.is_none() {
        vec![loc_map, occ, spills]
    } else {
        let ent = head(confs);
        let other = tail(tail(ent));
        xa_air_ra_lx_evict_drop(tail(confs), map_del(loc_map, other[0]), xa_air_ra_occ_drop(occ, ent, None), cons(other, spills))
    }
}

/// Attempts to relocate an un-coalesced lone occupant of fixed register `fi` into a free caller-saved or already-used
/// register (zero new callee saves); returns `(list fi ent r)` or nil.
pub fn xa_air_ra_lx_reloc_fixed(fi: i64, rs: Val, s: i64, cx: Val, active: Val, pm: Val, used: i64) -> Val {
    let ent = xa_air_ra_lx_conflict(al_vec_ref(active, fi), rs, s, None);
    if (!pairp(ent)) {
        None
    } else {
        let v = tail(tail(ent));
        if ((v[2] <= 0) ||
            (!v[6].is_none()) ||
            (!xa_air_ra_iv_ein(v).is_none()) ||
            (!xa_air_ra_iv_eout(v).is_none()) ||
            (!xa_air_ra_iv_croot(v).is_none())) {
            None
        } else {
            let code = xa_air_ra_lx_cand_code(v, cx[3]);
            if code.is_none() {
                None
            } else {
                let vc = al_vec_ref(cx[6], code);
                let vrs = head(tail(ent));
                let vcm = if ((code == 1) && cx[13].contains_key(xa_air_ra_iv_class(v))) {
                    (xa_air_ra_lx_clob_mask(v, cx) | cx[7][0])
                } else {
                    xa_air_ra_lx_clob_mask(v, cx)
                };
                let r = xa_air_ra_lx_reloc_pick(vc, fi, v, vrs, vcm, active, pm, (used | cx[10]), true);
                if (r >= 0) {
                    vec![fi, ent, r]
                } else {
                    None
                }
            }
        }
    }
}

/// Runs post-scan edge-copy recoalescing when eviction did not run, using only already-used registers.
pub fn xa_air_ra_lx_recoal_only(sorted_ivs: Val, cx: Val, st: Val) -> Val {
    let n = cx[4].len();
    let occ = xa_air_ra_lx_refill_occ(sorted_ivs, st[0], cx[5], xa_air_list_to_vec(xa_air_w13b_n_nils(n, None)));
    let lm1 = xa_air_ra_lx_recoal_loop(sorted_ivs, cx, st[0], occ, st[4]);
    vec![lm1, st[1], st[2], st[3], st[4], st[5]]
}

/// Prepends the intervals of untried refill pairs to the remaining-spill list `rem`.
pub fn xa_air_ra_lx_refill_rest(pairs: Val, rem: Val) -> Val {
    if pairs.is_none() {
        rem
    } else {
        xa_air_ra_lx_refill_rest(tail(pairs), cons(tail(head(pairs)), rem))
    }
}

