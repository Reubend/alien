# [Alien pure view (python) | 134 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Save callee-saved root GPRs into counted GC slots, pairing adjacent slots into `stp-off` when in simm7 range.
def xa_be_a64_save_regs_onto_gc(regs, idx, st):
    if (regs is None):
        return st
    else:
        rid0 = xa_be_a64_gpr_id(head(regs))
        off0 = xa_be_a64_gc_slot_off(idx)
        if pairp(tail(regs)):
            rid1 = xa_be_a64_gpr_id(head(tail(regs)))
            off1 = xa_be_a64_gc_slot_off(al_wrap((idx + 1)))
            if ((off1 >= -512) and (off1 <= 504) and al_num_eq((off1 & 7), 0)):
                return xa_be_a64_save_regs_onto_gc(tail(tail(regs)), al_wrap((idx + 2)), xa_be_a64_emit([sym("stp-off"), rid1, rid0, 29, al_div(off1, 8)], st))
            else:
                return xa_be_a64_save_regs_onto_gc(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_store_off(sym("x"), rid0, 29, off0, 17, st))
        else:
            return xa_be_a64_save_regs_onto_gc(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_store_off(sym("x"), rid0, 29, off0, 17, st))

# Zero-initialize remaining counted GC slots with tagged nil in `nreg` (`16` or `17`), pairing adjacent stores via `stp-off`.
# local
def xa_be_a64_init_nil_slots_loop_reg(nreg, idx, lim, st):
    if (idx >= lim):
        return st
    elif (al_wrap((idx + 1)) < lim):
        off1 = xa_be_a64_gc_slot_off(al_wrap((idx + 1)))
        if ((off1 >= -512) and (off1 <= 504) and al_num_eq((off1 & 7), 0)):
            return xa_be_a64_init_nil_slots_loop_reg(nreg, al_wrap((idx + 2)), lim, xa_be_a64_emit([sym("stp-off"), nreg, nreg, 29, (off1 >> 3)], st))
        else:
            return xa_be_a64_init_nil_slots_loop_reg(nreg, al_wrap((idx + 1)), lim, xa_be_a64_emit_store_off(
                sym("x"),
                nreg,
                29,
                xa_be_a64_gc_slot_off(idx),
                (16 if al_num_eq(nreg, 17) else 17),
                st
            ))
    else:
        return xa_be_a64_init_nil_slots_loop_reg(nreg, al_wrap((idx + 1)), lim, xa_be_a64_emit_store_off(
            sym("x"),
            nreg,
            29,
            xa_be_a64_gc_slot_off(idx),
            (16 if al_num_eq(nreg, 17) else 17),
            st
        ))

# Zero-initialize remaining counted GC slots with tagged nil (`x16 = 7`), pairing adjacent stores via `stp-off`.
def xa_be_a64_init_nil_slots_loop(idx, lim, st):
    return xa_be_a64_init_nil_slots_loop_reg(16, idx, lim, st)

# Fill aligned runs of four counted root slots with one pair of 128-bit nil vectors.
def xa_be_a64_init_nil_quads(idx, end, st):
    if (idx >= end):
        return st
    else:
        off = xa_be_a64_gc_slot_off(al_wrap((idx + 3)))
        return xa_be_a64_init_nil_quads(al_wrap((idx + 4)), end, xa_be_a64_emit([sym("stp-q-off"), 31, 31, 29, (off >> 4)], st))

# Fill counted GC slots `idx..lim-1` from tagged-nil GPR `nreg` (`16` or `17`), using 128-bit `stp-q` for >=8 aligned slots.
def xa_be_a64_init_nil_slots_reg(nreg, idx, lim, st):
    start = (al_wrap((idx + 1)) if al_num_eq((idx & 1), 0) else idx)
    bound = (lim if (lim < 127) else 127)
    n = al_wrap((bound - start))
    if (n < 8):
        return xa_be_a64_init_nil_slots_loop_reg(nreg, idx, lim, st)
    else:
        end = al_wrap((start + (n & -4)))
        __th_1 = st
        __th_2 = xa_be_a64_init_nil_slots_loop_reg(nreg, idx, start, __th_1)
        __th_3 = xa_be_a64_emit([sym("v-dup-gpr"), sym("d2"), 31, nreg], __th_2)
        __th_4 = xa_be_a64_init_nil_quads(start, end, __th_3)
        return xa_be_a64_init_nil_slots_loop_reg(nreg, end, lim, __th_4)

# Use the reserved v31 scratch only in entry initialization, where no SIMD operands are live in it.
# Retain the scalar path unless at least two aligned quads fit the pair store's signed imm7.
def xa_be_a64_init_nil_slots(idx, lim, st):
    return xa_be_a64_init_nil_slots_reg(16, idx, lim, st)

# Pair each callee-saved root GPR with its counted GC slot offset (`-16, -24, ...`).
def xa_be_a64_root_reg_offs(regs, idx, acc):
    if (regs is None):
        return reverse(acc)
    else:
        return xa_be_a64_root_reg_offs(tail(regs), al_wrap((idx + 1)), cons(cons(head(regs), xa_be_a64_gc_slot_off(idx)), acc))

# Save raw callee-saved GPRs or FPRs to their frame slots, pairing adjacent GPR/FP slots into `stp-off`/`stp-d-off`.
def xa_be_a64_save_raw_pairs(wk, pairs, st):
    if (pairs is None):
        return st
    else:
        p0 = head(pairs)
        r0 = (xa_be_a64_fpr_id(head(p0)) if al_eq(wk, sym("d")) else xa_be_a64_gpr_id(head(p0)))
        off0 = tail(p0)
        if ((al_eq(wk, sym("x")) or al_eq(wk, sym("d"))) and pairp(tail(pairs))):
            p1 = head(tail(pairs))
            r1 = (xa_be_a64_fpr_id(head(p1)) if al_eq(wk, sym("d")) else xa_be_a64_gpr_id(head(p1)))
            off1 = tail(p1)
            pop = (sym("stp-d-off") if al_eq(wk, sym("d")) else sym("stp-off"))
            if (al_num_eq(off1, al_wrap((off0 - 8))) and
                (off1 >= -512) and
                (off1 <= 504) and
                al_num_eq((off1 & 7), 0)):
                return xa_be_a64_save_raw_pairs(wk, tail(tail(pairs)), xa_be_a64_emit([pop, r1, r0, 29, al_div(off1, 8)], st))
            else:
                return xa_be_a64_save_raw_pairs(wk, tail(pairs), xa_be_a64_emit_store_off(wk, r0, 29, off0, 17, st))
        else:
            return xa_be_a64_save_raw_pairs(wk, tail(pairs), xa_be_a64_emit_store_off(wk, r0, 29, off0, 17, st))

# Restore callee-saved root GPRs from counted GC slots, pairing adjacent loads into `ldp-off` when safe.
def xa_be_a64_restore_roots_counted(regs, idx, st):
    if (regs is None):
        return st
    else:
        rid0 = xa_be_a64_gpr_id(head(regs))
        off0 = xa_be_a64_gc_slot_off(idx)
        if pairp(tail(regs)):
            rid1 = xa_be_a64_gpr_id(head(tail(regs)))
            off1 = xa_be_a64_gc_slot_off(al_wrap((idx + 1)))
            if ((not al_num_eq(rid0, rid1)) and (off1 >= -512) and (off1 <= 504) and al_num_eq((off1 & 7), 0)):
                return xa_be_a64_restore_roots_counted(tail(tail(regs)), al_wrap((idx + 2)), xa_be_a64_emit([sym("ldp-off"), rid1, rid0, 29, al_div(off1, 8)], st))
            else:
                return xa_be_a64_restore_roots_counted(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_load_off(sym("x"), rid0, 29, off0, 17, st))
        else:
            return xa_be_a64_restore_roots_counted(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_load_off(sym("x"), rid0, 29, off0, 17, st))

# Restore raw callee-saved GPRs or FPRs from their frame slots, pairing adjacent GPR/FP loads via `ldp-off`/`ldp-d-off`.
def xa_be_a64_restore_raw_pairs(wk, pairs, st):
    if (pairs is None):
        return st
    else:
        p0 = head(pairs)
        r0 = (xa_be_a64_fpr_id(head(p0)) if al_eq(wk, sym("d")) else xa_be_a64_gpr_id(head(p0)))
        off0 = tail(p0)
        if ((al_eq(wk, sym("x")) or al_eq(wk, sym("d"))) and pairp(tail(pairs))):
            p1 = head(tail(pairs))
            r1 = (xa_be_a64_fpr_id(head(p1)) if al_eq(wk, sym("d")) else xa_be_a64_gpr_id(head(p1)))
            off1 = tail(p1)
            pop = (sym("ldp-d-off") if al_eq(wk, sym("d")) else sym("ldp-off"))
            if ((not al_num_eq(r0, r1)) and
                al_num_eq(off1, al_wrap((off0 - 8))) and
                (off1 >= -512) and
                (off1 <= 504) and
                al_num_eq((off1 & 7), 0)):
                return xa_be_a64_restore_raw_pairs(wk, tail(tail(pairs)), xa_be_a64_emit([pop, r1, r0, 29, al_div(off1, 8)], st))
            else:
                return xa_be_a64_restore_raw_pairs(wk, tail(pairs), xa_be_a64_emit_load_off(wk, r0, 29, off0, 17, st))
        else:
            return xa_be_a64_restore_raw_pairs(wk, tail(pairs), xa_be_a64_emit_load_off(wk, r0, 29, off0, 17, st))

# When `(prof-fid N)` is set, increment `xpc_N_c` and record entry `CNTVCT_EL0` counter in the frame.
def xa_be_a64_emit_prof_entry(fr, st):
    fid = xa_be_a64_fr_prof_fid(fr)
    if (fid is None):
        return st
    else:
        clbl = ("xpc_" + str(fid) + "_c")
        poff = xa_be_a64_fr_prof_off(fr)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("adr-lbl"), 16, clbl], __th_1)
        __th_3 = xa_be_a64_emit([sym("ldr-x"), 17, 16, 0], __th_2)
        __th_4 = xa_be_a64_emit([sym("add-i"), 17, 17, 1], __th_3)
        __th_5 = xa_be_a64_emit([sym("str-x"), 17, 16, 0], __th_4)
        __th_6 = xa_be_a64_emit([sym("mrs-cntvct"), 16], __th_5)
        return xa_be_a64_emit_store_off(sym("x"), 16, 29, poff, 17, __th_6)

# When `(prof-fid N)` is set, add elapsed `CNTVCT_EL0` ticks since entry into `xpc_N_t`.
def xa_be_a64_emit_prof_exit(fr, st):
    fid = xa_be_a64_fr_prof_fid(fr)
    if (fid is None):
        return st
    else:
        tlbl = ("xpc_" + str(fid) + "_t")
        poff = xa_be_a64_fr_prof_off(fr)
        t0 = xa_be_a64_pick_gpr_temp(None)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1)
        __th_3 = xa_be_a64_emit([sym("str-x"), t0, 31, 0], __th_2)
        __th_4 = xa_be_a64_emit([sym("mrs-cntvct"), 16], __th_3)
        __th_5 = xa_be_a64_emit_load_off(sym("x"), t0, 29, poff, 17, __th_4)
        __th_6 = xa_be_a64_emit([sym("sub-r"), 16, 16, t0], __th_5)
        __th_7 = xa_be_a64_emit([sym("adr-lbl"), t0, tlbl], __th_6)
        __th_8 = xa_be_a64_emit([sym("ldr-x"), 17, t0, 0], __th_7)
        __th_9 = xa_be_a64_emit([sym("add-r"), 16, 16, 17], __th_8)
        __th_10 = xa_be_a64_emit([sym("str-x"), 16, t0, 0], __th_9)
        __th_11 = xa_be_a64_emit([sym("ldr-x"), t0, 31, 0], __th_10)
        return xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_11)

# Flatten string/symbol/list entry alias specs into assembly label names.
def xa_be_a64_collect_entry_names(xs, acc):
    if (xs is None):
        return acc
    else:
        x = head(xs)
        if stringp(x):
            return xa_be_a64_collect_entry_names(tail(xs), cons(x, acc))
        elif symbolp(x):
            return xa_be_a64_collect_entry_names(tail(xs), cons(symbol_to_string(x), acc))
        elif pairp(x):
            if al_truthy(xa_air_proper_list_p(x)):
                return xa_be_a64_collect_entry_names(xa_append_fast(x, tail(xs)), acc)
            else:
                return xa_be_a64_collect_entry_names(tail(xs), acc)
        else:
            return xa_be_a64_collect_entry_names(tail(xs), acc)

# Extract additional public entry labels declared via `(entry ...)` function attributes.
def xa_be_a64_fn_entry_aliases(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    else:
        it = head(attrs)
        if (pairp(it) and al_equal(str(head(it)), "entry") and pairp(tail(it))):
            return xa_be_a64_fn_entry_aliases(tail(attrs), xa_be_a64_collect_entry_names(tail(it), acc))
        else:
            return xa_be_a64_fn_entry_aliases(tail(attrs), acc)

# Emit label definitions for all extra function entry aliases.
def xa_be_a64_emit_entry_aliases(aliases, st):
    if (aliases is None):
        return st
    else:
        return xa_be_a64_emit_entry_aliases(tail(aliases), xa_be_a64_emit([sym("lbl"), head(aliases)], st))

# Emit `sp -= nbytes` using imm12, shifted imm12 (`sub-i12`), 2-step 24-bit imm, or `imm64 + sub-ext` for large frames.
def xa_be_a64_sub_sp(nbytes, st):
    if (nbytes <= 0):
        return st
    elif (nbytes <= 4095):
        return xa_be_a64_emit([sym("sub-i"), 31, 31, nbytes], st)
    elif ((nbytes <= 16773120) and al_num_eq((nbytes % 4096), 0)):
        return xa_be_a64_emit([sym("sub-i12"), 31, 31, al_div(nbytes, 4096)], st)
    elif (nbytes <= 16777215):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("sub-i12"), 31, 31, al_div(nbytes, 4096)], __th_1)
        return xa_be_a64_emit([sym("sub-i"), 31, 31, (nbytes & 4095)], __th_2)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_emit_imm64(16, nbytes, __th_1)
        return xa_be_a64_emit([sym("sub-ext"), 31, 31, 16], __th_2)

# Emit a sandbox fuel decrement on `[x28 + 328]`, trapping to `rt_sandbox_fuel_err` when negative.
def xa_be_a64_emit_sb_fuel(st):
    __th_1 = st
    __th_2 = xa_be_a64_emit([sym("ldr-x"), 16, 28, 328], __th_1)
    __th_3 = xa_be_a64_emit([sym("subs-i"), 16, 16, 1], __th_2)
    __th_4 = xa_be_a64_emit([sym("str-x"), 16, 28, 328], __th_3)
    return xa_be_a64_emit([sym("bcond"), "lt", "rt_sandbox_fuel_err"], __th_4)

# Emit the `[x28 + 504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
# with unsigned-wrap trapping so a large `sub sp` cannot jump into or past a guard page.
def xa_be_a64_emit_stack_guard(frame_bytes, st):
    if (frame_bytes <= 4096):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldr-x"), 16, 28, 504], __th_1)
        __th_3 = xa_be_a64_emit([sym("cmp-sp"), 31, 16], __th_2)
        return xa_be_a64_emit([sym("bcond"), "ls", "rt_sb_stack_err"], __th_3)
    else:
        lr = xa_be_a64_new_lbl(".Lsg_", st)
        lok = head(lr)
        __th_1 = tail(lr)
        __th_2 = xa_be_a64_emit([sym("ldr-x"), 16, 28, 504], __th_1)
        __th_3 = xa_be_a64_emit([sym("cbz"), 16, lok], __th_2)
        __th_4 = xa_be_a64_emit_imm64(17, frame_bytes, __th_3)
        __th_5 = xa_be_a64_emit([sym("adds-r"), 16, 16, 17], __th_4)
        __th_6 = xa_be_a64_emit([sym("bcond"), "cs", "rt_sb_stack_err"], __th_5)
        __th_7 = xa_be_a64_emit([sym("cmp-sp"), 31, 16], __th_6)
        __th_8 = xa_be_a64_emit([sym("bcond"), "ls", "rt_sb_stack_err"], __th_7)
        return xa_be_a64_emit([sym("lbl"), lok], __th_8)

# Emit counted-frame `[x29 - 8]` GC header, saved callee-saved root registers, and nil-initialized GC slots
# using 16-byte-aligned `stp` pairs so `[x29 - 8]` pairs with slot 0 and any odd trailing root pairs with nil.
# local
def xa_be_a64_save_counted_gc(saved_roots, k_roots, n_tot, st):
    if al_num_eq(k_roots, 0):
        if al_num_eq(n_tot, 7):
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("movz"), 16, 7, 0], __th_1)
            __th_3 = xa_be_a64_emit([sym("stp-off"), 16, 16, 29, -2], __th_2)
            return xa_be_a64_init_nil_slots(1, 7, __th_3)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_emit_imm64(16, n_tot, __th_1)
            __th_3 = xa_be_a64_emit([sym("movz"), 17, 7, 0], __th_2)
            __th_4 = xa_be_a64_emit([sym("stp-off"), 17, 16, 29, -2], __th_3)
            return xa_be_a64_init_nil_slots_reg(17, 1, n_tot, __th_4)
    else:
        rid0 = xa_be_a64_gpr_id(head(saved_roots))
        s0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("stp-off"), rid0, 16, 29, -2], __th_2)
                )(xa_be_a64_emit_imm64(16, n_tot, __th_1))
        )(st)
        rem = tail(saved_roots)
        if al_num_eq((k_roots & 1), 1):
            s1 = xa_be_a64_save_regs_onto_gc(rem, 1, s0)
            if al_num_eq(n_tot, k_roots):
                return s1
            else:
                s2 = (s1 if al_num_eq(n_tot, 7) else xa_be_a64_emit([sym("movz"), 16, 7, 0], s1))
                return xa_be_a64_init_nil_slots(k_roots, n_tot, s2)
        else:
            s1 = (
                xa_be_a64_emit(
                    [sym("stp-off"), xa_be_a64_gpr_id(head(tail(rem))), xa_be_a64_gpr_id(head(rem)), 29, -4],
                    s0
                )
                if al_num_eq(k_roots, 4)
                else s0
            )
            rlast = (nth(2, rem) if al_num_eq(k_roots, 4) else head(rem))
            __th_1 = (s1 if al_num_eq(n_tot, 7) else xa_be_a64_emit([sym("movz"), 16, 7, 0], s1))
            __th_2 = xa_be_a64_emit([sym("stp-off"), 16, xa_be_a64_gpr_id(rlast), 29, al_wrap((-2 - k_roots))], __th_1)
            return xa_be_a64_init_nil_slots(al_wrap((k_roots + 1)), n_tot, __th_2)

# Emit AArch64 function prologue: entry label(s), `[x28 + 504]` stack guard, optional sandbox fuel check,
# counted/uncounted/frameless `stp x29, x30` setup, `[x29 - 8]` GC header, callee saves, and profiler hook.
# A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
def xa_be_a64_emit_prologue_opts(fn_lbl, aliases, noguard_p, fr, st):
    counted_p = xa_be_a64_fr_counted_p(fr)
    frameless_p = xa_be_a64_fr_frameless_p(fr)
    n_tot = xa_be_a64_fr_n_tot(fr)
    saved_roots = xa_be_a64_fr_saved_roots(fr)
    k_roots = xa_list_len(saved_roots)
    tot_below = xa_be_a64_fr_tot_below(fr)
    sb_p = (xa_cmod_sandbox_p(nth(2, st)) if (not al_truthy(noguard_p)) else None)
    _sb_fchk = (
        raise_err("Sandbox frame size limit exceeded")
        if (al_truthy(sb_p) and (tot_below > 32768))
        else True
    )
    _gc_fchk = (xa_frame_slots_check(n_tot) if al_truthy(counted_p) else 0)
    st0 = xa_be_a64_emit_entry_aliases(aliases, xa_be_a64_emit([sym("lbl"), fn_lbl], st))
    st1a = (
        st0
        if al_truthy(noguard_p)
        else xa_be_a64_emit_stack_guard((0 if al_truthy(frameless_p) else al_wrap((tot_below + 16))), st0)
    )
    st1 = (xa_be_a64_emit_sb_fuel(st1a) if al_truthy(sb_p) else st1a)
    if al_truthy(frameless_p):
        return st1
    else:
        st2a = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_sub_sp(tot_below, __th_3)
                        )(xa_be_a64_emit([sym("mov-rr"), 29, 31], __th_2))
                )(xa_be_a64_emit([sym("stp-pre"), 29, 30, 31, -2], __th_1))
        )(st1)
        st3 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_save_raw_pairs(sym("x"), xa_be_a64_fr_saved_rawsave(fr), __th_2)
                    )(xa_be_a64_save_counted_gc(saved_roots, k_roots, n_tot, __th_1))
            )(st2a)
            if al_truthy(counted_p)
            else (
                lambda all_x:
                    (
                        (
                            lambda s2:
                                xa_be_a64_save_raw_pairs(sym("x"), tail(all_x), s2)
                        )(xa_be_a64_emit([sym("stp-off"), xa_be_a64_gpr_id(head(head(all_x))), 31, 29, -2], st2a))
                        if (pairp(all_x) and al_num_eq(tail(head(all_x)), -16) and al_num_eq((xa_list_len(all_x) & 1), 1))
                        else xa_be_a64_save_raw_pairs(sym("x"), all_x, xa_be_a64_emit([sym("stur-x"), 31, 29, -8], st2a))
                    )
            )(xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr)))
        )
        __th_1 = st3
        __th_2 = xa_be_a64_save_raw_pairs(sym("d"), xa_be_a64_fr_saved_fpsave(fr), __th_1)
        return xa_be_a64_emit_prof_entry(fr, __th_2)

# Restore callee-saved GC/raw/FP registers and tear down the AArch64 frame (`mov sp, x29; ldp x29, x30`).
def xa_be_a64_emit_epilogue(fr, st):
    if al_truthy(xa_be_a64_fr_frameless_p(fr)):
        return st
    else:
        gpr_pairs = xa_append_fast(
            (
                xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(fr), 0, None)
                if al_truthy(xa_be_a64_fr_counted_p(fr))
                else xa_be_a64_fr_saved_raw_offs(fr)
            ),
            xa_be_a64_fr_saved_rawsave(fr)
        )
        __th_1 = st
        __th_2 = xa_be_a64_restore_raw_pairs(sym("x"), gpr_pairs, __th_1)
        __th_3 = xa_be_a64_restore_raw_pairs(sym("d"), xa_be_a64_fr_saved_fpsave(fr), __th_2)
        __th_4 = xa_be_a64_emit([sym("mov-rr"), 31, 29], __th_3)
        return xa_be_a64_emit([sym("ldp-post"), 29, 30, 31, 2], __th_4)

# Bounds-check an overflow parameter/argument slot against the 1024-qword `[x28 + 512..]` buffer.
def xa_be_a64_extra_arg_slot_ok_p(eidx, rk):
    nq = (2 if al_eq(rk, sym("simd")) else 1)
    return al_bool((al_wrap((eidx + nq)) <= 1024))

