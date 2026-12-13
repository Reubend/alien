# [Alien pure view (python) | 60 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emit prologue + entry parameter setup
# Push `cnt` tagged-nil (7) qwords in a counted prologue to zero-initialize GC spill/staging slots.
def xa_be_x64_push_nil_slots(cnt, st):
    if (cnt <= 0):
        return st
    else:
        return xa_be_x64_push_nil_slots(al_wrap((cnt - 1)), xa_be_x64_emit([20, 7], st))

# Push callee-saved root GPRs directly into the counted GC frame area so GC scans and updates them.
def xa_be_x64_push_roots(regs, st):
    if (regs is None):
        return st
    else:
        return xa_be_x64_push_roots(tail(regs), xa_be_x64_emit([18, xa_be_x64_gpr_id(head(regs))], st))

# Save callee-saved GPRs to their raw rbp-relative slots in uncounted (non-GC) frames.
def xa_be_x64_save_raw_roots(pairs, st):
    if (pairs is None):
        return st
    else:
        p = head(pairs)
        rid = xa_be_x64_gpr_id(head(p))
        off = tail(p)
        return xa_be_x64_save_raw_roots(tail(pairs), xa_be_x64_emit([3, 5, off, rid], st))

# Reload callee-saved root GPRs from the counted GC slots [rbp - 16 - 8*idx] during epilogue or catch entry.
def xa_be_x64_restore_roots_counted(regs, idx, st):
    if (regs is None):
        return st
    else:
        rid = xa_be_x64_gpr_id(head(regs))
        off = xa_be_x64_gc_slot_off(idx)
        return xa_be_x64_restore_roots_counted(tail(regs), al_wrap((idx + 1)), xa_be_x64_emit([2, rid, 5, off], st))

# Reload callee-saved GPRs from their raw rbp-relative save slots in uncounted epilogues.
def xa_be_x64_restore_roots_raw(pairs, st):
    if (pairs is None):
        return st
    else:
        p = head(pairs)
        rid = xa_be_x64_gpr_id(head(p))
        off = tail(p)
        return xa_be_x64_restore_roots_raw(tail(pairs), xa_be_x64_emit([2, rid, 5, off], st))

# When (prof-fid N) is set, increment call counter xpc_N_c and record entry RDTSC into the frame.
def xa_be_x64_emit_prof_entry(fr, st):
    fid = xa_be_x64_fr_prof_fid(fr)
    if (fid is None):
        return st
    else:
        clbl = ("xpc_" + str(fid) + "_c")
        poff = xa_be_x64_fr_prof_off(fr)
        __th_1 = st
        __th_2 = xa_be_x64_emit([16, 11, clbl], __th_1)
        __th_3 = xa_be_x64_emit([11, 11, 1], __th_2)
        __th_4 = xa_be_x64_emit([17, clbl, 11], __th_3)
        __th_5 = xa_be_x64_emit([18, 2], __th_4)
        __th_6 = xa_be_x64_emit([18, 0], __th_5)
        __th_7 = xa_be_x64_emit([68], __th_6)
        __th_8 = xa_be_x64_emit([34, 2, 32], __th_7)
        __th_9 = xa_be_x64_emit([25, 0, 2], __th_8)
        __th_10 = xa_be_x64_emit([3, 5, poff, 0], __th_9)
        __th_11 = xa_be_x64_emit([19, 0], __th_10)
        return xa_be_x64_emit([19, 2], __th_11)

# When (prof-fid N) is set, add elapsed RDTSC cycles since entry into accumulator xpc_N_t.
def xa_be_x64_emit_prof_exit(fr, st):
    fid = xa_be_x64_fr_prof_fid(fr)
    if (fid is None):
        return st
    else:
        tlbl = ("xpc_" + str(fid) + "_t")
        poff = xa_be_x64_fr_prof_off(fr)
        __th_1 = st
        __th_2 = xa_be_x64_emit([18, 2], __th_1)
        __th_3 = xa_be_x64_emit([18, 0], __th_2)
        __th_4 = xa_be_x64_emit([68], __th_3)
        __th_5 = xa_be_x64_emit([34, 2, 32], __th_4)
        __th_6 = xa_be_x64_emit([25, 0, 2], __th_5)
        __th_7 = xa_be_x64_emit([2, 11, 5, poff], __th_6)
        __th_8 = xa_be_x64_emit([24, 0, 11], __th_7)
        __th_9 = xa_be_x64_emit([16, 11, tlbl], __th_8)
        __th_10 = xa_be_x64_emit([23, 11, 0], __th_9)
        __th_11 = xa_be_x64_emit([17, tlbl, 11], __th_10)
        __th_12 = xa_be_x64_emit([19, 0], __th_11)
        return xa_be_x64_emit([19, 2], __th_12)

# Flatten string/symbol/list entry alias specifications into a list of assembly label names.
def xa_be_x64_collect_entry_names(xs, acc):
    if (xs is None):
        return acc
    else:
        x = head(xs)
        if stringp(x):
            return xa_be_x64_collect_entry_names(tail(xs), cons(x, acc))
        elif symbolp(x):
            return xa_be_x64_collect_entry_names(tail(xs), cons(symbol_to_string(x), acc))
        elif pairp(x):
            if al_truthy(xa_air_proper_list_p(x)):
                return xa_be_x64_collect_entry_names(xa_append_fast(x, tail(xs)), acc)
            else:
                return xa_be_x64_collect_entry_names(tail(xs), acc)
        else:
            return xa_be_x64_collect_entry_names(tail(xs), acc)

# Extract additional public entry labels declared via (entry ...) function attributes.
def xa_be_x64_fn_entry_aliases(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    else:
        it = head(attrs)
        if (pairp(it) and al_equal(str(head(it)), "entry") and pairp(tail(it))):
            return xa_be_x64_fn_entry_aliases(tail(attrs), xa_be_x64_collect_entry_names(tail(it), acc))
        else:
            return xa_be_x64_fn_entry_aliases(tail(attrs), acc)

# Emit label definitions for all extra function entry aliases at the function's start address.
def xa_be_x64_emit_entry_aliases(aliases, st):
    if (aliases is None):
        return st
    else:
        return xa_be_x64_emit_entry_aliases(tail(aliases), xa_be_x64_emit([0, head(aliases)], st))

# Emit the sandbox fuel tick: decrement the gs:[328] budget through r11 and `jl rt_sandbox_fuel_err` once it goes
# negative (direct jump: only valid where rsp == 8 mod 16, i.e. a function entry or a frameless body).
def xa_be_x64_emit_sb_fuel(st):
    __th_1 = st
    __th_2 = xa_be_x64_emit([70, 11, 328], __th_1)
    __th_3 = xa_be_x64_emit([12, 11, 1], __th_2)
    __th_4 = xa_be_x64_emit([71, 328, 11], __th_3)
    return xa_be_x64_emit([5, "l", "rt_sandbox_fuel_err"], __th_4)

# Loop-header sandbox fuel tick: frameless functions keep rsp == 8 (mod 16) so the direct `jl` matches the callee
# ABI; framed bodies sit at rsp == 0 (mod 16), so branch to a cold stub that CALLs rt_sandbox_fuel_err instead.
def xa_be_x64_emit_sb_fuel_loop(frameless_p, st):
    if al_truthy(frameless_p):
        return xa_be_x64_emit_sb_fuel(st)
    else:
        lr = xa_be_x64_new_lbl(".Lsbf_", st)
        lsbf = head(lr)
        __th_1 = tail(lr)
        __th_2 = xa_be_x64_emit([70, 11, 328], __th_1)
        __th_3 = xa_be_x64_emit([12, 11, 1], __th_2)
        __th_4 = xa_be_x64_emit([71, 328, 11], __th_3)
        __th_5 = xa_be_x64_emit([5, "l", lsbf], __th_4)
        __th_6 = xa_be_x64_emit_cold([0, lsbf], __th_5)
        __th_7 = xa_be_x64_emit_cold([9, "rt_sandbox_fuel_err"], __th_6)
        return xa_be_x64_emit_cold([75], __th_7)

# Emit the `gs:[504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
# with unsigned-wrap trapping so a large `sub rsp` cannot jump into or past a guard page.
def xa_be_x64_emit_stack_guard(frame_bytes, st):
    if (frame_bytes <= 4096):
        __th_1 = st
        __th_2 = xa_be_x64_emit([70, 11, 504], __th_1)
        __th_3 = xa_be_x64_emit([22, 4, 11], __th_2)
        return xa_be_x64_emit([5, "be", "rt_sb_stack_err"], __th_3)
    elif al_truthy(xa_be_x64_i32_fits(frame_bytes)):
        lr = xa_be_x64_new_lbl(".Lsg_", st)
        lok = head(lr)
        __th_1 = tail(lr)
        __th_2 = xa_be_x64_emit([70, 11, 504], __th_1)
        __th_3 = xa_be_x64_emit([28, 11, 11], __th_2)
        __th_4 = xa_be_x64_emit([5, "e", lok], __th_3)
        __th_5 = xa_be_x64_emit([11, 11, frame_bytes], __th_4)
        __th_6 = xa_be_x64_emit([5, "b", "rt_sb_stack_err"], __th_5)
        __th_7 = xa_be_x64_emit([22, 4, 11], __th_6)
        __th_8 = xa_be_x64_emit([5, "be", "rt_sb_stack_err"], __th_7)
        return xa_be_x64_emit([0, lok], __th_8)
    else:
        lr = xa_be_x64_new_lbl(".Lsg_", st)
        lok = head(lr)
        __th_1 = tail(lr)
        __th_2 = xa_be_x64_emit([70, 11, 504], __th_1)
        __th_3 = xa_be_x64_emit([28, 11, 11], __th_2)
        __th_4 = xa_be_x64_emit([5, "e", lok], __th_3)
        __th_5 = xa_be_x64_emit([7, "rt_sb_stack_err"], __th_4)
        return xa_be_x64_emit([0, lok], __th_5)

# Emit the function entry label(s), gs:[504] stack overflow guard (unless noguard), the sandbox frame-size cap and
# fuel tick (sandbox JIT units), counted/uncounted/frameless frame setup, callee-root saves, and optional profiler hook.
# A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
def xa_be_x64_emit_prologue_opts(fn_lbl, aliases, noguard_p, fr, st):
    counted_p = xa_be_x64_fr_counted_p(fr)
    frameless_p = xa_be_x64_fr_frameless_p(fr)
    n_tot = xa_be_x64_fr_n_tot(fr)
    saved_roots = xa_be_x64_fr_saved_roots(fr)
    k_roots = xa_list_len(saved_roots)
    raw_sub = xa_be_x64_fr_raw_sub(fr)
    tot_bytes = xa_be_x64_fr_tot_bytes(fr)
    sb_p = (xa_cmod_sandbox_p(nth(2, st)) if (not al_truthy(noguard_p)) else None)
    _sb_fchk = (
        raise_err("Sandbox frame size limit exceeded")
        if (al_truthy(sb_p) and (tot_bytes > 32768))
        else True
    )
    _gc_fchk = (xa_frame_slots_check(n_tot) if al_truthy(counted_p) else 0)
    st0 = xa_be_x64_emit_entry_aliases(aliases, xa_be_x64_emit([0, fn_lbl], st))
    st1a = (
        st0
        if al_truthy(noguard_p)
        else xa_be_x64_emit_stack_guard((0 if al_truthy(frameless_p) else al_wrap((tot_bytes + 16))), st0)
    )
    st1 = (xa_be_x64_emit_sb_fuel(st1a) if al_truthy(sb_p) else st1a)
    if al_truthy(frameless_p):
        return st1
    elif al_truthy(counted_p):
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_be_x64_emit([20, n_tot], __th_3))(xa_be_x64_emit([1, 5, 4], __th_2))
                )(xa_be_x64_emit([18, 5], __th_1))
        )(st1)
        st3 = xa_be_x64_push_roots(saved_roots, st2)
        st4 = xa_be_x64_push_nil_slots(al_wrap((n_tot - k_roots)), st3)
        st5 = (xa_be_x64_emit([12, 4, raw_sub], st4) if (raw_sub > 0) else st4)
        return xa_be_x64_emit_prof_entry(fr, st5)
    else:
        sraw = xa_be_x64_fr_saved_raw_offs(fr)
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([20, xa_be_x64_nhr_hdr_tag(sraw)], __th_3)
                        )(xa_be_x64_emit([1, 5, 4], __th_2))
                )(xa_be_x64_emit([18, 5], __th_1))
        )(st1)
        __th_1 = (xa_be_x64_emit([12, 4, raw_sub], st2) if (raw_sub > 0) else st2)
        __th_2 = xa_be_x64_save_raw_roots(sraw, __th_1)
        return xa_be_x64_emit_prof_entry(fr, __th_2)

