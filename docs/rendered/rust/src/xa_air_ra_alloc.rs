// [Alien pure view (rust) | 263 fns, 0 structs | 0 effectful]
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

/// Returns true when a parallel-copy location is a stack/memory slot (`gc-slot`, `raw-slot`, `simd-slot`, or `scratch-slot`).
pub fn xa_air_ra_parcopy_slot_p(loc: Val) -> Val {
    (
        pairp(loc) &&
        (
            al_eq(head(loc), sym("gc-slot")) ||
            (
                al_eq(head(loc), sym("raw-slot")) ||
                (al_eq(head(loc), sym("simd-slot")) || al_eq(head(loc), sym("scratch-slot")))
            )
        )
    )
}

/// Prefix-matching helper used to classify FP and SIMD register names (non-allocating).
pub fn xa_air_ra_parcopy_starts_with_p(s: Val, pfx: Val) -> Val {
    string_eq_at(s, 0, pfx)
}

/// Checks whether an ASCII code point is a decimal digit `'0'..'9'`.
pub fn xa_air_ra_parcopy_digit_p(cc: Val) -> Val {
    ((cc >= 48) && (cc <= 57))
}

/// Identifies 128-bit+ SIMD locations (tagged SIMD slots, `ymm*`/`zmm*`, or AArch64 `q*`/`v*` regs).
pub fn xa_air_ra_parcopy_simd_loc_p(loc: Val) -> Val {
    if pairp(loc) {
        (
            al_eq(head(loc), sym("simd-slot")) ||
            (
                al_eq(head(loc), sym("raw-slot")) &&
                (pairp(tail(tail(loc))) && al_eq(nth(2, loc), sym("simd")))
            )
        )
    } else if stringp(loc) {
        al_or(
            xa_air_ra_parcopy_starts_with_p(loc, "ymm"),
            || al_or(
                xa_air_ra_parcopy_starts_with_p(loc, "zmm"),
                || if (loc.len() >= 2) {
                    if ((al_at(loc, 0) == 113) || (al_at(loc, 0) == 118)) {
                        xa_air_ra_parcopy_digit_p(al_at(loc, 1))
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        )
    } else {
        None
    }
}

/// True when the list `xs` has at most `k` elements; walks at most k+1 cells.
pub fn xa_air_ra_len_le_p(xs: Val, k: Val) -> Val {
    if xs.is_none() {
        true
    } else if (k <= 0) {
        None
    } else {
        xa_air_ra_len_le_p(tail(xs), al_wrap((k - 1)))
    }
}

/// xa-air-ra-parcopy-validate for a short copy list: the destinations seen so far live in a list compared with `equal`,
/// as the map keys compare, so the verdict and its order are unchanged without hashing every location.
pub fn xa_air_ra_parcopy_validate_l(copies: Val, tmp_reg: Val, seen: Val) -> Val {
    if copies.is_none() {
        None
    } else {
        let p = head(copies);
        let d = head(p);
        let s = tail(p);
        if ((d == tmp_reg) || (s == tmp_reg)) {
            vec![sym("err"), concat("parcopy tmp-reg conflict: ", format_sexp(tmp_reg))]
        } else if al_truthy(&(xa_air_ra_in_list_p(d, seen))) {
            vec![sym("err"), concat("parcopy duplicate destination: ", format_sexp(d))]
        } else {
            xa_air_ra_parcopy_validate_l(tail(copies), tmp_reg, cons(d, seen))
        }
    }
}

/// Rejects parallel copies that touch the reserved cycle-break temp register or assign the same destination twice.
pub fn xa_air_ra_parcopy_validate(copies: Val, tmp_reg: Val, dsts: Val) -> Val {
    if copies.is_none() {
        None
    } else {
        let p = head(copies);
        let d = head(p);
        let s = tail(p);
        if ((d == tmp_reg) || (s == tmp_reg)) {
            vec![sym("err"), concat("parcopy tmp-reg conflict: ", format_sexp(tmp_reg))]
        } else if dsts.contains_key(d) {
            vec![sym("err"), concat("parcopy duplicate destination: ", format_sexp(d))]
        } else {
            xa_air_ra_parcopy_validate(tail(copies), tmp_reg, map_put(dsts, d, true))
        }
    }
}

/// Drops trivial `dst == src` identity moves before parallel-copy scheduling.
pub fn xa_air_ra_parcopy_filter_self(copies: Val, acc: Val) -> Val {
    if copies.is_none() {
        reverse(acc)
    } else {
        let p = head(copies);
        xa_air_ra_parcopy_filter_self(tail(copies), (if (head(p) == tail(p)) { acc } else { cons(p, acc) }))
    }
}

/// Classifies any location belonging to the unified FP/SIMD register-and-slot partition: SIMD slots and the register
/// names `xmm*`/`ymm*`/`zmm*` and `d`/`q`/`v` followed by a digit (`simd-loc-p` or `fp-reg-p`, dispatched on the
/// first character so general-purpose register names cost one test).
pub fn xa_air_ra_parcopy_fp_simd_p(loc: Val) -> Val {
    if pairp(loc) {
        xa_air_ra_parcopy_simd_loc_p(loc)
    } else if stringp(loc) {
        let n = loc.len();
        if (n == 0) {
            None
        } else {
            let c0 = al_at(loc, 0);
            if (c0 == 120) {
                xa_air_ra_parcopy_starts_with_p(loc, "xmm")
            } else if (c0 == 121) {
                xa_air_ra_parcopy_starts_with_p(loc, "ymm")
            } else if (c0 == 122) {
                xa_air_ra_parcopy_starts_with_p(loc, "zmm")
            } else if ((c0 == 113) || (c0 == 118) || (c0 == 100)) {
                (if (n >= 2) { xa_air_ra_parcopy_digit_p(al_at(loc, 1)) } else { None })
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Checks whether an FP/SIMD copy partition touches any 16-byte SIMD location to select wide scratch temporaries.
pub fn xa_air_ra_parcopy_has_simd_p(copies: Val) -> Val {
    if copies.is_none() {
        None
    } else if (al_truthy(&(xa_air_ra_parcopy_simd_loc_p(head(head(copies))))) ||
        al_truthy(&(xa_air_ra_parcopy_simd_loc_p(tail(head(copies)))))) {
        true
    } else {
        xa_air_ra_parcopy_has_simd_p(tail(copies))
    }
}

/// Checks whether a copy partition names a 256-bit "ymm" register (x86-64 edges carrying AVX vectors), whose cycles
/// must break through the 32-byte `ymm-tmp` rather than a 16-byte temp.
pub fn xa_air_ra_parcopy_has_ymm_p(copies: Val) -> Val {
    if copies.is_none() {
        None
    } else if ((stringp(head(head(copies))) &&
            al_truthy(&(xa_air_ra_parcopy_starts_with_p(head(head(copies)), "ymm")))) ||
        (stringp(tail(head(copies))) &&
            al_truthy(&(xa_air_ra_parcopy_starts_with_p(tail(head(copies)), "ymm"))))) {
        true
    } else {
        xa_air_ra_parcopy_has_ymm_p(tail(copies))
    }
}

/// Splits parallel copies into initial FP/SIMD and GPR buckets while seeding the set of FP/SIMD-touched locations.
pub fn xa_air_ra_parcopy_seed(copies: Val, fp_locs: Val, fp_simd_acc: Val, gpr_acc: Val) -> Val {
    if copies.is_none() {
        vec![fp_locs, fp_simd_acc, reverse(gpr_acc)]
    } else {
        let p = head(copies);
        let d = head(p);
        let s = tail(p);
        if (al_truthy(&(xa_air_ra_parcopy_fp_simd_p(d))) || al_truthy(&(xa_air_ra_parcopy_fp_simd_p(s)))) {
            xa_air_ra_parcopy_seed(tail(copies), map_put(map_put(fp_locs, d, true), s, true), cons(p, fp_simd_acc), gpr_acc)
        } else {
            xa_air_ra_parcopy_seed(tail(copies), fp_locs, fp_simd_acc, cons(p, gpr_acc))
        }
    }
}

/// Iterates transitive closure over shared slots so any move touching an FP/SIMD-connected slot stays in the FP/SIMD partition.
pub fn xa_air_ra_parcopy_expand(rem: Val, fp_locs: Val, fp_simd_acc: Val, gpr_acc: Val, changed: Val) -> Val {
    if rem.is_none() {
        if al_truthy(&(changed)) {
            xa_air_ra_parcopy_expand(reverse(gpr_acc), fp_locs, fp_simd_acc, None, None)
        } else {
            vec![reverse(gpr_acc), reverse(fp_simd_acc)]
        }
    } else {
        let p = head(rem);
        let d = head(p);
        let s = tail(p);
        if (fp_locs.contains_key(d) || fp_locs.contains_key(s)) {
            xa_air_ra_parcopy_expand(tail(rem), map_put(map_put(fp_locs, d, true), s, true), cons(p, fp_simd_acc), gpr_acc, true)
        } else {
            xa_air_ra_parcopy_expand(tail(rem), fp_locs, fp_simd_acc, cons(p, gpr_acc), changed)
        }
    }
}

/// Partition GPR vs unified FP/SIMD moves (with transitive slot-closure so shared raw-slots stay together); without an
/// FP/SIMD move no location can join that partition, so the closure is skipped.
pub fn xa_air_ra_parcopy_partition(copies: Val) -> Val {
    let seeded = xa_air_ra_parcopy_seed(copies, HashMap::new(), None, None);
    if (nth(1, seeded)).is_none() {
        vec![nth(2, seeded), None]
    } else {
        xa_air_ra_parcopy_expand(nth(2, seeded), nth(0, seeded), nth(1, seeded), None, None)
    }
}

/// Counts how many pending parallel copies still read each source location to find safe overwrite targets.
pub fn xa_air_ra_parcopy_src_counts(rem: Val, counts: Val) -> Val {
    if rem.is_none() {
        counts
    } else {
        let s = tail(head(rem));
        let c0 = counts.get(s);
        xa_air_ra_parcopy_src_counts(tail(rem), map_put(counts, s, al_wrap(((if c0.is_none() { 0 } else { c0 }) + 1))))
    }
}

/// Finds a pending copy whose destination has zero remaining readers so it can be emitted without clobbering live inputs.
pub fn xa_air_ra_parcopy_find_ready(rem: Val, counts: Val, prev_rev: Val) -> Val {
    if rem.is_none() {
        None
    } else {
        let p = head(rem);
        let c0 = counts.get(head(p));
        if ((if c0.is_none() { 0 } else { c0 }) == 0) {
            cons(p, xa_rev_prepend(prev_rev, tail(rem)))
        } else {
            xa_air_ra_parcopy_find_ready(tail(rem), counts, cons(p, prev_rev))
        }
    }
}

/// True when some pending copy of `rem` reads location `d`.
pub fn xa_air_ra_parcopy_read_p(rem: Val, d: Val) -> Val {
    if rem.is_none() {
        None
    } else if (tail(head(rem)) == d) {
        true
    } else {
        xa_air_ra_parcopy_read_p(tail(rem), d)
    }
}

/// xa-air-ra-parcopy-find-ready for a short pending list `all`: a copy is ready when no pending copy reads its
/// destination (a zero source count), found by scanning instead of building the count map; same pick and order.
pub fn xa_air_ra_parcopy_find_ready_l(rem: Val, all: Val, prev_rev: Val) -> Val {
    if rem.is_none() {
        None
    } else {
        let p = head(rem);
        if al_truthy(&(xa_air_ra_parcopy_read_p(all, head(p)))) {
            xa_air_ra_parcopy_find_ready_l(tail(rem), all, cons(p, prev_rev))
        } else {
            cons(p, xa_rev_prepend(prev_rev, tail(rem)))
        }
    }
}

/// Picks a slot-targeted copy within a cycle so x86-64 can break memory cycles via `scratch-slot` instead of starving `r11`.
pub fn xa_air_ra_parcopy_find_slot_pair(rem: Val) -> Val {
    if rem.is_none() {
        None
    } else if al_truthy(&(xa_air_ra_parcopy_slot_p(head(head(rem))))) {
        head(rem)
    } else {
        xa_air_ra_parcopy_find_slot_pair(tail(rem))
    }
}

/// Redirects all pending copies reading `old-src` to read from the cycle-break temporary `new-src`.
pub fn xa_air_ra_parcopy_rewrite_src(rem: Val, old_src: Val, new_src: Val, acc: Val) -> Val {
    if rem.is_none() {
        reverse(acc)
    } else {
        let p = head(rem);
        xa_air_ra_parcopy_rewrite_src(tail(rem), old_src, new_src, cons((if (tail(p) == old_src) { cons(head(p), new_src) } else { p }), acc))
    }
}

/// Emit move lowering mem-to-mem via `mem-tmp` (never emitting mem-to-mem directly!)
pub fn xa_air_ra_parcopy_emit_mov(dst: Val, src: Val, mem_tmp: Val, acc: Val) -> Val {
    if (al_truthy(&(xa_air_ra_parcopy_slot_p(dst))) && al_truthy(&(xa_air_ra_parcopy_slot_p(src)))) {
        cons(vec![sym("mov"), dst, mem_tmp], cons(vec![sym("mov"), mem_tmp, src], acc))
    } else {
        cons(vec![sym("mov"), dst, src], acc)
    }
}

/// The pending copy of `rem` reading location `loc`, or nil.
pub fn xa_air_ra_parcopy_reader(rem: Val, loc: Val) -> Val {
    if rem.is_none() {
        None
    } else if (tail(head(rem)) == loc) {
        head(rem)
    } else {
        xa_air_ra_parcopy_reader(tail(rem), loc)
    }
}

/// True when the cycle from copy `p` (each destination read by the next pending copy, back to `p0`, at most `k` steps)
/// holds a slot-to-slot copy, or is no simple cycle, so the memory temp `r11` cannot hold its broken value.
pub fn xa_air_ra_parcopy_cycle_m2m_p(rem: Val, p0: Val, p: Val, k: Val) -> Val {
    let nx = xa_air_ra_parcopy_reader(rem, head(p));
    if (nx.is_none() || (k <= 0)) {
        true
    } else if (al_truthy(&(xa_air_ra_parcopy_slot_p(head(p)))) &&
        al_truthy(&(xa_air_ra_parcopy_slot_p(tail(p))))) {
        true
    } else if (head(nx) == head(p0)) {
        None
    } else {
        xa_air_ra_parcopy_cycle_m2m_p(rem, p0, nx, al_wrap((k - 1)))
    }
}

/// The first register of `rtmps` (`(reg . free-p)`) that may break the cycle through pending copy `p0` (all pending
/// copies lie on simple cycles when none is ready): a free register (no memory move uses it) always, the memory temp
/// only for a cycle without a slot-to-slot copy, since only that cycle's copies run while it holds the broken value.
/// `m2m` is 'unknown until the cycle is walked; nil when no register may.
pub fn xa_air_ra_parcopy_pick_rtmp(rem: Val, p0: Val, rtmps: Val, m2m: Val) -> Val {
    if rtmps.is_none() {
        None
    } else if al_truthy(&(tail(head(rtmps)))) {
        head(head(rtmps))
    } else if al_eq(m2m, sym("unknown")) {
        xa_air_ra_parcopy_pick_rtmp(rem, p0, rtmps, xa_air_ra_parcopy_cycle_m2m_p(rem, p0, p0, xa_list_len(rem)))
    } else if (!al_truthy(&(m2m))) {
        head(head(rtmps))
    } else {
        xa_air_ra_parcopy_pick_rtmp(rem, p0, tail(rtmps), m2m)
    }
}

/// True when a copy of `copies` reads or writes location `loc`.
pub fn xa_air_ra_parcopy_touches_p(copies: Val, loc: Val) -> Val {
    if copies.is_none() {
        None
    } else if ((head(head(copies)) == loc) || (tail(head(copies)) == loc)) {
        true
    } else {
        xa_air_ra_parcopy_touches_p(tail(copies), loc)
    }
}

/// Sequentializes a register-class copy partition by emitting ready moves and breaking remaining cycles with bounded
/// steps. The cycle to break is the one through a slot destination when `slot-cycle-tmp` (x64 scratch-slot) is set
/// and one exists, else the first pending copy's; its temp is a register of `rtmps` (xa-air-ra-parcopy-pick-rtmp) when
/// one may, else `slot-cycle-tmp` at that slot or `cycle-tmp` (A64 x16 while x17 moves mem-to-mem, or fp/simd temps).
pub fn xa_air_ra_parcopy_loop(rem: Val, cycle_tmp: Val, mem_tmp: Val, slot_cycle_tmp: Val, rtmps: Val, steps: Val, max_steps: Val, acc: Val) -> Val {
    if rem.is_none() {
        reverse(acc)
    } else if (steps >= max_steps) {
        vec![sym("err"), "parcopy iteration cap exceeded"]
    } else {
        let ready = if al_truthy(&(xa_air_ra_len_le_p(rem, 8))) {
            xa_air_ra_parcopy_find_ready_l(rem, rem, None)
        } else {
            xa_air_ra_parcopy_find_ready(rem, xa_air_ra_parcopy_src_counts(rem, HashMap::new()), None)
        };
        if (!ready.is_none()) {
            let p = head(ready);
            let nrem = tail(ready);
            xa_air_ra_parcopy_loop(nrem, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps, al_wrap((steps + 1)), max_steps, xa_air_ra_parcopy_emit_mov(head(p), tail(p), mem_tmp, acc))
        } else {
            let slot_p = (if slot_cycle_tmp.is_none() { None } else { xa_air_ra_parcopy_find_slot_pair(rem) });
            let p0 = (if slot_p.is_none() { head(rem) } else { slot_p });
            let rt = xa_air_ra_parcopy_pick_rtmp(rem, p0, rtmps, sym("unknown"));
            let d0 = head(p0);
            let ctmp = (if (!rt.is_none()) { rt } else { (if (!slot_p.is_none()) { slot_cycle_tmp } else { cycle_tmp }) });
            let nrem = xa_air_ra_parcopy_rewrite_src(rem, d0, ctmp, None);
            let acc1 = xa_air_ra_parcopy_emit_mov(ctmp, d0, mem_tmp, acc);
            xa_air_ra_parcopy_loop(nrem, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps, al_wrap((steps + 1)), max_steps, acc1)
        }
    }
}

/// Runs the parallel-copy scheduler on one non-empty class partition with a `4*(N+1)` step bound.
pub fn xa_air_ra_parcopy_run_part(part: Val, cycle_tmp: Val, mem_tmp: Val, slot_cycle_tmp: Val, rtmps: Val) -> Val {
    if part.is_none() {
        None
    } else {
        xa_air_ra_parcopy_loop(part, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps, 0, al_wrap((4 * al_wrap((1 + xa_list_len(part))))), None)
    }
}

/// Top-level parallel-copy resolver without frame facts (xa-air-ra-resolve-parcopy-fp).
pub fn xa_air_ra_resolve_parcopy(copies: Val, tmp_reg: Val) -> Val {
    xa_air_ra_resolve_parcopy_fp(copies, tmp_reg, None)
}

/// Validates, partitions GPR vs FP/SIMD copies and emits mem-to-mem-free moves. x86-64 GPR cycles break through `r11`
/// unless a slot-to-slot copy needs it (never through an XMM register: a `val` would lose its GC-root provenance).
/// `fpo`, a frame fact of a function without SIMD values (nil: none), is `(list fp-reg)`: scalar FP slot-to-slot copies
/// then move through `r11` and FP cycles break through `fp-reg` (the free FP scratch `xmm15`) or `r11`, never through a
/// frame slot.
pub fn xa_air_ra_resolve_parcopy_fp(copies: Val, tmp_reg: Val, fpo: Val) -> Val {
    let verr = if al_truthy(&(xa_air_ra_len_le_p(copies, 8))) {
        xa_air_ra_parcopy_validate_l(copies, tmp_reg, None)
    } else {
        xa_air_ra_parcopy_validate(copies, tmp_reg, HashMap::new())
    };
    if (!verr.is_none()) {
        verr
    } else {
        let filtered = xa_air_ra_parcopy_filter_self(copies, None);
        let is_a64 = (tmp_reg == "x16");
        let scal_p = (pairp(fpo) && (!al_truthy(&(is_a64))));
        let fpr = if (al_truthy(&(scal_p)) &&
                (!head(fpo).is_none()) &&
                (!(al_truthy(&(xa_air_ra_parcopy_touches_p(filtered, head(fpo))))))) {
            head(fpo)
        } else {
            None
        };
        if filtered.is_none() {
            None
        } else if tail(filtered).is_none() {
            let d = head(head(filtered));
            let s = tail(head(filtered));
            reverse(xa_air_ra_parcopy_emit_mov(d, s, (if (!(al_truthy(&(xa_air_ra_parcopy_fp_simd_p(d))) || al_truthy(&(xa_air_ra_parcopy_fp_simd_p(s))))) { (if al_truthy(&(is_a64)) { "x17" } else { tmp_reg }) } else { (if (al_truthy(&(xa_air_ra_parcopy_simd_loc_p(d))) || al_truthy(&(xa_air_ra_parcopy_simd_loc_p(s)))) { vec![sym("simd-tmp2")] } else { (if al_truthy(&(scal_p)) { tmp_reg } else { vec![sym("fp-tmp2")] }) }) }), None))
        } else {
            let parts = xa_air_ra_parcopy_partition(filtered);
            let gpr_part = nth(0, parts);
            let fp_simd_part = nth(1, parts);
            let gpr_mem_tmp = (if al_truthy(&(is_a64)) { "x17" } else { tmp_reg });
            let gpr_slot_tmp = (if al_truthy(&(is_a64)) { None } else { vec![sym("scratch-slot")] });
            let gpr_rt = (if al_truthy(&(is_a64)) { None } else { vec![cons(tmp_reg, None)] });
            let r_gpr = xa_air_ra_parcopy_run_part(gpr_part, tmp_reg, gpr_mem_tmp, gpr_slot_tmp, gpr_rt);
            if (pairp(r_gpr) && al_eq(head(r_gpr), sym("err"))) {
                r_gpr
            } else {
                let has_ymm = xa_air_ra_parcopy_has_ymm_p(fp_simd_part);
                let has_simd = xa_air_ra_parcopy_has_simd_p(fp_simd_part);
                let scal = (if al_truthy(&(scal_p)) { (!al_truthy(&(has_simd))) } else { None });
                let fp_cycle_tmp = (if al_truthy(&(has_ymm)) { vec![sym("ymm-tmp")] } else { (if al_truthy(&(has_simd)) { vec![sym("simd-tmp")] } else { vec![sym("fp-tmp")] }) });
                let fp_mem_tmp = (if al_truthy(&(has_simd)) { vec![sym("simd-tmp2")] } else { (if al_truthy(&(scal)) { tmp_reg } else { vec![sym("fp-tmp2")] }) });
                let fp_rt = (if (!al_truthy(&(scal))) { None } else { (if fpr.is_none() { vec![cons(tmp_reg, None)] } else { vec![cons(fpr, true)] }) });
                let r_fp_simd = xa_air_ra_parcopy_run_part(fp_simd_part, fp_cycle_tmp, fp_mem_tmp, None, fp_rt);
                if (pairp(r_fp_simd) && al_eq(head(r_fp_simd), sym("err"))) {
                    r_fp_simd
                } else {
                    xa_append_fast(r_gpr, r_fp_simd)
                }
            }
        }
    }
}

/// Result record:
/// (vec 'ra-result mode target-name loc-map loc-vec counted-p n-gc-slots
///      saved-roots saved-rawsave saved-fpsave raw-bytes total-frame-bytes
///      scrub-plan parcopies moves order ivinfo save-plan)
/// Accessor for the allocator mode (`'full` or `'fast`) recorded in an `ra-result`.
pub fn xa_air_ra_res_mode(r: Val) -> Val {
    r[1]
}

/// Accessor for the vreg-ID-to-location map (physical register or stack slot) in an `ra-result`.
pub fn xa_air_ra_res_loc_map(r: Val) -> Val {
    r[3]
}

/// Accessor for the dense vreg-index-ordered location vector in an `ra-result`.
pub fn xa_air_ra_res_loc_vec(r: Val) -> Val {
    r[4]
}

/// Accessor for whether the function requires a GC-counted root frame.
pub fn xa_air_ra_res_counted_p(r: Val) -> Val {
    r[5]
}

/// Accessor for the total number of GC root slots (saved roots plus GC spills and alignment padding).
pub fn xa_air_ra_res_n_gc_slots(r: Val) -> Val {
    r[6]
}

/// Accessor for callee-saved root registers (paired with GC slot indices when counted, bare names otherwise).
pub fn xa_air_ra_res_saved_roots(r: Val) -> Val {
    r[7]
}

/// Accessor for callee-saved raw GPRs that must be preserved in the raw frame area.
pub fn xa_air_ra_res_saved_rawsave(r: Val) -> Val {
    r[8]
}

/// Accessor for callee-saved FP registers that must be preserved in the raw frame area.
pub fn xa_air_ra_res_saved_fpsave(r: Val) -> Val {
    r[9]
}

/// Accessor for the aligned byte size of the non-GC raw spill and callee-save frame area.
pub fn xa_air_ra_res_raw_bytes(r: Val) -> Val {
    r[10]
}

/// Accessor for the aligned total stack frame size (GC header + GC slots + raw area).
pub fn xa_air_ra_res_total_frame_bytes(r: Val) -> Val {
    r[11]
}

/// Accessor for the per-`h.arena.exit` list of dead root locations to zero before releasing an arena.
pub fn xa_air_ra_res_scrub_plan(r: Val) -> Val {
    r[12]
}

/// Accessor for the resolved per-edge sequentialized move lists for all CFG block arguments.
pub fn xa_air_ra_res_parcopies(r: Val) -> Val {
    r[13]
}

/// Accessor for pre/post-instruction constraint fixup, reload, spill, and tied-copy move records.
pub fn xa_air_ra_res_moves(r: Val) -> Val {
    r[14]
}

/// Accessor for the RPO block order used to linearize and allocate the function.
pub fn xa_air_ra_res_order(r: Val) -> Val {
    r[15]
}

/// Accessor for the `ra-ivinfo` interval and instruction metadata bundle.
pub fn xa_air_ra_res_ivinfo(r: Val) -> Val {
    r[16]
}

/// Accessor for the cold-safepoint save plan `((pos (reg save-loc rk) ...) ...)` (ascending positions; nil if none).
pub fn xa_air_ra_res_save_plan(r: Val) -> Val {
    if (r.len() > 17) {
        r[17]
    } else {
        None
    }
}

/// Returns true if a location is a GC-traced stack slot `(gc-slot idx)`.
pub fn xa_air_ra_gc_slot_p(loc: Val) -> Val {
    (pairp(loc) && al_eq(head(loc), sym("gc-slot")))
}

/// Returns true if a location is an untraced raw stack slot `(raw-slot idx)`.
pub fn xa_air_ra_raw_slot_p(loc: Val) -> Val {
    (pairp(loc) && al_eq(head(loc), sym("raw-slot")))
}

/// Returns true if a location is either a GC stack slot or a raw stack slot.
pub fn xa_air_ra_any_slot_p(loc: Val) -> Val {
    al_or(xa_air_ra_gc_slot_p(loc), || xa_air_ra_raw_slot_p(loc))
}

/// Flag-liveness checks:
/// pre-inst moves (reload, fixup-in, tied-copy) at ipos: fstart < ipos <= fend
/// post-inst moves (spill, fixup-out) at dpos: fstart < dpos < fend
pub fn xa_air_ra_in_flag_pre_p(pos: Val, flag_ranges: Val) -> Val {
    if flag_ranges.is_none() {
        None
    } else if al_truthy(&({
        let fr = head(flag_ranges);
        ((head(fr) < pos) && (pos <= tail(fr)))
    })) {
        true
    } else {
        xa_air_ra_in_flag_pre_p(pos, tail(flag_ranges))
    }
}

/// Checks via linear scan whether a post-instruction move at `pos` lies strictly inside any live condition-flag range.
pub fn xa_air_ra_in_flag_post_p(pos: Val, flag_ranges: Val) -> Val {
    if flag_ranges.is_none() {
        None
    } else if al_truthy(&({
        let fr = head(flag_ranges);
        ((head(fr) < pos) && (pos < tail(fr)))
    })) {
        true
    } else {
        xa_air_ra_in_flag_post_p(pos, tail(flag_ranges))
    }
}

/// Advances a sorted flag-range cursor past ranges that ended strictly before `pos` for amortized-O(1) queries.
pub fn xa_air_ra_advance_fr(pos: Val, frs: Val) -> Val {
    if (pairp(frs) && (tail(head(frs)) < pos)) {
        xa_air_ra_advance_fr(pos, tail(frs))
    } else {
        frs
    }
}

/// Fast sorted-cursor flag-liveness test (`fstart < pos <= fend`) for pre-instruction moves.
pub fn xa_air_ra_in_flag_pre_sorted_p(pos: Val, frs: Val) -> Val {
    if frs.is_none() {
        None
    } else {
        let fr = head(frs);
        if (head(fr) >= pos) {
            None
        } else if (pos <= tail(fr)) {
            true
        } else {
            xa_air_ra_in_flag_pre_sorted_p(pos, tail(frs))
        }
    }
}

/// Fast sorted-cursor flag-liveness test (`fstart < pos < fend`) for post-instruction moves.
pub fn xa_air_ra_in_flag_post_sorted_p(pos: Val, frs: Val) -> Val {
    if frs.is_none() {
        None
    } else {
        let fr = head(frs);
        if (head(fr) >= pos) {
            None
        } else if (pos < tail(fr)) {
            true
        } else {
            xa_air_ra_in_flag_post_sorted_p(pos, tail(frs))
        }
    }
}

/// Build compact clobber structure: (vec target call-sp-vec explicit-clob-map)
/// Calls and default safepoints (safepoints without explicit clobbers) share one sorted vector
/// for all scratch+fp regs instead of duplicating & sorting 24+ times per function.
pub fn xa_air_ra_clob_add_regs(regs: Val, pos: Val, cmap: Val) -> Val {
    if regs.is_none() {
        cmap
    } else {
        let r = head(regs);
        let cur = cmap.get(r);
        xa_air_ra_clob_add_regs(tail(regs), pos, map_put(cmap, r, cons(pos, cur)))
    }
}

/// Records instruction-specific clobber lists and tracks which positions supplied explicit clobbers.
pub fn xa_air_ra_clob_add_explicit(clob_list: Val, tgt_all: Val, all_ptr: Val, all_pos: Val, cmap: Val, pos_m: Val) -> Val {
    if clob_list.is_none() {
        vec![cmap, pos_m, reverse(all_pos)]
    } else {
        let it = head(clob_list);
        let pos = head(it);
        let regs = tail(it);
        if ((!all_ptr.is_none()) && al_eq(regs, all_ptr)) {
            xa_air_ra_clob_add_explicit(tail(clob_list), tgt_all, all_ptr, cons(pos, all_pos), cmap, map_put(pos_m, pos, true))
        } else if (regs == tgt_all) {
            xa_air_ra_clob_add_explicit(tail(clob_list), tgt_all, regs, cons(pos, all_pos), cmap, map_put(pos_m, pos, true))
        } else {
            xa_air_ra_clob_add_explicit(tail(clob_list), tgt_all, all_ptr, all_pos, xa_air_ra_clob_add_regs(regs, pos, cmap), map_put(pos_m, pos, true))
        }
    }
}

/// Applies default caller-saved clobbers at safepoints that did not declare an explicit clobber list.
pub fn xa_air_ra_clob_filter_sps(sps: Val, explicit_pos_m: Val, acc: Val) -> Val {
    if sps.is_none() {
        reverse(acc)
    } else {
        let p = head(sps);
        if explicit_pos_m.contains_key(p) {
            xa_air_ra_clob_filter_sps(tail(sps), explicit_pos_m, acc)
        } else {
            xa_air_ra_clob_filter_sps(tail(sps), explicit_pos_m, cons(p, acc))
        }
    }
}

/// Checks whether an integer list is already strictly ascending after `prev`.
pub fn xa_air_ra_strict_asc_loop(xs: Val, prev: Val) -> Val {
    if xs.is_none() {
        true
    } else if (head(xs) <= prev) {
        None
    } else {
        xa_air_ra_strict_asc_loop(tail(xs), head(xs))
    }
}

/// Normalizes an integer list into a strictly ascending sorted set, returning it unchanged when already canonical.
pub fn xa_air_ra_ensure_iset(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if tail(xs).is_none() {
        xs
    } else if al_truthy(&(xa_air_ra_strict_asc_loop(tail(xs), head(xs)))) {
        xs
    } else {
        xa_air_ra_iset_from_list(xs)
    }
}

/// Sorts, deduplicates, and converts each register's clobber positions into a binary-searchable vector.
pub fn xa_air_ra_clob_finalize_regs(regs: Val, cmap: Val, out: Val) -> Val {
    if regs.is_none() {
        out
    } else {
        let r = head(regs);
        let h = cmap.get(r);
        if h.is_none() {
            xa_air_ra_clob_finalize_regs(tail(regs), cmap, out)
        } else {
            let sorted = xa_air_ra_iset_from_list(h);
            xa_air_ra_clob_finalize_regs(tail(regs), cmap, map_put(out, r, xa_air_list_to_vec(sorted)))
        }
    }
}

/// Builds the per-physical-register sorted clobber position table from calls, safepoints, and explicit clobbers.
pub fn xa_air_ra_build_clob_map(target: Val, safepoints: Val, calls: Val, clob_list: Val) -> Val {
    let has_exp = (!clob_list.is_none());
    let tgt_all = xa_air_ra_tgt_all_caller(target);
    let er = if al_truthy(&(has_exp)) {
        xa_air_ra_clob_add_explicit(clob_list, tgt_all, None, None, HashMap::new(), HashMap::new())
    } else {
        vec![HashMap::new(), HashMap::new(), None]
    };
    let exp_raw = nth(0, er);
    let exp_pos_m = nth(1, er);
    let all_pos = nth(2, er);
    let def_sps = if al_truthy(&(has_exp)) {
        xa_air_ra_clob_filter_sps(safepoints, exp_pos_m, None)
    } else {
        safepoints
    };
    let csp0 = xa_air_ra_iset_union(xa_air_ra_ensure_iset(calls), xa_air_ra_ensure_iset(def_sps));
    let csp_list = if all_pos.is_none() {
        csp0
    } else {
        xa_air_ra_iset_union(csp0, xa_air_ra_ensure_iset(all_pos))
    };
    let csp_vec = (if csp_list.is_none() { None } else { xa_air_list_to_vec(csp_list) });
    let exp_out = if (exp_raw.len() == 0) {
        HashMap::new()
    } else {
        xa_air_ra_clob_finalize_regs(map_keys(exp_raw), exp_raw, HashMap::new())
    };
    vec![target, csp_vec, exp_out]
}

/// Groups soft fixed-operand uses `(reg pos . vid)` (latest first) into `reg -> ((pos . vid) ...)` lists in ascending
/// position order.
pub fn xa_air_ra_soft_group(evs: Val, m: Val) -> Val {
    if evs.is_none() {
        m
    } else {
        let ev = head(evs);
        let r = head(ev);
        xa_air_ra_soft_group(tail(evs), map_put(m, r, cons(tail(ev), m.get(r))))
    }
}

/// Extends a clobber structure with the soft fixed-operand map built from the interval walk's soft uses `soft-l`
/// (element 3; unchanged when there is none).
pub fn xa_air_ra_clob_map_with_soft(clob_map: Val, soft_l: Val) -> Val {
    if soft_l.is_none() {
        clob_map
    } else {
        vec![clob_map[0], clob_map[1], clob_map[2], xa_air_ra_soft_group(soft_l, HashMap::new())]
    }
}

/// Tests via binary search whether physical register `preg` is clobbered strictly inside live interval `(s, e)`.
pub fn xa_air_ra_reg_clobbered_p(preg: Val, s: Val, e: Val, clob_map: Val) -> Val {
    if (s < 0) {
        None
    } else {
        let tgt = clob_map[0];
        let csp_v = clob_map[1];
        let exp_m = clob_map[2];
        if ((!csp_v.is_none()) &&
            (al_truthy(&(xa_air_ra_tgt_is_scratch_p(tgt, preg))) ||
                al_truthy(&(xa_air_ra_tgt_is_fp_p(tgt, preg)))) &&
            al_truthy(&(xa_air_ra_vec_any_between_p(csp_v, s, e)))) {
            true
        } else if (exp_m.len() == 0) {
            None
        } else {
            let v = exp_m.get(preg);
            if v.is_none() {
                None
            } else {
                xa_air_ra_vec_any_between_p(v, s, e)
            }
        }
    }
}

/// Walks crossed positions `ps`: a call or default safepoint (in `csp-v`) clobbers every scratch/FP register (`all-p`),
/// an explicit clobber list only the registers indexed in `ev`.
pub fn xa_air_ra_reg_clobbered_at_loop(ps: Val, all_p: Val, csp_v: Val, ev: Val) -> Val {
    if ps.is_none() {
        None
    } else if (al_truthy(&(all_p)) && al_truthy(&(xa_air_ra_vec_has_p(csp_v, head(ps))))) {
        true
    } else if ((!ev.is_none()) && al_truthy(&(xa_air_ra_vec_has_p(ev, head(ps))))) {
        true
    } else {
        xa_air_ra_reg_clobbered_at_loop(tail(ps), all_p, csp_v, ev)
    }
}

/// True when physical register `preg` is clobbered at any of the positions in `ps`.
pub fn xa_air_ra_reg_clobbered_at_p(preg: Val, ps: Val, clob_map: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let tgt = clob_map[0];
        let csp_v = clob_map[1];
        let exp_m = clob_map[2];
        let all_p = if (!csp_v.is_none()) {
            al_or(xa_air_ra_tgt_is_scratch_p(tgt, preg), || xa_air_ra_tgt_is_fp_p(tgt, preg))
        } else {
            None
        };
        xa_air_ra_reg_clobbered_at_loop(ps, all_p, csp_v, (if (exp_m.len() == 0) { None } else { exp_m.get(preg) }))
    }
}

/// True when `preg` is clobbered by an instruction interval `iv` is live across: its hole-aware crossed positions when
/// known, else any clobber strictly inside its linear span.
pub fn xa_air_ra_iv_clobbered_p(preg: Val, iv: Val, clob_map: Val) -> Val {
    let xp = xa_air_ra_iv_xp(iv);
    if al_eq(xp, sym("span")) {
        xa_air_ra_reg_clobbered_p(preg, iv[2], iv[3], clob_map)
    } else {
        xa_air_ra_reg_clobbered_at_p(preg, xp, clob_map)
    }
}

/// True when two ascending closed range lists `((lo . hi) ...)` share a position.
pub fn xa_air_ra_ranges_meet_p(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else if (tail(head(a)) < head(head(b))) {
        xa_air_ra_ranges_meet_p(tail(a), b)
    } else if (tail(head(b)) < head(head(a))) {
        xa_air_ra_ranges_meet_p(a, tail(b))
    } else {
        true
    }
}

/// True when ascending range list `a` intersects single closed range `[lo, hi]`.
pub fn xa_air_ra_ranges_meet1_p(a: Val, lo: Val, hi: Val) -> Val {
    if a.is_none() {
        None
    } else if (tail(head(a)) < lo) {
        xa_air_ra_ranges_meet1_p(tail(a), lo, hi)
    } else if (head(head(a)) <= hi) {
        true
    } else {
        None
    }
}

/// Fast-path occupancy fit check for a single closed range `[lo, hi]`.
pub fn xa_air_ra_lx_fits1_p(occ: Val, lo: Val, hi: Val) -> Val {
    if occ.is_none() {
        true
    } else {
        let e0 = head(occ);
        let oend = head(e0);
        if (oend < lo) {
            xa_air_ra_lx_fits1_p(tail(occ), lo, hi)
        } else {
            let ors = head(tail(e0));
            if tail(ors).is_none() {
                if (head(head(ors)) <= hi) {
                    None
                } else {
                    xa_air_ra_lx_fits1_p(tail(occ), lo, hi)
                }
            } else if al_truthy(&(xa_air_ra_ranges_meet1_p(ors, lo, hi))) {
                None
            } else {
                xa_air_ra_lx_fits1_p(tail(occ), lo, hi)
            }
        }
    }
}

/// True when no unexpired occupant in `occ` has a live range meeting the ranges `rs` of an interval starting at `s`.
pub fn xa_air_ra_lx_fits_p(occ: Val, rs: Val, s: Val) -> Val {
    if occ.is_none() {
        true
    } else if (pairp(rs) && tail(rs).is_none()) {
        xa_air_ra_lx_fits1_p(occ, head(head(rs)), tail(head(rs)))
    } else if ((head(head(occ)) >= s) && al_truthy(&(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs)))) {
        None
    } else {
        xa_air_ra_lx_fits_p(tail(occ), rs, s)
    }
}

/// True when every unexpired occupant of `occ` whose ranges meet `rs` belongs to copy class `cls` (it holds the same bits).
pub fn xa_air_ra_lx_fits_class_p(occ: Val, rs: Val, s: Val, cls: Val) -> Val {
    if occ.is_none() {
        true
    } else if ((head(head(occ)) >= s) &&
        (!(xa_air_ra_iv_class(tail(tail(head(occ)))) == cls)) &&
        al_truthy(&(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs)))) {
        None
    } else {
        xa_air_ra_lx_fits_class_p(tail(occ), rs, s, cls)
    }
}

/// True when pure copy `iv` may take its source's register (occupancy `occ`): it crosses no call, safepoint, or cold
/// safepoint (explicit arithmetic clobbers are excluded by `cm` at the caller) and conflicts only with its copy class.
pub fn xa_air_ra_lx_copy_fits_p(occ: Val, iv: Val, rs: Val, s: Val) -> Val {
    let r = xa_air_ra_iv_croot(iv);
    if (!r.is_none()) {
        if iv[4].is_none() {
            if (!(al_eq(xa_air_ra_iv_xp(iv), sym("csp")))) {
                xa_air_ra_lx_fits_class_p(occ, rs, s, r)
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

/// Unexpired occupants (span end at or after `s`) of an occupancy list (reversed).
pub fn xa_air_ra_occ_live(occ: Val, s: Val, acc: Val) -> Val {
    if occ.is_none() {
        acc
    } else if (head(head(occ)) < s) {
        xa_air_ra_occ_live(tail(occ), s, acc)
    } else if (acc.is_none() && tail(occ).is_none()) {
        occ
    } else {
        xa_air_ra_occ_live(tail(occ), s, cons(head(occ), acc))
    }
}

/// Returns nil for no conflict, the only conflicting occupancy record, or 'many. Eviction can never
/// take a second conflicting occupant, so stop there instead of materializing and traversing a list.
// local
fn xa_air_ra_lx_conflict(occ: Val, rs: Val, s: Val, first: Val) -> Val {
    if occ.is_none() {
        first
    } else if ((head(head(occ)) >= s) && al_truthy(&(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs)))) {
        if first.is_none() {
            xa_air_ra_lx_conflict(tail(occ), rs, s, head(occ))
        } else {
            sym("many")
        }
    } else {
        xa_air_ra_lx_conflict(tail(occ), rs, s, first)
    }
}

/// Occupancy list without the entry `ent` (identity), reversed.
pub fn xa_air_ra_occ_drop(occ: Val, ent: Val, acc: Val) -> Val {
    if occ.is_none() {
        acc
    } else if al_eq(head(occ), ent) {
        xa_air_ra_occ_drop(tail(occ), ent, acc)
    } else {
        xa_air_ra_occ_drop(tail(occ), ent, cons(head(occ), acc))
    }
}

/// True when an ascending `(pos . vid)` list holds a position strictly inside a range of `rs` that belongs to another vreg.
pub fn xa_air_ra_soft_hit_p(ps: Val, vid: Val, rs: Val) -> Val {
    if (ps.is_none() || rs.is_none()) {
        None
    } else if (tail(head(rs)) <= head(head(ps))) {
        xa_air_ra_soft_hit_p(ps, vid, tail(rs))
    } else if (head(head(rs)) >= head(head(ps))) {
        xa_air_ra_soft_hit_p(tail(ps), vid, rs)
    } else if (tail(head(ps)) == vid) {
        xa_air_ra_soft_hit_p(tail(ps), vid, rs)
    } else {
        true
    }
}

/// First register of index list `cands` that interval `vid` (ranges `rs`, start `s`, clobber mask `cm`) fits in and is
/// unclobbered at, skipping soft fixed-operand clobbers (a variable shift count in rcx: the backend saves and restores
/// that register around the instruction) when `softv` (index -> ascending `(pos . vid)` list) is given; -1 if none.
pub fn xa_air_ra_lx_free_pass(cands: Val, active: Val, rs: Val, s: Val, cm: Val, softv: Val, vid: Val) -> Val {
    if cands.is_none() {
        -1
    } else {
        let i = head(cands);
        if (((cm & al_wrap((1 << (i & 63)))) == 0) &&
            al_truthy(&({
                let occ = al_vec_ref(active, i);
                (if occ.is_none() { true } else { xa_air_ra_lx_fits_p(occ, rs, s) })
            })) &&
            (softv.is_none() ||
                al_truthy(&({
                    let ps = al_vec_ref(softv, i);
                    (ps.is_none() || (!(al_truthy(&(xa_air_ra_soft_hit_p(ps, vid, rs))))))
                })))) {
            i
        } else {
            xa_air_ra_lx_free_pass(tail(cands), active, rs, s, cm, softv, vid)
        }
    }
}

/// Free candidate register index for an interval, preferring one without soft fixed-operand clobbers; -1 if none.
pub fn xa_air_ra_lx_pick_free(cands: Val, active: Val, rs: Val, s: Val, cm: Val, softv: Val, vid: Val) -> Val {
    if softv.is_none() {
        xa_air_ra_lx_free_pass(cands, active, rs, s, cm, None, vid)
    } else {
        let i = xa_air_ra_lx_free_pass(cands, active, rs, s, cm, softv, vid);
        if (i < 0) {
            xa_air_ra_lx_free_pass(cands, active, rs, s, cm, None, vid)
        } else {
            i
        }
    }
}

/// Lazy-deletion expiration for a hole-aware spill bank `#(act free nx end-m occ-m arid-m)`: moves slots whose
/// current `end-m` ended strictly before `s` to `free` (marking `end-m = -2` and clearing `occ-m`/`arid-m`).
// local
fn xa_air_ra_sb_expire(act: Val, free: Val, nx: i64, end_m: Val, occ_m: Val, arid_m: Val, s: i64) -> Val {
    if (act.is_none() || (xa_air_ra_heap_min_key(act) >= s)) {
        vec![act, free, nx, end_m, occ_m, arid_m]
    } else {
        let k = xa_air_ra_heap_min_key(act);
        let slot = xa_air_ra_heap_min_val(act);
        let act1 = xa_air_ra_heap_pop(act);
        let cur = end_m.get(slot);
        if (numberp(cur) && (cur == k)) {
            xa_air_ra_sb_expire(act1, xa_air_ra_heap_push(free, slot, slot), nx, map_put(end_m, slot, -2), map_del(occ_m, slot), map_del(arid_m, slot), s)
        } else {
            xa_air_ra_sb_expire(act1, free, nx, end_m, occ_m, arid_m, s)
        }
    }
}

/// Pops the lowest-index still-free (`end-m == -2`) slot from `free`, skipping entries already taken by coalescing.
// local
fn xa_air_ra_sb_pop_free(free: Val, end_m: Val) -> Val {
    if free.is_none() {
        cons(-1, None)
    } else {
        let slot = xa_air_ra_heap_min_val(free);
        let f1 = xa_air_ra_heap_pop(free);
        if (end_m.get(slot) == -2) {
            cons(slot, f1)
        } else {
            xa_air_ra_sb_pop_free(f1, end_m)
        }
    }
}

/// Commits spilled interval `iv` (ranges `rs`, `[s, e]`, arena-born `arid-p`) into `slot` of bank `bk`; returns `(slot . bk1)`.
// local
fn xa_air_ra_sb_commit(bk: Val, slot: i64, iv: Val, rs: Val, s: i64, e: i64, arid_p: Val) -> Val {
    let act = bk[0];
    let free = bk[1];
    let nx = bk[2];
    let end_m = bk[3];
    let occ_m = bk[4];
    let arid_m = bk[5];
    let oe0 = end_m.get(slot);
    let oe = (if numberp(oe0) { oe0 } else { -2 });
    let ne = (if ((oe == -2) || (e > oe)) { e } else { oe });
    let act1 = (if ((oe == -2) || (ne > oe)) { xa_air_ra_heap_push(act, ne, slot) } else { act });
    let occ0 = (if ((oe == -2) || (s < 0)) { None } else { xa_air_ra_occ_live(occ_m.get(slot), s, None) });
    let occ1 = (if (s < 0) { occ_m } else { map_put(occ_m, slot, cons(cons(e, cons(rs, iv)), occ0)) });
    cons(
        slot,
        vec![
            act1,
            free,
            (if (slot >= nx) { al_wrap((slot + 1)) } else { nx }),
            map_put(end_m, slot, ne),
            occ1,
            (if al_truthy(&(arid_p)) { map_put(arid_m, slot, true) } else { arid_m })
        ]
    )
}

/// Finds an already-assigned same-bank spill slot among edge-copy partners `ps` whose ranges do not meet `rs`, or -1.
// local
fn xa_air_ra_sb_partner(ps: Val, locs: Val, gc_p: Val, rs: Val, s: i64, end_m: Val, occ_m: Val, arid_m: Val) -> i64 {
    if ps.is_none() {
        -1
    } else {
        let pl = locs.get(head(ps));
        let same = (if al_truthy(&(gc_p)) { xa_air_ra_gc_slot_p(pl) } else { xa_air_ra_raw_slot_p(pl) });
        let slot = (if al_truthy(&(same)) { nth(1, pl) } else { -1 });
        let oe = (if (slot >= 0) { end_m.get(slot) } else { None });
        let ok = if (slot >= 0) {
            if (oe == -2) {
                true
            } else {
                if al_truthy(&(gc_p)) {
                    (if (!arid_m.contains_key(slot)) { xa_air_ra_lx_fits_p(occ_m.get(slot), rs, s) } else { None })
                } else {
                    None
                }
            }
        } else {
            None
        };
        if al_truthy(&(ok)) {
            slot
        } else {
            xa_air_ra_sb_partner(tail(ps), locs, gc_p, rs, s, end_m, occ_m, arid_m)
        }
    }
}

/// Scans active GC slots `[i, lim)` for a dead-interval lifetime-hole fit (disjoint ranges), or -1.
// local
fn xa_air_ra_sb_hole(i: i64, lim: i64, gc_p: Val, rs: Val, s: i64, occ_m: Val, arid_m: Val) -> i64 {
    if ((!al_truthy(&(gc_p))) || (i >= lim)) {
        -1
    } else if ((!arid_m.contains_key(i)) && al_truthy(&(xa_air_ra_lx_fits_p(occ_m.get(i), rs, s)))) {
        i
    } else {
        xa_air_ra_sb_hole(al_wrap((i + 1)), lim, gc_p, rs, s, occ_m, arid_m)
    }
}

/// Allocates a same-bank spill slot: optional partner coalescing, expired-slot reuse, optional bounded hole reuse, or fresh.
// local
fn xa_air_ra_sb_alloc(bk: Val, iv: Val, rs: Val, s: i64, e: i64, gc_p: Val, locs: Val, hole_ok: Val) -> Val {
    let arid_p = (if al_truthy(&(gc_p)) { ((iv.len() > 8) && (!iv[8].is_none())) } else { None });
    let bk1 = xa_air_ra_sb_expire(bk[0], bk[1], bk[2], bk[3], bk[4], bk[5], s);
    let nx = bk1[2];
    let end_m = bk1[3];
    let occ_m = bk1[4];
    let arid_m = bk1[5];
    let p0 = if ((!al_truthy(&(hole_ok))) || (s < 0) || al_truthy(&(arid_p))) {
        -1
    } else {
        xa_air_ra_sb_partner(xa_air_ra_iv_ein(iv), locs, gc_p, rs, s, end_m, occ_m, arid_m)
    };
    let ps = if ((!al_truthy(&(hole_ok))) || (p0 >= 0) || (s < 0) || al_truthy(&(arid_p))) {
        p0
    } else {
        xa_air_ra_sb_partner(xa_air_ra_iv_eout(iv), locs, gc_p, rs, s, end_m, occ_m, arid_m)
    };
    if (ps >= 0) {
        xa_air_ra_sb_commit(bk1, ps, iv, rs, s, e, arid_p)
    } else {
        let pf = xa_air_ra_sb_pop_free(bk1[1], end_m);
        let fs = head(pf);
        let bk2 = vec![bk1[0], tail(pf), nx, end_m, occ_m, arid_m];
        if (fs >= 0) {
            xa_air_ra_sb_commit(bk2, fs, iv, rs, s, e, arid_p)
        } else {
            let hs = if ((!al_truthy(&(hole_ok))) || (s < 0) || al_truthy(&(arid_p)) || (nx <= 0)) {
                -1
            } else {
                xa_air_ra_sb_hole(0, xa_air_ra_min2(nx, 32), gc_p, rs, s, occ_m, arid_m)
            };
            xa_air_ra_sb_commit(bk2, (if (hs >= 0) { hs } else { nx }), iv, rs, s, e, arid_p)
        }
    }
}

/// Copy-class spill-bank key `(cls . bank)` for non-SIMD spilled intervals that may safely share one stack slot
/// (unconditionally skips intervals crossing any safepoint or `'csp` to satisfy `xa-air-ra-chk-coloc` in both GC
/// and `nogc` functions, and separates `'gc`/`'raw` banks when `allow-gc-p` is set).
// local
fn xa_air_ra_spill_cc_key(iv: Val, allow_gc_p: Val) -> Val {
    let rk = xa_air_ra_rep_kind(iv[1]);
    if (al_eq(rk, sym("simd")) || (iv.len() < 6)) {
        None
    } else if (al_truthy(&(iv[4])) || al_eq(xa_air_ra_iv_xp(iv), sym("csp"))) {
        None
    } else {
        cons(
            xa_air_ra_iv_class(iv),
            (if (al_truthy(&(allow_gc_p)) && al_eq(rk, sym("val"))) { sym("gc") } else { sym("raw") })
        )
    }
}

/// Precompute `(max-end . multi-p)` per `(cls . bank)` so multi-member copy classes reserve their full `[s, e_cls]`
/// span while single-member intervals keep their exact hole-aware live ranges for dead-interval slot reuse.
// local
fn xa_air_ra_spill_cc_ends(ivs: Val, allow_gc_p: Val, acc: Val) -> Val {
    if ivs.is_none() {
        acc
    } else {
        let iv = head(ivs);
        let k = xa_air_ra_spill_cc_key(iv, allow_gc_p);
        let e = iv[3];
        let cur = (if k.is_none() { None } else { acc.get(k) });
        xa_air_ra_spill_cc_ends(tail(ivs), allow_gc_p, (if k.is_none() { acc } else { (if cur.is_none() { map_put(acc, k, cons(e, None)) } else { map_put(acc, k, cons((if (e > head(cur)) { e } else { head(cur) }), true)) }) }))
    }
}

/// Pack spill homes by strictly separated GC/raw banks with optional partner/hole reuse, expired reuse, and copy-class sharing.
pub fn xa_air_ra_pack_spill_slots(ivs: Val, allow_gc_p: Val, locs: Val, gbk: Val, rbk: Val, sizes: Val, cends: Val, cslots: Val, hole_ok: Val) -> Val {
    if ivs.is_none() {
        vec![locs, gbk[2], rbk[2], sizes]
    } else {
        let iv = head(ivs);
        let vid = iv[0];
        let rk = xa_air_ra_rep_kind(iv[1]);
        let s = iv[2];
        let ck0 = xa_air_ra_spill_cc_key(iv, allow_gc_p);
        let ce = (if ck0.is_none() { None } else { cends.get(ck0) });
        let ck = (if (pairp(ce) && al_truthy(&(tail(ce)))) { ck0 } else { None });
        let hit = (if ck.is_none() { None } else { cslots.get(ck) });
        if (!hit.is_none()) {
            xa_air_ra_pack_spill_slots(tail(ivs), allow_gc_p, map_put(locs, vid, hit), gbk, rbk, sizes, cends, cslots, hole_ok)
        } else {
            let e0 = iv[3];
            let e = (if ck.is_none() { e0 } else { head(ce) });
            let rs = (if ck.is_none() { xa_air_ra_iv_ranges(iv) } else { vec![cons(s, e)] });
            if (al_truthy(&(allow_gc_p)) && al_eq(rk, sym("val"))) {
                let a = xa_air_ra_sb_alloc(gbk, iv, rs, s, e, true, locs, hole_ok);
                let loc = vec![sym("gc-slot"), head(a)];
                xa_air_ra_pack_spill_slots(tail(ivs), allow_gc_p, map_put(locs, vid, loc), tail(a), rbk, sizes, cends, (if ck.is_none() { cslots } else { map_put(cslots, ck, loc) }), hole_ok)
            } else {
                let a = xa_air_ra_sb_alloc(rbk, iv, rs, s, e, None, locs, hole_ok);
                let slot = head(a);
                let loc = vec![sym("raw-slot"), slot];
                xa_air_ra_pack_spill_slots(tail(ivs), allow_gc_p, map_put(locs, vid, loc), gbk, tail(a), (if al_eq(rk, sym("simd")) { map_put(sizes, slot, 16) } else { sizes }), cends, (if ck.is_none() { cslots } else { map_put(cslots, ck, loc) }), hole_ok)
            }
        }
    }
}

/// Build the final spill map with optional hole/partner reuse (`hole-ok = nil` on AArch64 to preserve `[A-CSP]` anchor proofs).
pub fn xa_air_ra_lx_spill_homes_opt(st: Val, allow_gc_p: Val, hole_ok: Val) -> Val {
    let spills = st[2];
    let locs = st[0];
    if spills.is_none() {
        vec![locs, 0, 0, HashMap::new()]
    } else {
        let sorted = xa_air_ra_sort(spills, sym("iv-start"));
        let cends = xa_air_ra_spill_cc_ends(sorted, allow_gc_p, HashMap::new());
        let ebk = vec![None, None, 0, HashMap::new(), HashMap::new(), HashMap::new()];
        xa_air_ra_pack_spill_slots(sorted, allow_gc_p, locs, ebk, ebk, HashMap::new(), cends, HashMap::new(), hole_ok)
    }
}

/// Build the final spill map with hole/partner reuse enabled (default x86-64/Wasm32 and selftests).
pub fn xa_air_ra_lx_spill_homes(st: Val, allow_gc_p: Val) -> Val {
    xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, true)
}

/// Unit selftest for hole-aware GC spill reuse, GC/raw isolation, copy-class hull guard, cold eviction, and bucket verifier.
pub fn xa_air_ra_spill_reuse_selftest() -> Val {
    let h0 = vec![
        0,
        "val",
        0,
        50,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![cons(0, 10), cons(40, 50)],
        None
    ];
    let h1 = vec![
        1,
        "val",
        15,
        30,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![cons(15, 30)],
        None
    ];
    let h2 = vec![
        2,
        "i64",
        15,
        30,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![cons(15, 30)],
        None
    ];
    let r1 = xa_air_ra_lx_spill_homes(vec![HashMap::new(), None, vec![h0, h1, h2], None, 0], true);
    let c1 = vec![
        1,
        "val",
        20,
        30,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![cons(20, 30)],
        0
    ];
    let c2 = vec![
        2,
        "val",
        15,
        35,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![cons(15, 35)],
        None
    ];
    let r2 = xa_air_ra_lx_spill_homes(vec![HashMap::new(), None, vec![h0, c1, c2], None, 0], true);
    let wm90 = map_put(HashMap::new(), 0, 90);
    let wm100 = map_put(HashMap::new(), 0, 100);
    let e_sh = cons(29, cons(vec![cons(10, 29)], vec![0, "i64", 10, 29, None]));
    let e_lg = cons(209, cons(vec![cons(10, 209)], vec![0, "i64", 10, 209, None]));
    let e_ptr = cons(29, cons(vec![cons(10, 29)], vec![0, "ptr", 10, 29, None]));
    let d_sh = xa_air_ra_evict_one_w(e_sh, 10, 500, 200, 1000, 200, wm90);
    let d_lg = xa_air_ra_evict_one_w(e_lg, 10, 500, 200, 1000, 200, wm90);
    let d_no = xa_air_ra_evict_one_w(e_sh, 10, 500, 200, 1000, 200, wm100);
    let d_pt = xa_air_ra_evict_one_w(e_ptr, 10, 500, 200, 1000, 200, wm90);
    let ov = vec![
        3,
        "i64",
        35,
        45,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![cons(35, 45)],
        None
    ];
    let tc = vec![
        4,
        "i64",
        50,
        60,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![cons(50, 60)],
        None
    ];
    vec![
        (
            (r1[1] == 1) &&
            (
                (r1[2] == 1) &&
                (
                    (r1[0].get(0) == vec![sym("gc-slot"), 0]) &&
                    ((r1[0].get(1) == vec![sym("gc-slot"), 0]) && (r1[0].get(2) == vec![sym("raw-slot"), 0]))
                )
            )
        ),
        (
            (r2[1] == 2) &&
            (
                (r2[2] == 0) &&
                (
                    (r2[0].get(0) == vec![sym("gc-slot"), 0]) &&
                    ((r2[0].get(1) == vec![sym("gc-slot"), 0]) && (r2[0].get(2) == vec![sym("gc-slot"), 1]))
                )
            )
        ),
        (
            (d_lg > 0) &&
            (
                (d_sh > d_lg) &&
                (
                    (d_no == -1) &&
                    (
                        (d_pt == -1) &&
                        (
                            (xa_air_ra_chk_bucket_sorted(
                                vec![h0, h1],
                                None,
                                vec![sym("raw-slot"), 0],
                                HashMap::new(),
                                None,
                                None
                            )).is_none() &&
                            (
                                pairp(
                                    xa_air_ra_chk_bucket_sorted(
                                        vec![h0, ov],
                                        None,
                                        vec![sym("raw-slot"), 0],
                                        HashMap::new(),
                                        None,
                                        None
                                    )
                                ) &&
                                (
                                    pairp(
                                        xa_air_ra_chk_bucket_sorted(
                                            vec![h0, tc],
                                            None,
                                            vec![sym("raw-slot"), 0],
                                            HashMap::new(),
                                            None,
                                            None
                                        )
                                    ) &&
                                    (xa_air_ra_chk_bucket_sorted(
                                        vec![h0, tc],
                                        None,
                                        vec![sym("raw-slot"), 0],
                                        map_put(HashMap::new(), cons(4, 0), true),
                                        None,
                                        None
                                    )).is_none()
                                )
                            )
                        )
                    )
                )
            )
        )
    ]
}

/// Adds `delta` to `vid`'s accumulated spill weight in `wm`.
pub fn xa_air_ra_w_add(vid: Val, delta: Val, wm: Val) -> Val {
    let cur = wm.get(vid);
    map_put(wm, vid, (if cur.is_none() { delta } else { al_wrap((cur + delta)) }))
}

/// Adds `delta` spill weight for every operand vreg in `opnds`.
pub fn xa_air_ra_w_opnds(opnds: Val, delta: Val, wm: Val) -> Val {
    if opnds.is_none() {
        wm
    } else {
        xa_air_ra_w_opnds(tail(opnds), delta, xa_air_ra_w_add(head(opnds)[1], delta, wm))
    }
}

/// Adds `delta` spill weight for every vreg ID in `vids`.
pub fn xa_air_ra_w_vids(vids: Val, delta: Val, wm: Val) -> Val {
    if vids.is_none() {
        wm
    } else {
        xa_air_ra_w_vids(tail(vids), delta, xa_air_ra_w_add(head(vids), delta, wm))
    }
}

/// Adds `delta` spill weight for source and destination vregs of edge-copy pairs; a self-copy (a loop-invariant value
/// passed back unchanged) emits no move and adds nothing.
pub fn xa_air_ra_w_ec_pairs(pairs: Val, delta: Val, wm: Val) -> Val {
    if pairs.is_none() {
        wm
    } else {
        let p = head(pairs);
        xa_air_ra_w_ec_pairs(tail(pairs), delta, if (head(p) == tail(p)) {
            wm
        } else {
            xa_air_ra_w_add(head(p), delta, xa_air_ra_w_add(tail(p), delta, wm))
        })
    }
}

/// Adds `delta` spill weight across all outgoing edge copies of a block.
pub fn xa_air_ra_w_ecs(ecs: Val, delta: Val, wm: Val) -> Val {
    if ecs.is_none() {
        wm
    } else {
        xa_air_ra_w_ecs(tail(ecs), delta, xa_air_ra_w_ec_pairs(nth(1, head(ecs)), delta, wm))
    }
}

/// Accumulates per-vreg spill weights across one block's MIR instructions.
pub fn xa_air_ra_w_insts(minsts: Val, i: Val, n: Val, bw: Val, wm: Val) -> Val {
    if (i >= n) {
        wm
    } else {
        let mi = al_vec_ref(minsts, i);
        let __th_1 = wm;
        let __th_2 = xa_air_ra_w_opnds(mi[1], bw, __th_1);
        let __th_3 = xa_air_ra_w_opnds(mi[2], bw, __th_2);
        xa_air_ra_w_insts(minsts, al_wrap((i + 1)), n, bw, __th_3)
    }
}

/// Spill weight of one operand of block `bid` (natural-loop depths `dv`, nil without loops): 1 in a cold block, else
/// 10^(min(d, 4) + 1) at depth d, so a reload or store inside a loop costs ten times one outside it.
pub fn xa_air_ra_w_blk_bw(blk: Val, bid: Val, dv: Val) -> Val {
    if al_truthy(&(blk[2])) {
        1
    } else {
        let d = (if dv.is_none() { 0 } else { al_vec_ref(dv, bid) });
        if (d <= 0) {
            10
        } else if (d == 1) {
            100
        } else if (d == 2) {
            1000
        } else if (d == 3) {
            10000
        } else {
            100000
        }
    }
}

/// Accumulates loop-depth-weighted spill costs for all vregs across `order`: every operand, block parameter (its
/// incoming move) and edge-copy end costs its block's weight.
pub fn xa_air_ra_w_blks(ord: Val, blks: Val, dv: Val, wm: Val) -> Val {
    if ord.is_none() {
        wm
    } else {
        let bid = head(ord);
        let blk = al_vec_ref(blks, bid);
        let bw = xa_air_ra_w_blk_bw(blk, bid, dv);
        let minsts = blk[4];
        let __th_1 = wm;
        let __th_2 = xa_air_ra_w_vids(blk[3], (if (bw >= 100) { al_wrap((bw * 4)) } else { bw }), __th_1);
        let __th_3 = xa_air_ra_w_insts(minsts, 0, minsts.len(), bw, __th_2);
        let __th_4 = xa_air_ra_w_ecs(blk[6], bw, __th_3);
        xa_air_ra_w_blks(tail(ord), blks, dv, __th_4)
    }
}

/// Dense twin of xa-air-ra-w-add on a unique vid-indexed weight vector, updated in place.
// local
// !unique: wm: !i64-vec, -> !i64-vec
fn xa_air_ra_wv_add(vid: Val, delta: Val, wm: Vec<i64>) -> Vec<i64> {
    if (numberp(vid) && (vid >= 0) && (vid < wm.len())) {
        i64_vec_set(wm, vid, al_wrap((al_vec_ref(wm, vid) + delta)))
    } else {
        wm
    }
}

/// Dense twin of xa-air-ra-w-opnds (operand vids read in place, each added as xa-air-ra-wv-add does).
// local
// !unique: wm: !i64-vec, -> !i64-vec
fn xa_air_ra_wv_opnds(opnds: Val, delta: Val, wm: Vec<i64>) -> Vec<i64> {
    if opnds.is_none() {
        wm
    } else {
        let vid = head(opnds)[1];
        xa_air_ra_wv_opnds(tail(opnds), delta, if (numberp(vid) && (vid >= 0) && (vid < wm.len())) {
            i64_vec_set(wm, vid, al_wrap((al_vec_ref(wm, vid) + delta)))
        } else {
            wm
        })
    }
}

/// Dense twin of xa-air-ra-w-vids.
// local
// !unique: wm: !i64-vec, -> !i64-vec
fn xa_air_ra_wv_vids(vids: Val, delta: Val, wm: Vec<i64>) -> Vec<i64> {
    if vids.is_none() {
        wm
    } else {
        xa_air_ra_wv_vids(tail(vids), delta, xa_air_ra_wv_add(head(vids), delta, wm))
    }
}

/// Dense twin of xa-air-ra-w-ec-pairs (self-copies add nothing).
// local
// !unique: wm: !i64-vec, -> !i64-vec
fn xa_air_ra_wv_ec_pairs(pairs: Val, delta: Val, wm: Vec<i64>) -> Vec<i64> {
    if pairs.is_none() {
        wm
    } else {
        let p = head(pairs);
        xa_air_ra_wv_ec_pairs(tail(pairs), delta, if (head(p) == tail(p)) {
            wm
        } else {
            xa_air_ra_wv_add(head(p), delta, xa_air_ra_wv_add(tail(p), delta, wm))
        })
    }
}

/// Dense twin of xa-air-ra-w-ecs.
// local
// !unique: wm: !i64-vec, -> !i64-vec
fn xa_air_ra_wv_ecs(ecs: Val, delta: Val, wm: Vec<i64>) -> Vec<i64> {
    if ecs.is_none() {
        wm
    } else {
        xa_air_ra_wv_ecs(tail(ecs), delta, xa_air_ra_wv_ec_pairs(nth(1, head(ecs)), delta, wm))
    }
}

/// Dense twin of xa-air-ra-w-insts (uses and defs of each MIR instruction).
// local
// !unique: wm: !i64-vec, -> !i64-vec
fn xa_air_ra_wv_insts(minsts: Val, i: Val, n: Val, bw: Val, wm: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        wm
    } else {
        let mi = al_vec_ref(minsts, i);
        xa_air_ra_wv_insts(minsts, al_wrap((i + 1)), n, bw, xa_air_ra_wv_opnds(mi[2], bw, xa_air_ra_wv_opnds(mi[1], bw, wm)))
    }
}

/// Dense twin of xa-air-ra-w-blks: the same sums (accumulation order is irrelevant) without a map update per operand.
// !unique: wm: !i64-vec, -> !i64-vec
pub fn xa_air_ra_wv_blks(ord: Val, blks: Val, dv: Val, wm: Vec<i64>) -> Vec<i64> {
    if ord.is_none() {
        wm
    } else {
        let bid = head(ord);
        let blk = al_vec_ref(blks, bid);
        let bw = xa_air_ra_w_blk_bw(blk, bid, dv);
        let minsts = blk[4];
        xa_air_ra_wv_blks(tail(ord), blks, dv, xa_air_ra_wv_ecs(blk[6], bw, xa_air_ra_wv_insts(minsts, 0, minsts.len(), bw, xa_air_ra_wv_vids(blk[3], (if (bw >= 100) { al_wrap((bw * 4)) } else { bw }), wm))))
    }
}

/// Dense weight-vector length (one past the largest vreg id), or -1 when an id is not a non-negative fixnum or the ids
/// are too sparse to index densely (the map-based weights then apply).
pub fn xa_air_ra_w_dense_len(vregs: Val, i: Val, n: Val, hi: Val) -> Val {
    if (i >= n) {
        if (hi > al_wrap((al_wrap((4 * n)) + 1024))) {
            -1
        } else {
            hi
        }
    } else {
        let vid = (al_vec_ref(vregs, i))[0];
        if (numberp(vid) && (vid >= 0)) {
            xa_air_ra_w_dense_len(vregs, al_wrap((i + 1)), n, (if (vid >= hi) { al_wrap((vid + 1)) } else { hi }))
        } else {
            -1
        }
    }
}

/// Computes per-vreg loop-depth-weighted spill costs (dense vector when vid range allows, else map).
pub fn xa_air_ra_compute_weights(order: Val, blks: Val, vregs: Val) -> Val {
    xa_air_ra_compute_weights_impl(order, blks, vregs, None)
}

/// Target-aware spill weights (adds x86-64 cheap pure-immediate `l.add` constant decay on x86-64).
pub fn xa_air_ra_compute_weights_tgt(order: Val, blks: Val, vregs: Val, target: Val) -> Val {
    xa_air_ra_compute_weights_impl(order, blks, vregs, target)
}

/// Downweight 1-bit `pwf_` writability flags (`bw/8`, min 1) so cold-guard flags spill before hot arithmetic / LUTs.
// !unique: wm: !i64-vec, -> !i64-vec
pub fn xa_air_ra_wv_depri_pwf(vregs: Val, i: i64, n: i64, wm: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        wm
    } else {
        let vr = al_vec_ref(vregs, i);
        let vid = vr[0];
        let nm = vr[1];
        xa_air_ra_wv_depri_pwf(vregs, al_wrap((i + 1)), n, if (stringp(nm) &&
                (nm.len() >= 4) &&
                al_truthy(&(string_eq_at(nm, 0, "pwf_"))) &&
                numberp(vid) &&
                (vid >= 0) &&
                (vid < wm.len())) {
            {
                let cur = al_vec_ref(wm, vid);
                i64_vec_set(wm, vid, (if (cur > 8) { (cur >> 3) } else { (if (cur > 0) { 1 } else { 0 }) }))
            }
        } else {
            wm
        })
    }
}

/// Reads the accumulated spill weight for `vid` from a dense weight vector or map, defaulting to 0 when no weight
/// table is active.
pub fn xa_air_ra_iv_weight(vid: Val, weight_m: Val) -> Val {
    if weight_m.is_none() {
        0
    } else if i64_vecp(weight_m) {
        if (numberp(vid) && (vid >= 0) && (vid < weight_m.len())) {
            al_vec_ref(weight_m, vid)
        } else {
            0
        }
    } else {
        let w = weight_m.get(vid);
        if w.is_none() {
            0
        } else {
            w
        }
    }
}

/// Latest end below `s` among the occupants of `occ` (the ones xa-air-ra-occ-live drops), at least `m`.
pub fn xa_air_ra_occ_dropped_max(occ: Val, s: Val, m: Val) -> Val {
    if occ.is_none() {
        m
    } else if (head(head(occ)) < s) {
        xa_air_ra_occ_dropped_max(tail(occ), s, xa_air_ra_max2(m, head(head(occ))))
    } else {
        xa_air_ra_occ_dropped_max(tail(occ), s, m)
    }
}

/// True when no occupant left in `occ` (expired ones included) has live ranges meeting `rs`.
pub fn xa_air_ra_lx_fits_all_p(occ: Val, rs: Val) -> Val {
    if occ.is_none() {
        true
    } else if al_truthy(&(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs))) {
        None
    } else {
        xa_air_ra_lx_fits_all_p(tail(occ), rs)
    }
}

/// First register of index list `cands` other than `q` that occupant `v` (ranges `vrs`, clobber mask `vcm`) fits for its
/// whole life, restricted to the registers set in `used` when `used-only` (taking no new callee-saved register); -1 if
/// none.
pub fn xa_air_ra_lx_reloc_pick(cands: Val, q: Val, v: Val, vrs: Val, vcm: Val, active: Val, pm: Val, used: Val, used_only: Val) -> Val {
    if cands.is_none() {
        -1
    } else {
        let r = head(cands);
        if ((!(r == q)) &&
            ((vcm & al_wrap((1 << (r & 63)))) == 0) &&
            ((!al_truthy(&(used_only))) || (!((used & al_wrap((1 << (r & 63)))) == 0))) &&
            (al_vec_ref(pm, r) < v[2]) &&
            al_truthy(&(xa_air_ra_lx_fits_all_p(al_vec_ref(active, r), vrs)))) {
            r
        } else {
            xa_air_ra_lx_reloc_pick(tail(cands), q, v, vrs, vcm, active, pm, used, used_only)
        }
    }
}

/// Read-only relocation target search taking `active` and `pm` directly.
// local
fn xa_air_ra_lx_reloc_target_u(ent: Val, q: Val, cx: Val, active: Val, pm: Val, used: i64) -> i64 {
    let v = tail(tail(ent));
    let code = xa_air_ra_lx_cand_code(v, cx[3]);
    if (code.is_none() || (v[2] < 0)) {
        -1
    } else {
        let vc = al_vec_ref(cx[6], code);
        let vrs = head(tail(ent));
        let vcm = if ((code == 1) && cx[13].contains_key(xa_air_ra_iv_class(v))) {
            (xa_air_ra_lx_clob_mask(v, cx) | cx[7][0])
        } else {
            xa_air_ra_lx_clob_mask(v, cx)
        };
        let r = xa_air_ra_lx_reloc_pick(vc, q, v, vrs, vcm, active, pm, used, true);
        if (r >= 0) {
            r
        } else {
            xa_air_ra_lx_reloc_pick(vc, q, v, vrs, vcm, active, pm, used, None)
        }
    }
}

/// Read-only relocation search returning `(list q ent r)` or nil (no mutation of `active` or `loc-map`).
// local
fn xa_air_ra_lx_reloc_find(iv: Val, rs: Val, s: Val, cm: Val, cands: Val, cx: Val, active: Val, pm: Val, used: i64) -> Val {
    if cands.is_none() {
        None
    } else {
        let q = head(cands);
        let ent = if ((cm & al_wrap((1 << (q & 63)))) == 0) {
            xa_air_ra_lx_conflict(al_vec_ref(active, q), rs, s, None)
        } else {
            None
        };
        let r = (if pairp(ent) { xa_air_ra_lx_reloc_target_u(ent, q, cx, active, pm, used) } else { -1 });
        if (r >= 0) {
            vec![q, ent, r]
        } else {
            xa_air_ra_lx_reloc_find(iv, rs, s, cm, tail(cands), cx, active, pm, used)
        }
    }
}

/// Spill-density eviction heuristic: among unclobbered candidate registers whose conflicting occupants are worth
/// evicting, picks the lowest occupant density (farthest end on ties), or -1 when none qualifies. Uses a zero-alloc
/// fast path for lone conflicts (xa-air-ra-evict-one-w) and falls back to multi-occupant eviction (xa-air-ra-evict-many)
/// when lifetime holes stack multiple cheap occupants in one register.
pub fn xa_air_ra_lx_find_evict(cands: Val, active: Val, rs: Val, s: Val, cm: Val, hot_end: Val, iv_len: Val, iv_d: Val, iv_w: Val, weight_m: Val, best: Val, best_w: Val, best_end: Val) -> Val {
    if cands.is_none() {
        best
    } else {
        let i = head(cands);
        let ent = if ((cm & al_wrap((1 << (i & 63)))) == 0) {
            xa_air_ra_lx_conflict(al_vec_ref(active, i), rs, s, None)
        } else {
            None
        };
        let ow = if pairp(ent) {
            xa_air_ra_evict_one_w(ent, s, hot_end, iv_len, iv_d, iv_w, weight_m)
        } else {
            -1
        };
        if ((ow >= 0) && ((best < 0) || (ow < best_w) || ((ow == best_w) && (head(ent) > best_end)))) {
            xa_air_ra_lx_find_evict(tail(cands), active, rs, s, cm, hot_end, iv_len, iv_d, iv_w, weight_m, i, ow, head(ent))
        } else {
            xa_air_ra_lx_find_evict_rest(
                ent,
                i,
                cands,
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
}

/// Representation of vreg vid (vregs are indexed by their dense IDs), or nil when the vector disagrees.
pub fn xa_air_ra_vid_rep(vregs: Val, vid: Val) -> Val {
    if (numberp(vid) && (vid >= 0) && (vid < vregs.len())) {
        let vr = al_vec_ref(vregs, vid);
        if (vr[0] == vid) {
            vr[2]
        } else {
            None
        }
    } else {
        None
    }
}

/// Maps entry-block parameter vregs to their incoming registers: GPR-class params take the target's integer
/// argument registers in order, FP/SIMD params the FP registers the function's layout `lay` assigns (the backends'
/// entry ABI split). A parameter whose representation is unknown stops the mapping (no guesses past it).
pub fn xa_air_ra_param_prefs(params: Val, vregs: Val, target: Val, lay: Val, gidx: Val, fidx: Val, m: Val) -> Val {
    if params.is_none() {
        m
    } else {
        let vid = head(params);
        let rep = xa_air_ra_vid_rep(vregs, vid);
        if rep.is_none() {
            m
        } else {
            let rk = xa_air_ra_rep_kind(rep);
            let fp_p = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
            let args = xa_air_ra_tgt_args(target);
            let reg = (if al_truthy(&(fp_p)) { if al_truthy(&(xa_air_int_fp_arg_reg_p(lay, fidx))) {
                nth(fidx, xa_air_ra_tgt_fp(target))
            } else {
                None
            } } else { (if (gidx < xa_list_len(args)) { nth(gidx, args) } else { None }) });
            xa_air_ra_param_prefs(tail(params), vregs, target, lay, (if al_truthy(&(fp_p)) { gidx } else { al_wrap((gidx + 1)) }), (if al_truthy(&(fp_p)) { al_wrap((fidx + 1)) } else { fidx }), (if reg.is_none() { m } else { map_put(m, vid, reg) }))
        }
    }
}

/// Stores a soft register preference in slot 10 of the intervals in pref-m, copying only the list prefix
/// up to the last annotated interval (left counts the preferences still to place).
pub fn xa_air_ra_add_prefs(ivs: Val, pref_m: Val, left: Val, acc: Val) -> Val {
    if (ivs.is_none() || (left <= 0)) {
        xa_rev_prepend(acc, ivs)
    } else {
        let iv = head(ivs);
        let p = pref_m.get(iv[0]);
        if p.is_none() {
            xa_air_ra_add_prefs(tail(ivs), pref_m, left, cons(iv, acc))
        } else {
            xa_air_ra_add_prefs(tail(ivs), pref_m, al_wrap((left - 1)), cons(map_put(iv, 10, p), acc))
        }
    }
}

/// Attaches entry-parameter preferences so parameters stay in their incoming registers when those are free.
pub fn xa_air_ra_prefer_entry_params(ivs: Val, mfn: Val, target: Val) -> Val {
    let blks = mfn[3];
    let params = (if (blks.len() > 0) { blks[0][3] } else { None });
    let pref_m = if params.is_none() {
        None
    } else {
        xa_air_ra_param_prefs(params, mfn[2], target, xa_air_int_fn_layout(mfn, target), 0, 0, HashMap::new())
    };
    if (pref_m.is_none() || (pref_m.len() == 0)) {
        ivs
    } else {
        xa_air_ra_add_prefs(ivs, pref_m, pref_m.len(), None)
    }
}

/// Linear-scan context `(vec target clob-map allow-gc-p allow-raw-root-p names idx-map pools pool-masks csp-v pos-mask
/// caller-mask softv rp raw-copied)`: the register numbering of `target`, the clobber structure's call/default-safepoint
/// vector, its explicit clobbers as position -> register mask (nil when none, or when `masks-p`: every record carries its
/// clobber mask), its soft fixed-operand uses by register index (nil when none), the scratch-pressure prefix counts
/// `rp` (xa-air-ra-raw-pressure, nil when the scratch registers never run short inside a loop) and the copy classes of
/// `ivs` with a raw member (xa-air-ra-lx-raw-copied).
pub fn xa_air_ra_lx_context(target: Val, clob_map: Val, allow_gc_p: Val, allow_raw_root_p: Val, masks_p: Val, rp: Val, ivs: Val) -> Val {
    let names = xa_air_ra_tgt_reg_names(target);
    let idx_m = xa_air_ra_tgt_reg_idx_map(target);
    let exp_m = clob_map[2];
    let soft_m = (if (clob_map.len() > 3) { clob_map[3] } else { None });
    vec![
        target,
        clob_map,
        allow_gc_p,
        allow_raw_root_p,
        names,
        idx_m,
        xa_air_ra_tgt_idx_pools_vec(target),
        xa_air_ra_tgt_pool_mask_vec(target),
        clob_map[1],
        if (al_truthy(&(masks_p)) || (exp_m.len() == 0)) {
            None
        } else {
            xa_air_ra_lx_pos_masks(map_keys(exp_m), exp_m, idx_m, HashMap::new())
        },
        xa_air_ra_tgt_caller_mask(target),
        if (soft_m.is_none() || (soft_m.len() == 0)) {
            None
        } else {
            xa_air_ra_lx_soft_vec(0, names.len(), names, soft_m, None)
        },
        rp,
        if al_truthy(&(allow_raw_root_p)) {
            HashMap::new()
        } else {
            xa_air_ra_lx_raw_copied(ivs, HashMap::new())
        }
    ]
}

/// Copy classes of the intervals `ivs` with a raw-integer member (`l.val.bits` of a `val`), as a set of class roots: such
/// a member shares its class's register only while the class stays out of the root registers, which raws never use.
pub fn xa_air_ra_lx_raw_copied(ivs: Val, m: Val) -> Val {
    if ivs.is_none() {
        m
    } else {
        let iv = head(ivs);
        let r = xa_air_ra_iv_croot(iv);
        xa_air_ra_lx_raw_copied(tail(ivs), if ((!r.is_none()) && al_eq(xa_air_ra_rep_kind(iv[1]), sym("raw-int"))) {
            map_put(m, r, true)
        } else {
            m
        })
    }
}

/// Adds the register bit of every numbered register in `regs` at each of its explicit clobber positions (`exp-m`:
/// register -> ascending position vector) to the position -> register mask map `m`.
pub fn xa_air_ra_lx_pos_masks(regs: Val, exp_m: Val, idx_m: Val, m: Val) -> Val {
    if regs.is_none() {
        m
    } else {
        let i = idx_m.get(head(regs));
        xa_air_ra_lx_pos_masks(tail(regs), exp_m, idx_m, if i.is_none() {
            m
        } else {
            xa_air_ra_lx_pos_masks_v(exp_m.get(head(regs)), 0, al_wrap((1 << (i & 63))), m)
        })
    }
}

/// Adds register bit `bit` at every position of vector `v` from index `k`.
pub fn xa_air_ra_lx_pos_masks_v(v: Val, k: Val, bit: Val, m: Val) -> Val {
    if (k >= v.len()) {
        m
    } else {
        let p = al_vec_ref(v, k);
        let c = m.get(p);
        xa_air_ra_lx_pos_masks_v(v, al_wrap((k + 1)), bit, map_put(m, p, (if c.is_none() { bit } else { (c | bit) })))
    }
}

/// Vector of the soft fixed-operand `(pos . vid)` lists by register index (registers `names[i..n)`).
pub fn xa_air_ra_lx_soft_vec(i: Val, n: Val, names: Val, soft_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ra_lx_soft_vec(al_wrap((i + 1)), n, names, soft_m, cons(soft_m.get(al_vec_ref(names, i)), acc))
    }
}

/// Fixnum mask of the registers clobbered where `iv` is live across an instruction: its hole-aware crossed positions
/// against the calls and default safepoints (every caller-saved register) and the explicit per-position clobbers; a
/// span-only record (xp = `span`) falls back to the per-register span test.
pub fn xa_air_ra_lx_clob_mask(iv: Val, cx: Val) -> Val {
    let xp = xa_air_ra_iv_xp(iv);
    if (iv.len() > 16) {
        iv[16]
    } else if xp.is_none() {
        0
    } else if al_eq(xp, sym("span")) {
        xa_air_ra_lx_span_mask(iv, cx[1], cx[4], 0, 0)
    } else {
        xa_air_ra_lx_xp_mask(xp, cx[8], cx[9], cx[10], 0)
    }
}

/// Clobber mask over ascending crossed positions `xp` (`csp-v`: call/default-safepoint positions clobbering the caller
/// mask `caller`; `pos-mask`: explicit clobbers by position, or nil).
pub fn xa_air_ra_lx_xp_mask(xp: Val, csp_v: Val, pos_mask: Val, caller: Val, acc: Val) -> Val {
    if xp.is_none() {
        acc
    } else {
        let p = head(xp);
        let a1 = (if al_truthy(&(xa_air_ra_vec_has_p(csp_v, p))) { (acc | caller) } else { acc });
        let pm = (if pos_mask.is_none() { None } else { pos_mask.get(p) });
        xa_air_ra_lx_xp_mask(tail(xp), csp_v, pos_mask, caller, (if pm.is_none() { a1 } else { (a1 | pm) }))
    }
}

/// Span-only clobber mask: bit i is set when xa-air-ra-reg-clobbered-p holds for register `names[i]` over the span.
pub fn xa_air_ra_lx_span_mask(iv: Val, clob_map: Val, names: Val, i: Val, acc: Val) -> Val {
    if (i >= names.len()) {
        acc
    } else {
        xa_air_ra_lx_span_mask(iv, clob_map, names, al_wrap((i + 1)), if al_truthy(&(xa_air_ra_reg_clobbered_p(al_vec_ref(names, i), iv[2], iv[3], clob_map))) {
            (acc | al_wrap((1 << (i & 63))))
        } else {
            acc
        })
    }
}

/// Candidate pool number of an interval (nil: spill), indexing the target's pool vectors: 0 val crossing, 1 val, 2/3
/// raw crossing (without/with the root registers), 4/5 raw (without/with the root registers), 6 fp crossing, 7 fp,
/// 8 simd (pool 9, pool 1 with the root registers first, serves a `val` under scratch pressure, xa-air-ra-ls-step);
/// must-spill intervals and SIMD values crossing a call or safepoint get none. Raw values crossing a call or
/// safepoint never use scratch or fp; `allow-raw-root-p` (no safepoints, no staging) unlocks the root registers.
pub fn xa_air_ra_lx_cand_code(iv: Val, allow_raw_root_p: Val) -> Val {
    if al_truthy(&(iv[9])) {
        None
    } else {
        let rk = xa_air_ra_rep_kind(iv[1]);
        let protected_p = al_or(iv[4], || iv[5]);
        if al_eq(rk, sym("val")) {
            if al_truthy(&(protected_p)) {
                0
            } else {
                1
            }
        } else if al_eq(rk, sym("raw-int")) {
            if al_truthy(&(protected_p)) {
                if al_truthy(&(allow_raw_root_p)) {
                    3
                } else {
                    2
                }
            } else if al_truthy(&(allow_raw_root_p)) {
                5
            } else {
                4
            }
        } else if al_eq(rk, sym("fp")) {
            if al_truthy(&(protected_p)) {
                6
            } else {
                7
            }
        } else if al_eq(rk, sym("simd")) {
            if al_truthy(&(protected_p)) {
                None
            } else {
                8
            }
        } else {
            None
        }
    }
}

/// Register index of name `r` when it is a candidate (mask `cmask`), else -1.
pub fn xa_air_ra_lx_cand_idx(r: Val, idx_m: Val, cmask: Val) -> Val {
    if r.is_none() {
        -1
    } else {
        let i = idx_m.get(r);
        if ((!i.is_none()) && (!((cmask & al_wrap((1 << (i & 63)))) == 0))) {
            i
        } else {
            -1
        }
    }
}

/// Linear-scan allocation step honoring must-spill, fixed hints, tied coalescing, edge-copy partners, entry-parameter
/// preferences, free registers and density eviction, in that order. A `val` live where the integer values outnumber the
/// registers raws may use inside a loop (xa-air-ra-raw-hot-p) takes pool 9 (root registers first) and accepts only root
/// registers from its hints, leaving the caller-saved registers to the raws; any other `val` of a raw-copied class
/// (xa-air-ra-lx-raw-copied) accepts only caller-saved hints, so a root register never spreads to it along an edge copy.
/// Copies `src[i..n)` into `!vec` `dst`.
// local
// !unique: dst: !vec, -> !vec
fn xa_air_ra_copy_uvec(src: Val, i: i64, n: i64, dst: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        dst
    } else {
        xa_air_ra_copy_uvec(src, al_wrap((i + 1)), n, vec_set(dst, i, al_vec_ref(src, i)))
    }
}

/// Copies `src[i..n)` (`i64-vec` or `vec`) into `!i64-vec` `dst`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
fn xa_air_ra_copy_ui64v(src: Val, i: i64, n: i64, dst: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        dst
    } else {
        xa_air_ra_copy_ui64v(src, al_wrap((i + 1)), n, i64_vec_set(dst, i, (if i64_vecp(src) { al_vec_ref(src, i) } else { al_vec_ref(src, i) })))
    }
}

pub fn xa_air_ra_ls_step(iv: Val, cx: Val, st: Val) -> Val {
    let p0 = st[5];
    let pn = (if i64_vecp(p0) { p0.len() } else { p0.len() });
    xa_air_ra_ls_loop_u(vec![iv], cx, st[0], st[1], st[2], st[3], st[4], (if i64_vecp(p0) { p0 } else { xa_air_ra_copy_ui64v(p0, 0, pn, vec![-1; (pn) as usize]) }))
}

/// Adds 1 at the start and -1 past the end of each range of `rs` to the difference vector `dv` (ends past it dropped).
// local
// !unique: dv: !i64-vec, -> !i64-vec
fn xa_air_ra_rp_diff_rs(rs: Val, dv: Vec<i64>) -> Vec<i64> {
    if rs.is_none() {
        dv
    } else {
        let lo = head(head(rs));
        let hi1 = al_wrap((tail(head(rs)) + 1));
        let n = dv.len();
        let d1: Vec<i64> = if ((lo >= 0) && (lo < n)) {
            i64_vec_set(dv, lo, al_wrap((al_vec_ref(dv, lo) + 1)))
        } else {
            dv
        }; // !unique
        xa_air_ra_rp_diff_rs(tail(rs), if ((hi1 >= 0) && (hi1 < n)) {
            i64_vec_set(d1, hi1, al_wrap((al_vec_ref(d1, hi1) - 1)))
        } else {
            d1
        })
    }
}

/// True when interval `iv` competes for the scratch and rawsave registers: referenced, not must-spill, not a pure copy
/// (it shares its class root's register, xa-air-ra-lx-copy-fits-p), and a raw integer or a `val` live across no call or
/// safepoint.
pub fn xa_air_ra_rp_scratch_iv_p(iv: Val) -> Val {
    if (iv[2] >= 0) {
        if iv[9].is_none() {
            if xa_air_ra_iv_croot(iv).is_none() {
                {
                    let rk = xa_air_ra_rep_kind(iv[1]);
                    (al_eq(rk, sym("raw-int")) || (al_eq(rk, sym("val")) && (iv[4].is_none() && iv[5].is_none())))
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

/// Difference vector of the live ranges of the intervals of `ivs` competing for the scratch registers.
// local
// !unique: dv: !i64-vec, -> !i64-vec
fn xa_air_ra_rp_diff(ivs: Val, dv: Vec<i64>) -> Vec<i64> {
    if ivs.is_none() {
        dv
    } else {
        let iv = head(ivs);
        xa_air_ra_rp_diff(tail(ivs), if al_truthy(&(xa_air_ra_rp_scratch_iv_p(iv))) {
            xa_air_ra_rp_diff_rs(xa_air_ra_iv_ranges(iv), dv)
        } else {
            dv
        })
    }
}

/// Adds 1 at `lo` and -1 at `hi` of the difference vector `lm` (positions past it dropped).
// local
// !unique: lm: !i64-vec, -> !i64-vec
fn xa_air_ra_rp_mark(lo: i64, hi: i64, lm: Vec<i64>) -> Vec<i64> {
    let n = lm.len();
    let l1: Vec<i64> = if ((lo >= 0) && (lo < n)) {
        i64_vec_set(lm, lo, al_wrap((al_vec_ref(lm, lo) + 1)))
    } else {
        lm
    }; // !unique
    if ((hi >= 0) && (hi < n)) {
        i64_vec_set(l1, hi, al_wrap((al_vec_ref(l1, hi) - 1)))
    } else {
        l1
    }
}

/// Difference vector of the positions of the blocks of `ord` (spans `spans`) that lie inside a loop (depths `dv`).
// local
// !unique: lm: !i64-vec, -> !i64-vec
fn xa_air_ra_rp_loop_marks(ord: Val, dv: Val, spans: Val, lm: Vec<i64>) -> Vec<i64> {
    if ord.is_none() {
        lm
    } else {
        let b = head(ord);
        let sp = spans.get(b);
        xa_air_ra_rp_loop_marks(tail(ord), dv, spans, if (sp.is_none() || (al_vec_ref(dv, b) < 1)) {
            lm
        } else {
            xa_air_ra_rp_mark(head(sp), tail(sp), lm)
        })
    }
}

/// Replaces the difference vector `dv` in place by the prefix counts of the positions inside a loop (difference vector
/// `lm`) where at least `thr` competing intervals are live.
// local
// !unique: dv: !i64-vec, -> !i64-vec
fn xa_air_ra_rp_prefix(dv: Vec<i64>, lm: Val, p: i64, n: i64, cur: i64, lc: i64, acc: i64, thr: i64) -> Vec<i64> {
    if (p >= n) {
        dv
    } else {
        let c = al_wrap((cur + al_vec_ref(dv, p)));
        let l = al_wrap((lc + al_vec_ref(lm, p)));
        let a = (if ((c >= thr) && (l > 0)) { al_wrap((acc + 1)) } else { acc });
        xa_air_ra_rp_prefix(i64_vec_set(dv, p, a), lm, al_wrap((p + 1)), n, c, l, a, thr)
    }
}

/// Largest interval end of `ivs` (at least `m`).
pub fn xa_air_ra_rp_max_end(ivs: Val, m: Val) -> Val {
    if ivs.is_none() {
        m
    } else {
        xa_air_ra_rp_max_end(tail(ivs), xa_air_ra_max2(m, head(ivs)[3]))
    }
}

/// Scratch-pressure prefix counts of the intervals `ivs` (`pre[p]`: the positions up to p, inside a loop of the blocks
/// `ord` with depths `dv` and spans `spans`, where the competing intervals fill the `thr` registers raws may use), or nil
/// when no position does, `thr` is not positive or the function is empty.
pub fn xa_air_ra_raw_pressure(ivs: Val, thr: Val, ord: Val, dv: Val, spans: Val) -> Val {
    let maxp = xa_air_ra_rp_max_end(ivs, -1);
    if ((thr <= 0) || (maxp < 0)) {
        None
    } else {
        let n = al_wrap((maxp + 1));
        let lm = xa_air_ra_rp_loop_marks(ord, dv, spans, vec![0; (n) as usize]);
        let pre = xa_air_ra_rp_prefix(xa_air_ra_rp_diff(ivs, vec![0; (n) as usize]), lm, 0, n, 0, 0, 0, thr);
        if (al_vec_ref(pre, maxp) == 0) {
            None
        } else {
            pre
        }
    }
}

/// True when one of the ascending ranges `rs` holds a scratch-pressure position of the prefix counts `pre`.
pub fn xa_air_ra_raw_hot_p(pre: Val, rs: Val) -> Val {
    if rs.is_none() {
        None
    } else if al_truthy(&({
        let n = pre.len();
        let lo = head(head(rs));
        let hi = xa_air_ra_min2(tail(head(rs)), al_wrap((n - 1)));
        (
            (lo >= 0) &&
            (
                (lo <= hi) &&
                (al_wrap((al_vec_ref(pre, hi) - (if (lo > 0) { al_vec_ref(pre, al_wrap((lo - 1))) } else { 0 }))) > 0)
            )
        )
    })) {
        true
    } else {
        xa_air_ra_raw_hot_p(pre, tail(rs))
    }
}

/// Scratch-pressure prefix counts for the linear scan of `ivs` on `target` (blocks `blks` laid out in `order` with spans
/// `spans`): only where raws may not use the root registers (`allow-raw-root-p` nil), with the threshold the size of the
/// raw candidate pool (scratch and rawsave), and only inside loops: outside one, a root register's save and restore
/// cost more than the spill it avoids, and occupant relocation still finds a root register where one pays off.
pub fn xa_air_ra_lx_raw_pressure(ivs: Val, target: Val, allow_raw_root_p: Val, order: Val, blks: Val, spans: Val) -> Val {
    if (al_truthy(&(allow_raw_root_p)) || spans.is_none()) {
        None
    } else {
        let dv = xa_air_ra_loop_depths(order, blks);
        if dv.is_none() {
            None
        } else {
            xa_air_ra_raw_pressure(ivs, xa_list_len(xa_air_ra_tgt_idx_pools_vec(target)[4]), order, dv, spans)
        }
    }
}

/// Binds `iv` to register index `i` (name `nm`) in `loc-map` and updates `active` and `pm`, then resumes `ls-loop-u`.
// local
fn xa_air_ra_lx_assign_u(iv: Val, rs: Val, i: i64, nm: Val, rest_ivs: Val, cx: Val, loc_map: Val, active: Val, spills: Val, wst: Val, used: i64, pm: Val) -> Val {
    let s = iv[2];
    let occ = al_vec_ref(active, i);
    let dm = (if (s < 0) { -1 } else { xa_air_ra_occ_dropped_max(occ, s, -1) });
    xa_air_ra_ls_loop_u(rest_ivs, cx, map_put(loc_map, iv[0], nm), if (s < 0) {
        active
    } else {
        vec_set(active, i, cons(cons(iv[3], cons(rs, iv)), xa_air_ra_occ_live(occ, s, None)))
    }, spills, wst, (used | al_wrap((1 << (i & 63)))), (if (dm > al_vec_ref(pm, i)) { i64_vec_set(pm, i, dm) } else { pm }))
}

/// Relocates occupant `ent` from `q` to `r`, then assigns `iv` to `q` and resumes `ls-loop-u`.
// local
fn xa_air_ra_lx_move_u(iv: Val, rs: Val, q: i64, ent: Val, r: i64, rest_ivs: Val, cx: Val, loc_map: Val, active: Val, spills: Val, wst: Val, used: i64, pm: Val) -> Val {
    let v = tail(tail(ent));
    let names = cx[4];
    let a1 = vec_set(active, q, xa_air_ra_occ_drop(al_vec_ref(active, q), ent, None));
    let a2 = vec_set(a1, r, cons(ent, al_vec_ref(a1, r)));
    xa_air_ra_lx_assign_u(iv, rs, q, al_vec_ref(names, q), rest_ivs, cx, map_put(loc_map, v[0], al_vec_ref(names, r)), a2, spills, wst, (used | al_wrap((1 << (r & 63)))), pm)
}

/// Evicts all conflicting occupants of `ev` (or spills `iv`), then resumes `ls-loop-u`.
// local
fn xa_air_ra_lx_evict_u(iv: Val, rs: Val, ev: i64, rest_ivs: Val, cx: Val, loc_map: Val, active: Val, spills: Val, wst: Val, used: i64, pm: Val) -> Val {
    if (ev < 0) {
        xa_air_ra_ls_loop_u(rest_ivs, cx, loc_map, active, cons(iv, spills), wst, used, pm)
    } else {
        let s = iv[2];
        let occ = al_vec_ref(active, ev);
        let confs = xa_air_ra_lx_conflicts(occ, rs, s, None);
        let nm = al_vec_ref(cx[4], ev);
        if confs.is_none() {
            xa_air_ra_lx_assign_u(iv, rs, ev, nm, rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        } else {
            let dr = xa_air_ra_lx_evict_drop(confs, loc_map, occ, spills);
            xa_air_ra_lx_assign_u(iv, rs, ev, nm, rest_ivs, cx, dr[0], vec_set(active, ev, dr[1]), dr[2], wst, used, pm)
        }
    }
}

/// Unboxed linear-scan step: honors fixed hints (with zero-save relocation), ties, edge-copy partners, free regs, relocation, and eviction.
// local
fn xa_air_ra_lx_step_live_u(iv: Val, s: i64, cands: Val, cmask: Val, rest_ivs: Val, cx: Val, loc_map: Val, active: Val, spills: Val, wst: Val, used: i64, pm: Val) -> Val {
    let rs = xa_air_ra_iv_ranges(iv);
    let cm = xa_air_ra_lx_clob_mask(iv, cx);
    let names = cx[4];
    let fi = xa_air_ra_lx_cand_idx(iv[6], cx[5], cmask);
    if (!((fi >= 0) && ((cm & al_wrap((1 << (fi & 63)))) == 0))) {
        xa_air_ra_lx_step_hints_u(iv, s, rs, cm, cands, cmask, rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    } else if al_truthy(&(xa_air_ra_lx_fits_p(al_vec_ref(active, fi), rs, s))) {
        xa_air_ra_lx_assign_u(iv, rs, fi, al_vec_ref(names, fi), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    } else {
        let frl = xa_air_ra_lx_reloc_fixed(fi, rs, s, cx, active, pm, used);
        if (!frl.is_none()) {
            xa_air_ra_lx_move_u(iv, rs, nth(0, frl), nth(1, frl), nth(2, frl), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        } else {
            let alt = xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, used, iv[0]);
            let rl = if (alt >= 0) {
                None
            } else {
                xa_air_ra_lx_reloc_find(iv, rs, s, cm, cands, cx, active, pm, used)
            };
            if (alt >= 0) {
                xa_air_ra_lx_assign_u(iv, rs, alt, al_vec_ref(names, alt), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            } else if (!rl.is_none()) {
                xa_air_ra_lx_move_u(iv, rs, nth(0, rl), nth(1, rl), nth(2, rl), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            } else {
                let wm = if vecp(wst) {
                    xa_air_ra_compute_weights_tgt(wst[1], wst[2], (if (wst.len() > 3) { wst[3] } else { None }), cx[0])
                } else {
                    wst
                };
                let iv_w = xa_air_ra_iv_weight(iv[0], wm);
                let he = (if (cx.len() > 18) { cx[18] } else { -1 });
                let iv_len = xa_air_ra_ranges_len_hot(rs, s, he);
                let iv_d = xa_air_ra_density_len(iv_w, iv_len);
                let fconf = xa_air_ra_lx_conflict(al_vec_ref(active, fi), rs, s, None);
                let fok = (if pairp(fconf) { (xa_air_ra_evict_one_w(fconf, s, he, iv_len, iv_d, iv_w, wm) >= 0) } else { (if al_eq(fconf, sym("many")) { (!((xa_air_ra_evict_many(al_vec_ref(active, fi), rs, s, he, iv_d, iv_w, wm)).is_none())) } else { None }) });
                let ev = if al_truthy(&(fok)) {
                    fi
                } else {
                    xa_air_ra_lx_find_evict(cands, active, rs, s, cm, he, iv_len, iv_d, iv_w, wm, -1, 0, -1)
                };
                xa_air_ra_lx_evict_u(iv, rs, ev, rest_ivs, cx, loc_map, active, spills, wm, used, pm)
            }
        }
    }
}

/// Unboxed hint tiers: priority partner, primary vs commutative tie (preferring a matching partner), then fallback.
// local
fn xa_air_ra_lx_step_hints_u(iv: Val, s: i64, rs: Val, cm: Val, cands: Val, cmask: Val, rest_ivs: Val, cx: Val, loc_map: Val, active: Val, spills: Val, wst: Val, used: i64, pm: Val) -> Val {
    let names = cx[4];
    let idx_m = cx[5];
    let pf = xa_air_ra_lx_partner_pre(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
    if (pf >= 0) {
        xa_air_ra_lx_assign_u(iv, rs, pf, al_vec_ref(names, pf), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    } else {
        let tied = iv[7];
        let tloc = (if tied.is_none() { None } else { loc_map.get(tied) });
        let ti = (if stringp(tloc) { xa_air_ra_lx_cand_idx(tloc, idx_m, cmask) } else { -1 });
        let ti_ok = if (ti >= 0) {
            if ((cm & al_wrap((1 << (ti & 63)))) == 0) {
                {
                    let tocc = al_vec_ref(active, ti);
                    al_or(xa_air_ra_lx_fits_p(tocc, rs, s), || xa_air_ra_lx_copy_fits_p(tocc, iv, rs, s))
                }
            } else {
                None
            }
        } else {
            None
        };
        let t2 = xa_air_ra_iv_tied2(iv);
        let t2loc = (if t2.is_none() { None } else { loc_map.get(t2) });
        let t2i = (if stringp(t2loc) { xa_air_ra_lx_cand_idx(t2loc, idx_m, cmask) } else { -1 });
        let t2_ok = if (t2i >= 0) {
            if (!(t2i == ti)) {
                if ((cm & al_wrap((1 << (t2i & 63)))) == 0) {
                    {
                        let t2occ = al_vec_ref(active, t2i);
                        al_or(xa_air_ra_lx_fits_p(t2occ, rs, s), || xa_air_ra_lx_copy_fits_p(t2occ, iv, rs, s))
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
        if (al_truthy(&(ti_ok)) && al_truthy(&(t2_ok))) {
            let has_link = (
                (!xa_air_ra_iv_ein(iv).is_none()) ||
                ((!xa_air_ra_iv_eout(iv).is_none()) || ((cx.len() > 16) && (!cx[16].get(iv[0]).is_none())))
            );
            let pp0 = if al_truthy(&(has_link)) {
                xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
            } else {
                -1
            };
            let pp = if ((!al_truthy(&(has_link))) || (pp0 >= 0)) {
                pp0
            } else {
                xa_air_ra_lx_chain_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
            };
            let pick = (if (pp == t2i) { t2i } else { ti });
            xa_air_ra_lx_assign_u(iv, rs, pick, al_vec_ref(names, pick), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        } else if al_truthy(&(ti_ok)) {
            xa_air_ra_lx_assign_u(iv, rs, ti, al_vec_ref(names, ti), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        } else if al_truthy(&(t2_ok)) {
            xa_air_ra_lx_assign_u(iv, rs, t2i, al_vec_ref(names, t2i), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        } else {
            xa_air_ra_lx_step_rest_u(iv, s, rs, cm, cands, cmask, rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        }
    }
}

/// Unboxed fallback tiers: edge-copy partner, chain partner, entry preference, free reg, relocation, eviction.
// local
fn xa_air_ra_lx_step_rest_u(iv: Val, s: i64, rs: Val, cm: Val, cands: Val, cmask: Val, rest_ivs: Val, cx: Val, loc_map: Val, active: Val, spills: Val, wst: Val, used: i64, pm: Val) -> Val {
    let names = cx[4];
    let idx_m = cx[5];
    let pp = xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
    if (pp >= 0) {
        xa_air_ra_lx_assign_u(iv, rs, pp, al_vec_ref(names, pp), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    } else {
        let cp = xa_air_ra_lx_chain_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
        let pf = (if (cp >= 0) { cp } else { xa_air_ra_lx_cand_idx(iv[10], idx_m, cmask) });
        if ((pf >= 0) &&
            ((cm & al_wrap((1 << (pf & 63)))) == 0) &&
            al_truthy(&(xa_air_ra_lx_fits_p(al_vec_ref(active, pf), rs, s)))) {
            xa_air_ra_lx_assign_u(iv, rs, pf, al_vec_ref(names, pf), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        } else {
            let r = xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, used, iv[0]);
            let rl = if (r >= 0) {
                None
            } else {
                xa_air_ra_lx_reloc_find(iv, rs, s, cm, cands, cx, active, pm, used)
            };
            if (r >= 0) {
                xa_air_ra_lx_assign_u(iv, rs, r, al_vec_ref(names, r), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            } else if (!rl.is_none()) {
                xa_air_ra_lx_move_u(iv, rs, nth(0, rl), nth(1, rl), nth(2, rl), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            } else {
                let wm = if vecp(wst) {
                    xa_air_ra_compute_weights_tgt(wst[1], wst[2], (if (wst.len() > 3) { wst[3] } else { None }), cx[0])
                } else {
                    wst
                };
                let iv_w = xa_air_ra_iv_weight(iv[0], wm);
                let he = (if (cx.len() > 18) { cx[18] } else { -1 });
                let iv_len = xa_air_ra_ranges_len_hot(rs, s, he);
                let ev = xa_air_ra_lx_find_evict(cands, active, rs, s, cm, he, iv_len, xa_air_ra_density_len(iv_w, iv_len), iv_w, wm, -1, 0, -1);
                xa_air_ra_lx_evict_u(iv, rs, ev, rest_ivs, cx, loc_map, active, spills, wm, used, pm)
            }
        }
    }
}

/// Unboxed linear-scan driver across `sorted-ivs` (zero per-vreg `st` boxing allocations).
// local
fn xa_air_ra_ls_loop_u(sorted_ivs: Val, cx: Val, loc_map: Val, active: Val, spills: Val, wst: Val, used: i64, pm: Val) -> Val {
    if sorted_ivs.is_none() {
        vec![loc_map, active, spills, wst, used, pm]
    } else {
        let iv = head(sorted_ivs);
        let rest = tail(sorted_ivs);
        let s = iv[2];
        let code0 = xa_air_ra_lx_cand_code(iv, cx[3]);
        let rp = cx[12];
        let val_p = (numberp(code0) && ((code0 == 1) && (s >= 0)));
        let hot = if al_truthy(&(val_p)) {
            (if (!rp.is_none()) { xa_air_ra_raw_hot_p(rp, xa_air_ra_iv_ranges(iv)) } else { None })
        } else {
            None
        };
        let code = (if al_truthy(&(hot)) { 9 } else { code0 });
        let cands = (if code.is_none() { None } else { al_vec_ref(cx[6], code) });
        let pmask = cx[7];
        if cands.is_none() {
            xa_air_ra_ls_loop_u(rest, cx, loc_map, active, cons(iv, spills), wst, used, pm)
        } else if (s < 0) {
            xa_air_ra_lx_assign_u(iv, None, head(cands), al_vec_ref(cx[4], head(cands)), rest, cx, loc_map, active, spills, wst, used, pm)
        } else if al_truthy(&(hot)) {
            let rfree = xa_air_ra_lx_free_pass(cx[6][0], active, xa_air_ra_iv_ranges(iv), s, xa_air_ra_lx_clob_mask(iv, cx), None, -1);
            let hmask = (if (rfree >= 0) { pmask[0] } else { pmask[1] });
            xa_air_ra_lx_step_live_u(iv, s, cands, hmask, rest, cx, loc_map, active, spills, wst, used, pm)
        } else if (al_truthy(&(val_p)) && cx[13].contains_key(xa_air_ra_iv_class(iv))) {
            xa_air_ra_lx_step_live_u(iv, s, cands, xa_air_ra_bm_andnot(pmask[1], pmask[0]), rest, cx, loc_map, active, spills, wst, used, pm)
        } else {
            xa_air_ra_lx_step_live_u(iv, s, cands, al_vec_ref(pmask, code), rest, cx, loc_map, active, spills, wst, used, pm)
        }
    }
}

/// Runs the unboxed linear-scan allocator from fresh containers for `target` and weight slot `wst`, ordering equal-start
/// partnered block params first and refilling any earlier-spilled intervals whose blocking occupant was later evicted.
// local
fn xa_air_ra_ls_run(sorted_ivs: Val, cx: Val, target: Val, wst: Val) -> Val {
    let n = xa_air_ra_tgt_reg_names(target).len();
    let ord_ivs = xa_air_ra_prio_same_start(sorted_ivs, None);
    let st = xa_air_ra_ls_loop_u(ord_ivs, cx, HashMap::new(), xa_air_list_to_vec(xa_air_ra_lx_nils(n, None)), None, wst, 0, vec![-1; (n) as usize]);
    xa_air_ra_lx_refill_spills(ord_ivs, cx, st)
}

/// Drives the linear-scan allocator across all intervals sorted by start position.
pub fn xa_air_ra_ls_loop(sorted_ivs: Val, cx: Val, st: Val) -> Val {
    if sorted_ivs.is_none() {
        st
    } else {
        xa_air_ra_ls_loop(tail(sorted_ivs), cx, xa_air_ra_ls_step(head(sorted_ivs), cx, st))
    }
}

/// Initial linear-scan state for `target` (one empty occupancy list per numbered register) with weight slot `wst`.
pub fn xa_air_ra_lx_init_st(target: Val, wst: Val) -> Val {
    let n = xa_air_ra_tgt_reg_names(target).len();
    vec![
        HashMap::new(),
        xa_air_list_to_vec(xa_air_ra_lx_nils(n, None)),
        None,
        wst,
        0,
        vec![-1; (n) as usize]
    ]
}

/// A list of `n` nils.
pub fn xa_air_ra_lx_nils(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_air_ra_lx_nils(al_wrap((n - 1)), cons(None, acc))
    }
}

/// Collects the set of all physical registers actually assigned to at least one vreg.
pub fn xa_air_ra_collect_used_regs_map(vregs: Vec<Val>, i: i64, n: i64, loc_map: HashMap<Val, Val>, used_m: XaAirRaStrSet) -> XaAirRaStrSet {
    if (i >= n) {
        used_m
    } else {
        let vid = (al_vec_ref(vregs, i))[0];
        let loc = loc_map.get(vid);
        if stringp(loc) {
            xa_air_ra_collect_used_regs_map(vregs, al_wrap((i + 1)), n, loc_map, map_put(used_m, loc, true))
        } else {
            xa_air_ra_collect_used_regs_map(vregs, al_wrap((i + 1)), n, loc_map, used_m)
        }
    }
}

/// Filters a target callee-saved register list down to registers used by the allocation, preserving canonical ABI order.
pub fn xa_air_ra_filter_ordered_used(regs: XaAirRaRegList, used_m: XaAirRaStrSet, acc: XaAirRaRegList) -> XaAirRaRegList {
    if regs.is_none() {
        reverse(acc)
    } else {
        let r = head(regs);
        if used_m.contains_key(r) {
            xa_air_ra_filter_ordered_used(tail(regs), used_m, cons(r, acc))
        } else {
            xa_air_ra_filter_ordered_used(tail(regs), used_m, acc)
        }
    }
}

/// Shifts spilled `(gc-slot i)` indices up by `k` to reserve low GC slots `0..k-1` for callee-saved root registers.
// !unique: acc_m: !map
pub fn xa_air_ra_offset_gc_loc_map(vregs: Val, i: Val, n: Val, k: Val, loc_map: Val, acc_m: HashMap<Val, Val>, acc_list: Val) -> Val {
    if (i >= n) {
        cons(acc_m, xa_air_list_to_vec(reverse(acc_list)))
    } else {
        let vid = (al_vec_ref(vregs, i))[0];
        let loc = loc_map.get(vid);
        let nloc = if ((k > 0) && al_truthy(&(xa_air_ra_gc_slot_p(loc)))) {
            vec![sym("gc-slot"), al_wrap((k + nth(1, loc)))]
        } else {
            loc
        };
        xa_air_ra_offset_gc_loc_map(vregs, al_wrap((i + 1)), n, k, loc_map, map_put(acc_m, vid, nloc), cons(nloc, acc_list))
    }
}

/// Post-allocation constraint-lowering pass over every minst (shared by BOTH allocate and allocate-fast!):
/// - Pre-inst: (use vid (fixed preg)) where loc != preg -> (ipos, vid, 'fixup-in, preg, loc, in-fl-pre, 'mov-noflags)
/// - Pre-inst: (use vid any/...) where loc is a slot -> (ipos, vid, 'reload, 'scratch-tmp, loc, in-fl-pre, 'mov-noflags)
/// - Pre-inst: (def dvid (tied use-idx)) where loc(dvid) != loc(uvid) -> (ipos, dvid, 'tied-copy, loc(dvid), loc(uvid), in-fl-pre, 'mov-noflags)
/// - Post-inst: (def dvid (fixed preg)) where loc != preg -> (dpos, dvid, 'fixup-out, loc, preg, in-fl-post, 'mov-noflags)
/// - Post-inst: (def dvid non-fixed) where loc is a slot -> (dpos, dvid, 'spill, loc, 'scratch-tmp, in-fl-post, 'mov-noflags)
pub fn xa_air_ra_lower_uses(uses: Val, ipos: Val, loc_map: Val, in_fl_pre: Val, acc: Val) -> Val {
    if uses.is_none() {
        acc
    } else {
        let u = head(uses);
        let vid = u[1];
        let con = u[2];
        let loc = loc_map.get(vid);
        if (pairp(con) && al_eq(head(con), sym("fixed"))) {
            let preg = nth(1, con);
            if (loc == preg) {
                xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, acc)
            } else {
                xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, cons(vec![ipos, vid, sym("fixup-in"), preg, loc, in_fl_pre, sym("mov-noflags")], acc))
            }
        } else if al_truthy(&(xa_air_ra_any_slot_p(loc))) {
            xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, cons(vec![ipos, vid, sym("reload"), sym("scratch-tmp"), loc, in_fl_pre, sym("mov-noflags")], acc))
        } else {
            xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, acc)
        }
    }
}

/// Emits pre-inst `tied-copy` moves and post-inst `fixup-out`/`spill` moves for each instruction's def operands.
pub fn xa_air_ra_lower_defs(defs: Val, uses: Val, ipos: Val, loc_map: Val, fr_cur: Val, in_fl_pre: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let dvid = d[1];
        let con = d[2];
        let dpos = (if al_eq(con, sym("early")) { ipos } else { al_wrap((ipos + 1)) });
        let dloc = loc_map.get(dvid);
        let in_fl_post = xa_air_ra_in_flag_post_sorted_p(dpos, fr_cur);
        let acc1 = if (pairp(con) && al_eq(head(con), sym("tied")) && pairp(tail(con))) {
            {
                let uidx = nth(1, con);
                if (numberp(uidx) && (uidx >= 0) && (uidx < xa_list_len(uses))) {
                    let uvid = (nth(uidx, uses))[1];
                    let uloc = loc_map.get(uvid);
                    if (dloc == uloc) {
                        acc
                    } else {
                        cons(vec![ipos, dvid, sym("tied-copy"), dloc, uloc, in_fl_pre, sym("mov-noflags")], acc)
                    }
                } else {
                    acc
                }
            }
        } else {
            acc
        };
        let acc2 = (if (pairp(con) && al_eq(head(con), sym("fixed"))) { {
            let preg = nth(1, con);
            if (dloc == preg) {
                acc1
            } else {
                cons(vec![dpos, dvid, sym("fixup-out"), dloc, preg, in_fl_post, sym("mov-noflags")], acc1)
            }
        } } else { (if al_truthy(&(xa_air_ra_any_slot_p(dloc))) { cons(vec![dpos, dvid, sym("spill"), dloc, sym("scratch-tmp"), in_fl_post, sym("mov-noflags")], acc1) } else { acc1 }) });
        xa_air_ra_lower_defs(tail(defs), uses, ipos, loc_map, fr_cur, in_fl_pre, acc2)
    }
}

/// Walks one block's instructions in order to lower use and def operand constraints while tracking flag liveness.
pub fn xa_air_ra_lower_insts(minsts: Val, i: Val, n: Val, bstart: Val, loc_map: Val, fr_cur: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, fr_cur)
    } else {
        let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
        let fr_cur1 = xa_air_ra_advance_fr(ipos, fr_cur);
        let mi = al_vec_ref(minsts, i);
        let uses = mi[1];
        let defs = mi[2];
        let in_fl_pre = xa_air_ra_in_flag_pre_sorted_p(ipos, fr_cur1);
        let __th_1 = acc;
        let __th_2 = xa_air_ra_lower_uses(uses, ipos, loc_map, in_fl_pre, __th_1);
        let __th_3 = xa_air_ra_lower_defs(defs, uses, ipos, loc_map, fr_cur1, in_fl_pre, __th_2);
        xa_air_ra_lower_insts(minsts, al_wrap((i + 1)), n, bstart, loc_map, fr_cur1, __th_3)
    }
}

/// Runs the post-allocation constraint-lowering pass across all blocks in RPO order.
pub fn xa_air_ra_lower_constraints_blks(blks: Val, ord: Val, blk_spans: Val, loc_map: Val, fr_cur: Val, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else {
        let bid = head(ord);
        let blk = al_vec_ref(blks, bid);
        let bstart = head(blk_spans.get(bid));
        let minsts = blk[4];
        let ir = xa_air_ra_lower_insts(minsts, 0, minsts.len(), bstart, loc_map, fr_cur, acc);
        xa_air_ra_lower_constraints_blks(blks, tail(ord), blk_spans, loc_map, tail(ir), head(ir))
    }
}

/// Segregate 16-byte SIMD slots on 16-byte boundaries before 8-byte scalar slots
pub fn xa_air_ra_raw_layout_stats(i: Val, raw_next: Val, raw_sizes: Val, n16: Val, n8: Val) -> Val {
    if (i >= raw_next) {
        cons(n16, n8)
    } else {
        let sz0 = raw_sizes.get(i);
        let sz = (if sz0.is_none() { 8 } else { sz0 });
        if (sz > 8) {
            xa_air_ra_raw_layout_stats(al_wrap((i + 1)), raw_next, raw_sizes, al_wrap((n16 + 1)), n8)
        } else {
            xa_air_ra_raw_layout_stats(al_wrap((i + 1)), raw_next, raw_sizes, n16, al_wrap((n8 + 1)))
        }
    }
}

/// Pairs each saved GC root register with its dedicated low GC slot index `0..k-1`.
pub fn xa_air_ra_mk_saved_root_slots(roots: Val, idx: Val, acc: Val) -> Val {
    if roots.is_none() {
        reverse(acc)
    } else {
        xa_air_ra_mk_saved_root_slots(tail(roots), al_wrap((idx + 1)), cons(cons(idx, head(roots)), acc))
    }
}

/// Region-based arena-exit scrub plan:
/// - live-locs: ONLY locations of vregs truly live ACROSS ae-pos (inside one of their live ranges) (NEVER res-vids!)
/// - scrub-locs: locations of ALL val vregs born in closing-rid (regardless of linear position!)
///               not live across ae-pos.
pub fn xa_air_ra_live_across_ae_locs(ivs: Val, ae_pos: Val, loc_map: Val, acc_m: Val) -> Val {
    if ivs.is_none() {
        acc_m
    } else {
        let iv = head(ivs);
        let vid = iv[0];
        let rk = xa_air_ra_rep_kind(iv[1]);
        let s = iv[2];
        let live_p = if (s >= 0) {
            (if (s < ae_pos) { xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(iv), ae_pos) } else { None })
        } else {
            None
        };
        if (al_truthy(&(live_p)) && al_eq(rk, sym("val"))) {
            let loc = loc_map.get(vid);
            if (!loc.is_none()) {
                xa_air_ra_live_across_ae_locs(tail(ivs), ae_pos, loc_map, map_put(acc_m, loc, true))
            } else {
                xa_air_ra_live_across_ae_locs(tail(ivs), ae_pos, loc_map, acc_m)
            }
        } else {
            xa_air_ra_live_across_ae_locs(tail(ivs), ae_pos, loc_map, acc_m)
        }
    }
}

/// Collects GC slots and root registers holding dead `val` vregs born in `closing-rid` that must be zeroed at arena exit.
pub fn xa_air_ra_scrub_locs_for_ae(ivs: Val, closing_rid: Val, res_vids: Val, live_locs: Val, loc_map: Val, target: Val, seen: Val, acc: Val) -> Val {
    if ivs.is_none() {
        reverse(acc)
    } else {
        let iv = head(ivs);
        let vid = iv[0];
        let rk = xa_air_ra_rep_kind(iv[1]);
        let ab_rid = iv[8];
        let matches_region = ((!ab_rid.is_none()) && (closing_rid.is_none() || (ab_rid == closing_rid)));
        if (al_truthy(&(matches_region)) &&
            al_eq(rk, sym("val")) &&
            (!(al_truthy(&(xa_air_ra_in_list_p(vid, res_vids)))))) {
            let loc = loc_map.get(vid);
            if loc.is_none() {
                xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, seen, acc)
            } else {
                let scrubbable = al_or(
                    xa_air_ra_gc_slot_p(loc),
                    || (if stringp(loc) { xa_air_ra_tgt_is_root_p(target, loc) } else { None })
                );
                if (al_truthy(&(scrubbable)) && (!live_locs.contains_key(loc)) && (!seen.contains_key(loc))) {
                    xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, map_put(seen, loc, true), cons(loc, acc))
                } else {
                    xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, seen, acc)
                }
            }
        } else {
            xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, seen, acc)
        }
    }
}

/// Builds the `(ae-pos scrub-locs)` scrub plan for every `h.arena.exit` instruction in the function.
pub fn xa_air_ra_build_scrub_plan(ae_list: Val, ivs: Val, loc_map: Val, target: Val, acc: Val) -> Val {
    if ae_list.is_none() {
        reverse(acc)
    } else {
        let ae = head(ae_list);
        let ae_pos = nth(0, ae);
        let res_vids = nth(1, ae);
        let closing_rid = nth(2, ae);
        let live_locs = xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, HashMap::new());
        let scrub_locs = xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, HashMap::new(), None);
        xa_air_ra_build_scrub_plan(tail(ae_list), ivs, loc_map, target, cons(vec![ae_pos, scrub_locs], acc))
    }
}

/// Returns the suffix of `ord` whose first block's linear span `[lo, hi)` contains `pos` (nil when none does).
/// Arena exits are visited in ascending position order, so each lookup resumes from the previous suffix (O(B + E)).
pub fn xa_air_ra_find_pos_blk_rest(ord: Val, blk_spans: Val, pos: Val) -> Val {
    if ord.is_none() {
        None
    } else {
        let sp = blk_spans.get(head(ord));
        if ((!sp.is_none()) && (pos >= head(sp)) && (pos < tail(sp))) {
            ord
        } else {
            xa_air_ra_find_pos_blk_rest(tail(ord), blk_spans, pos)
        }
    }
}

/// Moves the pending arena-exit candidates read by `opnds` from `pend` into `live`; returns `(vec pend live)`.
pub fn xa_air_ra_ae_mark_uses(opnds: Val, pend: Val, live: Val) -> Val {
    if opnds.is_none() {
        vec![pend, live]
    } else {
        let v = head(opnds)[1];
        if pend.contains_key(v) {
            xa_air_ra_ae_mark_uses(tail(opnds), map_del(pend, v), map_put(live, v, true))
        } else {
            xa_air_ra_ae_mark_uses(tail(opnds), pend, live)
        }
    }
}

/// Drops the pending candidates redefined by `opnds` (block params or defs): they are dead on this path.
pub fn xa_air_ra_ae_kill_vids(vids: Val, pend: Val) -> Val {
    if vids.is_none() {
        pend
    } else if pend.contains_key(head(vids)) {
        xa_air_ra_ae_kill_vids(tail(vids), map_del(pend, head(vids)))
    } else {
        xa_air_ra_ae_kill_vids(tail(vids), pend)
    }
}

/// Scans `minsts[i..n-1]` once for every pending candidate (uses before defs, like the exact checker), stopping early
/// when nothing is pending; returns `(vec pend live steps)`.
pub fn xa_air_ra_ae_mscan(minsts: Val, i: Val, n: Val, pend: Val, live: Val, steps: Val) -> Val {
    if ((i >= n) || (pend.len() == 0)) {
        vec![pend, live, steps]
    } else {
        let mi = al_vec_ref(minsts, i);
        let ul = xa_air_ra_ae_mark_uses(mi[1], pend, live);
        let p1 = xa_air_ra_ae_kill_vids(xa_air_ra_liv_opnds_vids(mi[2], None), ul[0]);
        xa_air_ra_ae_mscan(minsts, al_wrap((i + 1)), n, p1, ul[1], al_wrap((steps + 1)))
    }
}

/// Moves pending candidates read as sources by the outgoing edge-copy pairs `pairs` into `live`; returns `(vec pend live)`.
pub fn xa_air_ra_ae_mark_ec_pairs(pairs: Val, pend: Val, live: Val) -> Val {
    if pairs.is_none() {
        vec![pend, live]
    } else {
        let v = tail(head(pairs));
        if pend.contains_key(v) {
            xa_air_ra_ae_mark_ec_pairs(tail(pairs), map_del(pend, v), map_put(live, v, true))
        } else {
            xa_air_ra_ae_mark_ec_pairs(tail(pairs), pend, live)
        }
    }
}

/// Applies every outgoing edge-copy list of a block (they read at block end) to the pending set; returns `(vec pend live)`.
pub fn xa_air_ra_ae_mark_ecs(ecs: Val, pend: Val, live: Val) -> Val {
    if ecs.is_none() {
        vec![pend, live]
    } else {
        let r = xa_air_ra_ae_mark_ec_pairs(nth(1, head(ecs)), pend, live);
        xa_air_ra_ae_mark_ecs(tail(ecs), r[0], r[1])
    }
}

/// Pushes `(succ . pend)` worklist entries for every successor of a block that still has pending candidates.
pub fn xa_air_ra_ae_push_succs(succs: Val, pend: Val, wl: Val) -> Val {
    if succs.is_none() {
        wl
    } else {
        xa_air_ra_ae_push_succs(tail(succs), pend, cons(cons(head(succs), pend), wl))
    }
}

/// Returns the keys `ks` of a pending set that were not yet propagated through a block entry (`seen-b` may be nil).
pub fn xa_air_ra_ae_unseen(ks: Val, seen_b: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if ((!seen_b.is_none()) && seen_b.contains_key(head(ks))) {
        xa_air_ra_ae_unseen(tail(ks), seen_b, acc)
    } else {
        xa_air_ra_ae_unseen(tail(ks), seen_b, map_put(acc, head(ks), true))
    }
}

/// Adds the keys `ks` to the per-block seen set `seen-b` (nil when empty).
pub fn xa_air_ra_ae_seen_add(ks: Val, seen_b: Val) -> Val {
    if ks.is_none() {
        seen_b
    } else {
        xa_air_ra_ae_seen_add(tail(ks), map_put((if seen_b.is_none() { HashMap::new() } else { seen_b }), head(ks), true))
    }
}

/// Forward worklist of one arena exit's liveness pass: each `(bid . pend)` entry only propagates candidates not yet seen
/// at that block entry, so every (block, candidate) pair is scanned at most once. Returns `(vec live steps)`, or nil once
/// `steps` exceeds `budget` (the caller then falls back to the linear-span check).
pub fn xa_air_ra_ae_pass_loop(blks: Val, wl: Val, seen: Val, live: Val, ncand: Val, steps: Val, budget: Val) -> Val {
    if (wl.is_none() || (live.len() >= ncand)) {
        vec![live, steps]
    } else if (steps > budget) {
        None
    } else {
        let ent = head(wl);
        let b = head(ent);
        let seen_b = seen.get(b);
        let new = xa_air_ra_ae_unseen(map_keys(tail(ent)), seen_b, HashMap::new());
        if (new.len() == 0) {
            xa_air_ra_ae_pass_loop(blks, tail(wl), seen, live, ncand, al_wrap((steps + 1)), budget)
        } else {
            let blk = al_vec_ref(blks, b);
            let seen1 = map_put(seen, b, xa_air_ra_ae_seen_add(map_keys(new), seen_b));
            let p0 = xa_air_ra_ae_kill_vids(blk[3], new);
            let minsts = blk[4];
            let sc = xa_air_ra_ae_mscan(minsts, 0, minsts.len(), p0, live, al_wrap((steps + 1)));
            let ec = xa_air_ra_ae_mark_ecs(blk[6], sc[0], sc[1]);
            let pend = ec[0];
            xa_air_ra_ae_pass_loop(blks, (if (pend.len() == 0) { tail(wl) } else { xa_air_ra_ae_push_succs(blk[5], pend, tail(wl)) }), seen1, ec[1], ncand, sc[2], budget)
        }
    }
}

/// Steps the active catch stack through `minsts[i..lim-1]` (before an arena exit) and returns `(cstk . ce-rem)`.
pub fn xa_air_ra_ae_post_cstk_pre(minsts: Val, i: Val, lim: Val, cstk: Val, ce_rem: Val) -> Val {
    if (i >= lim) {
        cons(cstk, ce_rem)
    } else {
        let fl = xa_air_ra_minst_flags(al_vec_ref(minsts, i));
        let ce_hit = (pairp(ce_rem) && (head(head(ce_rem)) == i));
        let ce_next = (if al_truthy(&(ce_hit)) { tail(ce_rem) } else { ce_rem });
        let cstk1 = (if al_truthy(&(ce_hit)) { cons(tail(head(ce_rem)), cstk) } else { (if (!((fl & 128) == 0)) { (if pairp(cstk) { tail(cstk) } else { None }) } else { cstk }) });
        xa_air_ra_ae_post_cstk_pre(minsts, al_wrap((i + 1)), lim, cstk1, ce_next)
    }
}

/// Collects abnormal handler targets reachable from `minsts[i..n-1]` (strictly after an arena exit).
pub fn xa_air_ra_ae_post_abn_suf(minsts: Val, i: Val, n: Val, cstk: Val, ce_rem: Val, abn_acc: Val) -> Val {
    if (i >= n) {
        abn_acc
    } else {
        let mi = al_vec_ref(minsts, i);
        let fl = xa_air_ra_minst_flags(mi);
        let ce_hit = (pairp(ce_rem) && (head(head(ce_rem)) == i));
        let ce_next = (if al_truthy(&(ce_hit)) { tail(ce_rem) } else { ce_rem });
        if al_truthy(&(ce_hit)) {
            let hid = tail(head(ce_rem));
            xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, cons(hid, cstk), ce_next, cons(hid, abn_acc))
        } else if (!((fl & 128) == 0)) {
            xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, (if pairp(cstk) { tail(cstk) } else { None }), ce_next, abn_acc)
        } else if (pairp(cstk) && ((!((fl & 19) == 0)) || (mi[0] == "h.catch-ret") || (mi[0] == "trap"))) {
            xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, cstk, ce_next, xa_append_fast(cstk, abn_acc))
        } else {
            xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, cstk, ce_next, abn_acc)
        }
    }
}

/// Exact successor list reachable strictly after instruction index `i0 - 1` (`h.arena.exit`) in a block carrying
/// abnormal catch edges: all normal successors plus handlers active at calls or catches in `minsts[i0..n-1]`.
pub fn xa_air_ra_ae_post_succs(blk: Val, in_cstk: Val, i0: Val) -> Val {
    let minsts = xa_air_ra_mblk_minsts(blk);
    let n = minsts.len();
    let i_lim = (if (i0 < 0) { 0 } else { (if (i0 > n) { n } else { i0 }) });
    let pre = xa_air_ra_ae_post_cstk_pre(minsts, 0, i_lim, in_cstk, xa_air_ra_mblk_catch_enters(blk));
    let abn = xa_air_ra_ae_post_abn_suf(minsts, i_lim, n, head(pre), tail(pre), None);
    let ns = xa_air_ra_mblk_norm_succs(blk);
    if abn.is_none() {
        ns
    } else {
        xa_air_ra_iset_union(ns, xa_air_ra_iset_from_list(abn))
    }
}

/// Adds every vreg in `vids` not in `excl` to live map `m`.
pub fn xa_air_ra_ae_add_live_vids(vids: Val, excl: Val, m: Val) -> Val {
    if vids.is_none() {
        m
    } else if excl.contains_key(head(vids)) {
        xa_air_ra_ae_add_live_vids(tail(vids), excl, m)
    } else {
        xa_air_ra_ae_add_live_vids(tail(vids), excl, map_put(m, head(vids), true))
    }
}

/// Adds edge-copy source vregs from `pairs` into live map `m`.
pub fn xa_air_ra_ae_add_ec_pairs(pairs: Val, m: Val) -> Val {
    if pairs.is_none() {
        m
    } else {
        xa_air_ra_ae_add_ec_pairs(tail(pairs), map_put(m, tail(head(pairs)), true))
    }
}

/// Adds outgoing edge-copy sources for edges targeting any block in `ps-m` into live map `m`.
pub fn xa_air_ra_ae_add_ecs(ecs: Val, ps_m: Val, m: Val) -> Val {
    if ecs.is_none() {
        m
    } else {
        let e = head(ecs);
        xa_air_ra_ae_add_ecs(tail(ecs), ps_m, (if ps_m.contains_key(nth(0, e)) { xa_air_ra_ae_add_ec_pairs(nth(1, e), m) } else { m }))
    }
}

/// Builds the exact live-out map for successors `succs` (excluding each successor's formal block parameters).
pub fn xa_air_ra_ae_succs_live_out(succs: Val, blks: Val, nblks: Val, live_in: Val, m: Val) -> Val {
    if succs.is_none() {
        m
    } else {
        let s = head(succs);
        if ((s >= 0) && (s < nblks) && (s < live_in.len())) {
            let lin = al_vec_ref(live_in, s);
            let pm = xa_air_ra_wl_set_loop((al_vec_ref(blks, s))[3], HashMap::new());
            xa_air_ra_ae_succs_live_out(tail(succs), blks, nblks, live_in, xa_air_ra_ae_add_live_vids(lin, pm, m))
        } else {
            xa_air_ra_ae_succs_live_out(tail(succs), blks, nblks, live_in, m)
        }
    }
}

/// Backward live-set scan over `minsts[i..stop]` (from block end down to `stop = i_ae + 1`).
pub fn xa_air_ra_ae_bwd_scan(minsts: Val, i: Val, stop: Val, live: Val) -> Val {
    if (i < stop) {
        live
    } else {
        let mi = al_vec_ref(minsts, i);
        let __th_1 = live;
        let __th_2 = xa_air_ra_chk_live_kill(mi[2], __th_1);
        let __th_3 = xa_air_ra_chk_live_gen(mi[1], __th_2);
        xa_air_ra_ae_bwd_scan(minsts, al_wrap((i - 1)), stop, __th_3)
    }
}

/// Exact locations of `val` vregs truly live across `h.arena.exit` at index `i-ae` in a block carrying abnormal catch
/// edges, excluding handlers that are no longer reachable from the block suffix `minsts[i-ae+1..n-1]`.
pub fn xa_air_ra_ae_exact_live_locs(blks: Val, bid: Val, i_ae: Val, live_in: Val, cstk_in: Val, loc_map: Val, vrep_m: Val) -> Val {
    let blk = al_vec_ref(blks, bid);
    let minsts = blk[4];
    let n = minsts.len();
    let i0 = al_wrap((i_ae + 1));
    let ps = xa_air_ra_ae_post_succs(blk, cstk_in.get(bid), i0);
    let ps_m = xa_air_ra_wl_set_loop(ps, HashMap::new());
    let lo0 = xa_air_ra_ae_succs_live_out(ps, blks, blks.len(), live_in, HashMap::new());
    let lo1 = xa_air_ra_ae_add_ecs(blk[6], ps_m, lo0);
    let live_after = xa_air_ra_ae_bwd_scan(minsts, al_wrap((n - 1)), i0, lo1);
    let dset = if ((i_ae >= 0) && (i_ae < n)) {
        xa_air_ra_chk_live_gen((al_vec_ref(minsts, i_ae))[2], HashMap::new())
    } else {
        HashMap::new()
    };
    xa_air_ra_chk_ae_live_locs(map_keys(live_after), dset, loc_map, vrep_m, HashMap::new())
}

/// True when any `h.arena.exit` in `ae-list` resides in a block carrying abnormal catch edges (slot 9 present).
pub fn xa_air_ra_ae_any_abn_p(ae_list: Val, blks: Val, ord_rem: Val, blk_spans: Val) -> Val {
    if ae_list.is_none() {
        None
    } else {
        let ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, nth(0, head(ae_list)));
        if ord1.is_none() {
            xa_air_ra_ae_any_abn_p(tail(ae_list), blks, ord_rem, blk_spans)
        } else if al_truthy(&(xa_air_ra_mblk_has_norm_succs_p(al_vec_ref(blks, head(ord1))))) {
            true
        } else {
            xa_air_ra_ae_any_abn_p(tail(ae_list), blks, ord1, blk_spans)
        }
    }
}

/// Builds the full-allocator scrub plan when at least one `h.arena.exit` shares a block with abnormal catch edges,
/// using exact post-exit suffix liveness there so dead arena-born roots are scrubbed after an earlier `h.catch.exit`.
pub fn xa_air_ra_build_scrub_plan_abn(ae_list: Val, blks: Val, ord_rem: Val, blk_spans: Val, ivs: Val, loc_map: Val, target: Val, live_in: Val, cstk_in: Val, vrep_m: Val, acc: Val) -> Val {
    if ae_list.is_none() {
        reverse(acc)
    } else {
        let ae = head(ae_list);
        let ae_pos = nth(0, ae);
        let res_vids = nth(1, ae);
        let closing_rid = nth(2, ae);
        let ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, ae_pos);
        let ae_bid = (if ord1.is_none() { None } else { head(ord1) });
        let live_locs = if ((!ae_bid.is_none()) && al_truthy(&(xa_air_ra_mblk_has_norm_succs_p(al_vec_ref(blks, ae_bid))))) {
            xa_air_ra_ae_exact_live_locs(blks, ae_bid, al_wrap((al_wrap(al_div(al_wrap((ae_pos - head(blk_spans.get(ae_bid)))), 2)) - 1)), live_in, cstk_in, loc_map, vrep_m)
        } else {
            xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, HashMap::new())
        };
        let scrub_locs = xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, HashMap::new(), None);
        xa_air_ra_build_scrub_plan_abn(tail(ae_list), blks, (if ord1.is_none() { ord_rem } else { ord1 }), blk_spans, ivs, loc_map, target, live_in, cstk_in, vrep_m, cons(vec![ae_pos, scrub_locs], acc))
    }
}

/// One exact forward liveness pass for ALL candidates `cands` (vid -> t) of the arena exit at `ae-pos` in block `ae-bid`:
/// scans the rest of the exit block from the instruction after the exit, then the reachable CFG (filtering abnormal
/// catch edges that are no longer reachable from the block suffix). Returns `(vec live steps)`, or nil on budget exhaust.
pub fn xa_air_ra_ae_live_pass(blks: Val, ae_bid: Val, ae_bs: Val, ae_pos: Val, cands: Val, cstk_in: Val, steps: Val, budget: Val) -> Val {
    let blk = al_vec_ref(blks, ae_bid);
    let minsts = blk[4];
    let n = minsts.len();
    let i0 = al_wrap(al_div(al_wrap((ae_pos - ae_bs)), 2));
    let sc = xa_air_ra_ae_mscan(minsts, (if (i0 < 0) { 0 } else { i0 }), n, cands, HashMap::new(), al_wrap((steps + 1)));
    let ec = xa_air_ra_ae_mark_ecs(blk[6], sc[0], sc[1]);
    let pend = ec[0];
    if (pend.len() == 0) {
        vec![ec[1], sc[2]]
    } else {
        let ps = if al_truthy(&(xa_air_ra_mblk_has_norm_succs_p(blk))) {
            xa_air_ra_ae_post_succs(blk, cstk_in.get(ae_bid), i0)
        } else {
            blk[5]
        };
        if ps.is_none() {
            vec![ec[1], sc[2]]
        } else {
            xa_air_ra_ae_pass_loop(blks, xa_air_ra_ae_push_succs(ps, pend, None), HashMap::new(), ec[1], cands.len(), sc[2], budget)
        }
    }
}

/// Collects the `val` vregs whose linear span crosses `ae-pos` as `(vec cands vid->loc)` liveness candidates.
pub fn xa_air_ra_ae_span_cands(ivs: Val, ae_pos: Val, loc_map: Val, cands: Val, locs: Val) -> Val {
    if ivs.is_none() {
        vec![cands, locs]
    } else {
        let iv = head(ivs);
        let vid = iv[0];
        let s = iv[2];
        let loc = loc_map.get(vid);
        if ((s >= 0) &&
            (s < ae_pos) &&
            al_eq(xa_air_ra_rep_kind(iv[1]), sym("val")) &&
            (!loc.is_none()) &&
            al_truthy(&(xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(iv), ae_pos)))) {
            xa_air_ra_ae_span_cands(tail(ivs), ae_pos, loc_map, map_put(cands, vid, true), map_put(locs, vid, loc))
        } else {
            xa_air_ra_ae_span_cands(tail(ivs), ae_pos, loc_map, cands, locs)
        }
    }
}

/// Maps the live candidate vids `ks` to the set of their locations.
pub fn xa_air_ra_ae_live_locs(ks: Val, locs: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_ra_ae_live_locs(tail(ks), locs, map_put(acc, locs.get(head(ks)), true))
    }
}

/// Total MIR instruction count of `blks[i..n-1]`, sizing the fast scrub-plan step budget.
pub fn xa_air_ra_ae_count_insts(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_ra_ae_count_insts(blks, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((1 + ((al_vec_ref(blks, i))[4]).len())))))
    }
}

/// Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with exact forward liveness and catch-stack-aware
/// abnormal edge filtering (`cstk-in`), sharing one O(N) step budget across all exits.
pub fn xa_air_ra_build_scrub_plan_fast_cs(ae_list: Val, blks: Val, ord_rem: Val, blk_spans: Val, ivs: Val, loc_map: Val, target: Val, cstk_in: Val, steps: Val, budget: Val, acc: Val) -> Val {
    if ae_list.is_none() {
        reverse(acc)
    } else {
        let ae = head(ae_list);
        let ae_pos = nth(0, ae);
        let res_vids = nth(1, ae);
        let closing_rid = nth(2, ae);
        let ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, ae_pos);
        let ae_bid = (if ord1.is_none() { None } else { head(ord1) });
        let cl = xa_air_ra_ae_span_cands(ivs, ae_pos, loc_map, HashMap::new(), HashMap::new());
        let cands = cl[0];
        let pass = if (ae_bid.is_none() || (steps > budget) || (cands.len() == 0)) {
            None
        } else {
            xa_air_ra_ae_live_pass(blks, ae_bid, head(blk_spans.get(ae_bid)), ae_pos, cands, cstk_in, steps, budget)
        };
        let live_locs = (if (!pass.is_none()) { xa_air_ra_ae_live_locs(map_keys(pass[0]), cl[1], HashMap::new()) } else { (if (cands.len() == 0) { HashMap::new() } else { xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, HashMap::new()) }) });
        let steps1 = (if (!pass.is_none()) { pass[1] } else { (if (ae_bid.is_none() || (cands.len() == 0)) { steps } else { al_wrap((budget + 1)) }) });
        let scrub_locs = xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, HashMap::new(), None);
        xa_air_ra_build_scrub_plan_fast_cs(tail(ae_list), blks, (if ord1.is_none() { ord_rem } else { ord1 }), blk_spans, ivs, loc_map, target, cstk_in, steps1, budget, cons(vec![ae_pos, scrub_locs], acc))
    }
}

/// Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with one exact forward liveness pass per arena exit,
/// so cold/catch siblings laid out after an exit never suppress its scrubs. All passes share one step budget linear in the
/// function size (keeping the fallback allocator strictly O(N)); exits left once it runs out use the linear-span check.
pub fn xa_air_ra_build_scrub_plan_fast(ae_list: Val, blks: Val, ord_rem: Val, blk_spans: Val, ivs: Val, loc_map: Val, target: Val, steps: Val, budget: Val, acc: Val) -> Val {
    xa_air_ra_build_scrub_plan_fast_cs(ae_list, blks, ord_rem, blk_spans, ivs, loc_map, target, HashMap::new(), steps, budget, acc)
}

/// Resolve edge-copies on all blocks using loc-map, tagging SIMD slots for class-safe cycle breaking
/// Re-tags raw stack slots belonging to `simd` vregs as `simd-slot` so parallel-copy resolution uses 16-byte temps.
pub fn xa_air_ra_parcopy_tag_loc(vid: Val, loc: Val, vrep_m: Val) -> Val {
    if (al_truthy(&(xa_air_ra_raw_slot_p(loc))) && (!vrep_m.is_none())) {
        let rep = xa_air_ra_vrep_get(vrep_m, vid);
        if ((!rep.is_none()) && (rep == "simd")) {
            vec![sym("simd-slot"), nth(1, loc)]
        } else {
            loc
        }
    } else {
        loc
    }
}

