# [Alien pure view (python) | 263 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Returns true when a parallel-copy location is a stack/memory slot (`gc-slot`, `raw-slot`, `simd-slot`, or `scratch-slot`).
def xa_air_ra_parcopy_slot_p(loc):
    return (
        pairp(loc) and
        (
            al_eq(head(loc), sym("gc-slot")) or
            (
                al_eq(head(loc), sym("raw-slot")) or
                (al_eq(head(loc), sym("simd-slot")) or al_eq(head(loc), sym("scratch-slot")))
            )
        )
    )

# Prefix-matching helper used to classify FP and SIMD register names (non-allocating).
def xa_air_ra_parcopy_starts_with_p(s, pfx):
    return string_eq_at(s, 0, pfx)

# Checks whether an ASCII code point is a decimal digit `'0'..'9'`.
def xa_air_ra_parcopy_digit_p(cc):
    return (al_bool((cc >= 48)) and al_bool((cc <= 57)))

# Identifies 128-bit+ SIMD locations (tagged SIMD slots, `ymm*`/`zmm*`, or AArch64 `q*`/`v*` regs).
def xa_air_ra_parcopy_simd_loc_p(loc):
    if pairp(loc):
        return (
            al_eq(head(loc), sym("simd-slot")) or
            (
                al_eq(head(loc), sym("raw-slot")) and
                (pairp(tail(tail(loc))) and al_eq(nth(2, loc), sym("simd")))
            )
        )
    elif stringp(loc):
        return al_or(
            xa_air_ra_parcopy_starts_with_p(loc, "ymm"),
            lambda: al_or(
                xa_air_ra_parcopy_starts_with_p(loc, "zmm"),
                lambda: (
                    (
                        xa_air_ra_parcopy_digit_p(al_at(loc, 1))
                        if (al_num_eq(al_at(loc, 0), 113) or al_num_eq(al_at(loc, 0), 118))
                        else None
                    )
                    if (al_len(loc) >= 2)
                    else None
                )
            )
        )
    else:
        return None

# True when the list `xs` has at most `k` elements; walks at most k+1 cells.
def xa_air_ra_len_le_p(xs, k):
    if (xs is None):
        return True
    elif (k <= 0):
        return None
    else:
        return xa_air_ra_len_le_p(tail(xs), al_wrap((k - 1)))

# xa-air-ra-parcopy-validate for a short copy list: the destinations seen so far live in a list compared with `equal`,
# as the map keys compare, so the verdict and its order are unchanged without hashing every location.
def xa_air_ra_parcopy_validate_l(copies, tmp_reg, seen):
    if (copies is None):
        return None
    else:
        p = head(copies)
        d = head(p)
        s = tail(p)
        if (al_equal(d, tmp_reg) or al_equal(s, tmp_reg)):
            return [sym("err"), ("parcopy tmp-reg conflict: " + format_sexp(tmp_reg))]
        elif al_truthy(xa_air_ra_in_list_p(d, seen)):
            return [sym("err"), ("parcopy duplicate destination: " + format_sexp(d))]
        else:
            return xa_air_ra_parcopy_validate_l(tail(copies), tmp_reg, cons(d, seen))

# Rejects parallel copies that touch the reserved cycle-break temp register or assign the same destination twice.
def xa_air_ra_parcopy_validate(copies, tmp_reg, dsts):
    if (copies is None):
        return None
    else:
        p = head(copies)
        d = head(p)
        s = tail(p)
        if (al_equal(d, tmp_reg) or al_equal(s, tmp_reg)):
            return [sym("err"), ("parcopy tmp-reg conflict: " + format_sexp(tmp_reg))]
        elif (d in dsts):
            return [sym("err"), ("parcopy duplicate destination: " + format_sexp(d))]
        else:
            return xa_air_ra_parcopy_validate(tail(copies), tmp_reg, map_put(dsts, d, True))

# Drops trivial `dst == src` identity moves before parallel-copy scheduling.
def xa_air_ra_parcopy_filter_self(copies, acc):
    if (copies is None):
        return reverse(acc)
    else:
        p = head(copies)
        return xa_air_ra_parcopy_filter_self(tail(copies), (acc if al_equal(head(p), tail(p)) else cons(p, acc)))

# Classifies any location belonging to the unified FP/SIMD register-and-slot partition: SIMD slots and the register
# names `xmm*`/`ymm*`/`zmm*` and `d`/`q`/`v` followed by a digit (`simd-loc-p` or `fp-reg-p`, dispatched on the
# first character so general-purpose register names cost one test).
def xa_air_ra_parcopy_fp_simd_p(loc):
    if pairp(loc):
        return xa_air_ra_parcopy_simd_loc_p(loc)
    elif stringp(loc):
        n = al_len(loc)
        if al_num_eq(n, 0):
            return None
        else:
            c0 = al_at(loc, 0)
            if al_num_eq(c0, 120):
                return xa_air_ra_parcopy_starts_with_p(loc, "xmm")
            elif al_num_eq(c0, 121):
                return xa_air_ra_parcopy_starts_with_p(loc, "ymm")
            elif al_num_eq(c0, 122):
                return xa_air_ra_parcopy_starts_with_p(loc, "zmm")
            elif (al_num_eq(c0, 113) or al_num_eq(c0, 118) or al_num_eq(c0, 100)):
                return (xa_air_ra_parcopy_digit_p(al_at(loc, 1)) if (n >= 2) else None)
            else:
                return None
    else:
        return None

# Checks whether an FP/SIMD copy partition touches any 16-byte SIMD location to select wide scratch temporaries.
def xa_air_ra_parcopy_has_simd_p(copies):
    if (copies is None):
        return None
    elif (al_truthy(xa_air_ra_parcopy_simd_loc_p(head(head(copies)))) or
        al_truthy(xa_air_ra_parcopy_simd_loc_p(tail(head(copies))))):
        return True
    else:
        return xa_air_ra_parcopy_has_simd_p(tail(copies))

# Checks whether a copy partition names a 256-bit "ymm" register (x86-64 edges carrying AVX vectors), whose cycles
# must break through the 32-byte `ymm-tmp` rather than a 16-byte temp.
def xa_air_ra_parcopy_has_ymm_p(copies):
    if (copies is None):
        return None
    elif ((stringp(head(head(copies))) and
            al_truthy(xa_air_ra_parcopy_starts_with_p(head(head(copies)), "ymm"))) or
        (stringp(tail(head(copies))) and
            al_truthy(xa_air_ra_parcopy_starts_with_p(tail(head(copies)), "ymm")))):
        return True
    else:
        return xa_air_ra_parcopy_has_ymm_p(tail(copies))

# Splits parallel copies into initial FP/SIMD and GPR buckets while seeding the set of FP/SIMD-touched locations.
def xa_air_ra_parcopy_seed(copies, fp_locs, fp_simd_acc, gpr_acc):
    if (copies is None):
        return [fp_locs, fp_simd_acc, reverse(gpr_acc)]
    else:
        p = head(copies)
        d = head(p)
        s = tail(p)
        if (al_truthy(xa_air_ra_parcopy_fp_simd_p(d)) or al_truthy(xa_air_ra_parcopy_fp_simd_p(s))):
            return xa_air_ra_parcopy_seed(tail(copies), map_put(map_put(fp_locs, d, True), s, True), cons(p, fp_simd_acc), gpr_acc)
        else:
            return xa_air_ra_parcopy_seed(tail(copies), fp_locs, fp_simd_acc, cons(p, gpr_acc))

# Iterates transitive closure over shared slots so any move touching an FP/SIMD-connected slot stays in the FP/SIMD partition.
def xa_air_ra_parcopy_expand(rem, fp_locs, fp_simd_acc, gpr_acc, changed):
    if (rem is None):
        if al_truthy(changed):
            return xa_air_ra_parcopy_expand(reverse(gpr_acc), fp_locs, fp_simd_acc, None, None)
        else:
            return [reverse(gpr_acc), reverse(fp_simd_acc)]
    else:
        p = head(rem)
        d = head(p)
        s = tail(p)
        if ((d in fp_locs) or (s in fp_locs)):
            return xa_air_ra_parcopy_expand(tail(rem), map_put(map_put(fp_locs, d, True), s, True), cons(p, fp_simd_acc), gpr_acc, True)
        else:
            return xa_air_ra_parcopy_expand(tail(rem), fp_locs, fp_simd_acc, cons(p, gpr_acc), changed)

# Partition GPR vs unified FP/SIMD moves (with transitive slot-closure so shared raw-slots stay together); without an
# FP/SIMD move no location can join that partition, so the closure is skipped.
def xa_air_ra_parcopy_partition(copies):
    seeded = xa_air_ra_parcopy_seed(copies, {}, None, None)
    if (nth(1, seeded) is None):
        return [nth(2, seeded), None]
    else:
        return xa_air_ra_parcopy_expand(nth(2, seeded), nth(0, seeded), nth(1, seeded), None, None)

# Counts how many pending parallel copies still read each source location to find safe overwrite targets.
def xa_air_ra_parcopy_src_counts(rem, counts):
    if (rem is None):
        return counts
    else:
        s = tail(head(rem))
        c0 = counts.get(s)
        return xa_air_ra_parcopy_src_counts(tail(rem), map_put(counts, s, al_wrap(((0 if (c0 is None) else c0) + 1))))

# Finds a pending copy whose destination has zero remaining readers so it can be emitted without clobbering live inputs.
def xa_air_ra_parcopy_find_ready(rem, counts, prev_rev):
    if (rem is None):
        return None
    else:
        p = head(rem)
        c0 = counts.get(head(p))
        if al_num_eq((0 if (c0 is None) else c0), 0):
            return cons(p, xa_rev_prepend(prev_rev, tail(rem)))
        else:
            return xa_air_ra_parcopy_find_ready(tail(rem), counts, cons(p, prev_rev))

# True when some pending copy of `rem` reads location `d`.
def xa_air_ra_parcopy_read_p(rem, d):
    if (rem is None):
        return None
    elif al_equal(tail(head(rem)), d):
        return True
    else:
        return xa_air_ra_parcopy_read_p(tail(rem), d)

# xa-air-ra-parcopy-find-ready for a short pending list `all`: a copy is ready when no pending copy reads its
# destination (a zero source count), found by scanning instead of building the count map; same pick and order.
def xa_air_ra_parcopy_find_ready_l(rem, all, prev_rev):
    if (rem is None):
        return None
    else:
        p = head(rem)
        if al_truthy(xa_air_ra_parcopy_read_p(all, head(p))):
            return xa_air_ra_parcopy_find_ready_l(tail(rem), all, cons(p, prev_rev))
        else:
            return cons(p, xa_rev_prepend(prev_rev, tail(rem)))

# Picks a slot-targeted copy within a cycle so x86-64 can break memory cycles via `scratch-slot` instead of starving `r11`.
def xa_air_ra_parcopy_find_slot_pair(rem):
    if (rem is None):
        return None
    elif al_truthy(xa_air_ra_parcopy_slot_p(head(head(rem)))):
        return head(rem)
    else:
        return xa_air_ra_parcopy_find_slot_pair(tail(rem))

# Redirects all pending copies reading `old-src` to read from the cycle-break temporary `new-src`.
def xa_air_ra_parcopy_rewrite_src(rem, old_src, new_src, acc):
    if (rem is None):
        return reverse(acc)
    else:
        p = head(rem)
        return xa_air_ra_parcopy_rewrite_src(tail(rem), old_src, new_src, cons((cons(head(p), new_src) if al_equal(tail(p), old_src) else p), acc))

# Emit move lowering mem-to-mem via `mem-tmp` (never emitting mem-to-mem directly!)
def xa_air_ra_parcopy_emit_mov(dst, src, mem_tmp, acc):
    if (al_truthy(xa_air_ra_parcopy_slot_p(dst)) and al_truthy(xa_air_ra_parcopy_slot_p(src))):
        return cons([sym("mov"), dst, mem_tmp], cons([sym("mov"), mem_tmp, src], acc))
    else:
        return cons([sym("mov"), dst, src], acc)

# The pending copy of `rem` reading location `loc`, or nil.
def xa_air_ra_parcopy_reader(rem, loc):
    if (rem is None):
        return None
    elif al_equal(tail(head(rem)), loc):
        return head(rem)
    else:
        return xa_air_ra_parcopy_reader(tail(rem), loc)

# True when the cycle from copy `p` (each destination read by the next pending copy, back to `p0`, at most `k` steps)
# holds a slot-to-slot copy, or is no simple cycle, so the memory temp `r11` cannot hold its broken value.
def xa_air_ra_parcopy_cycle_m2m_p(rem, p0, p, k):
    nx = xa_air_ra_parcopy_reader(rem, head(p))
    if ((nx is None) or (k <= 0)):
        return True
    elif (al_truthy(xa_air_ra_parcopy_slot_p(head(p))) and al_truthy(xa_air_ra_parcopy_slot_p(tail(p)))):
        return True
    elif al_equal(head(nx), head(p0)):
        return None
    else:
        return xa_air_ra_parcopy_cycle_m2m_p(rem, p0, nx, al_wrap((k - 1)))

# The first register of `rtmps` (`(reg . free-p)`) that may break the cycle through pending copy `p0` (all pending
# copies lie on simple cycles when none is ready): a free register (no memory move uses it) always, the memory temp
# only for a cycle without a slot-to-slot copy, since only that cycle's copies run while it holds the broken value.
# `m2m` is 'unknown until the cycle is walked; nil when no register may.
def xa_air_ra_parcopy_pick_rtmp(rem, p0, rtmps, m2m):
    if (rtmps is None):
        return None
    elif al_truthy(tail(head(rtmps))):
        return head(head(rtmps))
    elif al_eq(m2m, sym("unknown")):
        return xa_air_ra_parcopy_pick_rtmp(rem, p0, rtmps, xa_air_ra_parcopy_cycle_m2m_p(rem, p0, p0, xa_list_len(rem)))
    elif (not al_truthy(m2m)):
        return head(head(rtmps))
    else:
        return xa_air_ra_parcopy_pick_rtmp(rem, p0, tail(rtmps), m2m)

# True when a copy of `copies` reads or writes location `loc`.
def xa_air_ra_parcopy_touches_p(copies, loc):
    if (copies is None):
        return None
    elif (al_equal(head(head(copies)), loc) or al_equal(tail(head(copies)), loc)):
        return True
    else:
        return xa_air_ra_parcopy_touches_p(tail(copies), loc)

# Sequentializes a register-class copy partition by emitting ready moves and breaking remaining cycles with bounded
# steps. The cycle to break is the one through a slot destination when `slot-cycle-tmp` (x64 scratch-slot) is set
# and one exists, else the first pending copy's; its temp is a register of `rtmps` (xa-air-ra-parcopy-pick-rtmp) when
# one may, else `slot-cycle-tmp` at that slot or `cycle-tmp` (A64 x16 while x17 moves mem-to-mem, or fp/simd temps).
def xa_air_ra_parcopy_loop(rem, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps, steps, max_steps, acc):
    if (rem is None):
        return reverse(acc)
    elif (steps >= max_steps):
        return [sym("err"), "parcopy iteration cap exceeded"]
    else:
        ready = (
            xa_air_ra_parcopy_find_ready_l(rem, rem, None)
            if al_truthy(xa_air_ra_len_le_p(rem, 8))
            else xa_air_ra_parcopy_find_ready(rem, xa_air_ra_parcopy_src_counts(rem, {}), None)
        )
        if (not (ready is None)):
            p = head(ready)
            nrem = tail(ready)
            return xa_air_ra_parcopy_loop(nrem, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps, al_wrap((steps + 1)), max_steps, xa_air_ra_parcopy_emit_mov(head(p), tail(p), mem_tmp, acc))
        else:
            slot_p = (None if (slot_cycle_tmp is None) else xa_air_ra_parcopy_find_slot_pair(rem))
            p0 = (head(rem) if (slot_p is None) else slot_p)
            rt = xa_air_ra_parcopy_pick_rtmp(rem, p0, rtmps, sym("unknown"))
            d0 = head(p0)
            ctmp = (rt if (not (rt is None)) else (slot_cycle_tmp if (not (slot_p is None)) else cycle_tmp))
            nrem = xa_air_ra_parcopy_rewrite_src(rem, d0, ctmp, None)
            acc1 = xa_air_ra_parcopy_emit_mov(ctmp, d0, mem_tmp, acc)
            return xa_air_ra_parcopy_loop(nrem, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps, al_wrap((steps + 1)), max_steps, acc1)

# Runs the parallel-copy scheduler on one non-empty class partition with a `4*(N+1)` step bound.
def xa_air_ra_parcopy_run_part(part, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps):
    if (part is None):
        return None
    else:
        return xa_air_ra_parcopy_loop(part, cycle_tmp, mem_tmp, slot_cycle_tmp, rtmps, 0, al_wrap((4 * al_wrap((1 + xa_list_len(part))))), None)

# Top-level parallel-copy resolver without frame facts (xa-air-ra-resolve-parcopy-fp).
def xa_air_ra_resolve_parcopy(copies, tmp_reg):
    return xa_air_ra_resolve_parcopy_fp(copies, tmp_reg, None)

# Validates, partitions GPR vs FP/SIMD copies and emits mem-to-mem-free moves. x86-64 GPR cycles break through `r11`
# unless a slot-to-slot copy needs it (never through an XMM register: a `val` would lose its GC-root provenance).
# `fpo`, a frame fact of a function without SIMD values (nil: none), is `(list fp-reg)`: scalar FP slot-to-slot copies
# then move through `r11` and FP cycles break through `fp-reg` (the free FP scratch `xmm15`) or `r11`, never through a
# frame slot.
def xa_air_ra_resolve_parcopy_fp(copies, tmp_reg, fpo):
    verr = (
        xa_air_ra_parcopy_validate_l(copies, tmp_reg, None)
        if al_truthy(xa_air_ra_len_le_p(copies, 8))
        else xa_air_ra_parcopy_validate(copies, tmp_reg, {})
    )
    if (not (verr is None)):
        return verr
    else:
        filtered = xa_air_ra_parcopy_filter_self(copies, None)
        is_a64 = al_equal(tmp_reg, "x16")
        scal_p = (pairp(fpo) and al_bool((not al_truthy(is_a64))))
        fpr = (
            head(fpo)
            if (al_truthy(scal_p) and
                (not (head(fpo) is None)) and
                (not al_truthy(xa_air_ra_parcopy_touches_p(filtered, head(fpo)))))
            else None
        )
        if (filtered is None):
            return None
        elif (tail(filtered) is None):
            d = head(head(filtered))
            s = tail(head(filtered))
            return reverse(xa_air_ra_parcopy_emit_mov(d, s, (("x17" if al_truthy(is_a64) else tmp_reg) if (not (al_truthy(xa_air_ra_parcopy_fp_simd_p(d)) or al_truthy(xa_air_ra_parcopy_fp_simd_p(s)))) else ([sym("simd-tmp2")] if (al_truthy(xa_air_ra_parcopy_simd_loc_p(d)) or al_truthy(xa_air_ra_parcopy_simd_loc_p(s))) else (tmp_reg if al_truthy(scal_p) else [sym("fp-tmp2")]))), None))
        else:
            parts = xa_air_ra_parcopy_partition(filtered)
            gpr_part = nth(0, parts)
            fp_simd_part = nth(1, parts)
            gpr_mem_tmp = ("x17" if al_truthy(is_a64) else tmp_reg)
            gpr_slot_tmp = (None if al_truthy(is_a64) else [sym("scratch-slot")])
            gpr_rt = (None if al_truthy(is_a64) else [cons(tmp_reg, None)])
            r_gpr = xa_air_ra_parcopy_run_part(gpr_part, tmp_reg, gpr_mem_tmp, gpr_slot_tmp, gpr_rt)
            if (pairp(r_gpr) and al_eq(head(r_gpr), sym("err"))):
                return r_gpr
            else:
                has_ymm = xa_air_ra_parcopy_has_ymm_p(fp_simd_part)
                has_simd = xa_air_ra_parcopy_has_simd_p(fp_simd_part)
                scal = (al_bool((not al_truthy(has_simd))) if al_truthy(scal_p) else None)
                fp_cycle_tmp = ([sym("ymm-tmp")] if al_truthy(has_ymm) else ([sym("simd-tmp")] if al_truthy(has_simd) else [sym("fp-tmp")]))
                fp_mem_tmp = ([sym("simd-tmp2")] if al_truthy(has_simd) else (tmp_reg if al_truthy(scal) else [sym("fp-tmp2")]))
                fp_rt = (None if (not al_truthy(scal)) else ([cons(tmp_reg, None)] if (fpr is None) else [cons(fpr, True)]))
                r_fp_simd = xa_air_ra_parcopy_run_part(fp_simd_part, fp_cycle_tmp, fp_mem_tmp, None, fp_rt)
                if (pairp(r_fp_simd) and al_eq(head(r_fp_simd), sym("err"))):
                    return r_fp_simd
                else:
                    return xa_append_fast(r_gpr, r_fp_simd)

# Result record:
# (vec 'ra-result mode target-name loc-map loc-vec counted-p n-gc-slots
#      saved-roots saved-rawsave saved-fpsave raw-bytes total-frame-bytes
#      scrub-plan parcopies moves order ivinfo save-plan)
# Accessor for the allocator mode (`'full` or `'fast`) recorded in an `ra-result`.
def xa_air_ra_res_mode(r):
    return r[1]

# Accessor for the vreg-ID-to-location map (physical register or stack slot) in an `ra-result`.
def xa_air_ra_res_loc_map(r):
    return r[3]

# Accessor for the dense vreg-index-ordered location vector in an `ra-result`.
def xa_air_ra_res_loc_vec(r):
    return r[4]

# Accessor for whether the function requires a GC-counted root frame.
def xa_air_ra_res_counted_p(r):
    return r[5]

# Accessor for the total number of GC root slots (saved roots plus GC spills and alignment padding).
def xa_air_ra_res_n_gc_slots(r):
    return r[6]

# Accessor for callee-saved root registers (paired with GC slot indices when counted, bare names otherwise).
def xa_air_ra_res_saved_roots(r):
    return r[7]

# Accessor for callee-saved raw GPRs that must be preserved in the raw frame area.
def xa_air_ra_res_saved_rawsave(r):
    return r[8]

# Accessor for callee-saved FP registers that must be preserved in the raw frame area.
def xa_air_ra_res_saved_fpsave(r):
    return r[9]

# Accessor for the aligned byte size of the non-GC raw spill and callee-save frame area.
def xa_air_ra_res_raw_bytes(r):
    return r[10]

# Accessor for the aligned total stack frame size (GC header + GC slots + raw area).
def xa_air_ra_res_total_frame_bytes(r):
    return r[11]

# Accessor for the per-`h.arena.exit` list of dead root locations to zero before releasing an arena.
def xa_air_ra_res_scrub_plan(r):
    return r[12]

# Accessor for the resolved per-edge sequentialized move lists for all CFG block arguments.
def xa_air_ra_res_parcopies(r):
    return r[13]

# Accessor for pre/post-instruction constraint fixup, reload, spill, and tied-copy move records.
def xa_air_ra_res_moves(r):
    return r[14]

# Accessor for the RPO block order used to linearize and allocate the function.
def xa_air_ra_res_order(r):
    return r[15]

# Accessor for the `ra-ivinfo` interval and instruction metadata bundle.
def xa_air_ra_res_ivinfo(r):
    return r[16]

# Accessor for the cold-safepoint save plan `((pos (reg save-loc rk) ...) ...)` (ascending positions; nil if none).
def xa_air_ra_res_save_plan(r):
    if (al_len(r) > 17):
        return r[17]
    else:
        return None

# Returns true if a location is a GC-traced stack slot `(gc-slot idx)`.
def xa_air_ra_gc_slot_p(loc):
    return (pairp(loc) and al_eq(head(loc), sym("gc-slot")))

# Returns true if a location is an untraced raw stack slot `(raw-slot idx)`.
def xa_air_ra_raw_slot_p(loc):
    return (pairp(loc) and al_eq(head(loc), sym("raw-slot")))

# Returns true if a location is either a GC stack slot or a raw stack slot.
def xa_air_ra_any_slot_p(loc):
    return al_or(xa_air_ra_gc_slot_p(loc), lambda: xa_air_ra_raw_slot_p(loc))

# Flag-liveness checks:
# pre-inst moves (reload, fixup-in, tied-copy) at ipos: fstart < ipos <= fend
# post-inst moves (spill, fixup-out) at dpos: fstart < dpos < fend
def xa_air_ra_in_flag_pre_p(pos, flag_ranges):
    if (flag_ranges is None):
        return None
    elif al_truthy((lambda fr: (al_bool((head(fr) < pos)) and al_bool((pos <= tail(fr)))))(head(flag_ranges))):
        return True
    else:
        return xa_air_ra_in_flag_pre_p(pos, tail(flag_ranges))