# Emit the standard guarded prologue with no extra entry aliases.
def xa_be_x64_emit_prologue(fn_lbl, fr, st):
    return xa_be_x64_emit_prologue_opts(fn_lbl, None, None, fr, st)

# Restore callee-saved roots and tear down the rbp/rsp stack frame (no-op for frameless leaves).
def xa_be_x64_emit_epilogue(fr, st):
    if al_truthy(xa_be_x64_fr_frameless_p(fr)):
        return st
    elif al_truthy(xa_be_x64_fr_counted_p(fr)):
        __th_1 = st
        __th_2 = xa_be_x64_restore_roots_counted(xa_be_x64_fr_saved_roots(fr), 0, __th_1)
        __th_3 = xa_be_x64_emit([1, 4, 5], __th_2)
        return xa_be_x64_emit([19, 5], __th_3)
    else:
        __th_1 = st
        __th_2 = xa_be_x64_restore_roots_raw(xa_be_x64_fr_saved_raw_offs(fr), __th_1)
        __th_3 = xa_be_x64_emit([1, 4, 5], __th_2)
        return xa_be_x64_emit([19, 5], __th_3)

# Build a fast lookup set of vreg ids whose RA live interval has a valid start position.
def xa_be_x64_live_vids_map(ivs, m):
    if (ivs is None):
        return m
    else:
        iv = head(ivs)
        s = xa_air_ra_iv_start(iv)
        return xa_be_x64_live_vids_map(tail(ivs), (map_put(m, xa_air_ra_iv_vid(iv), True) if (s >= 0) else m))

# Largest vreg id a dense live-set bit table covers: 4000 slots (32000 bytes) stay below the 32 KiB young-generation
# object limit and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
def xa_be_x64_live_vids_cap() -> int:
    return 4000

# Sets slot `vid` of an `nv`-slot dense live-set bit table for every interval with a valid start position, or nil
# for an interval whose vreg id falls outside the table (RA leaves ids equal to their vreg index except on its
# restart path), which sends the caller back to the hash set.
# local
# !unique: v: !i64-vec
def xa_be_x64_live_vids_fill(ivs, v: list[int], nv: int):
    if (ivs is None):
        return v
    else:
        iv = head(ivs)
        s = xa_air_ra_iv_start(iv)
        vid = xa_air_ra_iv_vid(iv)
        if (s < 0):
            return xa_be_x64_live_vids_fill(tail(ivs), v, nv)
        elif (numberp(vid) and (vid >= 0) and (vid < nv)):
            return xa_be_x64_live_vids_fill(tail(ivs), i64_vec_set(v, vid, 1), nv)
        else:
            return None

# Live-vreg set of an RA interval list over `nv` vregs as a dense bit table, falling back to the hash set past the
# dense cap or for an out-of-range id. Read it only through xa-be-x64-live-vid-p: a function's hundreds of live
# vreg ids cost one vector slot each here instead of a hashed map insertion.
def xa_be_x64_live_vids(ivs, nv: int):
    if ((nv <= 0) or (nv > xa_be_x64_live_vids_cap())):
        return xa_be_x64_live_vids_map(ivs, {})
    else:
        v = xa_be_x64_live_vids_fill(ivs, ([0] * nv), nv)
        if (v is None):
            return xa_be_x64_live_vids_map(ivs, {})
        else:
            return v

# True when vreg id `vid` has a live RA interval in either live-set representation (a nil id is never live).
def xa_be_x64_live_vid_p(live_m, vid):
    if isinstance(live_m, list):
        return (
            numberp(vid) and
            (
                al_bool((vid >= 0)) and
                (al_bool((vid < al_len(live_m))) and al_bool(al_num_eq(al_vec_ref(live_m, vid), 1)))
            )
        )
    else:
        return al_bool((vid in live_m))

# Bounds-check an overflow argument slot against the 1024-qword gs:[512..] thread-context buffer.
def xa_be_x64_extra_arg_slot_ok_p(eidx, rk):
    nq = (2 if al_eq(rk, sym("simd")) else 1)
    return al_bool((al_wrap((eidx + nq)) <= 1024))

# Split incoming parameters into SysV register parcopy pairs (6 GPR, 8 XMM), gs:[512..]
# overflow loads (skipping dead parameters), and `has-extra-p` so stale gs:[200] is always cleared.
def xa_be_x64_entry_param_split(params, gidx, fidx, eidx, loc_map, vmap, live_m, target, reg_pairs, extras):
    if (params is None):
        if (eidx > 1024):
            raise RuntimeError(("x64 entry extra-args overflow: max 1024 qwords, got " + str(eidx)))
        else:
            return [reverse(reg_pairs), reverse(extras), al_bool((eidx > 0))]
    else:
        p = head(params)
        pname = xa_air_v_param_name(p)
        pty = xa_air_v_param_type(p)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty))
        fp_or_simd = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        simd_p = al_eq(rk, sym("simd"))
        vid0 = xa_air_ra_vmap_get(vmap, pname)
        vid = (-1 if (vid0 is None) else vid0)
        live_p = (xa_be_x64_live_vid_p(live_m, vid) if (vid >= 0) else None)
        loc_raw = (None if (not al_truthy(live_p)) else loc_map.get(vid))
        loc = (
            [sym("simd-slot"), nth(1, loc_raw)]
            if ((not (loc_raw is None)) and al_truthy(simd_p) and al_truthy(xa_air_ra_raw_slot_p(loc_raw)))
            else loc_raw
        )
        targs = xa_air_ra_tgt_args(target)
        tfp = xa_air_ra_tgt_fp(target)
        if al_truthy(fp_or_simd):
            if al_truthy(xa_air_int_fp_arg_reg_p(None, fidx)):
                return xa_be_x64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), eidx, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(fidx, tfp)), reg_pairs)), extras)
            else:
                next_eidx = al_wrap((eidx + (2 if al_truthy(simd_p) else 1)))
                if (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))):
                    raise RuntimeError(("x64 entry extra-args overflow at slot " + str(eidx)))
                else:
                    return xa_be_x64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), next_eidx, loc_map, vmap, live_m, target, reg_pairs, (extras if (loc is None) else cons([eidx, rk, loc], extras)))
        elif (gidx < 6):
            return xa_be_x64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, eidx, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(gidx, targs)), reg_pairs)), extras)
        else:
            if (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, sym("gpr")))):
                raise RuntimeError(("x64 entry extra-args overflow at slot " + str(eidx)))
            else:
                return xa_be_x64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), loc_map, vmap, live_m, target, reg_pairs, (extras if (loc is None) else cons([eidx, rk, loc], extras)))

# Load overflow parameters (>6 GPR / >8 XMM) from gs:[512..] and clear gs:[200] extra-argc whenever
# any overflow slot exists, even if all overflow parameters are dead.
def xa_be_x64_load_extra_params(has_extra_p, extras, fr, st):
    if (not al_truthy(has_extra_p)):
        return st
    else:
        __th_1 = st
        __th_2 = xa_be_x64_load_extra_params_loop(extras, fr, __th_1)
        return xa_be_x64_emit([150, 200, 0], __th_2)

# Emit per-slot loads from the thread-context extra-args buffer into allocated GPR/XMM/stack locations.
def xa_be_x64_load_extra_params_loop(extras, fr, st):
    if (extras is None):
        return st
    else:
        it = head(extras)
        eidx = nth(0, it)
        rk = nth(1, it)
        _chk = (
            None
            if al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))
            else raise_err(("x64 callee extra-args overflow at slot " + str(eidx)))
        )
        xloc = xa_be_x64_resolve_loc_typed(nth(2, it), al_eq(rk, sym("simd")), fr)
        off = al_wrap((512 + al_wrap((8 * eidx))))
        st1 = ((
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([97, tail(xloc), 11, off], __th_2)
                    )(xa_be_x64_emit([70, 11, 0], __th_1))
            )(st)
            if al_eq(head(xloc), sym("xmm"))
            else (
                lambda tx, tmp0:
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (
                                                lambda __th_4:
                                                    (
                                                        lambda __th_5:
                                                            xa_be_x64_emit([97, tx, 5, tmp0], __th_5)
                                                    )(xa_be_x64_store_xmm(xloc, tx, fr, __th_4))
                                            )(xa_be_x64_emit([97, tx, 11, off], __th_3))
                                    )(xa_be_x64_emit([70, 11, 0], __th_2))
                            )(xa_be_x64_emit([98, 5, tmp0, tx], __th_1))
                    )(st)
            )(xa_be_x64_pick_xmm_temp(fr, None), xa_be_x64_fr_tmp0(fr))
        ) if al_eq(rk, sym("simd")) else ((
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([79, tail(xloc), 11], __th_2)
                    )(xa_be_x64_emit([70, 11, off], __th_1))
            )(st)
            if al_eq(head(xloc), sym("xmm"))
            else (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_store_gpr(xloc, 11, __th_2))(xa_be_x64_emit([70, 11, off], __th_1))
            )(st)
        ) if al_eq(rk, sym("fp")) else (xa_be_x64_emit([70, tail(xloc), off], st) if al_eq(head(xloc), sym("gpr")) else (
            lambda __th_1:
                (lambda __th_2: xa_be_x64_store_gpr(xloc, 11, __th_2))(xa_be_x64_emit([70, 11, off], __th_1))
        )(st))))
        return xa_be_x64_load_extra_params_loop(tail(extras), fr, st1)

# Build entry parallel-copy pairs capturing closure-self from r10 for live l.clo.self vregs.
def xa_be_x64_clo_self_pairs(vids, loc_map, live_m, acc):
    if (vids is None):
        return reverse(acc)
    else:
        vid = head(vids)
        live_p = xa_be_x64_live_vid_p(live_m, vid)
        loc = (loc_map.get(vid) if al_truthy(live_p) else None)
        return xa_be_x64_clo_self_pairs(tail(vids), loc_map, live_m, (acc if (loc is None) else cons(cons(loc, "r10"), acc)))

# Resolve and emit cycle-free entry parameter and r10 closure-self copies plus overflow arg loads.
def xa_be_x64_emit_entry_params(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st):
    if al_truthy(xa_air_int_fn_v2_p(air_fn)):
        return xa_be_x64_emit_entry_params_v2(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)
    else:
        params = xa_air_fn_params(air_fn)
        live_m = xa_be_x64_fr_live_m(fr)
        sp = xa_be_x64_entry_param_split(params, 0, 0, 0, loc_map, vmap, live_m, target, None, None)
        clo_pairs = xa_be_x64_clo_self_pairs(clo_self_vids, loc_map, live_m, None)
        reg_pairs = xa_append_fast(nth(0, sp), clo_pairs)
        extras = nth(1, sp)
        has_extra_p = nth(2, sp)
        movs = (None if (reg_pairs is None) else xa_be_x64_resolve_parcopy_fr(reg_pairs, fr))
        if (pairp(movs) and al_eq(head(movs), sym("err"))):
            raise RuntimeError(("Entry parcopy error: " + nth(1, movs)))
        else:
            st1 = xa_be_x64_emit_parcopy_movs(movs, fr, st)
            return xa_be_x64_load_extra_params(has_extra_p, extras, fr, st1)