/// Maps `(dst-vid . src-vid)` edge-copy pairs into allocated physical locations with SIMD slot tagging.
pub fn xa_air_ra_map_ec_pairs(pairs: Val, loc_map: Val, vrep_m: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let p = head(pairs);
        let dvid = head(p);
        let svid = tail(p);
        let dloc = loc_map.get(dvid);
        let sloc = loc_map.get(svid);
        if ((!dloc.is_none()) && (!sloc.is_none())) {
            xa_air_ra_map_ec_pairs(tail(pairs), loc_map, vrep_m, cons(
                cons(xa_air_ra_parcopy_tag_loc(dvid, dloc, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sloc, vrep_m)),
                acc
            ))
        } else {
            xa_air_ra_map_ec_pairs(tail(pairs), loc_map, vrep_m, acc)
        }
    }
}

/// Resolves every outgoing SSA edge-copy list of one block into sequentialized move lists.
pub fn xa_air_ra_resolve_blk_ecs(ecs: Val, bid: Val, loc_map: Val, vrep_m: Val, tmp_reg: Val, acc: Val) -> Val {
    if ecs.is_none() {
        acc
    } else {
        let e = head(ecs);
        let sbid = nth(0, e);
        let loc_pairs = xa_air_ra_map_ec_pairs(nth(1, e), loc_map, vrep_m, None);
        let movs = xa_air_ra_resolve_parcopy(loc_pairs, tmp_reg);
        xa_air_ra_resolve_blk_ecs(tail(ecs), bid, loc_map, vrep_m, tmp_reg, cons(vec![bid, sbid, movs], acc))
    }
}