# Checks via linear scan whether a post-instruction move at `pos` lies strictly inside any live condition-flag range.
def xa_air_ra_in_flag_post_p(pos, flag_ranges):
    if (flag_ranges is None):
        return None
    elif al_truthy((lambda fr: (al_bool((head(fr) < pos)) and al_bool((pos < tail(fr)))))(head(flag_ranges))):
        return True
    else:
        return xa_air_ra_in_flag_post_p(pos, tail(flag_ranges))

# Advances a sorted flag-range cursor past ranges that ended strictly before `pos` for amortized-O(1) queries.
def xa_air_ra_advance_fr(pos, frs):
    if (pairp(frs) and (tail(head(frs)) < pos)):
        return xa_air_ra_advance_fr(pos, tail(frs))
    else:
        return frs

# Fast sorted-cursor flag-liveness test (`fstart < pos <= fend`) for pre-instruction moves.
def xa_air_ra_in_flag_pre_sorted_p(pos, frs):
    if (frs is None):
        return None
    else:
        fr = head(frs)
        if (head(fr) >= pos):
            return None
        elif (pos <= tail(fr)):
            return True
        else:
            return xa_air_ra_in_flag_pre_sorted_p(pos, tail(frs))

# Fast sorted-cursor flag-liveness test (`fstart < pos < fend`) for post-instruction moves.
def xa_air_ra_in_flag_post_sorted_p(pos, frs):
    if (frs is None):
        return None
    else:
        fr = head(frs)
        if (head(fr) >= pos):
            return None
        elif (pos < tail(fr)):
            return True
        else:
            return xa_air_ra_in_flag_post_sorted_p(pos, tail(frs))

# Build compact clobber structure: (vec target call-sp-vec explicit-clob-map)
# Calls and default safepoints (safepoints without explicit clobbers) share one sorted vector
# for all scratch+fp regs instead of duplicating & sorting 24+ times per function.
def xa_air_ra_clob_add_regs(regs, pos, cmap):
    if (regs is None):
        return cmap
    else:
        r = head(regs)
        cur = cmap.get(r)
        return xa_air_ra_clob_add_regs(tail(regs), pos, map_put(cmap, r, cons(pos, cur)))

# Records instruction-specific clobber lists and tracks which positions supplied explicit clobbers.
def xa_air_ra_clob_add_explicit(clob_list, tgt_all, all_ptr, all_pos, cmap, pos_m):
    if (clob_list is None):
        return [cmap, pos_m, reverse(all_pos)]
    else:
        it = head(clob_list)
        pos = head(it)
        regs = tail(it)
        if ((not (all_ptr is None)) and al_eq(regs, all_ptr)):
            return xa_air_ra_clob_add_explicit(tail(clob_list), tgt_all, all_ptr, cons(pos, all_pos), cmap, map_put(pos_m, pos, True))
        elif al_equal(regs, tgt_all):
            return xa_air_ra_clob_add_explicit(tail(clob_list), tgt_all, regs, cons(pos, all_pos), cmap, map_put(pos_m, pos, True))
        else:
            return xa_air_ra_clob_add_explicit(tail(clob_list), tgt_all, all_ptr, all_pos, xa_air_ra_clob_add_regs(regs, pos, cmap), map_put(pos_m, pos, True))

# Applies default caller-saved clobbers at safepoints that did not declare an explicit clobber list.
def xa_air_ra_clob_filter_sps(sps, explicit_pos_m, acc):
    if (sps is None):
        return reverse(acc)
    else:
        p = head(sps)
        if (p in explicit_pos_m):
            return xa_air_ra_clob_filter_sps(tail(sps), explicit_pos_m, acc)
        else:
            return xa_air_ra_clob_filter_sps(tail(sps), explicit_pos_m, cons(p, acc))

# Checks whether an integer list is already strictly ascending after `prev`.
def xa_air_ra_strict_asc_loop(xs, prev):
    if (xs is None):
        return True
    elif (head(xs) <= prev):
        return None
    else:
        return xa_air_ra_strict_asc_loop(tail(xs), head(xs))

# Normalizes an integer list into a strictly ascending sorted set, returning it unchanged when already canonical.
def xa_air_ra_ensure_iset(xs):
    if (xs is None):
        return None
    elif (tail(xs) is None):
        return xs
    elif al_truthy(xa_air_ra_strict_asc_loop(tail(xs), head(xs))):
        return xs
    else:
        return xa_air_ra_iset_from_list(xs)

# Sorts, deduplicates, and converts each register's clobber positions into a binary-searchable vector.
def xa_air_ra_clob_finalize_regs(regs, cmap, out):
    if (regs is None):
        return out
    else:
        r = head(regs)
        h = cmap.get(r)
        if (h is None):
            return xa_air_ra_clob_finalize_regs(tail(regs), cmap, out)
        else:
            sorted = xa_air_ra_iset_from_list(h)
            return xa_air_ra_clob_finalize_regs(tail(regs), cmap, map_put(out, r, xa_air_list_to_vec(sorted)))

# Builds the per-physical-register sorted clobber position table from calls, safepoints, and explicit clobbers.
def xa_air_ra_build_clob_map(target, safepoints, calls, clob_list):
    has_exp = al_bool((not (clob_list is None)))
    tgt_all = xa_air_ra_tgt_all_caller(target)
    er = (
        xa_air_ra_clob_add_explicit(clob_list, tgt_all, None, None, {}, {})
        if al_truthy(has_exp)
        else [{}, {}, None]
    )
    exp_raw = nth(0, er)
    exp_pos_m = nth(1, er)
    all_pos = nth(2, er)
    def_sps = (xa_air_ra_clob_filter_sps(safepoints, exp_pos_m, None) if al_truthy(has_exp) else safepoints)
    csp0 = xa_air_ra_iset_union(xa_air_ra_ensure_iset(calls), xa_air_ra_ensure_iset(def_sps))
    csp_list = (csp0 if (all_pos is None) else xa_air_ra_iset_union(csp0, xa_air_ra_ensure_iset(all_pos)))
    csp_vec = (None if (csp_list is None) else xa_air_list_to_vec(csp_list))
    exp_out = (
        {}
        if al_num_eq(al_len(exp_raw), 0)
        else xa_air_ra_clob_finalize_regs(map_keys(exp_raw), exp_raw, {})
    )
    return [target, csp_vec, exp_out]

# Groups soft fixed-operand uses `(reg pos . vid)` (latest first) into `reg -> ((pos . vid) ...)` lists in ascending
# position order.
def xa_air_ra_soft_group(evs, m):
    if (evs is None):
        return m
    else:
        ev = head(evs)
        r = head(ev)
        return xa_air_ra_soft_group(tail(evs), map_put(m, r, cons(tail(ev), m.get(r))))

# Extends a clobber structure with the soft fixed-operand map built from the interval walk's soft uses `soft-l`
# (element 3; unchanged when there is none).
def xa_air_ra_clob_map_with_soft(clob_map, soft_l):
    if (soft_l is None):
        return clob_map
    else:
        return [clob_map[0], clob_map[1], clob_map[2], xa_air_ra_soft_group(soft_l, {})]

# Tests via binary search whether physical register `preg` is clobbered strictly inside live interval `(s, e)`.
def xa_air_ra_reg_clobbered_p(preg, s, e, clob_map):
    if (s < 0):
        return None
    else:
        tgt = clob_map[0]
        csp_v = clob_map[1]
        exp_m = clob_map[2]
        if ((not (csp_v is None)) and
            (al_truthy(xa_air_ra_tgt_is_scratch_p(tgt, preg)) or
                al_truthy(xa_air_ra_tgt_is_fp_p(tgt, preg))) and
            al_truthy(xa_air_ra_vec_any_between_p(csp_v, s, e))):
            return True
        elif al_num_eq(al_len(exp_m), 0):
            return None
        else:
            v = exp_m.get(preg)
            if (v is None):
                return None
            else:
                return xa_air_ra_vec_any_between_p(v, s, e)

# Walks crossed positions `ps`: a call or default safepoint (in `csp-v`) clobbers every scratch/FP register (`all-p`),
# an explicit clobber list only the registers indexed in `ev`.
def xa_air_ra_reg_clobbered_at_loop(ps, all_p, csp_v, ev):
    if (ps is None):
        return None
    elif (al_truthy(all_p) and al_truthy(xa_air_ra_vec_has_p(csp_v, head(ps)))):
        return True
    elif ((not (ev is None)) and al_truthy(xa_air_ra_vec_has_p(ev, head(ps)))):
        return True
    else:
        return xa_air_ra_reg_clobbered_at_loop(tail(ps), all_p, csp_v, ev)

# True when physical register `preg` is clobbered at any of the positions in `ps`.
def xa_air_ra_reg_clobbered_at_p(preg, ps, clob_map):
    if (ps is None):
        return None
    else:
        tgt = clob_map[0]
        csp_v = clob_map[1]
        exp_m = clob_map[2]
        all_p = (
            al_or(xa_air_ra_tgt_is_scratch_p(tgt, preg), lambda: xa_air_ra_tgt_is_fp_p(tgt, preg))
            if (not (csp_v is None))
            else None
        )
        return xa_air_ra_reg_clobbered_at_loop(ps, all_p, csp_v, (None if al_num_eq(al_len(exp_m), 0) else exp_m.get(preg)))

# True when `preg` is clobbered by an instruction interval `iv` is live across: its hole-aware crossed positions when
# known, else any clobber strictly inside its linear span.
def xa_air_ra_iv_clobbered_p(preg, iv, clob_map):
    xp = xa_air_ra_iv_xp(iv)
    if al_eq(xp, sym("span")):
        return xa_air_ra_reg_clobbered_p(preg, iv[2], iv[3], clob_map)
    else:
        return xa_air_ra_reg_clobbered_at_p(preg, xp, clob_map)

# True when two ascending closed range lists `((lo . hi) ...)` share a position.
def xa_air_ra_ranges_meet_p(a, b):
    if ((a is None) or (b is None)):
        return None
    elif (tail(head(a)) < head(head(b))):
        return xa_air_ra_ranges_meet_p(tail(a), b)
    elif (tail(head(b)) < head(head(a))):
        return xa_air_ra_ranges_meet_p(a, tail(b))
    else:
        return True

# True when ascending range list `a` intersects single closed range `[lo, hi]`.
def xa_air_ra_ranges_meet1_p(a, lo, hi):
    if (a is None):
        return None
    elif (tail(head(a)) < lo):
        return xa_air_ra_ranges_meet1_p(tail(a), lo, hi)
    elif (head(head(a)) <= hi):
        return True
    else:
        return None

# Fast-path occupancy fit check for a single closed range `[lo, hi]`.
def xa_air_ra_lx_fits1_p(occ, lo, hi):
    if (occ is None):
        return True
    else:
        e0 = head(occ)
        oend = head(e0)
        if (oend < lo):
            return xa_air_ra_lx_fits1_p(tail(occ), lo, hi)
        else:
            ors = head(tail(e0))
            if (tail(ors) is None):
                if (head(head(ors)) <= hi):
                    return None
                else:
                    return xa_air_ra_lx_fits1_p(tail(occ), lo, hi)
            elif al_truthy(xa_air_ra_ranges_meet1_p(ors, lo, hi)):
                return None
            else:
                return xa_air_ra_lx_fits1_p(tail(occ), lo, hi)

# True when no unexpired occupant in `occ` has a live range meeting the ranges `rs` of an interval starting at `s`.
def xa_air_ra_lx_fits_p(occ, rs, s):
    if (occ is None):
        return True
    elif (pairp(rs) and (tail(rs) is None)):
        return xa_air_ra_lx_fits1_p(occ, head(head(rs)), tail(head(rs)))
    elif ((head(head(occ)) >= s) and al_truthy(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs))):
        return None
    else:
        return xa_air_ra_lx_fits_p(tail(occ), rs, s)

# True when every unexpired occupant of `occ` whose ranges meet `rs` belongs to copy class `cls` (it holds the same bits).
def xa_air_ra_lx_fits_class_p(occ, rs, s, cls):
    if (occ is None):
        return True
    elif ((head(head(occ)) >= s) and
        (not al_num_eq(xa_air_ra_iv_class(tail(tail(head(occ)))), cls)) and
        al_truthy(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs))):
        return None
    else:
        return xa_air_ra_lx_fits_class_p(tail(occ), rs, s, cls)

# True when pure copy `iv` may take its source's register (occupancy `occ`): it crosses no call, safepoint, or cold
# safepoint (explicit arithmetic clobbers are excluded by `cm` at the caller) and conflicts only with its copy class.
def xa_air_ra_lx_copy_fits_p(occ, iv, rs, s):
    r = xa_air_ra_iv_croot(iv)
    return (
        (
            (
                xa_air_ra_lx_fits_class_p(occ, rs, s, r)
                if (not al_eq(xa_air_ra_iv_xp(iv), sym("csp")))
                else None
            )
            if (iv[4] is None)
            else None
        )
        if (not (r is None))
        else None
    )

# Unexpired occupants (span end at or after `s`) of an occupancy list (reversed).
def xa_air_ra_occ_live(occ, s, acc):
    if (occ is None):
        return acc
    elif (head(head(occ)) < s):
        return xa_air_ra_occ_live(tail(occ), s, acc)
    elif ((acc is None) and (tail(occ) is None)):
        return occ
    else:
        return xa_air_ra_occ_live(tail(occ), s, cons(head(occ), acc))

# Returns nil for no conflict, the only conflicting occupancy record, or 'many. Eviction can never
# take a second conflicting occupant, so stop there instead of materializing and traversing a list.
# local
def xa_air_ra_lx_conflict(occ, rs, s, first):
    if (occ is None):
        return first
    elif ((head(head(occ)) >= s) and al_truthy(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs))):
        if (first is None):
            return xa_air_ra_lx_conflict(tail(occ), rs, s, head(occ))
        else:
            return sym("many")
    else:
        return xa_air_ra_lx_conflict(tail(occ), rs, s, first)

# Occupancy list without the entry `ent` (identity), reversed.
def xa_air_ra_occ_drop(occ, ent, acc):
    if (occ is None):
        return acc
    elif al_eq(head(occ), ent):
        return xa_air_ra_occ_drop(tail(occ), ent, acc)
    else:
        return xa_air_ra_occ_drop(tail(occ), ent, cons(head(occ), acc))

# True when an ascending `(pos . vid)` list holds a position strictly inside a range of `rs` that belongs to another vreg.
def xa_air_ra_soft_hit_p(ps, vid, rs):
    if ((ps is None) or (rs is None)):
        return None
    elif (tail(head(rs)) <= head(head(ps))):
        return xa_air_ra_soft_hit_p(ps, vid, tail(rs))
    elif (head(head(rs)) >= head(head(ps))):
        return xa_air_ra_soft_hit_p(tail(ps), vid, rs)
    elif al_num_eq(tail(head(ps)), vid):
        return xa_air_ra_soft_hit_p(tail(ps), vid, rs)
    else:
        return True

# First register of index list `cands` that interval `vid` (ranges `rs`, start `s`, clobber mask `cm`) fits in and is
# unclobbered at, skipping soft fixed-operand clobbers (a variable shift count in rcx: the backend saves and restores
# that register around the instruction) when `softv` (index -> ascending `(pos . vid)` list) is given; -1 if none.
def xa_air_ra_lx_free_pass(cands, active, rs, s, cm, softv, vid):
    if (cands is None):
        return -1
    else:
        i = head(cands)
        if (al_num_eq((cm & al_wrap((1 << (i & 63)))), 0) and
            al_truthy((
                lambda occ:
                    (True if (occ is None) else xa_air_ra_lx_fits_p(occ, rs, s))
            )(al_vec_ref(active, i))) and
            ((softv is None) or
                al_truthy((
                    lambda ps:
                        (al_bool((ps is None)) or al_bool((not al_truthy(xa_air_ra_soft_hit_p(ps, vid, rs)))))
                )(al_vec_ref(softv, i))))):
            return i
        else:
            return xa_air_ra_lx_free_pass(tail(cands), active, rs, s, cm, softv, vid)

# Free candidate register index for an interval, preferring one without soft fixed-operand clobbers; -1 if none.
def xa_air_ra_lx_pick_free(cands, active, rs, s, cm, softv, vid):
    if (softv is None):
        return xa_air_ra_lx_free_pass(cands, active, rs, s, cm, None, vid)
    else:
        i = xa_air_ra_lx_free_pass(cands, active, rs, s, cm, softv, vid)
        if (i < 0):
            return xa_air_ra_lx_free_pass(cands, active, rs, s, cm, None, vid)
        else:
            return i

# Lazy-deletion expiration for a hole-aware spill bank `#(act free nx end-m occ-m arid-m)`: moves slots whose
# current `end-m` ended strictly before `s` to `free` (marking `end-m = -2` and clearing `occ-m`/`arid-m`).
# local
def xa_air_ra_sb_expire(act, free, nx: int, end_m, occ_m, arid_m, s: int):
    if ((act is None) or (xa_air_ra_heap_min_key(act) >= s)):
        return [act, free, nx, end_m, occ_m, arid_m]
    else:
        k = xa_air_ra_heap_min_key(act)
        slot = xa_air_ra_heap_min_val(act)
        act1 = xa_air_ra_heap_pop(act)
        cur = end_m.get(slot)
        if (numberp(cur) and al_num_eq(cur, k)):
            return xa_air_ra_sb_expire(act1, xa_air_ra_heap_push(free, slot, slot), nx, map_put(end_m, slot, -2), map_del(occ_m, slot), map_del(arid_m, slot), s)
        else:
            return xa_air_ra_sb_expire(act1, free, nx, end_m, occ_m, arid_m, s)

# Pops the lowest-index still-free (`end-m == -2`) slot from `free`, skipping entries already taken by coalescing.
# local
def xa_air_ra_sb_pop_free(free, end_m):
    if (free is None):
        return cons(-1, None)
    else:
        slot = xa_air_ra_heap_min_val(free)
        f1 = xa_air_ra_heap_pop(free)
        if al_equal(end_m.get(slot), -2):
            return cons(slot, f1)
        else:
            return xa_air_ra_sb_pop_free(f1, end_m)

# Commits spilled interval `iv` (ranges `rs`, `[s, e]`, arena-born `arid-p`) into `slot` of bank `bk`; returns `(slot . bk1)`.
# local
def xa_air_ra_sb_commit(bk, slot: int, iv, rs, s: int, e: int, arid_p):
    act = bk[0]
    free = bk[1]
    nx = bk[2]
    end_m = bk[3]
    occ_m = bk[4]
    arid_m = bk[5]
    oe0 = end_m.get(slot)
    oe = (oe0 if numberp(oe0) else -2)
    ne = (e if (al_num_eq(oe, -2) or (e > oe)) else oe)
    act1 = (xa_air_ra_heap_push(act, ne, slot) if (al_num_eq(oe, -2) or (ne > oe)) else act)
    occ0 = (None if (al_num_eq(oe, -2) or (s < 0)) else xa_air_ra_occ_live(occ_m.get(slot), s, None))
    occ1 = (occ_m if (s < 0) else map_put(occ_m, slot, cons(cons(e, cons(rs, iv)), occ0)))
    return cons(
        slot,
        [
            act1,
            free,
            (al_wrap((slot + 1)) if (slot >= nx) else nx),
            map_put(end_m, slot, ne),
            occ1,
            (map_put(arid_m, slot, True) if al_truthy(arid_p) else arid_m)
        ]
    )

# Finds an already-assigned same-bank spill slot among edge-copy partners `ps` whose ranges do not meet `rs`, or -1.
# local
def xa_air_ra_sb_partner(ps, locs, gc_p, rs, s: int, end_m, occ_m, arid_m) -> int:
    if (ps is None):
        return -1
    else:
        pl = locs.get(head(ps))
        same = (xa_air_ra_gc_slot_p(pl) if al_truthy(gc_p) else xa_air_ra_raw_slot_p(pl))
        slot = (nth(1, pl) if al_truthy(same) else -1)
        oe = (end_m.get(slot) if (slot >= 0) else None)
        ok = (
            (
                True
                if al_equal(oe, -2)
                else (
                    (xa_air_ra_lx_fits_p(occ_m.get(slot), rs, s) if (not (slot in arid_m)) else None)
                    if al_truthy(gc_p)
                    else None
                )
            )
            if (slot >= 0)
            else None
        )
        if al_truthy(ok):
            return slot
        else:
            return xa_air_ra_sb_partner(tail(ps), locs, gc_p, rs, s, end_m, occ_m, arid_m)

# Scans active GC slots `[i, lim)` for a dead-interval lifetime-hole fit (disjoint ranges), or -1.
# local
def xa_air_ra_sb_hole(i: int, lim: int, gc_p, rs, s: int, occ_m, arid_m) -> int:
    if ((not al_truthy(gc_p)) or (i >= lim)):
        return -1
    elif ((not (i in arid_m)) and al_truthy(xa_air_ra_lx_fits_p(occ_m.get(i), rs, s))):
        return i
    else:
        return xa_air_ra_sb_hole(al_wrap((i + 1)), lim, gc_p, rs, s, occ_m, arid_m)

# Allocates a same-bank spill slot: optional partner coalescing, expired-slot reuse, optional bounded hole reuse, or fresh.
# local
def xa_air_ra_sb_alloc(bk, iv, rs, s: int, e: int, gc_p, locs, hole_ok):
    arid_p = ((al_bool((al_len(iv) > 8)) and al_bool((not (iv[8] is None)))) if al_truthy(gc_p) else None)
    bk1 = xa_air_ra_sb_expire(bk[0], bk[1], bk[2], bk[3], bk[4], bk[5], s)
    nx = bk1[2]
    end_m = bk1[3]
    occ_m = bk1[4]
    arid_m = bk1[5]
    p0 = (
        -1
        if ((not al_truthy(hole_ok)) or (s < 0) or al_truthy(arid_p))
        else xa_air_ra_sb_partner(xa_air_ra_iv_ein(iv), locs, gc_p, rs, s, end_m, occ_m, arid_m)
    )
    ps = (
        p0
        if ((not al_truthy(hole_ok)) or (p0 >= 0) or (s < 0) or al_truthy(arid_p))
        else xa_air_ra_sb_partner(xa_air_ra_iv_eout(iv), locs, gc_p, rs, s, end_m, occ_m, arid_m)
    )
    if (ps >= 0):
        return xa_air_ra_sb_commit(bk1, ps, iv, rs, s, e, arid_p)
    else:
        pf = xa_air_ra_sb_pop_free(bk1[1], end_m)
        fs = head(pf)
        bk2 = [bk1[0], tail(pf), nx, end_m, occ_m, arid_m]
        if (fs >= 0):
            return xa_air_ra_sb_commit(bk2, fs, iv, rs, s, e, arid_p)
        else:
            hs = (
                -1
                if ((not al_truthy(hole_ok)) or (s < 0) or al_truthy(arid_p) or (nx <= 0))
                else xa_air_ra_sb_hole(0, xa_air_ra_min2(nx, 32), gc_p, rs, s, occ_m, arid_m)
            )
            return xa_air_ra_sb_commit(bk2, (hs if (hs >= 0) else nx), iv, rs, s, e, arid_p)

# Copy-class spill-bank key `(cls . bank)` for non-SIMD spilled intervals that may safely share one stack slot
# (unconditionally skips intervals crossing any safepoint or `'csp` to satisfy `xa-air-ra-chk-coloc` in both GC
# and `nogc` functions, and separates `'gc`/`'raw` banks when `allow-gc-p` is set).
# local
def xa_air_ra_spill_cc_key(iv, allow_gc_p):
    rk = xa_air_ra_rep_kind(iv[1])
    if (al_eq(rk, sym("simd")) or (al_len(iv) < 6)):
        return None
    elif (al_truthy(iv[4]) or al_eq(xa_air_ra_iv_xp(iv), sym("csp"))):
        return None
    else:
        return cons(
            xa_air_ra_iv_class(iv),
            (sym("gc") if (al_truthy(allow_gc_p) and al_eq(rk, sym("val"))) else sym("raw"))
        )

# Precompute `(max-end . multi-p)` per `(cls . bank)` so multi-member copy classes reserve their full `[s, e_cls]`
# span while single-member intervals keep their exact hole-aware live ranges for dead-interval slot reuse.
# local
def xa_air_ra_spill_cc_ends(ivs, allow_gc_p, acc):
    if (ivs is None):
        return acc
    else:
        iv = head(ivs)
        k = xa_air_ra_spill_cc_key(iv, allow_gc_p)
        e = iv[3]
        cur = (None if (k is None) else acc.get(k))
        return xa_air_ra_spill_cc_ends(tail(ivs), allow_gc_p, (acc if (k is None) else (map_put(acc, k, cons(e, None)) if (cur is None) else map_put(acc, k, cons((e if (e > head(cur)) else head(cur)), True)))))