# Dispatch entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
def xa_be_x64_emit_entry_params_dm(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, data_map, st):
    plan = xa_be_leaf_c_abi_plan(data_map)
    if (not (plan is None)):
        return xa_be_x64_emit_entry_params_leaf_c_abi(
            air_fn,
            ra_res,
            loc_map,
            vmap,
            fr,
            target,
            clo_self_vids,
            plan,
            st
        )
    else:
        return xa_be_x64_emit_entry_params(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)

# Map immediate multipliers 3, 5, and 9 to LEA SIB scale shifts (1, 2, 3) for single-cycle multiply.
def xa_be_x64_mul_lea_sc(imm):
    if al_num_eq(imm, 3):
        return 1
    elif al_num_eq(imm, 5):
        return 2
    elif al_num_eq(imm, 9):
        return 3
    else:
        return 0

# Count trailing zero bits of a positive integer to compute log2 for power-of-two shift lowering, or -1 if non-power-of-two.
def xa_be_x64_pow2_shift_loop(n, sh):
    if al_num_eq(n, 1):
        return sh
    elif al_num_eq((n & 1), 1):
        return -1
    else:
        return xa_be_x64_pow2_shift_loop((n >> 1), al_wrap((sh + 1)))

# Return log2(imm) when `imm >= 2` is an exact power of two for shift strength reduction, or -1 otherwise.
def xa_be_x64_pow2_shift(imm):
    if ((imm >= 2) and al_num_eq((imm & al_wrap((imm - 1))), 0)):
        return xa_be_x64_pow2_shift_loop(imm, 0)
    else:
        return -1

# Return true if an AIR type string is a 64-bit GPR-wide value (`i64`, `val`, or `ptr`).
def xa_be_x64_w64_p(dty):
    return (al_equal(dty, "i64") or (al_equal(dty, "val") or al_equal(dty, "ptr")))

# Helper for 2-operand ALU on GPRs (handles any combination of reg/mem/imm)
def xa_be_x64_emit_alu_gpr(rr_op, ri_op, dst_xloc, op_a0, op_b0, dty, loc_map, vmap, fr, data_map, st):
    comm_p = (
        al_bool(al_num_eq(rr_op, 23)) or
        (
            al_bool(al_num_eq(rr_op, 37)) or
            (
                al_bool(al_num_eq(rr_op, 26)) or
                (al_bool(al_num_eq(rr_op, 25)) or al_bool(al_num_eq(rr_op, 27)))
            )
        )
    )
    swap_ab = (
        (
            al_eq(xa_air_v_op_tag(op_a0), sym("imm-i")) and
            al_bool((not al_eq(xa_air_v_op_tag(op_b0), sym("imm-i"))))
        )
        if al_truthy(comm_p)
        else None
    )
    op_a = (op_b0 if al_truthy(swap_ab) else op_a0)
    op_b = (op_a0 if al_truthy(swap_ab) else op_b0)
    a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"))
    b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"))
    a_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr) if al_truthy(a_var_p) else None)
    b_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr) if al_truthy(b_var_p) else None)
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    ag = (xa_be_x64_op_gpr_id(a_xloc) if al_truthy(a_var_p) else -1)
    bg = (xa_be_x64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    b_imm_ok = (
        (
            xa_be_x64_i32_fits(xa_air_v_op_arg1(op_b))
            if al_eq(xa_air_v_op_tag(op_b), sym("imm-i"))
            else None
        )
        if (not (ri_op is None))
        else None
    )
    if (al_num_eq(rr_op, 26) and
        al_truthy(xa_be_x64_w64_p(dty)) and
        al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(op_b), 4294967295)):
        r_d = (dg if (dg >= 0) else 11)
        if (ag >= 0):
            __th_1 = st
            __th_2 = xa_be_x64_emit([56, r_d, ag], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([56, r_d, r_d], __th_2)
            return xa_be_x64_store_gpr(dst_xloc, r_d, __th_3)
    elif (al_num_eq(rr_op, 24) and
        al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(op_a), 0) and
        al_truthy(b_var_p)):
        r_d = (dg if (dg >= 0) else 11)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(op_b, r_d, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([61, r_d], __th_2)
        __th_4 = xa_be_x64_wrap_reg_width(r_d, dty, True, __th_3)
        return xa_be_x64_store_gpr(dst_xloc, r_d, __th_4)
    elif al_truthy(b_imm_ok):
        r_d = (dg if (dg >= 0) else 11)
        imm = xa_air_v_op_arg1(op_b)
        w64_p = xa_be_x64_w64_p(dty)
        mul_sc = (
            xa_be_x64_mul_lea_sc(imm)
            if (al_num_eq(ri_op, 77) and (ag >= 0) and (not al_num_eq((ag & 7), 4)))
            else 0
        )
        mul_sh = (xa_be_x64_pow2_shift(imm) if al_num_eq(ri_op, 77) else -1)
        st1 = (xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st) if (al_truthy(w64_p) and
            al_num_eq(imm, 0) and
            (al_num_eq(ri_op, 11) or al_num_eq(ri_op, 12) or al_num_eq(ri_op, 32) or al_num_eq(ri_op, 33))) else (xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st) if (al_truthy(w64_p) and
            ((al_num_eq(ri_op, 31) and al_num_eq(imm, -1)) or (al_num_eq(ri_op, 77) and al_num_eq(imm, 1)))) else (xa_be_x64_emit([4, r_d, 0], st) if (al_num_eq(imm, 0) and (al_num_eq(ri_op, 77) or al_num_eq(ri_op, 31))) else (xa_be_x64_emit([148, r_d, ag, ag, 0, 0], st) if (al_num_eq(ri_op, 77) and
            al_num_eq(imm, 2) and
            (ag >= 0) and
            (not al_num_eq(r_d, ag)) and
            (not al_num_eq((ag & 7), 4))) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([34, r_d, mul_sh], __th_2)
                )(xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1))
        )(st) if (al_num_eq(ri_op, 77) and (mul_sh > 0) and (mul_sh < 64)) else (xa_be_x64_emit([148, r_d, ag, ag, mul_sc, 0], st) if (mul_sc > 0) else (xa_be_x64_emit([14, r_d, ag, imm], st) if (al_num_eq(ri_op, 11) and (ag >= 0) and (not al_num_eq(r_d, ag))) else (xa_be_x64_emit([14, r_d, ag, (0 - imm)], st) if (al_num_eq(ri_op, 12) and
            (ag >= 0) and
            (not al_num_eq(r_d, ag)) and
            al_truthy(xa_be_x64_i32_fits((0 - imm)))) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit(([77, r_d, r_d, imm] if al_num_eq(ri_op, 77) else [ri_op, r_d, imm]), __th_2)
                )(xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1))
        )(st)))))))))
        __th_1 = st1
        __th_2 = xa_be_x64_wrap_reg_width(r_d, dty, True, __th_1)
        return xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
    elif (dg >= 0):
        add_swap = al_bool(al_num_eq((bg & 7), 4))
        add_base = (bg if al_truthy(add_swap) else ag)
        add_idx = (ag if al_truthy(add_swap) else bg)
        can_lea3 = (
            al_bool(al_num_eq(rr_op, 23)) and
            (
                al_bool((ag >= 0)) and
                (
                    al_bool((bg >= 0)) and
                    (al_bool((not al_num_eq(dg, ag))) and al_bool((not al_num_eq((add_idx & 7), 4))))
                )
            )
        )
        if al_truthy(can_lea3):
            __th_1 = st
            __th_2 = xa_be_x64_emit([148, dg, add_base, add_idx, 0, 0], __th_1)
            return xa_be_x64_wrap_reg_width(dg, dty, True, __th_2)
        elif (al_truthy(comm_p) and al_num_eq(bg, dg) and (not al_num_eq(ag, dg))):
            st1 = (st if (ag >= 0) else xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, st))
            __th_1 = st1
            __th_2 = xa_be_x64_emit([rr_op, dg, (ag if (ag >= 0) else 11)], __th_1)
            return xa_be_x64_wrap_reg_width(dg, dty, True, __th_2)
        elif (al_truthy(comm_p) and (ag >= 0) and (bg < 0) and (not al_num_eq(ag, dg))):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_b, dg, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([rr_op, dg, ag], __th_2)
            return xa_be_x64_wrap_reg_width(dg, dty, True, __th_3)
        elif (al_num_eq(bg, dg) and (not al_equal(a_xloc, b_xloc))):
            __th_1 = st
            __th_2 = xa_be_x64_emit([1, 11, bg], __th_1)
            __th_3 = xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_x64_emit([rr_op, dg, 11], __th_3)
            return xa_be_x64_wrap_reg_width(dg, dty, True, __th_4)
        else:
            st1 = xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, st)
            if (bg >= 0):
                __th_1 = st1
                __th_2 = xa_be_x64_emit([rr_op, dg, bg], __th_1)
                return xa_be_x64_wrap_reg_width(dg, dty, True, __th_2)
            else:
                __th_1 = st1
                __th_2 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_x64_emit([rr_op, dg, 11], __th_2)
                return xa_be_x64_wrap_reg_width(dg, dty, True, __th_3)
    elif (bg >= 0):
        add_swap = al_bool(al_num_eq((bg & 7), 4))
        add_base = (bg if al_truthy(add_swap) else ag)
        add_idx = (ag if al_truthy(add_swap) else bg)
        can_lea3 = (
            al_bool(al_num_eq(rr_op, 23)) and
            (al_bool((ag >= 0)) and al_bool((not al_num_eq((add_idx & 7), 4))))
        )
        st1 = (
            xa_be_x64_emit([148, 11, add_base, add_idx, 0, 0], st)
            if al_truthy(can_lea3)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([rr_op, 11, bg], __th_2)
                    )(xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1))
            )(st)
        )
        __th_1 = st1
        __th_2 = xa_be_x64_wrap_reg_width(11, dty, True, __th_1)
        return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    else:
        t0 = xa_be_x64_pick_gpr_temp(([ag] if (ag >= 0) else None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        __th_1 = st
        __th_2 = xa_be_x64_emit([3, 5, tmp0, t0], __th_1)
        __th_3 = xa_be_x64_load_op_gpr(op_a, t0, loc_map, vmap, fr, None, data_map, __th_2)
        __th_4 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_3)
        __th_5 = xa_be_x64_emit([rr_op, t0, 11], __th_4)
        __th_6 = xa_be_x64_wrap_reg_width(t0, dty, True, __th_5)
        __th_7 = xa_be_x64_store_gpr(dst_xloc, t0, __th_6)
        return xa_be_x64_emit([2, t0, 5, tmp0], __th_7)

# Emit ovf/carry arithmetic: sets res_dst and RFLAGS; optionally materializes flag_dst
def xa_be_x64_emit_alu_ovf_core(rr_op, cc, d_res, d_flag, mat_flag_p, op_a, op_b, loc_map, vmap, fr, data_map, st):
    dg = xa_be_x64_op_gpr_id(d_res)
    fg = (xa_be_x64_op_gpr_id(d_flag) if al_truthy(mat_flag_p) else 0)
    a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"))
    b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"))
    a_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr) if al_truthy(a_var_p) else None)
    b_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr) if al_truthy(b_var_p) else None)
    ag = (xa_be_x64_op_gpr_id(a_xloc) if al_truthy(a_var_p) else -1)
    bg = (xa_be_x64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    need_t0 = (True if (dg < 0) else (al_bool((fg < 0)) if al_truthy(mat_flag_p) else None))
    forb = (
        lambda f1:
            (
                lambda f2:
                    (lambda f3: (cons(bg, f3) if (bg >= 0) else f3))((cons(ag, f2) if (ag >= 0) else f2))
            )((cons(fg, f1) if (al_truthy(mat_flag_p) and (fg >= 0)) else f1))
    )(([dg] if (dg >= 0) else None))
    t0 = (xa_be_x64_pick_gpr_temp(forb) if al_truthy(need_t0) else -1)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    r_res = (dg if (dg >= 0) else t0)
    r_flg = (fg if (al_truthy(mat_flag_p) and (fg >= 0)) else t0)
    st0 = (xa_be_x64_emit([3, 5, tmp0, t0], st) if al_truthy(need_t0) else st)
    b_imm = (
        xa_air_v_op_arg1(op_b)
        if (al_num_eq(rr_op, 37) and
            al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) and
            al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_b))))
        else None
    )
    st1 = ((
        xa_be_x64_emit([77, r_res, ag, b_imm], st0)
        if (ag >= 0)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([77, r_res, r_res, b_imm], __th_2)
                )(xa_be_x64_load_op_gpr(op_a, r_res, loc_map, vmap, fr, None, data_map, __th_1))
        )(st0)
    ) if (not (b_imm is None)) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_x64_emit([rr_op, r_res, 11], __th_3)
                    )(xa_be_x64_load_op_gpr(op_a, r_res, loc_map, vmap, fr, None, data_map, __th_2))
            )(xa_be_x64_emit([1, 11, bg], __th_1))
    )(st0) if (al_num_eq(bg, r_res) and (not al_equal(a_xloc, b_xloc))) else (
        lambda s1:
            (
                xa_be_x64_emit([rr_op, r_res, bg], s1)
                if (bg >= 0)
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_emit([rr_op, r_res, 11], __th_2)
                        )(xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1))
                )(s1)
            )
    )(xa_be_x64_load_op_gpr(op_a, r_res, loc_map, vmap, fr, None, data_map, st0))))
    st2 = (xa_be_x64_store_gpr(d_res, r_res, st1) if (dg < 0) else st1)
    st4 = (
        st2
        if (not al_truthy(mat_flag_p))
        else (
            lambda st3:
                (xa_be_x64_store_gpr(d_flag, r_flg, st3) if (fg < 0) else st3)
        )((
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit([141, r_flg], __th_2))(xa_be_x64_emit([140, cc, r_flg], __th_1))
            )(st2))
    )
    if al_truthy(need_t0):
        return xa_be_x64_emit([2, t0, 5, tmp0], st4)
    else:
        return st4