/// Resolves all CFG edge-copies across the function in RPO order using the target's reserved temp register.
pub fn xa_air_ra_resolve_all_parcopies(ord: Val, blks: Val, loc_map: Val, vrep_m: Val, tmp_reg: Val, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else {
        let bid = head(ord);
        let blk = al_vec_ref(blks, bid);
        let acc1 = xa_air_ra_resolve_blk_ecs(blk[6], bid, loc_map, vrep_m, tmp_reg, acc);
        xa_air_ra_resolve_all_parcopies(tail(ord), blks, loc_map, vrep_m, tmp_reg, acc1)
    }
}

/// Shifts every `gc-slot` index in `loc-map` up by `k` to make room for saved-root GC slots.
pub fn xa_air_ra_offset_gc_loc_only(vregs: Val, i: Val, n: Val, k: Val, loc_map: Val) -> Val {
    if (i >= n) {
        loc_map
    } else {
        let vid = (al_vec_ref(vregs, i))[0];
        let loc = loc_map.get(vid);
        if al_truthy(&(xa_air_ra_gc_slot_p(loc))) {
            xa_air_ra_offset_gc_loc_only(vregs, al_wrap((i + 1)), n, k, map_put(loc_map, vid, vec![sym("gc-slot"), al_wrap((k + nth(1, loc)))]))
        } else {
            xa_air_ra_offset_gc_loc_only(vregs, al_wrap((i + 1)), n, k, loc_map)
        }
    }
}