# Pack spill homes by strictly separated GC/raw banks with optional partner/hole reuse, expired reuse, and copy-class sharing.
def xa_air_ra_pack_spill_slots(ivs, allow_gc_p, locs, gbk, rbk, sizes, cends, cslots, hole_ok):
    if (ivs is None):
        return [locs, gbk[2], rbk[2], sizes]
    else:
        iv = head(ivs)
        vid = iv[0]
        rk = xa_air_ra_rep_kind(iv[1])
        s = iv[2]
        ck0 = xa_air_ra_spill_cc_key(iv, allow_gc_p)
        ce = (None if (ck0 is None) else cends.get(ck0))
        ck = (ck0 if (pairp(ce) and al_truthy(tail(ce))) else None)
        hit = (None if (ck is None) else cslots.get(ck))
        if (not (hit is None)):
            return xa_air_ra_pack_spill_slots(tail(ivs), allow_gc_p, map_put(locs, vid, hit), gbk, rbk, sizes, cends, cslots, hole_ok)
        else:
            e0 = iv[3]
            e = (e0 if (ck is None) else head(ce))
            rs = (xa_air_ra_iv_ranges(iv) if (ck is None) else [cons(s, e)])
            if (al_truthy(allow_gc_p) and al_eq(rk, sym("val"))):
                a = xa_air_ra_sb_alloc(gbk, iv, rs, s, e, True, locs, hole_ok)
                loc = [sym("gc-slot"), head(a)]
                return xa_air_ra_pack_spill_slots(tail(ivs), allow_gc_p, map_put(locs, vid, loc), tail(a), rbk, sizes, cends, (cslots if (ck is None) else map_put(cslots, ck, loc)), hole_ok)
            else:
                a = xa_air_ra_sb_alloc(rbk, iv, rs, s, e, None, locs, hole_ok)
                slot = head(a)
                loc = [sym("raw-slot"), slot]
                return xa_air_ra_pack_spill_slots(tail(ivs), allow_gc_p, map_put(locs, vid, loc), gbk, tail(a), (map_put(sizes, slot, 16) if al_eq(rk, sym("simd")) else sizes), cends, (cslots if (ck is None) else map_put(cslots, ck, loc)), hole_ok)

# Build the final spill map with optional hole/partner reuse (`hole-ok = nil` on AArch64 to preserve `[A-CSP]` anchor proofs).
def xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, hole_ok):
    spills = st[2]
    locs = st[0]
    if (spills is None):
        return [locs, 0, 0, {}]
    else:
        sorted = xa_air_ra_sort(spills, sym("iv-start"))
        cends = xa_air_ra_spill_cc_ends(sorted, allow_gc_p, {})
        ebk = [None, None, 0, {}, {}, {}]
        return xa_air_ra_pack_spill_slots(sorted, allow_gc_p, locs, ebk, ebk, {}, cends, {}, hole_ok)

# Build the final spill map with hole/partner reuse enabled (default x86-64/Wasm32 and selftests).
def xa_air_ra_lx_spill_homes(st, allow_gc_p):
    return xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, True)

# Unit selftest for hole-aware GC spill reuse, GC/raw isolation, copy-class hull guard, cold eviction, and bucket verifier.
def xa_air_ra_spill_reuse_selftest():
    h0 = [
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
        [cons(0, 10), cons(40, 50)],
        None
    ]
    h1 = [1, "val", 15, 30, None, None, None, None, None, None, None, None, None, None, [cons(15, 30)], None]
    h2 = [2, "i64", 15, 30, None, None, None, None, None, None, None, None, None, None, [cons(15, 30)], None]
    r1 = xa_air_ra_lx_spill_homes([{}, None, [h0, h1, h2], None, 0], True)
    c1 = [1, "val", 20, 30, None, None, None, None, None, None, None, None, None, None, [cons(20, 30)], 0]
    c2 = [2, "val", 15, 35, None, None, None, None, None, None, None, None, None, None, [cons(15, 35)], None]
    r2 = xa_air_ra_lx_spill_homes([{}, None, [h0, c1, c2], None, 0], True)
    wm90 = map_put({}, 0, 90)
    wm100 = map_put({}, 0, 100)
    e_sh = cons(29, cons([cons(10, 29)], [0, "i64", 10, 29, None]))
    e_lg = cons(209, cons([cons(10, 209)], [0, "i64", 10, 209, None]))
    e_ptr = cons(29, cons([cons(10, 29)], [0, "ptr", 10, 29, None]))
    d_sh = xa_air_ra_evict_one_w(e_sh, 10, 500, 200, 1000, 200, wm90)
    d_lg = xa_air_ra_evict_one_w(e_lg, 10, 500, 200, 1000, 200, wm90)
    d_no = xa_air_ra_evict_one_w(e_sh, 10, 500, 200, 1000, 200, wm100)
    d_pt = xa_air_ra_evict_one_w(e_ptr, 10, 500, 200, 1000, 200, wm90)
    ov = [3, "i64", 35, 45, None, None, None, None, None, None, None, None, None, None, [cons(35, 45)], None]
    tc = [4, "i64", 50, 60, None, None, None, None, None, None, None, None, None, None, [cons(50, 60)], None]
    return [
        (
            al_bool(al_num_eq(r1[1], 1)) and
            (
                al_bool(al_num_eq(r1[2], 1)) and
                (
                    al_equal(r1[0].get(0), [sym("gc-slot"), 0]) and
                    (al_equal(r1[0].get(1), [sym("gc-slot"), 0]) and al_equal(r1[0].get(2), [sym("raw-slot"), 0]))
                )
            )
        ),
        (
            al_bool(al_num_eq(r2[1], 2)) and
            (
                al_bool(al_num_eq(r2[2], 0)) and
                (
                    al_equal(r2[0].get(0), [sym("gc-slot"), 0]) and
                    (al_equal(r2[0].get(1), [sym("gc-slot"), 0]) and al_equal(r2[0].get(2), [sym("gc-slot"), 1]))
                )
            )
        ),
        (
            al_bool((d_lg > 0)) and
            (
                al_bool((d_sh > d_lg)) and
                (
                    al_bool(al_num_eq(d_no, -1)) and
                    (
                        al_bool(al_num_eq(d_pt, -1)) and
                        (
                            al_bool((xa_air_ra_chk_bucket_sorted([h0, h1], None, [sym("raw-slot"), 0], {}, None, None) is None)) and
                            (
                                pairp(xa_air_ra_chk_bucket_sorted([h0, ov], None, [sym("raw-slot"), 0], {}, None, None)) and
                                (
                                    pairp(xa_air_ra_chk_bucket_sorted([h0, tc], None, [sym("raw-slot"), 0], {}, None, None)) and
                                    al_bool((xa_air_ra_chk_bucket_sorted(
                                        [h0, tc],
                                        None,
                                        [sym("raw-slot"), 0],
                                        map_put({}, cons(4, 0), True),
                                        None,
                                        None
                                    ) is None))
                                )
                            )
                        )
                    )
                )
            )
        )
    ]

# Adds `delta` to `vid`'s accumulated spill weight in `wm`.
def xa_air_ra_w_add(vid, delta, wm):
    cur = wm.get(vid)
    return map_put(wm, vid, (delta if (cur is None) else al_wrap((cur + delta))))

# Adds `delta` spill weight for every operand vreg in `opnds`.
def xa_air_ra_w_opnds(opnds, delta, wm):
    if (opnds is None):
        return wm
    else:
        return xa_air_ra_w_opnds(tail(opnds), delta, xa_air_ra_w_add(head(opnds)[1], delta, wm))

# Adds `delta` spill weight for every vreg ID in `vids`.
def xa_air_ra_w_vids(vids, delta, wm):
    if (vids is None):
        return wm
    else:
        return xa_air_ra_w_vids(tail(vids), delta, xa_air_ra_w_add(head(vids), delta, wm))

# Adds `delta` spill weight for source and destination vregs of edge-copy pairs; a self-copy (a loop-invariant value
# passed back unchanged) emits no move and adds nothing.
def xa_air_ra_w_ec_pairs(pairs, delta, wm):
    if (pairs is None):
        return wm
    else:
        p = head(pairs)
        return xa_air_ra_w_ec_pairs(tail(pairs), delta, (
            wm
            if al_num_eq(head(p), tail(p))
            else xa_air_ra_w_add(head(p), delta, xa_air_ra_w_add(tail(p), delta, wm))
        ))

# Adds `delta` spill weight across all outgoing edge copies of a block.
def xa_air_ra_w_ecs(ecs, delta, wm):
    if (ecs is None):
        return wm
    else:
        return xa_air_ra_w_ecs(tail(ecs), delta, xa_air_ra_w_ec_pairs(nth(1, head(ecs)), delta, wm))

# Accumulates per-vreg spill weights across one block's MIR instructions.
def xa_air_ra_w_insts(minsts, i, n, bw, wm):
    if (i >= n):
        return wm
    else:
        mi = al_vec_ref(minsts, i)
        __th_1 = wm
        __th_2 = xa_air_ra_w_opnds(mi[1], bw, __th_1)
        __th_3 = xa_air_ra_w_opnds(mi[2], bw, __th_2)
        return xa_air_ra_w_insts(minsts, al_wrap((i + 1)), n, bw, __th_3)

# Spill weight of one operand of block `bid` (natural-loop depths `dv`, nil without loops): 1 in a cold block, else
# 10^(min(d, 4) + 1) at depth d, so a reload or store inside a loop costs ten times one outside it.
def xa_air_ra_w_blk_bw(blk, bid, dv):
    if al_truthy(blk[2]):
        return 1
    else:
        d = (0 if (dv is None) else al_vec_ref(dv, bid))
        if (d <= 0):
            return 10
        elif al_num_eq(d, 1):
            return 100
        elif al_num_eq(d, 2):
            return 1000
        elif al_num_eq(d, 3):
            return 10000
        else:
            return 100000

# Accumulates loop-depth-weighted spill costs for all vregs across `order`: every operand, block parameter (its
# incoming move) and edge-copy end costs its block's weight.
def xa_air_ra_w_blks(ord, blks, dv, wm):
    if (ord is None):
        return wm
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        bw = xa_air_ra_w_blk_bw(blk, bid, dv)
        minsts = blk[4]
        __th_1 = wm
        __th_2 = xa_air_ra_w_vids(blk[3], (al_wrap((bw * 4)) if (bw >= 100) else bw), __th_1)
        __th_3 = xa_air_ra_w_insts(minsts, 0, al_len(minsts), bw, __th_2)
        __th_4 = xa_air_ra_w_ecs(blk[6], bw, __th_3)
        return xa_air_ra_w_blks(tail(ord), blks, dv, __th_4)

# Dense twin of xa-air-ra-w-add on a unique vid-indexed weight vector, updated in place.
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_add(vid, delta, wm: list[int]) -> list[int]:
    if (numberp(vid) and (vid >= 0) and (vid < al_len(wm))):
        return i64_vec_set(wm, vid, al_wrap((al_vec_ref(wm, vid) + delta)))
    else:
        return wm

# Dense twin of xa-air-ra-w-opnds (operand vids read in place, each added as xa-air-ra-wv-add does).
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_opnds(opnds, delta, wm: list[int]) -> list[int]:
    if (opnds is None):
        return wm
    else:
        vid = head(opnds)[1]
        return xa_air_ra_wv_opnds(tail(opnds), delta, (
            i64_vec_set(wm, vid, al_wrap((al_vec_ref(wm, vid) + delta)))
            if (numberp(vid) and (vid >= 0) and (vid < al_len(wm)))
            else wm
        ))

# Dense twin of xa-air-ra-w-vids.
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_vids(vids, delta, wm: list[int]) -> list[int]:
    if (vids is None):
        return wm
    else:
        return xa_air_ra_wv_vids(tail(vids), delta, xa_air_ra_wv_add(head(vids), delta, wm))

# Dense twin of xa-air-ra-w-ec-pairs (self-copies add nothing).
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_ec_pairs(pairs, delta, wm: list[int]) -> list[int]:
    if (pairs is None):
        return wm
    else:
        p = head(pairs)
        return xa_air_ra_wv_ec_pairs(tail(pairs), delta, (
            wm
            if al_num_eq(head(p), tail(p))
            else xa_air_ra_wv_add(head(p), delta, xa_air_ra_wv_add(tail(p), delta, wm))
        ))

# Dense twin of xa-air-ra-w-ecs.
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_ecs(ecs, delta, wm: list[int]) -> list[int]:
    if (ecs is None):
        return wm
    else:
        return xa_air_ra_wv_ecs(tail(ecs), delta, xa_air_ra_wv_ec_pairs(nth(1, head(ecs)), delta, wm))

# Dense twin of xa-air-ra-w-insts (uses and defs of each MIR instruction).
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_insts(minsts, i, n, bw, wm: list[int]) -> list[int]:
    if (i >= n):
        return wm
    else:
        mi = al_vec_ref(minsts, i)
        return xa_air_ra_wv_insts(minsts, al_wrap((i + 1)), n, bw, xa_air_ra_wv_opnds(mi[2], bw, xa_air_ra_wv_opnds(mi[1], bw, wm)))

# Dense twin of xa-air-ra-w-blks: the same sums (accumulation order is irrelevant) without a map update per operand.
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_blks(ord, blks, dv, wm: list[int]) -> list[int]:
    if (ord is None):
        return wm
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        bw = xa_air_ra_w_blk_bw(blk, bid, dv)
        minsts = blk[4]
        return xa_air_ra_wv_blks(tail(ord), blks, dv, xa_air_ra_wv_ecs(blk[6], bw, xa_air_ra_wv_insts(minsts, 0, al_len(minsts), bw, xa_air_ra_wv_vids(blk[3], (al_wrap((bw * 4)) if (bw >= 100) else bw), wm))))

# Dense weight-vector length (one past the largest vreg id), or -1 when an id is not a non-negative fixnum or the ids
# are too sparse to index densely (the map-based weights then apply).
def xa_air_ra_w_dense_len(vregs, i, n, hi):
    if (i >= n):
        if (hi > al_wrap((al_wrap((4 * n)) + 1024))):
            return -1
        else:
            return hi
    else:
        vid = (al_vec_ref(vregs, i))[0]
        if (numberp(vid) and (vid >= 0)):
            return xa_air_ra_w_dense_len(vregs, al_wrap((i + 1)), n, (al_wrap((vid + 1)) if (vid >= hi) else hi))
        else:
            return -1

# Computes per-vreg loop-depth-weighted spill costs (dense vector when vid range allows, else map).
def xa_air_ra_compute_weights(order, blks, vregs):
    return xa_air_ra_compute_weights_impl(order, blks, vregs, None)

# Target-aware spill weights (adds x86-64 cheap pure-immediate `l.add` constant decay on x86-64).
def xa_air_ra_compute_weights_tgt(order, blks, vregs, target):
    return xa_air_ra_compute_weights_impl(order, blks, vregs, target)

# Downweight 1-bit `pwf_` writability flags (`bw/8`, min 1) so cold-guard flags spill before hot arithmetic / LUTs.
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_depri_pwf(vregs, i: int, n: int, wm: list[int]) -> list[int]:
    if (i >= n):
        return wm
    else:
        vr = al_vec_ref(vregs, i)
        vid = vr[0]
        nm = vr[1]
        return xa_air_ra_wv_depri_pwf(vregs, al_wrap((i + 1)), n, (
            (
                lambda cur:
                    i64_vec_set(wm, vid, ((cur >> 3) if (cur > 8) else (1 if (cur > 0) else 0)))
            )(al_vec_ref(wm, vid))
            if (stringp(nm) and
                (al_len(nm) >= 4) and
                al_truthy(string_eq_at(nm, 0, "pwf_")) and
                numberp(vid) and
                (vid >= 0) and
                (vid < al_len(wm)))
            else wm
        ))

# Reads the accumulated spill weight for `vid` from a dense weight vector or map, defaulting to 0 when no weight
# table is active.
def xa_air_ra_iv_weight(vid, weight_m):
    if (weight_m is None):
        return 0
    elif isinstance(weight_m, list):
        if (numberp(vid) and (vid >= 0) and (vid < al_len(weight_m))):
            return al_vec_ref(weight_m, vid)
        else:
            return 0
    else:
        w = weight_m.get(vid)
        if (w is None):
            return 0
        else:
            return w

# Latest end below `s` among the occupants of `occ` (the ones xa-air-ra-occ-live drops), at least `m`.
def xa_air_ra_occ_dropped_max(occ, s, m):
    if (occ is None):
        return m
    elif (head(head(occ)) < s):
        return xa_air_ra_occ_dropped_max(tail(occ), s, xa_air_ra_max2(m, head(head(occ))))
    else:
        return xa_air_ra_occ_dropped_max(tail(occ), s, m)

# True when no occupant left in `occ` (expired ones included) has live ranges meeting `rs`.
def xa_air_ra_lx_fits_all_p(occ, rs):
    if (occ is None):
        return True
    elif al_truthy(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs)):
        return None
    else:
        return xa_air_ra_lx_fits_all_p(tail(occ), rs)

# First register of index list `cands` other than `q` that occupant `v` (ranges `vrs`, clobber mask `vcm`) fits for its
# whole life, restricted to the registers set in `used` when `used-only` (taking no new callee-saved register); -1 if
# none.
def xa_air_ra_lx_reloc_pick(cands, q, v, vrs, vcm, active, pm, used, used_only):
    if (cands is None):
        return -1
    else:
        r = head(cands)
        if ((not al_num_eq(r, q)) and
            al_num_eq((vcm & al_wrap((1 << (r & 63)))), 0) and
            ((not al_truthy(used_only)) or (not al_num_eq((used & al_wrap((1 << (r & 63)))), 0))) and
            (al_vec_ref(pm, r) < v[2]) and
            al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(active, r), vrs))):
            return r
        else:
            return xa_air_ra_lx_reloc_pick(tail(cands), q, v, vrs, vcm, active, pm, used, used_only)

# Read-only relocation target search taking `active` and `pm` directly.
# local
def xa_air_ra_lx_reloc_target_u(ent, q, cx, active, pm, used: int) -> int:
    v = tail(tail(ent))
    code = xa_air_ra_lx_cand_code(v, cx[3])
    if ((code is None) or (v[2] < 0)):
        return -1
    else:
        vc = al_vec_ref(cx[6], code)
        vrs = head(tail(ent))
        vcm = (
            (xa_air_ra_lx_clob_mask(v, cx) | cx[7][0])
            if (al_num_eq(code, 1) and (xa_air_ra_iv_class(v) in cx[13]))
            else xa_air_ra_lx_clob_mask(v, cx)
        )
        r = xa_air_ra_lx_reloc_pick(vc, q, v, vrs, vcm, active, pm, used, True)
        if (r >= 0):
            return r
        else:
            return xa_air_ra_lx_reloc_pick(vc, q, v, vrs, vcm, active, pm, used, None)

# Read-only relocation search returning `(list q ent r)` or nil (no mutation of `active` or `loc-map`).
# local
def xa_air_ra_lx_reloc_find(iv, rs, s, cm, cands, cx, active, pm, used: int):
    if (cands is None):
        return None
    else:
        q = head(cands)
        ent = (
            xa_air_ra_lx_conflict(al_vec_ref(active, q), rs, s, None)
            if al_num_eq((cm & al_wrap((1 << (q & 63)))), 0)
            else None
        )
        r = (xa_air_ra_lx_reloc_target_u(ent, q, cx, active, pm, used) if pairp(ent) else -1)
        if (r >= 0):
            return [q, ent, r]
        else:
            return xa_air_ra_lx_reloc_find(iv, rs, s, cm, tail(cands), cx, active, pm, used)