# Emit overflow- or carry-checked arithmetic that materializes both result and b1 flag.
def xa_be_x64_emit_alu_ovf(rr_op, cc, d_res, d_flag, op_a, op_b, loc_map, vmap, fr, data_map, st):
    return xa_be_x64_emit_alu_ovf_core(rr_op, cc, d_res, d_flag, True, op_a, op_b, loc_map, vmap, fr, data_map, st)

# Map zero-comparison condition codes to flag predicates valid after `test r, r` (identical ZF/SF/OF=0/CF=0 to `cmp r, 0`).
def xa_be_x64_test0_cc(cc):
    if (al_equal(cc, "e") or al_equal(cc, "ne") or al_equal(cc, "le") or al_equal(cc, "g")):
        return cc
    elif al_equal(cc, "l"):
        return "s"
    elif al_equal(cc, "ge"):
        return "ns"
    elif al_equal(cc, "a"):
        return "ne"
    elif al_equal(cc, "be"):
        return "e"
    else:
        return None

# Reverse an x86-64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
def xa_be_x64_swap_cc(cc):
    if al_equal(cc, "e"):
        return "e"
    elif al_equal(cc, "ne"):
        return "ne"
    elif al_equal(cc, "l"):
        return "g"
    elif al_equal(cc, "g"):
        return "l"
    elif al_equal(cc, "le"):
        return "ge"
    elif al_equal(cc, "ge"):
        return "le"
    elif al_equal(cc, "b"):
        return "a"
    elif al_equal(cc, "a"):
        return "b"
    elif al_equal(cc, "be"):
        return "ae"
    elif al_equal(cc, "ae"):
        return "be"
    else:
        return None

# Emit integer comparison into RFLAGS without clobbering any vreg; returns (cons eff-cc st1)
def xa_be_x64_emit_cmp_flags_cc(cc0, forbid, op_a0, op_b0, loc_map, vmap, fr, data_map, st):
    swap_cc = (
        xa_be_x64_swap_cc(cc0)
        if ((not (cc0 is None)) and
            al_eq(xa_air_v_op_tag(op_a0), sym("imm-i")) and
            al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_a0))) and
            al_eq(xa_air_v_op_tag(op_b0), sym("var")))
        else None
    )
    cc = (cc0 if (swap_cc is None) else swap_cc)
    op_a = (op_a0 if (swap_cc is None) else op_b0)
    op_b = (op_b0 if (swap_cc is None) else op_a0)
    a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"))
    b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"))
    a_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr) if al_truthy(a_var_p) else None)
    b_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr) if al_truthy(b_var_p) else None)
    ag = (xa_be_x64_op_gpr_id(a_xloc) if al_truthy(a_var_p) else -1)
    bg = (xa_be_x64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    b_imm_ok = (
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_b))
        if al_eq(xa_air_v_op_tag(op_b), sym("imm-i"))
        else None
    )
    t0cc = (
        xa_be_x64_test0_cc(cc)
        if (al_truthy(b_imm_ok) and al_num_eq(xa_air_v_op_arg1(op_b), 0))
        else None
    )
    if ((ag >= 0) and (not (t0cc is None))):
        return cons(t0cc, xa_be_x64_emit([28, ag, ag], st))
    elif ((ag >= 0) and al_truthy(b_imm_ok)):
        return cons(cc, xa_be_x64_emit([10, ag, xa_air_v_op_arg1(op_b)], st))
    elif ((ag >= 0) and (bg >= 0)):
        return cons(cc, xa_be_x64_emit([22, ag, bg], st))
    elif (ag >= 0):
        return cons(
            cc,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([22, ag, 11], __th_2)
                    )(xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1))
            )(st)
        )
    elif (not (t0cc is None)):
        return cons(
            t0cc,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([28, 11, 11], __th_2)
                    )(xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1))
            )(st)
        )
    elif al_truthy(b_imm_ok):
        return cons(
            cc,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([10, 11, xa_air_v_op_arg1(op_b)], __th_2)
                    )(xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1))
            )(st)
        )
    elif (bg >= 0):
        return cons(
            cc,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([22, 11, bg], __th_2)
                    )(xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1))
            )(st)
        )
    else:
        t0 = xa_be_x64_pick_gpr_temp(forbid)
        tmp0 = xa_be_x64_fr_tmp0(fr)
        return cons(
            cc,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (lambda __th_5: xa_be_x64_emit([2, t0, 5, tmp0], __th_5))(xa_be_x64_emit([22, t0, 11], __th_4))
                                    )(xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_3))
                            )(xa_be_x64_load_op_gpr(op_a, t0, loc_map, vmap, fr, None, data_map, __th_2))
                    )(xa_be_x64_emit([3, 5, tmp0, t0], __th_1))
            )(st)
        )

# Emit an integer comparison into RFLAGS discarding any `test r, r` condition-code remapping.
def xa_be_x64_emit_cmp_flags(forbid, op_a, op_b, loc_map, vmap, fr, data_map, st):
    return tail(xa_be_x64_emit_cmp_flags_cc(None, forbid, op_a, op_b, loc_map, vmap, fr, data_map, st))

# Emit integer comparison -> 0/1 in d-xloc
def xa_be_x64_emit_cmp_b1(cc, d_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st):
    dg = xa_be_x64_op_gpr_id(d_xloc)
    cres = xa_be_x64_emit_cmp_flags_cc(cc, ([dg] if (dg >= 0) else None), op_a, op_b, loc_map, vmap, fr, data_map, st)
    eff_cc = head(cres)
    st1 = tail(cres)
    if (dg >= 0):
        __th_1 = st1
        __th_2 = xa_be_x64_emit([140, eff_cc, dg], __th_1)
        return xa_be_x64_emit([141, dg], __th_2)
    else:
        __th_1 = st1
        __th_2 = xa_be_x64_emit([140, eff_cc, 11], __th_1)
        __th_3 = xa_be_x64_emit([141, 11], __th_2)
        return xa_be_x64_store_gpr(d_xloc, 11, __th_3)

# Emit shifts (l.shl=34/57, l.shr=35/58, l.sar=36/67)
def xa_be_x64_emit_shift(ri_op, rcl_op, skind, dty, dst_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st):
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    is_shr = al_equal(skind, "shr")
    is_sar = al_equal(skind, "sar")
    if al_eq(xa_air_v_op_tag(op_b), sym("imm-i")):
        cnt = (xa_air_v_op_arg1(op_b) % 64)
        r_d = (dg if (dg >= 0) else 11)
        w64_p = xa_be_x64_w64_p(dty)
        ag = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_a), sym("var"))
            else -1
        )
        if (al_truthy(w64_p) and al_num_eq(cnt, 0)):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
        elif (al_truthy(w64_p) and
            al_num_eq(ri_op, 34) and
            al_num_eq(cnt, 1) and
            (ag >= 0) and
            (not al_num_eq(r_d, ag)) and
            (not al_num_eq((ag & 7), 4))):
            __th_1 = st
            __th_2 = xa_be_x64_emit([148, r_d, ag, ag, 0, 0], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
        else:
            s0 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st)
            s1 = (xa_be_x64_wrap_reg_width(r_d, dty, None, s0) if al_truthy(is_shr) else (xa_be_x64_wrap_reg_width(r_d, dty, True, s0) if al_truthy(is_sar) else s0))
            __th_1 = s1
            __th_2 = xa_be_x64_emit([ri_op, r_d, cnt], __th_1)
            __th_3 = xa_be_x64_wrap_reg_width(r_d, dty, True, __th_2)
            return xa_be_x64_store_gpr(dst_xloc, r_d, __th_3)
    else:
        a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"))
        a_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr) if al_truthy(a_var_p) else None)
        b_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
        ag = (xa_be_x64_op_gpr_id(a_xloc) if al_truthy(a_var_p) else -1)
        bg = xa_be_x64_op_gpr_id(b_xloc)
        if ((dg >= 0) and (not al_num_eq(dg, 1))):
            st1 = ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            (lambda __th_3: xa_be_x64_emit([1, 1, 11], __th_3))(xa_be_x64_emit([1, dg, 1], __th_2))
                    )(xa_be_x64_emit([1, 11, dg], __th_1))
            )(st) if (al_num_eq(ag, 1) and al_num_eq(bg, dg)) else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_load_gpr(b_xloc, 1, __th_2)
                    )(xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, __th_1))
            )(st) if al_num_eq(ag, 1) else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, __th_2)
                    )(xa_be_x64_load_gpr(b_xloc, 1, __th_1))
            )(st)))
            st1b = (xa_be_x64_wrap_reg_width(dg, dty, None, st1) if al_truthy(is_shr) else (xa_be_x64_wrap_reg_width(dg, dty, True, st1) if al_truthy(is_sar) else st1))
            __th_1 = st1b
            __th_2 = xa_be_x64_emit([rcl_op, dg], __th_1)
            return xa_be_x64_wrap_reg_width(dg, dty, True, __th_2)
        else:
            st1 = (
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_load_gpr(b_xloc, 1, __th_2)
                        )(xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1))
                )(st)
                if al_num_eq(ag, 1)
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_2)
                        )(xa_be_x64_load_gpr(b_xloc, 1, __th_1))
                )(st)
            )
            st1b = (xa_be_x64_wrap_reg_width(11, dty, None, st1) if al_truthy(is_shr) else (xa_be_x64_wrap_reg_width(11, dty, True, st1) if al_truthy(is_sar) else st1))
            st2 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_wrap_reg_width(11, dty, True, __th_2)
                    )(xa_be_x64_emit([rcl_op, 11], __th_1))
            )(st1b)
            return xa_be_x64_store_gpr(dst_xloc, 11, st2)