/// Builds a sparse vreg-ID map containing only `"simd"` entries for fast edge-copy slot tagging.
pub fn xa_air_ra_build_simd_vrep_map(vregs: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let vr = al_vec_ref(vregs, i);
        let rep = vr[2];
        if (rep == "simd") {
            xa_air_ra_build_simd_vrep_map(vregs, al_wrap((i + 1)), n, map_put(m, vr[0], rep))
        } else {
            xa_air_ra_build_simd_vrep_map(vregs, al_wrap((i + 1)), n, m)
        }
    }
}

/// Returns true if any block in `ord` carries parallel edge copies requiring resolution.
pub fn xa_air_ra_has_any_ecs_p(ord: Val, blks: Val) -> Val {
    if ord.is_none() {
        None
    } else if (!(((al_vec_ref(blks, head(ord)))[6]).is_none())) {
        true
    } else {
        xa_air_ra_has_any_ecs_p(tail(ord), blks)
    }
}

/// Indexes each vreg ID to its normalized rep string for SIMD slot tagging during edge-copy resolution.
pub fn xa_air_ra_build_vrep_map(vregs: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let vr = al_vec_ref(vregs, i);
        xa_air_ra_build_vrep_map(vregs, al_wrap((i + 1)), n, map_put(m, vr[0], vr[2]))
    }
}

/// Cold-safepoint positions strictly inside the linear span (s, e), for span-only (fast allocator) intervals.
pub fn xa_air_ra_span_csps_loop(v: Val, k: Val, e: Val, acc: Val) -> Val {
    if ((k >= v.len()) || (al_vec_ref(v, k) >= e)) {
        reverse(acc)
    } else {
        xa_air_ra_span_csps_loop(v, al_wrap((k + 1)), e, cons(al_vec_ref(v, k), acc))
    }
}

/// Cold-safepoint positions an interval with only a linear span (s, e) may be live across.
pub fn xa_air_ra_span_csps(csp_v: Val, s: Val, e: Val) -> Val {
    if (s < 0) {
        None
    } else {
        xa_air_ra_span_csps_loop(csp_v, xa_air_ra_vec_first_gt(csp_v, s, 0, csp_v.len()), e, None)
    }
}

/// Adds save entry `ent` under every cold-safepoint position of `ps` (`csp-m`: the cold-safepoint position set, or nil
/// when every position of `ps` is known to be one).
pub fn xa_air_ra_save_add(ps: Val, csp_m: Val, ent: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else if (csp_m.is_none() || csp_m.contains_key(head(ps))) {
        xa_air_ra_save_add(tail(ps), csp_m, ent, map_put(m, head(ps), cons(ent, m.get(head(ps)))))
    } else {
        xa_air_ra_save_add(tail(ps), csp_m, ent, m)
    }
}

/// Groups the intervals held in caller-saved registers (scratch or FP class) by the cold-safepoint positions they are
/// live across (hole-aware crossed positions, else the linear span, kept only inside a live range so a register shared
/// through lifetime holes is saved for the one vreg it holds there): `pos -> ((vid loc rk) ...)`. Span and compact
/// (`csp`) records draw their positions from `csp-v` itself; only an explicit crossed-position list needs the position
/// set `csp-m` of `csps`, built on first use (nil until then).
pub fn xa_air_ra_save_group(ivs: Val, csps: Val, csp_m: Val, csp_v: Val, loc_map: Val, target: Val, m: Val) -> Val {
    if ivs.is_none() {
        m
    } else {
        let iv = head(ivs);
        let xp0 = xa_air_ra_iv_xp(iv);
        let xp = (if al_eq(xp0, sym("crossed")) { None } else { xp0 });
        let vid = iv[0];
        let loc = (if xp.is_none() { None } else { loc_map.get(vid) });
        if (stringp(loc) &&
            (al_truthy(&(xa_air_ra_tgt_is_scratch_p(target, loc))) ||
                al_truthy(&(xa_air_ra_tgt_is_fp_p(target, loc))))) {
            let list_p = ((!(al_eq(xp, sym("span")))) && (!(al_eq(xp, sym("csp")))));
            let cm = if (al_truthy(&(list_p)) && csp_m.is_none()) {
                xa_air_ra_wl_set_loop(csps, HashMap::new())
            } else {
                csp_m
            };
            xa_air_ra_save_group(tail(ivs), csps, cm, csp_v, loc_map, target, xa_air_ra_save_add(xa_air_ra_ranges_keep_across((if al_eq(xp, sym("span")) { xa_air_ra_span_csps(csp_v, iv[2], iv[3]) } else { (if al_eq(xp, sym("csp")) { xa_air_ra_xq_csps(xa_air_ra_iv_ranges(iv), csp_v, None) } else { xp }) }), xa_air_ra_iv_ranges(iv), None), (if al_truthy(&(list_p)) { cm } else { None }), vec![vid, loc, xa_air_ra_rep_kind(iv[1])], m))
        } else {
            xa_air_ra_save_group(tail(ivs), csps, csp_m, csp_v, loc_map, target, m)
        }
    }
}

/// The positions of ascending `ps` lying strictly inside some range of `rs`, in order.
pub fn xa_air_ra_ranges_keep_across(ps: Val, rs: Val, acc: Val) -> Val {
    if (ps.is_none() || rs.is_none()) {
        reverse(acc)
    } else if (tail(head(rs)) <= head(ps)) {
        xa_air_ra_ranges_keep_across(ps, tail(rs), acc)
    } else if (head(head(rs)) >= head(ps)) {
        xa_air_ra_ranges_keep_across(tail(ps), rs, acc)
    } else {
        xa_air_ra_ranges_keep_across(tail(ps), rs, cons(head(ps), acc))
    }
}

/// Assigns one position's save slots: `val` entries take GC save slots gc-base.., other scalars raw save slots
/// raw-base..; returns `(pairs kv kr)` with pairs `((loc save-loc rk) ...)`. A SIMD entry fails closed (SIMD values
/// never stay in registers across a cold safepoint).
pub fn xa_air_ra_save_assign(ents: Val, counted_p: Val, gc_base: Val, raw_base: Val, kv: Val, kr: Val, acc: Val) -> Val {
    if ents.is_none() {
        vec![reverse(acc), kv, kr]
    } else {
        let ent = head(ents);
        let loc = nth(1, ent);
        let rk = nth(2, ent);
        if (al_eq(rk, sym("val")) && al_truthy(&(counted_p))) {
            xa_air_ra_save_assign(tail(ents), counted_p, gc_base, raw_base, al_wrap((kv + 1)), kr, cons(vec![loc, vec![sym("gc-slot"), al_wrap((gc_base + kv))], rk], acc))
        } else if al_eq(rk, sym("simd")) {
            panic!("{}", concat("air-ra: SIMD register live across a cold safepoint: ", loc));
        } else {
            xa_air_ra_save_assign(tail(ents), counted_p, gc_base, raw_base, kv, al_wrap((kr + 1)), cons(vec![loc, vec![sym("raw-slot"), al_wrap((raw_base + kr))], rk], acc))
        }
    }
}

/// Builds the save plan over ascending cold-safepoint positions: `(plan k-gc k-raw)` with plan
/// `((pos (loc save-loc rk) ...) ...)` and the save slot counts (maximum over positions; slots are shared).
pub fn xa_air_ra_save_plan_loop(poss: Val, grp: Val, counted_p: Val, gc_base: Val, raw_base: Val, kg: Val, kr: Val, acc: Val) -> Val {
    if poss.is_none() {
        vec![reverse(acc), kg, kr]
    } else {
        let ents = grp.get(head(poss));
        if ents.is_none() {
            xa_air_ra_save_plan_loop(tail(poss), grp, counted_p, gc_base, raw_base, kg, kr, acc)
        } else {
            let r = xa_air_ra_save_assign(reverse(ents), counted_p, gc_base, raw_base, 0, 0, None);
            xa_air_ra_save_plan_loop(tail(poss), grp, counted_p, gc_base, raw_base, xa_air_ra_max2(kg, nth(1, r)), xa_air_ra_max2(kr, nth(2, r)), cons(cons(head(poss), nth(0, r)), acc))
        }
    }
}

/// Save plan of a finished allocation (`(plan k-gc k-raw)`, all empty without cold safepoints); `gc-base` is the
/// first free final GC slot index (after saved roots and GC spill slots), `raw-base` the first free raw slot.
pub fn xa_air_ra_build_save_plan(csps: Val, ivs: Val, loc_map: Val, target: Val, counted_p: Val, gc_base: Val, raw_base: Val) -> Val {
    if csps.is_none() {
        vec![None, 0, 0]
    } else {
        let grp = xa_air_ra_save_group(ivs, csps, None, xa_air_list_to_vec(csps), loc_map, target, HashMap::new());
        if (grp.len() == 0) {
            vec![None, 0, 0]
        } else {
            xa_air_ra_save_plan_loop(csps, grp, counted_p, gc_base, raw_base, 0, 0, None)
        }
    }
}

/// Callee-saved registers of `regs` (canonical order kept) set in the linear scan's used-register mask.
pub fn xa_air_ra_filter_mask_used(regs: Val, idx_m: Val, mask: Val, acc: Val) -> Val {
    if regs.is_none() {
        reverse(acc)
    } else {
        let i = idx_m.get(head(regs));
        xa_air_ra_filter_mask_used(tail(regs), idx_m, mask, if ((!i.is_none()) && (!((mask & al_wrap((1 << (i & 63)))) == 0))) {
            cons(head(regs), acc)
        } else {
            acc
        })
    }
}