# Spill-density eviction heuristic: among unclobbered candidate registers whose conflicting occupants are worth
# evicting, picks the lowest occupant density (farthest end on ties), or -1 when none qualifies. Uses a zero-alloc
# fast path for lone conflicts (xa-air-ra-evict-one-w) and falls back to multi-occupant eviction (xa-air-ra-evict-many)
# when lifetime holes stack multiple cheap occupants in one register.
def xa_air_ra_lx_find_evict(cands, active, rs, s, cm, hot_end, iv_len, iv_d, iv_w, weight_m, best, best_w, best_end):
    if (cands is None):
        return best
    else:
        i = head(cands)
        ent = (
            xa_air_ra_lx_conflict(al_vec_ref(active, i), rs, s, None)
            if al_num_eq((cm & al_wrap((1 << (i & 63)))), 0)
            else None
        )
        ow = (xa_air_ra_evict_one_w(ent, s, hot_end, iv_len, iv_d, iv_w, weight_m) if pairp(ent) else -1)
        if ((ow >= 0) and
            ((best < 0) or (ow < best_w) or (al_num_eq(ow, best_w) and (head(ent) > best_end)))):
            return xa_air_ra_lx_find_evict(tail(cands), active, rs, s, cm, hot_end, iv_len, iv_d, iv_w, weight_m, i, ow, head(ent))
        else:
            return xa_air_ra_lx_find_evict_rest(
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

# Representation of vreg vid (vregs are indexed by their dense IDs), or nil when the vector disagrees.
def xa_air_ra_vid_rep(vregs, vid):
    if (numberp(vid) and (vid >= 0) and (vid < al_len(vregs))):
        vr = al_vec_ref(vregs, vid)
        if al_num_eq(vr[0], vid):
            return vr[2]
        else:
            return None
    else:
        return None

# Maps entry-block parameter vregs to their incoming registers: GPR-class params take the target's integer
# argument registers in order, FP/SIMD params the FP registers the function's layout `lay` assigns (the backends'
# entry ABI split). A parameter whose representation is unknown stops the mapping (no guesses past it).
def xa_air_ra_param_prefs(params, vregs, target, lay, gidx, fidx, m):
    if (params is None):
        return m
    else:
        vid = head(params)
        rep = xa_air_ra_vid_rep(vregs, vid)
        if (rep is None):
            return m
        else:
            rk = xa_air_ra_rep_kind(rep)
            fp_p = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
            args = xa_air_ra_tgt_args(target)
            reg = ((nth(fidx, xa_air_ra_tgt_fp(target)) if al_truthy(xa_air_int_fp_arg_reg_p(lay, fidx)) else None) if al_truthy(fp_p) else (nth(gidx, args) if (gidx < xa_list_len(args)) else None))
            return xa_air_ra_param_prefs(tail(params), vregs, target, lay, (gidx if al_truthy(fp_p) else al_wrap((gidx + 1))), (al_wrap((fidx + 1)) if al_truthy(fp_p) else fidx), (m if (reg is None) else map_put(m, vid, reg)))

# Stores a soft register preference in slot 10 of the intervals in pref-m, copying only the list prefix
# up to the last annotated interval (left counts the preferences still to place).
def xa_air_ra_add_prefs(ivs, pref_m, left, acc):
    if ((ivs is None) or (left <= 0)):
        return xa_rev_prepend(acc, ivs)
    else:
        iv = head(ivs)
        p = pref_m.get(iv[0])
        if (p is None):
            return xa_air_ra_add_prefs(tail(ivs), pref_m, left, cons(iv, acc))
        else:
            return xa_air_ra_add_prefs(tail(ivs), pref_m, al_wrap((left - 1)), cons(map_put(iv, 10, p), acc))

# Attaches entry-parameter preferences so parameters stay in their incoming registers when those are free.
def xa_air_ra_prefer_entry_params(ivs, mfn, target):
    blks = mfn[3]
    params = (blks[0][3] if (al_len(blks) > 0) else None)
    pref_m = (
        None
        if (params is None)
        else xa_air_ra_param_prefs(params, mfn[2], target, xa_air_int_fn_layout(mfn, target), 0, 0, {})
    )
    if ((pref_m is None) or al_num_eq(al_len(pref_m), 0)):
        return ivs
    else:
        return xa_air_ra_add_prefs(ivs, pref_m, al_len(pref_m), None)

# Linear-scan context `(vec target clob-map allow-gc-p allow-raw-root-p names idx-map pools pool-masks csp-v pos-mask
# caller-mask softv rp raw-copied)`: the register numbering of `target`, the clobber structure's call/default-safepoint
# vector, its explicit clobbers as position -> register mask (nil when none, or when `masks-p`: every record carries its
# clobber mask), its soft fixed-operand uses by register index (nil when none), the scratch-pressure prefix counts
# `rp` (xa-air-ra-raw-pressure, nil when the scratch registers never run short inside a loop) and the copy classes of
# `ivs` with a raw member (xa-air-ra-lx-raw-copied).
def xa_air_ra_lx_context(target, clob_map, allow_gc_p, allow_raw_root_p, masks_p, rp, ivs):
    names = xa_air_ra_tgt_reg_names(target)
    idx_m = xa_air_ra_tgt_reg_idx_map(target)
    exp_m = clob_map[2]
    soft_m = (clob_map[3] if (al_len(clob_map) > 3) else None)
    return [
        target,
        clob_map,
        allow_gc_p,
        allow_raw_root_p,
        names,
        idx_m,
        xa_air_ra_tgt_idx_pools_vec(target),
        xa_air_ra_tgt_pool_mask_vec(target),
        clob_map[1],
        (
            None
            if (al_truthy(masks_p) or al_num_eq(al_len(exp_m), 0))
            else xa_air_ra_lx_pos_masks(map_keys(exp_m), exp_m, idx_m, {})
        ),
        xa_air_ra_tgt_caller_mask(target),
        (
            None
            if ((soft_m is None) or al_num_eq(al_len(soft_m), 0))
            else xa_air_ra_lx_soft_vec(0, al_len(names), names, soft_m, None)
        ),
        rp,
        ({} if al_truthy(allow_raw_root_p) else xa_air_ra_lx_raw_copied(ivs, {}))
    ]

# Copy classes of the intervals `ivs` with a raw-integer member (`l.val.bits` of a `val`), as a set of class roots: such
# a member shares its class's register only while the class stays out of the root registers, which raws never use.
def xa_air_ra_lx_raw_copied(ivs, m):
    if (ivs is None):
        return m
    else:
        iv = head(ivs)
        r = xa_air_ra_iv_croot(iv)
        return xa_air_ra_lx_raw_copied(tail(ivs), (
            map_put(m, r, True)
            if ((not (r is None)) and al_eq(xa_air_ra_rep_kind(iv[1]), sym("raw-int")))
            else m
        ))

# Adds the register bit of every numbered register in `regs` at each of its explicit clobber positions (`exp-m`:
# register -> ascending position vector) to the position -> register mask map `m`.
def xa_air_ra_lx_pos_masks(regs, exp_m, idx_m, m):
    if (regs is None):
        return m
    else:
        i = idx_m.get(head(regs))
        return xa_air_ra_lx_pos_masks(tail(regs), exp_m, idx_m, (
            m
            if (i is None)
            else xa_air_ra_lx_pos_masks_v(exp_m.get(head(regs)), 0, al_wrap((1 << (i & 63))), m)
        ))

# Adds register bit `bit` at every position of vector `v` from index `k`.
def xa_air_ra_lx_pos_masks_v(v, k, bit, m):
    if (k >= al_len(v)):
        return m
    else:
        p = al_vec_ref(v, k)
        c = m.get(p)
        return xa_air_ra_lx_pos_masks_v(v, al_wrap((k + 1)), bit, map_put(m, p, (bit if (c is None) else (c | bit))))

# Vector of the soft fixed-operand `(pos . vid)` lists by register index (registers `names[i..n)`).
def xa_air_ra_lx_soft_vec(i, n, names, soft_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ra_lx_soft_vec(al_wrap((i + 1)), n, names, soft_m, cons(soft_m.get(al_vec_ref(names, i)), acc))

# Fixnum mask of the registers clobbered where `iv` is live across an instruction: its hole-aware crossed positions
# against the calls and default safepoints (every caller-saved register) and the explicit per-position clobbers; a
# span-only record (xp = `span`) falls back to the per-register span test.
def xa_air_ra_lx_clob_mask(iv, cx):
    xp = xa_air_ra_iv_xp(iv)
    if (al_len(iv) > 16):
        return iv[16]
    elif (xp is None):
        return 0
    elif al_eq(xp, sym("span")):
        return xa_air_ra_lx_span_mask(iv, cx[1], cx[4], 0, 0)
    else:
        return xa_air_ra_lx_xp_mask(xp, cx[8], cx[9], cx[10], 0)

# Clobber mask over ascending crossed positions `xp` (`csp-v`: call/default-safepoint positions clobbering the caller
# mask `caller`; `pos-mask`: explicit clobbers by position, or nil).
def xa_air_ra_lx_xp_mask(xp, csp_v, pos_mask, caller, acc):
    if (xp is None):
        return acc
    else:
        p = head(xp)
        a1 = ((acc | caller) if al_truthy(xa_air_ra_vec_has_p(csp_v, p)) else acc)
        pm = (None if (pos_mask is None) else pos_mask.get(p))
        return xa_air_ra_lx_xp_mask(tail(xp), csp_v, pos_mask, caller, (a1 if (pm is None) else (a1 | pm)))

# Span-only clobber mask: bit i is set when xa-air-ra-reg-clobbered-p holds for register `names[i]` over the span.
def xa_air_ra_lx_span_mask(iv, clob_map, names, i, acc):
    if (i >= al_len(names)):
        return acc
    else:
        return xa_air_ra_lx_span_mask(iv, clob_map, names, al_wrap((i + 1)), (
            (acc | al_wrap((1 << (i & 63))))
            if al_truthy(xa_air_ra_reg_clobbered_p(al_vec_ref(names, i), iv[2], iv[3], clob_map))
            else acc
        ))

# Candidate pool number of an interval (nil: spill), indexing the target's pool vectors: 0 val crossing, 1 val, 2/3
# raw crossing (without/with the root registers), 4/5 raw (without/with the root registers), 6 fp crossing, 7 fp,
# 8 simd (pool 9, pool 1 with the root registers first, serves a `val` under scratch pressure, xa-air-ra-ls-step);
# must-spill intervals and SIMD values crossing a call or safepoint get none. Raw values crossing a call or
# safepoint never use scratch or fp; `allow-raw-root-p` (no safepoints, no staging) unlocks the root registers.
def xa_air_ra_lx_cand_code(iv, allow_raw_root_p):
    if al_truthy(iv[9]):
        return None
    else:
        rk = xa_air_ra_rep_kind(iv[1])
        protected_p = al_or(iv[4], lambda: iv[5])
        if al_eq(rk, sym("val")):
            if al_truthy(protected_p):
                return 0
            else:
                return 1
        elif al_eq(rk, sym("raw-int")):
            if al_truthy(protected_p):
                if al_truthy(allow_raw_root_p):
                    return 3
                else:
                    return 2
            elif al_truthy(allow_raw_root_p):
                return 5
            else:
                return 4
        elif al_eq(rk, sym("fp")):
            if al_truthy(protected_p):
                return 6
            else:
                return 7
        elif al_eq(rk, sym("simd")):
            if al_truthy(protected_p):
                return None
            else:
                return 8
        else:
            return None

# Register index of name `r` when it is a candidate (mask `cmask`), else -1.
def xa_air_ra_lx_cand_idx(r, idx_m, cmask):
    if (r is None):
        return -1
    else:
        i = idx_m.get(r)
        if ((not (i is None)) and (not al_num_eq((cmask & al_wrap((1 << (i & 63)))), 0))):
            return i
        else:
            return -1

# Linear-scan allocation step honoring must-spill, fixed hints, tied coalescing, edge-copy partners, entry-parameter
# preferences, free registers and density eviction, in that order. A `val` live where the integer values outnumber the
# registers raws may use inside a loop (xa-air-ra-raw-hot-p) takes pool 9 (root registers first) and accepts only root
# registers from its hints, leaving the caller-saved registers to the raws; any other `val` of a raw-copied class
# (xa-air-ra-lx-raw-copied) accepts only caller-saved hints, so a root register never spreads to it along an edge copy.
# Copies `src[i..n)` into `!vec` `dst`.
# local
# !unique: dst: !vec, -> !vec
def xa_air_ra_copy_uvec(src, i: int, n: int, dst: list[Any]) -> list[Any]:
    if (i >= n):
        return dst
    else:
        return xa_air_ra_copy_uvec(src, al_wrap((i + 1)), n, vec_set(dst, i, al_vec_ref(src, i)))

# Copies `src[i..n)` (`i64-vec` or `vec`) into `!i64-vec` `dst`.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def xa_air_ra_copy_ui64v(src, i: int, n: int, dst: list[int]) -> list[int]:
    if (i >= n):
        return dst
    else:
        return xa_air_ra_copy_ui64v(src, al_wrap((i + 1)), n, i64_vec_set(dst, i, (al_vec_ref(src, i) if isinstance(src, list) else al_vec_ref(src, i))))

def xa_air_ra_ls_step(iv, cx, st):
    p0 = st[5]
    pn = (al_len(p0) if isinstance(p0, list) else al_len(p0))
    return xa_air_ra_ls_loop_u([iv], cx, st[0], st[1], st[2], st[3], st[4], (p0 if isinstance(p0, list) else xa_air_ra_copy_ui64v(p0, 0, pn, ([-1] * pn))))

# Adds 1 at the start and -1 past the end of each range of `rs` to the difference vector `dv` (ends past it dropped).
# local
# !unique: dv: !i64-vec, -> !i64-vec
def xa_air_ra_rp_diff_rs(rs, dv: list[int]) -> list[int]:
    if (rs is None):
        return dv
    else:
        lo = head(head(rs))
        hi1 = al_wrap((tail(head(rs)) + 1))
        n = al_len(dv)
        d1: list[int] = (i64_vec_set(dv, lo, al_wrap((al_vec_ref(dv, lo) + 1))) if ((lo >= 0) and (lo < n)) else dv)  # !unique
        return xa_air_ra_rp_diff_rs(tail(rs), (i64_vec_set(d1, hi1, al_wrap((al_vec_ref(d1, hi1) - 1))) if ((hi1 >= 0) and (hi1 < n)) else d1))

# True when interval `iv` competes for the scratch and rawsave registers: referenced, not must-spill, not a pure copy
# (it shares its class root's register, xa-air-ra-lx-copy-fits-p), and a raw integer or a `val` live across no call or
# safepoint.
def xa_air_ra_rp_scratch_iv_p(iv):
    return (
        (
            (
                (
                    lambda rk:
                        (
                            al_eq(rk, sym("raw-int")) or
                            (al_eq(rk, sym("val")) and (al_bool((iv[4] is None)) and al_bool((iv[5] is None))))
                        )
                )(xa_air_ra_rep_kind(iv[1]))
                if (xa_air_ra_iv_croot(iv) is None)
                else None
            )
            if (iv[9] is None)
            else None
        )
        if (iv[2] >= 0)
        else None
    )

# Difference vector of the live ranges of the intervals of `ivs` competing for the scratch registers.
# local
# !unique: dv: !i64-vec, -> !i64-vec
def xa_air_ra_rp_diff(ivs, dv: list[int]) -> list[int]:
    if (ivs is None):
        return dv
    else:
        iv = head(ivs)
        return xa_air_ra_rp_diff(tail(ivs), (
            xa_air_ra_rp_diff_rs(xa_air_ra_iv_ranges(iv), dv)
            if al_truthy(xa_air_ra_rp_scratch_iv_p(iv))
            else dv
        ))

# Adds 1 at `lo` and -1 at `hi` of the difference vector `lm` (positions past it dropped).
# local
# !unique: lm: !i64-vec, -> !i64-vec
def xa_air_ra_rp_mark(lo: int, hi: int, lm: list[int]) -> list[int]:
    n = al_len(lm)
    l1: list[int] = (i64_vec_set(lm, lo, al_wrap((al_vec_ref(lm, lo) + 1))) if ((lo >= 0) and (lo < n)) else lm)  # !unique
    if ((hi >= 0) and (hi < n)):
        return i64_vec_set(l1, hi, al_wrap((al_vec_ref(l1, hi) - 1)))
    else:
        return l1

# Difference vector of the positions of the blocks of `ord` (spans `spans`) that lie inside a loop (depths `dv`).
# local
# !unique: lm: !i64-vec, -> !i64-vec
def xa_air_ra_rp_loop_marks(ord, dv, spans, lm: list[int]) -> list[int]:
    if (ord is None):
        return lm
    else:
        b = head(ord)
        sp = spans.get(b)
        return xa_air_ra_rp_loop_marks(tail(ord), dv, spans, (lm if ((sp is None) or (al_vec_ref(dv, b) < 1)) else xa_air_ra_rp_mark(head(sp), tail(sp), lm)))

# Replaces the difference vector `dv` in place by the prefix counts of the positions inside a loop (difference vector
# `lm`) where at least `thr` competing intervals are live.
# local
# !unique: dv: !i64-vec, -> !i64-vec
def xa_air_ra_rp_prefix(dv: list[int], lm, p: int, n: int, cur: int, lc: int, acc: int, thr: int) -> list[int]:
    if (p >= n):
        return dv
    else:
        c = al_wrap((cur + al_vec_ref(dv, p)))
        l = al_wrap((lc + al_vec_ref(lm, p)))
        a = (al_wrap((acc + 1)) if ((c >= thr) and (l > 0)) else acc)
        return xa_air_ra_rp_prefix(i64_vec_set(dv, p, a), lm, al_wrap((p + 1)), n, c, l, a, thr)

# Largest interval end of `ivs` (at least `m`).
def xa_air_ra_rp_max_end(ivs, m):
    if (ivs is None):
        return m
    else:
        return xa_air_ra_rp_max_end(tail(ivs), xa_air_ra_max2(m, head(ivs)[3]))

# Scratch-pressure prefix counts of the intervals `ivs` (`pre[p]`: the positions up to p, inside a loop of the blocks
# `ord` with depths `dv` and spans `spans`, where the competing intervals fill the `thr` registers raws may use), or nil
# when no position does, `thr` is not positive or the function is empty.
def xa_air_ra_raw_pressure(ivs, thr, ord, dv, spans):
    maxp = xa_air_ra_rp_max_end(ivs, -1)
    if ((thr <= 0) or (maxp < 0)):
        return None
    else:
        n = al_wrap((maxp + 1))
        lm = xa_air_ra_rp_loop_marks(ord, dv, spans, ([0] * n))
        pre = xa_air_ra_rp_prefix(xa_air_ra_rp_diff(ivs, ([0] * n)), lm, 0, n, 0, 0, 0, thr)
        if al_num_eq(al_vec_ref(pre, maxp), 0):
            return None
        else:
            return pre

# True when one of the ascending ranges `rs` holds a scratch-pressure position of the prefix counts `pre`.
def xa_air_ra_raw_hot_p(pre, rs):
    if (rs is None):
        return None
    elif al_truthy((
        lambda n:
            (
                lambda lo:
                    (
                        lambda hi:
                            (
                                al_bool((lo >= 0)) and
                                (
                                    al_bool((lo <= hi)) and
                                    al_bool((al_wrap((al_vec_ref(pre, hi) - (al_vec_ref(pre, al_wrap((lo - 1))) if (lo > 0) else 0))) > 0))
                                )
                            )
                    )(xa_air_ra_min2(tail(head(rs)), al_wrap((n - 1))))
            )(head(head(rs)))
    )(al_len(pre))):
        return True
    else:
        return xa_air_ra_raw_hot_p(pre, tail(rs))

# Scratch-pressure prefix counts for the linear scan of `ivs` on `target` (blocks `blks` laid out in `order` with spans
# `spans`): only where raws may not use the root registers (`allow-raw-root-p` nil), with the threshold the size of the
# raw candidate pool (scratch and rawsave), and only inside loops: outside one, a root register's save and restore
# cost more than the spill it avoids, and occupant relocation still finds a root register where one pays off.
def xa_air_ra_lx_raw_pressure(ivs, target, allow_raw_root_p, order, blks, spans):
    if (al_truthy(allow_raw_root_p) or (spans is None)):
        return None
    else:
        dv = xa_air_ra_loop_depths(order, blks)
        if (dv is None):
            return None
        else:
            return xa_air_ra_raw_pressure(ivs, xa_list_len(xa_air_ra_tgt_idx_pools_vec(target)[4]), order, dv, spans)

# Binds `iv` to register index `i` (name `nm`) in `loc-map` and updates `active` and `pm`, then resumes `ls-loop-u`.
# local
def xa_air_ra_lx_assign_u(iv, rs, i: int, nm, rest_ivs, cx, loc_map, active, spills, wst, used: int, pm):
    s = iv[2]
    occ = al_vec_ref(active, i)
    dm = (-1 if (s < 0) else xa_air_ra_occ_dropped_max(occ, s, -1))
    return xa_air_ra_ls_loop_u(rest_ivs, cx, map_put(loc_map, iv[0], nm), (
        active
        if (s < 0)
        else vec_set(active, i, cons(cons(iv[3], cons(rs, iv)), xa_air_ra_occ_live(occ, s, None)))
    ), spills, wst, (used | al_wrap((1 << (i & 63)))), (i64_vec_set(pm, i, dm) if (dm > al_vec_ref(pm, i)) else pm))

# Relocates occupant `ent` from `q` to `r`, then assigns `iv` to `q` and resumes `ls-loop-u`.
# local
def xa_air_ra_lx_move_u(iv, rs, q: int, ent, r: int, rest_ivs, cx, loc_map, active, spills, wst, used: int, pm):
    v = tail(tail(ent))
    names = cx[4]
    a1 = vec_set(active, q, xa_air_ra_occ_drop(al_vec_ref(active, q), ent, None))
    a2 = vec_set(a1, r, cons(ent, al_vec_ref(a1, r)))
    return xa_air_ra_lx_assign_u(iv, rs, q, al_vec_ref(names, q), rest_ivs, cx, map_put(loc_map, v[0], al_vec_ref(names, r)), a2, spills, wst, (used | al_wrap((1 << (r & 63)))), pm)

# Evicts all conflicting occupants of `ev` (or spills `iv`), then resumes `ls-loop-u`.
# local
def xa_air_ra_lx_evict_u(iv, rs, ev: int, rest_ivs, cx, loc_map, active, spills, wst, used: int, pm):
    if (ev < 0):
        return xa_air_ra_ls_loop_u(rest_ivs, cx, loc_map, active, cons(iv, spills), wst, used, pm)
    else:
        s = iv[2]
        occ = al_vec_ref(active, ev)
        confs = xa_air_ra_lx_conflicts(occ, rs, s, None)
        nm = al_vec_ref(cx[4], ev)
        if (confs is None):
            return xa_air_ra_lx_assign_u(iv, rs, ev, nm, rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        else:
            dr = xa_air_ra_lx_evict_drop(confs, loc_map, occ, spills)
            return xa_air_ra_lx_assign_u(iv, rs, ev, nm, rest_ivs, cx, dr[0], vec_set(active, ev, dr[1]), dr[2], wst, used, pm)

# Unboxed linear-scan step: honors fixed hints (with zero-save relocation), ties, edge-copy partners, free regs, relocation, and eviction.
# local
def xa_air_ra_lx_step_live_u(iv, s: int, cands, cmask, rest_ivs, cx, loc_map, active, spills, wst, used: int, pm):
    rs = xa_air_ra_iv_ranges(iv)
    cm = xa_air_ra_lx_clob_mask(iv, cx)
    names = cx[4]
    fi = xa_air_ra_lx_cand_idx(iv[6], cx[5], cmask)
    if (not ((fi >= 0) and al_num_eq((cm & al_wrap((1 << (fi & 63)))), 0))):
        return xa_air_ra_lx_step_hints_u(iv, s, rs, cm, cands, cmask, rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    elif al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, fi), rs, s)):
        return xa_air_ra_lx_assign_u(iv, rs, fi, al_vec_ref(names, fi), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    else:
        frl = xa_air_ra_lx_reloc_fixed(fi, rs, s, cx, active, pm, used)
        if (not (frl is None)):
            return xa_air_ra_lx_move_u(iv, rs, nth(0, frl), nth(1, frl), nth(2, frl), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        else:
            alt = xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, used, iv[0])
            rl = (None if (alt >= 0) else xa_air_ra_lx_reloc_find(iv, rs, s, cm, cands, cx, active, pm, used))
            if (alt >= 0):
                return xa_air_ra_lx_assign_u(iv, rs, alt, al_vec_ref(names, alt), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            elif (not (rl is None)):
                return xa_air_ra_lx_move_u(iv, rs, nth(0, rl), nth(1, rl), nth(2, rl), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            else:
                wm = (
                    xa_air_ra_compute_weights_tgt(wst[1], wst[2], (wst[3] if (al_len(wst) > 3) else None), cx[0])
                    if vecp(wst)
                    else wst
                )
                iv_w = xa_air_ra_iv_weight(iv[0], wm)
                he = (cx[18] if (al_len(cx) > 18) else -1)
                iv_len = xa_air_ra_ranges_len_hot(rs, s, he)
                iv_d = xa_air_ra_density_len(iv_w, iv_len)
                fconf = xa_air_ra_lx_conflict(al_vec_ref(active, fi), rs, s, None)
                fok = (al_bool((xa_air_ra_evict_one_w(fconf, s, he, iv_len, iv_d, iv_w, wm) >= 0)) if pairp(fconf) else (al_bool((not (xa_air_ra_evict_many(al_vec_ref(active, fi), rs, s, he, iv_d, iv_w, wm) is None))) if al_eq(fconf, sym("many")) else None))
                ev = (
                    fi
                    if al_truthy(fok)
                    else xa_air_ra_lx_find_evict(cands, active, rs, s, cm, he, iv_len, iv_d, iv_w, wm, -1, 0, -1)
                )
                return xa_air_ra_lx_evict_u(iv, rs, ev, rest_ivs, cx, loc_map, active, spills, wm, used, pm)

# Unboxed hint tiers: priority partner, primary vs commutative tie (preferring a matching partner), then fallback.
# local
def xa_air_ra_lx_step_hints_u(iv, s: int, rs, cm, cands, cmask, rest_ivs, cx, loc_map, active, spills, wst, used: int, pm):
    names = cx[4]
    idx_m = cx[5]
    pf = xa_air_ra_lx_partner_pre(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
    if (pf >= 0):
        return xa_air_ra_lx_assign_u(iv, rs, pf, al_vec_ref(names, pf), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    else:
        tied = iv[7]
        tloc = (None if (tied is None) else loc_map.get(tied))
        ti = (xa_air_ra_lx_cand_idx(tloc, idx_m, cmask) if stringp(tloc) else -1)
        ti_ok = (
            (
                (
                    lambda tocc:
                        al_or(xa_air_ra_lx_fits_p(tocc, rs, s), lambda: xa_air_ra_lx_copy_fits_p(tocc, iv, rs, s))
                )(al_vec_ref(active, ti))
                if al_num_eq((cm & al_wrap((1 << (ti & 63)))), 0)
                else None
            )
            if (ti >= 0)
            else None
        )
        t2 = xa_air_ra_iv_tied2(iv)
        t2loc = (None if (t2 is None) else loc_map.get(t2))
        t2i = (xa_air_ra_lx_cand_idx(t2loc, idx_m, cmask) if stringp(t2loc) else -1)
        t2_ok = (
            (
                (
                    (
                        lambda t2occ:
                            al_or(xa_air_ra_lx_fits_p(t2occ, rs, s), lambda: xa_air_ra_lx_copy_fits_p(t2occ, iv, rs, s))
                    )(al_vec_ref(active, t2i))
                    if al_num_eq((cm & al_wrap((1 << (t2i & 63)))), 0)
                    else None
                )
                if (not al_num_eq(t2i, ti))
                else None
            )
            if (t2i >= 0)
            else None
        )
        if (al_truthy(ti_ok) and al_truthy(t2_ok)):
            has_link = (
                al_bool((not (xa_air_ra_iv_ein(iv) is None))) or
                (
                    al_bool((not (xa_air_ra_iv_eout(iv) is None))) or
                    (al_bool((al_len(cx) > 16)) and al_bool((not (cx[16].get(iv[0]) is None))))
                )
            )
            pp0 = (
                xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
                if al_truthy(has_link)
                else -1
            )
            pp = (
                pp0
                if ((not al_truthy(has_link)) or (pp0 >= 0))
                else xa_air_ra_lx_chain_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
            )
            pick = (t2i if al_num_eq(pp, t2i) else ti)
            return xa_air_ra_lx_assign_u(iv, rs, pick, al_vec_ref(names, pick), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        elif al_truthy(ti_ok):
            return xa_air_ra_lx_assign_u(iv, rs, ti, al_vec_ref(names, ti), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        elif al_truthy(t2_ok):
            return xa_air_ra_lx_assign_u(iv, rs, t2i, al_vec_ref(names, t2i), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        else:
            return xa_air_ra_lx_step_rest_u(iv, s, rs, cm, cands, cmask, rest_ivs, cx, loc_map, active, spills, wst, used, pm)

# Unboxed fallback tiers: edge-copy partner, chain partner, entry preference, free reg, relocation, eviction.
# local
def xa_air_ra_lx_step_rest_u(iv, s: int, rs, cm, cands, cmask, rest_ivs, cx, loc_map, active, spills, wst, used: int, pm):
    names = cx[4]
    idx_m = cx[5]
    pp = xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
    if (pp >= 0):
        return xa_air_ra_lx_assign_u(iv, rs, pp, al_vec_ref(names, pp), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
    else:
        cp = xa_air_ra_lx_chain_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
        pf = (cp if (cp >= 0) else xa_air_ra_lx_cand_idx(iv[10], idx_m, cmask))
        if ((pf >= 0) and
            al_num_eq((cm & al_wrap((1 << (pf & 63)))), 0) and
            al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, pf), rs, s))):
            return xa_air_ra_lx_assign_u(iv, rs, pf, al_vec_ref(names, pf), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
        else:
            r = xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, used, iv[0])
            rl = (None if (r >= 0) else xa_air_ra_lx_reloc_find(iv, rs, s, cm, cands, cx, active, pm, used))
            if (r >= 0):
                return xa_air_ra_lx_assign_u(iv, rs, r, al_vec_ref(names, r), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            elif (not (rl is None)):
                return xa_air_ra_lx_move_u(iv, rs, nth(0, rl), nth(1, rl), nth(2, rl), rest_ivs, cx, loc_map, active, spills, wst, used, pm)
            else:
                wm = (
                    xa_air_ra_compute_weights_tgt(wst[1], wst[2], (wst[3] if (al_len(wst) > 3) else None), cx[0])
                    if vecp(wst)
                    else wst
                )
                iv_w = xa_air_ra_iv_weight(iv[0], wm)
                he = (cx[18] if (al_len(cx) > 18) else -1)
                iv_len = xa_air_ra_ranges_len_hot(rs, s, he)
                ev = xa_air_ra_lx_find_evict(cands, active, rs, s, cm, he, iv_len, xa_air_ra_density_len(iv_w, iv_len), iv_w, wm, -1, 0, -1)
                return xa_air_ra_lx_evict_u(iv, rs, ev, rest_ivs, cx, loc_map, active, spills, wm, used, pm)

# Unboxed linear-scan driver across `sorted-ivs` (zero per-vreg `st` boxing allocations).
# local
def xa_air_ra_ls_loop_u(sorted_ivs, cx, loc_map, active, spills, wst, used: int, pm):
    if (sorted_ivs is None):
        return [loc_map, active, spills, wst, used, pm]
    else:
        iv = head(sorted_ivs)
        rest = tail(sorted_ivs)
        s = iv[2]
        code0 = xa_air_ra_lx_cand_code(iv, cx[3])
        rp = cx[12]
        val_p = (numberp(code0) and (al_bool(al_num_eq(code0, 1)) and al_bool((s >= 0))))
        hot = (
            (xa_air_ra_raw_hot_p(rp, xa_air_ra_iv_ranges(iv)) if (not (rp is None)) else None)
            if al_truthy(val_p)
            else None
        )
        code = (9 if al_truthy(hot) else code0)
        cands = (None if (code is None) else al_vec_ref(cx[6], code))
        pmask = cx[7]
        if (cands is None):
            return xa_air_ra_ls_loop_u(rest, cx, loc_map, active, cons(iv, spills), wst, used, pm)
        elif (s < 0):
            return xa_air_ra_lx_assign_u(iv, None, head(cands), al_vec_ref(cx[4], head(cands)), rest, cx, loc_map, active, spills, wst, used, pm)
        elif al_truthy(hot):
            rfree = xa_air_ra_lx_free_pass(cx[6][0], active, xa_air_ra_iv_ranges(iv), s, xa_air_ra_lx_clob_mask(iv, cx), None, -1)
            hmask = (pmask[0] if (rfree >= 0) else pmask[1])
            return xa_air_ra_lx_step_live_u(iv, s, cands, hmask, rest, cx, loc_map, active, spills, wst, used, pm)
        elif (al_truthy(val_p) and (xa_air_ra_iv_class(iv) in cx[13])):
            return xa_air_ra_lx_step_live_u(iv, s, cands, xa_air_ra_bm_andnot(pmask[1], pmask[0]), rest, cx, loc_map, active, spills, wst, used, pm)
        else:
            return xa_air_ra_lx_step_live_u(iv, s, cands, al_vec_ref(pmask, code), rest, cx, loc_map, active, spills, wst, used, pm)

# Runs the unboxed linear-scan allocator from fresh containers for `target` and weight slot `wst`, ordering equal-start
# partnered block params first and refilling any earlier-spilled intervals whose blocking occupant was later evicted.
# local
def xa_air_ra_ls_run(sorted_ivs, cx, target, wst):
    n = al_len(xa_air_ra_tgt_reg_names(target))
    ord_ivs = xa_air_ra_prio_same_start(sorted_ivs, None)
    st = xa_air_ra_ls_loop_u(ord_ivs, cx, {}, xa_air_list_to_vec(xa_air_ra_lx_nils(n, None)), None, wst, 0, ([-1] * n))
    return xa_air_ra_lx_refill_spills(ord_ivs, cx, st)

# Drives the linear-scan allocator across all intervals sorted by start position.
def xa_air_ra_ls_loop(sorted_ivs, cx, st):
    if (sorted_ivs is None):
        return st
    else:
        return xa_air_ra_ls_loop(tail(sorted_ivs), cx, xa_air_ra_ls_step(head(sorted_ivs), cx, st))

# Initial linear-scan state for `target` (one empty occupancy list per numbered register) with weight slot `wst`.
def xa_air_ra_lx_init_st(target, wst):
    n = al_len(xa_air_ra_tgt_reg_names(target))
    return [{}, xa_air_list_to_vec(xa_air_ra_lx_nils(n, None)), None, wst, 0, ([-1] * n)]

# A list of `n` nils.
def xa_air_ra_lx_nils(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_air_ra_lx_nils(al_wrap((n - 1)), cons(None, acc))

# Collects the set of all physical registers actually assigned to at least one vreg.
def xa_air_ra_collect_used_regs_map(vregs: list[Any], i: int, n: int, loc_map: dict[Any, Any], used_m: XaAirRaStrSet) -> XaAirRaStrSet:
    if (i >= n):
        return used_m
    else:
        vid = (al_vec_ref(vregs, i))[0]
        loc = loc_map.get(vid)
        if stringp(loc):
            return xa_air_ra_collect_used_regs_map(vregs, al_wrap((i + 1)), n, loc_map, map_put(used_m, loc, True))
        else:
            return xa_air_ra_collect_used_regs_map(vregs, al_wrap((i + 1)), n, loc_map, used_m)

# Filters a target callee-saved register list down to registers used by the allocation, preserving canonical ABI order.
def xa_air_ra_filter_ordered_used(regs: XaAirRaRegList, used_m: XaAirRaStrSet, acc: XaAirRaRegList) -> XaAirRaRegList:
    if (regs is None):
        return reverse(acc)
    else:
        r = head(regs)
        if (r in used_m):
            return xa_air_ra_filter_ordered_used(tail(regs), used_m, cons(r, acc))
        else:
            return xa_air_ra_filter_ordered_used(tail(regs), used_m, acc)

# Shifts spilled `(gc-slot i)` indices up by `k` to reserve low GC slots `0..k-1` for callee-saved root registers.
# !unique: acc_m: !map
def xa_air_ra_offset_gc_loc_map(vregs, i, n, k, loc_map, acc_m: dict[Any, Any], acc_list):
    if (i >= n):
        return cons(acc_m, xa_air_list_to_vec(reverse(acc_list)))
    else:
        vid = (al_vec_ref(vregs, i))[0]
        loc = loc_map.get(vid)
        nloc = (
            [sym("gc-slot"), al_wrap((k + nth(1, loc)))]
            if ((k > 0) and al_truthy(xa_air_ra_gc_slot_p(loc)))
            else loc
        )
        return xa_air_ra_offset_gc_loc_map(vregs, al_wrap((i + 1)), n, k, loc_map, map_put(acc_m, vid, nloc), cons(nloc, acc_list))

# Post-allocation constraint-lowering pass over every minst (shared by BOTH allocate and allocate-fast!):
# - Pre-inst: (use vid (fixed preg)) where loc != preg -> (ipos, vid, 'fixup-in, preg, loc, in-fl-pre, 'mov-noflags)
# - Pre-inst: (use vid any/...) where loc is a slot -> (ipos, vid, 'reload, 'scratch-tmp, loc, in-fl-pre, 'mov-noflags)
# - Pre-inst: (def dvid (tied use-idx)) where loc(dvid) != loc(uvid) -> (ipos, dvid, 'tied-copy, loc(dvid), loc(uvid), in-fl-pre, 'mov-noflags)
# - Post-inst: (def dvid (fixed preg)) where loc != preg -> (dpos, dvid, 'fixup-out, loc, preg, in-fl-post, 'mov-noflags)
# - Post-inst: (def dvid non-fixed) where loc is a slot -> (dpos, dvid, 'spill, loc, 'scratch-tmp, in-fl-post, 'mov-noflags)
def xa_air_ra_lower_uses(uses, ipos, loc_map, in_fl_pre, acc):
    if (uses is None):
        return acc
    else:
        u = head(uses)
        vid = u[1]
        con = u[2]
        loc = loc_map.get(vid)
        if (pairp(con) and al_eq(head(con), sym("fixed"))):
            preg = nth(1, con)
            if al_equal(loc, preg):
                return xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, acc)
            else:
                return xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, cons([ipos, vid, sym("fixup-in"), preg, loc, in_fl_pre, sym("mov-noflags")], acc))
        elif al_truthy(xa_air_ra_any_slot_p(loc)):
            return xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, cons([ipos, vid, sym("reload"), sym("scratch-tmp"), loc, in_fl_pre, sym("mov-noflags")], acc))
        else:
            return xa_air_ra_lower_uses(tail(uses), ipos, loc_map, in_fl_pre, acc)

# Emits pre-inst `tied-copy` moves and post-inst `fixup-out`/`spill` moves for each instruction's def operands.
def xa_air_ra_lower_defs(defs, uses, ipos, loc_map, fr_cur, in_fl_pre, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        dvid = d[1]
        con = d[2]
        dpos = (ipos if al_eq(con, sym("early")) else al_wrap((ipos + 1)))
        dloc = loc_map.get(dvid)
        in_fl_post = xa_air_ra_in_flag_post_sorted_p(dpos, fr_cur)
        acc1 = (
            (
                lambda uidx:
                    (
                        (
                            lambda uvid:
                                (
                                    lambda uloc:
                                        (
                                            acc
                                            if al_equal(dloc, uloc)
                                            else cons([ipos, dvid, sym("tied-copy"), dloc, uloc, in_fl_pre, sym("mov-noflags")], acc)
                                        )
                                )(loc_map.get(uvid))
                        )((nth(uidx, uses))[1])
                        if (numberp(uidx) and (uidx >= 0) and (uidx < xa_list_len(uses)))
                        else acc
                    )
            )(nth(1, con))
            if (pairp(con) and al_eq(head(con), sym("tied")) and pairp(tail(con)))
            else acc
        )
        acc2 = ((
            lambda preg:
                (
                    acc1
                    if al_equal(dloc, preg)
                    else cons([dpos, dvid, sym("fixup-out"), dloc, preg, in_fl_post, sym("mov-noflags")], acc1)
                )
        )(nth(1, con)) if (pairp(con) and al_eq(head(con), sym("fixed"))) else (cons([dpos, dvid, sym("spill"), dloc, sym("scratch-tmp"), in_fl_post, sym("mov-noflags")], acc1) if al_truthy(xa_air_ra_any_slot_p(dloc)) else acc1))
        return xa_air_ra_lower_defs(tail(defs), uses, ipos, loc_map, fr_cur, in_fl_pre, acc2)

# Walks one block's instructions in order to lower use and def operand constraints while tracking flag liveness.
def xa_air_ra_lower_insts(minsts, i, n, bstart, loc_map, fr_cur, acc):
    if (i >= n):
        return cons(acc, fr_cur)
    else:
        ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
        fr_cur1 = xa_air_ra_advance_fr(ipos, fr_cur)
        mi = al_vec_ref(minsts, i)
        uses = mi[1]
        defs = mi[2]
        in_fl_pre = xa_air_ra_in_flag_pre_sorted_p(ipos, fr_cur1)
        __th_1 = acc
        __th_2 = xa_air_ra_lower_uses(uses, ipos, loc_map, in_fl_pre, __th_1)
        __th_3 = xa_air_ra_lower_defs(defs, uses, ipos, loc_map, fr_cur1, in_fl_pre, __th_2)
        return xa_air_ra_lower_insts(minsts, al_wrap((i + 1)), n, bstart, loc_map, fr_cur1, __th_3)

# Runs the post-allocation constraint-lowering pass across all blocks in RPO order.
def xa_air_ra_lower_constraints_blks(blks, ord, blk_spans, loc_map, fr_cur, acc):
    if (ord is None):
        return reverse(acc)
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        bstart = head(blk_spans.get(bid))
        minsts = blk[4]
        ir = xa_air_ra_lower_insts(minsts, 0, al_len(minsts), bstart, loc_map, fr_cur, acc)
        return xa_air_ra_lower_constraints_blks(blks, tail(ord), blk_spans, loc_map, tail(ir), head(ir))

# Segregate 16-byte SIMD slots on 16-byte boundaries before 8-byte scalar slots
def xa_air_ra_raw_layout_stats(i, raw_next, raw_sizes, n16, n8):
    if (i >= raw_next):
        return cons(n16, n8)
    else:
        sz0 = raw_sizes.get(i)
        sz = (8 if (sz0 is None) else sz0)
        if (sz > 8):
            return xa_air_ra_raw_layout_stats(al_wrap((i + 1)), raw_next, raw_sizes, al_wrap((n16 + 1)), n8)
        else:
            return xa_air_ra_raw_layout_stats(al_wrap((i + 1)), raw_next, raw_sizes, n16, al_wrap((n8 + 1)))

# Pairs each saved GC root register with its dedicated low GC slot index `0..k-1`.
def xa_air_ra_mk_saved_root_slots(roots, idx, acc):
    if (roots is None):
        return reverse(acc)
    else:
        return xa_air_ra_mk_saved_root_slots(tail(roots), al_wrap((idx + 1)), cons(cons(idx, head(roots)), acc))

# Region-based arena-exit scrub plan:
# - live-locs: ONLY locations of vregs truly live ACROSS ae-pos (inside one of their live ranges) (NEVER res-vids!)
# - scrub-locs: locations of ALL val vregs born in closing-rid (regardless of linear position!)
#               not live across ae-pos.
def xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, acc_m):
    if (ivs is None):
        return acc_m
    else:
        iv = head(ivs)
        vid = iv[0]
        rk = xa_air_ra_rep_kind(iv[1])
        s = iv[2]
        live_p = (
            (xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(iv), ae_pos) if (s < ae_pos) else None)
            if (s >= 0)
            else None
        )
        if (al_truthy(live_p) and al_eq(rk, sym("val"))):
            loc = loc_map.get(vid)
            if (not (loc is None)):
                return xa_air_ra_live_across_ae_locs(tail(ivs), ae_pos, loc_map, map_put(acc_m, loc, True))
            else:
                return xa_air_ra_live_across_ae_locs(tail(ivs), ae_pos, loc_map, acc_m)
        else:
            return xa_air_ra_live_across_ae_locs(tail(ivs), ae_pos, loc_map, acc_m)

# Collects GC slots and root registers holding dead `val` vregs born in `closing-rid` that must be zeroed at arena exit.
def xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, seen, acc):
    if (ivs is None):
        return reverse(acc)
    else:
        iv = head(ivs)
        vid = iv[0]
        rk = xa_air_ra_rep_kind(iv[1])
        ab_rid = iv[8]
        matches_region = (
            al_bool((not (ab_rid is None))) and
            (al_bool((closing_rid is None)) or al_bool(al_num_eq(ab_rid, closing_rid)))
        )
        if (al_truthy(matches_region) and
            al_eq(rk, sym("val")) and
            (not al_truthy(xa_air_ra_in_list_p(vid, res_vids)))):
            loc = loc_map.get(vid)
            if (loc is None):
                return xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, seen, acc)
            else:
                scrubbable = al_or(
                    xa_air_ra_gc_slot_p(loc),
                    lambda: (xa_air_ra_tgt_is_root_p(target, loc) if stringp(loc) else None)
                )
                if (al_truthy(scrubbable) and (not (loc in live_locs)) and (not (loc in seen))):
                    return xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, map_put(seen, loc, True), cons(loc, acc))
                else:
                    return xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, seen, acc)
        else:
            return xa_air_ra_scrub_locs_for_ae(tail(ivs), closing_rid, res_vids, live_locs, loc_map, target, seen, acc)

# Builds the `(ae-pos scrub-locs)` scrub plan for every `h.arena.exit` instruction in the function.
def xa_air_ra_build_scrub_plan(ae_list, ivs, loc_map, target, acc):
    if (ae_list is None):
        return reverse(acc)
    else:
        ae = head(ae_list)
        ae_pos = nth(0, ae)
        res_vids = nth(1, ae)
        closing_rid = nth(2, ae)
        live_locs = xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, {})
        scrub_locs = xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, {}, None)
        return xa_air_ra_build_scrub_plan(tail(ae_list), ivs, loc_map, target, cons([ae_pos, scrub_locs], acc))