# Split incoming parameters into AAPCS64 register parcopy pairs (8 GPR, 8 FPR) and `[x28 + 512..]` overflow loads.
def xa_be_a64_entry_param_split(params, gidx, fidx, eidx, loc_map, vmap, live_m, target, reg_pairs, extras):
    if (params is None):
        if (eidx > 1024):
            raise RuntimeError(("A64 entry extra-args overflow: max 1024 qwords, got " + str(eidx)))
        else:
            return [reverse(reg_pairs), reverse(extras), al_bool((eidx > 0))]
    else:
        p = head(params)
        pname = xa_air_v_param_name(p)
        pty = xa_air_v_param_type(p)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty))
        fp_or_simd = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        simd_p = al_eq(rk, sym("simd"))
        vh = xa_air_ra_vmap_get(vmap, pname)
        vid = (-1 if (vh is None) else vh)
        live_p = (al_bool((vid >= 0)) and al_bool((vid in live_m)))
        loc_raw = (None if (not al_truthy(live_p)) else xa_be_a64_ra_loc(loc_map, vid))
        loc = (
            [sym("simd-slot"), nth(1, loc_raw)]
            if ((not (loc_raw is None)) and al_truthy(simd_p) and al_truthy(xa_air_ra_raw_slot_p(loc_raw)))
            else loc_raw
        )
        targs = xa_air_ra_tgt_args(target)
        tfp = xa_air_ra_tgt_fp(target)
        if al_truthy(fp_or_simd):
            if al_truthy(xa_air_int_fp_arg_reg_p(None, fidx)):
                return xa_be_a64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), eidx, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(fidx, tfp)), reg_pairs)), extras)
            else:
                next_eidx = al_wrap((eidx + (2 if al_truthy(simd_p) else 1)))
                if (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))):
                    raise RuntimeError(("A64 entry extra-args overflow at slot " + str(eidx)))
                else:
                    return xa_be_a64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), next_eidx, loc_map, vmap, live_m, target, reg_pairs, (extras if (loc is None) else cons([eidx, rk, loc], extras)))
        elif (gidx < 8):
            return xa_be_a64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, eidx, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(gidx, targs)), reg_pairs)), extras)
        else:
            if (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, sym("gpr")))):
                raise RuntimeError(("A64 entry extra-args overflow at slot " + str(eidx)))
            else:
                return xa_be_a64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), loc_map, vmap, live_m, target, reg_pairs, (extras if (loc is None) else cons([eidx, rk, loc], extras)))

# Load each overflow parameter from `[x28 + 512 + 8*eidx]` into its allocated GPR, FPR, or stack slot.
def xa_be_a64_load_extra_params_loop(extras, fr, st):
    if (extras is None):
        return st
    else:
        it = head(extras)
        eidx = nth(0, it)
        rk = nth(1, it)
        _chk = (
            None
            if al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))
            else raise_err(("A64 callee extra-args overflow at slot " + str(eidx)))
        )
        xloc = xa_be_a64_resolve_loc_typed(nth(2, it), al_eq(rk, sym("simd")), fr)
        off = al_wrap((512 + al_wrap((8 * eidx))))
        st1 = ((
            xa_be_a64_emit_load_off(sym("q"), tail(xloc), 28, off, 17, st)
            if al_eq(head(xloc), sym("fpr"))
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_store_fpr(xloc, 30, fr, __th_2)
                    )(xa_be_a64_emit_load_off(sym("q"), 30, 28, off, 17, __th_1))
            )(st)
        ) if al_eq(rk, sym("simd")) else ((
            xa_be_a64_emit_load_off(sym("d"), tail(xloc), 28, off, 17, st)
            if al_eq(head(xloc), sym("fpr"))
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_store_gpr(xloc, 16, __th_2)
                    )(xa_be_a64_emit_load_off(sym("x"), 16, 28, off, 17, __th_1))
            )(st)
        ) if al_eq(rk, sym("fp")) else (xa_be_a64_emit_load_off(sym("x"), tail(xloc), 28, off, 17, st) if al_eq(head(xloc), sym("gpr")) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_store_gpr(xloc, 16, __th_2)
                )(xa_be_a64_emit_load_off(sym("x"), 16, 28, off, 17, __th_1))
        )(st))))
        return xa_be_a64_load_extra_params_loop(tail(extras), fr, st1)

# Load overflow parameters (>8 GPR / >8 FPR) and clear `[x28 + 200]` (`extra-argc`) via XZR store.
def xa_be_a64_load_extra_params(has_extra_p, extras, fr, st):
    if (not al_truthy(has_extra_p)):
        return st
    else:
        __th_1 = st
        __th_2 = xa_be_a64_load_extra_params_loop(extras, fr, __th_1)
        return xa_be_a64_emit([sym("str-x"), 31, 28, 200], __th_2)

# Build entry parcopy pairs capturing closure-self from `x9` for live `l.clo.self` vregs.
def xa_be_a64_clo_self_pairs(vids, loc_map, live_m, acc):
    if (vids is None):
        return reverse(acc)
    else:
        vid = head(vids)
        live_p = al_bool((vid in live_m))
        lh = (xa_be_a64_ra_loc(loc_map, vid) if al_truthy(live_p) else None)
        return xa_be_a64_clo_self_pairs(tail(vids), loc_map, live_m, (acc if (lh is None) else cons(cons(lh, "x9"), acc)))

# Resolve and emit cycle-free entry parameter and `x9` closure-self copies plus overflow parameter loads.
def xa_be_a64_emit_entry_params(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st):
    if al_truthy(xa_air_int_fn_v2_p(air_fn)):
        return xa_be_a64_emit_entry_params_v2(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)
    else:
        params = xa_air_fn_params(air_fn)
        live_m = xa_be_a64_fr_live_m(fr)
        sp = xa_be_a64_entry_param_split(params, 0, 0, 0, loc_map, vmap, live_m, target, None, None)
        clo_pairs = xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, None)
        reg_pairs = xa_append_fast(nth(0, sp), clo_pairs)
        extras = nth(1, sp)
        has_extra_p = nth(2, sp)
        movs = xa_be_a64_resolve_parcopy_fast(reg_pairs)
        if (pairp(movs) and al_eq(head(movs), sym("err"))):
            raise RuntimeError(("A64 entry parcopy error: " + nth(1, movs)))
        else:
            st1 = xa_be_a64_emit_parcopy_movs(movs, fr, st)
            return xa_be_a64_load_extra_params(has_extra_p, extras, fr, st1)

# Dispatch AArch64 entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
def xa_be_a64_emit_entry_params_dm(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, data_map, st):
    plan = xa_be_leaf_c_abi_plan(data_map)
    if (not (plan is None)):
        return xa_be_a64_emit_entry_params_leaf_c_abi(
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
        return xa_be_a64_emit_entry_params(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)

# Width wrapping on GPR
# Narrow and sign- or zero-extend a GPR via `sbfm`/`ubfm`/`and-bm` for i8, i16, i32, and b1 widths.
def xa_be_a64_wrap_reg_width(reg, wty, signed_p, st):
    if al_equal(wty, "i8"):
        return xa_be_a64_emit([(sym("sbfm") if al_truthy(signed_p) else sym("ubfm")), reg, reg, 0, 7], st)
    elif al_equal(wty, "i16"):
        return xa_be_a64_emit([(sym("sbfm") if al_truthy(signed_p) else sym("ubfm")), reg, reg, 0, 15], st)
    elif al_equal(wty, "i32"):
        return xa_be_a64_emit([(sym("sbfm") if al_truthy(signed_p) else sym("ubfm")), reg, reg, 0, 31], st)
    elif al_equal(wty, "b1"):
        return xa_be_a64_emit([sym("and-bm"), reg, reg, 0, 0], st)
    else:
        return st

# Return `k` in `1..59` when fixnum `v` equals `2^k`, else `-1`.
# local
def xa_be_a64_pow2_shift_loop(v: int, k: int) -> int:
    if al_num_eq(v, 1):
        return k
    elif (k >= 59):
        return -1
    else:
        return xa_be_a64_pow2_shift_loop((v >> 1), al_wrap((k + 1)))

# Return exact shift count `k` in `1..59` when integer `c` is an exact power of two `2^k`, else `-1`.
def xa_be_a64_imm_pow2_k(c) -> int:
    if (numberp(c) and
        (not f64p(c)) and
        (c >= 2) and
        (c <= 576460752303423488) and
        al_num_eq((c & al_wrap((c - 1))), 0)):
        return xa_be_a64_pow2_shift_loop(c, 0)
    else:
        return -1

# Emit a single-instruction ARMv8 strength-reduced multiply by `imm` (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`), or return nil.
# local
def xa_be_a64_try_mul_imm(r_d, ra, imm, st):
    if al_equal(imm, 0):
        return xa_be_a64_emit([sym("movz"), r_d, 0, 0], st)
    elif al_equal(imm, 1):
        if al_num_eq(r_d, ra):
            return st
        else:
            return xa_be_a64_emit([sym("mov-rr"), r_d, ra], st)
    elif al_equal(imm, -1):
        return xa_be_a64_emit([sym("neg-r"), r_d, ra], st)
    else:
        k0 = xa_be_a64_imm_pow2_k(imm)
        if (k0 > 0):
            return xa_be_a64_emit([sym("ubfm"), r_d, ra, al_wrap((64 - k0)), al_wrap((63 - k0))], st)
        else:
            k1 = (xa_be_a64_imm_pow2_k((imm - 1)) if (imm > 2) else -1)
            if (k1 > 0):
                return xa_be_a64_emit([sym("add-r-lsl"), r_d, ra, ra, k1], st)
            else:
                k2 = (xa_be_a64_imm_pow2_k((1 - imm)) if (imm < -1) else -1)
                if (k2 > 0):
                    return xa_be_a64_emit([sym("sub-r-lsl"), r_d, ra, ra, k2], st)
                else:
                    return None

# Emit 2-instruction 24-bit `add-i12 + add-i` / `sub-i12 + sub-i` when `|imm|` in `(65535, 16777215]` avoids 3-insn `movz+movk+add`.
# local
def xa_be_a64_try_addsub24(kind, r_d, ra, imm, st):
    neg_p = al_bool((imm < 0))
    mag = ((0 - imm) if al_truthy(neg_p) else imm)
    if ((mag > 65535) and (mag <= 16777215) and (not al_num_eq((mag % 4096), 0))):
        sub_p = (neg_p if al_eq(kind, sym("add")) else al_bool((not al_truthy(neg_p))))
        hi = al_div(mag, 4096)
        lo = (mag % 4096)
        __th_1 = st
        __th_2 = xa_be_a64_emit([(sym("sub-i12") if al_truthy(sub_p) else sym("add-i12")), r_d, ra, hi], __th_1)
        return xa_be_a64_emit([(sym("sub-i") if al_truthy(sub_p) else sym("add-i")), r_d, r_d, lo], __th_2)
    else:
        return None

# Helper for 3-address GPR ALU
# Lower 3-address GPR ALU ops (`l.add/sub/mul/and/or/xor`), exploiting commuted immediates,
# 12-bit/shifted/24-bit ADD/SUB immediates, 1-insn MUL strength reduction, and ARMv8 bitmask encodings.
def xa_be_a64_emit_alu_gpr(rr_op, kind, dst_xloc, op_a, op_b, dty, loc_map, vmap, fr, data_map, st):
    swap_p = (
        al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) and
        (
            al_bool((not al_eq(xa_air_v_op_tag(op_b), sym("imm-i")))) and
            (
                al_eq(kind, sym("add")) or
                (
                    al_eq(kind, sym("mul")) or
                    (al_eq(kind, sym("and")) or (al_eq(kind, sym("or")) or al_eq(kind, sym("xor"))))
                )
            )
        )
    )
    lhs = (op_b if al_truthy(swap_p) else op_a)
    rhs = (op_a if al_truthy(swap_p) else op_b)
    l_var_p = al_eq(xa_air_v_op_tag(lhs), sym("var"))
    r_var_p = al_eq(xa_air_v_op_tag(rhs), sym("var"))
    l_xloc = (xa_be_a64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr) if al_truthy(l_var_p) else None)
    r_xloc = (xa_be_a64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr) if al_truthy(r_var_p) else None)
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    lg = (xa_be_a64_op_gpr_id(l_xloc) if al_truthy(l_var_p) else -1)
    rg = (xa_be_a64_op_gpr_id(r_xloc) if al_truthy(r_var_p) else -1)
    r_imm_p = al_eq(xa_air_v_op_tag(rhs), sym("imm-i"))
    r_imm = (xa_air_v_op_arg1(rhs) if al_truthy(r_imm_p) else 0)
    is_addsub = (al_eq(kind, sym("add")) or al_eq(kind, sym("sub")))
    as_imm = (None if (not (al_truthy(r_imm_p) and al_truthy(is_addsub))) else (cons((sym("add-i") if al_eq(kind, sym("add")) else sym("sub-i")), r_imm) if ((r_imm >= 0) and (r_imm <= 4095)) else (cons((sym("sub-i") if al_eq(kind, sym("add")) else sym("add-i")), (0 - r_imm)) if ((r_imm < 0) and (r_imm >= -4095)) else (cons((sym("add-i12") if al_eq(kind, sym("add")) else sym("sub-i12")), al_div(r_imm, 4096)) if ((r_imm > 0) and (r_imm <= 16773120) and al_num_eq((r_imm % 4096), 0)) else (cons((sym("sub-i12") if al_eq(kind, sym("add")) else sym("add-i12")), al_div((0 - r_imm), 4096)) if ((r_imm < 0) and (r_imm >= -16773120) and al_num_eq(((0 - r_imm) % 4096), 0)) else None)))))
    bm = (
        xa_be_a64_encode_bitmask(r_imm)
        if (al_truthy(r_imm_p) and
            (al_eq(kind, sym("and")) or al_eq(kind, sym("or")) or al_eq(kind, sym("xor"))))
        else None
    )
    r_d = (dg if (dg >= 0) else 16)
    if (al_eq(kind, sym("sub")) and
        al_eq(xa_air_v_op_tag(lhs), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(lhs), 0)):
        rb = (rg if (rg >= 0) else r_d)
        __th_1 = (st if (rg >= 0) else xa_be_a64_load_op_gpr(rhs, r_d, loc_map, vmap, fr, None, data_map, st))
        __th_2 = xa_be_a64_emit([sym("neg-r"), r_d, rb], __th_1)
        __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_2)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    elif (al_eq(kind, sym("xor")) and al_truthy(r_imm_p) and al_equal(r_imm, -1)):
        ra = (lg if (lg >= 0) else 16)
        __th_1 = (st if (lg >= 0) else xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st))
        __th_2 = xa_be_a64_emit([sym("mvn-r"), r_d, ra], __th_1)
        __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_2)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    elif (al_truthy(is_addsub) and
        al_truthy(r_imm_p) and
        al_equal(r_imm, 0) and
        (not (al_equal(dty, "i8") or al_equal(dty, "i16") or al_equal(dty, "i32") or al_equal(dty, "b1")))):
        return xa_be_a64_move_op_to_xloc(dst_xloc, lhs, loc_map, vmap, fr, None, data_map, st)
    elif (not (as_imm is None)):
        ra = (lg if (lg >= 0) else 16)
        __th_1 = (st if (lg >= 0) else xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st))
        __th_2 = xa_be_a64_emit([head(as_imm), r_d, ra, tail(as_imm)], __th_1)
        __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_2)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    elif (al_truthy(is_addsub) and
        al_truthy(r_imm_p) and
        al_truthy((
            lambda mag:
                (
                    al_bool((mag >= 65536)) and
                    (al_bool((mag <= 16777215)) and al_bool((not al_num_eq((mag % 4096), 0))))
                )
        )(((0 - r_imm) if (r_imm < 0) else r_imm)))):
        ra = (lg if (lg >= 0) else 16)
        s0 = (st if (lg >= 0) else xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st))
        __th_1 = xa_be_a64_try_addsub24(kind, r_d, ra, r_imm, s0)
        __th_2 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_1)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
    elif (al_eq(kind, sym("mul")) and al_truthy(r_imm_p) and al_equal(r_imm, 0)):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("movz"), r_d, 0, 0], __th_1)
        __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_2)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    elif (al_eq(kind, sym("mul")) and
        al_truthy(r_imm_p) and
        al_truthy((
            lambda ra:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (lambda __th_3: al_bool((not al_truthy(__th_3))))(al_bool((__th_2 is None)))
                        )(xa_be_a64_try_mul_imm(r_d, ra, r_imm, __th_1))
                )((st if (lg >= 0) else xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)))
        )((lg if (lg >= 0) else 16)))):
        ra = (lg if (lg >= 0) else 16)
        s0 = (st if (lg >= 0) else xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st))
        __th_1 = xa_be_a64_try_mul_imm(r_d, ra, r_imm, s0)
        __th_2 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_1)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
    elif (not (bm is None)):
        ra = (lg if (lg >= 0) else 16)
        base_bm = (lambda __xar_k: (sym("and-bm") if al_equal(__xar_k, sym("and")) else (sym("orr-bm") if al_equal(__xar_k, sym("or")) else sym("eor-bm"))))(kind)
        bm_op = (base_bm if al_num_eq(nth(0, bm), 1) else xa_be_a64_bm0_op(base_bm))
        __th_1 = (st if (lg >= 0) else xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st))
        __th_2 = xa_be_a64_emit([bm_op, r_d, ra, nth(1, bm), nth(2, bm)], __th_1)
        __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_2)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    elif ((lg >= 0) and (rg >= 0)):
        __th_1 = st
        __th_2 = xa_be_a64_emit([rr_op, r_d, lg, rg], __th_1)
        __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_2)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    elif (lg >= 0):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_a64_emit([rr_op, r_d, lg, 16], __th_2)
        __th_4 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_3)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_4)
    elif (rg >= 0):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(lhs, 16, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_a64_emit([rr_op, r_d, 16, rg], __th_2)
        __th_4 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_3)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_4)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_2)
        __th_4 = xa_be_a64_emit([rr_op, r_d, 17, 16], __th_3)
        __th_5 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_4)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_5)

# Overflow & Carry arithmetic: sets res_dst and NZCV; optionally materializes flag_dst
def xa_be_a64_emit_alu_ovf_core(op_kind, d_res, d_flag, mat_flag_p, op_a, op_b, loc_map, vmap, fr, data_map, st):
    dg = xa_be_a64_op_gpr_id(d_res)
    fg = (xa_be_a64_op_gpr_id(d_flag) if al_truthy(mat_flag_p) else 0)
    is_mul = al_eq(op_kind, sym("mul-ovf"))
    comm_p = (
        (
            al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) and
            al_bool((not al_eq(xa_air_v_op_tag(op_b), sym("imm-i"))))
        )
        if al_truthy((
            is_mul
            if al_truthy(is_mul)
            else (al_eq(op_kind, sym("add-ovf")) or al_eq(op_kind, sym("add-c")))
        ))
        else None
    )
    lhs = (op_b if al_truthy(comm_p) else op_a)
    rhs = (op_a if al_truthy(comm_p) else op_b)
    a_var_p = al_eq(xa_air_v_op_tag(lhs), sym("var"))
    b_var_p = al_eq(xa_air_v_op_tag(rhs), sym("var"))
    a_xloc = (xa_be_a64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr) if al_truthy(a_var_p) else None)
    b_xloc = (xa_be_a64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr) if al_truthy(b_var_p) else None)
    ag = (xa_be_a64_op_gpr_id(a_xloc) if al_truthy(a_var_p) else -1)
    bg = (xa_be_a64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    cc = (lambda __xar_k: ("vs" if al_equal(__xar_k, sym("add-ovf")) or al_equal(__xar_k, sym("sub-ovf")) else ("cs" if al_equal(__xar_k, sym("add-c")) else ("cc" if al_equal(__xar_k, sym("sub-c")) else "ne"))))(op_kind)
    if (not al_truthy(is_mul)):
        is_add = (al_eq(op_kind, sym("add-ovf")) or al_eq(op_kind, sym("add-c")))
        is_ovf = (al_eq(op_kind, sym("add-ovf")) or al_eq(op_kind, sym("sub-ovf")))
        b_imm_p = al_eq(xa_air_v_op_tag(rhs), sym("imm-i"))
        b_imm = (xa_air_v_op_arg1(rhs) if al_truthy(b_imm_p) else 0)
        imm_pair = (None if (not al_truthy(b_imm_p)) else (cons((sym("adds-i") if al_truthy(is_add) else sym("subs-i")), b_imm) if ((b_imm >= 0) and (b_imm <= 4095)) else (cons((sym("subs-i") if al_eq(op_kind, sym("add-ovf")) else sym("adds-i")), (0 - b_imm)) if (al_truthy(is_ovf) and (b_imm < 0) and (b_imm >= -4095)) else (cons((sym("adds-i12") if al_truthy(is_add) else sym("subs-i12")), al_div(b_imm, 4096)) if ((b_imm > 0) and (b_imm <= 16773120) and al_num_eq((b_imm % 4096), 0)) else (cons(
            (sym("subs-i12") if al_eq(op_kind, sym("add-ovf")) else sym("adds-i12")),
            al_div((0 - b_imm), 4096)
        ) if (al_truthy(is_ovf) and
            (b_imm < 0) and
            (b_imm >= -16773120) and
            al_num_eq(((0 - b_imm) % 4096), 0)) else None)))))
        rr_op = (sym("adds-r") if al_truthy(is_add) else sym("subs-r"))
        r_res = (dg if (dg >= 0) else 16)
        st1 = ((
            lambda ra:
                (
                    lambda __th_1:
                        xa_be_a64_emit([head(imm_pair), r_res, ra, tail(imm_pair)], __th_1)
                )((st if (ag >= 0) else xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)))
        )((ag if (ag >= 0) else 16)) if (not (imm_pair is None)) else (xa_be_a64_emit([rr_op, r_res, ag, bg], st) if ((ag >= 0) and (bg >= 0)) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([rr_op, r_res, ag, 16], __th_2)
                )(xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_1))
        )(st) if (ag >= 0) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([rr_op, r_res, 16, bg], __th_2)
                )(xa_be_a64_load_op_gpr(lhs, 16, loc_map, vmap, fr, None, data_map, __th_1))
        )(st) if (bg >= 0) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([rr_op, r_res, 17, 16], __th_3)
                        )(xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_2))
                )(xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1))
        )(st)))))
        st2 = (xa_be_a64_store_gpr(d_res, r_res, st1) if (dg < 0) else st1)
        st3 = (
            st2
            if (not al_truthy(mat_flag_p))
            else (
                lambda r_flg:
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_store_gpr(d_flag, r_flg, __th_2)
                            )(xa_be_a64_emit([sym("cset"), r_flg, cc], __th_1))
                    )(st2)
            )((fg if (fg >= 0) else 16))
        )
        return cons(cc, st3)
    else:
        return xa_be_a64_emit_mul_ovf_core(
            d_res,
            d_flag,
            mat_flag_p,
            dg,
            fg,
            lhs,
            rhs,
            ag,
            bg,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )

# Reverse an AArch64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
def xa_be_a64_swap_cc(cc):
    if al_equal(cc, "eq"):
        return "eq"
    elif al_equal(cc, "ne"):
        return "ne"
    elif al_equal(cc, "lt"):
        return "gt"
    elif al_equal(cc, "gt"):
        return "lt"
    elif al_equal(cc, "le"):
        return "ge"
    elif al_equal(cc, "ge"):
        return "le"
    elif (al_equal(cc, "lo") or al_equal(cc, "cc")):
        return "hi"
    elif al_equal(cc, "hi"):
        return "lo"
    elif al_equal(cc, "ls"):
        return "hs"
    elif (al_equal(cc, "hs") or al_equal(cc, "cs")):
        return "ls"
    else:
        return None

# Check whether an integer immediate encodes directly in a single `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` instruction.
def xa_be_a64_cmp_imm_fits_p(v):
    return (
        numberp(v) and
        (
            al_bool((not f64p(v))) and
            (
                (al_bool((v >= -4095)) and al_bool((v <= 4095))) or
                (
                    al_bool((v >= -16773120)) and
                    (al_bool((v <= 16773120)) and al_bool(al_num_eq((((0 - v) if (v < 0) else v) % 4096), 0)))
                )
            )
        )
    )

# Emit a single-instruction `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` comparing GPR `rn` with immediate `v`, or nil.
def xa_be_a64_mk_cmp_imm(rn, v):
    if ((v >= 0) and (v <= 4095)):
        return [sym("cmp-i"), rn, v]
    elif ((v < 0) and (v >= -4095)):
        return [sym("cmn-i"), rn, (0 - v)]
    elif ((v > 0) and (v <= 16773120) and al_num_eq((v % 4096), 0)):
        return [sym("cmp-i12"), rn, al_div(v, 4096)]
    elif ((v < 0) and (v >= -16773120) and al_num_eq(((0 - v) % 4096), 0)):
        return [sym("cmn-i12"), rn, al_div((0 - v), 4096)]
    else:
        return None

# Emit comparison flags for `op-a0` vs `op-b0`, commuting an immediate LHS with swapped condition `cc0`.
def xa_be_a64_emit_cmp_flags_cc(cc0, forbid, op_a0, op_b0, loc_map, vmap, fr, data_map, st):
    a_imm0 = (xa_air_v_op_arg1(op_a0) if al_eq(xa_air_v_op_tag(op_a0), sym("imm-i")) else None)
    swap_cc = (
        xa_be_a64_swap_cc(cc0)
        if ((not (cc0 is None)) and
            (not (a_imm0 is None)) and
            al_truthy(xa_be_a64_cmp_imm_fits_p(a_imm0)) and
            al_eq(xa_air_v_op_tag(op_b0), sym("var")))
        else None
    )
    cc = (cc0 if (swap_cc is None) else swap_cc)
    op_a = (op_a0 if (swap_cc is None) else op_b0)
    op_b = (op_b0 if (swap_cc is None) else op_a0)
    st1 = xa_be_a64_emit_cmp_flags(forbid, op_a, op_b, loc_map, vmap, fr, data_map, st)
    return cons(cc, st1)

# Emit an integer comparison (`cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12`, or `cmp-r`) into NZCV flags without clobbering live vregs.
def xa_be_a64_emit_cmp_flags(forbid, op_a, op_b, loc_map, vmap, fr, data_map, st):
    a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"))
    b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"))
    a_xloc = (xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr) if al_truthy(a_var_p) else None)
    b_xloc = (xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr) if al_truthy(b_var_p) else None)
    ag = (xa_be_a64_op_gpr_id(a_xloc) if al_truthy(a_var_p) else -1)
    bg = (xa_be_a64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    b_imm_p = al_eq(xa_air_v_op_tag(op_b), sym("imm-i"))
    b_imm = (xa_air_v_op_arg1(op_b) if al_truthy(b_imm_p) else 0)
    c_imm = (
        xa_be_a64_mk_cmp_imm((ag if (ag >= 0) else 16), b_imm)
        if (al_truthy(b_imm_p) and numberp(b_imm) and (not f64p(b_imm)))
        else None
    )
    if ((ag >= 0) and (not (c_imm is None))):
        return xa_be_a64_emit(c_imm, st)
    elif ((ag >= 0) and (bg >= 0)):
        return xa_be_a64_emit([sym("cmp-r"), ag, bg], st)
    elif (ag >= 0):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_b, 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit([sym("cmp-r"), ag, 16], __th_2)
    elif (not (c_imm is None)):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit(c_imm, __th_2)
    elif (bg >= 0):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit([sym("cmp-r"), 16, bg], __th_2)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_a, 17, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_a64_load_op_gpr(op_b, 16, loc_map, vmap, fr, None, data_map, __th_2)
        return xa_be_a64_emit([sym("cmp-r"), 17, 16], __th_3)

# Emit an integer comparison and materialize a 0/1 boolean via `cset`.
def xa_be_a64_emit_cmp_b1(cc, d_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st):
    dg = xa_be_a64_op_gpr_id(d_xloc)
    cres = xa_be_a64_emit_cmp_flags_cc(cc, ([dg] if (dg >= 0) else None), op_a, op_b, loc_map, vmap, fr, data_map, st)
    eff_cc = head(cres)
    st1 = tail(cres)
    r_d = (dg if (dg >= 0) else 16)
    __th_1 = st1
    __th_2 = xa_be_a64_emit([sym("cset"), r_d, eff_cc], __th_1)
    return xa_be_a64_store_gpr(d_xloc, r_d, __th_2)

# Lower shifts with direct GPR sources when no input width normalization is needed.
def xa_be_a64_emit_shift(skind, dty, dst_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st):
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    r_d = (dg if (dg >= 0) else 16)
    is_shr = al_equal(skind, "shr")
    is_sar = al_equal(skind, "sar")
    sub64_rshift = (
        (al_equal(dty, "i8") or (al_equal(dty, "i16") or al_equal(dty, "i32")))
        if al_truthy((is_shr if al_truthy(is_shr) else is_sar))
        else None
    )
    a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"))
    b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"))
    ag = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        if al_truthy(a_var_p)
        else -1
    )
    bg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
        if al_truthy(b_var_p)
        else -1
    )
    if al_eq(xa_air_v_op_tag(op_b), sym("imm-i")):
        cnt = (xa_air_v_op_arg1(op_b) % 64)
        direct = (al_bool((ag >= 0)) and (al_bool((not al_truthy(sub64_rshift))) and al_bool((cnt > 0))))
        ra = (ag if al_truthy(direct) else r_d)
        s0 = (
            st
            if al_truthy(direct)
            else xa_be_a64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st)
        )
        s1 = (xa_be_a64_wrap_reg_width(r_d, dty, is_sar, s0) if al_truthy(sub64_rshift) else s0)
        s2 = (s1 if al_num_eq(cnt, 0) else (xa_be_a64_emit([sym("ubfm"), r_d, ra, al_wrap((64 - cnt)), al_wrap((63 - cnt))], s1) if al_equal(skind, "shl") else (xa_be_a64_emit([sym("ubfm"), r_d, ra, cnt, 63], s1) if al_truthy(is_shr) else xa_be_a64_emit([sym("sbfm"), r_d, ra, cnt, 63], s1))))
        __th_1 = s2
        __th_2 = xa_be_a64_wrap_reg_width(r_d, dty, True, __th_1)
        return xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
    else:
        vop = (sym("lslv") if al_equal(skind, "shl") else (sym("lsrv") if al_truthy(is_shr) else sym("asrv")))
        rb = (bg if (bg >= 0) else 17)
        s0 = (xa_be_a64_load_op_gpr(op_b, 17, loc_map, vmap, fr, None, data_map, st) if (bg < 0) else st)
        ra = (16 if al_truthy(sub64_rshift) else (ag if (ag >= 0) else 16))
        s1 = ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_wrap_reg_width(16, dty, is_sar, __th_2)
                )(xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, __th_1))
        )(s0) if al_truthy(sub64_rshift) else (xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, s0) if (ag < 0) else s0))
        s2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_wrap_reg_width(r_d, dty, True, __th_2)
                )(xa_be_a64_emit([vop, r_d, ra, rb], __th_1))
        )(s1)
        return xa_be_a64_store_gpr(dst_xloc, r_d, s2)

# Signed/unsigned div/rem (AArch64 sdiv handles INT64_MIN/-1 -> INT64_MIN directly; guards div0 unless `(attr nz t)`).
# Uses 32-bit `udiv32` when `(attr u32 t)` proves both operands fit in [0, 2^32-1], and stages constant operands
# in scratch `x16`/`x17` when `not rem-p` to avoid spilling live allocated GPRs.
def xa_be_a64_emit_divrem(opstr, d0_ty, dst_xloc, op_a, op_b, attrs, loc_map, vmap, fr, data_map, st):
    signed_p = (al_equal(opstr, "l.sdiv") or al_equal(opstr, "l.srem"))
    rem_p = (al_equal(opstr, "l.srem") or al_equal(opstr, "l.urem"))
    nz_p = xa_be_a64_attr_flag_p(attrs, "nz")
    u32_p = (
        (
            (xa_be_a64_attr_flag_p(attrs, "u32") if al_equal(str(d0_ty), "i64") else None)
            if (not al_truthy(rem_p))
            else None
        )
        if (not al_truthy(signed_p))
        else None
    )
    wty = str(d0_ty)
    sub64_p = (al_equal(wty, "i8") or (al_equal(wty, "i16") or al_equal(wty, "i32")))
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    ag = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_a), sym("var"))
        else -1
    )
    bg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_b), sym("var"))
        else -1
    )
    a_const_p = al_eq(xa_air_v_op_tag(op_a), sym("imm-i"))
    b_const_p = al_eq(xa_air_v_op_tag(op_b), sym("imm-i"))
    forb = (
        lambda f0:
            (lambda f1: (cons(bg, f1) if (bg >= 0) else f1))((cons(ag, f0) if (ag >= 0) else f0))
    )(([dg] if (dg >= 0) else None))
    t0 = xa_be_a64_pick_gpr_temp(forb)
    t1 = xa_be_a64_pick_gpr_temp(cons(t0, forb))
    tmp0 = xa_be_a64_fr_tmp0(fr)
    tmp1 = xa_be_a64_fr_tmp1(fr)
    use_s16_a = (
        ((a_const_p if (ag < 0) else None) if (not al_truthy(sub64_p)) else None)
        if (not al_truthy(rem_p))
        else None
    )
    use_s17_b = (
        ((b_const_p if (bg < 0) else None) if (not al_truthy(sub64_p)) else None)
        if (not al_truthy(rem_p))
        else None
    )
    ra = (ag if ((ag >= 0) and (not al_truthy(sub64_p))) else (16 if al_truthy(use_s16_a) else t0))
    rb = (bg if ((bg >= 0) and (not al_truthy(sub64_p))) else (17 if al_truthy(use_s17_b) else t1))
    save_t0 = (al_bool((not al_num_eq(ra, ag))) and al_bool((not al_truthy(use_s16_a))))
    save_t1 = (al_bool((not al_num_eq(rb, bg))) and al_bool((not al_truthy(use_s17_b))))
    load_a = al_bool((not al_num_eq(ra, ag)))
    load_b = al_bool((not al_num_eq(rb, bg)))
    r_d = (dg if (dg >= 0) else 16)
    s0 = (xa_be_a64_emit_store_off(sym("x"), ra, 29, tmp0, 17, st) if al_truthy(save_t0) else st)
    s1 = (xa_be_a64_emit_store_off(sym("x"), rb, 29, tmp1, 17, s0) if al_truthy(save_t1) else s0)
    s2 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_wrap_reg_width(ra, wty, signed_p, __th_2)
                )(xa_be_a64_load_op_gpr(op_a, ra, loc_map, vmap, fr, None, data_map, __th_1))
        )(s1)
        if al_truthy(load_a)
        else s1
    )
    s3 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_wrap_reg_width(rb, wty, signed_p, __th_2)
                )(xa_be_a64_load_op_gpr(op_b, rb, loc_map, vmap, fr, None, data_map, __th_1))
        )(s2)
        if al_truthy(load_b)
        else s2
    )
    div_op = (sym("sdiv") if al_truthy(signed_p) else (sym("udiv32") if al_truthy(u32_p) else sym("udiv")))
    s4 = (
        s3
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
                                                xa_be_a64_emit_trap_call_cold("rt_div_zero", fr, __th_3)
                                        )(xa_be_a64_emit_cold([sym("lbl"), ldivz], __th_2))
                                )(xa_be_a64_emit([sym("cbz"), rb, ldivz], __th_1))
                        )(tail(lz_r))
                )(head(lz_r))
        )(xa_be_a64_new_lbl(".La_divz_", s3))
    )
    s5 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("msub"), r_d, 16, rb, ra], __th_2)
                )(xa_be_a64_emit([div_op, 16, ra, rb], __th_1))
        )(s4)
        if al_truthy(rem_p)
        else xa_be_a64_emit([div_op, r_d, ra, rb], s4)
    )
    s6 = xa_be_a64_wrap_reg_width(r_d, wty, True, s5)
    s7 = (
        xa_be_a64_emit_load_off(sym("x"), rb, 29, tmp1, 17, s6)
        if (al_truthy(save_t1) and (not al_num_eq(rb, r_d)))
        else s6
    )
    s8 = (
        xa_be_a64_emit_load_off(sym("x"), ra, 29, tmp0, 17, s7)
        if (al_truthy(save_t0) and (not al_num_eq(ra, r_d)))
        else s7
    )
    return xa_be_a64_store_gpr(dst_xloc, r_d, s8)

# Compute effective address (base + off) into `addr-reg` (never clobbers addr-reg before reading base/off)
def xa_be_a64_emit_addr_add(addr_reg, op_base, op_off, loc_map, vmap, fr, data_map, st):
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    b_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
        if al_truthy(b_var_p)
        else None
    )
    bg = (xa_be_a64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    off_imm_p = al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))
    imm_off = (xa_air_v_op_arg1(op_off) if al_truthy(off_imm_p) else 0)
    if ((bg >= 0) and al_truthy(off_imm_p)):
        return xa_be_a64_emit_add_off(addr_reg, bg, imm_off, (16 if al_num_eq(addr_reg, 17) else 17), st)
    elif al_truthy(off_imm_p):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit_add_off(addr_reg, addr_reg, imm_off, (16 if al_num_eq(addr_reg, 17) else 17), __th_2)
    else:
        o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"))
        og = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
            if al_truthy(o_var_p)
            else -1
        )
        if (al_truthy(o_var_p) and (og >= 0) and (not al_num_eq(og, addr_reg))):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_a64_emit([sym("add-r"), addr_reg, addr_reg, og], __th_2)
        elif (not al_num_eq(addr_reg, 17)):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_off, 17, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_2)
            return xa_be_a64_emit([sym("add-r"), addr_reg, addr_reg, 17], __th_3)
        else:
            t0 = xa_be_a64_pick_gpr_temp(([addr_reg, bg] if (bg >= 0) else [addr_reg]))
            tmp2 = xa_be_a64_fr_tmp2(fr)
            __th_1 = st
            __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp2, 17, __th_1)
            __th_3 = xa_be_a64_load_op_gpr(op_off, t0, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_3)
            __th_5 = xa_be_a64_emit([sym("add-r"), addr_reg, addr_reg, t0], __th_4)
            return xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp2, 17, __th_5)

# Load a typed value (f64/f32/b1/i8/i16/i32/i64/val) from `[base + disp]` with sign extension or b1 normalization.
def xa_be_a64_load_from_mem(dst_xloc, ty, base_reg, disp, fr, st):
    if al_equal(ty, "f64"):
        dx = xa_be_a64_op_fpr_id(dst_xloc)
        if (dx >= 0):
            return xa_be_a64_emit_load_off(sym("d"), dx, base_reg, disp, 17, st)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, base_reg, disp, 17, __th_1)
            return xa_be_a64_store_gpr(dst_xloc, 16, __th_2)
    elif al_equal(ty, "f32"):
        dx = xa_be_a64_op_fpr_id(dst_xloc)
        if (dx >= 0):
            return xa_be_a64_emit_load_off(sym("s"), dx, base_reg, disp, 17, st)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_emit_load_off(sym("w"), 16, base_reg, disp, 17, __th_1)
            return xa_be_a64_store_gpr(dst_xloc, 16, __th_2)
    elif al_equal(ty, "b1"):
        dg = xa_be_a64_op_gpr_id(dst_xloc)
        rd = (dg if (dg >= 0) else 16)
        __th_1 = st
        __th_2 = xa_be_a64_emit_load_off(sym("b"), rd, base_reg, disp, 17, __th_1)
        __th_3 = xa_be_a64_emit([sym("cmp-i"), rd, 0], __th_2)
        __th_4 = xa_be_a64_emit([sym("cset"), rd, "ne"], __th_3)
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_4)
    elif (al_equal(ty, "i8") or al_equal(ty, "i16") or al_equal(ty, "i32")):
        dg = xa_be_a64_op_gpr_id(dst_xloc)
        rd = (dg if (dg >= 0) else 16)
        wk = (sym("sb") if al_equal(ty, "i8") else (sym("sh") if al_equal(ty, "i16") else sym("sw")))
        __th_1 = st
        __th_2 = xa_be_a64_emit_load_off(wk, rd, base_reg, disp, 17, __th_1)
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    else:
        dg = xa_be_a64_op_gpr_id(dst_xloc)
        rd = (dg if (dg >= 0) else 16)
        __th_1 = st
        __th_2 = xa_be_a64_emit_load_off(sym("x"), rd, base_reg, disp, 17, __th_1)
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)

# Verify one GPR id is a valid non-scratch register (`0..30` excluding `x16`/`x17`) for register-offset loads/stores.
def xa_be_a64_reg_ok_p(r):
    return (
        al_bool((r >= 0)) and
        (al_bool((r <= 30)) and (al_bool((not al_num_eq(r, 16))) and al_bool((not al_num_eq(r, 17)))))
    )

# Emit one register-offset load `[base, idx, LSL #scale]` into `dst-xloc` (supporting GPR, FP, b1, and signed/unsigned widths).
def xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, base, idx, sbit, fr, st):
    if (al_equal(mty, "f64") or al_equal(mty, "f32")):
        dx = xa_be_a64_op_fpr_id(dst_xloc)
        fop = (sym("ldr-rd") if al_equal(mty, "f64") else sym("ldr-rs"))
        gop = (sym("ldr-rx") if al_equal(mty, "f64") else sym("ldr-rw"))
        if (dx >= 0):
            return xa_be_a64_emit([fop, dx, base, idx, sbit], st)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_emit([gop, 16, base, idx, sbit], __th_1)
            return xa_be_a64_store_gpr(dst_xloc, 16, __th_2)
    elif al_equal(mty, "b1"):
        dg = xa_be_a64_op_gpr_id(dst_xloc)
        rd = (dg if (dg >= 0) else 16)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldr-rb"), rd, base, idx, 0], __th_1)
        __th_3 = xa_be_a64_emit([sym("cmp-i"), rd, 0], __th_2)
        __th_4 = xa_be_a64_emit([sym("cset"), rd, "ne"], __th_3)
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_4)
    else:
        dg = xa_be_a64_op_gpr_id(dst_xloc)
        rd = (dg if (dg >= 0) else 16)
        lop = ((sym("ldr-rb") if al_truthy(zext_p) else sym("ldrsb-rx")) if al_equal(mty, "i8") else ((sym("ldr-rh") if al_truthy(zext_p) else sym("ldrsh-rx")) if al_equal(mty, "i16") else ((sym("ldr-rw") if al_truthy(zext_p) else sym("ldrsw-rx")) if al_equal(mty, "i32") else sym("ldr-rx"))))
        __th_1 = st
        __th_2 = xa_be_a64_emit([lop, rd, base, idx, sbit], __th_1)
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)

# Lower `l.load*`: emits zero-offset `ldar-*` for acquire/SC atomics, direct `[base + disp]`, register-offset `[base, off]`
# (even when one of `base`/`off` is spilled, loading into `x16`), or general computed address.
def xa_be_a64_emit_load_ex(dst_xloc, args, dty, atom_p, zext_p, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else dty))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_off = nth(1, rem)
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    b_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
        if al_truthy(b_var_p)
        else None
    )
    bg = (xa_be_a64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    off_imm_p = al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))
    o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"))
    og = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
        if al_truthy(o_var_p)
        else -1
    )
    if al_truthy(atom_p):
        dg = xa_be_a64_op_gpr_id(dst_xloc)
        rd = (dg if (dg >= 0) else 16)
        ldar_op = (sym("ldar-b") if (al_equal(mty, "b1") or al_equal(mty, "i8")) else (sym("ldar-h") if al_equal(mty, "i16") else (sym("ldar-w") if (al_equal(mty, "i32") or al_equal(mty, "f32")) else sym("ldar-x"))))
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([ldar_op, rd, 16], __th_2)
                )(xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, __th_1))
        )(st)
        s2 = ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("cset"), rd, "ne"], __th_2)
                )(xa_be_a64_emit([sym("cmp-i"), rd, 0], __th_1))
        )(s1) if al_equal(mty, "b1") else (xa_be_a64_wrap_reg_width(rd, mty, True, s1) if ((not al_truthy(zext_p)) and
            (al_equal(mty, "i8") or al_equal(mty, "i16") or al_equal(mty, "i32"))) else s1))
        return xa_be_a64_store_gpr(dst_xloc, rd, s2)
    elif ((bg >= 0) and al_truthy(off_imm_p)):
        disp = xa_air_v_op_arg1(op_off)
        if (al_truthy(zext_p) and (al_equal(mty, "i8") or al_equal(mty, "i16") or al_equal(mty, "i32"))):
            dg = xa_be_a64_op_gpr_id(dst_xloc)
            rd = (dg if (dg >= 0) else 16)
            wk = (sym("b") if al_equal(mty, "i8") else (sym("h") if al_equal(mty, "i16") else sym("w")))
            __th_1 = st
            __th_2 = xa_be_a64_emit_load_off(wk, rd, bg, disp, 17, __th_1)
            return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        else:
            return xa_be_a64_load_from_mem(dst_xloc, mty, bg, disp, fr, st)
    elif al_truthy(off_imm_p):
        disp = xa_air_v_op_arg1(op_off)
        s1 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, st)
        if (al_truthy(zext_p) and (al_equal(mty, "i8") or al_equal(mty, "i16") or al_equal(mty, "i32"))):
            dg = xa_be_a64_op_gpr_id(dst_xloc)
            rd = (dg if (dg >= 0) else 16)
            wk = (sym("b") if al_equal(mty, "i8") else (sym("h") if al_equal(mty, "i16") else sym("w")))
            __th_1 = s1
            __th_2 = xa_be_a64_emit_load_off(wk, rd, 16, disp, 17, __th_1)
            return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        else:
            return xa_be_a64_load_from_mem(dst_xloc, mty, 16, disp, fr, s1)
    elif al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, og)):
        return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, og, 0, fr, st)
    elif al_truthy(xa_be_a64_reg_ok_p(og)):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, 16, og, 0, fr, __th_2)
    elif al_truthy(xa_be_a64_reg_ok_p(bg)):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_off, 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, 16, 0, fr, __th_2)
    else:
        s1 = xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, st)
        if (al_truthy(zext_p) and (al_equal(mty, "i8") or al_equal(mty, "i16") or al_equal(mty, "i32"))):
            dg = xa_be_a64_op_gpr_id(dst_xloc)
            rd = (dg if (dg >= 0) else 16)
            wk = (sym("b") if al_equal(mty, "i8") else (sym("h") if al_equal(mty, "i16") else sym("w")))
            __th_1 = s1
            __th_2 = xa_be_a64_emit_load_off(wk, rd, 16, 0, 17, __th_1)
            return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        else:
            return xa_be_a64_load_from_mem(dst_xloc, mty, 16, 0, fr, s1)