# Emit signed/unsigned div/rem (opstr: l.sdiv/l.udiv/l.srem/l.urem)
# Narrow and sign- or zero-extend a GPR to match sub-64-bit AIR integer widths (i8, i16, i32).
def xa_be_x64_wrap_reg_width(reg, wty, signed_p, st):
    if al_equal(wty, "i8"):
        if al_truthy(signed_p):
            return xa_be_x64_emit([145, 8, reg, reg], st)
        else:
            return xa_be_x64_emit([31, reg, 255], st)
    elif al_equal(wty, "i16"):
        if al_truthy(signed_p):
            return xa_be_x64_emit([145, 16, reg, reg], st)
        else:
            return xa_be_x64_emit([31, reg, 65535], st)
    elif al_equal(wty, "i32"):
        if al_truthy(signed_p):
            return xa_be_x64_emit([145, 32, reg, reg], st)
        else:
            return xa_be_x64_emit([56, reg, reg], st)
    else:
        return st

# Lower signed/unsigned division and remainder with explicit zero-divisor trap (rt_div_zero)
# and signed INT64_MIN / -1 overflow guard so x86-64 idiv never raises #DE.
# Signed/unsigned div/rem (`l.sdiv`/`l.udiv`/`l.srem`/`l.urem`) with div-by-zero trap (skipped when `(attr nz t)`),
# 32-bit `div r32` fast path when `(attr u32 t)` proves operands in `[0, 2^32-1]`, and INT64_MIN/-1 guard
# (skipped when numerator is a known non-INT64_MIN immediate).
def xa_be_x64_emit_divrem(opstr, d0_ty, dst_xloc, op_a, op_b, attrs, loc_map, vmap, fr, data_map, st):
    signed_p = (al_equal(opstr, "l.sdiv") or al_equal(opstr, "l.srem"))
    rem_p = (al_equal(opstr, "l.srem") or al_equal(opstr, "l.urem"))
    nz_p = xa_be_x64_attr_flag_p(attrs, "nz")
    wty = str(d0_ty)
    u32_p = (
        (
            (xa_be_x64_attr_flag_p(attrs, "u32") if al_equal(wty, "i64") else None)
            if (not al_truthy(rem_p))
            else None
        )
        if (not al_truthy(signed_p))
        else None
    )
    st0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_x64_wrap_reg_width(0, wty, signed_p, __th_4)
                            )(xa_be_x64_wrap_reg_width(11, wty, signed_p, __th_3))
                    )(xa_be_x64_load_op_gpr(op_a, 0, loc_map, vmap, fr, None, data_map, __th_2))
            )(xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(st)
    st1 = (
        st0
        if al_truthy(nz_p)
        else (
            lambda lz_r:
                (
                    lambda ldivz:
                        (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        (
                                            lambda __th_3:
                                                (
                                                    lambda __th_4:
                                                        xa_be_x64_emit_trap_call_cold("rt_div_zero", fr, __th_4)
                                                )(xa_be_x64_emit_cold([0, ldivz], __th_3))
                                        )(xa_be_x64_emit([5, "e", ldivz], __th_2))
                                )(xa_be_x64_emit([28, 11, 11], __th_1))
                        )(tail(lz_r))
                )(head(lz_r))
        )(xa_be_x64_new_lbl(".Ldivz_", st0))
    )
    if al_truthy(signed_p):
        return xa_be_x64_emit_divrem_signed(rem_p, wty, dst_xloc, op_a, st1)
    else:
        res_r = (2 if al_truthy(rem_p) else 0)
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_wrap_reg_width(res_r, wty, True, __th_3)
                        )(xa_be_x64_emit([(238 if al_truthy(u32_p) else 65), 11], __th_2))
                )(xa_be_x64_emit([163, 2, 2], __th_1))
        )(st1)
        return xa_be_x64_store_gpr(dst_xloc, res_r, st2)

# Compute byte address (base + off) into `addr-reg`
def xa_be_x64_emit_addr_add(addr_reg, op_base, op_off, loc_map, vmap, fr, data_map, st):
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    b_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
        if al_truthy(b_var_p)
        else None
    )
    bg = (xa_be_x64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    off_imm_p = (
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))
        if al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))
        else None
    )
    if ((bg >= 0) and al_truthy(off_imm_p)):
        imm = xa_air_v_op_arg1(op_off)
        if al_num_eq(imm, 0):
            if al_num_eq(addr_reg, bg):
                return st
            else:
                return xa_be_x64_emit([1, addr_reg, bg], st)
        else:
            return xa_be_x64_emit([14, addr_reg, bg, imm], st)
    elif al_truthy(off_imm_p):
        imm = xa_air_v_op_arg1(op_off)
        if al_num_eq(imm, 0):
            return xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit([11, addr_reg, imm], __th_2)
    else:
        o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"))
        o_xloc = (
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr)
            if al_truthy(o_var_p)
            else None
        )
        og = (xa_be_x64_op_gpr_id(o_xloc) if al_truthy(o_var_p) else -1)
        if ((bg >= 0) and (og >= 0) and ((not al_num_eq((og & 7), 4)) or (not al_num_eq((bg & 7), 4)))):
            swap_bo = al_bool(al_num_eq((og & 7), 4))
            lb = (og if al_truthy(swap_bo) else bg)
            li = (bg if al_truthy(swap_bo) else og)
            return xa_be_x64_emit([148, addr_reg, lb, li, 0, 0], st)
        elif (al_truthy(o_var_p) and (og >= 0) and (not al_num_eq(og, addr_reg))):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit([23, addr_reg, og], __th_2)
        elif (al_truthy(b_var_p) and (bg >= 0) and (not al_num_eq(bg, addr_reg))):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_off, addr_reg, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit([23, addr_reg, bg], __th_2)
        else:
            t0 = xa_be_x64_pick_gpr_temp(([addr_reg, bg] if (bg >= 0) else [addr_reg]))
            tmp2 = xa_be_x64_fr_tmp2(fr)
            __th_1 = st
            __th_2 = xa_be_x64_emit([3, 5, tmp2, t0], __th_1)
            __th_3 = xa_be_x64_load_op_gpr(op_off, t0, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_3)
            __th_5 = xa_be_x64_emit([23, addr_reg, t0], __th_4)
            return xa_be_x64_emit([2, t0, 5, tmp2], __th_5)

# Load width `ty` from `[base_reg + disp]` into `dst-xloc` (using `r11` or `t0` if needed)
def xa_be_x64_load_from_mem(dst_xloc, ty, base_reg, disp, fr, st):
    if al_equal(ty, "f64"):
        dx = xa_be_x64_op_xmm_id(dst_xloc)
        if (dx >= 0):
            return xa_be_x64_emit([95, dx, base_reg, disp], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([2, 11, base_reg, disp], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    elif al_equal(ty, "f32"):
        dx = xa_be_x64_op_xmm_id(dst_xloc)
        if (dx >= 0):
            return xa_be_x64_emit([114, dx, base_reg, disp], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([135, 11, base_reg, disp], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    elif al_equal(ty, "b1"):
        dg = xa_be_x64_op_gpr_id(dst_xloc)
        if (dg >= 0):
            __th_1 = st
            __th_2 = xa_be_x64_emit([38, dg, base_reg, disp], __th_1)
            __th_3 = xa_be_x64_emit([28, dg, dg], __th_2)
            __th_4 = xa_be_x64_emit([140, "ne", dg], __th_3)
            return xa_be_x64_emit([141, dg], __th_4)
        else:
            t0 = xa_be_x64_pick_gpr_temp(None)
            tmp1 = xa_be_x64_fr_tmp1(fr)
            __th_1 = st
            __th_2 = xa_be_x64_emit([3, 5, tmp1, t0], __th_1)
            __th_3 = xa_be_x64_emit([38, t0, base_reg, disp], __th_2)
            __th_4 = xa_be_x64_emit([28, t0, t0], __th_3)
            __th_5 = xa_be_x64_emit([140, "ne", t0], __th_4)
            __th_6 = xa_be_x64_emit([141, t0], __th_5)
            __th_7 = xa_be_x64_store_gpr(dst_xloc, t0, __th_6)
            return xa_be_x64_emit([2, t0, 5, tmp1], __th_7)
    elif al_equal(ty, "i8"):
        dg = xa_be_x64_op_gpr_id(dst_xloc)
        if (dg >= 0):
            __th_1 = st
            __th_2 = xa_be_x64_emit([38, dg, base_reg, disp], __th_1)
            return xa_be_x64_wrap_reg_width(dg, "i8", True, __th_2)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([38, 11, base_reg, disp], __th_1)
            __th_3 = xa_be_x64_wrap_reg_width(11, "i8", True, __th_2)
            return xa_be_x64_store_gpr(dst_xloc, 11, __th_3)
    elif al_equal(ty, "i16"):
        dg = xa_be_x64_op_gpr_id(dst_xloc)
        if (dg >= 0):
            return xa_be_x64_emit([143, dg, base_reg, disp], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([143, 11, base_reg, disp], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    elif al_equal(ty, "i32"):
        dg = xa_be_x64_op_gpr_id(dst_xloc)
        if (dg >= 0):
            __th_1 = st
            __th_2 = xa_be_x64_emit([135, dg, base_reg, disp], __th_1)
            return xa_be_x64_wrap_reg_width(dg, "i32", True, __th_2)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([135, 11, base_reg, disp], __th_1)
            __th_3 = xa_be_x64_wrap_reg_width(11, "i32", True, __th_2)
            return xa_be_x64_store_gpr(dst_xloc, 11, __th_3)
    else:
        dg = xa_be_x64_op_gpr_id(dst_xloc)
        if (dg >= 0):
            return xa_be_x64_emit([2, dg, base_reg, disp], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([2, 11, base_reg, disp], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)

# Clean 16-bit load via movsx (Op 143) or movzx (Op 245, when `zext-p`) r64, word ptr [base+disp].
def xa_be_x64_load_i16_safe(dst_xloc, base_reg, disp, zext_p, fr, st):
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    opc = (245 if al_truthy(zext_p) else 143)
    if (dg >= 0):
        return xa_be_x64_emit([opc, dg, base_reg, disp], st)
    elif (not al_num_eq(base_reg, 11)):
        __th_1 = st
        __th_2 = xa_be_x64_emit([opc, 11, base_reg, disp], __th_1)
        return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    else:
        t0 = xa_be_x64_pick_gpr_temp([base_reg])
        tmp1 = xa_be_x64_fr_tmp1(fr)
        __th_1 = st
        __th_2 = xa_be_x64_emit([3, 5, tmp1, t0], __th_1)
        __th_3 = xa_be_x64_emit([opc, t0, base_reg, disp], __th_2)
        __th_4 = xa_be_x64_store_gpr(dst_xloc, t0, __th_3)
        return xa_be_x64_emit([2, t0, 5, tmp1], __th_4)

# Single-copy atomic 16-bit load via 8B-aligned qword read (for l.load.acq / l.load.sc)
def xa_be_x64_load_i16_atomic(dst_xloc, op_base, op_off, zext_p, loc_map, vmap, fr, data_map, st):
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    need_save_rcx = al_bool((not al_num_eq(dg, 1)))
    t0 = (dg if ((dg >= 0) and (not al_num_eq(dg, 1))) else xa_be_x64_pick_gpr_temp([1]))
    need_save_t0 = al_bool((not al_num_eq(dg, t0)))
    tmp1 = xa_be_x64_fr_tmp1(fr)
    tmp3 = xa_be_x64_fr_tmp3(fr)
    s0 = (xa_be_x64_emit([3, 5, tmp1, 1], st) if al_truthy(need_save_rcx) else st)
    s1 = (xa_be_x64_emit([3, 5, tmp3, t0], s0) if al_truthy(need_save_t0) else s0)
    s2a = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (lambda __th_8: xa_be_x64_emit([31, t0, 65535], __th_8))(xa_be_x64_emit([58, t0], __th_7))
                                                    )(xa_be_x64_emit([2, t0, 11, 0], __th_6))
                                            )(xa_be_x64_emit([31, 11, -8], __th_5))
                                    )(xa_be_x64_emit([34, 1, 3], __th_4))
                            )(xa_be_x64_emit([31, 1, 7], __th_3))
                    )(xa_be_x64_emit([1, 1, 11], __th_2))
            )(xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1))
    )(s1)
    s2 = (s2a if al_truthy(zext_p) else xa_be_x64_wrap_reg_width(t0, "i16", True, s2a))
    s3 = (xa_be_x64_emit([2, 1, 5, tmp1], s2) if al_truthy(need_save_rcx) else s2)
    s4 = xa_be_x64_store_gpr(dst_xloc, t0, s3)
    if al_truthy(need_save_t0):
        return xa_be_x64_emit([2, t0, 5, tmp3], s4)
    else:
        return s4