# Returns the suffix of `ord` whose first block's linear span `[lo, hi)` contains `pos` (nil when none does).
# Arena exits are visited in ascending position order, so each lookup resumes from the previous suffix (O(B + E)).
def xa_air_ra_find_pos_blk_rest(ord, blk_spans, pos):
    if (ord is None):
        return None
    else:
        sp = blk_spans.get(head(ord))
        if ((not (sp is None)) and (pos >= head(sp)) and (pos < tail(sp))):
            return ord
        else:
            return xa_air_ra_find_pos_blk_rest(tail(ord), blk_spans, pos)

# Moves the pending arena-exit candidates read by `opnds` from `pend` into `live`; returns `(vec pend live)`.
def xa_air_ra_ae_mark_uses(opnds, pend, live):
    if (opnds is None):
        return [pend, live]
    else:
        v = head(opnds)[1]
        if (v in pend):
            return xa_air_ra_ae_mark_uses(tail(opnds), map_del(pend, v), map_put(live, v, True))
        else:
            return xa_air_ra_ae_mark_uses(tail(opnds), pend, live)

# Drops the pending candidates redefined by `opnds` (block params or defs): they are dead on this path.
def xa_air_ra_ae_kill_vids(vids, pend):
    if (vids is None):
        return pend
    elif (head(vids) in pend):
        return xa_air_ra_ae_kill_vids(tail(vids), map_del(pend, head(vids)))
    else:
        return xa_air_ra_ae_kill_vids(tail(vids), pend)

# Scans `minsts[i..n-1]` once for every pending candidate (uses before defs, like the exact checker), stopping early
# when nothing is pending; returns `(vec pend live steps)`.
def xa_air_ra_ae_mscan(minsts, i, n, pend, live, steps):
    if ((i >= n) or al_num_eq(al_len(pend), 0)):
        return [pend, live, steps]
    else:
        mi = al_vec_ref(minsts, i)
        ul = xa_air_ra_ae_mark_uses(mi[1], pend, live)
        p1 = xa_air_ra_ae_kill_vids(xa_air_ra_liv_opnds_vids(mi[2], None), ul[0])
        return xa_air_ra_ae_mscan(minsts, al_wrap((i + 1)), n, p1, ul[1], al_wrap((steps + 1)))

# Moves pending candidates read as sources by the outgoing edge-copy pairs `pairs` into `live`; returns `(vec pend live)`.
def xa_air_ra_ae_mark_ec_pairs(pairs, pend, live):
    if (pairs is None):
        return [pend, live]
    else:
        v = tail(head(pairs))
        if (v in pend):
            return xa_air_ra_ae_mark_ec_pairs(tail(pairs), map_del(pend, v), map_put(live, v, True))
        else:
            return xa_air_ra_ae_mark_ec_pairs(tail(pairs), pend, live)

# Applies every outgoing edge-copy list of a block (they read at block end) to the pending set; returns `(vec pend live)`.
def xa_air_ra_ae_mark_ecs(ecs, pend, live):
    if (ecs is None):
        return [pend, live]
    else:
        r = xa_air_ra_ae_mark_ec_pairs(nth(1, head(ecs)), pend, live)
        return xa_air_ra_ae_mark_ecs(tail(ecs), r[0], r[1])

# Pushes `(succ . pend)` worklist entries for every successor of a block that still has pending candidates.
def xa_air_ra_ae_push_succs(succs, pend, wl):
    if (succs is None):
        return wl
    else:
        return xa_air_ra_ae_push_succs(tail(succs), pend, cons(cons(head(succs), pend), wl))

# Returns the keys `ks` of a pending set that were not yet propagated through a block entry (`seen-b` may be nil).
def xa_air_ra_ae_unseen(ks, seen_b, acc):
    if (ks is None):
        return acc
    elif ((not (seen_b is None)) and (head(ks) in seen_b)):
        return xa_air_ra_ae_unseen(tail(ks), seen_b, acc)
    else:
        return xa_air_ra_ae_unseen(tail(ks), seen_b, map_put(acc, head(ks), True))

# Adds the keys `ks` to the per-block seen set `seen-b` (nil when empty).
def xa_air_ra_ae_seen_add(ks, seen_b):
    if (ks is None):
        return seen_b
    else:
        return xa_air_ra_ae_seen_add(tail(ks), map_put(({} if (seen_b is None) else seen_b), head(ks), True))

# Forward worklist of one arena exit's liveness pass: each `(bid . pend)` entry only propagates candidates not yet seen
# at that block entry, so every (block, candidate) pair is scanned at most once. Returns `(vec live steps)`, or nil once
# `steps` exceeds `budget` (the caller then falls back to the linear-span check).
def xa_air_ra_ae_pass_loop(blks, wl, seen, live, ncand, steps, budget):
    if ((wl is None) or (al_len(live) >= ncand)):
        return [live, steps]
    elif (steps > budget):
        return None
    else:
        ent = head(wl)
        b = head(ent)
        seen_b = seen.get(b)
        new = xa_air_ra_ae_unseen(map_keys(tail(ent)), seen_b, {})
        if al_num_eq(al_len(new), 0):
            return xa_air_ra_ae_pass_loop(blks, tail(wl), seen, live, ncand, al_wrap((steps + 1)), budget)
        else:
            blk = al_vec_ref(blks, b)
            seen1 = map_put(seen, b, xa_air_ra_ae_seen_add(map_keys(new), seen_b))
            p0 = xa_air_ra_ae_kill_vids(blk[3], new)
            minsts = blk[4]
            sc = xa_air_ra_ae_mscan(minsts, 0, al_len(minsts), p0, live, al_wrap((steps + 1)))
            ec = xa_air_ra_ae_mark_ecs(blk[6], sc[0], sc[1])
            pend = ec[0]
            return xa_air_ra_ae_pass_loop(blks, (tail(wl) if al_num_eq(al_len(pend), 0) else xa_air_ra_ae_push_succs(blk[5], pend, tail(wl))), seen1, ec[1], ncand, sc[2], budget)

# Steps the active catch stack through `minsts[i..lim-1]` (before an arena exit) and returns `(cstk . ce-rem)`.
def xa_air_ra_ae_post_cstk_pre(minsts, i, lim, cstk, ce_rem):
    if (i >= lim):
        return cons(cstk, ce_rem)
    else:
        fl = xa_air_ra_minst_flags(al_vec_ref(minsts, i))
        ce_hit = (pairp(ce_rem) and al_bool(al_num_eq(head(head(ce_rem)), i)))
        ce_next = (tail(ce_rem) if al_truthy(ce_hit) else ce_rem)
        cstk1 = (cons(tail(head(ce_rem)), cstk) if al_truthy(ce_hit) else ((tail(cstk) if pairp(cstk) else None) if (not al_num_eq((fl & 128), 0)) else cstk))
        return xa_air_ra_ae_post_cstk_pre(minsts, al_wrap((i + 1)), lim, cstk1, ce_next)

# Collects abnormal handler targets reachable from `minsts[i..n-1]` (strictly after an arena exit).
def xa_air_ra_ae_post_abn_suf(minsts, i, n, cstk, ce_rem, abn_acc):
    if (i >= n):
        return abn_acc
    else:
        mi = al_vec_ref(minsts, i)
        fl = xa_air_ra_minst_flags(mi)
        ce_hit = (pairp(ce_rem) and al_bool(al_num_eq(head(head(ce_rem)), i)))
        ce_next = (tail(ce_rem) if al_truthy(ce_hit) else ce_rem)
        if al_truthy(ce_hit):
            hid = tail(head(ce_rem))
            return xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, cons(hid, cstk), ce_next, cons(hid, abn_acc))
        elif (not al_num_eq((fl & 128), 0)):
            return xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, (tail(cstk) if pairp(cstk) else None), ce_next, abn_acc)
        elif (pairp(cstk) and
            ((not al_num_eq((fl & 19), 0)) or al_equal(mi[0], "h.catch-ret") or al_equal(mi[0], "trap"))):
            return xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, cstk, ce_next, xa_append_fast(cstk, abn_acc))
        else:
            return xa_air_ra_ae_post_abn_suf(minsts, al_wrap((i + 1)), n, cstk, ce_next, abn_acc)

# Exact successor list reachable strictly after instruction index `i0 - 1` (`h.arena.exit`) in a block carrying
# abnormal catch edges: all normal successors plus handlers active at calls or catches in `minsts[i0..n-1]`.
def xa_air_ra_ae_post_succs(blk, in_cstk, i0):
    minsts = xa_air_ra_mblk_minsts(blk)
    n = al_len(minsts)
    i_lim = (0 if (i0 < 0) else (n if (i0 > n) else i0))
    pre = xa_air_ra_ae_post_cstk_pre(minsts, 0, i_lim, in_cstk, xa_air_ra_mblk_catch_enters(blk))
    abn = xa_air_ra_ae_post_abn_suf(minsts, i_lim, n, head(pre), tail(pre), None)
    ns = xa_air_ra_mblk_norm_succs(blk)
    if (abn is None):
        return ns
    else:
        return xa_air_ra_iset_union(ns, xa_air_ra_iset_from_list(abn))