# Lower `l.load*` without forced zero-extension via `xa-be-a64-emit-load-ex`.
def xa_be_a64_emit_load(dst_xloc, args, dty, atom_p, loc_map, vmap, fr, data_map, st):
    return xa_be_a64_emit_load_ex(dst_xloc, args, dty, atom_p, None, loc_map, vmap, fr, data_map, st)

# Load an operand into an FPR using `tmp-gpr` for constants, narrowing f64 immediates via `fcvt-sd` for f32.
def xa_be_a64_load_op_fpr_typed_with_tmp(op, ety, freg, tmp_gpr, loc_map, vmap, fr, data_map, st):
    st1 = xa_be_a64_load_op_fpr_with_tmp(op, freg, tmp_gpr, loc_map, vmap, fr, data_map, st)
    if (al_equal(ety, "f32") and (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return xa_be_a64_emit([sym("fcvt-sd"), freg, freg], st1)
    else:
        return st1

# Load an operand into an FPR with f32 immediate narrowing, using default scratch `x16`.
def xa_be_a64_load_op_fpr_typed(op, ety, freg, loc_map, vmap, fr, data_map, st):
    return xa_be_a64_load_op_fpr_typed_with_tmp(op, ety, freg, 16, loc_map, vmap, fr, data_map, st)

# Store a typed value to `[base + disp]`, emitting `stlr-*` for release/SC atomics without clobbering `base`.
def xa_be_a64_store_to_mem(ty, base_reg, disp, op_val, atom_p, loc_map, vmap, fr, data_map, st):
    v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
    v_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
        if al_truthy(v_var_p)
        else None
    )
    vg = (xa_be_a64_op_gpr_id(v_xloc) if al_truthy(v_var_p) else -1)
    vx = (xa_be_a64_op_fpr_id(v_xloc) if al_truthy(v_var_p) else -1)
    ctmp = (17 if al_num_eq(base_reg, 16) else 16)
    if al_truthy(atom_p):
        areg = (16 if al_num_eq(base_reg, 17) else 17)
        stlr_op = (sym("stlr-b") if (al_equal(ty, "b1") or al_equal(ty, "i8")) else (sym("stlr-h") if al_equal(ty, "i16") else (sym("stlr-w") if (al_equal(ty, "i32") or al_equal(ty, "f32")) else sym("stlr-x"))))
        plain_int_p = (
            al_bool((not al_equal(ty, "b1"))) and
            (al_bool((not al_equal(ty, "f32"))) and al_bool((not al_equal(ty, "f64"))))
        )
        imm0_p = (
            (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op_val), 0))
            if al_truthy(plain_int_p)
            else None
        )
        if (al_truthy(plain_int_p) and ((vg >= 0) or al_truthy(imm0_p))):
            vreg = (vg if (vg >= 0) else 31)
            if al_equal(disp, 0):
                return xa_be_a64_emit([stlr_op, vreg, base_reg], st)
            else:
                __th_1 = st
                __th_2 = xa_be_a64_emit_add_off(areg, base_reg, disp, (16 if al_num_eq(areg, 17) else 17), __th_1)
                return xa_be_a64_emit([stlr_op, vreg, areg], __th_2)
        elif (al_truthy(plain_int_p) and al_equal(disp, 0)):
            vreg = (17 if al_num_eq(base_reg, 16) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_val, vreg, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_a64_emit([stlr_op, vreg, base_reg], __th_2)
        elif (al_truthy(plain_int_p) and
            (not al_num_eq(base_reg, 16)) and
            (not al_num_eq(base_reg, 17)) and
            (disp >= -4095) and
            (disp <= 4095)):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit_add_off(17, base_reg, disp, 17, __th_2)
            return xa_be_a64_emit([stlr_op, 16, 17], __th_3)
        else:
            t0 = xa_be_a64_pick_gpr_temp([base_reg])
            tmp1 = xa_be_a64_fr_tmp1(fr)
            s0 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, st)
            s1 = ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("fmov-xs"), t0, 30], __th_2)
                    )(xa_be_a64_load_op_fpr_typed_with_tmp(op_val, "f32", 30, ctmp, loc_map, vmap, fr, data_map, __th_1))
            )(s0) if al_equal(ty, "f32") else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("fmov-xd"), t0, 30], __th_2)
                    )(xa_be_a64_load_op_fpr_with_tmp(op_val, 30, ctmp, loc_map, vmap, fr, data_map, __th_1))
            )(s0) if al_equal(ty, "f64") else xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, s0)))
            s2 = (
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit([sym("cset"), t0, "ne"], __th_2)
                        )(xa_be_a64_emit([sym("cmp-i"), t0, 0], __th_1))
                )(s1)
                if al_equal(ty, "b1")
                else s1
            )
            __th_1 = s2
            __th_2 = xa_be_a64_emit_add_off(areg, base_reg, disp, (16 if al_num_eq(areg, 17) else 17), __th_1)
            __th_3 = xa_be_a64_emit([stlr_op, t0, areg], __th_2)
            return xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, __th_3)
    elif al_equal(ty, "f64"):
        if (vx >= 0):
            return xa_be_a64_emit_store_off(sym("d"), vx, base_reg, disp, (16 if al_num_eq(base_reg, 17) else 17), st)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_load_op_fpr_with_tmp(op_val, 30, ctmp, loc_map, vmap, fr, data_map, __th_1)
            return xa_be_a64_emit_store_off(
                sym("d"),
                30,
                base_reg,
                disp,
                (16 if al_num_eq(base_reg, 17) else 17),
                __th_2
            )
    elif al_equal(ty, "f32"):
        if (vx >= 0):
            return xa_be_a64_emit_store_off(sym("s"), vx, base_reg, disp, (16 if al_num_eq(base_reg, 17) else 17), st)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_load_op_fpr_typed_with_tmp(op_val, "f32", 30, ctmp, loc_map, vmap, fr, data_map, __th_1)
            return xa_be_a64_emit_store_off(
                sym("s"),
                30,
                base_reg,
                disp,
                (16 if al_num_eq(base_reg, 17) else 17),
                __th_2
            )
    elif al_equal(ty, "b1"):
        th = (16 if al_num_eq(base_reg, 17) else 17)
        if (not al_num_eq(base_reg, 16)):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit([sym("cmp-i"), 16, 0], __th_2)
            __th_4 = xa_be_a64_emit([sym("cset"), 16, "ne"], __th_3)
            return xa_be_a64_emit_store_off(sym("b"), 16, base_reg, disp, 17, __th_4)
        elif al_truthy(xa_be_a64_off_direct_p(disp, 1)):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_val, 17, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit([sym("cmp-i"), 17, 0], __th_2)
            __th_4 = xa_be_a64_emit([sym("cset"), 17, "ne"], __th_3)
            return xa_be_a64_emit_store_off(sym("b"), 17, base_reg, disp, 17, __th_4)
        else:
            t0 = xa_be_a64_pick_gpr_temp([base_reg])
            tmp1 = xa_be_a64_fr_tmp1(fr)
            __th_1 = st
            __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, __th_1)
            __th_3 = xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_a64_emit([sym("cmp-i"), t0, 0], __th_3)
            __th_5 = xa_be_a64_emit([sym("cset"), t0, "ne"], __th_4)
            __th_6 = xa_be_a64_emit_store_off(sym("b"), t0, base_reg, disp, th, __th_5)
            return xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, __th_6)
    else:
        wk = (sym("b") if al_equal(ty, "i8") else (sym("h") if al_equal(ty, "i16") else (sym("w") if al_equal(ty, "i32") else sym("x"))))
        th = (16 if al_num_eq(base_reg, 17) else 17)
        if (vg >= 0):
            return xa_be_a64_emit_store_off(wk, vg, base_reg, disp, th, st)
        elif (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op_val), 0)):
            return xa_be_a64_emit_store_off(wk, 31, base_reg, disp, th, st)
        elif (not al_num_eq(base_reg, 16)):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_a64_emit_store_off(wk, 16, base_reg, disp, 17, __th_2)
        elif al_truthy(xa_be_a64_off_direct_p(disp, xa_be_a64_wk_scale(wk))):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_val, 17, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_a64_emit_store_off(wk, 17, base_reg, disp, 17, __th_2)
        else:
            t0 = xa_be_a64_pick_gpr_temp([base_reg])
            tmp1 = xa_be_a64_fr_tmp1(fr)
            __th_1 = st
            __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, __th_1)
            __th_3 = xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_a64_emit_store_off(wk, t0, base_reg, disp, th, __th_3)
            return xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, __th_4)

# Lower `l.store` / `l.store.vol` / `l.store.rel` / `l.store.sc` via direct `[base + disp]` or computed address in `x16`.
def xa_be_a64_emit_store(args, atom_p, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_off = nth(1, rem)
    op_val = nth(2, rem)
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else (("val" if (xa_air_v_op_arg1(op_val) in vmap) else "i64") if al_eq(xa_air_v_op_tag(op_val), sym("var")) else "i64")))
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    b_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
        if al_truthy(b_var_p)
        else None
    )
    bg = (xa_be_a64_op_gpr_id(b_xloc) if al_truthy(b_var_p) else -1)
    off_imm_p = al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))
    o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"))
    og = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
        if al_truthy(o_var_p)
        else -1
    )
    if ((bg >= 0) and al_truthy(off_imm_p) and (not al_truthy(atom_p))):
        return xa_be_a64_store_to_mem(mty, bg, xa_air_v_op_arg1(op_off), op_val, None, loc_map, vmap, fr, data_map, st)
    elif (al_truthy(off_imm_p) and (not al_truthy(atom_p))):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_store_to_mem(mty, 16, xa_air_v_op_arg1(op_off), op_val, None, loc_map, vmap, fr, data_map, __th_2)
    elif ((not al_truthy(atom_p)) and
        (not al_equal(mty, "b1")) and
        (not al_equal(mty, "f64")) and
        (not al_equal(mty, "f32")) and
        (al_truthy(xa_be_a64_reg_ok_p(bg)) or al_truthy(xa_be_a64_reg_ok_p(og)))):
        v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
        vg = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
            if al_truthy(v_var_p)
            else -1
        )
        z_p = (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op_val), 0))
        sop = (sym("str-rb") if al_equal(mty, "i8") else (sym("str-rh") if al_equal(mty, "i16") else (sym("str-rw") if al_equal(mty, "i32") else sym("str-rx"))))
        if al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, og)):
            if (vg >= 0):
                return xa_be_a64_emit([sop, vg, bg, og, 0], st)
            elif al_truthy(z_p):
                return xa_be_a64_emit([sop, 31, bg, og, 0], st)
            else:
                __th_1 = st
                __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1)
                return xa_be_a64_emit([sop, 16, bg, og, 0], __th_2)
        elif (al_truthy(xa_be_a64_reg_ok_p(og)) and (al_truthy(xa_be_a64_reg_ok_p(vg)) or al_truthy(z_p))):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_a64_emit([sop, (31 if al_truthy(z_p) else vg), 16, og, 0], __th_2)
        elif (al_truthy(xa_be_a64_reg_ok_p(bg)) and (al_truthy(xa_be_a64_reg_ok_p(vg)) or al_truthy(z_p))):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(op_off, 16, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_a64_emit([sop, (31 if al_truthy(z_p) else vg), bg, 16, 0], __th_2)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, __th_1)
            return xa_be_a64_store_to_mem(mty, 16, 0, op_val, None, loc_map, vmap, fr, data_map, __th_2)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, __th_1)
        return xa_be_a64_store_to_mem(mty, 16, 0, op_val, atom_p, loc_map, vmap, fr, data_map, __th_2)

# Compute indexed byte address `base + idx * scale + disp` into `areg` without clobbering live vregs.
def xa_be_a64_emit_idx_addr(areg, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, st):
    b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"))
    bg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_truthy(b_var_p)
        else -1
    )
    ig = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_idx), sym("var"))
        else -1
    )
    sc_var_p = (al_bool((not (op_sc is None))) and al_eq(xa_air_v_op_tag(op_sc), sym("var")))
    sg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_sc), loc_map, vmap, fr))
        if al_truthy(sc_var_p)
        else -1
    )
    disp_var_p = (al_bool((not (op_disp is None))) and al_eq(xa_air_v_op_tag(op_disp), sym("var")))
    dg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_disp), loc_map, vmap, fr))
        if al_truthy(disp_var_p)
        else -1
    )
    sc_imm_p = (al_bool((not (op_sc is None))) and al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")))
    sc_val = (8 if (op_sc is None) else (xa_air_v_op_arg1(op_sc) if al_truthy(sc_imm_p) else -1))
    disp_imm_p = (al_bool((op_disp is None)) or al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")))
    disp_val = (xa_air_v_op_arg1(op_disp) if ((not (op_disp is None)) and al_truthy(disp_imm_p)) else 0)
    sh = (0 if al_num_eq(sc_val, 1) else (1 if al_num_eq(sc_val, 2) else (2 if al_num_eq(sc_val, 4) else (3 if al_num_eq(sc_val, 8) else -1))))
    if ((not al_num_eq(areg, 17)) and al_truthy(disp_imm_p) and (sh >= 0)):
        ri = (ig if ((ig >= 0) and (not al_num_eq(ig, areg))) else 17)
        s0 = (
            xa_be_a64_load_op_gpr(op_idx, 17, loc_map, vmap, fr, None, data_map, st)
            if al_num_eq(ri, 17)
            else st
        )
        rb = (bg if ((bg >= 0) and (not al_num_eq(bg, areg))) else areg)
        s1 = (
            xa_be_a64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, s0)
            if al_num_eq(rb, areg)
            else s0
        )
        s2 = (
            xa_be_a64_emit([sym("add-r"), areg, rb, ri], s1)
            if al_num_eq(sh, 0)
            else xa_be_a64_emit([sym("add-r-lsl"), areg, rb, ri, sh], s1)
        )
        if (not al_equal(disp_val, 0)):
            return xa_be_a64_emit_add_off(areg, areg, disp_val, 17, s2)
        else:
            return s2
    else:
        forb0 = ([areg, bg] if (bg >= 0) else [areg])
        forb1 = (cons(sg, forb0) if (sg >= 0) else forb0)
        forb = (cons(dg, forb1) if (dg >= 0) else forb1)
        t0 = xa_be_a64_pick_gpr_temp(forb)
        tmp1 = xa_be_a64_fr_tmp1(fr)
        s0 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, st)
        s1 = xa_be_a64_load_op_gpr(op_idx, t0, loc_map, vmap, fr, None, data_map, s0)
        s2 = (s1 if al_num_eq(sc_val, 1) else (xa_be_a64_emit([sym("ubfm"), t0, t0, 63, 62], s1) if al_num_eq(sc_val, 2) else (xa_be_a64_emit([sym("ubfm"), t0, t0, 62, 61], s1) if al_num_eq(sc_val, 4) else (xa_be_a64_emit([sym("ubfm"), t0, t0, 61, 60], s1) if al_num_eq(sc_val, 8) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("mul"), t0, t0, 17], __th_2)
                )(xa_be_a64_emit_imm64(17, sc_val, __th_1))
        )(s1) if (sc_val >= 0) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("mul"), t0, t0, 17], __th_2)
                )(xa_be_a64_load_op_gpr(op_sc, 17, loc_map, vmap, fr, None, data_map, __th_1))
        )(s1))))))
        s3 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("add-r"), t0, t0, 17], __th_2)
                    )(xa_be_a64_load_op_gpr(op_disp, 17, loc_map, vmap, fr, None, data_map, __th_1))
            )(s2)
            if ((not (op_disp is None)) and (not al_truthy(disp_imm_p)))
            else s2
        )
        s4 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("add-r"), areg, areg, t0], __th_2)
                )(xa_be_a64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, __th_1))
        )(s3)
        s5 = (
            xa_be_a64_emit_add_off(areg, areg, disp_val, 17, s4)
            if (al_truthy(disp_imm_p) and (not al_equal(disp_val, 0)))
            else s4
        )
        return xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, s5)

# Test whether an optional indexed-memory displacement operand is absent or immediate zero.
def xa_be_a64_zero_disp_p(op_disp):
    return (
        al_bool((op_disp is None)) or
        (
            al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")) and
            al_bool(al_num_eq(xa_air_v_op_arg1(op_disp), 0))
        )
    )

# Extract an i32-bounded immediate displacement for indexed addressing, or nil if dynamic.
def xa_be_a64_disp_imm(op_disp):
    if (op_disp is None):
        return 0
    elif (al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")) and
        al_truthy(xa_be_a64_i32_fits(xa_air_v_op_arg1(op_disp)))):
        return xa_air_v_op_arg1(op_disp)
    else:
        return None

# Extract an immediate index scale factor (defaulting to 8 when omitted), or -1 if dynamic.
def xa_be_a64_imm_scale(op_sc):
    if (op_sc is None):
        return 8
    elif al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")):
        return xa_air_v_op_arg1(op_sc)
    else:
        return -1

# Verify base and index GPRs are valid non-scratch registers (0..30 excluding x16/x17) for register-offset loads/stores.
def xa_be_a64_reg_off_regs_ok_p(bg, ig):
    return (
        al_bool((bg >= 0)) and
        (
            al_bool((bg <= 30)) and
            (
                al_bool((not al_num_eq(bg, 16))) and
                (
                    al_bool((not al_num_eq(bg, 17))) and
                    (
                        al_bool((ig >= 0)) and
                        (
                            al_bool((ig <= 30)) and
                            (al_bool((not al_num_eq(ig, 16))) and al_bool((not al_num_eq(ig, 17))))
                        )
                    )
                )
            )
        )
    )

# Return the natural byte width (1, 2, 4, or 8) of an AIR scalar memory type.
def xa_be_a64_mty_access_size(mty):
    if (al_equal(mty, "f64") or al_equal(mty, "i64") or al_equal(mty, "val") or al_equal(mty, "ptr")):
        return 8
    elif (al_equal(mty, "f32") or al_equal(mty, "i32")):
        return 4
    elif al_equal(mty, "i16"):
        return 2
    elif (al_equal(mty, "i8") or al_equal(mty, "b1")):
        return 1
    else:
        return 8

# Lower `l.loadx` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset loads when scale is 1 or access-size,
# including when either `base` or `idx` is spilled (loaded into `x16` without `tmp1` spill/reload).
def xa_be_a64_emit_loadx_ex(dst_xloc, args, dty, zext_p, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else dty))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_idx = nth(1, rem)
    nrem = xa_list_len(rem)
    op_sc = (nth(2, rem) if (nrem >= 3) else None)
    op_disp = (nth(3, rem) if (nrem >= 4) else None)
    bg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_base), sym("var"))
        else -1
    )
    ig = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_idx), sym("var"))
        else -1
    )
    sc_val = xa_be_a64_imm_scale(op_sc)
    asz = xa_be_a64_mty_access_size(mty)
    disp_val = xa_be_a64_disp_imm(op_disp)
    sc_ok = (
        al_bool((not (disp_val is None))) and
        (al_bool(al_num_eq(sc_val, 1)) or al_bool(al_num_eq(sc_val, asz)))
    )
    sbit = (0 if al_num_eq(sc_val, 1) else 1)
    if (al_truthy(sc_ok) and al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, ig))):
        has_disp = al_bool((not al_num_eq(disp_val, 0)))
        base = (16 if al_truthy(has_disp) else bg)
        st0 = (xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) if al_truthy(has_disp) else st)
        return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, base, ig, sbit, fr, st0)
    elif (al_truthy(sc_ok) and al_truthy(xa_be_a64_reg_ok_p(ig))):
        st0 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, st)
        st1 = (xa_be_a64_emit_add_off(16, 16, disp_val, 17, st0) if (not al_num_eq(disp_val, 0)) else st0)
        return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, 16, ig, sbit, fr, st1)
    elif (al_truthy(sc_ok) and al_num_eq(disp_val, 0) and al_truthy(xa_be_a64_reg_ok_p(bg))):
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, 16, sbit, fr, __th_2)
    else:
        s1 = xa_be_a64_emit_idx_addr(16, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, st)
        if (al_truthy(zext_p) and (al_equal(mty, "i8") or al_equal(mty, "i16") or al_equal(mty, "i32"))):
            dg = xa_be_a64_op_gpr_id(dst_xloc)
            rd = (dg if (dg >= 0) else 16)
            wk = (sym("b") if al_equal(mty, "i8") else (sym("h") if al_equal(mty, "i16") else sym("w")))
            __th_1 = s1
            __th_2 = xa_be_a64_emit_load_off(wk, rd, 16, 0, 17, __th_1)
            return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        else:
            return xa_be_a64_load_from_mem(dst_xloc, mty, 16, 0, fr, s1)

# Lower indexed `l.loadx` without forced zero-extension via `xa-be-a64-emit-loadx-ex`.
def xa_be_a64_emit_loadx(dst_xloc, args, dty, loc_map, vmap, fr, data_map, st):
    return xa_be_a64_emit_loadx_ex(dst_xloc, args, dty, None, loc_map, vmap, fr, data_map, st)