# Lower l.load / l.load.imm / l.load.vol / l.load.acq / l.load.sc, dispatching base+disp32
# direct loads, computed addresses, and single-copy atomic 16-bit loads.
def xa_be_x64_emit_load_ex(dst_xloc, args, dty, atom_p, zext_p, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else dty))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_off = nth(1, rem)
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    b_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
        if al_truthy(b_var_p)
        else None
    )
    bg = (xa_be_x64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    off_imm_p = (
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))
        if al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))
        else None
    )
    o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"))
    og = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
        if al_truthy(o_var_p)
        else -1
    )
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    if (al_truthy(atom_p) and al_equal(mty, "i16")):
        return xa_be_x64_load_i16_atomic(dst_xloc, op_base, op_off, zext_p, loc_map, vmap, fr, data_map, st)
    elif ((bg >= 0) and al_truthy(off_imm_p)):
        disp = xa_air_v_op_arg1(op_off)
        if (al_truthy(zext_p) and al_equal(mty, "i8")):
            rd = (dg if (dg >= 0) else 11)
            __th_1 = st
            __th_2 = xa_be_x64_emit([38, rd, bg, disp], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        elif (al_truthy(zext_p) and al_equal(mty, "i32")):
            rd = (dg if (dg >= 0) else 11)
            __th_1 = st
            __th_2 = xa_be_x64_emit([135, rd, bg, disp], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        elif al_equal(mty, "i16"):
            return xa_be_x64_load_i16_safe(dst_xloc, bg, disp, zext_p, fr, st)
        else:
            return xa_be_x64_load_from_mem(dst_xloc, mty, bg, disp, fr, st)
    elif ((al_equal(mty, "i8") or al_equal(mty, "b1")) and
        (al_truthy(xa_be_x64_sib_regs_ok_p(bg, og)) or al_truthy(xa_be_x64_sib_regs_ok_p(og, bg)))):
        swap_bo = al_bool((not al_truthy(xa_be_x64_sib_regs_ok_p(bg, og))))
        sb = (og if al_truthy(swap_bo) else bg)
        si = (bg if al_truthy(swap_bo) else og)
        rd = (dg if (dg >= 0) else 11)
        if al_equal(mty, "b1"):
            __th_1 = st
            __th_2 = xa_be_x64_emit([40, rd, sb, si], __th_1)
            __th_3 = xa_be_x64_emit([28, rd, rd], __th_2)
            __th_4 = xa_be_x64_emit([140, "ne", rd], __th_3)
            __th_5 = xa_be_x64_emit([141, rd], __th_4)
            return xa_be_x64_store_gpr(dst_xloc, rd, __th_5)
        elif al_truthy(zext_p):
            __th_1 = st
            __th_2 = xa_be_x64_emit([40, rd, sb, si], __th_1)
            return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([40, rd, sb, si], __th_1)
            __th_3 = xa_be_x64_wrap_reg_width(rd, "i8", True, __th_2)
            return xa_be_x64_store_gpr(dst_xloc, rd, __th_3)
    elif ((al_truthy(xa_be_x64_w64_p(mty)) or
            (al_truthy(zext_p) and (al_equal(mty, "i16") or al_equal(mty, "i32")))) and
        (al_truthy(xa_be_x64_sib_regs_ok_p(bg, og)) or al_truthy(xa_be_x64_sib_regs_ok_p(og, bg)))):
        swap_bo = al_bool((not al_truthy(xa_be_x64_sib_regs_ok_p(bg, og))))
        rd = (dg if (dg >= 0) else 11)
        opc = (246 if al_equal(mty, "i16") else (247 if al_equal(mty, "i32") else 187))
        __th_1 = st
        __th_2 = xa_be_x64_emit(
            [opc, rd, (og if al_truthy(swap_bo) else bg), (bg if al_truthy(swap_bo) else og)],
            __th_1
        )
        return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    else:
        use_t0 = (
            al_bool((dg < 0)) and
            (al_bool((not al_equal(mty, "f64"))) and al_bool((not al_equal(mty, "f32"))))
        )
        areg = (xa_be_x64_pick_gpr_temp(None) if al_truthy(use_t0) else 11)
        tmp0 = xa_be_x64_fr_tmp0(fr)
        disp = (xa_air_v_op_arg1(op_off) if al_truthy(off_imm_p) else 0)
        st0 = (xa_be_x64_emit([3, 5, tmp0, areg], st) if al_truthy(use_t0) else st)
        st1 = (
            xa_be_x64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, st0)
            if al_truthy(off_imm_p)
            else xa_be_x64_emit_addr_add(areg, op_base, op_off, loc_map, vmap, fr, data_map, st0)
        )
        st2 = ((
            lambda rd:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
                        )(xa_be_x64_emit([38, rd, areg, disp], __th_1))
                )(st1)
        )((dg if (dg >= 0) else 11)) if (al_truthy(zext_p) and al_equal(mty, "i8")) else ((
            lambda rd:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
                        )(xa_be_x64_emit([135, rd, areg, disp], __th_1))
                )(st1)
        )((dg if (dg >= 0) else 11)) if (al_truthy(zext_p) and al_equal(mty, "i32")) else (xa_be_x64_load_i16_safe(dst_xloc, areg, disp, zext_p, fr, st1) if al_equal(mty, "i16") else xa_be_x64_load_from_mem(dst_xloc, mty, areg, disp, fr, st1))))
        if al_truthy(use_t0):
            return xa_be_x64_emit([2, areg, 5, tmp0], st2)
        else:
            return st2

# Lower `l.load*` without forced zero-extension via `xa-be-x64-emit-load-ex`.
def xa_be_x64_emit_load(dst_xloc, args, dty, atom_p, loc_map, vmap, fr, data_map, st):
    return xa_be_x64_emit_load_ex(dst_xloc, args, dty, atom_p, None, loc_map, vmap, fr, data_map, st)

# Emit a sequentially-consistent memory barrier via locked `xchg [rbp+tmp2], r11`.
def xa_be_x64_emit_sc_fence(fr, st):
    __th_1 = st
    __th_2 = xa_be_x64_emit([4, 11, 0], __th_1)
    return xa_be_x64_emit([73, 5, xa_be_x64_fr_tmp2(fr), 11], __th_2)

# Lower `l.fence`: emit hardware I/O fences via opcode 186 (0=lfence, 1=sfence, 2=mfence) for io-acq/io-rel/io-seq,
# preserving legacy `(ord ...)` lowering otherwise. On x86-64 sfence orders stores only (not a full release fence).
def xa_be_x64_emit_fence(ins, args, fr, st):
    io_ord = xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins))
    if al_equal(io_ord, "io-acq"):
        return xa_be_x64_emit([186, 0], st)
    elif al_equal(io_ord, "io-rel"):
        return xa_be_x64_emit([186, 1], st)
    elif al_equal(io_ord, "io-seq"):
        return xa_be_x64_emit([186, 2], st)
    else:
        ord = (
            lambda h:
                ("sc" if (h is None) else str(tail(h)))
        )(xa_air_v_get_attr(xa_air_inst_attrs(ins), "ord"))
        if (al_equal(ord, "sc") or al_equal(ord, "acqrel")):
            __th_1 = st
            __th_2 = xa_be_x64_emit([4, 11, 0], __th_1)
            return xa_be_x64_emit([73, 5, xa_be_x64_fr_tmp2(fr), 11], __th_2)
        else:
            return st