# Adds every vreg in `vids` not in `excl` to live map `m`.
def xa_air_ra_ae_add_live_vids(vids, excl, m):
    if (vids is None):
        return m
    elif (head(vids) in excl):
        return xa_air_ra_ae_add_live_vids(tail(vids), excl, m)
    else:
        return xa_air_ra_ae_add_live_vids(tail(vids), excl, map_put(m, head(vids), True))

# Adds edge-copy source vregs from `pairs` into live map `m`.
def xa_air_ra_ae_add_ec_pairs(pairs, m):
    if (pairs is None):
        return m
    else:
        return xa_air_ra_ae_add_ec_pairs(tail(pairs), map_put(m, tail(head(pairs)), True))

# Adds outgoing edge-copy sources for edges targeting any block in `ps-m` into live map `m`.
def xa_air_ra_ae_add_ecs(ecs, ps_m, m):
    if (ecs is None):
        return m
    else:
        e = head(ecs)
        return xa_air_ra_ae_add_ecs(tail(ecs), ps_m, (xa_air_ra_ae_add_ec_pairs(nth(1, e), m) if (nth(0, e) in ps_m) else m))

# Builds the exact live-out map for successors `succs` (excluding each successor's formal block parameters).
def xa_air_ra_ae_succs_live_out(succs, blks, nblks, live_in, m):
    if (succs is None):
        return m
    else:
        s = head(succs)
        if ((s >= 0) and (s < nblks) and (s < al_len(live_in))):
            lin = al_vec_ref(live_in, s)
            pm = xa_air_ra_wl_set_loop((al_vec_ref(blks, s))[3], {})
            return xa_air_ra_ae_succs_live_out(tail(succs), blks, nblks, live_in, xa_air_ra_ae_add_live_vids(lin, pm, m))
        else:
            return xa_air_ra_ae_succs_live_out(tail(succs), blks, nblks, live_in, m)

# Backward live-set scan over `minsts[i..stop]` (from block end down to `stop = i_ae + 1`).
def xa_air_ra_ae_bwd_scan(minsts, i, stop, live):
    if (i < stop):
        return live
    else:
        mi = al_vec_ref(minsts, i)
        __th_1 = live
        __th_2 = xa_air_ra_chk_live_kill(mi[2], __th_1)
        __th_3 = xa_air_ra_chk_live_gen(mi[1], __th_2)
        return xa_air_ra_ae_bwd_scan(minsts, al_wrap((i - 1)), stop, __th_3)

# Exact locations of `val` vregs truly live across `h.arena.exit` at index `i-ae` in a block carrying abnormal catch
# edges, excluding handlers that are no longer reachable from the block suffix `minsts[i-ae+1..n-1]`.
def xa_air_ra_ae_exact_live_locs(blks, bid, i_ae, live_in, cstk_in, loc_map, vrep_m):
    blk = al_vec_ref(blks, bid)
    minsts = blk[4]
    n = al_len(minsts)
    i0 = al_wrap((i_ae + 1))
    ps = xa_air_ra_ae_post_succs(blk, cstk_in.get(bid), i0)
    ps_m = xa_air_ra_wl_set_loop(ps, {})
    lo0 = xa_air_ra_ae_succs_live_out(ps, blks, al_len(blks), live_in, {})
    lo1 = xa_air_ra_ae_add_ecs(blk[6], ps_m, lo0)
    live_after = xa_air_ra_ae_bwd_scan(minsts, al_wrap((n - 1)), i0, lo1)
    dset = (
        xa_air_ra_chk_live_gen((al_vec_ref(minsts, i_ae))[2], {})
        if ((i_ae >= 0) and (i_ae < n))
        else {}
    )
    return xa_air_ra_chk_ae_live_locs(map_keys(live_after), dset, loc_map, vrep_m, {})

# True when any `h.arena.exit` in `ae-list` resides in a block carrying abnormal catch edges (slot 9 present).
def xa_air_ra_ae_any_abn_p(ae_list, blks, ord_rem, blk_spans):
    if (ae_list is None):
        return None
    else:
        ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, nth(0, head(ae_list)))
        if (ord1 is None):
            return xa_air_ra_ae_any_abn_p(tail(ae_list), blks, ord_rem, blk_spans)
        elif al_truthy(xa_air_ra_mblk_has_norm_succs_p(al_vec_ref(blks, head(ord1)))):
            return True
        else:
            return xa_air_ra_ae_any_abn_p(tail(ae_list), blks, ord1, blk_spans)

# Builds the full-allocator scrub plan when at least one `h.arena.exit` shares a block with abnormal catch edges,
# using exact post-exit suffix liveness there so dead arena-born roots are scrubbed after an earlier `h.catch.exit`.
def xa_air_ra_build_scrub_plan_abn(ae_list, blks, ord_rem, blk_spans, ivs, loc_map, target, live_in, cstk_in, vrep_m, acc):
    if (ae_list is None):
        return reverse(acc)
    else:
        ae = head(ae_list)
        ae_pos = nth(0, ae)
        res_vids = nth(1, ae)
        closing_rid = nth(2, ae)
        ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, ae_pos)
        ae_bid = (None if (ord1 is None) else head(ord1))
        live_locs = (
            xa_air_ra_ae_exact_live_locs(blks, ae_bid, al_wrap((al_wrap((al_wrap((ae_pos - head(blk_spans.get(ae_bid)))) // 2)) - 1)), live_in, cstk_in, loc_map, vrep_m)
            if ((not (ae_bid is None)) and
                al_truthy(xa_air_ra_mblk_has_norm_succs_p(al_vec_ref(blks, ae_bid))))
            else xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, {})
        )
        scrub_locs = xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, {}, None)
        return xa_air_ra_build_scrub_plan_abn(tail(ae_list), blks, (ord_rem if (ord1 is None) else ord1), blk_spans, ivs, loc_map, target, live_in, cstk_in, vrep_m, cons([ae_pos, scrub_locs], acc))

# One exact forward liveness pass for ALL candidates `cands` (vid -> t) of the arena exit at `ae-pos` in block `ae-bid`:
# scans the rest of the exit block from the instruction after the exit, then the reachable CFG (filtering abnormal
# catch edges that are no longer reachable from the block suffix). Returns `(vec live steps)`, or nil on budget exhaust.
def xa_air_ra_ae_live_pass(blks, ae_bid, ae_bs, ae_pos, cands, cstk_in, steps, budget):
    blk = al_vec_ref(blks, ae_bid)
    minsts = blk[4]
    n = al_len(minsts)
    i0 = al_wrap((al_wrap((ae_pos - ae_bs)) // 2))
    sc = xa_air_ra_ae_mscan(minsts, (0 if (i0 < 0) else i0), n, cands, {}, al_wrap((steps + 1)))
    ec = xa_air_ra_ae_mark_ecs(blk[6], sc[0], sc[1])
    pend = ec[0]
    if al_num_eq(al_len(pend), 0):
        return [ec[1], sc[2]]
    else:
        ps = (
            xa_air_ra_ae_post_succs(blk, cstk_in.get(ae_bid), i0)
            if al_truthy(xa_air_ra_mblk_has_norm_succs_p(blk))
            else blk[5]
        )
        if (ps is None):
            return [ec[1], sc[2]]
        else:
            return xa_air_ra_ae_pass_loop(blks, xa_air_ra_ae_push_succs(ps, pend, None), {}, ec[1], al_len(cands), sc[2], budget)

# Collects the `val` vregs whose linear span crosses `ae-pos` as `(vec cands vid->loc)` liveness candidates.
def xa_air_ra_ae_span_cands(ivs, ae_pos, loc_map, cands, locs):
    if (ivs is None):
        return [cands, locs]
    else:
        iv = head(ivs)
        vid = iv[0]
        s = iv[2]
        loc = loc_map.get(vid)
        if ((s >= 0) and
            (s < ae_pos) and
            al_eq(xa_air_ra_rep_kind(iv[1]), sym("val")) and
            (not (loc is None)) and
            al_truthy(xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(iv), ae_pos))):
            return xa_air_ra_ae_span_cands(tail(ivs), ae_pos, loc_map, map_put(cands, vid, True), map_put(locs, vid, loc))
        else:
            return xa_air_ra_ae_span_cands(tail(ivs), ae_pos, loc_map, cands, locs)

# Maps the live candidate vids `ks` to the set of their locations.
def xa_air_ra_ae_live_locs(ks, locs, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_ra_ae_live_locs(tail(ks), locs, map_put(acc, locs.get(head(ks)), True))

# Total MIR instruction count of `blks[i..n-1]`, sizing the fast scrub-plan step budget.
def xa_air_ra_ae_count_insts(blks, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_ra_ae_count_insts(blks, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((1 + al_len((al_vec_ref(blks, i))[4]))))))

# Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with exact forward liveness and catch-stack-aware
# abnormal edge filtering (`cstk-in`), sharing one O(N) step budget across all exits.
def xa_air_ra_build_scrub_plan_fast_cs(ae_list, blks, ord_rem, blk_spans, ivs, loc_map, target, cstk_in, steps, budget, acc):
    if (ae_list is None):
        return reverse(acc)
    else:
        ae = head(ae_list)
        ae_pos = nth(0, ae)
        res_vids = nth(1, ae)
        closing_rid = nth(2, ae)
        ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, ae_pos)
        ae_bid = (None if (ord1 is None) else head(ord1))
        cl = xa_air_ra_ae_span_cands(ivs, ae_pos, loc_map, {}, {})
        cands = cl[0]
        pass_ = (
            None
            if ((ae_bid is None) or (steps > budget) or al_num_eq(al_len(cands), 0))
            else xa_air_ra_ae_live_pass(blks, ae_bid, head(blk_spans.get(ae_bid)), ae_pos, cands, cstk_in, steps, budget)
        )
        live_locs = (xa_air_ra_ae_live_locs(map_keys(pass_[0]), cl[1], {}) if (not (pass_ is None)) else ({} if al_num_eq(al_len(cands), 0) else xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, {})))
        steps1 = (pass_[1] if (not (pass_ is None)) else (steps if ((ae_bid is None) or al_num_eq(al_len(cands), 0)) else al_wrap((budget + 1))))
        scrub_locs = xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, {}, None)
        return xa_air_ra_build_scrub_plan_fast_cs(tail(ae_list), blks, (ord_rem if (ord1 is None) else ord1), blk_spans, ivs, loc_map, target, cstk_in, steps1, budget, cons([ae_pos, scrub_locs], acc))

# Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with one exact forward liveness pass per arena exit,
# so cold/catch siblings laid out after an exit never suppress its scrubs. All passes share one step budget linear in the
# function size (keeping the fallback allocator strictly O(N)); exits left once it runs out use the linear-span check.
def xa_air_ra_build_scrub_plan_fast(ae_list, blks, ord_rem, blk_spans, ivs, loc_map, target, steps, budget, acc):
    return xa_air_ra_build_scrub_plan_fast_cs(ae_list, blks, ord_rem, blk_spans, ivs, loc_map, target, {}, steps, budget, acc)

# Resolve edge-copies on all blocks using loc-map, tagging SIMD slots for class-safe cycle breaking
# Re-tags raw stack slots belonging to `simd` vregs as `simd-slot` so parallel-copy resolution uses 16-byte temps.
def xa_air_ra_parcopy_tag_loc(vid, loc, vrep_m):
    if (al_truthy(xa_air_ra_raw_slot_p(loc)) and (not (vrep_m is None))):
        rep = xa_air_ra_vrep_get(vrep_m, vid)
        if ((not (rep is None)) and al_equal(rep, "simd")):
            return [sym("simd-slot"), nth(1, loc)]
        else:
            return loc
    else:
        return loc

# Maps `(dst-vid . src-vid)` edge-copy pairs into allocated physical locations with SIMD slot tagging.
def xa_air_ra_map_ec_pairs(pairs, loc_map, vrep_m, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        p = head(pairs)
        dvid = head(p)
        svid = tail(p)
        dloc = loc_map.get(dvid)
        sloc = loc_map.get(svid)
        if ((not (dloc is None)) and (not (sloc is None))):
            return xa_air_ra_map_ec_pairs(tail(pairs), loc_map, vrep_m, cons(
                cons(xa_air_ra_parcopy_tag_loc(dvid, dloc, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sloc, vrep_m)),
                acc
            ))
        else:
            return xa_air_ra_map_ec_pairs(tail(pairs), loc_map, vrep_m, acc)

# Resolves every outgoing SSA edge-copy list of one block into sequentialized move lists.
def xa_air_ra_resolve_blk_ecs(ecs, bid, loc_map, vrep_m, tmp_reg, acc):
    if (ecs is None):
        return acc
    else:
        e = head(ecs)
        sbid = nth(0, e)
        loc_pairs = xa_air_ra_map_ec_pairs(nth(1, e), loc_map, vrep_m, None)
        movs = xa_air_ra_resolve_parcopy(loc_pairs, tmp_reg)
        return xa_air_ra_resolve_blk_ecs(tail(ecs), bid, loc_map, vrep_m, tmp_reg, cons([bid, sbid, movs], acc))

# Resolves all CFG edge-copies across the function in RPO order using the target's reserved temp register.
def xa_air_ra_resolve_all_parcopies(ord, blks, loc_map, vrep_m, tmp_reg, acc):
    if (ord is None):
        return reverse(acc)
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        acc1 = xa_air_ra_resolve_blk_ecs(blk[6], bid, loc_map, vrep_m, tmp_reg, acc)
        return xa_air_ra_resolve_all_parcopies(tail(ord), blks, loc_map, vrep_m, tmp_reg, acc1)

# Shifts every `gc-slot` index in `loc-map` up by `k` to make room for saved-root GC slots.
def xa_air_ra_offset_gc_loc_only(vregs, i, n, k, loc_map):
    if (i >= n):
        return loc_map
    else:
        vid = (al_vec_ref(vregs, i))[0]
        loc = loc_map.get(vid)
        if al_truthy(xa_air_ra_gc_slot_p(loc)):
            return xa_air_ra_offset_gc_loc_only(vregs, al_wrap((i + 1)), n, k, map_put(loc_map, vid, [sym("gc-slot"), al_wrap((k + nth(1, loc)))]))
        else:
            return xa_air_ra_offset_gc_loc_only(vregs, al_wrap((i + 1)), n, k, loc_map)

# Builds a sparse vreg-ID map containing only `"simd"` entries for fast edge-copy slot tagging.
def xa_air_ra_build_simd_vrep_map(vregs, i, n, m):
    if (i >= n):
        return m
    else:
        vr = al_vec_ref(vregs, i)
        rep = vr[2]
        if al_equal(rep, "simd"):
            return xa_air_ra_build_simd_vrep_map(vregs, al_wrap((i + 1)), n, map_put(m, vr[0], rep))
        else:
            return xa_air_ra_build_simd_vrep_map(vregs, al_wrap((i + 1)), n, m)

# Returns true if any block in `ord` carries parallel edge copies requiring resolution.
def xa_air_ra_has_any_ecs_p(ord, blks):
    if (ord is None):
        return None
    elif (not ((al_vec_ref(blks, head(ord)))[6] is None)):
        return True
    else:
        return xa_air_ra_has_any_ecs_p(tail(ord), blks)

# Indexes each vreg ID to its normalized rep string for SIMD slot tagging during edge-copy resolution.
def xa_air_ra_build_vrep_map(vregs, i, n, m):
    if (i >= n):
        return m
    else:
        vr = al_vec_ref(vregs, i)
        return xa_air_ra_build_vrep_map(vregs, al_wrap((i + 1)), n, map_put(m, vr[0], vr[2]))

# Cold-safepoint positions strictly inside the linear span (s, e), for span-only (fast allocator) intervals.
def xa_air_ra_span_csps_loop(v, k, e, acc):
    if ((k >= al_len(v)) or (al_vec_ref(v, k) >= e)):
        return reverse(acc)
    else:
        return xa_air_ra_span_csps_loop(v, al_wrap((k + 1)), e, cons(al_vec_ref(v, k), acc))

# Cold-safepoint positions an interval with only a linear span (s, e) may be live across.
def xa_air_ra_span_csps(csp_v, s, e):
    if (s < 0):
        return None
    else:
        return xa_air_ra_span_csps_loop(csp_v, xa_air_ra_vec_first_gt(csp_v, s, 0, al_len(csp_v)), e, None)

# Adds save entry `ent` under every cold-safepoint position of `ps` (`csp-m`: the cold-safepoint position set, or nil
# when every position of `ps` is known to be one).
def xa_air_ra_save_add(ps, csp_m, ent, m):
    if (ps is None):
        return m
    elif ((csp_m is None) or (head(ps) in csp_m)):
        return xa_air_ra_save_add(tail(ps), csp_m, ent, map_put(m, head(ps), cons(ent, m.get(head(ps)))))
    else:
        return xa_air_ra_save_add(tail(ps), csp_m, ent, m)

# Groups the intervals held in caller-saved registers (scratch or FP class) by the cold-safepoint positions they are
# live across (hole-aware crossed positions, else the linear span, kept only inside a live range so a register shared
# through lifetime holes is saved for the one vreg it holds there): `pos -> ((vid loc rk) ...)`. Span and compact
# (`csp`) records draw their positions from `csp-v` itself; only an explicit crossed-position list needs the position
# set `csp-m` of `csps`, built on first use (nil until then).
def xa_air_ra_save_group(ivs, csps, csp_m, csp_v, loc_map, target, m):
    if (ivs is None):
        return m
    else:
        iv = head(ivs)
        xp0 = xa_air_ra_iv_xp(iv)
        xp = (None if al_eq(xp0, sym("crossed")) else xp0)
        vid = iv[0]
        loc = (None if (xp is None) else loc_map.get(vid))
        if (stringp(loc) and
            (al_truthy(xa_air_ra_tgt_is_scratch_p(target, loc)) or
                al_truthy(xa_air_ra_tgt_is_fp_p(target, loc)))):
            list_p = (al_bool((not al_eq(xp, sym("span")))) and al_bool((not al_eq(xp, sym("csp")))))
            cm = (xa_air_ra_wl_set_loop(csps, {}) if (al_truthy(list_p) and (csp_m is None)) else csp_m)
            return xa_air_ra_save_group(tail(ivs), csps, cm, csp_v, loc_map, target, xa_air_ra_save_add(xa_air_ra_ranges_keep_across((xa_air_ra_span_csps(csp_v, iv[2], iv[3]) if al_eq(xp, sym("span")) else (xa_air_ra_xq_csps(xa_air_ra_iv_ranges(iv), csp_v, None) if al_eq(xp, sym("csp")) else xp)), xa_air_ra_iv_ranges(iv), None), (cm if al_truthy(list_p) else None), [vid, loc, xa_air_ra_rep_kind(iv[1])], m))
        else:
            return xa_air_ra_save_group(tail(ivs), csps, csp_m, csp_v, loc_map, target, m)

# The positions of ascending `ps` lying strictly inside some range of `rs`, in order.
def xa_air_ra_ranges_keep_across(ps, rs, acc):
    if ((ps is None) or (rs is None)):
        return reverse(acc)
    elif (tail(head(rs)) <= head(ps)):
        return xa_air_ra_ranges_keep_across(ps, tail(rs), acc)
    elif (head(head(rs)) >= head(ps)):
        return xa_air_ra_ranges_keep_across(tail(ps), rs, acc)
    else:
        return xa_air_ra_ranges_keep_across(tail(ps), rs, cons(head(ps), acc))

# Assigns one position's save slots: `val` entries take GC save slots gc-base.., other scalars raw save slots
# raw-base..; returns `(pairs kv kr)` with pairs `((loc save-loc rk) ...)`. A SIMD entry fails closed (SIMD values
# never stay in registers across a cold safepoint).
def xa_air_ra_save_assign(ents, counted_p, gc_base, raw_base, kv, kr, acc):
    if (ents is None):
        return [reverse(acc), kv, kr]
    else:
        ent = head(ents)
        loc = nth(1, ent)
        rk = nth(2, ent)
        if (al_eq(rk, sym("val")) and al_truthy(counted_p)):
            return xa_air_ra_save_assign(tail(ents), counted_p, gc_base, raw_base, al_wrap((kv + 1)), kr, cons([loc, [sym("gc-slot"), al_wrap((gc_base + kv))], rk], acc))
        elif al_eq(rk, sym("simd")):
            raise RuntimeError(("air-ra: SIMD register live across a cold safepoint: " + loc))
        else:
            return xa_air_ra_save_assign(tail(ents), counted_p, gc_base, raw_base, kv, al_wrap((kr + 1)), cons([loc, [sym("raw-slot"), al_wrap((raw_base + kr))], rk], acc))

# Builds the save plan over ascending cold-safepoint positions: `(plan k-gc k-raw)` with plan
# `((pos (loc save-loc rk) ...) ...)` and the save slot counts (maximum over positions; slots are shared).
def xa_air_ra_save_plan_loop(poss, grp, counted_p, gc_base, raw_base, kg, kr, acc):
    if (poss is None):
        return [reverse(acc), kg, kr]
    else:
        ents = grp.get(head(poss))
        if (ents is None):
            return xa_air_ra_save_plan_loop(tail(poss), grp, counted_p, gc_base, raw_base, kg, kr, acc)
        else:
            r = xa_air_ra_save_assign(reverse(ents), counted_p, gc_base, raw_base, 0, 0, None)
            return xa_air_ra_save_plan_loop(tail(poss), grp, counted_p, gc_base, raw_base, xa_air_ra_max2(kg, nth(1, r)), xa_air_ra_max2(kr, nth(2, r)), cons(cons(head(poss), nth(0, r)), acc))

# Save plan of a finished allocation (`(plan k-gc k-raw)`, all empty without cold safepoints); `gc-base` is the
# first free final GC slot index (after saved roots and GC spill slots), `raw-base` the first free raw slot.
def xa_air_ra_build_save_plan(csps, ivs, loc_map, target, counted_p, gc_base, raw_base):
    if (csps is None):
        return [None, 0, 0]
    else:
        grp = xa_air_ra_save_group(ivs, csps, None, xa_air_list_to_vec(csps), loc_map, target, {})
        if al_num_eq(al_len(grp), 0):
            return [None, 0, 0]
        else:
            return xa_air_ra_save_plan_loop(csps, grp, counted_p, gc_base, raw_base, 0, 0, None)

# Callee-saved registers of `regs` (canonical order kept) set in the linear scan's used-register mask.
def xa_air_ra_filter_mask_used(regs, idx_m, mask, acc):
    if (regs is None):
        return reverse(acc)
    else:
        i = idx_m.get(head(regs))
        return xa_air_ra_filter_mask_used(tail(regs), idx_m, mask, (
            cons(head(regs), acc)
            if ((not (i is None)) and (not al_num_eq((mask & al_wrap((1 << (i & 63)))), 0)))
            else acc
        ))

# Computes final GC/raw frame layout, shifts GC slots past saved roots, lowers constraints, and builds scrub/parcopy plans.
def xa_air_ra_finalize_frame_and_res_opts(mode, mfn, target, order, ivinfo, ivs, loc_map, gc_next, raw_next, raw_sizes, skip_parcopy_p, need_moves_p):
    return xa_air_ra_finalize_frame_and_res_used(mode, mfn, target, order, ivinfo, ivs, loc_map, gc_next, raw_next, raw_sizes, skip_parcopy_p, need_moves_p, None)

# xa-air-ra-finalize-frame-and-res-opts with the linear scan's used-register mask `used-mask` (nil: derive the used
# registers from `loc-map`).
def xa_air_ra_finalize_frame_and_res_used(mode, mfn, target, order, ivinfo, ivs, loc_map, gc_next, raw_next, raw_sizes, skip_parcopy_p, need_moves_p, used_mask):
    return xa_air_ra_finalize_frame_and_res_live(mode, mfn, target, order, ivinfo, ivs, loc_map, gc_next, raw_next, raw_sizes, skip_parcopy_p, need_moves_p, used_mask, None)

# Frame finalizer with optional `live-in` table for exact post-`h.arena.exit` scrubbing in catch-bearing blocks.
def xa_air_ra_finalize_frame_and_res_live(mode, mfn, target, order, ivinfo, ivs, loc_map, gc_next, raw_next, raw_sizes, skip_parcopy_p, need_moves_p, used_mask, live_in):
    vregs = mfn[2]
    nv = al_len(vregs)
    blks = mfn[3]
    has_catch = al_bool((not (mfn[5] is None)))
    has_sp = (
        True
        if (not (mfn[4] is None))
        else (
            True
            if (not (xa_air_ra_ivinfo_safepoints(ivinfo) is None))
            else (has_catch if al_truthy(has_catch) else al_bool((gc_next > 0)))
        )
    )
    used_m = (
        None
        if (al_truthy(has_catch) or numberp(used_mask))
        else xa_air_ra_collect_used_regs_map(vregs, 0, nv, loc_map, {})
    )
    idx_m = xa_air_ra_tgt_reg_idx_map(target)
    saved_root_names = (xa_air_ra_tgt_root(target) if al_truthy(has_catch) else (xa_air_ra_filter_mask_used(xa_air_ra_tgt_root(target), idx_m, used_mask, None) if numberp(used_mask) else xa_air_ra_filter_ordered_used(xa_air_ra_tgt_root(target), used_m, None)))
    saved_rawsave = (xa_air_ra_tgt_rawsave(target) if al_truthy(has_catch) else (xa_air_ra_filter_mask_used(xa_air_ra_tgt_rawsave(target), idx_m, used_mask, None) if numberp(used_mask) else xa_air_ra_filter_ordered_used(xa_air_ra_tgt_rawsave(target), used_m, None)))
    saved_fpsave = (xa_air_ra_tgt_fpsave(target) if al_truthy(has_catch) else (xa_air_ra_filter_mask_used(xa_air_ra_tgt_fpsave(target), idx_m, used_mask, None) if numberp(used_mask) else xa_air_ra_filter_ordered_used(xa_air_ra_tgt_fpsave(target), used_m, None)))
    k_roots = xa_list_len(saved_root_names)
    counted_p = al_bool((not (has_sp is None)))
    k_shift = (k_roots if al_truthy(counted_p) else 0)
    splan = xa_air_ra_build_save_plan(xa_air_ra_ivinfo_csps(ivinfo), ivs, loc_map, target, counted_p, al_wrap((k_shift + gc_next)), raw_next)
    _splan_ok = (
        raise_err("air-ra: cold-safepoint GC save slots need a counted frame")
        if ((not al_truthy(counted_p)) and (nth(1, splan) > 0))
        else None
    )
    gc_next_s = al_wrap((gc_next + nth(1, splan)))
    raw_next_s = al_wrap((raw_next + nth(2, splan)))
    loc_pair = (
        xa_air_ra_offset_gc_loc_map(vregs, 0, nv, k_shift, loc_map, {}, None)
        if al_truthy(need_moves_p)
        else cons(
            (
                xa_air_ra_offset_gc_loc_only(vregs, 0, nv, k_shift, loc_map)
                if ((k_shift > 0) and (gc_next > 0))
                else loc_map
            ),
            None
        )
    )
    final_loc_map = head(loc_pair)
    final_loc_vec = tail(loc_pair)
    align = xa_air_ra_tgt_stack_align(target)
    n_gc_raw = (al_wrap((k_roots + gc_next_s)) if al_truthy(counted_p) else 0)
    n_gc_slots = (
        al_wrap((n_gc_raw + 1))
        if (al_truthy(counted_p) and al_num_eq(align, 16) and al_num_eq((al_wrap((1 + n_gc_raw)) % 2), 1))
        else n_gc_raw
    )
    saved_roots = (
        xa_air_ra_mk_saved_root_slots(saved_root_names, 0, None)
        if al_truthy(counted_p)
        else saved_root_names
    )
    rlay = xa_air_ra_raw_layout_stats(0, raw_next_s, raw_sizes, 0, 0)
    n16 = head(rlay)
    n8 = tail(rlay)
    eff_align = (xa_air_ra_max2(16, align) if (n16 > 0) else align)
    spill_raw_bytes = al_wrap((al_wrap((16 * n16)) + al_wrap((8 * n8))))
    save_raw_bytes = al_wrap((8 * al_wrap(((0 if al_truthy(counted_p) else k_roots) + al_wrap((xa_list_len(saved_rawsave) + xa_list_len(saved_fpsave)))))))
    raw_bytes = xa_air_ra_align_up(al_wrap((spill_raw_bytes + save_raw_bytes)), eff_align)
    hdr_gc_bytes = (al_wrap((8 * al_wrap((1 + n_gc_slots)))) if al_truthy(counted_p) else 0)
    total_frame_bytes = xa_air_ra_align_up(al_wrap((hdr_gc_bytes + raw_bytes)), eff_align)
    flag_ranges = xa_air_ra_ivinfo_flag_ranges(ivinfo)
    blk_spans = xa_air_ra_ivinfo_blk_spans(ivinfo)
    moves = (
        xa_air_ra_lower_constraints_blks(blks, order, blk_spans, final_loc_map, flag_ranges, None)
        if al_truthy(need_moves_p)
        else None
    )
    ae_list = xa_air_ra_ivinfo_arena_exits(ivinfo)
    scrub_plan = (None if (ae_list is None) else ((
        lambda cstk_in:
            xa_air_ra_build_scrub_plan_fast_cs(ae_list, blks, order, blk_spans, ivs, final_loc_map, target, cstk_in, 0, al_wrap((4096 + al_wrap((64 * xa_air_ra_ae_count_insts(blks, 0, al_len(blks), 0))))), None)
    )((
            nth(3, xa_air_ra_arena_cfg_probe(blks))
            if al_truthy(xa_air_ra_ae_any_abn_p(ae_list, blks, order, blk_spans))
            else {}
        )) if al_eq(mode, sym("fast")) else (xa_air_ra_build_scrub_plan_abn(ae_list, blks, order, blk_spans, ivs, final_loc_map, target, live_in, nth(3, xa_air_ra_arena_cfg_probe(blks)), xa_air_ra_build_vrep_map(vregs, 0, nv, {}), None) if ((not (live_in is None)) and al_truthy(xa_air_ra_ae_any_abn_p(ae_list, blks, order, blk_spans))) else xa_air_ra_build_scrub_plan(ae_list, ivs, final_loc_map, target, None))))
    parcopies = (
        None
        if (al_truthy(skip_parcopy_p) or (not al_truthy(xa_air_ra_has_any_ecs_p(order, blks))))
        else (
            lambda resv:
                (
                    lambda tmp_reg:
                        (
                            lambda vrep_m:
                                xa_air_ra_resolve_all_parcopies(order, blks, final_loc_map, vrep_m, tmp_reg, None)
                        )(xa_air_ra_build_simd_vrep_map(vregs, 0, nv, {}))
                )(("r11" if (resv is None) else head(resv)))
        )(xa_air_ra_tgt_reserved(target))
    )
    return [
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

# Accumulates 16-byte-aligned stack offsets for constant-sized `l.alloca` instructions in one AIR block.
def xa_air_ra_scan_allocas_insts(insts, i, n, tot, offs_m):
    if (i >= n):
        return cons(tot, offs_m)
    else:
        inst = xa_air_v_inst_at(insts, i)
        opstr = str(xa_air_inst_op(inst))
        if al_equal(opstr, "l.alloca"):
            dsts = xa_air_inst_dsts(inst)
            args = xa_air_inst_args(inst)
            d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
            a0 = (head(args) if pairp(args) else None)
            sz = (
                xa_air_v_op_arg1(a0)
                if ((not (a0 is None)) and al_eq(xa_air_v_op_tag(a0), sym("imm-i")))
                else 0
            )
            asz = (xa_air_ra_align_up(sz, 16) if (sz > 0) else 0)
            if ((not (d0 is None)) and (asz > 0)):
                return xa_air_ra_scan_allocas_insts(insts, al_wrap((i + 1)), n, al_wrap((tot + asz)), map_put(offs_m, d0, tot))
            else:
                return xa_air_ra_scan_allocas_insts(insts, al_wrap((i + 1)), n, tot, offs_m)
        else:
            return xa_air_ra_scan_allocas_insts(insts, al_wrap((i + 1)), n, tot, offs_m)

# Scans all AIR blocks to compute total static `l.alloca` bytes and per-destination stack offsets.
def xa_air_ra_scan_allocas_blks(blocks, b, nb, tot, offs_m):
    if (b >= nb):
        return cons(tot, offs_m)
    else:
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        res = xa_air_ra_scan_allocas_insts(insts, 0, xa_air_v_ninsts(insts), tot, offs_m)
        return xa_air_ra_scan_allocas_blks(blocks, al_wrap((b + 1)), nb, head(res), tail(res))

# Entry point computing `(total-bytes . dst-offset-map)` for fixed-size `l.alloca` buffers in an AIR function.
def xa_air_ra_scan_allocas(fn):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_ra_scan_allocas_blks(blocks, 0, xa_air_v_nblks(blocks), 0, {})

# Detects trivial single-block functions (no edges, edge copies, or catch) that can bypass RPO and liveness.
def xa_air_ra_single_blk_p(mfn):
    blks = mfn[3]
    if (not al_num_eq(al_len(blks), 1)):
        return None
    else:
        blk0 = blks[0]
        return (
            al_bool((blk0[5] is None)) and
            (
                al_bool((blk0[6] is None)) and
                (al_bool((mfn[5] is None)) and al_bool((not al_truthy(blk0[7]))))
            )
        )

# Returns true if a call has any overflow/unfixed use operand requiring backend staging slots.
def xa_air_ra_uses_has_unfixed_p(uses):
    if (uses is None):
        return None
    else:
        con = head(uses)[2]
        if (pairp(con) and al_eq(head(con), sym("fixed"))):
            return xa_air_ra_uses_has_unfixed_p(tail(uses))
        else:
            return True

# Checks whether any instruction in a block may need backend staging slots (which prevents unlocking root regs for raw ints).
def xa_air_ra_insts_may_stage_p(minsts, i, n):
    if (i >= n):
        return None
    else:
        mi = al_vec_ref(minsts, i)
        op = mi[0]
        fl = mi[4]
        if (al_equal(op, "tailcall.clo") or
            (al_equal(op, "tailcall.rt") and
                ((not al_num_eq((fl & 1), 0)) or al_truthy(xa_air_ra_uses_has_unfixed_p(mi[1])))) or
            (al_equal(op, "trap") and (not al_num_eq((fl & 1), 0))) or
            al_equal(op, "call.clo") or
            (al_equal(op, "call.rt") and al_truthy(xa_air_ra_uses_has_unfixed_p(mi[1]))) or
            al_equal(op, "h.mv.call") or
            al_equal(op, "h.arena.exit") or
            al_equal(op, "h.clo.new") or
            al_equal(op, "l.alloc") or
            al_equal(op, "l.alloc.fill")):
            return True
        else:
            return xa_air_ra_insts_may_stage_p(minsts, al_wrap((i + 1)), n)

# Scans all MIR blocks to detect whether any instruction requires backend argument/call staging.
def xa_air_ra_blks_may_stage_p(blks, i, n):
    if (i >= n):
        return None
    else:
        minsts = (al_vec_ref(blks, i))[4]
        if al_truthy(xa_air_ra_insts_may_stage_p(minsts, 0, al_len(minsts))):
            return True
        else:
            return xa_air_ra_blks_may_stage_p(blks, al_wrap((i + 1)), n)

# Returns true if the MIR function contains ops that may stage through root-reserved areas.
def xa_air_ra_mfn_may_stage_p(mfn):
    blks = mfn[3]
    return xa_air_ra_blks_may_stage_p(blks, 0, al_len(blks))

# True when no vreg used by minsts[i..n) is live into the block (each use reads a value defined earlier in it).
def xa_air_ra_minsts_no_live_in_p(minsts, i, n, defs):
    if (i >= n):
        return True
    else:
        mi = al_vec_ref(minsts, i)
        if al_truthy(xa_air_ra_opnds_defined_p(mi[1], defs)):
            return xa_air_ra_minsts_no_live_in_p(minsts, al_wrap((i + 1)), n, xa_air_ra_opnds_add_defs(mi[2], defs))
        else:
            return None

# True when every operand's vreg is in the `defs` set.
def xa_air_ra_opnds_defined_p(opnds, defs):
    if (opnds is None):
        return True
    elif (head(opnds)[1] in defs):
        return xa_air_ra_opnds_defined_p(tail(opnds), defs)
    else:
        return None

# Adds every operand's vreg to the `defs` set.
def xa_air_ra_opnds_add_defs(opnds, defs):
    if (opnds is None):
        return defs
    else:
        return xa_air_ra_opnds_add_defs(tail(opnds), map_put(defs, head(opnds)[1], True))

# A non-entry, non-handler cold block with no successors, parameters or live-in vregs (an error exit such as a
# never-returning runtime call then `ret nil`, or a bare `trap`): moving it to the end lengthens no live interval.
def xa_air_ra_sinkable_exit_p(blk, bid, cold_v):
    return (
        (
            (
                (
                    (
                        (lambda minsts: xa_air_ra_minsts_no_live_in_p(minsts, 0, al_len(minsts), {}))(blk[4])
                        if al_truthy(al_vec_ref(cold_v, bid))
                        else None
                    )
                    if (not al_truthy(blk[7]))
                    else None
                )
                if (blk[3] is None)
                else None
            )
            if (blk[5] is None)
            else None
        )
        if (not al_num_eq(bid, 0))
        else None
    )

# Stable partition of a block order into the kept blocks followed by the sinkable exit blocks.
def xa_air_ra_sink_exits_loop(ord, blks, cold_v, keep, sink):
    if (ord is None):
        if (sink is None):
            return reverse(keep)
        else:
            return xa_append_fast(reverse(keep), reverse(sink))
    else:
        bid = head(ord)
        if al_truthy(xa_air_ra_sinkable_exit_p(al_vec_ref(blks, bid), bid, cold_v)):
            return xa_air_ra_sink_exits_loop(tail(ord), blks, cold_v, keep, cons(bid, sink))
        else:
            return xa_air_ra_sink_exits_loop(tail(ord), blks, cold_v, cons(bid, keep), sink)

# RA/emission block order: reverse postorder with use-free cold exits last (their calls leave hot intervals) and cold
# traps reading live values right after their only predecessor (e.g. a failed parameter guard ends its live range).
def xa_air_ra_lin_order(mfn):
    blks = mfn[3]
    cold_v = xa_air_ra_rpo_cold_vec_loop(blks, 0, al_len(blks), None)
    ord0 = xa_air_ra_sink_exits_loop(xa_air_ra_rpo_order_cv(mfn, cold_v), blks, cold_v, None, None)
    cands = xa_air_ra_trap_cands(ord0, blks, cold_v, None)
    if (cands is None):
        return ord0
    else:
        nb = al_len(blks)
        want = xa_air_ra_liv_wl_init(cands, nb)
        preds = xa_air_ra_unique_preds_loop(blks, 0, nb, want, {})
        e0 = xa_air_ra_bset_new(nb)
        hm = xa_air_ra_trap_hoist_map(ord0, blks, want, preds, cold_v, e0, e0, {}, 0)
        if al_num_eq(hm[0], 0):
            return ord0
        else:
            return xa_air_ra_hoist_traps_loop(ord0, hm[1], hm[2], hm[3], None)

# Maps each block id of the block set `want` (xa-air-ra-bset-new) to its only predecessor, or -1 when it has several
# (from every block's successor list).
def xa_air_ra_unique_preds_loop(blks, i, n, want, m):
    if (i >= n):
        return m
    else:
        return xa_air_ra_unique_preds_loop(blks, al_wrap((i + 1)), n, want, xa_air_ra_unique_preds_succs((al_vec_ref(blks, i))[5], i, n, want, m))

# Records predecessor `p` for each successor in `succs` that is a block id below `n` in the block set `want` (a second
# distinct predecessor turns the entry into -1).
def xa_air_ra_unique_preds_succs(succs, p, n, want, m):
    if (succs is None):
        return m
    else:
        s = head(succs)
        if (not ((s >= 0) and (s < n) and al_truthy(xa_air_ra_bset_has(want, s)))):
            return xa_air_ra_unique_preds_succs(tail(succs), p, n, want, m)
        else:
            cur = m.get(s)
            return xa_air_ra_unique_preds_succs(tail(succs), p, n, want, (map_put(m, s, p) if (cur is None) else (m if al_num_eq(cur, p) else map_put(m, s, -1))))

# The blocks of `ord` passing the predecessor-independent tests of xa-air-ra-hoistable-trap-p (cold `trap` exits
# without successors, parameters or handler role), consed onto `acc`.
def xa_air_ra_trap_cands(ord, blks, cold_v, acc):
    if (ord is None):
        return acc
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        minsts = blk[4]
        nm = al_len(minsts)
        return xa_air_ra_trap_cands(tail(ord), blks, cold_v, (
            cons(bid, acc)
            if ((not al_num_eq(bid, 0)) and
                (nm > 0) and
                al_truthy(al_vec_ref(cold_v, bid)) and
                (blk[5] is None) and
                (blk[3] is None) and
                (not al_truthy(blk[7])) and
                al_equal((al_vec_ref(minsts, al_wrap((nm - 1))))[0], "trap"))
            else acc
        ))

# A cold `trap` exit reading live-in values, with one predecessor, no successors, parameters or handler role, and
# no call/safepoint/arena/catch op (flags 243): moving it after its predecessor makes no interval cross a call.
def xa_air_ra_hoistable_trap_p(blk, bid, preds, cold_v):
    minsts = blk[4]
    nm = al_len(minsts)
    tm = (al_vec_ref(minsts, al_wrap((nm - 1))) if (nm > 0) else None)
    p = preds.get(bid)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    numberp(p) and
                                    (
                                        al_bool((p >= 0)) and
                                        (
                                            al_bool((not al_truthy(xa_air_ra_minsts_flag_p(minsts, 0, nm, 243)))) and
                                            al_bool((not al_truthy(xa_air_ra_minsts_no_live_in_p(minsts, 0, nm, {}))))
                                        )
                                    )
                                )
                                if al_truthy(al_vec_ref(cold_v, bid))
                                else None
                            )
                            if (not al_truthy(blk[7]))
                            else None
                        )
                        if (blk[3] is None)
                        else None
                    )
                    if (blk[5] is None)
                    else None
                )
                if al_equal(tm[0], "trap")
                else None
            )
            if (not (tm is None))
            else None
        )
        if (not al_num_eq(bid, 0))
        else None
    )