# Lower `l.storex` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset stores when scale is 1 or access-size,
# including when either `base` or `idx` is spilled and the stored value is already in a register or zero.
def xa_be_a64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_idx = nth(1, rem)
    nrem = xa_list_len(rem)
    op_val = head(reverse(rem))
    vty = xa_air_v_op_type(op_val, valtbl)
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else (vty if (not (vty is None)) else "i64")))
    op_sc = (nth(2, rem) if (nrem >= 4) else None)
    op_disp = (nth(3, rem) if (nrem >= 5) else None)
    bg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_base), sym("var"))
        else -1
    )
    ig = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_idx), sym("var"))
        else -1
    )
    sc_val = xa_be_a64_imm_scale(op_sc)
    asz = xa_be_a64_mty_access_size(mty)
    disp_val = xa_be_a64_disp_imm(op_disp)
    sc_ok = (
        al_bool((not (disp_val is None))) and
        (al_bool(al_num_eq(sc_val, 1)) or al_bool(al_num_eq(sc_val, asz)))
    )
    sbit = (0 if al_num_eq(sc_val, 1) else 1)
    v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
    v_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
        if al_truthy(v_var_p)
        else None
    )
    vg = (xa_be_a64_op_gpr_id(v_xloc) if al_truthy(v_var_p) else -1)
    vx = (xa_be_a64_op_fpr_id(v_xloc) if al_truthy(v_var_p) else -1)
    z_p = (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op_val), 0))
    if (al_truthy(sc_ok) and al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, ig))):
        has_disp = al_bool((not al_num_eq(disp_val, 0)))
        base = (16 if al_truthy(has_disp) else bg)
        vtmp = (17 if al_truthy(has_disp) else 16)
        if (al_equal(mty, "f64") or al_equal(mty, "f32")):
            fop = (sym("str-rd") if al_equal(mty, "f64") else sym("str-rs"))
            if (vx >= 0):
                st0 = (xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) if al_truthy(has_disp) else st)
                return xa_be_a64_emit([fop, vx, base, ig, sbit], st0)
            else:
                st0 = xa_be_a64_load_op_fpr_typed_with_tmp(op_val, mty, 30, 16, loc_map, vmap, fr, data_map, st)
                __th_1 = (xa_be_a64_emit_add_off(16, bg, disp_val, 17, st0) if al_truthy(has_disp) else st0)
                return xa_be_a64_emit([fop, 30, base, ig, sbit], __th_1)
        elif al_equal(mty, "b1"):
            st0 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_a64_emit([sym("cset"), vtmp, "ne"], __th_3)
                            )(xa_be_a64_emit([sym("cmp-i"), vtmp, 0], __th_2))
                    )(xa_be_a64_load_op_gpr(op_val, vtmp, loc_map, vmap, fr, None, data_map, __th_1))
            )(st)
            __th_1 = (xa_be_a64_emit_add_off(16, bg, disp_val, 17, st0) if al_truthy(has_disp) else st0)
            return xa_be_a64_emit([sym("str-rb"), vtmp, base, ig, 0], __th_1)
        else:
            sop = (sym("str-rb") if al_equal(mty, "i8") else (sym("str-rh") if al_equal(mty, "i16") else (sym("str-rw") if al_equal(mty, "i32") else sym("str-rx"))))
            if (vg >= 0):
                st0 = (xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) if al_truthy(has_disp) else st)
                return xa_be_a64_emit([sop, vg, base, ig, sbit], st0)
            elif al_truthy(z_p):
                st0 = (xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) if al_truthy(has_disp) else st)
                return xa_be_a64_emit([sop, 31, base, ig, sbit], st0)
            else:
                st0 = xa_be_a64_load_op_gpr(op_val, vtmp, loc_map, vmap, fr, None, data_map, st)
                __th_1 = (xa_be_a64_emit_add_off(16, bg, disp_val, 17, st0) if al_truthy(has_disp) else st0)
                return xa_be_a64_emit([sop, vtmp, base, ig, sbit], __th_1)
    elif (al_truthy(sc_ok) and
        al_truthy(xa_be_a64_reg_ok_p(ig)) and
        (((al_equal(mty, "f64") or al_equal(mty, "f32")) and (vx >= 0)) or
            ((not al_equal(mty, "b1")) and
                (not al_equal(mty, "f64")) and
                (not al_equal(mty, "f32")) and
                (al_truthy(xa_be_a64_reg_ok_p(vg)) or al_truthy(z_p))))):
        st0 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, st)
        st1 = (xa_be_a64_emit_add_off(16, 16, disp_val, 17, st0) if (not al_num_eq(disp_val, 0)) else st0)
        if (al_equal(mty, "f64") or al_equal(mty, "f32")):
            return xa_be_a64_emit([(sym("str-rd") if al_equal(mty, "f64") else sym("str-rs")), vx, 16, ig, sbit], st1)
        else:
            sop = (sym("str-rb") if al_equal(mty, "i8") else (sym("str-rh") if al_equal(mty, "i16") else (sym("str-rw") if al_equal(mty, "i32") else sym("str-rx"))))
            return xa_be_a64_emit([sop, (31 if al_truthy(z_p) else vg), 16, ig, sbit], st1)
    elif (al_truthy(sc_ok) and
        al_num_eq(disp_val, 0) and
        al_truthy(xa_be_a64_reg_ok_p(bg)) and
        (((al_equal(mty, "f64") or al_equal(mty, "f32")) and (vx >= 0)) or
            ((not al_equal(mty, "b1")) and
                (not al_equal(mty, "f64")) and
                (not al_equal(mty, "f32")) and
                (al_truthy(xa_be_a64_reg_ok_p(vg)) or al_truthy(z_p))))):
        st0 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, st)
        if (al_equal(mty, "f64") or al_equal(mty, "f32")):
            return xa_be_a64_emit([(sym("str-rd") if al_equal(mty, "f64") else sym("str-rs")), vx, bg, 16, sbit], st0)
        else:
            sop = (sym("str-rb") if al_equal(mty, "i8") else (sym("str-rh") if al_equal(mty, "i16") else (sym("str-rw") if al_equal(mty, "i32") else sym("str-rx"))))
            return xa_be_a64_emit([sop, (31 if al_truthy(z_p) else vg), bg, 16, sbit], st0)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_emit_idx_addr(16, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, __th_1)
        return xa_be_a64_store_to_mem(mty, 16, 0, op_val, None, loc_map, vmap, fr, data_map, __th_2)

# Lower `l.store.wb`: write slot, fast-skip fixnums/nil and nursery-only writes when no arena is active,
# and call `rt_rem_slot` only for old-gen or arena-active pointer writes.
def xa_be_a64_emit_store_wb(args, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_off = nth(1, rem)
    op_val = nth(2, rem)
    v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
    vg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
        if al_truthy(v_var_p)
        else -1
    )
    tmp0 = xa_be_a64_fr_tmp0(fr)
    lskip_r = xa_be_a64_new_lbl(".Lwbs_", st)
    lskip = head(lskip_r)
    lcall_r = xa_be_a64_new_lbl(".Lwbc_", tail(lskip_r))
    lcall = head(lcall_r)
    st1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit_load_off(sym("x"), 1, 29, tmp0, 17, __th_3)
                        )(xa_be_a64_emit_addr_add(0, op_base, op_off, loc_map, vmap, fr, data_map, __th_2))
                )(xa_be_a64_emit_store_off(sym("x"), 0, 29, tmp0, 17, __th_1))
        )(tail(lcall_r))
        if al_num_eq(vg, 0)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_load_op_gpr(op_val, 1, loc_map, vmap, fr, None, data_map, __th_2)
                )(xa_be_a64_emit_addr_add(0, op_base, op_off, loc_map, vmap, fr, data_map, __th_1))
        )(tail(lcall_r))
    )
    __th_1 = st1
    __th_2 = xa_be_a64_emit([sym("str-x"), 1, 0, 0], __th_1)
    __th_3 = xa_be_a64_emit([sym("tst-bm"), 1, 0, 2], __th_2)
    __th_4 = xa_be_a64_emit([sym("bcond"), "eq", lskip], __th_3)
    __th_5 = xa_be_a64_emit([sym("cmp-i"), 1, 7], __th_4)
    __th_6 = xa_be_a64_emit([sym("bcond"), "eq", lskip], __th_5)
    __th_7 = xa_be_a64_emit([sym("ldr-x"), 16, 28, 16], __th_6)
    __th_8 = xa_be_a64_emit([sym("sub-r"), 16, 0, 16], __th_7)
    __th_9 = xa_be_a64_emit([sym("ldr-x"), 17, 28, 32], __th_8)
    __th_10 = xa_be_a64_emit([sym("cmp-r"), 16, 17], __th_9)
    __th_11 = xa_be_a64_emit([sym("bcond"), "cs", lcall], __th_10)
    __th_12 = xa_be_a64_emit_load_off(sym("x"), 16, 28, 65496, 17, __th_11)
    __th_13 = xa_be_a64_emit([sym("cbnz"), 16, lcall], __th_12)
    __th_14 = xa_be_a64_emit([sym("lbl"), lskip], __th_13)
    __th_15 = xa_be_a64_emit_cold([sym("lbl"), lcall], __th_14)
    __th_16 = xa_be_a64_emit_cold([sym("bl"), "rt_rem_slot"], __th_15)
    return xa_be_a64_emit_cold([sym("b"), lskip], __th_16)

# Index the RA cold-safepoint save plan by linear instruction position.
def xa_be_a64_save_plan_map(plan, m):
    if (plan is None):
        return m
    else:
        return xa_be_a64_save_plan_map(tail(plan), map_put(m, head(head(plan)), tail(head(plan))))

# Look up RA cold-safepoint save entries `((reg save-loc rk) ...)` for linear position `ipos`, or nil.
def xa_be_a64_csp_saves(ctx, ipos):
    if (al_len(ctx) > 10):
        return (al_at(ctx, 10)).get(ipos)
    else:
        return None

# Find the highest raw save slot index across one cold-safepoint position's save entries, at least `mx`.
def xa_be_a64_pairs_max_raw(pairs, mx):
    if (pairs is None):
        return mx
    elif al_truthy(xa_air_ra_raw_slot_p(nth(1, head(pairs)))):
        return xa_be_a64_pairs_max_raw(tail(pairs), xa_be_a64_max2(mx, nth(1, nth(1, head(pairs)))))
    else:
        return xa_be_a64_pairs_max_raw(tail(pairs), mx)

# Find the highest raw save slot index in a cold-safepoint save plan, at least `mx`.
def xa_be_a64_plan_max_raw(plan, mx):
    if (plan is None):
        return mx
    else:
        return xa_be_a64_plan_max_raw(tail(plan), xa_be_a64_pairs_max_raw(tail(head(plan)), mx))

# Emit cold-path stores saving every caller-saved register live across a cold safepoint into its save slot.
def xa_be_a64_emit_csp_saves_cold_onto(saves, fr, cold_acc):
    if (saves is None):
        return cold_acc
    else:
        sv = head(saves)
        rx = xa_be_a64_resolve_loc(nth(0, sv), fr)
        sx = xa_be_a64_resolve_loc(nth(1, sv), fr)
        wk = (sym("d") if al_eq(head(rx), sym("fpr")) else sym("x"))
        return xa_be_a64_emit_csp_saves_cold_onto(tail(saves), fr, xa_be_a64_emit_store_off_onto(wk, tail(rx), 29, tail(sx), 17, cold_acc))

# Emit cold-path reloads restoring every caller-saved register after a cold-safepoint slow call.
def xa_be_a64_emit_csp_reloads_cold_onto(saves, fr, cold_acc):
    if (saves is None):
        return cold_acc
    else:
        sv = head(saves)
        rx = xa_be_a64_resolve_loc(nth(0, sv), fr)
        sx = xa_be_a64_resolve_loc(nth(1, sv), fr)
        wk = (sym("d") if al_eq(head(rx), sym("fpr")) else sym("x"))
        return xa_be_a64_emit_csp_reloads_cold_onto(tail(saves), fr, xa_be_a64_emit_load_off_onto(wk, tail(rx), 29, tail(sx), 17, cold_acc))

# Reset every counted GC save slot in `saves` to tagged nil (7) on the cold path so no stale root outlives the call.
def xa_be_a64_emit_csp_scrub_gc_cold_onto(saves, fr, nil_loaded, cold_acc):
    if (saves is None):
        return cold_acc
    else:
        sv = head(saves)
        sl = nth(1, sv)
        if (not al_truthy(xa_air_ra_gc_slot_p(sl))):
            return xa_be_a64_emit_csp_scrub_gc_cold_onto(tail(saves), fr, nil_loaded, cold_acc)
        else:
            off = tail(xa_be_a64_resolve_loc(sl, fr))
            c0 = (cold_acc if al_truthy(nil_loaded) else cons([sym("movz"), 16, 7, 0], cold_acc))
            c1 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 29, off, 17, c0)
            keep_nil = (al_bool((off >= -16777215)) and al_bool((off <= 16777215)))
            return xa_be_a64_emit_csp_scrub_gc_cold_onto(tail(saves), fr, keep_nil, c1)

# Emit cold-path saves for a cold safepoint onto codegen state.
def xa_be_a64_emit_csp_saves_cold(saves, fr, st):
    if (saves is None):
        return st
    else:
        return [nth(0, st), xa_be_a64_emit_csp_saves_cold_onto(saves, fr, nth(1, st)), nth(2, st)]

# Emit cold-path reloads followed by GC-save-slot nil scrubbing onto codegen state.
def xa_be_a64_emit_csp_restores_cold(saves, fr, st):
    if (saves is None):
        return st
    else:
        c1 = xa_be_a64_emit_csp_reloads_cold_onto(saves, fr, nth(1, st))
        c2 = xa_be_a64_emit_csp_scrub_gc_cold_onto(saves, fr, None, c1)
        return [nth(0, st), c2, nth(2, st)]

# Emit fast bump-pointer allocation (`x27`/`x26`) for constant 8B-aligned sizes, supporting batched
# nursery checks (`alloc-batch-total` / `alloc-batch-member`) and cold-safepoint `rt_alloc` fallback.
def xa_be_a64_emit_alloc_const_fast(dst_xloc, n, ntot, hdr, batch_member_p, saves, fr, st):
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    r_dst = (dg if (dg >= 0) else 17)
    if al_truthy(batch_member_p):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("mov-rr"), r_dst, 27], __th_1)
        __th_3 = xa_be_a64_emit_add_off(27, 27, n, 16, __th_2)
        __th_4 = xa_be_a64_emit_imm64(16, hdr, __th_3)
        __th_5 = xa_be_a64_emit([sym("str-x"), 16, r_dst, 0], __th_4)
        return xa_be_a64_store_gpr(dst_xloc, r_dst, __th_5)
    else:
        lslow_r = xa_be_a64_new_lbl(".Lalslow_", st)
        lslow = head(lslow_r)
        ldone_r = xa_be_a64_new_lbl(".Laldon_", tail(lslow_r))
        ldone = head(ldone_r)
        st1a = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("mov-rr"), r_dst, 27], __th_4)
                                )(xa_be_a64_emit([sym("bcond"), "hi", lslow], __th_3))
                        )(xa_be_a64_emit([sym("cmp-r"), 16, 26], __th_2))
                )(xa_be_a64_emit_add_off(16, 27, ntot, 17, __th_1))
        )(tail(ldone_r))
        st1 = (
            xa_be_a64_emit([sym("mov-rr"), 27, 16], st1a)
            if al_num_eq(ntot, n)
            else xa_be_a64_emit_add_off(27, 27, n, 16, st1a)
        )
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_csp_saves_cold(saves, fr, __th_2)
                )(xa_be_a64_emit_cold([sym("lbl"), lslow], __th_1))
        )(st1)
        st2b = [nth(0, st2), xa_be_a64_emit_imm64_onto(0, ntot, nth(1, st2)), nth(2, st2)]
        st2c = xa_be_a64_emit_cold([sym("bl"), "rt_alloc"], st2b)
        st3 = (
            (
                lambda c3:
                    [nth(0, st2c), c3, nth(2, st2c)]
            )(xa_be_a64_emit_add_off_onto(27, 0, n, 17, nth(1, st2c)))
            if (ntot > n)
            else st2c
        )
        if (dg >= 0):
            st4 = (st3 if al_num_eq(dg, 0) else xa_be_a64_emit_cold([sym("mov-rr"), dg, 0], st3))
            st5 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    xa_be_a64_emit([sym("str-x"), 16, dg, 0], __th_5)
                                            )(xa_be_a64_emit_imm64(16, hdr, __th_4))
                                    )(xa_be_a64_emit([sym("lbl"), ldone], __th_3))
                            )(xa_be_a64_emit_cold([sym("b"), ldone], __th_2))
                    )(xa_be_a64_emit_csp_restores_cold(saves, fr, __th_1))
            )(st4)
            return st5
        else:
            c_hdr = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            cons([sym("str-x"), 16, 0, 0], __th_2)
                    )(xa_be_a64_emit_imm64_onto(16, hdr, __th_1))
            )(nth(1, st3))
            c_st = (c_hdr if (dst_xloc is None) else (xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, tail(dst_xloc), 17, c_hdr) if al_eq(head(dst_xloc), sym("mem")) else (cons([sym("fmov-dx"), tail(dst_xloc), 0], c_hdr) if al_eq(head(dst_xloc), sym("fpr")) else c_hdr)))
            st4 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit_cold([sym("b"), ldone], __th_2)
                    )(xa_be_a64_emit_csp_restores_cold(saves, fr, __th_1))
            )([nth(0, st3), c_st, nth(2, st3)])
            __th_1 = st4
            __th_2 = xa_be_a64_emit_imm64(16, hdr, __th_1)
            __th_3 = xa_be_a64_emit([sym("str-x"), 16, 17, 0], __th_2)
            __th_4 = xa_be_a64_store_gpr(dst_xloc, 17, __th_3)
            return xa_be_a64_emit([sym("lbl"), ldone], __th_4)

# Lower `l.alloc` and `l.alloc.fill`: const bump fast path or dynamic bounds/alignment check,
# cold `rt_alloc` slow path (with cold-safepoint saves/restores for `l.alloc`), fill loop, and write barrier.
def xa_be_a64_emit_alloc(dst_xloc, args, attrs, fill_p, valtbl, loc_map, vmap, fr, data_map, saves, st):
    op_sz = nth(0, args)
    op_hdr = nth(1, args)
    sz_imm_p = (
        xa_be_a64_i32_fits(xa_air_v_op_arg1(op_sz))
        if al_eq(xa_air_v_op_tag(op_sz), sym("imm-i"))
        else None
    )
    imm_raw_sz = (xa_air_v_op_arg1(op_sz) if al_truthy(sz_imm_p) else 0)
    imm_oob = (
        (al_bool((imm_raw_sz < 0)) or al_bool((imm_raw_sz > 536870912)))
        if al_truthy(sz_imm_p)
        else None
    )
    imm_eff_sz = (
        (lambda a: (8 if (a < 8) else a))(xa_be_a64_align_up(imm_raw_sz, 8))
        if (al_truthy(sz_imm_p) and (not al_truthy(imm_oob)))
        else 0
    )
    const_fast_p = (xa_be_a64_alloc_const_fast_p(args) if (not al_truthy(fill_p)) else None)
    if al_truthy(const_fast_p):
        return xa_be_a64_emit_alloc_const(dst_xloc, attrs, fr, saves, st, op_hdr, imm_eff_sz)
    else:
        return xa_be_a64_emit_alloc_dyn(dst_xloc, args, fill_p, valtbl, loc_map, vmap, fr, data_map, saves, st, op_sz, op_hdr, sz_imm_p, imm_oob, imm_eff_sz)

# Lower an `l.alloc` whose constant size takes the bump fast path, honoring `alloc-batch-total` batching hints.
# local
def xa_be_a64_emit_alloc_const(dst_xloc, attrs, fr, saves, st, op_hdr, imm_eff_sz):
    batch_member_p = xa_be_a64_attr_flag_p(attrs, "alloc-batch-member")
    bt_h = xa_air_v_get_attr(attrs, "alloc-batch-total")
    ntot = (
        tail(bt_h)
        if ((not (bt_h is None)) and
            numberp(tail(bt_h)) and
            (tail(bt_h) >= imm_eff_sz) and
            (tail(bt_h) <= 32768))
        else imm_eff_sz
    )
    return xa_be_a64_emit_alloc_const_fast(dst_xloc, imm_eff_sz, ntot, xa_air_v_op_arg1(op_hdr), batch_member_p, saves, fr, st)

# Lower a dynamic or `l.alloc.fill` allocation: bounds/alignment check, cold `rt_alloc` slow path with cold-safepoint
# saves/restores, then the fill loop (via `xa-be-a64-emit-alloc-fill-loop`) or the plain result store.
# local
def xa_be_a64_emit_alloc_dyn(dst_xloc, args, fill_p, valtbl, loc_map, vmap, fr, data_map, saves, st, op_sz, op_hdr, sz_imm_p, imm_oob, imm_eff_sz):
    op_fill = (nth(2, args) if al_truthy(fill_p) else None)
    val_fill_p = (
        (
            lambda ft:
                (
                    (
                        lambda fty:
                            (al_bool((fty is None)) or al_equal(str(fty), "val"))
                    )(xa_air_v_op_type(op_fill, valtbl))
                    if al_eq(ft, sym("var"))
                    else (
                        al_eq(ft, sym("imm-nil")) or
                        (
                            al_eq(ft, sym("imm-t")) or
                            (
                                al_eq(ft, sym("imm-sym")) or
                                (al_eq(ft, sym("imm-str")) or (al_eq(ft, sym("imm-data")) or al_eq(ft, sym("imm-quote"))))
                            )
                        )
                    )
                )
        )(xa_air_v_op_tag(op_fill))
        if al_truthy(fill_p)
        else None
    )
    lslow_r = xa_be_a64_new_lbl(".Lalslow_", st)
    lslow = head(lslow_r)
    ldone_r = xa_be_a64_new_lbl(".Laldon_", tail(lslow_r))
    ldone = head(ldone_r)
    tmp0 = xa_be_a64_fr_tmp0(fr)
    tmp1 = xa_be_a64_fr_tmp1(fr)
    tmp2 = xa_be_a64_fr_tmp2(fr)
    tmp3 = xa_be_a64_fr_tmp3(fr)
    fill_stage_off = xa_be_a64_stage_slot_off(fr, 0)
    fill_slot = (fill_stage_off if al_truthy(val_fill_p) else tmp2)
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_a64_emit_store_off(sym("x"), 16, 29, tmp1, 17, __th_4)
                            )(xa_be_a64_load_op_gpr(op_hdr, 16, loc_map, vmap, fr, None, data_map, __th_3))
                    )(xa_be_a64_emit_store_off(sym("x"), 16, 29, tmp0, 17, __th_2))
            )(xa_be_a64_load_op_gpr(op_sz, 16, loc_map, vmap, fr, None, data_map, __th_1))
    )(tail(ldone_r))
    st2a = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_store_off(sym("x"), 16, 29, fill_slot, 17, __th_2)
                )(xa_be_a64_load_op_gpr(op_fill, 16, loc_map, vmap, fr, val_fill_p, data_map, __th_1))
        )(st1)
        if al_truthy(fill_p)
        else st1
    )
    st2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit_load_off(sym("x"), 1, 29, tmp1, 17, __th_2)
            )(xa_be_a64_emit_load_off(sym("x"), 0, 29, tmp0, 17, __th_1))
    )(st2a)
    st3 = (xa_be_a64_emit([sym("b"), lslow], st2) if al_truthy(imm_oob) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit_add_off(16, 27, imm_eff_sz, 17, __th_3)
                    )(xa_be_a64_emit_store_off(sym("x"), 16, 29, tmp0, 17, __th_2))
            )(xa_be_a64_emit_imm64(16, imm_eff_sz, __th_1))
    )(st2) if al_truthy(sz_imm_p) else (
        lambda lnz_r:
            (
                lambda lnz:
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
                                                                            (
                                                                                lambda __th_8:
                                                                                    (
                                                                                        lambda __th_9:
                                                                                            (
                                                                                                lambda __th_10:
                                                                                                    (
                                                                                                        lambda __th_11:
                                                                                                            xa_be_a64_emit([sym("add-r"), 16, 27, 0], __th_11)
                                                                                                    )(xa_be_a64_emit_store_off(sym("x"), 0, 29, tmp0, 17, __th_10))
                                                                                            )(xa_be_a64_emit_bitm(sym("and-bm"), sym("and-r"), 0, 0, -8, 16, __th_9))
                                                                                    )(xa_be_a64_emit([sym("add-i"), 0, 0, 7], __th_8))
                                                                            )(xa_be_a64_emit([sym("lbl"), lnz], __th_7))
                                                                    )(xa_be_a64_emit([sym("movz"), 0, 8, 0], __th_6))
                                                            )(xa_be_a64_emit([sym("bcond"), "gt", lnz], __th_5))
                                                    )(xa_be_a64_emit([sym("cmp-i"), 0, 0], __th_4))
                                            )(xa_be_a64_emit([sym("bcond"), "hi", lslow], __th_3))
                                    )(xa_be_a64_emit([sym("cmp-r"), 0, 16], __th_2))
                            )(xa_be_a64_emit_imm64(16, 536870912, __th_1))
                    )(tail(lnz_r))
            )(head(lnz_r))
    )(xa_be_a64_new_lbl(".Laln0_", st2))))
    st4 = (
        st3
        if al_truthy(imm_oob)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                xa_be_a64_emit([sym("str-x"), 1, 0, 0], __th_5)
                                        )(xa_be_a64_emit([sym("mov-rr"), 27, 16], __th_4))
                                )(xa_be_a64_emit([sym("mov-rr"), 0, 27], __th_3))
                        )(xa_be_a64_emit([sym("bcond"), "hi", lslow], __th_2))
                )(xa_be_a64_emit([sym("cmp-r"), 16, 26], __th_1))
        )(st3)
    )
    st5a = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit_csp_saves_cold(saves, fr, __th_2)
            )(xa_be_a64_emit_cold([sym("lbl"), lslow], __th_1))
    )(st4)
    st5b = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit_csp_restores_cold(saves, fr, __th_2)
            )(xa_be_a64_emit_cold([sym("bl"), "rt_alloc"], __th_1))
    )([nth(0, st5a), xa_be_a64_emit_load_off_onto(sym("x"), 0, 29, tmp0, 17, nth(1, st5a)), nth(2, st5a)])
    c_body2 = (
        lambda l1:
            (lambda l2: (lambda l3: l3)(cons([sym("b"), ldone], l2)))(cons([sym("str-x"), 1, 0, 0], l1))
    )(xa_be_a64_emit_load_off_onto(sym("x"), 1, 29, tmp1, 17, nth(1, st5b)))
    st5 = [nth(0, st5b), c_body2, nth(2, st5b)]
    st6 = xa_be_a64_emit([sym("lbl"), ldone], st5)
    if (not al_truthy(fill_p)):
        return xa_be_a64_store_gpr(dst_xloc, 0, st6)
    else:
        return xa_be_a64_emit_alloc_fill_loop(dst_xloc, op_hdr, val_fill_p, tmp0, tmp1, tmp2, tmp3, fill_stage_off, fill_slot, st6)