# Emit a typed store (f64/f32/b1/i8/i16/i32/i64/val) to [base+disp], using xchg or a
# trailing SC fence when sequential consistency is required.
def xa_be_x64_store_to_mem(ty, base_reg, disp, op_val, sc_p, loc_map, vmap, fr, data_map, st):
    v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
    v_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
        if al_truthy(v_var_p)
        else None
    )
    vg = (xa_be_x64_op_gpr_id(v_xloc) if al_truthy(v_var_p) else -1)
    vx = (xa_be_x64_op_xmm_id(v_xloc) if al_truthy(v_var_p) else -1)
    st1 = ((
        xa_be_x64_emit([96, base_reg, disp, vx], st)
        if (vx >= 0)
        else (
            lambda t0, tmp1:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        (
                                            lambda __th_4:
                                                xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp1, __th_4)
                                        )(xa_be_x64_emit([96, base_reg, disp, t0], __th_3))
                                )(xa_be_x64_load_op_xmm(op_val, t0, loc_map, vmap, fr, data_map, __th_2))
                        )(xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, t0, __th_1))
                )(st)
        )(xa_be_x64_pick_xmm_temp(fr, None), xa_be_x64_fr_tmp1(fr))
    ) if al_equal(ty, "f64") else ((
        lambda need_cvt:
            (
                xa_be_x64_emit([115, base_reg, disp, vx], st)
                if ((vx >= 0) and (not al_truthy(need_cvt)))
                else (
                    lambda t0:
                        (
                            lambda tmp1:
                                (
                                    lambda s0:
                                        (
                                            lambda s1:
                                                (
                                                    lambda s2:
                                                        (
                                                            lambda __th_1:
                                                                (
                                                                    lambda __th_2:
                                                                        xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp1, __th_2)
                                                                )(xa_be_x64_emit([115, base_reg, disp, t0], __th_1))
                                                        )(s2)
                                                )((xa_be_x64_emit([117, t0, t0], s1) if al_truthy(need_cvt) else s1))
                                        )(xa_be_x64_load_op_xmm(op_val, t0, loc_map, vmap, fr, data_map, s0))
                                )(xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, t0, st))
                        )(xa_be_x64_fr_tmp1(fr))
                )(xa_be_x64_pick_xmm_temp(fr, None))
            )
    )((
            al_bool((not al_truthy(v_var_p))) and
            al_bool((not al_eq(xa_air_v_op_tag(op_val), sym("imm-i"))))
        )) if al_equal(ty, "f32") else ((
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                xa_be_x64_emit([39, base_reg, disp, 11], __th_5)
                                        )(xa_be_x64_emit([141, 11], __th_4))
                                )(xa_be_x64_emit([140, "ne", 11], __th_3))
                        )(xa_be_x64_emit([28, 11, 11], __th_2))
                )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
        )(st)
        if (not al_num_eq(base_reg, 11))
        else (
            lambda t0, tmp1:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        (
                                            lambda __th_4:
                                                (
                                                    lambda __th_5:
                                                        (
                                                            lambda __th_6:
                                                                (
                                                                    lambda __th_7:
                                                                        xa_be_x64_emit([2, t0, 5, tmp1], __th_7)
                                                                )(xa_be_x64_emit([39, base_reg, disp, t0], __th_6))
                                                        )(xa_be_x64_emit([141, t0], __th_5))
                                                )(xa_be_x64_emit([140, "ne", t0], __th_4))
                                        )(xa_be_x64_emit([28, t0, t0], __th_3))
                                )(xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2))
                        )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
                )(st)
        )(xa_be_x64_pick_gpr_temp([base_reg]), xa_be_x64_fr_tmp1(fr))
    ) if al_equal(ty, "b1") else ((xa_be_x64_emit([39, base_reg, disp, vg], st) if (vg >= 0) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([39, base_reg, disp, 11], __th_2)
            )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(st) if (not al_num_eq(base_reg, 11)) else (
        lambda t0, tmp1:
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_emit([2, t0, 5, tmp1], __th_4)
                                    )(xa_be_x64_emit([39, base_reg, disp, t0], __th_3))
                            )(xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2))
                    )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
            )(st)
    )(xa_be_x64_pick_gpr_temp([base_reg]), xa_be_x64_fr_tmp1(fr)))) if al_equal(ty, "i8") else ((xa_be_x64_emit([144, base_reg, disp, vg], st) if (vg >= 0) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([144, base_reg, disp, 11], __th_2)
            )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(st) if (not al_num_eq(base_reg, 11)) else (
        lambda t0, tmp1:
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_emit([2, t0, 5, tmp1], __th_4)
                                    )(xa_be_x64_emit([144, base_reg, disp, t0], __th_3))
                            )(xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2))
                    )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
            )(st)
    )(xa_be_x64_pick_gpr_temp([base_reg]), xa_be_x64_fr_tmp1(fr)))) if al_equal(ty, "i16") else ((xa_be_x64_emit([136, base_reg, disp, vg], st) if (vg >= 0) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([136, base_reg, disp, 11], __th_2)
            )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(st) if (not al_num_eq(base_reg, 11)) else (
        lambda t0, tmp1:
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_emit([2, t0, 5, tmp1], __th_4)
                                    )(xa_be_x64_emit([136, base_reg, disp, t0], __th_3))
                            )(xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2))
                    )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
            )(st)
    )(xa_be_x64_pick_gpr_temp([base_reg]), xa_be_x64_fr_tmp1(fr)))) if al_equal(ty, "i32") else ((
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([73, base_reg, disp, 11], __th_2)
                )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
        )(st)
        if (not al_num_eq(base_reg, 11))
        else (
            lambda t0, tmp1:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        (
                                            lambda __th_4:
                                                xa_be_x64_emit([2, t0, 5, tmp1], __th_4)
                                        )(xa_be_x64_emit([73, base_reg, disp, t0], __th_3))
                                )(xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2))
                        )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
                )(st)
        )(xa_be_x64_pick_gpr_temp([base_reg]), xa_be_x64_fr_tmp1(fr))
    ) if al_truthy(sc_p) else (
        xa_be_x64_emit([3, base_reg, disp, vg], st)
        if (vg >= 0)
        else (
            lambda imm32:
                (xa_be_x64_emit([142, base_reg, disp, imm32], st) if (not (imm32 is None)) else ((
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_emit([3, base_reg, disp, 11], __th_2)
                        )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
                )(st) if (not al_num_eq(base_reg, 11)) else (
                    lambda t0, tmp1:
                        (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        (
                                            lambda __th_3:
                                                (
                                                    lambda __th_4:
                                                        xa_be_x64_emit([2, t0, 5, tmp1], __th_4)
                                                )(xa_be_x64_emit([3, base_reg, disp, t0], __th_3))
                                        )(xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2))
                                )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
                        )(st)
                )(xa_be_x64_pick_gpr_temp([base_reg]), xa_be_x64_fr_tmp1(fr))))
        )(xa_be_x64_const_i32_if_ok(op_val, None, data_map))
    ))))))))
    if (al_truthy(sc_p) and
        (al_equal(ty, "b1") or
            al_equal(ty, "i8") or
            al_equal(ty, "i16") or
            al_equal(ty, "i32") or
            al_equal(ty, "f32") or
            al_equal(ty, "f64"))):
        return xa_be_x64_emit_sc_fence(fr, st1)
    else:
        return st1

# Lower l.store / l.store.vol / l.store.rel / l.store.sc using direct [base+disp32] or an address temp.
def xa_be_x64_emit_store(args, sc_p, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_off = nth(1, rem)
    op_val = nth(2, rem)
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else (("i64" if (xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_val)) is None) else "val") if al_eq(xa_air_v_op_tag(op_val), sym("var")) else "i64")))
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    b_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
        if al_truthy(b_var_p)
        else None
    )
    bg = (xa_be_x64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    off_imm_p = (
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))
        if al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))
        else None
    )
    o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"))
    og = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
        if al_truthy(o_var_p)
        else -1
    )
    v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
    v_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
        if al_truthy(v_var_p)
        else None
    )
    vg = (xa_be_x64_op_gpr_id(v_xloc) if al_truthy(v_var_p) else -1)
    if ((bg >= 0) and al_truthy(off_imm_p)):
        return xa_be_x64_store_to_mem(mty, bg, xa_air_v_op_arg1(op_off), op_val, sc_p, loc_map, vmap, fr, data_map, st)
    elif ((not al_truthy(sc_p)) and
        al_equal(mty, "i8") and
        (al_truthy(xa_be_x64_sib_regs_ok_p(bg, og)) or al_truthy(xa_be_x64_sib_regs_ok_p(og, bg)))):
        swap_bo = al_bool((not al_truthy(xa_be_x64_sib_regs_ok_p(bg, og))))
        sb = (og if al_truthy(swap_bo) else bg)
        si = (bg if al_truthy(swap_bo) else og)
        if (vg >= 0):
            return xa_be_x64_emit([41, sb, si, vg], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit([41, sb, si, 11], __th_2)
    elif ((not al_truthy(sc_p)) and
        al_truthy(xa_be_x64_w64_p(mty)) and
        (al_truthy(xa_be_x64_sib_regs_ok_p(bg, og)) or al_truthy(xa_be_x64_sib_regs_ok_p(og, bg)))):
        swap_bo = al_bool((not al_truthy(xa_be_x64_sib_regs_ok_p(bg, og))))
        sb = (og if al_truthy(swap_bo) else bg)
        si = (bg if al_truthy(swap_bo) else og)
        if (vg >= 0):
            return xa_be_x64_emit([188, sb, si, vg], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit([188, sb, si, 11], __th_2)
    elif ((not al_truthy(sc_p)) and
        (not al_equal(mty, "b1")) and
        ((vg >= 0) or
            (al_truthy(xa_be_x64_w64_p(mty)) and
                (not (xa_be_x64_const_i32_if_ok(op_val, None, data_map) is None))))):
        disp = (xa_air_v_op_arg1(op_off) if al_truthy(off_imm_p) else 0)
        st1 = (
            xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st)
            if al_truthy(off_imm_p)
            else xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, st)
        )
        return xa_be_x64_store_to_mem(mty, 11, disp, op_val, None, loc_map, vmap, fr, data_map, st1)
    else:
        areg = xa_be_x64_pick_gpr_temp(([vg] if (vg >= 0) else None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        disp = (xa_air_v_op_arg1(op_off) if al_truthy(off_imm_p) else 0)
        st0 = xa_be_x64_emit([3, 5, tmp0, areg], st)
        st1 = (
            xa_be_x64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, st0)
            if al_truthy(off_imm_p)
            else xa_be_x64_emit_addr_add(areg, op_base, op_off, loc_map, vmap, fr, data_map, st0)
        )
        __th_1 = st1
        __th_2 = xa_be_x64_store_to_mem(mty, areg, disp, op_val, sc_p, loc_map, vmap, fr, data_map, __th_1)
        return xa_be_x64_emit([2, areg, 5, tmp0], __th_2)

# Compute indexed byte address `base + idx * scale + disp` into areg without clobbering live vregs.
def xa_be_x64_emit_idx_addr_clean(areg, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, st):
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    bg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_truthy(b_var_p)
        else -1
    )
    sc_var_p = (al_bool((not (op_sc is None))) and al_eq(xa_air_v_op_tag(op_sc), sym("var")))
    sg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_sc), loc_map, vmap, fr))
        if al_truthy(sc_var_p)
        else -1
    )
    disp_var_p = (al_bool((not (op_disp is None))) and al_eq(xa_air_v_op_tag(op_disp), sym("var")))
    dg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_disp), loc_map, vmap, fr))
        if al_truthy(disp_var_p)
        else -1
    )
    sc_imm_p = (al_bool((not (op_sc is None))) and al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")))
    sc_val = (8 if (op_sc is None) else (xa_air_v_op_arg1(op_sc) if al_truthy(sc_imm_p) else -1))
    disp_imm_ok = (
        True
        if (op_disp is None)
        else (
            xa_be_x64_i32_fits(xa_air_v_op_arg1(op_disp))
            if al_eq(xa_air_v_op_tag(op_disp), sym("imm-i"))
            else None
        )
    )
    disp_val = (0 if (op_disp is None) else (xa_air_v_op_arg1(op_disp) if al_truthy(disp_imm_ok) else 0))
    lsc = (0 if al_num_eq(sc_val, 1) else (1 if al_num_eq(sc_val, 2) else (2 if al_num_eq(sc_val, 4) else (3 if al_num_eq(sc_val, 8) else -1))))
    use_r11_t0 = (
        (
            ((disp_imm_ok if al_truthy(xa_be_x64_i32_fits(sc_val)) else None) if (sc_val >= 0) else None)
            if (not al_num_eq(bg, 11))
            else None
        )
        if (not al_num_eq(areg, 11))
        else None
    )
    if ((bg >= 0) and (not al_num_eq(bg, 11)) and (lsc >= 0) and al_truthy(disp_imm_ok)):
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_x64_emit([148, areg, bg, 11, lsc, disp_val], __th_2)
    else:
        forb0 = ([areg, bg] if (bg >= 0) else [areg])
        forb1 = (cons(sg, forb0) if (sg >= 0) else forb0)
        forb = (cons(dg, forb1) if (dg >= 0) else forb1)
        t0 = (11 if al_truthy(use_r11_t0) else xa_be_x64_pick_gpr_temp(forb))
        tmp1 = xa_be_x64_fr_tmp1(fr)
        st0 = (st if al_truthy(use_r11_t0) else xa_be_x64_emit([3, 5, tmp1, t0], st))
        st1 = xa_be_x64_load_op_gpr(op_idx, t0, loc_map, vmap, fr, None, data_map, st0)
        st2 = (st1 if al_num_eq(sc_val, 1) else (xa_be_x64_emit([34, t0, 1], st1) if al_num_eq(sc_val, 2) else (xa_be_x64_emit([34, t0, 2], st1) if al_num_eq(sc_val, 4) else (xa_be_x64_emit([34, t0, 3], st1) if al_num_eq(sc_val, 8) else (xa_be_x64_emit([77, t0, t0, sc_val], st1) if ((sc_val >= 0) and al_truthy(xa_be_x64_i32_fits(sc_val))) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([37, t0, 11], __th_2)
                )(xa_be_x64_load_op_gpr(op_sc, 11, loc_map, vmap, fr, None, data_map, __th_1))
        )(st1))))))
        st3 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([23, t0, 11], __th_2)
                    )(xa_be_x64_load_op_gpr(op_disp, 11, loc_map, vmap, fr, None, data_map, __th_1))
            )(st2)
            if ((not (op_disp is None)) and (not al_truthy(disp_imm_ok)))
            else st2
        )
        st4 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([23, areg, t0], __th_2)
                )(xa_be_x64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, __th_1))
        )(st3)
        st5 = (
            xa_be_x64_emit([11, areg, disp_val], st4)
            if (al_truthy(disp_imm_ok) and (not al_num_eq(disp_val, 0)))
            else st4
        )
        if al_truthy(use_r11_t0):
            return st5
        else:
            return xa_be_x64_emit([2, t0, 5, tmp1], st5)