# True when some MIR instruction in minsts[i..n) has a bit of `mask` set in its flags.
def xa_air_ra_minsts_flag_p(minsts, i, n, mask):
    if (i >= n):
        return None
    elif (not al_num_eq(((al_vec_ref(minsts, i))[4] & mask), 0)):
        return True
    else:
        return xa_air_ra_minsts_flag_p(minsts, al_wrap((i + 1)), n, mask)

# Hoisted trap blocks of `ord` as `(vec k hs ps pm)`: their count `k`, their block set `hs`, the block set `ps` of the
# predecessors to place traps right after and, per such predecessor, the traps (`pm`); only the candidate blocks of the
# block set `want` (xa-air-ra-trap-cands) can pass xa-air-ra-hoistable-trap-p.
def xa_air_ra_trap_hoist_map(ord, blks, want, preds, cold_v, hs, ps, pm, k):
    if (ord is None):
        return [k, hs, ps, pm]
    else:
        bid = head(ord)
        if (al_truthy(xa_air_ra_bset_has(want, bid)) and
            al_truthy(xa_air_ra_hoistable_trap_p(al_vec_ref(blks, bid), bid, preds, cold_v))):
            p = preds.get(bid)
            return xa_air_ra_trap_hoist_map(tail(ord), blks, want, preds, cold_v, xa_air_ra_bset_add(hs, bid), (ps if al_truthy(xa_air_ra_bset_has(ps, p)) else xa_air_ra_bset_add(ps, p)), map_put(pm, p, cons(bid, pm.get(p))), al_wrap((k + 1)))
        else:
            return xa_air_ra_trap_hoist_map(tail(ord), blks, want, preds, cold_v, hs, ps, pm, k)

# Rebuilds the block order without the hoisted traps (block set `hs`), placing each predecessor's traps (`pm`, keyed
# by the block set `ps`) right after it.
def xa_air_ra_hoist_traps_loop(ord, hs, ps, pm, acc):
    if (ord is None):
        return reverse(acc)
    else:
        bid = head(ord)
        if al_truthy(xa_air_ra_bset_has(hs, bid)):
            return xa_air_ra_hoist_traps_loop(tail(ord), hs, ps, pm, acc)
        else:
            hl = (pm.get(bid) if al_truthy(xa_air_ra_bset_has(ps, bid)) else None)
            return xa_air_ra_hoist_traps_loop(tail(ord), hs, ps, pm, (cons(bid, acc) if (hl is None) else xa_append_fast(hl, cons(bid, acc))))

# Main full linear-scan register allocator: runs RPO, liveness (with fast-mode DoS fallback), intervals, allocation, and frame finalization.
def xa_air_ra_allocate_opts(mfn, target, need_moves_p):
    if al_truthy(xa_air_ra_single_blk_p(mfn)):
        order = [0]
        empty_v = xa_air_list_to_vec([None])
        ivinfo = xa_air_ra_build_intervals_tgt(mfn, order, empty_v, empty_v, True, target)
        ivs = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(ivinfo), mfn, target)
        sorted_ivs = xa_air_ra_sort(ivs, sym("iv-start"))
        clob_map = xa_air_ra_clob_map_with_soft(xa_air_ra_ivinfo_clob_map(ivinfo), xa_air_ra_ivinfo_soft(ivinfo))
        allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, None, xa_air_ra_ivinfo_safepoints(ivinfo))
        allow_raw_root_p = (
            al_bool((not al_truthy(allow_gc_p))) and
            al_bool((not al_truthy(xa_air_ra_mfn_may_stage_p(mfn))))
        )
        st = xa_air_ra_ls_run(sorted_ivs, xa_air_ra_lx_context(target, clob_map, allow_gc_p, allow_raw_root_p, True, None, sorted_ivs), target, None)
        homes = xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, al_bool((not al_equal(xa_air_ra_tgt_name(target), "aarch64"))))
        return xa_air_ra_finalize_frame_and_res_used(sym("full"), mfn, target, order, ivinfo, ivs, homes[0], homes[1], homes[2], homes[3], True, need_moves_p, st[4])
    else:
        order = xa_air_ra_lin_order(mfn)
        liv = xa_air_ra_liveness(mfn, order, 0)
        if (not (nth(3, liv) is None)):
            return xa_air_ra_allocate_fast_opts(mfn, target, need_moves_p)
        else:
            live_in = nth(0, liv)
            live_out = nth(1, liv)
            has_arena_p = (nth(4, liv) if (xa_list_len(liv) > 4) else True)
            ivinfo = xa_air_ra_build_intervals_tgt_opt(mfn, order, live_in, live_out, None, target, has_arena_p)
            ivs = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(ivinfo), mfn, target)
            sorted_ivs = xa_air_ra_sort(ivs, sym("iv-start"))
            clob_map = xa_air_ra_clob_map_with_soft(xa_air_ra_ivinfo_clob_map(ivinfo), xa_air_ra_ivinfo_soft(ivinfo))
            allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, True, xa_air_ra_ivinfo_safepoints(ivinfo))
            allow_raw_root_p = (
                al_bool((not al_truthy(allow_gc_p))) and
                al_bool((not al_truthy(xa_air_ra_mfn_may_stage_p(mfn))))
            )
            st = xa_air_ra_ls_run(sorted_ivs, xa_air_ra_lx_loop_cx(
                xa_air_ra_lx_context(target, clob_map, allow_gc_p, allow_raw_root_p, True, xa_air_ra_lx_raw_pressure(sorted_ivs, target, allow_raw_root_p, order, mfn[3], xa_air_ra_ivinfo_blk_spans(ivinfo)), sorted_ivs),
                target,
                order,
                mfn[3],
                xa_air_ra_ivinfo_blk_spans(ivinfo),
                al_len(mfn[2]),
                sorted_ivs
            ), target, [sym("lazy"), order, mfn[3], mfn[2]])
            homes = xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, al_bool((not al_equal(xa_air_ra_tgt_name(target), "aarch64"))))
            return xa_air_ra_finalize_frame_and_res_live(sym("full"), mfn, target, order, ivinfo, ivs, homes[0], homes[1], homes[2], homes[3], None, need_moves_p, st[4], live_in)

# Full linear-scan register allocator entry point with move-list generation enabled.
def xa_air_ra_allocate(mfn, target):
    return xa_air_ra_allocate_opts(mfn, target, True)

# True when an `h.const` operand is a cheap immutable constant one instruction materializes on `tname`: nil, a small
# fixnum (imm32 on x86-64, movz/movn on AArch64), or on x86-64 a 1-insn RIP-relative global (`imm-t`, `imm-sym`, `""`).
def xa_air_ra_remat_imm_p(a, tname):
    if (not pairp(a)):
        return None
    elif al_eq(head(a), sym("imm-nil")):
        return True
    elif (al_equal(tname, "x86-64") and
        (al_eq(head(a), sym("imm-t")) or
            al_eq(head(a), sym("imm-sym")) or
            (al_eq(head(a), sym("imm-str")) and
                pairp(tail(a)) and
                stringp(nth(1, a)) and
                al_num_eq(al_len(nth(1, a)), 0)))):
        return True
    elif (al_eq(head(a), sym("imm-i")) and pairp(tail(a)) and numberp(nth(1, a))):
        n = nth(1, a)
        if al_equal(tname, "x86-64"):
            return (al_bool((n >= -268435456)) and al_bool((n < 268435456)))
        else:
            return (al_bool((n >= -8192)) and al_bool((n < 8192)))
    else:
        return None