# Emit the `l.alloc.fill` loop that stores the fill value into every payload word, plus the write-barrier pass
# for heap-valued fills, then store the result.
# local
def xa_be_a64_emit_alloc_fill_loop(dst_xloc, op_hdr, val_fill_p, tmp0, tmp1, tmp2, tmp3, fill_stage_off, fill_slot, st6):
    lloop_r = xa_be_a64_new_lbl(".Lalfill_", st6)
    lloop = head(lloop_r)
    lfend_r = xa_be_a64_new_lbl(".Lalfdn_", tail(lloop_r))
    lfend = head(lfend_r)
    st7 = (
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
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            xa_be_a64_emit([sym("lbl"), lfend], __th_11)
                                                                                    )(xa_be_a64_emit([sym("b"), lloop], __th_10))
                                                                            )(xa_be_a64_emit([sym("add-i"), 3, 3, 8], __th_9))
                                                                    )(xa_be_a64_emit([sym("str-x"), 2, 3, 0], __th_8))
                                                            )(xa_be_a64_emit([sym("bcond"), "cs", lfend], __th_7))
                                                    )(xa_be_a64_emit([sym("cmp-r"), 3, 4], __th_6))
                                            )(xa_be_a64_emit([sym("lbl"), lloop], __th_5))
                                    )(xa_be_a64_emit([sym("add-r"), 4, 0, 1], __th_4))
                            )(xa_be_a64_emit([sym("add-i"), 3, 0, 8], __th_3))
                    )(xa_be_a64_emit_load_off(sym("x"), 2, 29, fill_slot, 17, __th_2))
            )(xa_be_a64_emit_load_off(sym("x"), 1, 29, tmp0, 17, __th_1))
    )(tail(lfend_r))
    if ((not al_truthy(val_fill_p)) or
        (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) and
            (not al_truthy(xa_air_v_hdr_kind_has_val_p((xa_air_v_op_arg1(op_hdr) % 256)))))):
        return xa_be_a64_store_gpr(dst_xloc, 0, st7)
    else:
        lwb_r = xa_be_a64_new_lbl(".Lalwb_", st7)
        lwb = head(lwb_r)
        lwbn_r = xa_be_a64_new_lbl(".Lalwbn_", tail(lwb_r))
        lwbn = head(lwbn_r)
        lwbdn_r = xa_be_a64_new_lbl(".Lalwbdn_", tail(lwbn_r))
        lwbdn = head(lwbdn_r)
        lskip_r = xa_be_a64_new_lbl(".Lalwbsk_", tail(lwbdn_r))
        lskip = head(lskip_r)
        wb_start = (
            16
            if (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) and
                al_num_eq((xa_air_v_op_arg1(op_hdr) % 256), 104))
            else 8
        )
        st8 = (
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
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (
                                                                                                                                                            lambda __th_19:
                                                                                                                                                                (
                                                                                                                                                                    lambda __th_20:
                                                                                                                                                                        (
                                                                                                                                                                            lambda __th_21:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda __th_22:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda __th_23:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda __th_24:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda __th_25:
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    lambda __th_26:
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            lambda __th_27:
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    lambda __th_28:
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            lambda __th_29:
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    lambda __th_30:
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            lambda __th_31:
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    lambda __th_32:
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            lambda __th_33:
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    lambda __th_34:
                                                                                                                                                                                                                                                                                        xa_be_a64_emit_store_off(sym("x"), 16, 29, fill_stage_off, 17, __th_34)
                                                                                                                                                                                                                                                                                )(xa_be_a64_emit([sym("movz"), 16, 7, 0], __th_33))
                                                                                                                                                                                                                                                                        )(xa_be_a64_emit([sym("lbl"), lskip], __th_32))
                                                                                                                                                                                                                                                                )(xa_be_a64_emit_load_off(sym("x"), 0, 29, tmp1, 17, __th_31))
                                                                                                                                                                                                                                                        )(xa_be_a64_emit([sym("lbl"), lwbdn], __th_30))
                                                                                                                                                                                                                                                )(xa_be_a64_emit([sym("b"), lwbn], __th_29))
                                                                                                                                                                                                                                        )(xa_be_a64_emit_store_off(sym("x"), 3, 29, tmp2, 17, __th_28))
                                                                                                                                                                                                                                )(xa_be_a64_emit([sym("add-i"), 3, 3, 8], __th_27))
                                                                                                                                                                                                                        )(xa_be_a64_emit_load_off(sym("x"), 3, 29, tmp2, 17, __th_26))
                                                                                                                                                                                                                )(xa_be_a64_emit([sym("bl"), "rt_rem_slot"], __th_25))
                                                                                                                                                                                                        )(xa_be_a64_emit_load_off(sym("x"), 1, 29, fill_stage_off, 17, __th_24))
                                                                                                                                                                                                )(xa_be_a64_emit([sym("mov-rr"), 0, 3], __th_23))
                                                                                                                                                                                        )(xa_be_a64_emit([sym("bcond"), "cs", lwbdn], __th_22))
                                                                                                                                                                                )(xa_be_a64_emit([sym("cmp-r"), 3, 4], __th_21))
                                                                                                                                                                        )(xa_be_a64_emit_load_off(sym("x"), 4, 29, tmp3, 17, __th_20))
                                                                                                                                                                )(xa_be_a64_emit_load_off(sym("x"), 3, 29, tmp2, 17, __th_19))
                                                                                                                                                        )(xa_be_a64_emit([sym("lbl"), lwbn], __th_18))
                                                                                                                                                )(xa_be_a64_emit_store_off(sym("x"), 4, 29, tmp3, 17, __th_17))
                                                                                                                                        )(xa_be_a64_emit_store_off(sym("x"), 3, 29, tmp2, 17, __th_16))
                                                                                                                                )(xa_be_a64_emit([sym("add-i"), 3, 0, wb_start], __th_15))
                                                                                                                        )(xa_be_a64_emit_store_off(sym("x"), 0, 29, tmp1, 17, __th_14))
                                                                                                                )(xa_be_a64_emit([sym("lbl"), lwb], __th_13))
                                                                                                        )(xa_be_a64_emit([sym("b"), lskip], __th_12))
                                                                                                )(xa_be_a64_emit([sym("cbnz"), 16, lwb], __th_11))
                                                                                        )(xa_be_a64_emit_load_off(sym("x"), 16, 28, 65496, 17, __th_10))
                                                                                )(xa_be_a64_emit([sym("bcond"), "cs", lwb], __th_9))
                                                                        )(xa_be_a64_emit([sym("cmp-r"), 16, 5], __th_8))
                                                                )(xa_be_a64_emit([sym("ldr-x"), 5, 28, 32], __th_7))
                                                        )(xa_be_a64_emit([sym("sub-r"), 16, 0, 5], __th_6))
                                                )(xa_be_a64_emit([sym("ldr-x"), 5, 28, 16], __th_5))
                                        )(xa_be_a64_emit([sym("bcond"), "eq", lskip], __th_4))
                                )(xa_be_a64_emit([sym("cmp-i"), 2, 7], __th_3))
                        )(xa_be_a64_emit([sym("bcond"), "eq", lskip], __th_2))
                )(xa_be_a64_emit([sym("tst-bm"), 2, 0, 2], __th_1))
        )(tail(lskip_r))
        return xa_be_a64_store_gpr(dst_xloc, 0, st8)

# Initialize captured environment slots of a newly allocated closure via `rt_rem_slot` write barriers.
def xa_be_a64_emit_fill_clo_env(envs, idx, fr, st):
    if (envs is None):
        return st
    else:
        clo_off = xa_be_a64_stage_slot_off(fr, 0)
        env_off = xa_be_a64_stage_slot_off(fr, al_wrap((idx + 1)))
        slot_off = al_wrap((36 + al_wrap((8 * idx))))
        return xa_be_a64_emit_fill_clo_env(tail(envs), al_wrap((idx + 1)), fr, (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("bl"), "rt_rem_slot"], __th_4)
                                )(xa_be_a64_emit_load_off(sym("x"), 1, 29, env_off, 17, __th_3))
                        )(xa_be_a64_emit_add_off(0, 0, slot_off, 17, __th_2))
                )(xa_be_a64_emit_load_off(sym("x"), 0, 29, clo_off, 17, __th_1))
        )(st))

# Store operands sequentially into GC-rooted staging slots across a safepoint.
def xa_be_a64_stage_args_loop(args, idx, base_slot, loc_map, vmap, fr, data_map, st):
    if (args is None):
        return st
    else:
        off = xa_be_a64_gc_slot_off(al_wrap((base_slot + idx)))
        return xa_be_a64_stage_args_loop(tail(args), al_wrap((idx + 1)), base_slot, loc_map, vmap, fr, data_map, xa_be_a64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))

# Stage variadic/closure arguments in reverse GC-slot order so `[argv_ptr + 8*j]` ascends with `j`.
def xa_be_a64_stage_argv_loop(args, j, argc, fr, loc_map, vmap, data_map, st):
    if (args is None):
        return st
    else:
        off = xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(fr) + al_wrap((al_wrap((argc - 1)) - j)))))
        return xa_be_a64_stage_argv_loop(tail(args), al_wrap((j + 1)), argc, fr, loc_map, vmap, data_map, xa_be_a64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))

# Tail-recursively overwrite staged GC slots with tagged nil (`x16 = 7`), pairing adjacent slots into `stp-off` when in range.
def xa_be_a64_scrub_stage_slots_loop(idx, cnt, fr, st):
    if (idx >= cnt):
        return st
    else:
        off = xa_be_a64_stage_slot_off(fr, idx)
        if ((al_wrap((idx + 1)) < cnt) and
            (al_wrap((off - 8)) >= -512) and
            (al_wrap((off - 8)) <= 504) and
            al_num_eq((off % 8), 0)):
            return xa_be_a64_scrub_stage_slots_loop(al_wrap((idx + 2)), cnt, fr, xa_be_a64_emit([sym("stp-off"), 16, 16, 29, al_div(al_wrap((off - 8)), 8)], st))
        else:
            return xa_be_a64_scrub_stage_slots_loop(al_wrap((idx + 1)), cnt, fr, xa_be_a64_emit_store_off(sym("x"), 16, 29, off, 17, st))

# Scrub used GC staging slots back to tagged nil after a call so dead pointers are not retained.
def xa_be_a64_scrub_stage_slots(cnt, fr, st):
    if (cnt <= 0):
        return st
    else:
        st1 = xa_be_a64_emit([sym("movz"), 16, 7, 0], st)
        return xa_be_a64_scrub_stage_slots_loop(0, cnt, fr, st1)

# Lower `h.clo.new`: load static tag-4 closure pointer when 0 captures, else stage captures,
# call `rt_alloc_clo`, populate env slots with write barriers, and scrub staging slots.
def xa_be_a64_emit_clo_new(dst_xloc, args, fn_lbl_map, loc_map, vmap, fr, data_map, st):
    fname = xa_air_v_callee_name(args)
    envs = tail(args)
    nenv = xa_list_len(envs)
    if al_num_eq(nenv, 0):
        clbl = xa_be_a64_clo_lbl(fname, fn_lbl_map)
        if (clbl is None):
            raise RuntimeError(("Unknown builtin closure: " + fname))
        else:
            r_d = (xa_be_a64_op_gpr_id(dst_xloc) if (xa_be_a64_op_gpr_id(dst_xloc) >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("adr-lbl-add"), r_d, clbl, 4], __th_1)
            return xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
    else:
        flbl = xa_be_a64_fn_lbl(fname, fn_lbl_map)
        fh = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
        arity = (0 if (fh is None) else nth(2, fh))
        clo_off = xa_be_a64_stage_slot_off(fr, 0)
        st1 = xa_be_a64_stage_args_loop(envs, 1, xa_be_a64_fr_stage_start(fr), loc_map, vmap, fr, data_map, st)
        __th_1 = (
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
                                                        xa_be_a64_emit_store_off(sym("x"), 0, 29, clo_off, 17, __th_6)
                                                )(xa_be_a64_emit([sym("bl"), "rt_alloc_clo"], __th_5))
                                        )(xa_be_a64_emit([sym("movz"), 3, 7, 0], __th_4))
                                )(xa_be_a64_emit_imm64(2, nenv, __th_3))
                        )(xa_be_a64_emit_imm64(1, arity, __th_2))
                )(xa_be_a64_emit([sym("adr-lbl"), 0, flbl], __th_1))
        )(st1)
        __th_2 = xa_be_a64_emit_fill_clo_env(envs, 0, fr, __th_1)
        __th_3 = xa_be_a64_load_gpr(cons(sym("mem"), clo_off), 0, __th_2)
        __th_4 = xa_be_a64_scrub_stage_slots(al_wrap((1 + nenv)), fr, __th_3)
        return xa_be_a64_store_gpr(dst_xloc, 0, __th_4)

# Direct fixed-arg call setup (a0..a7 -> x0..x7, d0..d7, overflow -> [x28 + 512..])
def xa_be_a64_split_call_args(args, gidx, fidx, eidx, vmap, valtbl, loc_map, reg_pairs, imm_regs, extras):
    if (args is None):
        if (eidx > 1024):
            raise RuntimeError(("A64 call extra-args overflow: max 1024 qwords, got " + str(eidx)))
        else:
            return [reverse(reg_pairs), reverse(imm_regs), reverse(extras), eidx]
    else:
        op = head(args)
        tag = xa_air_v_op_tag(op)
        oty = xa_air_v_op_type(op, valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (oty is None) else oty)))
        fp_or_simd = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        simd_p = al_eq(rk, sym("simd"))
        targs = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
        tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"]
        if al_truthy(fp_or_simd):
            if al_truthy(xa_air_int_fp_arg_reg_p(None, fidx)):
                dst_reg = nth(fidx, tfp)
                if al_eq(tag, sym("var")):
                    loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                    loc = (
                        [sym("simd-slot"), nth(1, loc0)]
                        if (al_truthy(simd_p) and al_truthy(xa_air_ra_raw_slot_p(loc0)))
                        else loc0
                    )
                    return xa_be_a64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
                else:
                    return xa_be_a64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
            elif (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))):
                raise RuntimeError(("A64 call extra-args overflow at slot " + str(eidx)))
            else:
                return xa_be_a64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), al_wrap((eidx + (2 if al_truthy(simd_p) else 1))), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons([eidx, rk, op], extras))
        elif (gidx < 8):
            dst_reg = nth(gidx, targs)
            if al_eq(tag, sym("var")):
                loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                return xa_be_a64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
            else:
                return xa_be_a64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
        else:
            if (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, sym("gpr")))):
                raise RuntimeError(("A64 call extra-args overflow at slot " + str(eidx)))
            else:
                return xa_be_a64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons([eidx, sym("gpr"), op], extras))

# Store each overflow call argument (>8 GPR / >8 FPR) directly into `[x28 + 512 + 8*eidx]` via `xzr`, live regs, or `x16`.
def xa_be_a64_store_extra_call_args_loop(extras, last_c, loc_map, vmap, fr, data_map, st):
    if (extras is None):
        return st
    else:
        it = head(extras)
        eidx = nth(0, it)
        rk = nth(1, it)
        _chk = (
            None
            if al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))
            else raise_err(("A64 call extra-args overflow at slot " + str(eidx)))
        )
        op = nth(2, it)
        off = al_wrap((512 + al_wrap((8 * eidx))))
        tag = xa_air_v_op_tag(op)
        if (al_eq(rk, sym("simd")) or al_eq(rk, sym("fp"))):
            wk = (sym("q") if al_eq(rk, sym("simd")) else sym("d"))
            xl = (
                xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
                if al_eq(tag, sym("var"))
                else None
            )
            fid = (tail(xl) if (pairp(xl) and al_eq(head(xl), sym("fpr"))) else -1)
            st1 = (
                xa_be_a64_emit_store_off(wk, fid, 28, off, 17, st)
                if (fid >= 0)
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit_store_off(wk, 30, 28, off, 17, __th_2)
                        )(xa_be_a64_load_op_fpr(op, 30, loc_map, vmap, fr, data_map, __th_1))
                )(st)
            )
            return xa_be_a64_store_extra_call_args_loop(tail(extras), (last_c if (fid >= 0) else None), loc_map, vmap, fr, data_map, st1)
        elif (al_eq(tag, sym("imm-i")) and al_equal(xa_air_v_op_arg1(op), 0)):
            return xa_be_a64_store_extra_call_args_loop(tail(extras), last_c, loc_map, vmap, fr, data_map, xa_be_a64_emit_store_off(sym("x"), 31, 28, off, 17, st))
        elif al_eq(tag, sym("imm-i")):
            iv = xa_air_v_op_arg1(op)
            __th_1 = (st if al_equal(last_c, iv) else xa_be_a64_load_const_reg(op, 16, None, data_map, st))
            __th_2 = xa_be_a64_emit_store_off(sym("x"), 16, 28, off, 17, __th_1)
            return xa_be_a64_store_extra_call_args_loop(tail(extras), iv, loc_map, vmap, fr, data_map, __th_2)
        elif al_eq(tag, sym("var")):
            xl = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
            gid = (
                tail(xl)
                if (pairp(xl) and
                    al_eq(head(xl), sym("gpr")) and
                    (not al_num_eq(tail(xl), 16)) and
                    (not al_num_eq(tail(xl), 17)))
                else -1
            )
            st1 = (
                xa_be_a64_emit_store_off(sym("x"), gid, 28, off, 17, st)
                if (gid >= 0)
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit_store_off(sym("x"), 16, 28, off, 17, __th_2)
                        )(xa_be_a64_load_gpr(xl, 16, __th_1))
                )(st)
            )
            return xa_be_a64_store_extra_call_args_loop(tail(extras), (last_c if (gid >= 0) else None), loc_map, vmap, fr, data_map, st1)
        else:
            st1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit_store_off(sym("x"), 16, 28, off, 17, __th_2)
                    )(xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, None, data_map, __th_1))
            )(st)
            return xa_be_a64_store_extra_call_args_loop(tail(extras), None, loc_map, vmap, fr, data_map, st1)

# Spill overflow call arguments into `[x28 + 512..]` and store the qword count in `[x28 + 200]`.
def xa_be_a64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st):
    if (extras is None):
        return st
    else:
        __th_1 = st
        __th_2 = xa_be_a64_store_extra_call_args_loop(extras, None, loc_map, vmap, fr, data_map, __th_1)
        __th_3 = xa_be_a64_emit_imm64(16, n_qwords, __th_2)
        return xa_be_a64_emit([sym("str-x"), 16, 28, 200], __th_3)

# Load immediate GPR and FPR call arguments after register-to-register parcopies finish.
def xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, st):
    if (imm_regs is None):
        return st
    else:
        it = head(imm_regs)
        rname = head(it)
        op = tail(it)
        gid = xa_be_a64_gpr_id(rname)
        if (gid >= 0):
            return xa_be_a64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_a64_load_const_reg(op, gid, None, data_map, st))
        else:
            fid = xa_be_a64_fpr_id(rname)
            return xa_be_a64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_a64_load_op_fpr(op, fid, loc_map, vmap, fr, data_map, st))

# Prepare arguments for a fixed-arity direct call: overflow args to `[x28 + 512..]`,
# cycle-free parcopy into `x0..x7` / `d0..d7`, then immediate loads.
def xa_be_a64_emit_fixed_args_setup(args, extra_pairs, valtbl, loc_map, vmap, fr, data_map, st):
    sp = xa_be_a64_split_call_args(args, 0, 0, 0, vmap, valtbl, loc_map, None, None, None)
    reg_pairs = xa_append_fast(nth(0, sp), extra_pairs)
    imm_regs = nth(1, sp)
    extras = nth(2, sp)
    n_qwords = nth(3, sp)
    st1 = xa_be_a64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st)
    movs = xa_be_a64_resolve_parcopy_fast(reg_pairs)
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("A64 call parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st1
        __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1)
        return xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)

# MV Return / Receive (MV_REG_COUNT = 8 -> x0..x7; overflow 8+ in [x28 + 232..])
# Map multi-value return index 0..7 to its AAPCS64 return GPR (`"x0"`..`"x7"`).
def xa_be_a64_mv_reg_for_idx(i):
    __xar_case_k = i
    if al_equal(__xar_case_k, 0):
        return "x0"
    elif al_equal(__xar_case_k, 1):
        return "x1"
    elif al_equal(__xar_case_k, 2):
        return "x2"
    elif al_equal(__xar_case_k, 3):
        return "x3"
    elif al_equal(__xar_case_k, 4):
        return "x4"
    elif al_equal(__xar_case_k, 5):
        return "x5"
    elif al_equal(__xar_case_k, 6):
        return "x6"
    elif al_equal(__xar_case_k, 7):
        return "x7"
    else:
        return None

# Fill live secondary multi-value destinations with tagged nil when the callee returned a single value.
def xa_be_a64_emit_recv_fill_nil_xlocs(xlocs, lives, st):
    if ((xlocs is None) or (lives is None)):
        return st
    else:
        return xa_be_a64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(lives), (
            xa_be_a64_store_const_xloc(head(xlocs), [sym("imm-nil")], None, None, st)
            if al_truthy(head(lives))
            else st
        ))