/// Computes final GC/raw frame layout, shifts GC slots past saved roots, lowers constraints, and builds scrub/parcopy plans.
pub fn xa_air_ra_finalize_frame_and_res_opts(mode: Val, mfn: Val, target: Val, order: Val, ivinfo: Val, ivs: Val, loc_map: Val, gc_next: Val, raw_next: Val, raw_sizes: Val, skip_parcopy_p: Val, need_moves_p: Val) -> Val {
    xa_air_ra_finalize_frame_and_res_used(mode, mfn, target, order, ivinfo, ivs, loc_map, gc_next, raw_next, raw_sizes, skip_parcopy_p, need_moves_p, None)
}

/// xa-air-ra-finalize-frame-and-res-opts with the linear scan's used-register mask `used-mask` (nil: derive the used
/// registers from `loc-map`).
pub fn xa_air_ra_finalize_frame_and_res_used(mode: Val, mfn: Val, target: Val, order: Val, ivinfo: Val, ivs: Val, loc_map: Val, gc_next: Val, raw_next: Val, raw_sizes: Val, skip_parcopy_p: Val, need_moves_p: Val, used_mask: Val) -> Val {
    xa_air_ra_finalize_frame_and_res_live(mode, mfn, target, order, ivinfo, ivs, loc_map, gc_next, raw_next, raw_sizes, skip_parcopy_p, need_moves_p, used_mask, None)
}

/// Frame finalizer with optional `live-in` table for exact post-`h.arena.exit` scrubbing in catch-bearing blocks.
pub fn xa_air_ra_finalize_frame_and_res_live(mode: Val, mfn: Val, target: Val, order: Val, ivinfo: Val, ivs: Val, loc_map: Val, gc_next: Val, raw_next: Val, raw_sizes: Val, skip_parcopy_p: Val, need_moves_p: Val, used_mask: Val, live_in: Val) -> Val {
    let vregs = mfn[2];
    let nv = vregs.len();
    let blks = mfn[3];
    let has_catch = (!mfn[5].is_none());
    let has_sp = if (!mfn[4].is_none()) {
        true
    } else {
        if (!xa_air_ra_ivinfo_safepoints(ivinfo).is_none()) {
            true
        } else {
            (if al_truthy(&(has_catch)) { has_catch } else { (gc_next > 0) })
        }
    };
    let used_m = if (al_truthy(&(has_catch)) || numberp(used_mask)) {
        None
    } else {
        xa_air_ra_collect_used_regs_map(vregs, 0, nv, loc_map, HashMap::new())
    };
    let idx_m = xa_air_ra_tgt_reg_idx_map(target);
    let saved_root_names = (if al_truthy(&(has_catch)) { xa_air_ra_tgt_root(target) } else { (if numberp(used_mask) { xa_air_ra_filter_mask_used(xa_air_ra_tgt_root(target), idx_m, used_mask, None) } else { xa_air_ra_filter_ordered_used(xa_air_ra_tgt_root(target), used_m, None) }) });
    let saved_rawsave = (if al_truthy(&(has_catch)) { xa_air_ra_tgt_rawsave(target) } else { (if numberp(used_mask) { xa_air_ra_filter_mask_used(xa_air_ra_tgt_rawsave(target), idx_m, used_mask, None) } else { xa_air_ra_filter_ordered_used(xa_air_ra_tgt_rawsave(target), used_m, None) }) });
    let saved_fpsave = (if al_truthy(&(has_catch)) { xa_air_ra_tgt_fpsave(target) } else { (if numberp(used_mask) { xa_air_ra_filter_mask_used(xa_air_ra_tgt_fpsave(target), idx_m, used_mask, None) } else { xa_air_ra_filter_ordered_used(xa_air_ra_tgt_fpsave(target), used_m, None) }) });
    let k_roots = xa_list_len(saved_root_names);
    let counted_p = (!has_sp.is_none());
    let k_shift = (if al_truthy(&(counted_p)) { k_roots } else { 0 });
    let splan = xa_air_ra_build_save_plan(xa_air_ra_ivinfo_csps(ivinfo), ivs, loc_map, target, counted_p, al_wrap((k_shift + gc_next)), raw_next);
    let _splan_ok = if ((!al_truthy(&(counted_p))) && (nth(1, splan) > 0)) {
        panic!("{}", "air-ra: cold-safepoint GC save slots need a counted frame")
    } else {
        None
    };
    let gc_next_s = al_wrap((gc_next + nth(1, splan)));
    let raw_next_s = al_wrap((raw_next + nth(2, splan)));
    let loc_pair = if al_truthy(&(need_moves_p)) {
        xa_air_ra_offset_gc_loc_map(vregs, 0, nv, k_shift, loc_map, HashMap::new(), None)
    } else {
        cons(
            if ((k_shift > 0) && (gc_next > 0)) {
                xa_air_ra_offset_gc_loc_only(vregs, 0, nv, k_shift, loc_map)
            } else {
                loc_map
            },
            None
        )
    };
    let final_loc_map = head(loc_pair);
    let final_loc_vec = tail(loc_pair);
    let align = xa_air_ra_tgt_stack_align(target);
    let n_gc_raw = (if al_truthy(&(counted_p)) { al_wrap((k_roots + gc_next_s)) } else { 0 });
    let n_gc_slots = if (al_truthy(&(counted_p)) && (align == 16) && (al_mod(al_wrap((1 + n_gc_raw)), 2) == 1)) {
        al_wrap((n_gc_raw + 1))
    } else {
        n_gc_raw
    };
    let saved_roots = if al_truthy(&(counted_p)) {
        xa_air_ra_mk_saved_root_slots(saved_root_names, 0, None)
    } else {
        saved_root_names
    };
    let rlay = xa_air_ra_raw_layout_stats(0, raw_next_s, raw_sizes, 0, 0);
    let n16 = head(rlay);
    let n8 = tail(rlay);
    let eff_align = (if (n16 > 0) { xa_air_ra_max2(16, align) } else { align });
    let spill_raw_bytes = al_wrap((al_wrap((16 * n16)) + al_wrap((8 * n8))));
    let save_raw_bytes = al_wrap((8 * al_wrap(((if al_truthy(&(counted_p)) { 0 } else { k_roots }) + al_wrap((xa_list_len(saved_rawsave) + xa_list_len(saved_fpsave)))))));
    let raw_bytes = xa_air_ra_align_up(al_wrap((spill_raw_bytes + save_raw_bytes)), eff_align);
    let hdr_gc_bytes = (if al_truthy(&(counted_p)) { al_wrap((8 * al_wrap((1 + n_gc_slots)))) } else { 0 });
    let total_frame_bytes = xa_air_ra_align_up(al_wrap((hdr_gc_bytes + raw_bytes)), eff_align);
    let flag_ranges = xa_air_ra_ivinfo_flag_ranges(ivinfo);
    let blk_spans = xa_air_ra_ivinfo_blk_spans(ivinfo);
    let moves = if al_truthy(&(need_moves_p)) {
        xa_air_ra_lower_constraints_blks(blks, order, blk_spans, final_loc_map, flag_ranges, None)
    } else {
        None
    };
    let ae_list = xa_air_ra_ivinfo_arena_exits(ivinfo);
    let scrub_plan = (if ae_list.is_none() { None } else { (if al_eq(mode, sym("fast")) { {
        let cstk_in = if al_truthy(&(xa_air_ra_ae_any_abn_p(ae_list, blks, order, blk_spans))) {
            nth(3, xa_air_ra_arena_cfg_probe(blks))
        } else {
            HashMap::new()
        };
        xa_air_ra_build_scrub_plan_fast_cs(ae_list, blks, order, blk_spans, ivs, final_loc_map, target, cstk_in, 0, al_wrap((4096 + al_wrap((64 * xa_air_ra_ae_count_insts(blks, 0, blks.len(), 0))))), None)
    } } else { (if ((!live_in.is_none()) && al_truthy(&(xa_air_ra_ae_any_abn_p(ae_list, blks, order, blk_spans)))) { xa_air_ra_build_scrub_plan_abn(ae_list, blks, order, blk_spans, ivs, final_loc_map, target, live_in, nth(3, xa_air_ra_arena_cfg_probe(blks)), xa_air_ra_build_vrep_map(vregs, 0, nv, HashMap::new()), None) } else { xa_air_ra_build_scrub_plan(ae_list, ivs, final_loc_map, target, None) }) }) });
    let parcopies = if (al_truthy(&(skip_parcopy_p)) || (!(al_truthy(&(xa_air_ra_has_any_ecs_p(order, blks)))))) {
        None
    } else {
        {
            let resv = xa_air_ra_tgt_reserved(target);
            let tmp_reg = (if resv.is_none() { "r11" } else { head(resv) });
            let vrep_m = xa_air_ra_build_simd_vrep_map(vregs, 0, nv, HashMap::new());
            xa_air_ra_resolve_all_parcopies(order, blks, final_loc_map, vrep_m, tmp_reg, None)
        }
    };
    vec![
        sym("ra-result"),
        mode,
        xa_air_ra_tgt_name(target),
        final_loc_map,
        final_loc_vec,
        counted_p,
        n_gc_slots,
        saved_roots,
        saved_rawsave,
        saved_fpsave,
        raw_bytes,
        total_frame_bytes,
        scrub_plan,
        parcopies,
        moves,
        order,
        ivinfo,
        nth(0, splan)
    ]
}

/// Accumulates 16-byte-aligned stack offsets for constant-sized `l.alloca` instructions in one AIR block.
pub fn xa_air_ra_scan_allocas_insts(insts: Val, i: Val, n: Val, tot: Val, offs_m: Val) -> Val {
    if (i >= n) {
        cons(tot, offs_m)
    } else {
        let inst = xa_air_v_inst_at(insts, i);
        let opstr = xa_air_inst_op(inst).to_string();
        if (opstr == "l.alloca") {
            let dsts = xa_air_inst_dsts(inst);
            let args = xa_air_inst_args(inst);
            let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
            let a0 = (if pairp(args) { head(args) } else { None });
            let sz = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) {
                xa_air_v_op_arg1(a0)
            } else {
                0
            };
            let asz = (if (sz > 0) { xa_air_ra_align_up(sz, 16) } else { 0 });
            if ((!d0.is_none()) && (asz > 0)) {
                xa_air_ra_scan_allocas_insts(insts, al_wrap((i + 1)), n, al_wrap((tot + asz)), map_put(offs_m, d0, tot))
            } else {
                xa_air_ra_scan_allocas_insts(insts, al_wrap((i + 1)), n, tot, offs_m)
            }
        } else {
            xa_air_ra_scan_allocas_insts(insts, al_wrap((i + 1)), n, tot, offs_m)
        }
    }
}

/// Scans all AIR blocks to compute total static `l.alloca` bytes and per-destination stack offsets.
pub fn xa_air_ra_scan_allocas_blks(blocks: Val, b: Val, nb: Val, tot: Val, offs_m: Val) -> Val {
    if (b >= nb) {
        cons(tot, offs_m)
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let res = xa_air_ra_scan_allocas_insts(insts, 0, xa_air_v_ninsts(insts), tot, offs_m);
        xa_air_ra_scan_allocas_blks(blocks, al_wrap((b + 1)), nb, head(res), tail(res))
    }
}

/// Entry point computing `(total-bytes . dst-offset-map)` for fixed-size `l.alloca` buffers in an AIR function.
pub fn xa_air_ra_scan_allocas(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_ra_scan_allocas_blks(blocks, 0, xa_air_v_nblks(blocks), 0, HashMap::new())
}

/// Detects trivial single-block functions (no edges, edge copies, or catch) that can bypass RPO and liveness.
pub fn xa_air_ra_single_blk_p(mfn: Val) -> Val {
    let blks = mfn[3];
    if (!(blks.len() == 1)) {
        None
    } else {
        let blk0 = blks[0];
        (blk0[5].is_none() && (blk0[6].is_none() && (mfn[5].is_none() && (!al_truthy(&(blk0[7]))))))
    }
}

/// Returns true if a call has any overflow/unfixed use operand requiring backend staging slots.
pub fn xa_air_ra_uses_has_unfixed_p(uses: Val) -> Val {
    if uses.is_none() {
        None
    } else {
        let con = head(uses)[2];
        if (pairp(con) && al_eq(head(con), sym("fixed"))) {
            xa_air_ra_uses_has_unfixed_p(tail(uses))
        } else {
            true
        }
    }
}

/// Checks whether any instruction in a block may need backend staging slots (which prevents unlocking root regs for raw ints).
pub fn xa_air_ra_insts_may_stage_p(minsts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let mi = al_vec_ref(minsts, i);
        let op = mi[0];
        let fl = mi[4];
        if ((op == "tailcall.clo") ||
            ((op == "tailcall.rt") &&
                ((!((fl & 1) == 0)) || al_truthy(&(xa_air_ra_uses_has_unfixed_p(mi[1]))))) ||
            ((op == "trap") && (!((fl & 1) == 0))) ||
            (op == "call.clo") ||
            ((op == "call.rt") && al_truthy(&(xa_air_ra_uses_has_unfixed_p(mi[1])))) ||
            (op == "h.mv.call") ||
            (op == "h.arena.exit") ||
            (op == "h.clo.new") ||
            (op == "l.alloc") ||
            (op == "l.alloc.fill")) {
            true
        } else {
            xa_air_ra_insts_may_stage_p(minsts, al_wrap((i + 1)), n)
        }
    }
}

/// Scans all MIR blocks to detect whether any instruction requires backend argument/call staging.
pub fn xa_air_ra_blks_may_stage_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let minsts = (al_vec_ref(blks, i))[4];
        if al_truthy(&(xa_air_ra_insts_may_stage_p(minsts, 0, minsts.len()))) {
            true
        } else {
            xa_air_ra_blks_may_stage_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// Returns true if the MIR function contains ops that may stage through root-reserved areas.
pub fn xa_air_ra_mfn_may_stage_p(mfn: Val) -> Val {
    let blks = mfn[3];
    xa_air_ra_blks_may_stage_p(blks, 0, blks.len())
}

/// True when no vreg used by minsts[i..n) is live into the block (each use reads a value defined earlier in it).
pub fn xa_air_ra_minsts_no_live_in_p(minsts: Val, i: Val, n: Val, defs: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let mi = al_vec_ref(minsts, i);
        if al_truthy(&(xa_air_ra_opnds_defined_p(mi[1], defs))) {
            xa_air_ra_minsts_no_live_in_p(minsts, al_wrap((i + 1)), n, xa_air_ra_opnds_add_defs(mi[2], defs))
        } else {
            None
        }
    }
}

/// True when every operand's vreg is in the `defs` set.
pub fn xa_air_ra_opnds_defined_p(opnds: Val, defs: Val) -> Val {
    if opnds.is_none() {
        true
    } else if defs.contains_key(head(opnds)[1]) {
        xa_air_ra_opnds_defined_p(tail(opnds), defs)
    } else {
        None
    }
}

/// Adds every operand's vreg to the `defs` set.
pub fn xa_air_ra_opnds_add_defs(opnds: Val, defs: Val) -> Val {
    if opnds.is_none() {
        defs
    } else {
        xa_air_ra_opnds_add_defs(tail(opnds), map_put(defs, head(opnds)[1], true))
    }
}