# True when adjacent x86-64 AIR-L instructions `ins` and `ins2` form a fusible `l.mul`+`l.umulh`/`l.mulh` pair.
# local
def xa_air_ra_remat_mul_pair_p(op, args, ins2):
    op2 = str(xa_air_inst_op(ins2))
    a2 = xa_air_inst_args(ins2)
    return (
        (
            (al_equal(op, "l.mul") and (al_equal(op2, "l.umulh") or al_equal(op2, "l.mulh"))) or
            ((al_equal(op, "l.umulh") or al_equal(op, "l.mulh")) and al_equal(op2, "l.mul"))
        ) and
        (
            pairp(args) and
            (
                pairp(tail(args)) and
                (
                    pairp(a2) and
                    (
                        pairp(tail(a2)) and
                        (
                            (al_equal(head(args), head(a2)) and al_equal(nth(1, args), nth(1, a2))) or
                            (al_equal(head(args), nth(1, a2)) and al_equal(nth(1, args), head(a2)))
                        )
                    )
                )
            )
        )
    )

# Scans one block for rematerializable constant definitions (`name -> inst`) and for names that must stay
# unsplit (referenced by a fact, pinned `h.refine`, fusible x86-64 `l.mul`+`l.umulh`/`l.mulh` pair, or defined twice).
def xa_air_ra_remat_scan_insts(insts, i: int, n: int, tname, defs, bad):
    if (i >= n):
        return [defs, bad]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        pinned = (
            True
            if al_equal(op, "h.refine")
            else (
                (
                    xa_air_ra_remat_mul_pair_p(op, args, al_vec_ref(insts, al_wrap((i + 1))))
                    if (al_wrap((i + 1)) < n)
                    else None
                )
                if al_equal(tname, "x86-64")
                else None
            )
        )
        bad1 = xa_air_ra_remat_mark_bad(xa_air_ra_remat_fact_vars(xa_air_inst_facts(ins), None), (xa_air_ra_remat_arg_vars(args, None) if al_truthy(pinned) else None), bad)
        cand = al_or(
            (
                (
                    (
                        (
                            (
                                (xa_air_ra_remat_imm_p(head(args), tname) if (tail(args) is None) else None)
                                if pairp(args)
                                else None
                            )
                            if al_equal(str(nth(1, head(dsts))), "val")
                            else None
                        )
                        if (tail(dsts) is None)
                        else None
                    )
                    if pairp(dsts)
                    else None
                )
                if al_equal(op, "h.const")
                else None
            ),
            lambda: al_or(
                xa_air_ra_remat_f64_p(op, dsts, args, tname),
                lambda: xa_air_ra_remat_i64_p(op, dsts, args, tname)
            )
        )
        dn = (nth(0, head(dsts)) if al_truthy(cand) else None)
        return xa_air_ra_remat_scan_insts(insts, al_wrap((i + 1)), n, tname, (map_put(defs, dn, ins) if (al_truthy(cand) and (not (dn in defs))) else defs), (map_put(bad1, dn, True) if (al_truthy(cand) and (dn in defs)) else bad1))

# Variable names mentioned by `len-of` facts.
def xa_air_ra_remat_fact_vars(facts, acc):
    if (facts is None):
        return acc
    elif (pairp(head(facts)) and pairp(tail(head(facts))) and stringp(nth(1, head(facts)))):
        return xa_air_ra_remat_fact_vars(tail(facts), cons(nth(1, head(facts)), acc))
    else:
        return xa_air_ra_remat_fact_vars(tail(facts), acc)

# Variable names referenced directly by an operand list.
def xa_air_ra_remat_arg_vars(args, acc):
    if (args is None):
        return acc
    elif (pairp(head(args)) and al_eq(head(head(args)), sym("var"))):
        return xa_air_ra_remat_arg_vars(tail(args), cons(nth(1, head(args)), acc))
    else:
        return xa_air_ra_remat_arg_vars(tail(args), acc)

# Adds two name lists to the must-not-split set.
def xa_air_ra_remat_mark_bad(xs, ys, bad):
    if (not (xs is None)):
        return xa_air_ra_remat_mark_bad(tail(xs), ys, map_put(bad, head(xs), True))
    elif (not (ys is None)):
        return xa_air_ra_remat_mark_bad(None, tail(ys), map_put(bad, head(ys), True))
    else:
        return bad

# Scans every block, returning `(defs bad)` as in xa-air-ra-remat-scan-insts.
def xa_air_ra_remat_scan_blks(blocks, b: int, nb: int, tname, defs, bad):
    if (b >= nb):
        return [defs, bad]
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_ra_remat_scan_insts(insts, 0, al_len(insts), tname, defs, bad)
        return xa_air_ra_remat_scan_blks(blocks, al_wrap((b + 1)), nb, tname, nth(0, r), nth(1, r))

# Names of spilled vregs (stack-slot locations in `loc-map`) that are rematerializable constants.
def xa_air_ra_remat_spilled(vregs, i: int, n: int, loc_map, defs, bad, acc):
    if (i >= n):
        return acc
    else:
        vr = al_vec_ref(vregs, i)
        nm = vr[1]
        loc = loc_map.get(vr[0])
        return xa_air_ra_remat_spilled(vregs, al_wrap((i + 1)), n, loc_map, defs, bad, (
            map_put(acc, nm, True)
            if (al_truthy(xa_air_ra_any_slot_p(loc)) and (nm in defs) and (not (nm in bad)))
            else acc
        ))

# Rewrites the variables of an edge-argument list through the clone map `cm` (name -> clone name).
def xa_air_ra_remat_subst_vars(args, cm, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        return xa_air_ra_remat_subst_vars(tail(args), cm, cons(
            (
                [sym("var"), cm.get(nth(1, a))]
                if (pairp(a) and al_eq(head(a), sym("var")) and (nth(1, a) in cm))
                else a
            ),
            acc
        ))

# Rewrites a `blk-ref` operand's edge arguments through the clone map.
def xa_air_ra_remat_subst_blkref(r, cm):
    if (pairp(r) and al_eq(head(r), sym("blk-ref"))):
        return [sym("blk-ref"), nth(1, r), xa_air_ra_remat_subst_vars(nth(2, r), cm, None)]
    else:
        return r

# Rewrites one operand list, replacing references to split names by the clone names in `cm` (name -> clone).
def xa_air_ra_remat_subst_args(args, cm, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        na = (a if (not pairp(a)) else ([sym("var"), cm.get(nth(1, a))] if (al_eq(head(a), sym("var")) and (nth(1, a) in cm)) else (xa_air_ra_remat_subst_blkref(a, cm) if al_eq(head(a), sym("blk-ref")) else ([sym("sw-arm"), nth(1, a), xa_air_ra_remat_subst_blkref(nth(2, a), cm)] if al_eq(head(a), sym("sw-arm")) else a))))
        return xa_air_ra_remat_subst_args(tail(args), cm, cons(na, acc))

# For the split names referenced by `args`, emits one fresh clone of each constant onto `acc` (reversed instruction
# list) and returns `(acc clone-map taken)`.
def xa_air_ra_remat_clones(vns, split, defs, valtbl, taken, acc, cm):
    if (vns is None):
        return [acc, cm, taken]
    elif ((not (head(vns) in split)) or (head(vns) in cm)):
        return xa_air_ra_remat_clones(tail(vns), split, defs, valtbl, taken, acc, cm)
    else:
        vn = head(vns)
        ci = defs.get(vn)
        nn = xa_air_ra_remat_fresh(vn, 0, valtbl, taken)
        clone = xa_air_mk_inst(
            [[nn, nth(1, head(xa_air_inst_dsts(ci)))]],
            xa_air_inst_op(ci),
            xa_air_inst_args(ci),
            xa_air_inst_facts(ci),
            xa_air_inst_src(ci),
            xa_air_inst_attrs(ci)
        )
        return xa_air_ra_remat_clones(tail(vns), split, defs, valtbl, map_put(taken, nn, True), cons(clone, acc), map_put(cm, vn, nn))

# Fresh clone name `vn_rmK` absent from the value table and from names already taken.
def xa_air_ra_remat_fresh(vn, k: int, valtbl, taken):
    cand = (vn + ("_rm" + number_to_string(k)))
    if ((cand in valtbl) or (cand in taken)):
        return xa_air_ra_remat_fresh(vn, al_wrap((k + 1)), valtbl, taken)
    else:
        return cand

# All variable names referenced by an operand list, including edge arguments and switch arms (worklist walk).
def xa_air_ra_remat_all_vars(args, acc):
    if (args is None):
        return acc
    else:
        a = head(args)
        if (not pairp(a)):
            return xa_air_ra_remat_all_vars(tail(args), acc)
        elif al_eq(head(a), sym("var")):
            return xa_air_ra_remat_all_vars(tail(args), cons(nth(1, a), acc))
        elif al_eq(head(a), sym("blk-ref")):
            return xa_air_ra_remat_all_vars(xa_append_fast(nth(2, a), tail(args)), acc)
        elif al_eq(head(a), sym("sw-arm")):
            return xa_air_ra_remat_all_vars(cons(nth(2, a), tail(args)), acc)
        else:
            return xa_air_ra_remat_all_vars(tail(args), acc)

# Splits one block: drops the split constants' original definitions and clones them before every use.
# Returns `(new-insts-vec new-term taken)`.
def xa_air_ra_remat_blk_insts(insts, i: int, n: int, term, split, defs, valtbl, taken, acc):
    if (i >= n):
        r = xa_air_ra_remat_clones(xa_air_ra_remat_all_vars(xa_air_term_args(term), None), split, defs, valtbl, taken, acc, {})
        return [
            xa_air_list_to_vec(reverse(nth(0, r))),
            (
                term
                if al_num_eq(al_len(nth(1, r)), 0)
                else xa_air_mk_term(
                    xa_air_term_op(term),
                    xa_air_ra_remat_subst_args(xa_air_term_args(term), nth(1, r), None),
                    xa_air_term_src(term),
                    xa_air_term_attrs(term)
                )
            ),
            nth(2, r)
        ]
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        self = (pairp(dsts) and (al_bool((tail(dsts) is None)) and al_bool((nth(0, head(dsts)) in split))))
        if al_truthy(self):
            return xa_air_ra_remat_blk_insts(insts, al_wrap((i + 1)), n, term, split, defs, valtbl, taken, acc)
        else:
            args = xa_air_inst_args(ins)
            r = xa_air_ra_remat_clones(xa_air_ra_remat_all_vars(args, None), split, defs, valtbl, taken, acc, {})
            nins = (
                ins
                if al_num_eq(al_len(nth(1, r)), 0)
                else xa_air_mk_inst(
                    dsts,
                    xa_air_inst_op(ins),
                    xa_air_ra_remat_subst_args(args, nth(1, r), None),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            )
            return xa_air_ra_remat_blk_insts(insts, al_wrap((i + 1)), n, term, split, defs, valtbl, nth(2, r), cons(nins, nth(0, r)))

# Splits every block of a function.
def xa_air_ra_remat_blks(blocks, b: int, nb: int, split, defs, valtbl, taken, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_ra_remat_blk_insts(insts, 0, al_len(insts), xa_air_blk_term(blk), split, defs, valtbl, taken, None)
        return xa_air_ra_remat_blks(blocks, al_wrap((b + 1)), nb, split, defs, valtbl, nth(2, r), cons(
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

# Rematerialization rewrite of AIR-L function `air-fn` after allocation `ra-res` of its MIR `mfn` on `target`:
# returns the split function when spilled remat constants (or x86-64 split-reg `(l.val.bits fix)` copies in
# `i64`-spilling arena-free loops) fit the retry cost bound xa-air-ra-remat-vregs-per-slot, else nil.
def xa_air_ra_remat_fn(air_fn, mfn, ra_res, target):
    vregs = mfn[2]
    loc_map = xa_air_ra_res_loc_map(ra_res)
    if (not al_truthy(xa_air_ra_remat_any_val_slot_p(vregs, 0, al_len(vregs), loc_map))):
        return None
    else:
        blocks = xa_air_fn_blocks(air_fn)
        nb = al_len(blocks)
        tname = xa_air_ra_tgt_name(target)
        sc = xa_air_ra_remat_scan_blks(blocks, 0, nb, tname, {}, {})
        split0 = (
            {}
            if al_num_eq(al_len(nth(0, sc)), 0)
            else xa_air_ra_remat_spilled(vregs, 0, al_len(vregs), loc_map, nth(0, sc), nth(1, sc), {})
        )
        bi0 = xa_air_fn_blkidx(air_fn)
        bmap = (
            bi0
            if (mapp(bi0) and al_num_eq(al_len(bi0), nb))
            else xa_air_ra_bridge_blk_map_loop(blocks, 0, nb, {})
        )
        has_loop = xa_air_opt_licm_has_retreat_p(blocks, 0, nb, bmap)
        aug = (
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
            if (al_equal(tname, "x86-64") and al_truthy(has_loop))
            else cons(nth(0, sc), split0)
        )
        defs = head(aug)
        split1 = tail(aug)
        split = (
            split1
            if al_num_eq(al_len(split1), 0)
            else xa_air_ra_remat_filter_i64(blocks, nb, defs, split1)
        )
        ns = al_len(split)
        nv = al_len(vregs)
        cap_ok = (
            (
                True
                if (nv <= al_wrap((xa_air_ra_remat_vregs_per_slot() * ns)))
                else (
                    (al_bool((nv <= 2048)) and al_bool((nv <= al_wrap((1024 * ns)))))
                    if al_truthy(has_loop)
                    else None
                )
            )
            if (ns > 0)
            else None
        )
        if (not al_truthy(cap_ok)):
            return None
        else:
            return xa_air_opt_rebuild_fn(
                air_fn,
                xa_air_ra_remat_blks(blocks, 0, nb, split, defs, xa_air_fn_valtbl(air_fn), {}, None)
            )

# Cost bound of the spill-driven retry (max vregs per remat slot so large single-spill functions skip doubling RA time).
def xa_air_ra_remat_vregs_per_slot() -> int:
    return 48

# True when some `val`, `f64`, or `i64` vreg was given a stack slot (the kinds a rematerializable constant can be).
def xa_air_ra_remat_any_val_slot_p(vregs, i: int, n: int, loc_map):
    if (i >= n):
        return None
    elif al_truthy((
        lambda rep:
            (
                xa_air_ra_any_slot_p(loc_map.get((al_vec_ref(vregs, i))[0]))
                if (al_equal(rep, "val") or al_equal(rep, "f64") or al_equal(rep, "i64"))
                else None
            )
    )((al_vec_ref(vregs, i))[2])):
        return True
    else:
        return xa_air_ra_remat_any_val_slot_p(vregs, al_wrap((i + 1)), n, loc_map)

# True when the rematerialized allocation `ra1` is no worse than `ra0`: a frame no larger (fewer slots).
def xa_air_ra_remat_better_p(ra0, ra1):
    return al_bool((xa_air_ra_res_total_frame_bytes(ra1) <= xa_air_ra_res_total_frame_bytes(ra0)))

# True for AIR-L calls and the region/safepoint ops that stay `h.*` after lowering, across which a live `val` needs a
# root register or a GC slot. A heuristic only: cloning a constant is correct wherever its uses are. The inline
# `l.alloc` fast path keeps registers (its slow path saves them through the RA save plan).
def xa_air_ra_remat_sp_op_p(op):
    if (al_len(op) < 4):
        return None
    elif al_num_eq(al_at(op, 0), 99):
        return (al_bool(al_num_eq(al_at(op, 1), 97)) and al_bool(al_num_eq(al_at(op, 2), 108)))
    elif al_num_eq(al_at(op, 0), 104):
        return (al_equal(op, "h.arena.exit") or (al_equal(op, "h.catch.exit") or al_equal(op, "h.mv.call")))
    else:
        return None

# Marks a list of variable names into unique `!map` `bad`.
# local
# !unique: bad: !map, -> !map
def xa_air_ra_remat_mark_bad_u(xs, ys, bad: dict[Any, Any]) -> dict[Any, Any]:
    if pairp(xs):
        return xa_air_ra_remat_mark_bad_u(tail(xs), ys, map_put(bad, head(xs), True))
    elif pairp(ys):
        return xa_air_ra_remat_mark_bad_u(None, tail(ys), map_put(bad, head(ys), True))
    else:
        return bad

# Fused single-pass pre-split scanner: collects remat `defs`, `bad`, `(b . k)` safepoint `defpos`, per-block safepoint
# `totals` (`!i64-vec`), and `any-sp` in one pass over all blocks with zero persistent HAMT churn.
# local
# !unique: defs: !map, bad: !map, defpos: !map, totals: !i64-vec
def xa_air_ra_remat_pre_scan(blocks: list[Any], b: int, nb: int, i: int, insts, ni: int, k: int, tname, defs: dict[Any, Any], bad: dict[Any, Any], defpos: dict[Any, Any], totals: list[int], any_sp):
    if (i < ni):
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        pinned = al_equal(op, "h.refine")
        fvars = xa_air_ra_remat_fact_vars(xa_air_inst_facts(ins), None)
        pvars = (xa_air_ra_remat_arg_vars(args, None) if al_truthy(pinned) else None)
        cand = al_or(
            (
                (
                    (
                        (
                            (
                                (xa_air_ra_remat_imm_p(head(args), tname) if (tail(args) is None) else None)
                                if pairp(args)
                                else None
                            )
                            if al_truthy((lambda dt: al_equal((dt if stringp(dt) else str(dt)), "val"))(nth(1, head(dsts))))
                            else None
                        )
                        if (tail(dsts) is None)
                        else None
                    )
                    if pairp(dsts)
                    else None
                )
                if al_equal(op, "h.const")
                else None
            ),
            lambda: xa_air_ra_remat_f64_p(op, dsts, args, tname)
        )
        dn = (nth(0, head(dsts)) if al_truthy(cand) else None)
        dup = (al_bool((dn in defs)) if al_truthy(cand) else None)
        sp = xa_air_ra_remat_sp_op_p(op)
        nk = (al_wrap((k + 1)) if al_truthy(sp) else k)
        return xa_air_ra_remat_pre_scan(blocks, b, nb, al_wrap((i + 1)), insts, ni, nk, tname, (map_put(defs, dn, ins) if (al_truthy(cand) and (not al_truthy(dup))) else defs), (
            lambda b1:
                (map_put(b1, dn, True) if al_truthy(dup) else b1)
        )((
                bad
                if ((fvars is None) and (pvars is None))
                else xa_air_ra_remat_mark_bad_u(fvars, pvars, bad)
            )), (
            map_put(defpos, dn, cons(al_wrap((b - 1)), k))
            if (al_truthy(cand) and (not al_truthy(dup)))
            else defpos
        ), totals, (any_sp if al_truthy(any_sp) else sp))
    elif (b >= nb):
        return [defs, bad, defpos, (i64_vec_set(totals, al_wrap((b - 1)), k) if (b > 0) else totals), any_sp]
    else:
        is_ = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_ra_remat_pre_scan(blocks, al_wrap((b + 1)), nb, 0, is_, al_len(is_), 0, tname, defs, bad, defpos, (i64_vec_set(totals, al_wrap((b - 1)), k) if (b > 0) else totals), any_sp)

# Adds to unique `!map` `split` every candidate variable in a flat `blk-ref` edge argument list.
# local
# !unique: split: !map, -> !map
def xa_air_ra_remat_sp_bargs_u(args, b: int, k: int, defpos, totals: list[int], bad, split: dict[Any, Any]) -> dict[Any, Any]:
    if (args is None):
        return split
    else:
        a = head(args)
        if (pairp(a) and al_eq(head(a), sym("var"))):
            vn = nth(1, a)
            dp = defpos.get(vn)
            cross = (
                (
                    (
                        al_bool((k > tail(dp)))
                        if al_num_eq(head(dp), b)
                        else (al_bool((k > 0)) or al_bool((al_vec_ref(totals, head(dp)) > tail(dp))))
                    )
                    if (not (vn in bad))
                    else None
                )
                if (not (dp is None))
                else None
            )
            return xa_air_ra_remat_sp_bargs_u(tail(args), b, k, defpos, totals, bad, (map_put(split, vn, True) if al_truthy(cross) else split))
        else:
            return xa_air_ra_remat_sp_bargs_u(tail(args), b, k, defpos, totals, bad, split)

# Adds to unique `!map` `split` every candidate variable referenced in operand list `args` across a safepoint.
# local
# !unique: split: !map, -> !map
def xa_air_ra_remat_sp_args_u(args, b: int, k: int, defpos, totals: list[int], bad, split: dict[Any, Any]) -> dict[Any, Any]:
    if (args is None):
        return split
    else:
        a = head(args)
        tag = (head(a) if pairp(a) else None)
        if al_eq(tag, sym("var")):
            vn = nth(1, a)
            dp = defpos.get(vn)
            cross = (
                (
                    (
                        al_bool((k > tail(dp)))
                        if al_num_eq(head(dp), b)
                        else (al_bool((k > 0)) or al_bool((al_vec_ref(totals, head(dp)) > tail(dp))))
                    )
                    if (not (vn in bad))
                    else None
                )
                if (not (dp is None))
                else None
            )
            return xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, (map_put(split, vn, True) if al_truthy(cross) else split))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, xa_air_ra_remat_sp_bargs_u(nth(2, a), b, k, defpos, totals, bad, split))
        elif (al_eq(tag, sym("sw-arm")) and pairp(nth(2, a)) and al_eq(head(nth(2, a)), sym("blk-ref"))):
            return xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, xa_air_ra_remat_sp_bargs_u(nth(2, nth(2, a)), b, k, defpos, totals, bad, split))
        else:
            return xa_air_ra_remat_sp_args_u(tail(args), b, k, defpos, totals, bad, split)

# Pass 2 over all blocks using `!map` `split` and O(1) `i64-vec` `totals`.
# local
# !unique: split: !map, -> !map
def xa_air_ra_remat_sp_split_u(blocks: list[Any], b: int, nb: int, i: int, insts, ni: int, term, k: int, defpos, totals: list[int], bad, split: dict[Any, Any]) -> dict[Any, Any]:
    if (i < ni):
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        return xa_air_ra_remat_sp_split_u(blocks, b, nb, al_wrap((i + 1)), insts, ni, term, (al_wrap((k + 1)) if al_truthy(xa_air_ra_remat_sp_op_p(op)) else k), defpos, totals, bad, xa_air_ra_remat_sp_args_u(xa_air_inst_args(ins), al_wrap((b - 1)), k, defpos, totals, bad, split))
    elif (not (term is None)):
        return xa_air_ra_remat_sp_split_u(blocks, b, nb, 0, None, 0, None, 0, defpos, totals, bad, xa_air_ra_remat_sp_args_u(xa_air_term_args(term), al_wrap((b - 1)), k, defpos, totals, bad, split))
    elif (b >= nb):
        return split
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        return xa_air_ra_remat_sp_split_u(blocks, al_wrap((b + 1)), nb, 0, is_, al_len(is_), xa_air_blk_term(blk), 0, defpos, totals, bad, split)

# Pre-allocation rematerialization: clones every cheap constant whose value is live across a call or safepoint at
# its uses (where it would otherwise occupy a root register or a GC slot; for an `f64` constant only on x86-64, which
# has no callee-saved FP register, xa-air-ra-remat-presplit-keep), so the common case needs no second
# allocation, after marking x86-64 loop-exit call blocks cold (xa-air-ra-xc-mark-exit-calls). Returns the function
# unchanged when neither applies.
def xa_air_ra_remat_presplit(air_fn0, target):
    air_fn = xa_air_ra_xc_mark_exit_calls(air_fn0, target)
    blocks = xa_air_fn_blocks(air_fn)
    nb = al_len(blocks)
    sc = (
        None
        if al_num_eq(nb, 0)
        else xa_air_ra_remat_pre_scan(blocks, 0, nb, 0, None, 0, 0, xa_air_ra_tgt_name(target), {}, {}, {}, ([0] * nb), None)
    )
    if ((sc is None) or (not al_truthy(nth(4, sc))) or al_num_eq(al_len(nth(0, sc)), 0)):
        return air_fn
    else:
        split = xa_air_ra_remat_presplit_keep_blks(
            xa_air_ra_remat_sp_split_u(blocks, 0, nb, 0, None, 0, None, 0, nth(2, sc), nth(3, sc), nth(1, sc), {}),
            nth(0, sc),
            target,
            air_fn
        )
        if al_num_eq(al_len(split), 0):
            return air_fn
        else:
            return xa_air_opt_rebuild_fn(
                air_fn,
                xa_air_ra_remat_blks(blocks, 0, nb, split, nth(0, sc), xa_air_fn_valtbl(air_fn), {}, None)
            )