# Build parcopy pairs moving secondary return values (`x1..x7`) into live destination locations.
def xa_be_a64_mv_build_parcopy_1to7(raw_locs, lives, idx, acc):
    if ((raw_locs is None) or (lives is None) or (idx >= 8)):
        return reverse(acc)
    elif al_truthy(head(lives)):
        return xa_be_a64_mv_build_parcopy_1to7(tail(raw_locs), tail(lives), al_wrap((idx + 1)), cons(cons(head(raw_locs), xa_be_a64_mv_reg_for_idx(idx)), acc))
    else:
        return xa_be_a64_mv_build_parcopy_1to7(tail(raw_locs), tail(lives), al_wrap((idx + 1)), acc)

# Check whether any live flag in `lives` is truthy within the first `cnt` entries.
def xa_be_a64_any_live_in_n_p(lives, cnt):
    if ((lives is None) or (cnt <= 0)):
        return None
    elif al_truthy(head(lives)):
        return True
    else:
        return xa_be_a64_any_live_in_n_p(tail(lives), al_wrap((cnt - 1)))

# Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using `csel` against `mv-count`.
def xa_be_a64_clamp_mv_regs_loop(idx, max_reg, lives, st):
    if ((idx > max_reg) or (lives is None)):
        return st
    else:
        return xa_be_a64_clamp_mv_regs_loop(al_wrap((idx + 1)), max_reg, tail(lives), (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("csel"), idx, idx, 16, "gt"], __th_2)
                    )(xa_be_a64_emit([sym("cmp-i"), 17, idx], __th_1))
            )(st)
            if al_truthy(head(lives))
            else st
        ))

# Bounds-check multi-value return index >=8 against the 4-qword thread-context mv-roots area (TC 232..263).
def xa_be_a64_mv_off_ok_p(idx):
    return al_bool((al_wrap((232 + al_wrap((8 * al_wrap((idx - 8)))))) < 264))

# Verify FP/SIMD return count fits within `d0..d7` (max 8 registers).
def xa_be_a64_fp_ret_count_ok_p(n):
    return al_bool((n <= 8))

# Receive multi-value return slots 8..11 from `[x28 + 232..256]`, clamping missing values to nil via `mv-count`.
def xa_be_a64_emit_recv_mv_extra_8plus(xlocs, lives, idx, fr, st):
    if ((xlocs is None) or (lives is None)):
        return st
    elif (not al_truthy(xa_be_a64_mv_off_ok_p(idx))):
        raise RuntimeError(("A64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx " + str(idx)))
    elif (not al_truthy(head(lives))):
        return xa_be_a64_emit_recv_mv_extra_8plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st)
    else:
        xloc = head(xlocs)
        tmp1 = xa_be_a64_fr_tmp1(fr)
        tc_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 8))))))
        lnil_r = xa_be_a64_new_lbl(".Lmv8n_", st)
        lnil = head(lnil_r)
        ldone_r = xa_be_a64_new_lbl(".Lmv8d_", tail(lnil_r))
        ldone = head(ldone_r)
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("bcond"), "le", lnil], __th_3)
                        )(xa_be_a64_emit([sym("cmp-i"), 16, idx], __th_2))
                )(xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp1, 17, __th_1))
        )(tail(ldone_r))
        st2 = (
            xa_be_a64_emit_load_off(sym("x"), tail(xloc), 28, tc_off, 17, st1)
            if al_eq(head(xloc), sym("gpr"))
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_store_gpr(xloc, 16, __th_2)
                    )(xa_be_a64_emit_load_off(sym("x"), 16, 28, tc_off, 17, __th_1))
            )(st1)
        )
        st3 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("lbl"), ldone], __th_4)
                                )(xa_be_a64_store_const_xloc(xloc, [sym("imm-nil")], None, None, __th_3))
                        )(xa_be_a64_emit([sym("lbl"), lnil], __th_2))
                )(xa_be_a64_emit([sym("b"), ldone], __th_1))
        )(st2)
        return xa_be_a64_emit_recv_mv_extra_8plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st3)

# Skip the first `n` elements of a list (used to slice return destinations 8+).
def xa_be_a64_drop_first_n(xs, n):
    if ((xs is None) or (n <= 0)):
        return xs
    else:
        return xa_be_a64_drop_first_n(tail(xs), al_wrap((n - 1)))

# Return true when `dsts` has any used GPR destination beyond the first GPR return lane (requiring full MV receive).
def xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, seen_g0):
    if (dsts is None):
        return None
    else:
        d = head(dsts)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(xa_air_v_dst_type(d)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return xa_be_a64_dsts_need_mv_p(tail(dsts), use_cnt_m, seen_g0)
        elif (not al_truthy(seen_g0)):
            return xa_be_a64_dsts_need_mv_p(tail(dsts), use_cnt_m, True)
        elif ((use_cnt_m is None) or al_truthy(xa_be_a64_use_cnt_has(use_cnt_m, xa_air_v_dst_name(d)))):
            return True
        else:
            return xa_be_a64_dsts_need_mv_p(tail(dsts), use_cnt_m, True)

# Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using a monotonic
# `ccmp-i`/`csel` cascade: the first live lane tests `eq` (`mv_marker == x29`), and each later lane chains `gt`.
# local
def xa_be_a64_clamp_mv_ccmp_loop(idx, max_reg, lives, cc, st):
    if ((idx > max_reg) or (lives is None)):
        return st
    elif al_truthy(head(lives)):
        return xa_be_a64_clamp_mv_ccmp_loop(al_wrap((idx + 1)), max_reg, tail(lives), "gt", (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("csel"), idx, idx, 16, "gt"], __th_2)
                )(xa_be_a64_emit([sym("ccmp-i"), 17, idx, 4, cc], __th_1))
        )(st))
    else:
        return xa_be_a64_clamp_mv_ccmp_loop(al_wrap((idx + 1)), max_reg, tail(lives), cc, st)

# Cycle-free multi-value GPR receiver shared by calls and catch handlers: checks `[x28+224] == x29`,
# nil-clamps only live `x1..x{min(n-1,7)}` branchlessly via `ldp`+`ccmp-i`+`csel` (for `n <= 8`), runs unified
# `x0..x7` parcopy (zero tmp0 spill), loads 8..11 if present, and clears marker.
# When no lane beyond lane 0 is live and n <= 12 (so >12 lanes still hit the overflow error), emits only the lane-0 store + marker clear.
def xa_be_a64_emit_mv_gpr_recv_core(ra_locs, xlocs, live_flags, fr, skip_clear_marker_p, st):
    n = xa_list_len(xlocs)
    xloc0 = head(xlocs)
    live0 = head(live_flags)
    max_reg = (7 if (n > 8) else al_wrap((n - 1)))
    rest8 = xa_be_a64_drop_first_n(xlocs, 8)
    rest8_l = xa_be_a64_drop_first_n(live_flags, 8)
    need_8plus = (True if (xa_list_len(rest8) > 4) else xa_be_a64_any_live_in_n_p(rest8_l, 4))
    need_clamp = xa_be_a64_any_live_in_n_p(tail(live_flags), max_reg)
    if ((not al_truthy(need_clamp)) and (not al_truthy(need_8plus))):
        st1 = (xa_be_a64_store_gpr(xloc0, 0, st) if al_truthy(live0) else st)
        if al_truthy(skip_clear_marker_p):
            return st1
        else:
            return xa_be_a64_emit([sym("str-x"), 31, 28, 224], st1)
    elif (not al_truthy(need_8plus)):
        pairs07 = xa_be_a64_mv_build_parcopy_1to7(ra_locs, live_flags, 0, None)
        movs07 = xa_be_a64_resolve_parcopy_fast(pairs07)
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_clamp_mv_ccmp_loop(1, max_reg, tail(live_flags), "eq", __th_4)
                                )(xa_be_a64_emit([sym("movz"), 16, 7, 0], __th_3))
                        )(xa_be_a64_emit([sym("cmp-r"), 16, 29], __th_2))
                )(xa_be_a64_emit([sym("ldp-off"), 17, 16, 28, 27], __th_1))
        )(st)
        st2 = (
            raise_err(("A64 MV recv parcopy error: " + nth(1, movs07)))
            if (pairp(movs07) and al_eq(head(movs07), sym("err")))
            else xa_be_a64_emit_parcopy_movs(movs07, fr, st1)
        )
        if al_truthy(skip_clear_marker_p):
            return st2
        else:
            return xa_be_a64_emit([sym("str-x"), 31, 28, 224], st2)
    else:
        lsng_r = xa_be_a64_new_lbl(".Lmvsng_", st)
        lsng = head(lsng_r)
        ldone_r = xa_be_a64_new_lbl(".Lmvdon_", tail(lsng_r))
        ldone = head(ldone_r)
        tmp1 = xa_be_a64_fr_tmp1(fr)
        pairs07 = xa_be_a64_mv_build_parcopy_1to7(ra_locs, live_flags, 0, None)
        movs07 = xa_be_a64_resolve_parcopy_fast(pairs07)
        st1a = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("bcond"), "ne", lsng], __th_3)
                        )(xa_be_a64_emit([sym("cmp-r"), 16, 29], __th_2))
                )(xa_be_a64_emit([sym("ldr-x"), 16, 28, 224], __th_1))
        )(tail(ldone_r))
        st1b = xa_be_a64_emit([sym("ldr-x"), 17, 28, 216], st1a)
        st1c = xa_be_a64_emit_store_off(sym("x"), 17, 29, tmp1, 17, st1b)
        st1 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_clamp_mv_regs_loop(1, max_reg, tail(live_flags), __th_2)
                    )(xa_be_a64_emit([sym("movz"), 16, 7, 0], __th_1))
            )(st1c)
            if al_truthy(need_clamp)
            else st1c
        )
        st2 = (
            raise_err(("A64 MV recv parcopy error: " + nth(1, movs07)))
            if (pairp(movs07) and al_eq(head(movs07), sym("err")))
            else xa_be_a64_emit_parcopy_movs(movs07, fr, st1)
        )
        st3 = xa_be_a64_emit_recv_mv_extra_8plus(rest8, rest8_l, 8, fr, st2)
        st5 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("lbl"), lsng], __th_2)
                )(xa_be_a64_emit([sym("b"), ldone], __th_1))
        )(st3)
        st6 = (xa_be_a64_store_gpr(xloc0, 0, st5) if al_truthy(live0) else st5)
        st7 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("lbl"), ldone], __th_2)
                )(xa_be_a64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(live_flags), __th_1))
        )(st6)
        if al_truthy(skip_clear_marker_p):
            return st7
        else:
            return xa_be_a64_emit([sym("str-x"), 31, 28, 224], st7)

# Check whether a named vreg is live according to RA intervals.
def xa_be_a64_vname_live_p(vname, vmap, live_m):
    vid = xa_air_ra_vmap_get(vmap, vname)
    return (al_bool((not (vid is None))) and al_bool((vid in live_m)))

# Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs,
# marking zero-use destinations dead when `use-cnt-m` is supplied.
def xa_be_a64_split_recv_dsts_ex(dsts, loc_map, vmap, fr, use_cnt_m, fidx, gpr_ra, gpr_xl, gpr_live, fp_pairs):
    if (dsts is None):
        return [reverse(gpr_ra), reverse(gpr_xl), reverse(gpr_live), reverse(fp_pairs)]
    else:
        d = head(dsts)
        dname = xa_air_v_dst_name(d)
        dty = xa_air_v_dst_type(d)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(dty))
        fp_or_simd = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        vid = xa_air_ra_vmap_get(vmap, dname)
        live_p = (
            (True if (use_cnt_m is None) else xa_be_a64_use_cnt_has(use_cnt_m, dname))
            if (vid in xa_be_a64_fr_live_m(fr))
            else None
        )
        loc0 = xa_be_a64_ra_loc(loc_map, vid)
        loc = (
            [sym("simd-slot"), nth(1, loc0)]
            if (al_eq(rk, sym("simd")) and al_truthy(xa_air_ra_raw_slot_p(loc0)))
            else loc0
        )
        tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"]
        if al_truthy(fp_or_simd):
            if (not al_truthy(xa_be_a64_fp_ret_count_ok_p(al_wrap((fidx + 1))))):
                raise RuntimeError(("A64 recv FP overflow: max 8 FP/SIMD return regs, got idx " + str(fidx)))
            else:
                np = (cons(cons(loc, nth(fidx, tfp)), fp_pairs) if al_truthy(live_p) else fp_pairs)
                return xa_be_a64_split_recv_dsts_ex(tail(dsts), loc_map, vmap, fr, use_cnt_m, al_wrap((fidx + 1)), gpr_ra, gpr_xl, gpr_live, np)
        else:
            return xa_be_a64_split_recv_dsts_ex(tail(dsts), loc_map, vmap, fr, use_cnt_m, fidx, cons(loc, gpr_ra), cons(xa_be_a64_resolve_loc(loc, fr), gpr_xl), cons(live_p, gpr_live), fp_pairs)

# Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs.
def xa_be_a64_split_recv_dsts(dsts, loc_map, vmap, fr, fidx, gpr_ra, gpr_xl, gpr_live, fp_pairs):
    return xa_be_a64_split_recv_dsts_ex(dsts, loc_map, vmap, fr, None, fidx, gpr_ra, gpr_xl, gpr_live, fp_pairs)

# `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the select xa-air-opt-l-fminmax-fn fuses) as
# `fcmp a, b` + `fcsel d, a, b, mi|gt`: an unordered compare sets NZCV to 0011, so `mi` (N) is the ordered less-than
# and `gt` (Z=0 and N=V) the ordered greater-than, each picking `b` on NaN and on equal (signed-zero) operands
# exactly as x86-64 minsd/maxsd. Operands outside an FPR use the d30/d31 scratch pair.
def xa_be_a64_emit_fminmax(opstr, dst_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st):
    dx = xa_be_a64_op_fpr_id(dst_xloc)
    ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr)
    bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr)
    r_d = (dx if (dx >= 0) else 30)
    ra = (ax if (ax >= 0) else 30)
    rb = (bx if (bx >= 0) else 31)
    s0 = (
        st
        if (ax >= 0)
        else xa_be_a64_load_op_fpr_typed(op_a, "f64", ra, loc_map, vmap, fr, data_map, st)
    )
    s1 = (
        s0
        if (bx >= 0)
        else xa_be_a64_load_op_fpr_typed(op_b, "f64", rb, loc_map, vmap, fr, data_map, s0)
    )
    __th_1 = s1
    __th_2 = xa_be_a64_emit([sym("fcmp-d"), ra, rb], __th_1)
    __th_3 = xa_be_a64_emit([sym("fcsel-d"), r_d, ra, rb, ("mi" if al_equal(opstr, "l.fmin") else "gt")], __th_2)
    return xa_be_a64_store_fpr(dst_xloc, r_d, fr, __th_3)

# Lower single- or multi-value call return reception across FPR and GPR/TC lanes, skipping unused MV lanes.
def xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st):
    if (dsts is None):
        return st
    else:
        sp = xa_be_a64_split_recv_dsts_ex(dsts, loc_map, vmap, fr, use_cnt_m, 0, None, None, None, None)
        gpr_ra = nth(0, sp)
        gpr_xl = nth(1, sp)
        gpr_live = nth(2, sp)
        fp_pairs = nth(3, sp)
        fp_movs = xa_be_a64_resolve_parcopy_fast(fp_pairs)
        st1 = (
            raise_err(("A64 recv FP parcopy error: " + nth(1, fp_movs)))
            if (pairp(fp_movs) and al_eq(head(fp_movs), sym("err")))
            else xa_be_a64_emit_parcopy_movs(fp_movs, fr, st)
        )
        ng = xa_list_len(gpr_xl)
        if al_num_eq(ng, 0):
            return st1
        elif al_num_eq(ng, 1):
            if al_truthy(head(gpr_live)):
                return xa_be_a64_store_gpr(head(gpr_xl), 0, st1)
            else:
                return st1
        else:
            return xa_be_a64_emit_mv_gpr_recv_core(gpr_ra, gpr_xl, gpr_live, fr, None, st1)

# Lower single- or multi-value call return reception across both FPR and GPR/TC return lanes.
def xa_be_a64_emit_recv_results(dsts, loc_map, vmap, fr, st):
    return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, None, st)

# Compute the base pointer to GC-staged argv slots (or 0 when `argc == 0`) into `reg`.
def xa_be_a64_emit_argv_ptr(reg, argc, fr, st):
    if al_num_eq(argc, 0):
        return xa_be_a64_emit([sym("movz"), reg, 0, 0], st)
    else:
        return xa_be_a64_emit_add_off(reg, 29, xa_be_a64_stage_argv_off(fr, argc), 17, st)

# Check whether all closure-call arguments are GPR/val (eligible for the inline direct `blr` fast path).
def xa_be_a64_args_all_gpr_p(args, valtbl):
    if (args is None):
        return True
    else:
        oty = xa_air_v_op_type(head(args), valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (oty is None) else oty)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return None
        else:
            return xa_be_a64_args_all_gpr_p(tail(args), valtbl)

# Stage already-materialized AAPCS64 argument registers `x0..x(argc-1)` into GC staging slots for the `call.clo` slow path.
# local
def xa_be_a64_stage_argv_regs_loop(j, argc, fr, st):
    if (j >= argc):
        return st
    else:
        off = xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(fr) + al_wrap((al_wrap((argc - 1)) - j)))))
        return xa_be_a64_stage_argv_regs_loop(al_wrap((j + 1)), argc, fr, xa_be_a64_emit_store_off(sym("x"), j, 29, off, 17, st))

# Lower `call.clo` / `h.mv.call`: inline tag-4 + arity check with direct `blr` for <=8 GPR args,
# falling back to GC-staged argv + `rt_call_clo` for variadic, mismatched, or multi-value calls.
def xa_be_a64_emit_call_clo_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, use_cnt_m, st):
    op_clo = head(args)
    cargs = tail(args)
    argc = xa_list_len(cargs)
    if ((argc <= 8) and
        (xa_list_len(dsts) <= 1) and
        al_truthy(xa_be_a64_args_all_gpr_p(cargs, valtbl))):
        lslow_r = xa_be_a64_new_lbl(".Lccslw_", st)
        lslow = head(lslow_r)
        ldone_r = xa_be_a64_new_lbl(".Lccdn_", tail(lslow_r))
        ldone = head(ldone_r)
        st0 = tail(ldone_r)
        clo_pair = (
            [cons("x9", xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))]
            if al_eq(xa_air_v_op_tag(op_clo), sym("var"))
            else None
        )
        st1 = xa_be_a64_emit_fixed_args_setup(cargs, clo_pair, valtbl, loc_map, vmap, fr, data_map, st0)
        st2 = (
            st1
            if al_eq(xa_air_v_op_tag(op_clo), sym("var"))
            else xa_be_a64_load_op_gpr(op_clo, 9, loc_map, vmap, fr, None, data_map, st1)
        )
        st3a = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("ldur-x"), 17, 9, 12], __th_4)
                                )(xa_be_a64_emit([sym("bcond"), "ne", lslow], __th_3))
                        )(xa_be_a64_emit([sym("cmp-i"), 17, 4], __th_2))
                )(xa_be_a64_emit([sym("and-bm"), 17, 9, 0, 2], __th_1))
        )(st2)
        st3 = (
            xa_be_a64_emit([sym("cbnz"), 17, lslow], st3a)
            if al_num_eq(argc, 0)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("bcond"), "ne", lslow], __th_2)
                    )(xa_be_a64_emit([sym("cmp-i"), 17, argc], __th_1))
            )(st3a)
        )
        st4 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("lbl"), ldone], __th_3)
                        )(xa_be_a64_emit([sym("blr"), 16], __th_2))
                )(xa_be_a64_emit([sym("ldur-x"), 16, 9, 4], __th_1))
        )(st3)
        st5a = xa_be_a64_stage_argv_regs_loop(0, argc, fr, [cons([sym("lbl"), lslow], nth(1, st4)), nth(0, st4), nth(2, st4)])
        st5b = (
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
                                                        xa_be_a64_emit([sym("b"), ldone], __th_6)
                                                )(xa_be_a64_scrub_stage_slots(argc, fr, __th_5))
                                        )(xa_be_a64_emit([sym("bl"), "rt_call_clo"], __th_4))
                                )(xa_be_a64_emit_argv_ptr(2, argc, fr, __th_3))
                        )(xa_be_a64_emit_imm64(1, argc, __th_2))
                )(xa_be_a64_emit([sym("mov-rr"), 0, 9], __th_1))
        )(st5a)
        st5 = [nth(1, st5b), nth(0, st5b), nth(2, st5b)]
        return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st5)
    else:
        st0 = (
            xa_be_a64_emit([sym("str-x"), 31, 28, 224], st)
            if al_truthy(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, None))
            else st
        )
        st1 = xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0)
        st2 = xa_be_a64_load_op_gpr(op_clo, 0, loc_map, vmap, fr, None, data_map, st1)
        __th_1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("bl"), "rt_call_clo"], __th_3)
                        )(xa_be_a64_emit_argv_ptr(2, argc, fr, __th_2))
                )(xa_be_a64_emit_imm64(1, argc, __th_1))
        )(st2)
        __th_2 = xa_be_a64_scrub_stage_slots(argc, fr, __th_1)
        return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, __th_2)

# Lower `call.clo` / `h.mv.call` using conservative full-MV reception when use counts are absent.
def xa_be_a64_emit_call_clo(dsts, args, loc_map, vmap, fr, valtbl, data_map, st):
    return xa_be_a64_emit_call_clo_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, None, st)

# Lower `call.rt` via GC-staged `(argc, argv)` for variadic runtime entries or fixed AAPCS64 register setup.
def xa_be_a64_emit_call_rt_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, use_cnt_m, st):
    rt_name = xa_air_v_callee_name(args)
    cargs = tail(args)
    var_p = xa_be_a64_rt_variadic_p(rt_name)
    st0 = (
        xa_be_a64_emit([sym("str-x"), 31, 28, 224], st)
        if al_truthy(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, None))
        else st
    )
    if al_truthy(var_p):
        argc = xa_list_len(cargs)
        st1 = xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0)
        __th_1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("bl"), rt_name], __th_3)
                        )(xa_be_a64_emit_argv_ptr(1, argc, fr, __th_2))
                )(xa_be_a64_emit_imm64(0, argc, __th_1))
        )(st1)
        __th_2 = xa_be_a64_scrub_stage_slots(argc, fr, __th_1)
        return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, __th_2)
    else:
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("bl"), rt_name], __th_2)
                )(xa_be_a64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1))
        )(st0)
        return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st1)

# Lower `call.rt` using conservative full-MV reception when use counts are absent.
def xa_be_a64_emit_call_rt(dsts, args, loc_map, vmap, fr, valtbl, data_map, st):
    return xa_be_a64_emit_call_rt_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, None, st)

# Stage the arguments of a direct `call` / `call.u` instruction `ins` (operands `args`, callee first) into
# `x0..x7` / `d0..d7` (+ Tier-1 `d16..d23` / Tier-2 `[sp + 8*j]` when `ins` carries `(attr abi ...)`).
def xa_be_a64_call_stage_args(ins, args, valtbl, loc_map, vmap, fr, data_map, st):
    lay = xa_air_int_call_layout(ins, xa_air_ra_target_a64())
    if (lay is None):
        return xa_be_a64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, st)
    else:
        return xa_be_a64_emit_abi_args_setup(lay, tail(args), None, valtbl, loc_map, vmap, fr, data_map, None, st)