/// A non-entry, non-handler cold block with no successors, parameters or live-in vregs (an error exit such as a
/// never-returning runtime call then `ret nil`, or a bare `trap`): moving it to the end lengthens no live interval.
pub fn xa_air_ra_sinkable_exit_p(blk: Val, bid: Val, cold_v: Val) -> Val {
    if (!(bid == 0)) {
        if blk[5].is_none() {
            if blk[3].is_none() {
                if (!al_truthy(&(blk[7]))) {
                    if al_truthy(&(al_vec_ref(cold_v, bid))) {
                        {
                            let minsts = blk[4];
                            xa_air_ra_minsts_no_live_in_p(minsts, 0, minsts.len(), HashMap::new())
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

/// Stable partition of a block order into the kept blocks followed by the sinkable exit blocks.
pub fn xa_air_ra_sink_exits_loop(ord: Val, blks: Val, cold_v: Val, keep: Val, sink: Val) -> Val {
    if ord.is_none() {
        if sink.is_none() {
            reverse(keep)
        } else {
            xa_append_fast(reverse(keep), reverse(sink))
        }
    } else {
        let bid = head(ord);
        if al_truthy(&(xa_air_ra_sinkable_exit_p(al_vec_ref(blks, bid), bid, cold_v))) {
            xa_air_ra_sink_exits_loop(tail(ord), blks, cold_v, keep, cons(bid, sink))
        } else {
            xa_air_ra_sink_exits_loop(tail(ord), blks, cold_v, cons(bid, keep), sink)
        }
    }
}

/// RA/emission block order: reverse postorder with use-free cold exits last (their calls leave hot intervals) and cold
/// traps reading live values right after their only predecessor (e.g. a failed parameter guard ends its live range).
pub fn xa_air_ra_lin_order(mfn: Val) -> Val {
    let blks = mfn[3];
    let cold_v = xa_air_ra_rpo_cold_vec_loop(blks, 0, blks.len(), None);
    let ord0 = xa_air_ra_sink_exits_loop(xa_air_ra_rpo_order_cv(mfn, cold_v), blks, cold_v, None, None);
    let cands = xa_air_ra_trap_cands(ord0, blks, cold_v, None);
    if cands.is_none() {
        ord0
    } else {
        let nb = blks.len();
        let want = xa_air_ra_liv_wl_init(cands, nb);
        let preds = xa_air_ra_unique_preds_loop(blks, 0, nb, want, HashMap::new());
        let e0 = xa_air_ra_bset_new(nb);
        let hm = xa_air_ra_trap_hoist_map(ord0, blks, want, preds, cold_v, e0, e0, HashMap::new(), 0);
        if (hm[0] == 0) {
            ord0
        } else {
            xa_air_ra_hoist_traps_loop(ord0, hm[1], hm[2], hm[3], None)
        }
    }
}

/// Maps each block id of the block set `want` (xa-air-ra-bset-new) to its only predecessor, or -1 when it has several
/// (from every block's successor list).
pub fn xa_air_ra_unique_preds_loop(blks: Val, i: Val, n: Val, want: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_ra_unique_preds_loop(blks, al_wrap((i + 1)), n, want, xa_air_ra_unique_preds_succs((al_vec_ref(blks, i))[5], i, n, want, m))
    }
}

/// Records predecessor `p` for each successor in `succs` that is a block id below `n` in the block set `want` (a second
/// distinct predecessor turns the entry into -1).
pub fn xa_air_ra_unique_preds_succs(succs: Val, p: Val, n: Val, want: Val, m: Val) -> Val {
    if succs.is_none() {
        m
    } else {
        let s = head(succs);
        if (!((s >= 0) && (s < n) && al_truthy(&(xa_air_ra_bset_has(want, s))))) {
            xa_air_ra_unique_preds_succs(tail(succs), p, n, want, m)
        } else {
            let cur = m.get(s);
            xa_air_ra_unique_preds_succs(tail(succs), p, n, want, (if cur.is_none() { map_put(m, s, p) } else { (if (cur == p) { m } else { map_put(m, s, -1) }) }))
        }
    }
}

/// The blocks of `ord` passing the predecessor-independent tests of xa-air-ra-hoistable-trap-p (cold `trap` exits
/// without successors, parameters or handler role), consed onto `acc`.
pub fn xa_air_ra_trap_cands(ord: Val, blks: Val, cold_v: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        let bid = head(ord);
        let blk = al_vec_ref(blks, bid);
        let minsts = blk[4];
        let nm = minsts.len();
        xa_air_ra_trap_cands(tail(ord), blks, cold_v, if ((!(bid == 0)) &&
                (nm > 0) &&
                al_truthy(&(al_vec_ref(cold_v, bid))) &&
                blk[5].is_none() &&
                blk[3].is_none() &&
                (!al_truthy(&(blk[7]))) &&
                ((al_vec_ref(minsts, al_wrap((nm - 1))))[0] == "trap")) {
            cons(bid, acc)
        } else {
            acc
        })
    }
}

/// A cold `trap` exit reading live-in values, with one predecessor, no successors, parameters or handler role, and
/// no call/safepoint/arena/catch op (flags 243): moving it after its predecessor makes no interval cross a call.
pub fn xa_air_ra_hoistable_trap_p(blk: Val, bid: Val, preds: Val, cold_v: Val) -> Val {
    let minsts = blk[4];
    let nm = minsts.len();
    let tm = (if (nm > 0) { al_vec_ref(minsts, al_wrap((nm - 1))) } else { None });
    let p = preds.get(bid);
    if (!(bid == 0)) {
        if (!tm.is_none()) {
            if (tm[0] == "trap") {
                if blk[5].is_none() {
                    if blk[3].is_none() {
                        if (!al_truthy(&(blk[7]))) {
                            if al_truthy(&(al_vec_ref(cold_v, bid))) {
                                (
                                    numberp(p) &&
                                    (
                                        (p >= 0) &&
                                        (
                                            (!(al_truthy(&(xa_air_ra_minsts_flag_p(minsts, 0, nm, 243))))) &&
                                            (!(al_truthy(&(xa_air_ra_minsts_no_live_in_p(minsts, 0, nm, HashMap::new())))))
                                        )
                                    )
                                )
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

/// True when some MIR instruction in minsts[i..n) has a bit of `mask` set in its flags.
pub fn xa_air_ra_minsts_flag_p(minsts: Val, i: Val, n: Val, mask: Val) -> Val {
    if (i >= n) {
        None
    } else if (!(((al_vec_ref(minsts, i))[4] & mask) == 0)) {
        true
    } else {
        xa_air_ra_minsts_flag_p(minsts, al_wrap((i + 1)), n, mask)
    }
}

/// Hoisted trap blocks of `ord` as `(vec k hs ps pm)`: their count `k`, their block set `hs`, the block set `ps` of the
/// predecessors to place traps right after and, per such predecessor, the traps (`pm`); only the candidate blocks of the
/// block set `want` (xa-air-ra-trap-cands) can pass xa-air-ra-hoistable-trap-p.
pub fn xa_air_ra_trap_hoist_map(ord: Val, blks: Val, want: Val, preds: Val, cold_v: Val, hs: Val, ps: Val, pm: Val, k: Val) -> Val {
    if ord.is_none() {
        vec![k, hs, ps, pm]
    } else {
        let bid = head(ord);
        if (al_truthy(&(xa_air_ra_bset_has(want, bid))) &&
            al_truthy(&(xa_air_ra_hoistable_trap_p(al_vec_ref(blks, bid), bid, preds, cold_v)))) {
            let p = preds.get(bid);
            xa_air_ra_trap_hoist_map(tail(ord), blks, want, preds, cold_v, xa_air_ra_bset_add(hs, bid), (if al_truthy(&(xa_air_ra_bset_has(ps, p))) { ps } else { xa_air_ra_bset_add(ps, p) }), map_put(pm, p, cons(bid, pm.get(p))), al_wrap((k + 1)))
        } else {
            xa_air_ra_trap_hoist_map(tail(ord), blks, want, preds, cold_v, hs, ps, pm, k)
        }
    }
}

/// Rebuilds the block order without the hoisted traps (block set `hs`), placing each predecessor's traps (`pm`, keyed
/// by the block set `ps`) right after it.
pub fn xa_air_ra_hoist_traps_loop(ord: Val, hs: Val, ps: Val, pm: Val, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else {
        let bid = head(ord);
        if al_truthy(&(xa_air_ra_bset_has(hs, bid))) {
            xa_air_ra_hoist_traps_loop(tail(ord), hs, ps, pm, acc)
        } else {
            let hl = (if al_truthy(&(xa_air_ra_bset_has(ps, bid))) { pm.get(bid) } else { None });
            xa_air_ra_hoist_traps_loop(tail(ord), hs, ps, pm, (if hl.is_none() { cons(bid, acc) } else { xa_append_fast(hl, cons(bid, acc)) }))
        }
    }
}

/// Main full linear-scan register allocator: runs RPO, liveness (with fast-mode DoS fallback), intervals, allocation, and frame finalization.
pub fn xa_air_ra_allocate_opts(mfn: Val, target: Val, need_moves_p: Val) -> Val {
    if al_truthy(&(xa_air_ra_single_blk_p(mfn))) {
        let order = vec![0];
        let empty_v = xa_air_list_to_vec(vec![None]);
        let ivinfo = xa_air_ra_build_intervals_tgt(mfn, order, empty_v, empty_v, true, target);
        let ivs = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(ivinfo), mfn, target);
        let sorted_ivs = xa_air_ra_sort(ivs, sym("iv-start"));
        let clob_map = xa_air_ra_clob_map_with_soft(xa_air_ra_ivinfo_clob_map(ivinfo), xa_air_ra_ivinfo_soft(ivinfo));
        let allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, None, xa_air_ra_ivinfo_safepoints(ivinfo));
        let allow_raw_root_p = ((!al_truthy(&(allow_gc_p))) && (!al_truthy(&(xa_air_ra_mfn_may_stage_p(mfn)))));
        let st = xa_air_ra_ls_run(sorted_ivs, xa_air_ra_lx_context(target, clob_map, allow_gc_p, allow_raw_root_p, true, None, sorted_ivs), target, None);
        let homes = xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, (!(xa_air_ra_tgt_name(target) == "aarch64")));
        xa_air_ra_finalize_frame_and_res_used(sym("full"), mfn, target, order, ivinfo, ivs, homes[0], homes[1], homes[2], homes[3], true, need_moves_p, st[4])
    } else {
        let order = xa_air_ra_lin_order(mfn);
        let liv = xa_air_ra_liveness(mfn, order, 0);
        if (!((nth(3, liv)).is_none())) {
            xa_air_ra_allocate_fast_opts(mfn, target, need_moves_p)
        } else {
            let live_in = nth(0, liv);
            let live_out = nth(1, liv);
            let has_arena_p = (if (xa_list_len(liv) > 4) { nth(4, liv) } else { true });
            let ivinfo = xa_air_ra_build_intervals_tgt_opt(mfn, order, live_in, live_out, None, target, has_arena_p);
            let ivs = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(ivinfo), mfn, target);
            let sorted_ivs = xa_air_ra_sort(ivs, sym("iv-start"));
            let clob_map = xa_air_ra_clob_map_with_soft(xa_air_ra_ivinfo_clob_map(ivinfo), xa_air_ra_ivinfo_soft(ivinfo));
            let allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, true, xa_air_ra_ivinfo_safepoints(ivinfo));
            let allow_raw_root_p = ((!al_truthy(&(allow_gc_p))) && (!al_truthy(&(xa_air_ra_mfn_may_stage_p(mfn)))));
            let st = xa_air_ra_ls_run(sorted_ivs, xa_air_ra_lx_loop_cx(
                xa_air_ra_lx_context(target, clob_map, allow_gc_p, allow_raw_root_p, true, xa_air_ra_lx_raw_pressure(sorted_ivs, target, allow_raw_root_p, order, mfn[3], xa_air_ra_ivinfo_blk_spans(ivinfo)), sorted_ivs),
                target,
                order,
                mfn[3],
                xa_air_ra_ivinfo_blk_spans(ivinfo),
                mfn[2].len(),
                sorted_ivs
            ), target, vec![sym("lazy"), order, mfn[3], mfn[2]]);
            let homes = xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, (!(xa_air_ra_tgt_name(target) == "aarch64")));
            xa_air_ra_finalize_frame_and_res_live(sym("full"), mfn, target, order, ivinfo, ivs, homes[0], homes[1], homes[2], homes[3], None, need_moves_p, st[4], live_in)
        }
    }
}

/// Full linear-scan register allocator entry point with move-list generation enabled.
pub fn xa_air_ra_allocate(mfn: Val, target: Val) -> Val {
    xa_air_ra_allocate_opts(mfn, target, true)
}

/// True when an `h.const` operand is a cheap immutable constant one instruction materializes on `tname`: nil, a small
/// fixnum (imm32 on x86-64, movz/movn on AArch64), or on x86-64 a 1-insn RIP-relative global (`imm-t`, `imm-sym`, `""`).
pub fn xa_air_ra_remat_imm_p(a: Val, tname: Val) -> Val {
    if (!pairp(a)) {
        None
    } else if al_eq(head(a), sym("imm-nil")) {
        true
    } else if ((tname == "x86-64") &&
        (al_eq(head(a), sym("imm-t")) ||
            al_eq(head(a), sym("imm-sym")) ||
            (al_eq(head(a), sym("imm-str")) &&
                pairp(tail(a)) &&
                stringp(nth(1, a)) &&
                ((nth(1, a)).len() == 0)))) {
        true
    } else if (al_eq(head(a), sym("imm-i")) && pairp(tail(a)) && numberp(nth(1, a))) {
        let n = nth(1, a);
        if (tname == "x86-64") {
            ((n >= -268435456) && (n < 268435456))
        } else {
            ((n >= -8192) && (n < 8192))
        }
    } else {
        None
    }
}

/// True when adjacent x86-64 AIR-L instructions `ins` and `ins2` form a fusible `l.mul`+`l.umulh`/`l.mulh` pair.
// local
fn xa_air_ra_remat_mul_pair_p(op: Val, args: Val, ins2: Val) -> Val {
    let op2 = xa_air_inst_op(ins2).to_string();
    let a2 = xa_air_inst_args(ins2);
    (
        (
            ((op == "l.mul") && ((op2 == "l.umulh") || (op2 == "l.mulh"))) ||
            (((op == "l.umulh") || (op == "l.mulh")) && (op2 == "l.mul"))
        ) &&
        (
            pairp(args) &&
            (
                pairp(tail(args)) &&
                (
                    pairp(a2) &&
                    (
                        pairp(tail(a2)) &&
                        (
                            ((head(args) == head(a2)) && (nth(1, args) == nth(1, a2))) ||
                            ((head(args) == nth(1, a2)) && (nth(1, args) == head(a2)))
                        )
                    )
                )
            )
        )
    )
}

/// Scans one block for rematerializable constant definitions (`name -> inst`) and for names that must stay
/// unsplit (referenced by a fact, pinned `h.refine`, fusible x86-64 `l.mul`+`l.umulh`/`l.mulh` pair, or defined twice).
pub fn xa_air_ra_remat_scan_insts(insts: Val, i: i64, n: i64, tname: Val, defs: Val, bad: Val) -> Val {
    if (i >= n) {
        vec![defs, bad]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let pinned = if (op == "h.refine") {
            true
        } else {
            if (tname == "x86-64") {
                if (al_wrap((i + 1)) < n) {
                    xa_air_ra_remat_mul_pair_p(op, args, al_vec_ref(insts, al_wrap((i + 1))))
                } else {
                    None
                }
            } else {
                None
            }
        };
        let bad1 = xa_air_ra_remat_mark_bad(xa_air_ra_remat_fact_vars(xa_air_inst_facts(ins), None), (if al_truthy(&(pinned)) { xa_air_ra_remat_arg_vars(args, None) } else { None }), bad);
        let cand = al_or(
            if (op == "h.const") {
                if pairp(dsts) {
                    if tail(dsts).is_none() {
                        if ((nth(1, head(dsts))).to_string() == "val") {
                            if pairp(args) {
                                (if tail(args).is_none() { xa_air_ra_remat_imm_p(head(args), tname) } else { None })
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
            },
            || al_or(
                xa_air_ra_remat_f64_p(op, dsts, args, tname),
                || xa_air_ra_remat_i64_p(op, dsts, args, tname)
            )
        );
        let dn = (if al_truthy(&(cand)) { nth(0, head(dsts)) } else { None });
        xa_air_ra_remat_scan_insts(insts, al_wrap((i + 1)), n, tname, (if (al_truthy(&(cand)) && (!defs.contains_key(dn))) { map_put(defs, dn, ins) } else { defs }), (if (al_truthy(&(cand)) && defs.contains_key(dn)) { map_put(bad1, dn, true) } else { bad1 }))
    }
}

/// Variable names mentioned by `len-of` facts.
pub fn xa_air_ra_remat_fact_vars(facts: Val, acc: Val) -> Val {
    if facts.is_none() {
        acc
    } else if (pairp(head(facts)) && pairp(tail(head(facts))) && stringp(nth(1, head(facts)))) {
        xa_air_ra_remat_fact_vars(tail(facts), cons(nth(1, head(facts)), acc))
    } else {
        xa_air_ra_remat_fact_vars(tail(facts), acc)
    }
}

/// Variable names referenced directly by an operand list.
pub fn xa_air_ra_remat_arg_vars(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else if (pairp(head(args)) && al_eq(head(head(args)), sym("var"))) {
        xa_air_ra_remat_arg_vars(tail(args), cons(nth(1, head(args)), acc))
    } else {
        xa_air_ra_remat_arg_vars(tail(args), acc)
    }
}

/// Adds two name lists to the must-not-split set.
pub fn xa_air_ra_remat_mark_bad(xs: Val, ys: Val, bad: Val) -> Val {
    if (!xs.is_none()) {
        xa_air_ra_remat_mark_bad(tail(xs), ys, map_put(bad, head(xs), true))
    } else if (!ys.is_none()) {
        xa_air_ra_remat_mark_bad(None, tail(ys), map_put(bad, head(ys), true))
    } else {
        bad
    }
}

/// Scans every block, returning `(defs bad)` as in xa-air-ra-remat-scan-insts.
pub fn xa_air_ra_remat_scan_blks(blocks: Val, b: i64, nb: i64, tname: Val, defs: Val, bad: Val) -> Val {
    if (b >= nb) {
        vec![defs, bad]
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_ra_remat_scan_insts(insts, 0, insts.len(), tname, defs, bad);
        xa_air_ra_remat_scan_blks(blocks, al_wrap((b + 1)), nb, tname, nth(0, r), nth(1, r))
    }
}

/// Names of spilled vregs (stack-slot locations in `loc-map`) that are rematerializable constants.
pub fn xa_air_ra_remat_spilled(vregs: Val, i: i64, n: i64, loc_map: Val, defs: Val, bad: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let vr = al_vec_ref(vregs, i);
        let nm = vr[1];
        let loc = loc_map.get(vr[0]);
        xa_air_ra_remat_spilled(vregs, al_wrap((i + 1)), n, loc_map, defs, bad, if (al_truthy(&(xa_air_ra_any_slot_p(loc))) && defs.contains_key(nm) && (!bad.contains_key(nm))) {
            map_put(acc, nm, true)
        } else {
            acc
        })
    }
}

/// Rewrites the variables of an edge-argument list through the clone map `cm` (name -> clone name).
pub fn xa_air_ra_remat_subst_vars(args: Val, cm: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        xa_air_ra_remat_subst_vars(tail(args), cm, cons(
            if (pairp(a) && al_eq(head(a), sym("var")) && cm.contains_key(nth(1, a))) {
                vec![sym("var"), cm.get(nth(1, a))]
            } else {
                a
            },
            acc
        ))
    }
}

/// Rewrites a `blk-ref` operand's edge arguments through the clone map.
pub fn xa_air_ra_remat_subst_blkref(r: Val, cm: Val) -> Val {
    if (pairp(r) && al_eq(head(r), sym("blk-ref"))) {
        vec![sym("blk-ref"), nth(1, r), xa_air_ra_remat_subst_vars(nth(2, r), cm, None)]
    } else {
        r
    }
}

/// Rewrites one operand list, replacing references to split names by the clone names in `cm` (name -> clone).
pub fn xa_air_ra_remat_subst_args(args: Val, cm: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let na = (if (!pairp(a)) { a } else { (if (al_eq(head(a), sym("var")) && cm.contains_key(nth(1, a))) { vec![sym("var"), cm.get(nth(1, a))] } else { (if al_eq(head(a), sym("blk-ref")) { xa_air_ra_remat_subst_blkref(a, cm) } else { (if al_eq(head(a), sym("sw-arm")) { vec![sym("sw-arm"), nth(1, a), xa_air_ra_remat_subst_blkref(nth(2, a), cm)] } else { a }) }) }) });
        xa_air_ra_remat_subst_args(tail(args), cm, cons(na, acc))
    }
}

/// For the split names referenced by `args`, emits one fresh clone of each constant onto `acc` (reversed instruction
/// list) and returns `(acc clone-map taken)`.
pub fn xa_air_ra_remat_clones(vns: Val, split: Val, defs: Val, valtbl: Val, taken: Val, acc: Val, cm: Val) -> Val {
    if vns.is_none() {
        vec![acc, cm, taken]
    } else if ((!split.contains_key(head(vns))) || cm.contains_key(head(vns))) {
        xa_air_ra_remat_clones(tail(vns), split, defs, valtbl, taken, acc, cm)
    } else {
        let vn = head(vns);
        let ci = defs.get(vn);
        let nn = xa_air_ra_remat_fresh(vn, 0, valtbl, taken);
        let clone = xa_air_mk_inst(
            vec![vec![nn, nth(1, head(xa_air_inst_dsts(ci)))]],
            xa_air_inst_op(ci),
            xa_air_inst_args(ci),
            xa_air_inst_facts(ci),
            xa_air_inst_src(ci),
            xa_air_inst_attrs(ci)
        );
        xa_air_ra_remat_clones(tail(vns), split, defs, valtbl, map_put(taken, nn, true), cons(clone, acc), map_put(cm, vn, nn))
    }
}

/// Fresh clone name `vn_rmK` absent from the value table and from names already taken.
pub fn xa_air_ra_remat_fresh(vn: Val, k: i64, valtbl: Val, taken: Val) -> Val {
    let cand = concat(vn, concat("_rm", number_to_string(k)));
    if (valtbl.contains_key(cand) || taken.contains_key(cand)) {
        xa_air_ra_remat_fresh(vn, al_wrap((k + 1)), valtbl, taken)
    } else {
        cand
    }
}

/// All variable names referenced by an operand list, including edge arguments and switch arms (worklist walk).
pub fn xa_air_ra_remat_all_vars(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a = head(args);
        if (!pairp(a)) {
            xa_air_ra_remat_all_vars(tail(args), acc)
        } else if al_eq(head(a), sym("var")) {
            xa_air_ra_remat_all_vars(tail(args), cons(nth(1, a), acc))
        } else if al_eq(head(a), sym("blk-ref")) {
            xa_air_ra_remat_all_vars(xa_append_fast(nth(2, a), tail(args)), acc)
        } else if al_eq(head(a), sym("sw-arm")) {
            xa_air_ra_remat_all_vars(cons(nth(2, a), tail(args)), acc)
        } else {
            xa_air_ra_remat_all_vars(tail(args), acc)
        }
    }
}

/// Splits one block: drops the split constants' original definitions and clones them before every use.
/// Returns `(new-insts-vec new-term taken)`.
pub fn xa_air_ra_remat_blk_insts(insts: Val, i: i64, n: i64, term: Val, split: Val, defs: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if (i >= n) {
        let r = xa_air_ra_remat_clones(xa_air_ra_remat_all_vars(xa_air_term_args(term), None), split, defs, valtbl, taken, acc, HashMap::new());
        vec![
            xa_air_list_to_vec(reverse(nth(0, r))),
            if ((nth(1, r)).len() == 0) {
                term
            } else {
                xa_air_mk_term(
                    xa_air_term_op(term),
                    xa_air_ra_remat_subst_args(xa_air_term_args(term), nth(1, r), None),
                    xa_air_term_src(term),
                    xa_air_term_attrs(term)
                )
            },
            nth(2, r)
        ]
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let self_ = (pairp(dsts) && (tail(dsts).is_none() && split.contains_key(nth(0, head(dsts)))));
        if al_truthy(&(self_)) {
            xa_air_ra_remat_blk_insts(insts, al_wrap((i + 1)), n, term, split, defs, valtbl, taken, acc)
        } else {
            let args = xa_air_inst_args(ins);
            let r = xa_air_ra_remat_clones(xa_air_ra_remat_all_vars(args, None), split, defs, valtbl, taken, acc, HashMap::new());
            let nins = if ((nth(1, r)).len() == 0) {
                ins
            } else {
                xa_air_mk_inst(
                    dsts,
                    xa_air_inst_op(ins),
                    xa_air_ra_remat_subst_args(args, nth(1, r), None),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            };
            xa_air_ra_remat_blk_insts(insts, al_wrap((i + 1)), n, term, split, defs, valtbl, nth(2, r), cons(nins, nth(0, r)))
        }
    }
}

/// Splits every block of a function.
pub fn xa_air_ra_remat_blks(blocks: Val, b: i64, nb: i64, split: Val, defs: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_ra_remat_blk_insts(insts, 0, insts.len(), xa_air_blk_term(blk), split, defs, valtbl, taken, None);
        xa_air_ra_remat_blks(blocks, al_wrap((b + 1)), nb, split, defs, valtbl, nth(2, r), cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                nth(1, r),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Rematerialization rewrite of AIR-L function `air-fn` after allocation `ra-res` of its MIR `mfn` on `target`:
/// returns the split function when spilled remat constants (or x86-64 split-reg `(l.val.bits fix)` copies in
/// `i64`-spilling arena-free loops) fit the retry cost bound xa-air-ra-remat-vregs-per-slot, else nil.
pub fn xa_air_ra_remat_fn(air_fn: Val, mfn: Val, ra_res: Val, target: Val) -> Val {
    let vregs = mfn[2];
    let loc_map = xa_air_ra_res_loc_map(ra_res);
    if (!(al_truthy(&(xa_air_ra_remat_any_val_slot_p(vregs, 0, vregs.len(), loc_map))))) {
        None
    } else {
        let blocks = xa_air_fn_blocks(air_fn);
        let nb = blocks.len();
        let tname = xa_air_ra_tgt_name(target);
        let sc = xa_air_ra_remat_scan_blks(blocks, 0, nb, tname, HashMap::new(), HashMap::new());
        let split0 = if ((nth(0, sc)).len() == 0) {
            HashMap::new()
        } else {
            xa_air_ra_remat_spilled(vregs, 0, vregs.len(), loc_map, nth(0, sc), nth(1, sc), HashMap::new())
        };
        let bi0 = xa_air_fn_blkidx(air_fn);
        let bmap = if (mapp(bi0) && (bi0.len() == nb)) {
            bi0
        } else {
            xa_air_ra_bridge_blk_map_loop(blocks, 0, nb, HashMap::new())
        };
        let has_loop = xa_air_opt_licm_has_retreat_p(blocks, 0, nb, bmap);
        let aug = if ((tname == "x86-64") && al_truthy(&(has_loop))) {
            xa_air_ra_remat_vb_x64(
                blocks,
                nb,
                xa_air_fn_valtbl(air_fn),
                vregs,
                loc_map,
                nth(0, sc),
                nth(1, sc),
                split0
            )
        } else {
            cons(nth(0, sc), split0)
        };
        let defs = head(aug);
        let split1 = tail(aug);
        let split = if (split1.len() == 0) {
            split1
        } else {
            xa_air_ra_remat_filter_i64(blocks, nb, defs, split1)
        };
        let ns = split.len();
        let nv = vregs.len();
        let cap_ok = if (ns > 0) {
            if (nv <= al_wrap((xa_air_ra_remat_vregs_per_slot() * ns))) {
                true
            } else {
                (if al_truthy(&(has_loop)) { ((nv <= 2048) && (nv <= al_wrap((1024 * ns)))) } else { None })
            }
        } else {
            None
        };
        if (!al_truthy(&(cap_ok))) {
            None
        } else {
            xa_air_opt_rebuild_fn(
                air_fn,
                xa_air_ra_remat_blks(blocks, 0, nb, split, defs, xa_air_fn_valtbl(air_fn), HashMap::new(), None)
            )
        }
    }
}

/// Cost bound of the spill-driven retry (max vregs per remat slot so large single-spill functions skip doubling RA time).
pub fn xa_air_ra_remat_vregs_per_slot() -> i64 {
    48
}

/// True when some `val`, `f64`, or `i64` vreg was given a stack slot (the kinds a rematerializable constant can be).
pub fn xa_air_ra_remat_any_val_slot_p(vregs: Val, i: i64, n: i64, loc_map: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let rep = (al_vec_ref(vregs, i))[2];
        if ((rep == "val") || (rep == "f64") || (rep == "i64")) {
            xa_air_ra_any_slot_p(loc_map.get((al_vec_ref(vregs, i))[0]))
        } else {
            None
        }
    })) {
        true
    } else {
        xa_air_ra_remat_any_val_slot_p(vregs, al_wrap((i + 1)), n, loc_map)
    }
}

/// True when the rematerialized allocation `ra1` is no worse than `ra0`: a frame no larger (fewer slots).
pub fn xa_air_ra_remat_better_p(ra0: Val, ra1: Val) -> Val {
    (xa_air_ra_res_total_frame_bytes(ra1) <= xa_air_ra_res_total_frame_bytes(ra0))
}

/// True for AIR-L calls and the region/safepoint ops that stay `h.*` after lowering, across which a live `val` needs a
/// root register or a GC slot. A heuristic only: cloning a constant is correct wherever its uses are. The inline
/// `l.alloc` fast path keeps registers (its slow path saves them through the RA save plan).
pub fn xa_air_ra_remat_sp_op_p(op: Val) -> Val {
    if (op.len() < 4) {
        None
    } else if (al_at(op, 0) == 99) {
        ((al_at(op, 1) == 97) && (al_at(op, 2) == 108))
    } else if (al_at(op, 0) == 104) {
        ((op == "h.arena.exit") || ((op == "h.catch.exit") || (op == "h.mv.call")))
    } else {
        None
    }
}

/// Marks a list of variable names into unique `!map` `bad`.
// local
// !unique: bad: !map, -> !map
fn xa_air_ra_remat_mark_bad_u(xs: Val, ys: Val, bad: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if pairp(xs) {
        xa_air_ra_remat_mark_bad_u(tail(xs), ys, map_put(bad, head(xs), true))
    } else if pairp(ys) {
        xa_air_ra_remat_mark_bad_u(None, tail(ys), map_put(bad, head(ys), true))
    } else {
        bad
    }
}

/// Fused single-pass pre-split scanner: collects remat `defs`, `bad`, `(b . k)` safepoint `defpos`, per-block safepoint
/// `totals` (`!i64-vec`), and `any-sp` in one pass over all blocks with zero persistent HAMT churn.
// local
// !unique: defs: !map, bad: !map, defpos: !map, totals: !i64-vec
fn xa_air_ra_remat_pre_scan(blocks: Vec<Val>, b: i64, nb: i64, i: i64, insts: Val, ni: i64, k: i64, tname: Val, defs: HashMap<Val, Val>, bad: HashMap<Val, Val>, defpos: HashMap<Val, Val>, totals: Vec<i64>, any_sp: Val) -> Val {
    if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let pinned = (op == "h.refine");
        let fvars = xa_air_ra_remat_fact_vars(xa_air_inst_facts(ins), None);
        let pvars = (if al_truthy(&(pinned)) { xa_air_ra_remat_arg_vars(args, None) } else { None });
        let cand = al_or(
            if (op == "h.const") {
                if pairp(dsts) {
                    if tail(dsts).is_none() {
                        if al_truthy(&({
                                let dt = nth(1, head(dsts));
                                ((if stringp(dt) { dt } else { dt.to_string() }) == "val")
                            })) {
                            if pairp(args) {
                                (if tail(args).is_none() { xa_air_ra_remat_imm_p(head(args), tname) } else { None })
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
            },
            || xa_air_ra_remat_f64_p(op, dsts, args, tname)
        );
        let dn = (if al_truthy(&(cand)) { nth(0, head(dsts)) } else { None });
        let dup = (if al_truthy(&(cand)) { defs.contains_key(dn) } else { None });
        let sp = xa_air_ra_remat_sp_op_p(op);
        let nk = (if al_truthy(&(sp)) { al_wrap((k + 1)) } else { k });
        xa_air_ra_remat_pre_scan(blocks, b, nb, al_wrap((i + 1)), insts, ni, nk, tname, (if (al_truthy(&(cand)) && (!al_truthy(&(dup)))) { map_put(defs, dn, ins) } else { defs }), {
            let b1: HashMap<Val, Val> = if (fvars.is_none() && pvars.is_none()) {
                bad
            } else {
                xa_air_ra_remat_mark_bad_u(fvars, pvars, bad)
            }; // !unique
            if al_truthy(&(dup)) {
                map_put(b1, dn, true)
            } else {
                b1
            }
        }, if (al_truthy(&(cand)) && (!al_truthy(&(dup)))) {
            map_put(defpos, dn, cons(al_wrap((b - 1)), k))
        } else {
            defpos
        }, totals, (if al_truthy(&(any_sp)) { any_sp } else { sp }))
    } else if (b >= nb) {
        vec![
            defs,
            bad,
            defpos,
            (if (b > 0) { i64_vec_set(totals, al_wrap((b - 1)), k) } else { totals }),
            any_sp
        ]
    } else {
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_ra_remat_pre_scan(blocks, al_wrap((b + 1)), nb, 0, is, is.len(), 0, tname, defs, bad, defpos, (if (b > 0) { i64_vec_set(totals, al_wrap((b - 1)), k) } else { totals }), any_sp)
    }
}

/// Adds to unique `!map` `split` every candidate variable in a flat `blk-ref` edge argument list.
// local
// !unique: split: !map, -> !map
fn xa_air_ra_remat_sp_bargs_u(args: Val, b: i64, k: i64, defpos: Val, totals: Vec<i64>, bad: Val, split: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if args.is_none() {
        split
    } else {
        let a = head(args);
        if (pairp(a) && al_eq(head(a), sym("var"))) {
            let vn = nth(1, a);
            let dp = defpos.get(vn);
            let cross = if (!dp.is_none()) {
                if (!bad.contains_key(vn)) {
                    if (head(dp) == b) {
                        (k > tail(dp))
                    } else {
                        ((k > 0) || (al_vec_ref(totals, head(dp)) > tail(dp)))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            xa_air_ra_remat_sp_bargs_u(tail(args), b, k, defpos, totals, bad, (if al_truthy(&(cross)) { map_put(split, vn, true) } else { split }))
        } else {
            xa_air_ra_remat_sp_bargs_u(tail(args), b, k, defpos, totals, bad, split)
        }
    }
}

/// Adds to unique `!map` `split` every candidate variable referenced in operand list `args` across a safepoint.
// local
// !unique: split: !map, -> !map
fn xa_air_ra_remat_sp_args_u(args: Val, b: i64, k: i64, defpos: Val, totals: Vec<i64>, bad: Val, split: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if args.is_none() {
        split
    } else {
        let a = head(args);
        let tag = (if pairp(a) { head(a) } else { None });
        if al_eq(tag, sym("var")) {
            let vn = nth(1, a);
            let dp = defpos.get(vn);
            let cross = if (!dp.is_none()) {
                if (!bad.contains_key(vn)) {
                    if (head(dp) == b) {
                        (k > tail(dp))
                    } else {
                        ((k > 0) || (al_vec_ref(totals, head(dp)) > tail(dp)))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, (if al_truthy(&(cross)) { map_put(split, vn, true) } else { split }))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, xa_air_ra_remat_sp_bargs_u(nth(2, a), b, k, defpos, totals, bad, split))
        } else if (al_eq(tag, sym("sw-arm")) && pairp(nth(2, a)) && al_eq(head(nth(2, a)), sym("blk-ref"))) {
            xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, xa_air_ra_remat_sp_bargs_u(nth(2, nth(2, a)), b, k, defpos, totals, bad, split))
        } else {
            xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, split)
        }
    }
}

/// Pass 2 over all blocks using `!map` `split` and O(1) `i64-vec` `totals`.
// local
// !unique: split: !map, -> !map
fn xa_air_ra_remat_sp_split_u(blocks: Vec<Val>, b: i64, nb: i64, i: i64, insts: Val, ni: i64, term: Val, k: i64, defpos: Val, totals: Vec<i64>, bad: Val, split: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        xa_air_ra_remat_sp_split_u(blocks, b, nb, al_wrap((i + 1)), insts, ni, term, (if al_truthy(&(xa_air_ra_remat_sp_op_p(op))) { al_wrap((k + 1)) } else { k }), defpos, totals, bad, xa_air_ra_remat_sp_args_u(xa_air_inst_args(ins), al_wrap((b - 1)), k, defpos, totals, bad, split))
    } else if (!term.is_none()) {
        xa_air_ra_remat_sp_split_u(blocks, b, nb, 0, None, 0, None, 0, defpos, totals, bad, xa_air_ra_remat_sp_args_u(xa_air_term_args(term), al_wrap((b - 1)), k, defpos, totals, bad, split))
    } else if (b >= nb) {
        split
    } else {
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        xa_air_ra_remat_sp_split_u(blocks, al_wrap((b + 1)), nb, 0, is, is.len(), xa_air_blk_term(blk), 0, defpos, totals, bad, split)
    }
}

/// Pre-allocation rematerialization: clones every cheap constant whose value is live across a call or safepoint at
/// its uses (where it would otherwise occupy a root register or a GC slot; for an `f64` constant only on x86-64, which
/// has no callee-saved FP register, xa-air-ra-remat-presplit-keep), so the common case needs no second
/// allocation, after marking x86-64 loop-exit call blocks cold (xa-air-ra-xc-mark-exit-calls). Returns the function
/// unchanged when neither applies.
pub fn xa_air_ra_remat_presplit(air_fn0: Val, target: Val) -> Val {
    let air_fn = xa_air_ra_xc_mark_exit_calls(air_fn0, target);
    let blocks = xa_air_fn_blocks(air_fn);
    let nb = blocks.len();
    let sc = if (nb == 0) {
        None
    } else {
        xa_air_ra_remat_pre_scan(blocks, 0, nb, 0, None, 0, 0, xa_air_ra_tgt_name(target), HashMap::new(), HashMap::new(), HashMap::new(), vec![0; (nb) as usize], None)
    };
    if (sc.is_none() || (!(al_truthy(&(nth(4, sc))))) || ((nth(0, sc)).len() == 0)) {
        air_fn
    } else {
        let split = xa_air_ra_remat_presplit_keep_blks(
            xa_air_ra_remat_sp_split_u(blocks, 0, nb, 0, None, 0, None, 0, nth(2, sc), nth(3, sc), nth(1, sc), HashMap::new()),
            nth(0, sc),
            target,
            air_fn
        );
        if (split.len() == 0) {
            air_fn
        } else {
            xa_air_opt_rebuild_fn(
                air_fn,
                xa_air_ra_remat_blks(blocks, 0, nb, split, nth(0, sc), xa_air_fn_valtbl(air_fn), HashMap::new(), None)
            )
        }
    }
}