# Extract an optional disp32 displacement for x86-64 SIB addressing, or nil if dynamic/out-of-range.
def xa_be_x64_sib_disp_val(op_disp):
    if (op_disp is None):
        return 0
    elif (al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")) and
        al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_disp)))):
        return xa_air_v_op_arg1(op_disp)
    else:
        return None

# Extract an immediate index scale factor (default 8 when omitted), or -1 if dynamic.
def xa_be_x64_imm_scale(op_sc):
    if (op_sc is None):
        return 8
    elif al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")):
        return xa_air_v_op_arg1(op_sc)
    else:
        return -1

# Verify base/index GPRs are valid for direct x86-64 SIB encoding (rejecting r11 scratch and an rsp index).
def xa_be_x64_sib_regs_ok_p(bg, ig):
    return (
        al_bool((bg >= 0)) and
        (
            al_bool((not al_num_eq(bg, 11))) and
            (al_bool((ig >= 0)) and (al_bool((not al_num_eq(ig, 11))) and al_bool((not al_num_eq(ig, 4)))))
        )
    )

# Whether an immediate index scale has a register-only address form in xa-be-x64-emit-lea-scaled.
def xa_be_x64_lea_scale_p(sc):
    return (
        al_bool(al_num_eq(sc, 1)) or
        (
            al_bool(al_num_eq(sc, 2)) or
            (al_bool(al_num_eq(sc, 4)) or (al_bool(al_num_eq(sc, 8)) or al_bool(al_num_eq(sc, 16))))
        )
    )

# r11 = bg + ig * sc for register-resident base and index (one lea-sib; scale 16 doubles the index first), so an
# indexed f64/f32 access needs no saved temporary.
def xa_be_x64_emit_lea_scaled(bg, ig, sc, st):
    if al_num_eq(sc, 16):
        __th_1 = st
        __th_2 = xa_be_x64_emit([148, 11, ig, ig, 0, 0], __th_1)
        return xa_be_x64_emit([148, 11, bg, 11, 3, 0], __th_2)
    else:
        return xa_be_x64_emit(
            [
                148,
                11,
                bg,
                ig,
                (0 if al_num_eq(sc, 1) else (1 if al_num_eq(sc, 2) else (2 if al_num_eq(sc, 4) else 3))),
                0
            ],
            st
        )

# Lower indexed l.loadx using direct x86-64 SIB loads (scales 1/4/8) when legal, else clean address calc.
def xa_be_x64_emit_loadx_ex(dst_xloc, args, dty, zext_p, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else dty))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_idx = nth(1, rem)
    nrem = xa_list_len(rem)
    op_sc = (nth(2, rem) if (nrem >= 3) else None)
    op_disp = (nth(3, rem) if (nrem >= 4) else None)
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    bg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_base), sym("var"))
        else -1
    )
    ig = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_idx), sym("var"))
        else -1
    )
    sc_val = xa_be_x64_imm_scale(op_sc)
    disp_val = xa_be_x64_sib_disp_val(op_disp)
    sib_both = xa_be_x64_sib_regs_ok_p(bg, ig)
    sib_load_idx = (
        al_bool((not al_truthy(sib_both))) and
        (al_bool((bg >= 0)) and (al_bool((not al_num_eq(bg, 11))) and al_bool((ig < 0))))
    )
    sib_load_base = (
        al_bool((not al_truthy(sib_both))) and
        (
            al_bool((bg < 0)) and
            (
                al_bool((ig >= 0)) and
                (al_bool((not al_num_eq(ig, 11))) and al_bool((not al_num_eq((ig & 7), 4))))
            )
        )
    )
    sib_ok = (
        (
            sib_both
            if al_truthy(sib_both)
            else (sib_load_idx if al_truthy(sib_load_idx) else sib_load_base)
        )
        if (not (disp_val is None))
        else None
    )
    sib_b = (11 if al_truthy(sib_load_base) else bg)
    sib_i = (11 if al_truthy(sib_load_idx) else ig)
    if (al_truthy(sib_ok) and
        al_num_eq(sc_val, 8) and
        (al_equal(mty, "i64") or al_equal(mty, "val") or al_equal(mty, "ptr"))):
        rd = (dg if (dg >= 0) else 11)
        st0 = (xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_idx) else (xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_base) else st))
        __th_1 = st0
        __th_2 = xa_be_x64_emit(
            ([44, rd, sib_b, sib_i] if al_num_eq(disp_val, 0) else [44, rd, sib_b, sib_i, disp_val]),
            __th_1
        )
        return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    elif (al_truthy(sib_ok) and al_num_eq(sc_val, 1) and al_truthy(xa_be_x64_w64_p(mty))):
        rd = (dg if (dg >= 0) else 11)
        st0 = (xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_idx) else (xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_base) else st))
        __th_1 = st0
        __th_2 = xa_be_x64_emit(
            ([187, rd, sib_b, sib_i] if al_num_eq(disp_val, 0) else [187, rd, sib_b, sib_i, disp_val]),
            __th_1
        )
        return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    elif (al_truthy(sib_ok) and al_num_eq(sc_val, 4) and al_equal(mty, "i32")):
        rd = (dg if (dg >= 0) else 11)
        opc = (42 if al_truthy(zext_p) else 120)
        st0 = (xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_idx) else (xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_base) else st))
        __th_1 = st0
        __th_2 = xa_be_x64_emit(
            ([opc, rd, sib_b, sib_i] if al_num_eq(disp_val, 0) else [opc, rd, sib_b, sib_i, disp_val]),
            __th_1
        )
        return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    elif (al_truthy(sib_ok) and
        al_num_eq(sc_val, 1) and
        (al_equal(mty, "i32") or (al_truthy(zext_p) and al_equal(mty, "i16")))):
        rd = (dg if (dg >= 0) else 11)
        opc = (246 if al_equal(mty, "i16") else 247)
        st0 = (xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_idx) else (xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_base) else st))
        st1 = xa_be_x64_emit(
            ([opc, rd, sib_b, sib_i] if al_num_eq(disp_val, 0) else [opc, rd, sib_b, sib_i, disp_val]),
            st0
        )
        st2 = (st1 if al_truthy(zext_p) else xa_be_x64_wrap_reg_width(rd, "i32", True, st1))
        return xa_be_x64_store_gpr(dst_xloc, rd, st2)
    elif (al_truthy(sib_ok) and al_num_eq(sc_val, 1) and al_equal(mty, "i8")):
        rd = (dg if (dg >= 0) else 11)
        st0 = (xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_idx) else (xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_base) else st))
        if al_truthy(zext_p):
            __th_1 = st0
            __th_2 = xa_be_x64_emit(
                ([40, rd, sib_b, sib_i] if al_num_eq(disp_val, 0) else [40, rd, sib_b, sib_i, disp_val]),
                __th_1
            )
            return xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        else:
            __th_1 = st0
            __th_2 = xa_be_x64_emit(
                ([40, rd, sib_b, sib_i] if al_num_eq(disp_val, 0) else [40, rd, sib_b, sib_i, disp_val]),
                __th_1
            )
            __th_3 = xa_be_x64_wrap_reg_width(rd, "i8", True, __th_2)
            return xa_be_x64_store_gpr(dst_xloc, rd, __th_3)
    elif (al_truthy(sib_ok) and al_num_eq(sc_val, 1) and al_equal(mty, "b1") and (dg >= 0)):
        st0 = (xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_idx) else (xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) if al_truthy(sib_load_base) else st))
        __th_1 = st0
        __th_2 = xa_be_x64_emit(
            ([40, dg, sib_b, sib_i] if al_num_eq(disp_val, 0) else [40, dg, sib_b, sib_i, disp_val]),
            __th_1
        )
        __th_3 = xa_be_x64_emit([28, dg, dg], __th_2)
        __th_4 = xa_be_x64_emit([140, "ne", dg], __th_3)
        return xa_be_x64_emit([141, dg], __th_4)
    elif ((al_equal(mty, "f64") or al_equal(mty, "f32")) and
        al_truthy(sib_both) and
        (not (disp_val is None)) and
        (xa_be_x64_op_xmm_id(dst_xloc) >= 0) and
        (al_num_eq(sc_val, 1) or al_num_eq(sc_val, 2) or al_num_eq(sc_val, 4) or al_num_eq(sc_val, 8))):
        return xa_be_x64_emit(
            [
                (196 if al_equal(mty, "f64") else 197),
                xa_be_x64_op_xmm_id(dst_xloc),
                bg,
                ig,
                disp_val,
                (0 if al_num_eq(sc_val, 1) else (1 if al_num_eq(sc_val, 2) else (2 if al_num_eq(sc_val, 4) else 3)))
            ],
            st
        )
    elif ((al_equal(mty, "f64") or al_equal(mty, "f32")) and
        al_truthy(sib_both) and
        (not (disp_val is None)) and
        al_truthy(xa_be_x64_lea_scale_p(sc_val))):
        return xa_be_x64_load_from_mem(dst_xloc, mty, 11, disp_val, fr, xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st))
    else:
        use_t0 = (
            al_bool((dg < 0)) and
            (al_bool((not al_equal(mty, "f64"))) and al_bool((not al_equal(mty, "f32"))))
        )
        areg = (xa_be_x64_pick_gpr_temp(None) if al_truthy(use_t0) else 11)
        tmp0 = xa_be_x64_fr_tmp0(fr)
        st0 = (xa_be_x64_emit([3, 5, tmp0, areg], st) if al_truthy(use_t0) else st)
        lsh = (0 if al_num_eq(sc_val, 1) else (1 if al_num_eq(sc_val, 2) else (2 if al_num_eq(sc_val, 4) else (3 if al_num_eq(sc_val, 8) else -1))))
        st1 = (
            xa_be_x64_emit([148, 11, bg, ig, lsh, disp_val], st0)
            if ((not al_truthy(use_t0)) and al_truthy(sib_both) and (not (disp_val is None)) and (lsh >= 0))
            else xa_be_x64_emit_idx_addr_clean(areg, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, st0)
        )
        st2 = ((
            lambda rd:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
                        )(xa_be_x64_emit([38, rd, areg, 0], __th_1))
                )(st1)
        )((dg if (dg >= 0) else 11)) if (al_truthy(zext_p) and al_equal(mty, "i8")) else ((
            lambda rd:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
                        )(xa_be_x64_emit([135, rd, areg, 0], __th_1))
                )(st1)
        )((dg if (dg >= 0) else 11)) if (al_truthy(zext_p) and al_equal(mty, "i32")) else (xa_be_x64_load_i16_safe(dst_xloc, areg, 0, zext_p, fr, st1) if al_equal(mty, "i16") else xa_be_x64_load_from_mem(dst_xloc, mty, areg, 0, fr, st1))))
        if al_truthy(use_t0):
            return xa_be_x64_emit([2, areg, 5, tmp0], st2)
        else:
            return st2