# Receive the results `dsts` of a direct call instruction `ins` from their ABI registers (direct parcopy for `raw-mv`).
def xa_be_a64_call_recv(ins, dsts, loc_map, vmap, fr, use_cnt_m, st):
    if al_truthy(xa_air_int_call_raw_mv_p(ins)):
        return xa_be_a64_emit_recv_raw_mv(dsts, loc_map, vmap, fr, use_cnt_m, st)
    else:
        return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st)

# Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
def xa_be_a64_tier2_max_insts(insts, i, n, tgt, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        m = (
            xa_air_int_tier2_count(xa_air_int_call_layout(ins, tgt))
            if (al_equal(op, "call") or al_equal(op, "call.u"))
            else 0
        )
        return xa_be_a64_tier2_max_insts(insts, al_wrap((i + 1)), n, tgt, (m if (m > acc) else acc))

# Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
def xa_be_a64_tier2_max_blks(blks, b, nb, tgt, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        acc1 = xa_be_a64_tier2_max_insts(insts, 0, al_len(insts), tgt, acc)
        return xa_be_a64_tier2_max_blks(blks, al_wrap((b + 1)), nb, tgt, acc1)

# Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
# rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
def xa_be_a64_tier2_out_bytes(x):
    if (not (pairp(x) and al_eq(head(x), sym("air-fn")))):
        return 0
    else:
        blks = xa_air_fn_blocks(x)
        return xa_air_int_tier2_bytes(xa_be_a64_tier2_max_blks(blks, 0, al_len(blks), xa_air_ra_target_a64(), 0))

# True when AArch64 MIR list `xs` loads any incoming Tier-2 parameter from `[x29 + disp]` (`disp >= 16`).
def xa_be_a64_ir_has_tier2_in_p(xs):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if ((al_eq(op, sym("ldr-d")) or al_eq(op, sym("ldr-x"))) and
            pairp(tail(tail(tail(ins)))) and
            al_num_eq(nth(2, ins), 29) and
            (nth(3, ins) >= 16)):
            return True
        elif ((al_eq(op, sym("ldp-d-off")) or al_eq(op, sym("ldp-off"))) and
            pairp(tail(tail(tail(tail(ins))))) and
            al_num_eq(nth(3, ins), 29) and
            (nth(4, ins) >= 2)):
            return True
        else:
            return xa_be_a64_ir_has_tier2_in_p(tail(xs))

# True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
def xa_be_a64_tier2_in_p(x):
    if (pairp(x) and al_eq(head(x), sym("air-fn"))):
        return al_bool((xa_air_int_tier2_count(xa_air_int_fn_layout(x, xa_air_ra_target_a64())) > 0))
    elif pairp(x):
        return xa_be_a64_ir_has_tier2_in_p(x)
    else:
        return None

# Split AArch64 entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
def xa_be_a64_entry_split_v2(params, pos, lay, loc_map, vmap, live_m, target, reg_pairs, extras, t2_loads, has_ex):
    if (params is None):
        return [reverse(reg_pairs), reverse(extras), has_ex, reverse(t2_loads)]
    else:
        p = head(params)
        pname = xa_air_v_param_name(p)
        vid0 = xa_air_ra_vmap_get(vmap, pname)
        vid = (-1 if (vid0 is None) else vid0)
        live_p = (al_bool((vid >= 0)) and al_bool((vid in live_m)))
        loc = (xa_be_a64_ra_loc(loc_map, vid) if al_truthy(live_p) else None)
        slot = xa_air_int_arg_slot(lay, pos)
        kind = head(slot)
        targs = xa_air_ra_tgt_args(target)
        if al_eq(kind, sym("gpr")):
            return xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(nth(1, slot), targs)), reg_pairs)), extras, t2_loads, has_ex)
        elif al_eq(kind, sym("fp")):
            return xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(1, slot)), reg_pairs)), extras, t2_loads, has_ex)
        elif al_eq(kind, sym("tier2")):
            return xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, (t2_loads if (loc is None) else cons(cons(nth(1, slot), loc), t2_loads)), has_ex)
        elif al_eq(kind, sym("extra")):
            return xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, (extras if (loc is None) else cons([nth(1, slot), nth(2, slot), loc], extras)), t2_loads, True)
        else:
            return xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, t2_loads, has_ex)

# Emit loads for incoming Tier-2 stack parameters from `[x29 + 16 + 8*j]` into their AArch64 RA locations.
def xa_be_a64_load_tier2_params(t2_loads, fr, st):
    if (t2_loads is None):
        return st
    else:
        it = head(t2_loads)
        j = head(it)
        xloc = xa_be_a64_resolve_loc(tail(it), fr)
        disp = al_wrap((16 + al_wrap((8 * j))))
        st1 = (xa_be_a64_emit([sym("ldr-d"), tail(xloc), 29, disp], st) if al_eq(head(xloc), sym("fpr")) else (xa_be_a64_emit([sym("ldr-x"), tail(xloc), 29, disp], st) if al_eq(head(xloc), sym("gpr")) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_store_gpr(xloc, 16, __th_2)
                )(xa_be_a64_emit([sym("ldr-x"), 16, 29, disp], __th_1))
        )(st)))
        return xa_be_a64_load_tier2_params(tail(t2_loads), fr, st1)

# Emit entry parameter copies for an AArch64 `raw-f64-v2` function (Tier-1 `d16..d23` + Tier-2 `[x29 + 16 + 8*j]`).
def xa_be_a64_emit_entry_params_v2(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st):
    params = xa_air_fn_params(air_fn)
    live_m = xa_be_a64_fr_live_m(fr)
    lay = xa_air_int_fn_layout(air_fn, target)
    sp = xa_be_a64_entry_split_v2(params, 0, lay, loc_map, vmap, live_m, target, None, None, None, None)
    clo_pairs = xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, None)
    reg_pairs = xa_append_fast(nth(0, sp), clo_pairs)
    extras = nth(1, sp)
    has_extra_p = nth(2, sp)
    t2_loads = nth(3, sp)
    movs = xa_be_a64_resolve_parcopy_fast(reg_pairs)
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("A64 entry v2 parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st
        __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1)
        __th_3 = xa_be_a64_load_extra_params(has_extra_p, extras, fr, __th_2)
        return xa_be_a64_load_tier2_params(t2_loads, fr, __th_3)

# Split AArch64 call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras max-e t2-stores)`.
def xa_be_a64_split_call_args_lay(args, pos, lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, t2_stores):
    if (args is None):
        return [reverse(reg_pairs), reverse(imm_regs), reverse(extras), max_e, reverse(t2_stores)]
    else:
        op = head(args)
        tag = xa_air_v_op_tag(op)
        slot = xa_air_int_arg_slot(lay, pos)
        kind = head(slot)
        targs = xa_air_ra_tgt_args(target)
        if (al_eq(kind, sym("gpr")) or al_eq(kind, sym("fp"))):
            dst_reg = (nth(nth(1, slot), targs) if al_eq(kind, sym("gpr")) else nth(1, slot))
            if al_eq(tag, sym("var")):
                loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                return xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras, max_e, t2_stores)
            else:
                return xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras, max_e, t2_stores)
        elif al_eq(kind, sym("tier2")):
            return xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, cons(cons(nth(1, slot), op), t2_stores))
        elif al_eq(kind, sym("extra")):
            ei = nth(1, slot)
            rk = nth(2, slot)
            ne = al_wrap((ei + (2 if al_eq(rk, sym("simd")) else 1)))
            return xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, cons([ei, rk, op], extras), (ne if (ne > max_e) else max_e), t2_stores)
        else:
            return xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, t2_stores)

# Store AArch64 Tier-2 call arguments into `[sp + 8*j]` using only `x16` (before Tier-1/ABI register parcopy).
def xa_be_a64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, st):
    if (t2_stores is None):
        return st
    else:
        it = head(t2_stores)
        j = head(it)
        op = tail(it)
        disp = al_wrap((8 * j))
        var_p = al_eq(xa_air_v_op_tag(op), sym("var"))
        xloc = (xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr) if al_truthy(var_p) else None)
        st1 = (xa_be_a64_emit([sym("str-d"), tail(xloc), 31, disp], st) if (al_truthy(var_p) and al_eq(head(xloc), sym("fpr"))) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("str-x"), 16, 31, disp], __th_2)
                )(xa_be_a64_emit_load_off(sym("x"), 16, 29, tail(xloc), 17, __th_1))
        )(st) if (al_truthy(var_p) and al_eq(head(xloc), sym("mem"))) else (xa_be_a64_emit([sym("str-x"), tail(xloc), 31, disp], st) if (al_truthy(var_p) and al_eq(head(xloc), sym("gpr"))) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("str-x"), 16, 31, disp], __th_2)
                )(xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, None, data_map, __th_1))
        )(st))))
        return xa_be_a64_store_tier2_args(tail(t2_stores), loc_map, vmap, fr, data_map, st1)

# Set up AArch64 arguments under layout `lay`: extras -> Tier-2 `[sp + 8*j]` -> register parcopy -> immediates.
def xa_be_a64_emit_abi_args_setup(lay, args, extra_pairs, valtbl, loc_map, vmap, fr, data_map, is_tail_p, st):
    _chk = (
        raise_err("A64 Tier-2 tailcall is forbidden (must demote)")
        if (al_truthy(is_tail_p) and (xa_air_int_tier2_count(lay) > 0))
        else None
    )
    target = xa_air_ra_target_a64()
    sp = xa_be_a64_split_call_args_lay(args, 0, lay, vmap, loc_map, target, None, None, None, 0, None)
    reg_pairs = xa_append_fast(nth(0, sp), extra_pairs)
    imm_regs = nth(1, sp)
    extras = nth(2, sp)
    n_qwords = nth(3, sp)
    t2_stores = nth(4, sp)
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, __th_2)
            )(xa_be_a64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, __th_1))
    )(st)
    movs = xa_be_a64_resolve_parcopy_fast(reg_pairs)
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("A64 ABI call parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st1
        __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1)
        return xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)

# Build parcopy pairs for direct `raw-mv` GPR results (`x0..x7`, no marker check, no nil clamp, no mv-roots).
def xa_be_a64_raw_mv_gpr_pairs(ra_locs, lives, idx, acc):
    if ((ra_locs is None) or (lives is None)):
        return reverse(acc)
    elif (idx >= 8):
        raise RuntimeError(("A64 raw-mv GPR recv overflow: max 8 regs, got idx " + str(idx)))
    elif al_truthy(head(lives)):
        return xa_be_a64_raw_mv_gpr_pairs(tail(ra_locs), tail(lives), al_wrap((idx + 1)), cons(cons(head(ra_locs), ("x" + str(idx))), acc))
    else:
        return xa_be_a64_raw_mv_gpr_pairs(tail(ra_locs), tail(lives), al_wrap((idx + 1)), acc)

# Receive `raw-mv` call results directly from `d0..d7` and `x0..x7` via parallel copies (zero TC access).
def xa_be_a64_emit_recv_raw_mv(dsts, loc_map, vmap, fr, use_cnt_m, st):
    if (dsts is None):
        return st
    else:
        sp = xa_be_a64_split_recv_dsts_ex(dsts, loc_map, vmap, fr, use_cnt_m, 0, None, None, None, None)
        gpr_ra = nth(0, sp)
        gpr_live = nth(2, sp)
        fp_pairs = nth(3, sp)
        fp_movs = xa_be_a64_resolve_parcopy_fast(fp_pairs)
        st1 = (
            raise_err(("A64 raw-mv recv FP parcopy error: " + nth(1, fp_movs)))
            if (pairp(fp_movs) and al_eq(head(fp_movs), sym("err")))
            else xa_be_a64_emit_parcopy_movs(fp_movs, fr, st)
        )
        gpr_pairs = xa_be_a64_raw_mv_gpr_pairs(gpr_ra, gpr_live, 0, None)
        gpr_movs = xa_be_a64_resolve_parcopy_fast(gpr_pairs)
        if (pairp(gpr_movs) and al_eq(head(gpr_movs), sym("err"))):
            raise RuntimeError(("A64 raw-mv recv GPR parcopy error: " + nth(1, gpr_movs)))
        else:
            return xa_be_a64_emit_parcopy_movs(gpr_movs, fr, st1)

# Scan AArch64 MIR `ir-list` before the first call for `[x29 + 16 + 8*j]` Tier-2 entry loads (single or paired).
def xa_be_a64_t2_scan_entry(xs, idx, start, end, acc):
    if (xs is None):
        return [start, end, reverse(acc)]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
            return [start, end, reverse(acc)]
        elif ((al_eq(op, sym("ldr-d")) or al_eq(op, sym("ldr-x"))) and
            pairp(tail(tail(tail(ins)))) and
            al_num_eq(nth(2, ins), 29) and
            (nth(3, ins) >= 16) and
            al_num_eq((al_wrap((nth(3, ins) - 16)) % 8), 0)):
            j = al_wrap((al_wrap((nth(3, ins) - 16)) // 8))
            return xa_be_a64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), (idx if (start < 0) else start), al_wrap((idx + 1)), cons([j, idx, nth(1, ins)], acc))
        elif ((al_eq(op, sym("ldp-d-off")) or al_eq(op, sym("ldp-off"))) and
            pairp(tail(tail(tail(tail(ins))))) and
            al_num_eq(nth(3, ins), 29) and
            (nth(4, ins) >= 2)):
            j = al_wrap((nth(4, ins) - 2))
            return xa_be_a64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), (idx if (start < 0) else start), al_wrap((idx + 1)), cons([al_wrap((j + 1)), idx, nth(2, ins)], cons([j, idx, nth(1, ins)], acc)))
        else:
            return xa_be_a64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), start, end, acc)

# Scan AArch64 MIR `ir-list` for Tier-2 call sites: `(bl-idx callee (j store-idx) ...)` (single or paired stores).
def xa_be_a64_t2_scan_calls(xs, idx, cur_stores, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if ((al_eq(op, sym("str-d")) or al_eq(op, sym("str-x"))) and
            pairp(tail(tail(tail(ins)))) and
            al_num_eq(nth(2, ins), 31) and
            (nth(3, ins) >= 0) and
            al_num_eq((nth(3, ins) % 8), 0)):
            j = al_wrap((nth(3, ins) // 8))
            return xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cons(cons(j, idx), cur_stores), acc)
        elif ((al_eq(op, sym("stp-d-off")) or al_eq(op, sym("stp-off"))) and
            pairp(tail(tail(tail(tail(ins))))) and
            al_num_eq(nth(3, ins), 31) and
            (nth(4, ins) >= 0)):
            j = nth(4, ins)
            return xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cons(cons(al_wrap((j + 1)), idx), cons(cons(j, idx), cur_stores)), acc)
        elif (al_eq(op, sym("bl")) and pairp(tail(ins))):
            return xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, (acc if (cur_stores is None) else cons([idx, str(nth(1, ins)), reverse(cur_stores)], acc)))
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("ret")) or
            ((al_eq(op, sym("sub-i")) or
                    al_eq(op, sym("add-i")) or
                    al_eq(op, sym("sub-r")) or
                    al_eq(op, sym("add-r")) or
                    al_eq(op, sym("mov-rr"))) and
                pairp(tail(ins)) and
                al_num_eq(nth(1, ins), 31))):
            return xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, acc)
        else:
            return xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cur_stores, acc)

# Text of the `(air-fn ...) (tier2-v1 ...)` sections of one AArch64 dump entry for AIR function `afn` and `ir-list`.
def xa_be_a64_tier2_dump_ev(afn, ir_list):
    tgt = xa_air_ra_target_a64()
    ob = xa_be_a64_tier2_out_bytes(afn)
    m_in = xa_air_int_tier2_count(xa_air_int_fn_layout(afn, tgt))
    ec = (xa_be_a64_t2_scan_entry(ir_list, 0, -1, 0, None) if (m_in > 0) else [0, 0, None])
    cs = (xa_be_a64_t2_scan_calls(ir_list, 0, None, None) if (ob > 0) else None)
    afn_sec = ("(air-fn " + (xa_ir_sexp_esc(xa_air_fn_name(afn)) + ") "))
    return (afn_sec + xa_be_t2_fmt_section(afn, tgt, ob, ec, cs))

# Resolves the `i`-th destination `xloc` of a multi-dst AArch64 `l.isa` instruction.
# local
def xa_be_a64_isa_dst_xloc(dsts, i, loc_map, vmap, fr):
    return xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(i, dsts)), loc_map, vmap, fr)

# Lowers AArch64 `hvc #0` / `smc #0` (SMCCC `x0..x3` -> `x0..x3`) using frame temp slots to avoid overlaps.
# local
def xa_be_a64_lower_isa_smccc(op, dsts, args, loc_map, vmap, fr, data_map, st):
    d0 = xa_be_a64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
    d1 = xa_be_a64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr)
    d2 = xa_be_a64_isa_dst_xloc(dsts, 2, loc_map, vmap, fr)
    d3 = xa_be_a64_isa_dst_xloc(dsts, 3, loc_map, vmap, fr)
    t0 = xa_be_a64_fr_tmp0(fr)
    t1 = xa_be_a64_fr_tmp1(fr)
    t2 = xa_be_a64_fr_tmp2(fr)
    t3 = xa_be_a64_fr_tmp3(fr)
    __th_1 = st
    __th_2 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_1)
    __th_3 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t0, 17, __th_2)
    __th_4 = xa_be_a64_load_op_gpr(nth(1, args), 16, loc_map, vmap, fr, None, data_map, __th_3)
    __th_5 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t1, 17, __th_4)
    __th_6 = xa_be_a64_load_op_gpr(nth(2, args), 16, loc_map, vmap, fr, None, data_map, __th_5)
    __th_7 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t2, 17, __th_6)
    __th_8 = xa_be_a64_load_op_gpr(nth(3, args), 16, loc_map, vmap, fr, None, data_map, __th_7)
    __th_9 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t3, 17, __th_8)
    __th_10 = xa_be_a64_emit_load_off(sym("x"), 0, 29, t0, 17, __th_9)
    __th_11 = xa_be_a64_emit_load_off(sym("x"), 1, 29, t1, 17, __th_10)
    __th_12 = xa_be_a64_emit_load_off(sym("x"), 2, 29, t2, 17, __th_11)
    __th_13 = xa_be_a64_emit_load_off(sym("x"), 3, 29, t3, 17, __th_12)
    __th_14 = xa_be_a64_emit([op, 0], __th_13)
    __th_15 = xa_be_a64_emit_store_off(sym("x"), 0, 29, t0, 17, __th_14)
    __th_16 = xa_be_a64_emit_store_off(sym("x"), 1, 29, t1, 17, __th_15)
    __th_17 = xa_be_a64_emit_store_off(sym("x"), 2, 29, t2, 17, __th_16)
    __th_18 = xa_be_a64_emit_store_off(sym("x"), 3, 29, t3, 17, __th_17)
    __th_19 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t0, 17, __th_18)
    __th_20 = xa_be_a64_store_gpr(d0, 16, __th_19)
    __th_21 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t1, 17, __th_20)
    __th_22 = xa_be_a64_store_gpr(d1, 16, __th_21)
    __th_23 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t2, 17, __th_22)
    __th_24 = xa_be_a64_store_gpr(d2, 16, __th_23)
    __th_25 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t3, 17, __th_24)
    return xa_be_a64_store_gpr(d3, 16, __th_25)

# Lowers privileged & ISA AArch64 `l.isa` instructions (`mrs`/`msr`, `rndr`/`rndrrs`, `hvc0`/`smc0`, `wfi`,
# cache maintenance by VA, and explicit barriers); fails closed on non-AArch64 or disallowed sysregs.
def xa_be_a64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st):
    attrs = xa_air_inst_attrs(ins)
    ka = xa_air_v_get_attr(attrs, "isa")
    kind = (tail(ka) if ((not (ka is None)) and stringp(tail(ka))) else "")
    if al_equal(kind, "a64-mrs"):
        sa = xa_air_v_get_attr(attrs, "sysreg")
        sname = (tail(sa) if ((not (sa is None)) and stringp(tail(sa))) else "")
        sinfo = xa_air_a64_sysreg_info(sname)
        _ok = (
            True
            if ((not (sinfo is None)) and (not al_equal(nth(1, sinfo), "wo")))
            else raise_err(("xa_be_a64: disallowed mrs sysreg " + sname))
        )
        d0 = xa_be_a64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("mrs-sysreg"), 16, nth(0, sinfo)], __th_1)
        return xa_be_a64_store_gpr(d0, 16, __th_2)
    elif al_equal(kind, "a64-msr"):
        sa = xa_air_v_get_attr(attrs, "sysreg")
        sname = (tail(sa) if ((not (sa is None)) and stringp(tail(sa))) else "")
        sinfo = xa_air_a64_sysreg_info(sname)
        _ok = (
            True
            if ((not (sinfo is None)) and (not al_equal(nth(1, sinfo), "ro")))
            else raise_err(("xa_be_a64: disallowed msr sysreg " + sname))
        )
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit([sym("msr-sysreg"), 16, nth(0, sinfo)], __th_2)
    elif (al_equal(kind, "a64-rndr") or al_equal(kind, "a64-rndrrs")):
        d0 = xa_be_a64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
        d1 = xa_be_a64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr)
        enc = (22816 if al_equal(kind, "a64-rndr") else 22817)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("mrs-sysreg"), 16, enc], __th_1)
        __th_3 = xa_be_a64_emit([sym("cset"), 17, "ne"], __th_2)
        __th_4 = xa_be_a64_store_gpr(d1, 17, __th_3)
        return xa_be_a64_store_gpr(d0, 16, __th_4)
    elif al_equal(kind, "a64-hvc0"):
        return xa_be_a64_lower_isa_smccc(sym("hvc"), dsts, args, loc_map, vmap, fr, data_map, st)
    elif al_equal(kind, "a64-smc0"):
        return xa_be_a64_lower_isa_smccc(sym("smc"), dsts, args, loc_map, vmap, fr, data_map, st)
    elif al_equal(kind, "a64-wfi"):
        return xa_be_a64_emit([sym("wfi")], st)
    elif al_equal(kind, "a64-dsb-sy"):
        return xa_be_a64_emit([sym("dsb-sy")], st)
    elif al_equal(kind, "a64-dsb-ish"):
        return xa_be_a64_emit([sym("dsb-ish")], st)
    elif al_equal(kind, "a64-dsb-ishst"):
        return xa_be_a64_emit([sym("dsb-ishst")], st)
    elif al_equal(kind, "a64-isb"):
        return xa_be_a64_emit([sym("isb")], st)
    elif (al_equal(kind, "a64-dc-cvac") or
        al_equal(kind, "a64-dc-civac") or
        al_equal(kind, "a64-dc-ivac") or
        al_equal(kind, "a64-ic-ivau")):
        mop = (sym("dc-cvac") if al_equal(kind, "a64-dc-cvac") else (sym("dc-civac") if al_equal(kind, "a64-dc-civac") else (sym("dc-ivac") if al_equal(kind, "a64-dc-ivac") else sym("ic-ivau"))))
        __th_1 = st
        __th_2 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_1)
        return xa_be_a64_emit([mop, 16], __th_2)
    else:
        raise RuntimeError(("xa_be_a64: unsupported or wrong-arch l.isa kind: " + kind))

