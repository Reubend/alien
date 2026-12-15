# [Alien pure view (python) | 135 fns, 0 structs | 8 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Concatenate all hand-written AArch64 startup, GC, closure, thread, try/catch, and sandbox trampolines.
def xa_be_a64_trampoline_ir():
    return xa_be_a64_trampoline_ir_opts(None)

# Slice `xa-be-a64-tramp-core-ir` down to only the live trampoline sections (`rt_call_clo` always kept for `.La_cclo_regs`).
# local
def xa_be_a64_slice_core_loop(ir, gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, keep, acc):
    if (ir is None):
        return reverse(acc)
    else:
        ins = head(ir)
        if (pairp(ins) and al_eq(head(ins), sym("lbl"))):
            nm = nth(1, ins)
            if al_equal(nm, "rt_gc_entry"):
                return xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, gc_p, (cons(ins, acc) if al_truthy(gc_p) else acc))
            elif al_equal(nm, "rt_call_clo"):
                return xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, True, cons(ins, acc))
            elif al_equal(nm, "rt_tail_guard"):
                return xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, tguard_p, (cons(ins, acc) if al_truthy(tguard_p) else acc))
            elif al_equal(nm, "rt_call_clo_vec"):
                return xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, cvec_p, (cons(ins, acc) if al_truthy(cvec_p) else acc))
            elif al_equal(nm, "rt_clone_thread"):
                if (not al_truthy(clone_p)):
                    return reverse(acc)
                elif al_truthy(strip_clone_p):
                    return reverse(cons([sym("ret")], cons([sym("movn"), 0, 0, 0], cons(ins, acc))))
                else:
                    return xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, True, cons(ins, acc))
            else:
                return xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, keep, (cons(ins, acc) if al_truthy(keep) else acc))
        else:
            return xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, keep, (cons(ins, acc) if al_truthy(keep) else acc))

# Drop leading AArch64 IR forms until `(lbl start-lbl)` is reached.
# local
def xa_be_a64_drop_until_lbl(ir, start_lbl):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and
        al_eq(head(head(ir)), sym("lbl")) and
        al_equal(nth(1, head(ir)), start_lbl)):
        return ir
    else:
        return xa_be_a64_drop_until_lbl(tail(ir), start_lbl)

# Emit only AArch64 `rt_bad_ret` and `rt_unwind_return` (without `rt_b_xa_try`), saving ~1.2 KB on `--lib` objects.
def xa_be_a64_tramp_catch_only_ir():
    return xa_be_a64_drop_until_lbl(xa_be_a64_tramp_try_ir_c(), "rt_bad_ret")

# Emit shaken AArch64 core trampolines (`rt_gc_entry`, `rt_call_clo`, `rt_tail_guard`, `rt_call_clo_vec`, `rt_clone_thread`).
def xa_be_a64_tramp_core_ir_shaken(gc_p, tguard_p, cvec_p, clone_p, strip_clone_p):
    return xa_be_a64_slice_core_loop(xa_be_a64_tramp_core_ir(), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, True, None)

# Assemble shaken AArch64 static-ELF trampolines omitting dead GC, try/unwind, clone, tail-guard, dashdash, and sandbox paths.
def xa_be_a64_trampoline_ir_shaken_ext(cli_main_p, dd_p, gc_p, try_p, catch_p, clone_p, sblj_p, full_sb_p, tguard_p, cvec_p, shani_p, crc32c_p):
    return xa_append_fast(
        xa_be_a64_tramp_start_ir_opts_dd(cli_main_p, dd_p),
        xa_append_fast(
            xa_be_a64_tramp_core_ir_shaken(gc_p, tguard_p, cvec_p, clone_p, None),
            xa_append_fast(
                (xa_be_a64_tramp_try_ir() if al_truthy(try_p) else (xa_be_a64_tramp_catch_only_ir() if al_truthy(catch_p) else None)),
                (
                    xa_be_a64_tramp_sb_ir_opts(shani_p, crc32c_p)
                    if al_truthy(full_sb_p)
                    else xa_be_a64_tramp_sb_raw_ir(sblj_p, shani_p, crc32c_p, True)
                )
            )
        )
    )

# Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher and optional HW leaves.
def xa_be_a64_trampoline_ir_shaken(cli_main_p, shani_p, crc32c_p):
    return xa_be_a64_trampoline_ir_shaken_ext(cli_main_p, True, True, True, None, True, True, True, True, True, shani_p, crc32c_p)

# Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher.
def xa_be_a64_trampoline_ir_opts(cli_main_p):
    return xa_be_a64_trampoline_ir_shaken(cli_main_p, True, True)

# Pure AArch64 initializer helpers (syms, bigs, quotes) without x86 codegen
# Emit startup code interning every static symbol literal via `rt_intern_buf` into its `xsym_*` global.
def xa_be_a64_init_syms_loop(symord, cmod, acc):
    if (symord is None):
        return acc
    else:
        ent = head(symord)
        sid = head(ent)
        nm = tail(ent)
        slbl = xa_obj_sym("xsym_", sid, cmod)
        nlbl = xa_obj_sym("xsymn_", sid, cmod)
        __th_1 = acc
        __th_2 = cons([sym("adr-lbl"), 0, nlbl], __th_1)
        __th_3 = xa_be_a64_emit_imm64_onto(1, al_len(nm), __th_2)
        __th_4 = cons([sym("bl"), "rt_intern_buf"], __th_3)
        __th_5 = cons([sym("adr-str-x"), 0, 16, slbl], __th_4)
        return xa_be_a64_init_syms_loop(tail(symord), cmod, __th_5)

# Emit startup code parsing every static bigint decimal literal via `rt_cstr_to_num` into its `xbig_*` global.
def xa_be_a64_init_bigs_loop(bigord, cmod, acc):
    if (bigord is None):
        return acc
    else:
        ent = head(bigord)
        bid = head(ent)
        dec = tail(ent)
        blbl = xa_obj_sym("xbig_", bid, cmod)
        nlbl = xa_obj_sym("xbign_", bid, cmod)
        __th_1 = acc
        __th_2 = cons([sym("adr-lbl"), 0, nlbl], __th_1)
        __th_3 = xa_be_a64_emit_imm64_onto(1, al_len(dec), __th_2)
        __th_4 = cons([sym("bl"), "rt_cstr_to_num"], __th_3)
        __th_5 = cons([sym("adr-str-x"), 0, 16, blbl], __th_4)
        return xa_be_a64_init_bigs_loop(tail(bigord), cmod, __th_5)

# Split a quoted list into reversed head elements and tail (stopping before `__xa_vec_lit`/`__xa_map_lit` markers).
def xa_be_a64_q_list_split(xs, acc):
    if (pairp(xs) is None):
        return cons(acc, xs)
    elif (symbolp(head(xs)) and
        (al_equal(str(head(xs)), "__xa_vec_lit") or al_equal(str(head(xs)), "__xa_map_lit"))):
        return cons(acc, xs)
    else:
        return xa_be_a64_q_list_split(tail(xs), cons(head(xs), acc))

# Return `2^64` as an f64 constant for pure-Lisp IEEE-754 exponent scaling.
def xa_be_a64_f64_two64():
    return (f64(4294967296) * f64(4294967296))

# Multiply an f64 by `2^k` in 64-bit and 1-bit steps without relying on C `libm` `ldexp`.
def xa_be_a64_f64_ldexp(x, k):
    if al_num_eq(k, 0):
        return x
    elif (k >= 64):
        return xa_be_a64_f64_ldexp((x * xa_be_a64_f64_two64()), al_wrap((k - 64)))
    elif (k >= 1):
        return xa_be_a64_f64_ldexp((x * f64(2)), al_wrap((k - 1)))
    elif (k <= -64):
        return xa_be_a64_f64_ldexp(al_div(float(x), float(xa_be_a64_f64_two64())), al_wrap((k + 64)))
    else:
        return xa_be_a64_f64_ldexp(al_div(float(x), float(f64(2))), al_wrap((k + 1)))

# Normalize a positive normal f64 into `[2^52, 2^53)` while tracking its biased IEEE-754 exponent.
def xa_be_a64_f64_scale_step(ax, e, lo, hi):
    if (ax < lo):
        return xa_be_a64_f64_scale_step((ax * f64(2)), al_wrap((e - 1)), lo, hi)
    elif (not (ax < hi)):
        return xa_be_a64_f64_scale_step(al_div(float(ax), float(f64(2))), al_wrap((e + 1)), lo, hi)
    else:
        return cons(ax, e)

# Pure-Lisp IEEE-754 binary64 serializer converting an f64 (including NaN, ±inf, -0.0, subnormals) to signed i64 bits.
def xa_be_a64_f64_to_bits(x):
    if (not al_num_eq(x, x)):
        return 9221120237041090560
    elif al_num_eq(x, f64("inf")):
        return 9218868437227405312
    elif al_num_eq(x, f64("-inf")):
        return -4503599627370496
    elif al_num_eq(x, f64(0)):
        if (al_div(float(f64(1)), float(x)) < f64(0)):
            return xa_be_a64_u64_to_i64(9223372036854775808)
        else:
            return 0
    else:
        sign = (1 if (x < f64(0)) else 0)
        ax = ((x * f64(-1)) if al_num_eq(sign, 1) else x)
        p52 = 4503599627370496
        min_norm = xa_be_a64_f64_ldexp(f64(1), -1022)
        sign_bit = (9223372036854775808 if al_num_eq(sign, 1) else 0)
        if (ax < min_norm):
            return xa_be_a64_u64_to_i64((sign_bit + f64_to_int(xa_be_a64_f64_ldexp(ax, 1074))))
        else:
            lo = f64(p52)
            hi = f64((p52 * 2))
            sc = xa_be_a64_f64_scale_step(ax, 1075, lo, hi)
            mant = f64_to_int(head(sc))
            exp = tail(sc)
            frac = (mant - p52)
            return xa_be_a64_u64_to_i64((sign_bit + ((exp * p52) + frac)))

# Continuation dispatcher for `xa-be-a64-init-qval-eval` keeping deep nested quoted datums in O(1) compiler stack.
def xa_be_a64_init_qval_cont(max_slot, cmod, acc, kstk):
    if (kstk is None):
        return [max_slot, cmod, acc]
    else:
        fr = head(kstk)
        rem = tail(kstk)
        tag = head(fr)
        if al_eq(tag, sym("qmap")):
            return xa_be_a64_init_qval_cont(max_slot, cmod, cons([sym("bl"), "rt_b_map_from_pairs"], acc), rem)
        elif al_eq(tag, sym("qvec-s")):
            rest = nth(1, fr)
            slot = nth(2, fr)
            sub_slot = nth(3, fr)
            n = nth(4, fr)
            topsl = nth(5, fr)
            a1 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, xa_be_a64_gc_slot_off(slot), 17, acc)
            if (rest is None):
                a2 = (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        cons([sym("bl"), "rt_b_vec"], __th_3)
                                )(xa_be_a64_emit_add_off_onto(1, 29, xa_be_a64_gc_slot_off(topsl), 17, __th_2))
                        )(xa_be_a64_emit_imm64_onto(0, n, __th_1))
                )(a1)
                return xa_be_a64_init_qval_cont(max_slot, cmod, a2, rem)
            else:
                return xa_be_a64_init_qval_eval(head(rest), sub_slot, max_slot, cmod, a1, cons([sym("qvec-s"), tail(rest), al_wrap((slot - 1)), sub_slot, n, topsl], rem))
        elif al_eq(tag, sym("qvec-h")):
            rest = nth(1, fr)
            i = nth(2, fr)
            voff = nth(3, fr)
            sub_slot = nth(4, fr)
            a1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            cons([sym("bl"), "rt_rem_slot"], __th_4)
                                    )(xa_be_a64_emit_add_off_onto(0, 0, al_wrap((11 + al_wrap((8 * i)))), 17, __th_3))
                            )(xa_be_a64_emit_load_off_onto(sym("x"), 0, 29, voff, 17, __th_2))
                    )(cons([sym("mov-rr"), 1, 0], __th_1))
            )(acc)
            if (rest is None):
                return xa_be_a64_init_qval_cont(max_slot, cmod, xa_be_a64_emit_load_off_onto(sym("x"), 0, 29, voff, 17, a1), rem)
            else:
                return xa_be_a64_init_qval_eval(head(rest), sub_slot, max_slot, cmod, a1, cons([sym("qvec-h"), tail(rest), al_wrap((i + 1)), voff, sub_slot], rem))
        elif al_eq(tag, sym("qlist-f")):
            rest = nth(1, fr)
            stail = nth(2, fr)
            a1 = cons([sym("bl"), "rt_b_cons"], cons([sym("movz"), 1, 7, 0], acc))
            if (rest is None):
                return xa_be_a64_init_qval_cont(max_slot, cmod, a1, rem)
            else:
                sub_slot = al_wrap((stail + 1))
                m2 = xa_be_a64_max2(max_slot, sub_slot)
                a2 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, xa_be_a64_gc_slot_off(stail), 17, a1)
                return xa_be_a64_init_qval_eval(head(rest), sub_slot, m2, cmod, a2, cons([sym("qlist-c"), tail(rest), stail, sub_slot], rem))
        elif al_eq(tag, sym("qlist-t")):
            revs = nth(1, fr)
            stail = nth(2, fr)
            sub_slot = nth(3, fr)
            a1 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, xa_be_a64_gc_slot_off(stail), 17, acc)
            if (revs is None):
                return xa_be_a64_init_qval_cont(max_slot, cmod, a1, rem)
            else:
                return xa_be_a64_init_qval_eval(head(revs), sub_slot, max_slot, cmod, a1, cons([sym("qlist-c"), tail(revs), stail, sub_slot], rem))
        else:
            rest = nth(1, fr)
            stail = nth(2, fr)
            sub_slot = nth(3, fr)
            toff = xa_be_a64_gc_slot_off(stail)
            a1 = cons([sym("bl"), "rt_b_cons"], xa_be_a64_emit_load_off_onto(sym("x"), 1, 29, toff, 17, acc))
            if (rest is None):
                return xa_be_a64_init_qval_cont(max_slot, cmod, a1, rem)
            else:
                a2 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, toff, 17, a1)
                return xa_be_a64_init_qval_eval(head(rest), sub_slot, max_slot, cmod, a2, cons([sym("qlist-c"), tail(rest), stail, sub_slot], rem))

# Explicit-stack AArch64 startup IR emitter materializing any quoted datum without recursing on the compiler stack.
def xa_be_a64_init_qval_eval(qv, next_slot, max_slot, cmod, acc, kstk):
    if (qv is None):
        return xa_be_a64_init_qval_cont(max_slot, cmod, cons([sym("movz"), 0, 7, 0], acc), kstk)
    elif f64p(qv):
        bits = xa_be_a64_f64_to_bits(qv)
        lp = xa_cmod_next_id(cmod)
        cm0 = tail(lp)
        lbl = xa_obj_sym("xba_df64_", head(lp), cm0)
        cm1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_cmod_emit_data([46, bits], __th_4))(xa_cmod_emit_data([46, 4312], __th_3))
                        )(xa_cmod_emit_data([0, lbl], __th_2))
                )(xa_cmod_emit_data([50], __th_1))
        )(cm0)
        return xa_be_a64_init_qval_cont(max_slot, cm1, cons([sym("adr-lbl-add"), 0, lbl, 5], acc), kstk)
    elif numberp(qv):
        if al_truthy(xa_be_a64_fixnum_fits(qv)):
            return xa_be_a64_init_qval_cont(max_slot, cmod, xa_be_a64_emit_imm64_onto(0, (qv * 8), acc), kstk)
        else:
            pr = xa_cmod_intern_big(number_to_string(qv), cmod)
            cm1 = tail(pr)
            lbl = xa_obj_sym("xbig_", head(pr), cm1)
            return xa_be_a64_init_qval_cont(max_slot, cm1, cons([sym("adr-ldr-x"), 0, lbl], acc), kstk)
    elif stringp(qv):
        if al_num_eq(al_len(qv), 0):
            return xa_be_a64_init_qval_cont(max_slot, cmod, cons([sym("adr-ldr-x"), 0, "rt_val_empty_str"], acc), kstk)
        else:
            pr = xa_cmod_intern_str(qv, cmod)
            cm1 = tail(pr)
            lbl = xa_obj_sym("xstr_", head(pr), cm1)
            return xa_be_a64_init_qval_cont(max_slot, cm1, cons([sym("adr-lbl-add"), 0, lbl, 2], acc), kstk)
    elif symbolp(qv):
        low = string_downcase(str(qv))
        if al_equal(low, "t"):
            return xa_be_a64_init_qval_cont(max_slot, cmod, cons([sym("adr-ldr-x"), 0, "rt_val_t"], acc), kstk)
        else:
            pr = xa_cmod_intern_sym(low, cmod)
            cm1 = tail(pr)
            lbl = xa_obj_sym("xsym_", head(pr), cm1)
            return xa_be_a64_init_qval_cont(max_slot, cm1, cons([sym("adr-ldr-x"), 0, lbl], acc), kstk)
    elif (not pairp(qv)):
        raise RuntimeError(("Unsupported A64 quoted literal: " + format_sexp(qv)))
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_vec_lit")):
        elems = tail(qv)
        n = xa_list_len(elems)
        if al_num_eq(n, 0):
            return xa_be_a64_init_qval_cont(max_slot, cmod, (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (lambda __th_3: cons([sym("bl"), "rt_b_vec"], __th_3))(cons([sym("movz"), 1, 0, 0], __th_2))
                    )(cons([sym("movz"), 0, 0, 0], __th_1))
            )(acc), kstk)
        elif (not al_truthy(xa_init_qvec_staged_p(next_slot, n))):
            voff = xa_be_a64_gc_slot_off(next_slot)
            sub_slot = al_wrap((next_slot + 1))
            m1 = xa_be_a64_max2(max_slot, sub_slot)
            a1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, voff, 17, __th_3)
                            )(cons([sym("bl"), "rt_w2p_alloc_vec_nil"], __th_2))
                    )(xa_be_a64_emit_imm64_onto(0, n, __th_1))
            )(acc)
            return xa_be_a64_init_qval_eval(head(elems), sub_slot, m1, cmod, a1, cons([sym("qvec-h"), tail(elems), 0, voff, sub_slot], kstk))
        else:
            sub_slot = al_wrap((next_slot + n))
            topsl = al_wrap((sub_slot - 1))
            m1 = xa_be_a64_max2(max_slot, sub_slot)
            return xa_be_a64_init_qval_eval(head(elems), sub_slot, m1, cmod, acc, cons([sym("qvec-s"), tail(elems), topsl, sub_slot, n, topsl], kstk))
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_map_lit")):
        return xa_be_a64_init_qval_eval(tail(qv), next_slot, max_slot, cmod, acc, cons([sym("qmap")], kstk))
    else:
        sp = xa_be_a64_q_list_split(qv, None)
        revs = head(sp)
        tail_2 = tail(sp)
        if ((tail_2 is None) and pairp(revs) and (not pairp(head(revs)))):
            return xa_be_a64_init_qval_eval(head(revs), next_slot, max_slot, cmod, acc, cons([sym("qlist-f"), tail(revs), next_slot], kstk))
        else:
            sub_slot = al_wrap((next_slot + 1))
            m0 = xa_be_a64_max2(max_slot, sub_slot)
            return xa_be_a64_init_qval_eval(tail_2, sub_slot, m0, cmod, acc, cons([sym("qlist-t"), revs, next_slot, sub_slot], kstk))

# Emit pure AArch64 startup IR materializing any quoted datum (nil, f64, fixnum/bigint, string, sym, vec, map, pair).
def xa_be_a64_init_qval(qv, next_slot, max_slot, cmod, acc):
    return xa_be_a64_init_qval_eval(qv, next_slot, max_slot, cmod, acc, None)

# Emit startup code initializing every `xq_*` quoted constant global while tracking peak GC slot depth.
def xa_be_a64_init_quotes_loop(quos, max_slot, cmod, acc):
    if (quos is None):
        return [max_slot, cmod, acc]
    else:
        ent = head(quos)
        qid = head(ent)
        qv = tail(ent)
        r0 = xa_be_a64_init_qval(qv, 0, max_slot, cmod, acc)
        m1 = nth(0, r0)
        cm1 = nth(1, r0)
        qlbl = xa_obj_sym("xq_", qid, cm1)
        __th_1 = cons([sym("adr-str-x"), 0, 16, qlbl], nth(2, r0))
        return xa_be_a64_init_quotes_loop(tail(quos), m1, cm1, __th_1)

# Synthesize module init IR under `initlbl` over emission-ordered eager quotes `rquos` (counted GC frame,
# symbol/bigint/quote init, optional sandbox guard, XAO top-split, or JIT/AOT constant freeze); callers pass
# all quotes via `xa-be-a64-init-program-ir-as` or eager-only quotes via `xa-be-a64-init-program-qs`.
def xa_be_a64_init_program_core(initlbl, allowskip, cmod, rquos, top_fn, fn_lbl_map):
    qr = xa_be_a64_init_quotes_loop(rquos, 0, cmod, None)
    nq0 = nth(0, qr)
    cmod1 = nth(1, qr)
    quocode_rev = nth(2, qr)
    nslots = xa_frame_slots_check((al_wrap((nq0 + 1)) if al_num_eq((al_wrap((1 + nq0)) % 2), 1) else nq0))
    tot_below = al_wrap((8 * al_wrap((1 + nslots))))
    sb_p = xa_cmod_sandbox_p(cmod1)
    _sb_fchk = (
        raise_err("Sandbox frame size limit exceeded")
        if (al_truthy(sb_p) and (tot_below > 32768))
        else True
    )
    symbig_rev = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_init_bigs_loop(reverse(xa_cmod_xcmbigord(cmod1)), cmod1, __th_2)
            )(xa_be_a64_init_syms_loop(reverse(xa_cmod_xcmsymord(cmod1)), cmod1, __th_1))
    )(None)
    st0 = [None, None, cmod1]
    st0a = xa_be_a64_emit([sym("lbl"), initlbl], st0)
    st0b = (
        (
            lambda st_g:
                (xa_be_a64_emit_sb_fuel(st_g) if al_truthy(sb_p) else st_g)
        )(xa_be_a64_emit_stack_guard(al_wrap((tot_below + 16)), st0a))
        if (al_truthy(sb_p) or (allowskip is None))
        else st0a
    )
    st1 = (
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
                                                            xa_be_a64_init_nil_slots_loop(0, nslots, __th_7)
                                                    )(xa_be_a64_emit([sym("movz"), 16, 7, 0], __th_6))
                                            )(xa_be_a64_emit([sym("stur-x"), 16, 29, -8], __th_5))
                                    )(xa_be_a64_emit_imm64(16, nslots, __th_4))
                            )(xa_be_a64_sub_sp(tot_below, __th_3))
                    )(xa_be_a64_emit([sym("mov-rr"), 29, 31], __th_2))
            )(xa_be_a64_emit([sym("stp-pre"), 29, 30, 31, -2], __th_1))
    )(st0b)
    st2 = [
        xa_rev_prepend(reverse(quocode_rev), xa_rev_prepend(reverse(symbig_rev), nth(0, st1))),
        None,
        nth(2, st1)
    ]
    split_xao = (
        (al_bool((sb_p is None)) and al_bool((not al_equal(initlbl, "xa_init_program"))))
        if al_truthy(allowskip)
        else None
    )
    has_top = (
        al_bool((not (xa_cmod_xcmtops(cmod1) is None))) or
        (al_bool((not (fn_lbl_map is None))) and al_bool((top_fn in fn_lbl_map)))
    )
    skip_lbl = (
        ".La_skip_top"
        if al_equal(al_len(xa_cmod_xcmobjpfx(cmod1)), 0)
        else (".La_skip_top_" + xa_cmod_xcmobjpfx(cmod1))
    )
    st4 = (
        (
            lambda st_end:
                (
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
                                                                                                            (
                                                                                                                lambda __th_12:
                                                                                                                    (
                                                                                                                        lambda __th_13:
                                                                                                                            (
                                                                                                                                lambda __th_14:
                                                                                                                                    (
                                                                                                                                        lambda __th_15:
                                                                                                                                            xa_be_a64_emit([sym("ret")], __th_15)
                                                                                                                                    )(xa_be_a64_emit([sym("ldp-post"), 29, 30, 31, 2], __th_14))
                                                                                                                            )(xa_be_a64_emit([sym("mov-rr"), 31, 29], __th_13))
                                                                                                                    )(xa_be_a64_emit([sym("lbl"), skip_lbl], __th_12))
                                                                                                            )(xa_be_a64_emit([sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)], __th_11))
                                                                                                    )(xa_be_a64_emit([sym("bcond"), "ne", skip_lbl], __th_10))
                                                                                            )(xa_be_a64_emit([sym("cmp-i"), 16, 0], __th_9))
                                                                                    )(xa_be_a64_emit([sym("ldr-x"), 16, 16, 0], __th_8))
                                                                            )(xa_be_a64_emit([sym("adr-lbl"), 16, "rt_opt_sbworker"], __th_7))
                                                                    )(xa_be_a64_emit([sym("stur-x"), 16, 29, -8], __th_6))
                                                            )(xa_be_a64_emit([sym("movz"), 16, 0, 0], __th_5))
                                                    )(xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_4))
                                            )(xa_be_a64_emit([sym("mov-rr"), 29, 31], __th_3))
                                    )(xa_be_a64_emit([sym("stp-pre"), 29, 30, 31, -2], __th_2))
                            )(xa_be_a64_emit([sym("lbl"), ("xa_top_" + xa_cmod_xcmobjpfx(cmod1))], __th_1))
                    )(st_end)
                    if al_truthy(has_top)
                    else st_end
                )
        )((
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_a64_emit([sym("ret")], __th_3)
                            )(xa_be_a64_emit([sym("ldp-post"), 29, 30, 31, 2], __th_2))
                    )(xa_be_a64_emit([sym("mov-rr"), 31, 29], __th_1))
            )(st2))
        if al_truthy(split_xao)
        else (
            lambda st2b:
                (
                    lambda st3:
                        (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        (
                                            lambda __th_3:
                                                xa_be_a64_emit([sym("ret")], __th_3)
                                        )(xa_be_a64_emit([sym("ldp-post"), 29, 30, 31, 2], __th_2))
                                )(xa_be_a64_emit([sym("mov-rr"), 31, 29], __th_1))
                        )(st3)
                )((
                        (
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
                                                                            xa_be_a64_emit([sym("lbl"), skip_lbl], __th_6)
                                                                    )(xa_be_a64_emit([sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)], __th_5))
                                                            )(xa_be_a64_emit([sym("bcond"), "ne", skip_lbl], __th_4))
                                                    )(xa_be_a64_emit([sym("cmp-i"), 16, 0], __th_3))
                                            )(xa_be_a64_emit([sym("ldr-x"), 16, 16, 0], __th_2))
                                    )(xa_be_a64_emit([sym("adr-lbl"), 16, "rt_opt_sbworker"], __th_1))
                            )(st2b)
                            if (al_truthy(allowskip) and (sb_p is None))
                            else xa_be_a64_emit([sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)], st2b)
                        )
                        if al_truthy(has_top)
                        else st2b
                    ))
        )((xa_be_a64_emit([sym("bl"), "rt_freeze_const_globals"], st2) if (al_truthy(allowskip) and (sb_p is None) and al_equal(initlbl, "xa_init_program")) else (xa_be_a64_emit([sym("bl"), "rt_w2s_jit_init_freeze"], st2) if ((allowskip is None) and (sb_p is None)) else st2)))
    )
    return cons(nth(2, st4), reverse(nth(0, st4)))

# Synthesize the standard `xa_init_program` initializer (offloading static pair quotes into the lazy global DAG).
def xa_be_a64_init_program_ir(cmod, top_fn, fn_lbl_map):
    return xa_be_a64_init_program_qs_dispatch(cmod, top_fn, fn_lbl_map)

# Map referenced builtin closure labels to their underlying runtime implementation function labels.
def xa_be_a64_collect_bclo_flbls(refs, bclo_tbl, acc):
    if (refs is None):
        return acc
    else:
        ent = bclo_tbl.get(head(refs))
        if (ent is None):
            return xa_be_a64_collect_bclo_flbls(tail(refs), bclo_tbl, acc)
        else:
            return xa_be_a64_collect_bclo_flbls(tail(refs), bclo_tbl, cons(nth(0, ent), acc))

# Deduplicate a list of builtin closure labels while preserving first-seen order.
def xa_be_a64_merge_bclos_loop(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (not (x in seen)):
            return xa_be_a64_merge_bclos_loop(tail(xs), map_put(seen, x, True), cons(x, acc))
        else:
            return xa_be_a64_merge_bclos_loop(tail(xs), seen, acc)

# Union and deduplicate two lists of referenced builtin closure labels.
def xa_be_a64_merge_bclos(a, b):
    return xa_be_a64_merge_bclos_loop(xa_append_fast(a, b), {}, None)

# Insert every `'lbl` definition from an AArch64 code/data form list into a symbol set.
def xa_be_a64_collect_lbls_into(forms, tbl):
    if (forms is None):
        return tbl
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("lbl")) and (not (nth(1, f) is None))):
            return xa_be_a64_collect_lbls_into(tail(forms), map_put(tbl, nth(1, f), True))
        else:
            return xa_be_a64_collect_lbls_into(tail(forms), tbl)

# Assemble the required runtime shaker roots for `_start`/trampolines, builtin closures, quotes/bigints, and optional JIT
# (`rt_w2p_alloc_vec_nil` and `rt_rem_slot` build a quoted vector too wide for init-frame staging in place).
def xa_be_a64_extra_roots(cmod0c, bclo_flbls, uses_jit_p):
    return xa_be_a64_extra_roots_opts(cmod0c, bclo_flbls, uses_jit_p, None)

# Remove only generic CLI roots, keeping the original order and preserving independent closure roots.
# local
def xa_be_a64_custom_cli_roots(roots, generic, acc):
    if (roots is None):
        return reverse(acc)
    else:
        root = head(roots)
        return xa_be_a64_custom_cli_roots(tail(roots), generic, (acc if al_truthy(xa_be_a64_in_list_p(root, generic)) else cons(root, acc)))

# Keep generic CLI roots for general-purpose and ACR dispatchers, not for proven custom CLI ELFs.
# local
def xa_be_a64_extra_roots_opts(cmod0c, bclo_flbls, uses_jit_p, cli_main_p):
    startup = [
        "rt_gc_run",
        "rt_intern_buf",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth",
        "rt_err_not_vec",
        "rt_fatal_str",
        "rt_b_vec",
        "rt_rem_slot",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_freeze_const_globals",
        "rt_find_export",
        "rt_b_format_sexp",
        "rt_write_cstr",
        "rt_b_string_to_number",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_b_parse_lisp",
        "rt_cli_args_list",
        "rt_b_car",
        "rt_b_cdr",
        "rt_apply_list",
        "rt_sb_stack_err",
        "rt_cli_file_arg",
        "rt_cli_aln_file_arg",
        "rt_cli_aln_manifest",
        "rt_cli_env_telemetry",
        "rt_cli_validate_flags",
        "rt_cli_run_repl",
        "rt_cli_run_comp_daemon",
        "rt_cli_emit_result",
        "rt_print_profile"
    ]
    base_roots = (
        xa_be_a64_custom_cli_roots(startup, cons("rt_b_cdr", xa_air_m4b_generic_cli_roots()), None)
        if al_truthy(cli_main_p)
        else startup
    )
    jit_roots = (
        cons(
            "rt_sandbox_worker_main",
            cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", base_roots))
        )
        if al_truthy(uses_jit_p)
        else base_roots
    )
    r0 = xa_rev_prepend(bclo_flbls, jit_roots)
    r1 = (r0 if (xa_cmod_xcmbigord(cmod0c) is None) else cons("rt_cstr_to_num", r0))
    r2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod0c), None, r1)
    return r2

# Build compact AArch64 ELF shaker roots plus exact user+init+bclo list `u-all`, returning `(roots . u-all)`.
# local
def xa_be_a64_extra_roots_compact(cmod0c, u_refs, bclo_refs0, bclo_flbls, uses_jit_p, cli_main_p):
    dd_p = al_or(
        xa_air_rt_in_list_p("rt_b_cli_args", u_refs),
        lambda: xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0)
    )
    init_q = xa_air_rt_scan_quos_roots(
        xa_cmod_xcmquos(cmod0c),
        None,
        (None if (xa_cmod_xcmbigord(cmod0c) is None) else ["rt_cstr_to_num"])
    )
    u_all = xa_append_fast(bclo_flbls, init_q)
    sb = xa_air_m4b_static_rt_roots_compact(dd_p)
    gen = cons("rt_b_string_to_number", cons("rt_b_car", cons("rt_b_cdr", xa_air_m4b_generic_cli_roots())))
    r0 = (sb if al_truthy(cli_main_p) else xa_rev_prepend(gen, sb))
    r1 = (
        cons("rt_sandbox_worker_main", cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", r0)))
        if al_truthy(uses_jit_p)
        else r0
    )
    return cons(xa_rev_prepend(u_all, r1), u_all)

# Emit minimal exit/ret/branch stubs for shaken-out JIT/CLI/alias entries referenced in `ref-m` (nil = emit all).
# local
def xa_be_a64_unused_jit_cli_stubs_live(rt_mod, ref_m):
    fns = xa_air_mod_funcs(rt_mod)
    s0 = (
        [
            [sym("lbl"), "rt_sandbox_worker_main"],
            [sym("movz"), 0, 1, 0],
            [sym("movz"), 8, 94, 0],
            [sym("svc"), 0]
        ]
        if ((xa_air_rt_find_fn(fns, "rt_sandbox_worker_main") is None) and
            ((ref_m is None) or al_truthy(xa_sb_has_p("rt_sandbox_worker_main", ref_m))))
        else None
    )
    s1 = (
        cons(
            [sym("lbl"), "rt_w2s_jit_cli_exec"],
            cons([sym("movz"), 0, 1, 0], cons([sym("movz"), 8, 94, 0], cons([sym("svc"), 0], s0)))
        )
        if ((xa_air_rt_find_fn(fns, "rt_w2s_jit_cli_exec") is None) and
            (xa_air_rt_find_fn(fns, "rt_aot_jit_cli_exec") is None) and
            ((ref_m is None) or al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", ref_m))))
        else s0
    )
    s2 = (
        cons([sym("lbl"), "rt_w2s_jit_cli_cleanup"], cons([sym("ret")], s1))
        if ((xa_air_rt_find_fn(fns, "rt_w2s_jit_cli_cleanup") is None) and
            ((ref_m is None) or al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", ref_m))))
        else s1
    )
    alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts())
    return xa_be_a64_standalone_jit_stubs_live(alts, fns, ref_m, {}, s2)

# Emit minimal exit/ret stubs for `rt_sandbox_worker_main` / `rt_w2s_jit_cli_*` when JIT was shaken out.
def xa_be_a64_unused_jit_cli_stubs(rt_mod):
    return xa_be_a64_unused_jit_cli_stubs_live(rt_mod, None)

# Collect all string relocation target labels from one AArch64 chunk relocation list `rels` into `m`.
# local
def xa_be_a64_collect_rels_lbls(rels, m):
    if (rels is None):
        return m
    else:
        lbl = nth(2, head(rels))
        return xa_be_a64_collect_rels_lbls(tail(rels), (xa_sb_put(lbl, True, m) if stringp(lbl) else m))

# Collect all string relocation target labels across packed AArch64 code chunks `chunks` into `m`.
# local
def xa_be_a64_collect_chunks_rel_lbls(chunks, m):
    if (chunks is None):
        return m
    else:
        return xa_be_a64_collect_chunks_rel_lbls(tail(chunks), xa_be_a64_collect_rels_lbls(nth(2, head(chunks)), m))

# Collect all string target labels referenced by `(addr lbl)` entries in AArch64 user data `udata` into `m`.
# local
def xa_be_a64_collect_udata_lbls(udata, m):
    if (udata is None):
        return m
    else:
        it = head(udata)
        if (pairp(it) and al_eq(head(it), sym("addr")) and stringp(nth(1, it))):
            return xa_be_a64_collect_udata_lbls(tail(udata), xa_sb_put(nth(1, it), True, m))
        else:
            return xa_be_a64_collect_udata_lbls(tail(udata), m)

# True when AArch64 runtime `.data` label `nm` must be retained for `live-lbls`.
def xa_be_a64_rt_data_keep_lbl_p(nm, live_lbls):
    return al_or(
        xa_sb_has_p(nm, live_lbls),
        lambda: al_or(
            xa_rt_bss_buffer_p(nm),
            lambda: (
                al_equal(nm, "rt_jit_symtab") or
                (al_bool((al_len(nm) >= 7)) and al_equal(al_sub(nm, 0, 7), "rt_clo_"))
            )
        )
    )

# Merge an incoming AArch64 alignment directive `it` onto `pend-align`, keeping `'align16` over `'align8`.
# local
def xa_be_a64_merge_align(pend_align, it):
    if ((not (pend_align is None)) and al_eq(head(pend_align), sym("align16"))):
        return pend_align
    else:
        return it

# Shake canonical AArch64 runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
# the GC root range (`a64_static_roots_start`/`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size`
# anchor block (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
# local
def xa_be_a64_shake_rt_data_loop(xs, live_lbls, pin, keep, pend_align, acc):
    if (xs is None):
        return reverse(acc)
    else:
        it = head(xs)
        op = (head(it) if pairp(it) else None)
        if (al_eq(op, sym("align8")) or al_eq(op, sym("align16"))):
            if (not (pin is None)):
                return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, keep, None, cons(it, acc))
            else:
                return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, keep, xa_be_a64_merge_align(pend_align, it), acc)
        elif al_eq(op, sym("lbl")):
            nm = nth(1, it)
            acc_a = (acc if (pend_align is None) else cons(pend_align, acc))
            if al_eq(pin, sym("roots")):
                if al_equal(nm, "rt_static_roots_end"):
                    return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, cons(it, acc_a))
                else:
                    return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), True, None, cons(it, acc_a))
            elif al_eq(pin, sym("semi")):
                if al_equal(nm, "rt_peer_lock"):
                    return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, True, None, cons(it, acc_a))
                else:
                    return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), True, None, cons(it, acc_a))
            elif (al_equal(nm, "a64_static_roots_start") or al_equal(nm, "rt_static_roots_start")):
                return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), True, None, cons(it, acc_a))
            elif al_equal(nm, "rt_cli_argc"):
                return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), True, None, cons(it, acc_a))
            elif al_truthy(xa_be_a64_rt_data_keep_lbl_p(nm, live_lbls)):
                return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, True, None, cons(it, acc_a))
            else:
                return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, acc)
        elif al_truthy(keep):
            return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, True, pend_align, cons(it, acc))
        else:
            return xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, None, pend_align, acc)

# Assemble AArch64 static runtime `.data` shaken directly by referenced label map `live-lbls` (full layout for JIT hosts).
# local
def xa_be_a64_rt_data_shaken(bclo_refs, jit_syms, live_lbls):
    base = xa_be_a64_rt_data_for_opts(bclo_refs, jit_syms)
    if ((not (jit_syms is None)) or (live_lbls is None)):
        return base
    else:
        return xa_be_a64_shake_rt_data_loop(base, live_lbls, None, None, None, None)

# Route original ABI entries to retained standalone alternatives when absent from `fns` and referenced in `ref-m`.
# local
def xa_be_a64_standalone_jit_stubs_live(alts, fns, ref_m, seen, acc):
    if (alts is None):
        return acc
    else:
        edge = head(alts)
        orig = head(edge)
        alt = tail(edge)
        emit_p = (
            (
                (
                    al_bool((not al_truthy(xa_air_rt_find_fn(fns, orig))))
                    if al_truthy(xa_air_rt_find_fn(fns, alt))
                    else None
                )
                if al_truthy((True if (ref_m is None) else xa_sb_has_p(orig, ref_m)))
                else None
            )
            if (not al_truthy(xa_sb_has_p(orig, seen)))
            else None
        )
        next = (cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) if al_truthy(emit_p) else acc)
        seen1 = (xa_sb_put(orig, True, seen) if al_truthy(emit_p) else seen)
        return xa_be_a64_standalone_jit_stubs_live(tail(alts), fns, ref_m, seen1, next)

# Gather all string symbol definitions across a list of packed code chunks.
def xa_be_a64_collect_chunks_lbls(chunks, tbl):
    if (chunks is None):
        return tbl
    else:
        return xa_be_a64_collect_chunks_lbls(tail(chunks), xa_air_opt_sb_add_ps(nth(3, head(chunks)), tbl))

# Route original ABI entries to retained standalone alternatives using O(1) membership map `names-m` and `ref-m`.
# local
def xa_be_a64_standalone_jit_stubs_live_m(alts, names_m, ref_m, seen, acc):
    if (alts is None):
        return acc
    else:
        edge = head(alts)
        orig = head(edge)
        alt = tail(edge)
        emit_p = (
            (
                (
                    al_bool((not al_truthy(xa_sb_has_p(orig, names_m))))
                    if al_truthy(xa_sb_has_p(alt, names_m))
                    else None
                )
                if al_truthy((True if (ref_m is None) else xa_sb_has_p(orig, ref_m)))
                else None
            )
            if (not al_truthy(xa_sb_has_p(orig, seen)))
            else None
        )
        next = (cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) if al_truthy(emit_p) else acc)
        seen1 = (xa_sb_put(orig, True, seen) if al_truthy(emit_p) else seen)
        return xa_be_a64_standalone_jit_stubs_live_m(tail(alts), names_m, ref_m, seen1, next)

# Unused JIT CLI stubs and standalone forwarding stubs from O(1) kept-routine map `names-m`, filtered by `ref-m`.
# local
def xa_be_a64_unused_jit_cli_stubs_live_m(names_m, ref_m):
    s0 = (
        [
            [sym("lbl"), "rt_sandbox_worker_main"],
            [sym("movz"), 0, 1, 0],
            [sym("movz"), 8, 94, 0],
            [sym("svc"), 0]
        ]
        if ((not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", names_m))) and
            ((ref_m is None) or al_truthy(xa_sb_has_p("rt_sandbox_worker_main", ref_m))))
        else None
    )
    s1 = (
        cons(
            [sym("lbl"), "rt_w2s_jit_cli_exec"],
            cons([sym("movz"), 0, 1, 0], cons([sym("movz"), 8, 94, 0], cons([sym("svc"), 0], s0)))
        )
        if ((not al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", names_m))) and
            (not al_truthy(xa_sb_has_p("rt_aot_jit_cli_exec", names_m))) and
            ((ref_m is None) or al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", ref_m))))
        else s0
    )
    s2 = (
        cons([sym("lbl"), "rt_w2s_jit_cli_cleanup"], cons([sym("ret")], s1))
        if ((not al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", names_m))) and
            ((ref_m is None) or al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", ref_m))))
        else s1
    )
    alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts())
    return xa_be_a64_standalone_jit_stubs_live_m(alts, names_m, ref_m, {}, s2)

# Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
def xa_be_a64_add_bclo_flbls(bclo_refs, bclo_tbl, m):
    if (bclo_refs is None):
        return m
    else:
        ent = xa_sb_get_val(head(bclo_refs), bclo_tbl)
        return xa_be_a64_add_bclo_flbls(tail(bclo_refs), bclo_tbl, (xa_sb_put(head(ent), True, m) if pairp(ent) else m))

# Compile the shaken runtime, synthesize `xa_init_program` and JIT symtab, and link user+runtime+top chunks into ELF64.
def xa_be_a64_finish_elf_from_user_opts(u_chunks, top_chunks, cmod0c, uses_jit_p, bclo_refs0, rt_pr, top_fn, fn_lbl_map0):
    bclo_tbl = xa_air_rt_bclo_table()
    raw_p = (pairp(rt_pr) and (pairp(tail(rt_pr)) and pairp(tail(tail(rt_pr)))))
    rt_mod = (None if al_truthy(raw_p) else head(rt_pr))
    rt_fn_lbl_map = (nth(3, rt_pr) if al_truthy(raw_p) else tail(rt_pr))
    rt_mod_data = (head(rt_pr) if al_truthy(raw_p) else xa_air_mod_data(rt_mod))
    rt_dm = xa_be_x64_build_data_map_loop(rt_mod_data, {})
    cmod0p = xa_air_preintern_data_loop(rt_mod_data, cmod0c)
    rt_res = (
        xa_be_a64_compile_full_rt_packed(nth(1, rt_pr), nth(2, rt_pr), rt_fn_lbl_map, rt_dm, cmod0p)
        if al_truthy(raw_p)
        else xa_be_a64_compile_mod_packed_par(xa_air_mod_funcs(rt_mod), rt_fn_lbl_map, rt_dm, cmod0p, None, None)
    )
    rt_pl = (raise_err(tail(rt_res)) if al_truthy(xa_air_err_p(rt_res)) else tail(rt_res))
    rt_chunks = nth(0, rt_pl)
    cmod1 = xa_be_a64_cmod_reset_code(nth(1, rt_pl))
    ipr = xa_be_a64_init_program_ir(cmod1, top_fn, fn_lbl_map0)
    modf = head(ipr)
    init_ir = tail(ipr)
    udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data_pooled(modf), None)
    rt_names_m = (
        xa_air_rt_rform_names_map(nth(1, rt_pr), {})
        if ((not al_truthy(uses_jit_p)) and al_truthy(raw_p))
        else None
    )
    cli_main_p = (xa_air_m4b_main_export_p(cmod0c) if (not al_truthy(uses_jit_p)) else None)
    rt_refs0 = (
        None
        if al_truthy(uses_jit_p)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_collect_udata_lbls(udata, __th_4)
                                )(xa_obj_a64_collect_ref_lbls(init_ir, __th_3))
                        )(xa_be_a64_collect_chunks_rel_lbls(rt_chunks, __th_2))
                )(xa_be_a64_collect_chunks_rel_lbls(top_chunks, __th_1))
        )(xa_be_a64_collect_chunks_rel_lbls(u_chunks, {}))
    )
    bclo_refs_f = (map_keys(bclo_tbl) if al_truthy(uses_jit_p) else (xa_be_a64_merge_bclos(bclo_refs0, xa_be_a64_merge_bclos(xa_air_l_cwh_only_dm(map_keys(rt_refs0), bclo_tbl, None), xa_air_rt_bclo_refs_from_fn_lists(None, rt_mod_data, modf, bclo_tbl))) if al_truthy(raw_p) else xa_be_a64_merge_bclos(xa_be_a64_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c)), xa_air_rt_collect_bclo_refs(None, modf))))
    rt_refs = (None if al_truthy(uses_jit_p) else xa_be_a64_add_bclo_flbls(bclo_refs_f, bclo_tbl, rt_refs0))
    shani_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_sha256_blocks_shani", rt_refs))
    crc32c_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_crc32c_hw", rt_refs))
    gc_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(
            xa_sb_has_p("rt_gc_entry", rt_refs),
            lambda: (
                xa_sb_has_p("rt_gc_run", rt_names_m)
                if al_truthy(raw_p)
                else al_bool((not (xa_air_rt_find_fn(xa_air_mod_funcs(rt_mod), "rt_gc_run") is None)))
            )
        )
    )
    try_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(xa_sb_has_p("rt_b_xa_try", rt_refs), lambda: xa_sb_has_p("rt_try_catch", rt_refs))
    )
    catch_p = (
        al_or(
            xa_sb_has_p("rt_catch_barrier", rt_refs),
            lambda: al_or(xa_sb_has_p("rt_unwind_return", rt_refs), lambda: xa_sb_has_p("rt_bad_ret", rt_refs))
        )
        if (not al_truthy(try_p))
        else None
    )
    clone_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_clone_thread", rt_refs))
    sblj_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else (
            try_p
            if al_truthy(try_p)
            else al_or(
                xa_sb_has_p("rt_sb_longjmp", rt_refs),
                lambda: xa_sb_has_p("rt_jit_invoke_tramp", rt_refs)
            )
        )
    )
    tguard_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(xa_sb_has_p("rt_tail_guard", rt_refs), lambda: xa_sb_has_p("rt_tail_guard_chk", rt_refs))
    )
    cvec_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_call_clo_vec", rt_refs))
    dd_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(
            (
                xa_sb_has_p("rt_b_cli_args", rt_names_m)
                if al_truthy(raw_p)
                else al_bool((not (xa_air_rt_find_fn(xa_air_mod_funcs(rt_mod), "rt_b_cli_args") is None)))
            ),
            lambda: xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs_f)
        )
    )
    tramp_only = xa_be_a64_trampoline_ir_shaken_ext(cli_main_p, dd_p, gc_p, try_p, catch_p, clone_p, sblj_p, uses_jit_p, tguard_p, cvec_p, shani_p, crc32c_p)
    stub_refs = (None if al_truthy(uses_jit_p) else xa_obj_a64_collect_ref_lbls(tramp_only, rt_refs))
    jit_stubs = (None if al_truthy(uses_jit_p) else (xa_be_a64_unused_jit_cli_stubs_live_m(rt_names_m, stub_refs) if al_truthy(raw_p) else xa_be_a64_unused_jit_cli_stubs_live(rt_mod, stub_refs)))
    pfx_ir = xa_append_fast(tramp_only, jit_stubs)
    pfx_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(pfx_ir, 0, xa_be_a64_stream_new(0, None)))
    init_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(init_ir, 0, xa_be_a64_stream_new(0, None)))
    jit_syms = (
        (
            lambda rt_data0:
                (
                    lambda def_lbls:
                        xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_fn_lbl_map), def_lbls, None)
                )((
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            xa_be_a64_collect_lbls_into(rt_data0, __th_3)
                                    )(xa_be_a64_collect_chunks_lbls(rt_chunks, __th_2))
                            )(xa_air_opt_sb_add_ps(nth(3, pfx_chunk), __th_1))
                    )(map_put({}, "xa_bss_base", True)))
        )(xa_be_a64_rt_data_for_opts(bclo_refs_f, None))
        if al_truthy(uses_jit_p)
        else None
    )
    code_chunks = cons(pfx_chunk, xa_append_fast(rt_chunks, xa_append_fast(u_chunks, cons(init_chunk, top_chunks))))
    live_lbls = (
        None
        if al_truthy(uses_jit_p)
        else xa_be_a64_collect_chunks_rel_lbls([pfx_chunk, init_chunk], rt_refs)
    )
    rt_data = xa_be_a64_rt_data_shaken(bclo_refs_f, jit_syms, live_lbls)
    jit_note_p = (
        xa_str_in_list_p("xa-jit-compile", xa_export_names_for(modf))
        if al_truthy(uses_jit_p)
        else None
    )
    return xa_dwarf_a64_link(modf, code_chunks, rt_data, udata, jit_note_p)

# Merge the top-init fused worker result into the main AArch64 fused payload while keeping its code chunks separate.
def xa_be_a64_merge_top_fused(top_res, mpl, new_id):
    if (top_res is None):
        return [None, nth(1, mpl), nth(2, mpl), nth(3, mpl), nth(4, mpl)]
    elif al_truthy(xa_air_err_p(top_res)):
        raise RuntimeError(tail(top_res))
    else:
        cmod = nth(1, mpl)
        m2 = xa_be_a64_par_merge_fused_res(
            [top_res],
            0,
            1,
            cmod,
            new_id,
            None,
            reverse(nth(2, mpl)),
            nth(3, mpl),
            nth(4, mpl),
            xa_cmod_xcmsyms(cmod),
            xa_cmod_xcmsymord(cmod),
            xa_cmod_xcmstrs(cmod),
            xa_cmod_xcmstrord(cmod),
            xa_cmod_xcmbigs(cmod),
            xa_cmod_xcmbigord(cmod),
            xa_cmod_xcmquos(cmod),
            xa_cmod_xcmdata(cmod)
        )
        if al_truthy(xa_air_err_p(m2)):
            raise RuntimeError(tail(m2))
        else:
            return tail(m2)

# Select the full raw runtime for JIT, or compactly shake with full module/export/profile context,
# returning raw `(rt-data rforms sigs lbl-map)` so workers lower and compile in one fused parallel wave.
# local
def xa_be_a64_elf_rt_plan_ext(uses_jit_p, refs, u_all, roots, bclo_refs, cmod, cli_main_p, daemon_p):
    if al_truthy(uses_jit_p):
        return xa_air_rt_full_raw_and_lbl_map_for("aarch64")
    else:
        extra_roots = (
            roots
            if al_truthy(cli_main_p)
            else xa_air_m4b_unbacked_jit_roots(refs, bclo_refs, roots, True)
        )
        all_zero_p = (xa_air_m4b_exports_all_zero_p(cmod) if (not al_truthy(cli_main_p)) else None)
        has_repl_p = (xa_air_m4b_exports_has_repl_step_p(cmod) if (not al_truthy(cli_main_p)) else None)
        alts = xa_air_rt_compact_elf_alts_ext(
            refs,
            u_all,
            extra_roots,
            daemon_p,
            cmod,
            cli_main_p,
            all_zero_p,
            has_repl_p
        )
        link_mode = cons(sym("compact"), alts)
        raw = xa_air_rt_shaken_raw_from_refs_opts("aarch64", refs, extra_roots, link_mode, None)
        names = xa_air_rt_rform_names_map(nth(1, raw), {})
        if (al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", names)) and
            (not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", names)))):
            return xa_air_rt_shaken_raw_from_refs_opts(
                "aarch64",
                refs,
                cons("rt_sandbox_worker_main", extra_roots),
                link_mode,
                None
            )
        else:
            return raw

# End-to-end Linux AArch64 static ELF64 compiler from Alien AST forms (fused parallel pipeline for >=64 defs)
# honoring `--profile` (per-function fids, no inlining), `--check-contracts`, and `--trace`.
# !caps: (!jit !io !try)
def xa_be_a64_build_elf_from_air_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn):
    return xa_be_a64_build_elf_from_cmod(xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, True),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    ), prof)

# Compile the prepared module `cmod` (profiling with `prof`) into a Linux AArch64 static ELF64 image, through the
# fused parallel pipeline for >=64 definitions.
# !caps: (!jit !io !try)
def xa_be_a64_build_elf_from_cmod(cmod, prof):
    return xa_be_a64_build_elf_from_cmod_tgt(xa_be_a64_cmod_with_tgt(cmod), prof)

# `cmod` naming the AArch64 Linux target when its options name none, so target checks made while lowering (such as
# the raw `f64` argument register budget of xa-air-l-rcc-fp-cap) see the ISA being compiled.
def xa_be_a64_cmod_with_tgt(cmod):
    mo = xa_cmod_mt_opts(cmod)
    if (pairp(mo) and (not (nth(0, mo) is None))):
        return cmod
    else:
        return xa_cmod_set_cflags(
            cmod,
            xa_cflags_with_mt(
                xa_cmod_cflags(cmod),
                cons(xa_tgt_lookup("aarch64-linux"), (tail(mo) if pairp(mo) else [None, None, "", 0, 0]))
            )
        )

# Worker of `xa-be-a64-build-elf-from-cmod` on a module that names its target.
# !caps: (!jit !io !try)
def xa_be_a64_build_elf_from_cmod_tgt(cmod0, prof):
    verify_ir = xa_cli_verify_ir_p()
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))))
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    sb = xa_cmod_sandbox_p(cmod0)
    bclo_tbl = xa_air_rt_bclo_table()
    if ((not al_eq(prof, sym("o0"))) and
        (verify_ir is None) and
        (sb is None) and
        (n_f0 >= 64) and
        (xa_air_wproof_module_proposals_p(cmod0) is None)):
        sr = xa_air_l_scan_cmod(cmod0, top_fn, None)
        if al_truthy(xa_air_err_p(sr)):
            raise RuntimeError(tail(sr))
        else:
            fn_lbl_mapp = xa_air_add_scan_def_lbls(sr, fn_lbl_map0)
            fn_sigs = nth(0, tail(sr))
            d_sp = xa_air_split_top_defs(nth(1, tail(sr)), top_fn, None, None)
            defs = head(d_sp)
            top_defs = tail(d_sp)
            n_defs = xa_list_len(defs)
            nworkers = (8 if (n_f0 >= 160) else 4)
            qd = al_div(n_defs, nworkers)
            rd = (n_defs % nworkers)
            cmodp = xa_par_preintern_loop(
                xa_cmod_xcmtops(cmod0),
                xa_par_preintern_defuns(xa_cmod_xcmfunord(cmod0), cmod0)
            )
            cmodw = xa_be_a64_cmod_chunk_init(cmodp, 0)
            id0 = xa_cmod_xcmid(cmodp)
            sv_m = xa_be_a64_compute_ast_sv_lbls(defs, fn_sigs, fn_lbl_mapp)
            tasks = xa_be_a64_split_fused_chunks_loop(
                defs,
                0,
                nworkers,
                qd,
                rd,
                id0,
                cmodw,
                fn_sigs,
                fn_lbl_mapp,
                top_fn,
                prof,
                sv_m,
                None
            )
            res_vec = pmap_vec(xa_be_a64_par_fused_chunk, tasks)
            top_res = (
                None
                if (top_defs is None)
                else xa_be_a64_par_fused_chunk(
                    [
                        nworkers,
                        (id0 + ((nworkers + 1) * 10000000)),
                        ((nworkers + 1) * 1000000),
                        top_defs,
                        cmodw,
                        fn_sigs,
                        fn_lbl_mapp,
                        top_fn,
                        prof,
                        sv_m
                    ]
                )
            )
            new_id = (id0 + ((nworkers + 2) * 10000000))
            mres = xa_be_a64_par_merge_fused_res(
                res_vec,
                0,
                nworkers,
                cmodp,
                new_id,
                None,
                None,
                None,
                None,
                xa_cmod_xcmsyms(cmodp),
                xa_cmod_xcmsymord(cmodp),
                xa_cmod_xcmstrs(cmodp),
                xa_cmod_xcmstrord(cmodp),
                xa_cmod_xcmbigs(cmodp),
                xa_cmod_xcmbigord(cmodp),
                xa_cmod_xcmquos(cmodp),
                xa_cmod_xcmdata(cmodp)
            )
            mpl0 = (raise_err(tail(mres)) if al_truthy(xa_air_err_p(mres)) else tail(mres))
            mpl = xa_be_a64_merge_top_fused(top_res, mpl0, new_id)
            u_chunks = nth(0, mpl0)
            top_chunks = nth(0, mpl)
            cmod0c = nth(1, mpl)
            u_refs = nth(2, mpl)
            bclo_refs0 = nth(3, mpl)
            uses_jit_p = nth(4, mpl)
            bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None)
            cli_main_p = xa_air_m4b_main_export_p(cmod0c)
            er_pr = xa_be_a64_extra_roots_compact(cmod0c, u_refs, bclo_refs0, bclo_flbls, uses_jit_p, cli_main_p)
            rt_pr = xa_be_a64_elf_rt_plan_ext(uses_jit_p, u_refs, tail(er_pr), head(er_pr), bclo_refs0, cmod0c, cli_main_p, xa_air_m4b_daemon_export_p(cmod0c))
            return xa_be_a64_finish_elf_from_user_opts(u_chunks, top_chunks, cmod0c, uses_jit_p, bclo_refs0, rt_pr, top_fn, fn_lbl_mapp)
    else:
        lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None])
        hmod0 = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
        hmod = xa_obj_add_fn_attr_mod(hmod0, "tgt-a64")
        mod_data = xa_air_mod_data(hmod)
        data_map = xa_be_x64_build_data_map_loop(mod_data, {})
        o0_p = al_eq(prof, sym("o0"))
        prof_real = (None if al_truthy(o0_p) else prof)
        no_inl = (
            o0_p
            if al_truthy(o0_p)
            else (al_bool((not (prof_real is None))) or al_bool((not (xa_cmod_trace_fn(cmod0) is None))))
        )
        lmod = xa_air_opt_compile_hmod_opts(o0_p, hmod, no_inl)
        _verify = (xa_air_m4b_verify_user(lmod) if al_truthy(verify_ir) else True)
        lfuncs0 = xa_air_mod_funcs(lmod)
        fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, 0)
        lam_dacc = xa_air_emit_lam_clos_loop(
            lfuncs0,
            fn_lbl_map,
            top_fn,
            xa_cmod_xcmfuns(cmod0),
            xa_cmod_xcmdata(cmod0)
        )
        cmod0b = xa_be_a64_cmod_set_data(cmod0, lam_dacc)
        cmod0p = xa_air_preintern_data_loop(mod_data, cmod0b)
        lfuncs = (
            lfuncs0
            if (prof_real is None)
            else xa_air_attach_prof_fids_loop(lfuncs0, xa_cmod_xcmfuns(cmod0p), top_fn, None)
        )
        f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0p), None, None)
        u_nhr = xa_be_a64_user_nhr_fns(head(f_sp), cmod0p)
        u_res = xa_be_a64_compile_mod_packed_par_nhr(
            head(f_sp),
            fn_lbl_map,
            data_map,
            cmod0p,
            None,
            verify_ir,
            u_nhr
        )
        u_pl = (raise_err(tail(u_res)) if al_truthy(xa_air_err_p(u_res)) else tail(u_res))
        u_chunks = nth(0, u_pl)
        cmod0c1 = nth(1, u_pl)
        t_res = (
            xa_air_ok([None, cmod0c1])
            if (tail(f_sp) is None)
            else xa_be_a64_compile_mod_packed_par_nhr(
                tail(f_sp),
                fn_lbl_map,
                data_map,
                cmod0c1,
                None,
                verify_ir,
                u_nhr
            )
        )
        t_pl = (raise_err(tail(t_res)) if al_truthy(xa_air_err_p(t_res)) else tail(t_res))
        top_chunks = nth(0, t_pl)
        cmod0c = nth(1, t_pl)
        bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod, cmod0c)
        refs = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None)
        uses_jit_p = al_or(
            xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
            lambda: al_or(
                xa_air_m4b_any_full_runtime_ref_p(refs),
                lambda: xa_air_m4b_any_full_runtime_ref_p(bclo_refs0)
            )
        )
        bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None)
        cli_main_p = xa_air_m4b_main_export_p(cmod0c)
        er_pr = xa_be_a64_extra_roots_compact(cmod0c, refs, bclo_refs0, bclo_flbls, uses_jit_p, cli_main_p)
        rt_pr = xa_be_a64_elf_rt_plan_ext(uses_jit_p, refs, tail(er_pr), head(er_pr), bclo_refs0, cmod0c, cli_main_p, xa_air_m4b_daemon_export_p(cmod0c))
        return xa_be_a64_finish_elf_from_user_opts(u_chunks, top_chunks, cmod0c, uses_jit_p, bclo_refs0, rt_pr, top_fn, fn_lbl_map)

# Default-option AArch64 AIR ELF64 build (no profiling, contracts, or tracing).
# !caps: (!jit !io !try)
def xa_be_a64_build_elf_from_air(forms, caps_str, shk, pure, o2):
    return xa_be_a64_build_elf_from_air_opts(forms, caps_str, shk, None, pure, o2, None, None)

# Compile Alien AST forms to a packed Linux AArch64 ELF64 image with default full-caps, shaken, pure settings.
# !caps: (!jit !io !try)
def xa_be_a64_compile_elf_packed(forms):
    return xa_be_a64_build_elf_from_air(forms, "all", True, True, None)

# Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed Linux AArch64 ELF64 binary with the host actor
# stash ops (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
# !caps: (!jit !io !try)
def xa_be_a64_compile_elf_eval(forms):
    tc_mode = (True if al_truthy(xa_cli_no_typecheck_p()) else (sym("strict") if al_truthy(xa_cli_strict_types_p()) else None))
    return xa_be_a64_build_elf_from_cmod(xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_air_prep_cmod_core(
                forms,
                "all",
                True,
                None,
                True,
                None,
                None,
                None,
                True,
                tc_mode,
                None,
                True,
                None
            ),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    ), None)

# Look up an external host runtime symbol address in `ext-tbl`, erroring if unresolved.
def xa_be_a64_jit_lookup_ext(sym_2, ext_tbl):
    hit = ext_tbl.get(sym_2)
    if (hit is None):
        raise RuntimeError(("Unknown AArch64 JIT symbol: " + str(sym_2)))
    else:
        return hit

# Emit a fixed `movz`/`movk` sequence materializing a 48/64-bit absolute host address into `rd`.
def xa_be_a64_jit_emit_mov64_onto(rd, addr, acc):
    w0 = (addr & 65535)
    w1 = ((addr >> 16) & 65535)
    w2 = ((addr >> 32) & 65535)
    w3 = ((addr >> 48) & 65535)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: cons([sym("movk"), rd, w2, 2], __th_3))(cons([sym("movk"), rd, w1, 1], __th_2))
            )(cons([sym("movz"), rd, w0, 0], __th_1))
    )(acc)
    if al_num_eq(w3, 0):
        return a1
    else:
        return cons([sym("movk"), rd, w3, 3], a1)

# Deduplicate and append a `movz/movk x16, #addr; br x16` trampoline veneer for out-of-range JIT calls/branches.
def xa_be_a64_jit_add_veneer(sym_2, ext_tbl, next_id, ven_map, ven_rev):
    hit = ven_map.get(sym_2)
    if (not (hit is None)):
        return [hit, next_id, ven_map, ven_rev]
    else:
        addr = xa_be_a64_jit_lookup_ext(sym_2, ext_tbl)
        vlbl = (".Ljit_ven_" + str(next_id))
        vforms = xa_be_a64_jit_emit_mov64_onto(16, addr, [[sym("lbl"), vlbl]])
        vforms2 = cons([sym("br"), 16], vforms)
        return [vlbl, al_wrap((next_id + 1)), map_put(ven_map, sym_2, vlbl), xa_append_fast(vforms2, ven_rev)]

# Rewrite external branches in JIT code to target local veneers and external `adr-lbl` to absolute 64-bit loads.
def xa_be_a64_jit_rewrite_code(forms, local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc):
    if (forms is None):
        return xa_append_fast(reverse(acc), reverse(ven_rev))
    else:
        ins = head(forms)
        op = head(ins)
        if ((al_eq(op, sym("bl")) or al_eq(op, sym("b"))) and (not (nth(1, ins) in local_lbls))):
            vr = xa_be_a64_jit_add_veneer(nth(1, ins), ext_tbl, next_id, ven_map, ven_rev)
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, nth(1, vr), nth(2, vr), nth(3, vr), cons([op, nth(0, vr)], acc))
        elif ((al_eq(op, sym("bcond")) or
                al_eq(op, sym("bcond-far")) or
                al_eq(op, sym("cbz")) or
                al_eq(op, sym("cbnz")) or
                al_eq(op, sym("cbz-far")) or
                al_eq(op, sym("cbnz-far"))) and
            (not (nth(2, ins) in local_lbls))):
            vr = xa_be_a64_jit_add_veneer(nth(2, ins), ext_tbl, next_id, ven_map, ven_rev)
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, nth(1, vr), nth(2, vr), nth(3, vr), cons([op, nth(1, ins), nth(0, vr)], acc))
        elif ((al_eq(op, sym("tbz")) or
                al_eq(op, sym("tbnz")) or
                al_eq(op, sym("tbz-far")) or
                al_eq(op, sym("tbnz-far"))) and
            (not (nth(3, ins) in local_lbls))):
            vr = xa_be_a64_jit_add_veneer(nth(3, ins), ext_tbl, next_id, ven_map, ven_rev)
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, nth(1, vr), nth(2, vr), nth(3, vr), cons([op, nth(1, ins), nth(2, ins), nth(0, vr)], acc))
        elif (al_eq(op, sym("adr-lbl")) and (not (nth(2, ins) in local_lbls))):
            addr = xa_be_a64_jit_lookup_ext(nth(2, ins), ext_tbl)
            acc1 = xa_be_a64_jit_emit_mov64_onto(nth(1, ins), addr, acc)
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        elif (al_eq(op, sym("adr-lbl-add")) and (not (nth(2, ins) in local_lbls))):
            addr = (xa_be_a64_jit_lookup_ext(nth(2, ins), ext_tbl) + nth(3, ins))
            acc1 = xa_be_a64_jit_emit_mov64_onto(nth(1, ins), addr, acc)
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        elif (al_eq(op, sym("adr-ldr-x")) and (not (nth(2, ins) in local_lbls))):
            rt = nth(1, ins)
            addr = xa_be_a64_jit_lookup_ext(nth(2, ins), ext_tbl)
            acc1 = cons([sym("ldr-x"), rt, rt, 0], xa_be_a64_jit_emit_mov64_onto(rt, addr, acc))
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        elif (al_eq(op, sym("adr-str-x")) and (not (nth(3, ins) in local_lbls))):
            rt = nth(1, ins)
            rd = nth(2, ins)
            addr = xa_be_a64_jit_lookup_ext(nth(3, ins), ext_tbl)
            acc1 = cons([sym("str-x"), rt, rd, 0], xa_be_a64_jit_emit_mov64_onto(rd, addr, acc))
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        else:
            return xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, cons(ins, acc))

# Resolve external `addr`/`u64-lbl` relocations in JIT data forms to absolute `u64` host addresses.
def xa_be_a64_jit_rewrite_data(forms, local_lbls, ext_tbl, acc):
    if (forms is None):
        return reverse(acc)
    else:
        form = head(forms)
        op = head(form)
        if ((al_eq(op, sym("addr")) or al_eq(op, sym("u64-lbl"))) and (not (nth(1, form) in local_lbls))):
            addr = xa_be_a64_jit_lookup_ext(nth(1, form), ext_tbl)
            addend = (nth(2, form) if (xa_list_len(form) >= 3) else 0)
            return xa_be_a64_jit_rewrite_data(tail(forms), local_lbls, ext_tbl, cons([sym("u64"), (addr + addend)], acc))
        else:
            return xa_be_a64_jit_rewrite_data(tail(forms), local_lbls, ext_tbl, cons(form, acc))

# Assemble and relocate AArch64 code and data into an in-process W^X JIT image at `jitvbase`
# (64KiB-aligned RX code + RW data, returning entry/export/global addresses and packed bytes).
def xa_be_a64_emit_jit(code_forms, data_forms, ext_tbl, jitvbase):
    local_lbls = xa_be_a64_collect_lbls_into(data_forms, xa_be_a64_collect_lbls_into(code_forms, {}))
    code_forms2 = xa_be_a64_jit_rewrite_code(code_forms, local_lbls, ext_tbl, 0, {}, None, None)
    data_forms2 = xa_be_a64_jit_rewrite_data(data_forms, local_lbls, ext_tbl, None)
    cinfo = xa_be_a64_layout_code_fixpoint(code_forms2, 0, jitvbase)
    codeend = nth(0, cinfo)
    tbl1 = nth(1, cinfo)
    wcode = nth(2, cinfo)
    dataoff = xa_be_a64_align_up(codeend, 65536)
    datavaddr = (jitvbase + dataoff)
    dlay = xa_be_a64_layout_loop(data_forms2, 0, datavaddr, None, tbl1)
    datasz = head(dlay)
    tbl2 = tail(dlay)
    initaddr = xa_be_a64_lookup_lbl("xa_init_program", tbl2, True)
    expaddr = xa_be_a64_lookup_lbl("xa_exports_table", tbl2, None)
    gsaddr = xa_be_a64_lookup_lbl("xa_user_globals_start", tbl2, None)
    geaddr = xa_be_a64_lookup_lbl("xa_user_globals_end", tbl2, None)
    r1 = xa_be_a64_encode_loop(wcode, 0, jitvbase, tbl2, None)
    padlen = (dataoff - codeend)
    r2 = xa_push_zeros_raw(padlen, r1)
    r3 = xa_be_a64_encode_loop_ex(data_forms2, 0, datavaddr, tbl2, None, r2)
    chunks = reverse(r3)
    totbytes = (dataoff + datasz)
    return [totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks]

# `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
# and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
def xa_be_a64_data_quote(kind, lbl, payload, cm):
    if (al_equal(kind, "vec") or
        (al_equal(kind, "f64") and
            f64p(payload) and
            (xa_be_x64_float_special_bits(f64_to_str(payload)) is None))):
        hit = xa_cmod_quote_lbl_get(lbl, payload, cm)
        if (hit is None):
            return xa_cmod_add_quote_lbl(lbl, payload, xa_be_a64_norm_qval(payload), cm)
        else:
            return cons(hit, cm)
    else:
        return xa_cmod_add_quote(xa_be_a64_norm_qval(payload), cm)

# Lower a prepared `cmod` through AIR to AArch64 IR and emit a relocated in-process W^X JIT image.
def xa_be_a64_compile_jit_from_cmod(cmod0, symalist, jitvbase):
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["jit", True, None])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    mod_data = xa_air_mod_data(hmod)
    data_map = xa_be_x64_build_data_map_loop(mod_data, {})
    sb = xa_cmod_sandbox_p(cmod0)
    lmod = (xa_air_opt_verify_hmod(True, hmod) if al_truthy(sb) else xa_air_opt_compile_hmod(None, hmod))
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
    lam_dacc = xa_air_emit_lam_clos_loop(
        lfuncs,
        fn_lbl_map,
        top_fn,
        xa_cmod_xcmfuns(cmod0),
        xa_cmod_xcmdata(cmod0)
    )
    cmod0b = xa_be_a64_cmod_set_data(cmod0, lam_dacc)
    f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None)
    u_res = (
        xa_be_a64_compile_mod_loop_opts(head(f_sp), fn_lbl_map, data_map, cmod0b, None, True, None)
        if al_truthy(sb)
        else xa_be_a64_compile_mod_par(head(f_sp), fn_lbl_map, data_map, cmod0b, None, None)
    )
    u_pl = (raise_err(tail(u_res)) if al_truthy(xa_air_err_p(u_res)) else tail(u_res))
    u_irs = nth(0, u_pl)
    cmod0c1 = xa_be_a64_cmod_reset_code(nth(1, u_pl))
    t_res = (xa_air_ok([None, cmod0c1]) if (tail(f_sp) is None) else (xa_be_a64_compile_mod_loop_opts(tail(f_sp), fn_lbl_map, data_map, cmod0c1, None, True, None) if al_truthy(sb) else xa_be_a64_compile_mod_par(tail(f_sp), fn_lbl_map, data_map, cmod0c1, None, None)))
    t_pl = (raise_err(tail(t_res)) if al_truthy(xa_air_err_p(t_res)) else tail(t_res))
    top_irs = nth(0, t_pl)
    cmod0c = xa_be_a64_cmod_reset_code(nth(1, t_pl))
    ipr = xa_be_a64_init_program_ir_as("xa_init_program", None, cmod0c, top_fn, fn_lbl_map)
    modf = head(ipr)
    init_ir = tail(ipr)
    code_forms = reverse(xa_air_rt_pal_concat_rev(top_irs, xa_rev_prepend(init_ir, xa_air_rt_pal_concat_rev(u_irs, None))))
    udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(modf), None)
    ext_tbl = xa_o2_fwd_alist_to_map(symalist, {})
    return xa_be_a64_emit_jit(code_forms, udata, ext_tbl, jitvbase)

# Compile raw Alien AST forms (with macro/std expansion and type inference) into an in-process AArch64 JIT image.
# The scan takes the already expanded forms as is, like the x86-64 JIT (no second macro expansion).
# !caps: (!jit !io !try)
def xa_be_a64_compile_jit(forms, symalist, jitvbase):
    upm = xa_expand_user_macros_pm(forms, None, None)
    uforms = head(upm)
    mforms = xa_mod_localize_gen_privs(
        xa_prep_forms_with(
            uforms,
            al_or(xa_forms_use_std_p([uforms]), lambda: xa_air_rest_apply_plp_p(uforms))
        ),
        tail(upm)
    )
    no_tc = xa_cli_no_typecheck_p()
    strict_tc = xa_cli_strict_types_p()
    mod0a = xa_cmod_new()
    mod0 = (
        xa_cmod_set_o2(mod0a, [None, None, None, xa_cflags_with_tc(None, no_tc, strict_tc)])
        if (al_truthy(no_tc) or al_truthy(strict_tc))
        else mod0a
    )
    mod1r = xa_scan_top_loop_pre(mforms, mod0)
    _ffi = xa_ffi_validate_mod(mod1r)
    mod1 = xa_rstl_lower_cmod(mod1r)
    mod1s = xa_shake_mod(xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), None)), None)
    mod1f = xa_infer_fixparams(mod1s)
    mod1ty = xa_infer_types_mod(mod1f)
    return xa_be_a64_compile_jit_from_cmod(mod1ty, symalist, jitvbase)

# Validate AST depth/purity/capabilities and compile untrusted forms into a fuel-checked AArch64 sandbox JIT image.
# Macros expand once, under the node budget, and the scan takes that output as is (as on x86-64); the defmacro
# expander's scratch unit compiles only the functions its walker and user macros reach (`xa-umac-scratch-shake`) and
# calls shadowed builtins from its generated code by their `__xa_b_` aliases (`xa-umac-shield-forms`).
# !caps: !io
def xa_be_a64_compile_jit_sandbox(forms0, symalist, jitvbase, caps):
    forms = xa_norm_vec_lits(forms0)
    mscratch = xa_macro_scratch_caps_p(caps)
    _dchk = (True if al_truthy(mscratch) else xa_sbx_check_depth(forms))
    _chk = xa_check_no_internal_ops(forms)
    _pchk = xa_check_pure_syntax(forms)
    _sbok = (True if al_truthy(mscratch) else xa_sb_validate_ast(forms))
    _nchk = xa_mod_chk_nested_modimp(forms)
    mforms = (xa_expand_modules(forms) if al_truthy(xa_mod_has_forms_p(forms)) else forms)
    _nomac = (
        raise_err("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first")
        if al_truthy(xa_umac_has_defmacro_p(mforms))
        else True
    )
    expanded = xa_expand_macros_lim(mforms, (0 if al_truthy(mscratch) else 20000))
    _dchk2 = (True if al_truthy(mscratch) else xa_sbx_check_depth(expanded))
    _nstd = xa_sb_check_no_std_redef(expanded)
    snames = xa_prep_shadow_names(expanded, None)
    uforms = (
        xa_umac_shield_forms(expanded, snames)
        if (al_truthy(mscratch) and (not (snames is None)))
        else expanded
    )
    stdforms = xa_prep_std_forms_sn(snames)
    pforms = xa_append_fast(stdforms, uforms)
    cspec = xa_sandbox_caps_spec(caps)
    cf = xa_cflags_with_tc(
        [None, cspec, True],
        xa_cli_no_typecheck_direct_p(),
        xa_cli_strict_types_direct_p()
    )
    mod0a = xa_cmod_new()
    mod0 = xa_cmod_with_v(
        mod0a,
        map_put(map_put(tail(tail(tail(mod0a))), 20, True), 21, [None, None, None, cf])
    )
    mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0))
    mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), True))
    mod1s = (
        xa_umac_scratch_shake(mod1u, uforms, stdforms)
        if al_truthy(mscratch)
        else xa_shake_mod(mod1u, None)
    )
    mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(mod1s, True))
    mod1f = xa_infer_fixparams(mod1c)
    mod1ty = xa_infer_types_mod(mod1f)
    return xa_be_a64_compile_jit_from_cmod(mod1ty, symalist, jitvbase)

# Pre-widen conditional branches targeting external symbols to `*-far` and expand fused `adr-*` ops
# so XAO1 only emits standard 26-bit branch and `TEXT_REL_A64_ADR21` relocations.
def xa_be_a64_xao_widen_ext_bcond(forms, local_lbls, acc):
    if (forms is None):
        return reverse(acc)
    else:
        ins = head(forms)
        op = head(ins)
        if al_eq(op, sym("adr-lbl-add")):
            return xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(
                [sym("add-i"), nth(1, ins), nth(1, ins), nth(3, ins)],
                cons([sym("adr-lbl"), nth(1, ins), nth(2, ins)], acc)
            ))
        elif al_eq(op, sym("adr-ldr-x")):
            return xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(
                [sym("ldr-x"), nth(1, ins), nth(1, ins), 0],
                cons([sym("adr-lbl"), nth(1, ins), nth(2, ins)], acc)
            ))
        elif al_eq(op, sym("adr-str-x")):
            return xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(
                [sym("str-x"), nth(1, ins), nth(2, ins), 0],
                cons([sym("adr-lbl"), nth(2, ins), nth(3, ins)], acc)
            ))
        else:
            nins = ([
                (lambda __xar_k: (sym("bcond-far") if al_equal(__xar_k, sym("bcond")) else (sym("cbz-far") if al_equal(__xar_k, sym("cbz")) else sym("cbnz-far"))))(op),
                nth(1, ins),
                nth(2, ins)
            ] if ((al_eq(op, sym("bcond")) or al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) and
                (not (nth(2, ins) in local_lbls))) else ([
                (sym("tbz-far") if al_eq(op, sym("tbz")) else sym("tbnz-far")),
                nth(1, ins),
                nth(2, ins),
                nth(3, ins)
            ] if ((al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) and (not (nth(3, ins) in local_lbls))) else ins))
            return xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(nins, acc))

# Encode `bcond-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when the target is external.
def xa_be_a64_enc_text_xao_bcond_far(cc, sym_2, pos, tbl, chs, rels):
    if (sym_2 in tbl):
        ws = xa_be_a64_bcond_far_words(cc, sym_2, pos, tbl)
        return [cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), chs)), rels]
    else:
        c = xa_be_a64_cc_code(cc)
        if (c >= 14):
            return [
                cons(xa_pk_u32(3573751839), cons(xa_pk_u32(335544320), chs)),
                cons(["TEXT_REL_A64_JUMP26", pos, sym_2], rels)
            ]
        else:
            inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc))
            w0 = xa_be_a64_u32((1409286144 | (al_wrap((2 << 5)) | inv)))
            return [
                cons(xa_pk_u32(335544320), cons(xa_pk_u32(w0), chs)),
                cons(["TEXT_REL_A64_JUMP26", (pos + 4), sym_2], rels)
            ]

# Encode `cbz-far`/`cbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
def xa_be_a64_enc_text_xao_cbz_far(is_nz, rt, sym_2, pos, tbl, chs, rels):
    if (sym_2 in tbl):
        ws = xa_be_a64_cbz_far_words(is_nz, rt, sym_2, pos, tbl)
        return [cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), chs)), rels]
    else:
        inv_base = (3019898880 if al_truthy(is_nz) else 3036676096)
        r = xa_be_a64_chk_reg31(rt, "cbz rt")
        w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)))
        return [
            cons(xa_pk_u32(335544320), cons(xa_pk_u32(w0), chs)),
            cons(["TEXT_REL_A64_JUMP26", (pos + 4), sym_2], rels)
        ]

# Encode `tbz-far`/`tbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
def xa_be_a64_enc_text_xao_tbz_far(is_nz, rt, bit, sym_2, pos, tbl, chs, rels):
    if (sym_2 in tbl):
        ws = xa_be_a64_tbz_far_words(is_nz, rt, bit, sym_2, pos, tbl)
        return [cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), chs)), rels]
    else:
        inv_base = (905969664 if al_truthy(is_nz) else 922746880)
        b = xa_be_a64_chk_u(bit, 63, "tbz bit")
        b5 = (b >> 5)
        b40 = (b & 31)
        r = xa_be_a64_chk_reg31(rt, "tbz rt")
        w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))))
        return [
            cons(xa_pk_u32(335544320), cons(xa_pk_u32(w0), chs)),
            cons(["TEXT_REL_A64_JUMP26", (pos + 4), sym_2], rels)
        ]

# Encode AArch64 code forms into XAO1 `.text` chunks, collecting string symbol defs and CALL26/JUMP26/ADR21 relocs.
def xa_be_a64_enc_text_xao_loop(forms, pos, tbl, chs, defs, rels):
    if (forms is None):
        return [pos, reverse(chs), reverse(defs), reverse(rels)]
    else:
        ins = head(forms)
        op = head(ins)
        rem = tail(forms)
        if al_eq(op, sym("lbl")):
            nm = nth(1, ins)
            return xa_be_a64_enc_text_xao_loop(rem, pos, tbl, chs, (cons(cons(nm, pos), defs) if stringp(nm) else defs), rels)
        elif (al_eq(op, sym("bl")) and (not (nth(1, ins) in tbl))):
            return xa_be_a64_enc_text_xao_loop(rem, (pos + 4), tbl, cons(xa_pk_u32(2483027968), chs), defs, cons(["TEXT_REL_A64_CALL26", pos, nth(1, ins)], rels))
        elif (al_eq(op, sym("b")) and (not (nth(1, ins) in tbl))):
            return xa_be_a64_enc_text_xao_loop(rem, (pos + 4), tbl, cons(xa_pk_u32(335544320), chs), defs, cons(["TEXT_REL_A64_JUMP26", pos, nth(1, ins)], rels))
        elif al_eq(op, sym("adr-lbl")):
            rd = nth(1, ins)
            w0 = xa_be_a64_u32((2415919104 | xa_be_a64_chk_reg31(rd, "adrp rd")))
            w1 = xa_be_a64_imm12_word(2432696320, rd, rd, 0)
            return xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, cons(xa_pk_u32(w1), cons(xa_pk_u32(w0), chs)), defs, cons(["TEXT_REL_A64_ADR21", pos, nth(2, ins)], rels))
        elif al_eq(op, sym("bcond-far")):
            r = xa_be_a64_enc_text_xao_bcond_far(nth(1, ins), nth(2, ins), pos, tbl, chs, rels)
            return xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
        elif (al_eq(op, sym("cbz-far")) or al_eq(op, sym("cbnz-far"))):
            r = xa_be_a64_enc_text_xao_cbz_far(al_eq(op, sym("cbnz-far")), nth(1, ins), nth(2, ins), pos, tbl, chs, rels)
            return xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
        elif (al_eq(op, sym("tbz-far")) or al_eq(op, sym("tbnz-far"))):
            r = xa_be_a64_enc_text_xao_tbz_far(al_eq(op, sym("tbnz-far")), nth(1, ins), nth(2, ins), nth(3, ins), pos, tbl, chs, rels)
            return xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
        elif ((al_eq(op, sym("bcond")) or al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) and
            (not (nth(2, ins) in tbl))):
            raise RuntimeError(("AArch64 XAO1 conditional branch to external symbol: " + str(nth(2, ins))))
        elif ((al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) and (not (nth(3, ins) in tbl))):
            raise RuntimeError(("AArch64 XAO1 tbz/tbnz branch to external symbol: " + str(nth(3, ins))))
        else:
            w = xa_be_a64_inst_word(ins, pos, tbl)
            return xa_be_a64_enc_text_xao_loop(rem, (pos + 4), tbl, cons(xa_pk_u32(w), chs), defs, rels)

# Lay out and encode an AArch64 code stream into raw XAO1 `.text` chunks, symbol defs, and relocations.
def xa_be_a64_enc_text_xao_chs(code_forms):
    local_lbls = xa_be_a64_collect_lbls_into(code_forms, {})
    forms0 = xa_be_a64_xao_widen_ext_bcond(code_forms, local_lbls, None)
    cinfo = xa_be_a64_layout_code_fixpoint(forms0, 0, 0)
    tbl = nth(1, cinfo)
    wcode = nth(2, cinfo)
    return xa_be_a64_enc_text_xao_loop(wcode, 0, tbl, None, None, None)

# Encode AArch64 code forms into a hex-string XAO1 `.text` payload for text-based object files.
def xa_be_a64_enc_text_xao(code_forms):
    r = xa_be_a64_enc_text_xao_chs(code_forms)
    return [nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]

# Encode AArch64 code forms into a binary-bytes XAO1 `.text` payload.
def xa_be_a64_enc_text_xao_bin(code_forms):
    r = xa_be_a64_enc_text_xao_chs(code_forms)
    return [nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]

# Encode AArch64 data forms into XAO1 `.data` chunks, emitting 64-bit `CDATA_REL64` relocations for symbol addresses.
def xa_be_a64_enc_data_xao_loop(forms, pos, chs, defs, rel64s):
    if (forms is None):
        return [pos, reverse(chs), reverse(defs), reverse(rel64s)]
    else:
        form = head(forms)
        op = head(form)
        rem = tail(forms)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            nm = nth(1, form)
            return xa_be_a64_enc_data_xao_loop(rem, pos, chs, (cons(cons(nm, pos), defs) if stringp(nm) else defs), rel64s)
        elif al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")):
            pad = xa_be_a64_align_pad(
                pos,
                (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8))
            )
            return xa_be_a64_enc_data_xao_loop(rem, (pos + pad), xa_push_zeros_raw(pad, chs), defs, rel64s)
        elif al_equal(__xar_case_k, sym("zeros")):
            cnt = nth(1, form)
            if (cnt > 0):
                return xa_be_a64_enc_data_xao_loop(rem, (pos + cnt), xa_push_zeros_raw(cnt, chs), defs, rel64s)
            else:
                return xa_be_a64_enc_data_xao_loop(rem, pos, chs, defs, rel64s)
        elif al_equal(__xar_case_k, sym("bytes")):
            s = nth(1, form)
            return xa_be_a64_enc_data_xao_loop(rem, (pos + al_len(s)), xa_push_ascii_raw(s, chs), defs, rel64s)
        elif al_equal(__xar_case_k, sym("u64")):
            return xa_be_a64_enc_data_xao_loop(rem, (pos + 8), xa_push_u64_raw(nth(1, form), chs), defs, rel64s)
        elif al_equal(__xar_case_k, sym("addr")) or al_equal(__xar_case_k, sym("u64-lbl")):
            if ((xa_list_len(form) >= 3) and (not al_equal(nth(2, form), 0))):
                raise RuntimeError(("AArch64 XAO1 CDATA_REL64 does not support non-zero addend for: " + nth(1, form)))
            else:
                return xa_be_a64_enc_data_xao_loop(rem, (pos + 8), xa_push_zeros_raw(8, chs), defs, cons(cons(pos, nth(1, form)), rel64s))
        else:
            raise RuntimeError(("Unsupported AArch64 XAO1 data form: " + str(op)))

# Encode AArch64 data forms into a hex-string XAO1 `.data` payload.
def xa_be_a64_enc_data_xao(data_forms):
    r = xa_be_a64_enc_data_xao_loop(data_forms, 0, None, None, None)
    return [nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]

# Encode AArch64 data forms into a binary-bytes XAO1 `.data` payload.
def xa_be_a64_enc_data_xao_bin(data_forms):
    r = xa_be_a64_enc_data_xao_loop(data_forms, 0, None, None, None)
    return [nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]

# Save a list of (reg . sp-off) pairs to the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `stp`.
def xa_be_a64_tramp_save_regs(wk, pairs, acc):
    if (pairs is None):
        return acc
    elif (pairp(tail(pairs)) and
        (al_eq(wk, sym("x")) or al_eq(wk, sym("d"))) and
        al_truthy((
            lambda p0:
                (
                    lambda p1:
                        (
                            lambda o0:
                                (
                                    lambda o1:
                                        (
                                            al_bool(al_num_eq(o1, al_wrap((o0 + 8)))) and
                                            (al_bool(al_num_eq((o0 & 7), 0)) and (al_bool((o0 >= -512)) and al_bool((o0 <= 504))))
                                        )
                                )(tail(p1))
                        )(tail(p0))
                )(head(tail(pairs)))
        )(head(pairs)))):
        p0 = head(pairs)
        p1 = head(tail(pairs))
        op = (sym("stp-off") if al_eq(wk, sym("x")) else sym("stp-d-off"))
        return xa_be_a64_tramp_save_regs(wk, tail(tail(pairs)), cons([op, head(p0), head(p1), 31, (tail(p0) >> 3)], acc))
    else:
        p = head(pairs)
        return xa_be_a64_tramp_save_regs(wk, tail(pairs), xa_be_a64_emit_store_off_onto(wk, head(p), 31, tail(p), 17, acc))

# Restore a list of (reg . sp-off) pairs from the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `ldp`.
def xa_be_a64_tramp_load_regs(wk, pairs, acc):
    if (pairs is None):
        return acc
    elif (pairp(tail(pairs)) and
        (al_eq(wk, sym("x")) or al_eq(wk, sym("d"))) and
        al_truthy((
            lambda p0:
                (
                    lambda p1:
                        (
                            lambda o0:
                                (
                                    lambda o1:
                                        (
                                            al_bool(al_num_eq(o1, al_wrap((o0 + 8)))) and
                                            (
                                                al_bool(al_num_eq((o0 & 7), 0)) and
                                                (
                                                    al_bool((o0 >= -512)) and
                                                    (al_bool((o0 <= 504)) and al_bool((not al_num_eq(head(p0), head(p1)))))
                                                )
                                            )
                                        )
                                )(tail(p1))
                        )(tail(p0))
                )(head(tail(pairs)))
        )(head(pairs)))):
        p0 = head(pairs)
        p1 = head(tail(pairs))
        op = (sym("ldp-off") if al_eq(wk, sym("x")) else sym("ldp-d-off"))
        return xa_be_a64_tramp_load_regs(wk, tail(tail(pairs)), cons([op, head(p0), head(p1), 31, (tail(p0) >> 3)], acc))
    else:
        p = head(pairs)
        return xa_be_a64_tramp_load_regs(wk, tail(pairs), xa_be_a64_emit_load_off_onto(wk, head(p), 31, tail(p), 17, acc))

# Build (reg . off) pairs for a contiguous range of registers starting at `base-off`.
def xa_be_a64_tramp_reg_pairs(r_start, r_end, base_off, acc):
    if (r_start > r_end):
        return reverse(acc)
    else:
        return xa_be_a64_tramp_reg_pairs(al_wrap((r_start + 1)), r_end, al_wrap((base_off + 8)), cons(cons(r_start, base_off), acc))

# Emit save of the 15 reentrant TC slots onto `[sp + base + 288..]`, leaving TC+368 (orig_hl) untouched.
def xa_be_a64_tramp_save_tc_loop(specs, base, acc):
    if (specs is None):
        return acc
    else:
        sp = head(specs)
        tc_off = nth(0, sp)
        st_off = al_wrap((base + nth(1, sp)))
        reset_val = nth(2, sp)
        a1 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, tc_off, 17, acc)
        a2 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, st_off, 17, a1)
        a3 = (
            a2
            if (reset_val is None)
            else (
                lambda a2b:
                    xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, tc_off, 17, a2b)
            )(xa_be_a64_emit_imm64_onto(16, reset_val, a2))
        )
        return xa_be_a64_tramp_save_tc_loop(tail(specs), base, a3)

# Restore the 15 saved reentrant TC slots from `[sp + base + 288..]`.
def xa_be_a64_tramp_restore_tc_loop(specs, base, acc):
    if (specs is None):
        return acc
    else:
        sp = head(specs)
        tc_off = nth(0, sp)
        st_off = al_wrap((base + nth(1, sp)))
        __th_1 = acc
        __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, st_off, 17, __th_1)
        __th_3 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, tc_off, 17, __th_2)
        return xa_be_a64_tramp_restore_tc_loop(tail(specs), base, __th_3)

# Return the canonical 15-entry reentrant TC save/restore specification (tc-off frame-rel-off reset-or-nil).
# catch-top (208) is saved but never zeroed: the trampoline pushes a barrier record above the outer records instead.
def xa_be_a64_tramp_tc_specs():
    return [
        [208, 288, None],
        [63392, 296, 0],
        [320, 304, 3],
        [504, 312, None],
        [344, 320, None],
        [352, 328, None],
        [360, 336, None],
        [376, 344, None],
        [384, 352, None],
        [392, 360, None],
        [65496, 368, None],
        [200, 376, 0],
        [216, 384, None],
        [224, 392, None],
        [70064, 400, None]
    ]

# Initialize `m` counted GC slots `[x29 - 16 - 8*i]` to tagged nil (7) before any safepoint.
def xa_be_a64_tramp_init_gc_slots(i, m, acc):
    if (i >= m):
        return acc
    else:
        off = al_wrap((-16 - al_wrap((i * 8))))
        return xa_be_a64_tramp_init_gc_slots(al_wrap((i + 1)), m, xa_be_a64_emit_store_off_onto(sym("x"), 16, 29, off, 17, acc))

# Compute stack-relative source offset for one AArch64 classified sub-slot `(cls . slot)`.
# local
def xa_be_a64_tramp_sub_src_off(pair, base, frame_sz):
    if al_equal(head(pair), "gpr"):
        return al_wrap((base + al_wrap((160 + al_wrap((tail(pair) * 8))))))
    else:
        return al_wrap((frame_sz + tail(pair)))

# Marshal incoming C arguments (0..16 params, registers + stack slots) into Alien `val`s in counted GC slots.
def xa_be_a64_tramp_marshal_args_cls(params, cls_list, base, frame_sz, acc):
    if ((params is None) or (cls_list is None)):
        return acc
    else:
        p = head(params)
        fty = xa_be_a64_ffi_param_ty(p)
        e = head(cls_list)
        idx = nth(0, e)
        cls = nth(1, e)
        slot = nth(2, e)
        slot_off = al_wrap((-16 - al_wrap((idx * 8))))
        src_off = (0 if al_equal(cls, "cbytes") else (al_wrap((base + al_wrap((160 + al_wrap((slot * 8)))))) if al_equal(cls, "gpr") else (al_wrap((base + al_wrap((224 + al_wrap((slot * 8)))))) if al_equal(cls, "fpr") else al_wrap((frame_sz + slot)))))
        if al_equal(fty, "i64"):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("bl"), "rt_ffi_i64_to_val"], __th_2)
            __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr") or al_truthy(xa_ffi_c_fn_ty_p(fty))):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("bl"), "rt_ffi_u64_to_val"], __th_2)
            __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        elif al_equal(fty, "i32"):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("sw"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("ubfm"), 0, 0, 61, 60], __th_2)
            __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        elif al_equal(fty, "u32"):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("w"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("ubfm"), 0, 0, 61, 60], __th_2)
            __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        elif al_equal(fty, "bool"):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("b"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("adr-ldr-x"), 16, "rt_val_t"], __th_2)
            __th_4 = cons([sym("movz"), 17, 7, 0], __th_3)
            __th_5 = cons([sym("cmp-i"), 0, 0], __th_4)
            __th_6 = cons([sym("csel"), 0, 16, 17, "ne"], __th_5)
            __th_7 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_6)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_7)
        elif al_equal(fty, "f64"):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("d"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("bl"), "rt_ffi_box_f64"], __th_2)
            __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        elif al_equal(fty, "f32"):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("s"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("fcvt-ds"), 0, 0], __th_2)
            __th_4 = cons([sym("bl"), "rt_ffi_box_f64"], __th_3)
            __th_5 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_4)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_5)
        elif al_equal(fty, "c-str"):
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, src_off, 17, __th_1)
            __th_3 = cons([sym("bl"), "rt_ffi_cstr_to_val"], __th_2)
            __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        elif (al_equal(fty, "c-bytes") or al_equal(fty, "c-mut-bytes")):
            p_off = xa_be_a64_tramp_sub_src_off(nth(2, e), base, frame_sz)
            l_off = xa_be_a64_tramp_sub_src_off(nth(3, e), base, frame_sz)
            rt_fn = ("rt_ffi_cmutbytes_to_val" if al_equal(fty, "c-mut-bytes") else "rt_ffi_cbytes_to_val")
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, p_off, 17, __th_1)
            __th_3 = xa_be_a64_emit_load_off_onto(sym("x"), 1, 31, l_off, 17, __th_2)
            __th_4 = cons([sym("bl"), rt_fn], __th_3)
            __th_5 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_4)
            return xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_5)
        else:
            raise RuntimeError(("xa-be-a64-emit-export-c-tramp: unsupported FFI param type: " + str(fty)))

# Reload marshaled Alien `val`s from counted GC slots into `x0..x7` (and `[x28 + 512..]` if >8 args).
def xa_be_a64_tramp_load_alien_args(i, m, acc):
    if (i >= m):
        if (m > 8):
            a1 = xa_be_a64_emit_imm64_onto(16, al_wrap((m - 8)), acc)
            return xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 200, 17, a1)
        else:
            return acc
    else:
        slot_off = al_wrap((-16 - al_wrap((i * 8))))
        if (i < 8):
            return xa_be_a64_tramp_load_alien_args(al_wrap((i + 1)), m, xa_be_a64_emit_load_off_onto(sym("x"), i, 29, slot_off, 17, acc))
        else:
            ex_off = al_wrap((512 + al_wrap((al_wrap((i - 8)) * 8))))
            __th_1 = acc
            __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 29, slot_off, 17, __th_1)
            __th_3 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, ex_off, 17, __th_2)
            return xa_be_a64_tramp_load_alien_args(al_wrap((i + 1)), m, __th_3)

# Marshal an Alien return `val` in `x0` to C ABI (`x0`, `d0`, `s0`, or void) and save across cleanup.
def xa_be_a64_tramp_marshal_ret(ret_ty, ret_off, acc):
    if al_equal(ret_ty, "void"):
        return acc
    elif al_equal(ret_ty, "i64"):
        return xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons([sym("bl"), "rt_ffi_val_to_i64"], acc)
        )
    elif (al_equal(ret_ty, "u64") or al_equal(ret_ty, "c-ptr")):
        return xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons([sym("bl"), "rt_ffi_val_to_u64"], acc)
        )
    elif al_equal(ret_ty, "i32"):
        return xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons([sym("bl"), "rt_ffi_val_to_i32"], acc)
        )
    elif al_equal(ret_ty, "u32"):
        return xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons([sym("bl"), "rt_ffi_val_to_u32"], acc)
        )
    elif al_equal(ret_ty, "bool"):
        __th_1 = acc
        __th_2 = cons([sym("cmp-i"), 0, 7], __th_1)
        __th_3 = cons([sym("cset"), 0, "ne"], __th_2)
        return xa_be_a64_emit_store_off_onto(sym("x"), 0, 31, ret_off, 17, __th_3)
    elif al_equal(ret_ty, "f64"):
        return xa_be_a64_emit_store_off_onto(
            sym("d"),
            0,
            31,
            ret_off,
            17,
            cons([sym("bl"), "rt_ffi_val_to_f64"], acc)
        )
    elif al_equal(ret_ty, "f32"):
        __th_1 = acc
        __th_2 = cons([sym("bl"), "rt_ffi_val_to_f64"], __th_1)
        __th_3 = cons([sym("fcvt-sd"), 0, 0], __th_2)
        return xa_be_a64_emit_store_off_onto(sym("s"), 0, 31, ret_off, 17, __th_3)
    else:
        raise RuntimeError(("xa-be-a64-emit-export-c-tramp: unsupported FFI return type: " + str(ret_ty)))

# Emit the C-ABI error return sentinel in `x0` (or `d0` for `f32`/`f64`); `on-err=0` keeps `movz x0, #0` byte-identical.
def xa_be_a64_tramp_err_ret(ret_ty, on_err, acc):
    if al_equal(ret_ty, "void"):
        return acc
    elif (al_equal(ret_ty, "f64") or al_equal(ret_ty, "f32")):
        return cons([sym("fmov-dx"), 0, 31], acc)
    elif ((on_err is None) or al_equal(on_err, 0)):
        return cons([sym("movz"), 0, 0, 0], acc)
    else:
        return xa_be_a64_emit_imm64_onto(0, on_err, acc)

# Standalone TC acquisition onto acc: x0 = rt_sa_main_tc only when sp lies inside the registered main-thread stack
# [TC[504] - 64 KiB, rt_sa_main_sp_hi), else branch to fail-lbl (never trusts the caller's callee-saved x28).
def xa_be_a64_tramp_sa_tc_onto(c_sym, fail_lbl, acc):
    ok_lbl = (".Ltramp_saok_" + c_sym)
    __th_1 = acc
    __th_2 = cons([sym("adr-ldr-x"), 0, "rt_sa_main_tc"], __th_1)
    __th_3 = cons([sym("cbz"), 0, fail_lbl], __th_2)
    __th_4 = cons([sym("adr-ldr-x"), 17, "rt_sa_main_sp_hi"], __th_3)
    __th_5 = cons([sym("add-i"), 16, 31, 0], __th_4)
    __th_6 = cons([sym("cmp-r"), 16, 17], __th_5)
    __th_7 = cons([sym("bcond"), "hs", fail_lbl], __th_6)
    __th_8 = cons([sym("ldr-x"), 17, 0, 504], __th_7)
    __th_9 = cons([sym("movz"), 9, 1, 1], __th_8)
    __th_10 = cons([sym("cmp-r"), 17, 9], __th_9)
    __th_11 = cons([sym("bcond"), "lo", ok_lbl], __th_10)
    __th_12 = cons([sym("sub-r"), 17, 17, 9], __th_11)
    __th_13 = cons([sym("cmp-r"), 16, 17], __th_12)
    __th_14 = cons([sym("bcond"), "lo", fail_lbl], __th_13)
    return cons([sym("lbl"), ok_lbl], __th_14)

# Clear the TC's pending error and release-decrement the aggregate only on its 1 -> 0 transition.
# Uses ARMv8.1-A `ldaddal-x` when `lse-p` is set, else baseline ARMv8.0 exclusives.
def xa_be_a64_tramp_clear_err_onto(lib_p, lse_p, done, retry, acc):
    if (not al_truthy(lib_p)):
        return xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70048, 17, acc)
    else:
        a0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        cons([sym("adr-lbl"), 17, "rt_lib_err_active"], __th_4)
                                )(xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70048, 17, __th_3))
                        )(cons([sym("cbz"), 16, done], __th_2))
                )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70048, 17, __th_1))
        )(acc)
        if al_truthy(lse_p):
            __th_1 = a0
            __th_2 = cons([sym("movn"), 16, 0, 0], __th_1)
            __th_3 = cons([sym("ldaddal-x"), 16, 31, 17], __th_2)
            return cons([sym("lbl"), done], __th_3)
        else:
            __th_1 = a0
            __th_2 = cons([sym("lbl"), retry], __th_1)
            __th_3 = cons([sym("ldaxr-x"), 16, 17], __th_2)
            __th_4 = cons([sym("sub-i"), 16, 16, 1], __th_3)
            __th_5 = cons([sym("stlxr-x"), 9, 16, 17], __th_4)
            __th_6 = cons([sym("cbnz"), 9, retry], __th_5)
            return cons([sym("lbl"), done], __th_6)

# Collect bitmasks `(gmask . fmask)` of incoming GPR (`x0..x7`) and FPR (`d0..d7`) register lanes used by `cls-list`.
# local
def xa_be_a64_tramp_lane_masks(cls_list, gm, fm):
    if (cls_list is None):
        return cons(gm, fm)
    else:
        e = head(cls_list)
        cls = nth(1, e)
        if al_equal(cls, "gpr"):
            return xa_be_a64_tramp_lane_masks(tail(cls_list), (gm | al_wrap((1 << (nth(2, e) & 63)))), fm)
        elif al_equal(cls, "fpr"):
            return xa_be_a64_tramp_lane_masks(tail(cls_list), gm, (fm | al_wrap((1 << (nth(2, e) & 63)))))
        elif al_equal(cls, "cbytes"):
            p0 = nth(2, e)
            p1 = nth(3, e)
            gm1 = ((gm | al_wrap((1 << (tail(p0) & 63)))) if al_equal(head(p0), "gpr") else gm)
            gm2 = ((gm1 | al_wrap((1 << (tail(p1) & 63)))) if al_equal(head(p1), "gpr") else gm1)
            return xa_be_a64_tramp_lane_masks(tail(cls_list), gm2, fm)
        else:
            return xa_be_a64_tramp_lane_masks(tail(cls_list), gm, fm)

# Expand register bitmask `mask` (bits 0..7) into ascending `(reg . base-off + reg*8)` staging pairs.
# local
def xa_be_a64_tramp_mask_pairs(mask, r, base_off, acc):
    if (r > 7):
        return reverse(acc)
    else:
        return xa_be_a64_tramp_mask_pairs(mask, al_wrap((r + 1)), base_off, (
            cons(cons(r, al_wrap((base_off + al_wrap((r * 8))))), acc)
            if (not al_num_eq((mask & al_wrap((1 << (r & 63)))), 0))
            else acc
        ))

# Emit once-per-object compact `-Os` shared AArch64 export-c helpers (TC restore, entry/catch-push, exit, catch-unwind).
# Invariant: exit_os/catch_os build canonical x29/x30 DWARF frames without a [fp-8] GC slot-count word;
# all callees (rt_ffi_cleanup_unwind, rt_ffi_set_last_err_val, rt_arena_unwind_to_depth, tc_rest) must stay strictly nogc.
def xa_be_a64_tramp_shared_helpers_os(lib_p, tgt_desc, lse_p):
    specs = xa_be_a64_tramp_tc_specs()
    a0 = xa_be_a64_tramp_rest_tc_x9(specs, [[sym("lbl"), "__xa_a64_tramp_tc_rest"]])
    a1 = (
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
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        lambda __th_35:
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                lambda __th_36:
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        lambda __th_37:
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                lambda __th_38:
                                                                                                                                                                                                                                                                                                                    cons([sym("ret")], __th_38)
                                                                                                                                                                                                                                                                                                            )(xa_be_a64_tramp_clear_err_onto(lib_p, lse_p, ".Ltramp_os_clre", ".Ltramp_os_retre", __th_37))
                                                                                                                                                                                                                                                                                                    )(cons([sym("str-x"), 10, 28, 208], __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 16, 10, 24], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("adr-lbl"), 16, "rt_bad_ret"], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 16, 10, 16], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 16, 31, 0], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 29, 10, 8], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("str-x"), 9, 10, 0], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Ltramp_os_cbp"], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("add-i"), 10, 10, 512], __th_28))
                                                                                                                                                                                                                            )(cons([sym("add-i12"), 10, 28, 2], __th_27))
                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Ltramp_os_cbz"], __th_26))
                                                                                                                                                                                                            )(cons([sym("b"), ".Ltramp_os_cbp"], __th_25))
                                                                                                                                                                                                    )(cons(
                                                                                                                                                                                                            [
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    sym("bcond-far")
                                                                                                                                                                                                                    if (al_truthy(lib_p) and (not al_truthy(xa_obj_leaf_short_catch_p(tgt_desc))))
                                                                                                                                                                                                                    else sym("bcond")
                                                                                                                                                                                                                ),
                                                                                                                                                                                                                "cs",
                                                                                                                                                                                                                "rt_err_catch_depth"
                                                                                                                                                                                                            ],
                                                                                                                                                                                                            __th_24
                                                                                                                                                                                                        ))
                                                                                                                                                                                            )(cons([sym("cmp-r"), 10, 11], __th_23))
                                                                                                                                                                                    )(cons([sym("add-i12"), 11, 28, 17], __th_22))
                                                                                                                                                                            )(cons([sym("lbl"), ".Ltramp_os_cbn"], __th_21))
                                                                                                                                                                    )(cons([sym("b"), ".Ltramp_os_cbp"], __th_20))
                                                                                                                                                            )(cons([sym("add-i"), 10, 10, 1088], __th_19))
                                                                                                                                                    )(cons([sym("add-i12"), 10, 28, 16], __th_18))
                                                                                                                                            )(cons([sym("bcond"), "ne", ".Ltramp_os_cbn"], __th_17))
                                                                                                                                    )(cons([sym("cmp-r"), 10, 11], __th_16))
                                                                                                                            )(cons([sym("add-i"), 11, 11, 1952], __th_15))
                                                                                                                    )(cons([sym("add-i12"), 11, 28, 15], __th_14))
                                                                                                            )(cons([sym("add-i"), 10, 9, 32], __th_13))
                                                                                                    )(cons([sym("bcond"), "eq", ".Ltramp_os_cbz"], __th_12))
                                                                                            )(cons([sym("cmp-i"), 9, 0], __th_11))
                                                                                    )(cons([sym("ldr-x"), 9, 28, 208], __th_10))
                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 11, 28, 360, 17, __th_9))
                                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_8))
                                                            )(cons([sym("add-i"), 16, 31, 0], __th_7))
                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_6))
                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_5))
                                    )(cons([sym("add-i"), 16, 16, 1], __th_4))
                            )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_3))
                    )(xa_be_a64_tramp_save_tc_x9_body(specs, __th_2))
            )(cons([sym("lbl"), "__xa_a64_tramp_enter_os"], __th_1))
    )(a0)
    a2 = (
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
                                                                                                                                                            (lambda __th_20: cons([sym("ret")], __th_20))(cons([sym("ldp-post"), 29, 30, 31, 4], __th_19))
                                                                                                                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_18))
                                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_17))
                                                                                                                                    )(xa_be_a64_tramp_clear_err_onto(lib_p, lse_p, ".Ltramp_os_clrx", ".Ltramp_os_retrx", __th_16))
                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_15))
                                                                                                                    )(cons([sym("sub-i"), 16, 16, 1], __th_14))
                                                                                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_13))
                                                                                                    )(cons([sym("bl"), "__xa_a64_tramp_tc_rest"], __th_12))
                                                                                            )(cons([sym("lbl"), ".Ltramp_os_clnr"], __th_11))
                                                                                    )(cons([sym("ldr-x"), 9, 31, 16], __th_10))
                                                                            )(cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_9))
                                                                    )(cons([sym("bcond"), "eq", ".Ltramp_os_clnr"], __th_8))
                                                            )(cons([sym("cmp-r"), 16, 0], __th_7))
                                                    )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70064, 17, __th_6))
                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 0, 9, 112, 17, __th_5))
                                    )(cons([sym("str-x"), 9, 31, 16], __th_4))
                            )(cons([sym("add-i"), 29, 31, 0], __th_3))
                    )(cons([sym("stp-pre"), 29, 30, 31, -4], __th_2))
            )(cons([sym("lbl"), "__xa_a64_tramp_exit_os"], __th_1))
    )(a1)
    a3 = (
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
                                                                                                                                                                                                                    (lambda __th_27: cons([sym("ret")], __th_27))(cons([sym("ldp-post"), 29, 30, 31, 4], __th_26))
                                                                                                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_25))
                                                                                                                                                                                                    )(cons([sym("sub-i"), 16, 16, 1], __th_24))
                                                                                                                                                                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_23))
                                                                                                                                                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_22))
                                                                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_21))
                                                                                                                                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70048, 17, __th_20))
                                                                                                                                                            )(cons([sym("movz"), 16, 1, 0], __th_19))
                                                                                                                                                    )(cons([sym("bl"), "__xa_a64_tramp_tc_rest"], __th_18))
                                                                                                                                            )(cons([sym("ldr-x"), 9, 31, 16], __th_17))
                                                                                                                                    )(cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_16))
                                                                                                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 0, 9, 112, 17, __th_15))
                                                                                                                    )(cons([sym("ldr-x"), 9, 31, 16], __th_14))
                                                                                                            )(cons([sym("bl"), "rt_arena_unwind_to_depth"], __th_13))
                                                                                                    )(cons([sym("movz"), 1, 1, 0], __th_12))
                                                                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 0, 9, 80, 17, __th_11))
                                                                                    )(cons([sym("ldr-x"), 9, 31, 16], __th_10))
                                                                            )(cons([sym("bl"), "rt_ffi_set_last_err_val"], __th_9))
                                                                    )(cons([sym("movz"), 22, 7, 0], __th_8))
                                                            )(cons([sym("movz"), 21, 7, 0], __th_7))
                                                    )(cons([sym("movz"), 20, 7, 0], __th_6))
                                            )(cons([sym("movz"), 19, 7, 0], __th_5))
                                    )(cons([sym("str-x"), 9, 31, 16], __th_4))
                            )(cons([sym("add-i"), 29, 31, 0], __th_3))
                    )(cons([sym("stp-pre"), 29, 30, 31, -4], __th_2))
            )(cons([sym("lbl"), "__xa_a64_tramp_catch_os"], __th_1))
    )(a2)
    return reverse(a3)

# Emit AArch64 fast (4-slot, TC[70040]==TC[70072]==TC[70064]==0) vs reentrant (15-slot) TC entry and catch barrier.
# When `out-p == 'size` (`-Os`), emits one compact call to `__xa_a64_tramp_enter_os`.
# local
def xa_be_a64_tramp_entry_onto(c_sym, tc_specs, base, reent_off, lib_p, tgt_desc, lse_p, out_p, acc):
    if al_eq(out_p, sym("size")):
        __th_1 = acc
        __th_2 = xa_be_a64_emit_add_off_onto(9, 31, al_wrap((base + 288)), 17, __th_1)
        __th_3 = cons([sym("adr-lbl"), 11, (".Ltramp_catr_" + c_sym)], __th_2)
        return cons([sym("bl"), "__xa_a64_tramp_enter_os"], __th_3)
    else:
        reent_in = (".Ltramp_rin_" + c_sym)
        body_lbl = (".Ltramp_body_" + c_sym)
        catch_f = (".Ltramp_catf_" + c_sym)
        catch_r = (".Ltramp_catr_" + c_sym)
        cb_zero = (".Ltramp_cbz_" + c_sym)
        cb_nj = (".Ltramp_cbn_" + c_sym)
        cb_push = (".Ltramp_cbp_" + c_sym)
        a_f = (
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
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            lambda __th_35:
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    lambda __th_36:
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            lambda __th_37:
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    lambda __th_38:
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            lambda __th_39:
                                                                                                                                                                                                                                                                                                                                xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_39)
                                                                                                                                                                                                                                                                                                                        )(cons([sym("add-i"), 16, 16, 1], __th_38))
                                                                                                                                                                                                                                                                                                                )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_37))
                                                                                                                                                                                                                                                                                                        )(xa_be_a64_tramp_save_tc_opt(tc_specs, base, out_p, __th_36))
                                                                                                                                                                                                                                                                                                )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, reent_off, 17, __th_35))
                                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 16, 1, 0], __th_34))
                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), reent_in], __th_33))
                                                                                                                                                                                                                                                                        )(cons([sym("b"), body_lbl], __th_32))
                                                                                                                                                                                                                                                                )(cons([sym("str-x"), 10, 28, 208], __th_31))
                                                                                                                                                                                                                                                        )(cons([sym("str-x"), 16, 10, 24], __th_30))
                                                                                                                                                                                                                                                )(cons([sym("adr-lbl"), 16, "rt_bad_ret"], __th_29))
                                                                                                                                                                                                                                        )(cons([sym("str-x"), 16, 10, 16], __th_28))
                                                                                                                                                                                                                                )(cons([sym("add-i"), 16, 31, 0], __th_27))
                                                                                                                                                                                                                        )(cons([sym("str-x"), 29, 10, 8], __th_26))
                                                                                                                                                                                                                )(cons([sym("str-x"), 31, 10, 0], __th_25))
                                                                                                                                                                                                        )(cons([sym("add-i"), 10, 10, 512], __th_24))
                                                                                                                                                                                                )(cons([sym("add-i12"), 10, 28, 2], __th_23))
                                                                                                                                                                                        )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 360, 17, __th_22))
                                                                                                                                                                                )(cons([sym("adr-lbl"), 16, catch_f], __th_21))
                                                                                                                                                                        )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_20))
                                                                                                                                                                )(cons([sym("add-i"), 16, 31, 0], __th_19))
                                                                                                                                                        )(xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_18))
                                                                                                                                                )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 384)), 17, __th_17))
                                                                                                                                        )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 216, 17, __th_16))
                                                                                                                                )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 368)), 17, __th_15))
                                                                                                                        )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 65496, 17, __th_14))
                                                                                                                )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 312)), 17, __th_13))
                                                                                                        )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 504, 17, __th_12))
                                                                                                )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 304)), 17, __th_11))
                                                                                        )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 320, 17, __th_10))
                                                                                )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_9))
                                                                        )(cons([sym("movz"), 16, 1, 0], __th_8))
                                                                )(xa_be_a64_emit_store_off_onto(sym("x"), 31, 31, reent_off, 17, __th_7))
                                                        )(cons([sym("cbnz"), 9, reent_in], __th_6))
                                                )(cons([sym("orr-r"), 9, 9, 10], __th_5))
                                        )(xa_be_a64_emit_load_off_onto(sym("x"), 10, 28, 70064, 17, __th_4))
                                )(cons([sym("orr-r"), 9, 9, 10], __th_3))
                        )(xa_be_a64_emit_load_off_onto(sym("x"), 10, 28, 70072, 17, __th_2))
                )(xa_be_a64_emit_load_off_onto(sym("x"), 9, 28, 70040, 17, __th_1))
        )(acc)
        __th_1 = a_f
        __th_2 = xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_1)
        __th_3 = cons([sym("add-i"), 16, 31, 0], __th_2)
        __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_3)
        __th_5 = cons([sym("adr-lbl"), 16, catch_r], __th_4)
        __th_6 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 360, 17, __th_5)
        __th_7 = cons([sym("ldr-x"), 9, 28, 208], __th_6)
        __th_8 = cons([sym("cmp-i"), 9, 0], __th_7)
        __th_9 = cons([sym("bcond"), "eq", cb_zero], __th_8)
        __th_10 = cons([sym("add-i"), 10, 9, 32], __th_9)
        __th_11 = cons([sym("add-i12"), 11, 28, 15], __th_10)
        __th_12 = cons([sym("add-i"), 11, 11, 1952], __th_11)
        __th_13 = cons([sym("cmp-r"), 10, 11], __th_12)
        __th_14 = cons([sym("bcond"), "ne", cb_nj], __th_13)
        __th_15 = cons([sym("add-i12"), 10, 28, 16], __th_14)
        __th_16 = cons([sym("add-i"), 10, 10, 1088], __th_15)
        __th_17 = cons([sym("b"), cb_push], __th_16)
        __th_18 = cons([sym("lbl"), cb_nj], __th_17)
        __th_19 = cons([sym("add-i12"), 11, 28, 17], __th_18)
        __th_20 = cons([sym("cmp-r"), 10, 11], __th_19)
        __th_21 = cons(
            [
                (
                    sym("bcond-far")
                    if (al_truthy(lib_p) and (not al_truthy(xa_obj_leaf_short_catch_p(tgt_desc))))
                    else sym("bcond")
                ),
                "cs",
                "rt_err_catch_depth"
            ],
            __th_20
        )
        __th_22 = cons([sym("b"), cb_push], __th_21)
        __th_23 = cons([sym("lbl"), cb_zero], __th_22)
        __th_24 = cons([sym("add-i12"), 10, 28, 2], __th_23)
        __th_25 = cons([sym("add-i"), 10, 10, 512], __th_24)
        __th_26 = cons([sym("lbl"), cb_push], __th_25)
        __th_27 = cons([sym("str-x"), 9, 10, 0], __th_26)
        __th_28 = cons([sym("str-x"), 29, 10, 8], __th_27)
        __th_29 = cons([sym("add-i"), 16, 31, 0], __th_28)
        __th_30 = cons([sym("str-x"), 16, 10, 16], __th_29)
        __th_31 = cons([sym("adr-lbl"), 16, "rt_bad_ret"], __th_30)
        __th_32 = cons([sym("str-x"), 16, 10, 24], __th_31)
        __th_33 = cons([sym("str-x"), 10, 28, 208], __th_32)
        __th_34 = cons([sym("lbl"), body_lbl], __th_33)
        return xa_be_a64_tramp_clear_err_onto(lib_p, lse_p, (".Ltramp_clre_" + c_sym), (".Ltramp_retre_" + c_sym), __th_34)

# Emit AArch64 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
# When `out-p == 'size` (`-Os`), emits one compact call to `__xa_a64_tramp_exit_os`.
# local
def xa_be_a64_tramp_exit_onto(c_sym, tc_specs, base, reent_off, lib_p, lse_p, out_p, acc):
    if al_eq(out_p, sym("size")):
        __th_1 = acc
        __th_2 = xa_be_a64_emit_add_off_onto(9, 31, al_wrap((base + 288)), 17, __th_1)
        return cons([sym("bl"), "__xa_a64_tramp_exit_os"], __th_2)
    else:
        reent_ex = (".Ltramp_rex_" + c_sym)
        cln_f = (".Ltramp_clnf_" + c_sym)
        cln_r = (".Ltramp_clnr_" + c_sym)
        epi_ok = (".Ltramp_epok_" + c_sym)
        __th_1 = acc
        __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, reent_off, 17, __th_1)
        __th_3 = cons([sym("cbnz"), 16, reent_ex], __th_2)
        __th_4 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70064, 17, __th_3)
        __th_5 = cons([sym("cbz"), 16, cln_f], __th_4)
        __th_6 = cons([sym("movz"), 0, 0, 0], __th_5)
        __th_7 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_6)
        __th_8 = cons([sym("lbl"), cln_f], __th_7)
        __th_9 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 208, 17, __th_8)
        __th_10 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 200, 17, __th_9)
        __th_11 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 224, 17, __th_10)
        __th_12 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 304)), 17, __th_11)
        __th_13 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 320, 17, __th_12)
        __th_14 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 312)), 17, __th_13)
        __th_15 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 504, 17, __th_14)
        __th_16 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 368)), 17, __th_15)
        __th_17 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 65496, 17, __th_16)
        __th_18 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 384)), 17, __th_17)
        __th_19 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 216, 17, __th_18)
        __th_20 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70040, 17, __th_19)
        __th_21 = cons([sym("b"), epi_ok], __th_20)
        __th_22 = cons([sym("lbl"), reent_ex], __th_21)
        __th_23 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 400)), 17, __th_22)
        __th_24 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70064, 17, __th_23)
        __th_25 = cons([sym("cmp-r"), 16, 0], __th_24)
        __th_26 = cons([sym("bcond"), "eq", cln_r], __th_25)
        __th_27 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_26)
        __th_28 = cons([sym("lbl"), cln_r], __th_27)
        __th_29 = xa_be_a64_tramp_rest_tc_opt(tc_specs, base, out_p, __th_28)
        __th_30 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_29)
        __th_31 = cons([sym("sub-i"), 16, 16, 1], __th_30)
        __th_32 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_31)
        __th_33 = cons([sym("lbl"), epi_ok], __th_32)
        __th_34 = xa_be_a64_tramp_clear_err_onto(lib_p, lse_p, (".Ltramp_clrx_" + c_sym), (".Ltramp_retrx_" + c_sym), __th_33)
        __th_35 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_34)
        return xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_35)

# Emit AArch64 nogc fast and reentrant catch handlers (never restores staged incoming volatile lanes).
# When `out-p == 'size` (`-Os`), emits one compact catch stub calling `__xa_a64_tramp_catch_os`.
# local
def xa_be_a64_tramp_catch_onto(c_sym, tc_specs, base, ret_ty, on_err, out_p, epi_lbl, acc):
    catch_f = (".Ltramp_catf_" + c_sym)
    catch_r = (".Ltramp_catr_" + c_sym)
    if al_eq(out_p, sym("size")):
        __th_1 = acc
        __th_2 = cons([sym("lbl"), catch_r], __th_1)
        __th_3 = xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_2)
        __th_4 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_3)
        __th_5 = cons([sym("add-i"), 31, 16, 0], __th_4)
        __th_6 = xa_be_a64_emit_add_off_onto(9, 31, al_wrap((base + 288)), 17, __th_5)
        __th_7 = cons([sym("bl"), "__xa_a64_tramp_catch_os"], __th_6)
        __th_8 = xa_be_a64_tramp_err_ret(ret_ty, on_err, __th_7)
        return cons([sym("b"), epi_lbl], __th_8)
    else:
        __th_1 = acc
        __th_2 = cons([sym("lbl"), catch_f], __th_1)
        __th_3 = cons([sym("movz"), 19, 7, 0], __th_2)
        __th_4 = cons([sym("movz"), 20, 7, 0], __th_3)
        __th_5 = cons([sym("movz"), 21, 7, 0], __th_4)
        __th_6 = cons([sym("movz"), 22, 7, 0], __th_5)
        __th_7 = xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_6)
        __th_8 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_7)
        __th_9 = cons([sym("add-i"), 31, 16, 0], __th_8)
        __th_10 = cons([sym("bl"), "rt_ffi_set_last_err_val"], __th_9)
        __th_11 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 368)), 17, __th_10)
        __th_12 = cons([sym("movz"), 1, 1, 0], __th_11)
        __th_13 = cons([sym("bl"), "rt_arena_unwind_to_depth"], __th_12)
        __th_14 = cons([sym("movz"), 0, 0, 0], __th_13)
        __th_15 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_14)
        __th_16 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 208, 17, __th_15)
        __th_17 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 63392, 17, __th_16)
        __th_18 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 200, 17, __th_17)
        __th_19 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 224, 17, __th_18)
        __th_20 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 304)), 17, __th_19)
        __th_21 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 320, 17, __th_20)
        __th_22 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 312)), 17, __th_21)
        __th_23 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 504, 17, __th_22)
        __th_24 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 368)), 17, __th_23)
        __th_25 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 65496, 17, __th_24)
        __th_26 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 384)), 17, __th_25)
        __th_27 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 216, 17, __th_26)
        __th_28 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_27)
        __th_29 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_28)
        __th_30 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70040, 17, __th_29)
        __th_31 = xa_be_a64_tramp_err_ret(ret_ty, on_err, __th_30)
        __th_32 = cons([sym("b"), epi_lbl], __th_31)
        __th_33 = cons([sym("lbl"), catch_r], __th_32)
        __th_34 = cons([sym("movz"), 19, 7, 0], __th_33)
        __th_35 = cons([sym("movz"), 20, 7, 0], __th_34)
        __th_36 = cons([sym("movz"), 21, 7, 0], __th_35)
        __th_37 = cons([sym("movz"), 22, 7, 0], __th_36)
        __th_38 = xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_37)
        __th_39 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_38)
        __th_40 = cons([sym("add-i"), 31, 16, 0], __th_39)
        __th_41 = cons([sym("bl"), "rt_ffi_set_last_err_val"], __th_40)
        __th_42 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 368)), 17, __th_41)
        __th_43 = cons([sym("movz"), 1, 1, 0], __th_42)
        __th_44 = cons([sym("bl"), "rt_arena_unwind_to_depth"], __th_43)
        __th_45 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 400)), 17, __th_44)
        __th_46 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_45)
        __th_47 = xa_be_a64_tramp_rest_tc_opt(tc_specs, base, out_p, __th_46)
        __th_48 = cons([sym("movz"), 16, 1, 0], __th_47)
        __th_49 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70048, 17, __th_48)
        __th_50 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_49)
        __th_51 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_50)
        __th_52 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_51)
        __th_53 = cons([sym("sub-i"), 16, 16, 1], __th_52)
        __th_54 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_53)
        __th_55 = xa_be_a64_tramp_err_ret(ret_ty, on_err, __th_54)
        return cons([sym("b"), epi_lbl], __th_55)

# Emit an AArch64 C-ABI entry trampoline (shared by export-c and static ffi-callback thunks) for 0..16 params,
# with explicit `lse-p`, `:on-error` sentinel `on-err`, optional outlined TC helpers (`out-p`), classified-lane
# incoming argument staging, 4-slot fast path (TC[70040]==TC[70072]==TC[70064]==0), and inline TC[70064] guards.
def xa_be_a64_emit_c_tramp_core_lse_err_opt(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p, on_err, out_p):
    m = xa_list_len(params)
    cls_list = xa_be_a64_classify_args(params, tgt_desc, 0)
    gc_bytes = xa_be_a64_align_up(al_wrap((al_wrap((m + 3)) * 8)), 16)
    tramp_fp_off = al_wrap((gc_bytes - 16))
    base = gc_bytes
    frame_sz = al_wrap((base + 432))
    ret_off = al_wrap((base + 408))
    reent_off = al_wrap((base + 416))
    fail_lbl = (".Ltramp_fail_" + c_sym)
    epi_lbl = (".Ltramp_epi_" + c_sym)
    c_gprs = xa_append_fast(
        [cons(29, base), cons(30, al_wrap((base + 8)))],
        xa_be_a64_tramp_reg_pairs(19, 28, al_wrap((base + 16)), None)
    )
    c_fprs = xa_be_a64_tramp_reg_pairs(8, 15, al_wrap((base + 96)), None)
    lmasks = xa_be_a64_tramp_lane_masks(cls_list, 0, 0)
    in_gprs = xa_be_a64_tramp_mask_pairs(head(lmasks), 0, al_wrap((base + 160)), None)
    in_fprs = xa_be_a64_tramp_mask_pairs(tail(lmasks), 0, al_wrap((base + 224)), None)
    tc_specs = xa_be_a64_tramp_tc_specs()
    a0 = [[sym("lbl"), c_sym]]
    a1 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, a0)
    a2 = xa_be_a64_tramp_save_regs(sym("x"), c_gprs, a1)
    a3 = xa_be_a64_tramp_save_regs(sym("d"), c_fprs, a2)
    a4 = xa_be_a64_tramp_save_regs(sym("x"), in_gprs, a3)
    a5 = xa_be_a64_tramp_save_regs(sym("d"), in_fprs, a4)
    a5b = (
        cons([sym("bl"), "rt_lib_attach_tc"], a5)
        if al_truthy(lib_p)
        else xa_be_a64_tramp_sa_tc_onto(c_sym, fail_lbl, a5)
    )
    a6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_4)
                            )(xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_3))
                    )(cons([sym("mov-rr"), 28, 0], __th_2))
            )(cons([sym("cbz"), 0, fail_lbl], __th_1))
    )(a5b)
    a8 = (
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
                                                                            (lambda __th_10: cons([sym("movz"), 22, 7, 0], __th_10))(cons([sym("movz"), 21, 7, 0], __th_9))
                                                                    )(cons([sym("movz"), 20, 7, 0], __th_8))
                                                            )(cons([sym("movz"), 19, 7, 0], __th_7))
                                                    )(xa_be_a64_tramp_init_gc_slots(0, m, __th_6))
                                            )(cons([sym("movz"), 16, 7, 0], __th_5))
                                    )(cons([sym("stur-x"), 16, 29, -8], __th_4))
                            )(xa_be_a64_emit_imm64_onto(16, m, __th_3))
                    )(cons([sym("str-x"), 31, 29, 0], __th_2))
            )(xa_be_a64_emit_add_off_onto(29, 31, tramp_fp_off, 17, __th_1))
    )(a6)
    a9 = xa_be_a64_tramp_entry_onto(c_sym, tc_specs, base, reent_off, lib_p, tgt_desc, lse_p, out_p, a8)
    a10 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_a64_tramp_marshal_ret(ret_ty, ret_off, __th_4)
                            )(cons([sym("bl"), alien_fn], __th_3))
                    )(xa_be_a64_tramp_load_alien_args(0, m, __th_2))
            )(xa_be_a64_tramp_marshal_args_cls(params, cls_list, base, frame_sz, __th_1))
    )(a9)
    a11 = xa_be_a64_tramp_exit_onto(c_sym, tc_specs, base, reent_off, lib_p, lse_p, out_p, a10)
    a12 = (a11 if al_equal(ret_ty, "void") else (xa_be_a64_emit_load_off_onto(sym("d"), 0, 31, ret_off, 17, a11) if al_equal(ret_ty, "f64") else (xa_be_a64_emit_load_off_onto(sym("s"), 0, 31, ret_off, 17, a11) if al_equal(ret_ty, "f32") else xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, ret_off, 17, a11))))
    a13 = cons([sym("b"), epi_lbl], a12)
    a14 = xa_be_a64_tramp_catch_onto(c_sym, tc_specs, base, ret_ty, on_err, out_p, epi_lbl, a13)
    a15 = (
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
                                                            cons([sym("ret")], __th_7)
                                                    )(xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_6))
                                            )(xa_be_a64_tramp_load_regs(sym("x"), c_gprs, __th_5))
                                    )(xa_be_a64_tramp_load_regs(sym("d"), c_fprs, __th_4))
                            )(cons([sym("lbl"), epi_lbl], __th_3))
                    )(xa_be_a64_tramp_err_ret(ret_ty, on_err, __th_2))
            )(cons([sym("lbl"), fail_lbl], __th_1))
    )(a14)
    return reverse(a15)

# Emit a self-contained AArch64 C-ABI entry trampoline with explicit `lse-p` and `:on-error` sentinel `on-err`.
def xa_be_a64_emit_c_tramp_core_lse_err(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p, on_err):
    return xa_be_a64_emit_c_tramp_core_lse_err_opt(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p, on_err, None)

# Emit an AArch64 C-ABI entry trampoline with explicit `lse-p` and default zero error sentinel.
def xa_be_a64_emit_c_tramp_core_lse(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p):
    return xa_be_a64_emit_c_tramp_core_lse_err(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p, 0)

# Qualify AAPCS64 register-only FFI signatures: <= 8 GPR (int/ptr/bool) and <= 8 FPR (`f64`) params,
# returning `i64`/`int`/`bool`/`void`/`f64`.
def xa_be_a64_leaf_sig_ok_2(params, ret_ty, ng, nf):
    if (params is None):
        return xa_be_a64_in_list_p(ret_ty, ["i64", "int", "bool", "void", "f64"])
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return (xa_be_a64_leaf_sig_ok_2(tail(params), ret_ty, ng, al_wrap((nf + 1))) if (nf < 8) else None)
        elif (al_truthy(xa_be_x64_leaf_int_fty_p(fty)) or al_equal(fty, "bool")):
            return (xa_be_a64_leaf_sig_ok_2(tail(params), ret_ty, al_wrap((ng + 1)), nf) if (ng < 8) else None)
        else:
            return None

# Qualify AAPCS64 register-only FFI signatures starting from GPR count `n` and 0 FPRs.
def xa_be_a64_leaf_sig_ok_p(params, ret_ty, n):
    return xa_be_a64_leaf_sig_ok_2(params, ret_ty, n, 0)

# Record which GPR argument registers the C entry will initialize to tagged fixnums (skipping `f64` params).
def xa_be_a64_leaf_fix_regs(params, i, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return xa_be_a64_leaf_fix_regs(tail(params), i, acc)
        elif al_truthy(xa_be_leaf_tagged_fty_p(fty)):
            return xa_be_a64_leaf_fix_regs(tail(params), al_wrap((i + 1)), cons(i, acc))
        else:
            return xa_be_a64_leaf_fix_regs(tail(params), al_wrap((i + 1)), acc)

# Identify the only removable stack check: the canonical frameless check, at
# entry. A sized guard, or this sequence anywhere else, remains a proof failure.
def xa_be_a64_leaf_stack_tail(xs):
    if (al_equal(head(xs), [sym("ldr-x"), 16, 28, 504]) and
        al_equal(nth(1, xs), [sym("cmp-sp"), 31, 16]) and
        al_equal(nth(2, xs), [sym("bcond"), "ls", "rt_sb_stack_err"])):
        return tail(tail(tail(xs)))
    else:
        return xs

# Remove only entry tag-check branches on proven fixnum arguments/copies.
# Do not carry facts beyond the straight-line prefix. The MIR walk below
# starts with *no* valid NZCV or scratch values, including any from a removed guard.
def xa_be_a64_leaf_strip_head(xs, fixr, acc):
    ins = head(xs)
    op = head(ins)
    r = nth(1, ins)
    next = nth(1, xs)
    if (al_eq(op, sym("tst-bm")) and
        al_equal(ins, [sym("tst-bm"), r, 0, 2]) and
        al_truthy(xa_be_a64_in_list_p(r, fixr)) and
        al_eq(head(next), sym("bcond")) and
        al_equal(nth(1, next), "ne")):
        return xa_be_a64_leaf_strip_head(tail(tail(xs)), fixr, acc)
    elif al_eq(op, sym("mov-rr")):
        new = xa_be_x64_leaf_drop_reg(r, fixr, None)
        return xa_be_a64_leaf_strip_head(tail(xs), (cons(r, new) if al_truthy(xa_be_a64_in_list_p(nth(2, ins), fixr)) else new), cons(ins, acc))
    else:
        return xa_rev_prepend(acc, xs)

# Index actual branch targets and reject duplicate label spellings even when
# their underlying IR atoms differ. The removed function entry is never a target.
def xa_be_a64_leaf_labels(xs, i, lm, spellings):
    if (xs is None):
        return lm
    elif al_eq(head(head(xs)), sym("lbl")):
        l = nth(1, head(xs))
        s = str(l)
        if ((l is None) or (s in spellings) or (not al_equal(head(xs), [sym("lbl"), l]))):
            return sym("fail")
        else:
            return xa_be_a64_leaf_labels(tail(xs), al_wrap((i + 1)), map_put(lm, l, i), map_put(spellings, s, True))
    else:
        return xa_be_a64_leaf_labels(tail(xs), al_wrap((i + 1)), lm, spellings)

# Map A64 condition codes to the NZCV bits they can observe (bits 23..20).
# Treat unsupported conditions as proof failures, not as flag-preserving ops.
def xa_be_a64_leaf_cc_mask(cc):
    if (al_equal(cc, "eq") or al_equal(cc, "ne")):
        return 4194304
    elif al_truthy(xa_be_a64_in_list_p(cc, ["cs", "hs", "cc", "lo"])):
        return 2097152
    elif (al_equal(cc, "mi") or al_equal(cc, "pl")):
        return 8388608
    elif (al_equal(cc, "vs") or al_equal(cc, "vc")):
        return 1048576
    elif (al_equal(cc, "hi") or al_equal(cc, "ls")):
        return 6291456
    elif (al_equal(cc, "ge") or al_equal(cc, "lt")):
        return 9437184
    elif (al_equal(cc, "gt") or al_equal(cc, "le")):
        return 13631488
    else:
        return -1

# Prove a read uses an initialized x0..x17, or the zero register only in an
# encoding field that cannot denote SP. A64 position 31 is not uniformly XZR.
def xa_be_a64_leaf_read_p(r, defs, zr_p):
    return al_or(
        (al_equal(r, 31) if al_truthy(zr_p) else None),
        lambda: (
            numberp(r) and
            (
                al_bool((r >= 0)) and
                (al_bool((r <= 17)) and al_bool((not al_num_eq((defs & al_wrap((1 << (r & 63)))), 0))))
            )
        )
    )

# Check the read operands of a whitelist entry, each identified by MIR position.
def xa_be_a64_leaf_reads_p(ins, positions, defs, zr_p):
    return (
        True
        if (positions is None)
        else (
            xa_be_a64_leaf_reads_p(ins, tail(positions), defs, zr_p)
            if al_truthy(xa_be_a64_leaf_read_p(nth(head(positions), ins), defs, zr_p))
            else None
        )
    )

# Check one opcode's exact shape and operand positions, and generate its
# definite writes. Reading flags is checked before, never after, defining them.
def xa_be_a64_leaf_transfer(ins, defs, arity, reads, zr_p, write_p, cc_pos, flags_def):
    dst = nth(1, ins)
    cc = (xa_be_a64_leaf_cc_mask(nth(cc_pos, ins)) if al_truthy(cc_pos) else 0)
    if (al_num_eq(xa_list_len(ins), arity) and
        ((not al_truthy(write_p)) or (numberp(dst) and (dst >= 0) and (dst <= 17))) and
        (cc >= 0) and
        al_num_eq((cc & defs), cc) and
        al_truthy(xa_be_a64_leaf_reads_p(ins, reads, defs, zr_p))):
        return (defs | al_wrap((flags_def + (al_wrap((1 << (dst & 63))) if al_truthy(write_p) else 0))))
    else:
        return sym("fail")

# True when `r` is an AAPCS64 caller-saved volatile FPR (`d0..d7` or `d16..d31`; `d8..d15` are callee-saved).
def xa_be_a64_leaf_fpr_ok_p(r):
    return (
        numberp(r) and
        ((al_bool((r >= 0)) and al_bool((r <= 7))) or (al_bool((r >= 16)) and al_bool((r <= 31))))
    )

# Prove an FPR read uses an initialized volatile `d0..d7` or `d16..d31` (tracked in bits 24..55 of `defs`).
def xa_be_a64_leaf_fread_p(r, defs):
    return (
        al_bool((not al_num_eq((defs & al_wrap((1 << (al_wrap((24 + r)) & 63)))), 0)))
        if al_truthy(xa_be_a64_leaf_fpr_ok_p(r))
        else None
    )

# Tail-recursively check FPR read operands at MIR positions `positions`.
def xa_be_a64_leaf_freads_p(ins, positions, defs):
    if (positions is None):
        return True
    elif al_truthy(xa_be_a64_leaf_fread_p(nth(head(positions), ins), defs)):
        return xa_be_a64_leaf_freads_p(ins, tail(positions), defs)
    else:
        return None

# Check one scalar FP MIR instruction's shape, GPR/FPR reads, condition code, and definite GPR/FPR/NZCV writes.
def xa_be_a64_leaf_ftransfer(ins, defs, arity, greads, freads, zr_p, wkind, cc_pos, flags_def):
    dst = nth(1, ins)
    cc = (xa_be_a64_leaf_cc_mask(nth(cc_pos, ins)) if al_truthy(cc_pos) else 0)
    w_ok = (True if (wkind is None) else (xa_be_a64_leaf_fpr_ok_p(dst) if al_eq(wkind, sym("fpr")) else (numberp(dst) and (al_bool((dst >= 0)) and al_bool((dst <= 17))))))
    w_bit = (0 if (wkind is None) else (al_wrap((1 << (al_wrap((24 + dst)) & 63))) if al_eq(wkind, sym("fpr")) else al_wrap((1 << (dst & 63)))))
    if (al_num_eq(xa_list_len(ins), arity) and
        al_truthy(w_ok) and
        (cc >= 0) and
        al_num_eq((cc & defs), cc) and
        al_truthy(xa_be_a64_leaf_reads_p(ins, greads, defs, zr_p)) and
        al_truthy(xa_be_a64_leaf_freads_p(ins, freads, defs))):
        return (defs | al_wrap((flags_def + w_bit)))
    else:
        return sym("fail")

# MIR allowlist, with explicit architectural read/write fields. No framing,
# SP, platform register x18, TC, callee-saved GPR/FPR (`x19..x30`, `d8..d15`),
# memory (except `rt_val_t`), call, indirect control flow, division, or syscall.
def xa_be_a64_leaf_mins(ins, defs):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("lbl")):
        return defs
    elif al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("ret")):
        return xa_be_a64_leaf_transfer(ins, defs, 1, None, None, None, None, 0)
    elif al_equal(__xar_case_k, sym("b")):
        return xa_be_a64_leaf_transfer(ins, defs, 2, None, None, None, None, 0)
    elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")):
        return xa_be_a64_leaf_transfer(ins, defs, 3, None, None, None, 1, 0)
    elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")):
        return xa_be_a64_leaf_transfer(ins, defs, 3, [1], None, None, None, 0)
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, [1], None, None, None, 0)
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, None, None, True, None, 0)
    elif al_equal(__xar_case_k, sym("movk")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, [1], None, True, None, 0)
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")):
        return xa_be_a64_leaf_transfer(ins, defs, 3, [2], None, True, None, 0)
    elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("ror-i32")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, [2], None, True, None, 0)
    elif al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")):
        return xa_be_a64_leaf_transfer(ins, defs, 5, [2], None, True, None, 0)
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, [2, 3], True, True, None, 0)
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return xa_be_a64_leaf_transfer(ins, defs, 5, [2, 3, 4], True, True, None, 0)
    elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")):
        return xa_be_a64_leaf_transfer(ins, defs, 5, [2, 3], True, True, None, 0)
    elif al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, [2, 3], True, True, None, 15728640)
    elif al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, [2], None, True, None, 15728640)
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")):
        return xa_be_a64_leaf_transfer(ins, defs, (4 if al_truthy(xa_be_a64_in_list_p(head(ins), [sym("tst-bm"), sym("tst-bm0")])) else 3), [1], None, None, None, 15728640)
    elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("tst-r")):
        return xa_be_a64_leaf_transfer(ins, defs, 3, [1, 2], True, None, None, 15728640)
    elif al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return xa_be_a64_leaf_transfer(ins, defs, 4, [1, 2], True, None, None, 15728640)
    elif al_equal(__xar_case_k, sym("ccmp-i")):
        return xa_be_a64_leaf_transfer(ins, defs, 5, [1], True, None, 4, 15728640)
    elif al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")):
        return xa_be_a64_leaf_transfer(ins, defs, 5, [2, 3], True, True, 4, 0)
    elif al_equal(__xar_case_k, sym("cset")):
        return xa_be_a64_leaf_transfer(ins, defs, 3, None, None, True, 2, 0)
    elif al_equal(__xar_case_k, sym("adr-ldr-x")):
        if al_equal(nth(2, ins), "rt_val_t"):
            return xa_be_a64_leaf_transfer(ins, defs, 3, None, None, True, None, 0)
        else:
            return sym("fail")
    elif al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")):
        return xa_be_a64_leaf_ftransfer(ins, defs, 4, None, [2, 3], None, sym("fpr"), None, 0)
    elif al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmov-dd")):
        return xa_be_a64_leaf_ftransfer(ins, defs, 3, None, [2], None, sym("fpr"), None, 0)
    elif al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")):
        return xa_be_a64_leaf_ftransfer(ins, defs, 5, None, [2, 3, 4], None, sym("fpr"), None, 0)
    elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
        return xa_be_a64_leaf_ftransfer(ins, defs, 3, [2], None, True, sym("fpr"), None, 0)
    elif al_equal(__xar_case_k, sym("fmov-xd")):
        return xa_be_a64_leaf_ftransfer(ins, defs, 3, None, [2], None, sym("gpr"), None, 0)
    elif al_equal(__xar_case_k, sym("fcmp-d")):
        return xa_be_a64_leaf_ftransfer(ins, defs, 3, None, [1, 2], None, None, None, 15728640)
    elif al_equal(__xar_case_k, sym("fcsel-d")):
        return xa_be_a64_leaf_ftransfer(ins, defs, 5, None, [2, 3], None, sym("fpr"), 4, 0)
    else:
        return sym("fail")

# Locate the direct branch label; all other instructions fall through or return.
def xa_be_a64_leaf_branch_pos(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("b")):
        return 1
    elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")):
        return 2
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
        return 3
    else:
        return None

# Prove reachable instructions and join their definitely initialized GPRs and
# individual NZCV bits by intersection. Flags and scratch cannot come from C,
# a removed check, or only one predecessor. Back edges must satisfy the same
# proof; a branch outside the clone or a reachable falloff fails closed.
def xa_be_a64_leaf_mir_ok_p(code, labels, wl, seen, ret_ty):
    if (wl is None):
        return seen
    else:
        pc = head(head(wl))
        incoming = tail(head(wl))
        old = seen.get(pc)
        defs = (incoming if (old is None) else (old & incoming))
        if ((pc is None) or (pc >= al_len(code))):
            return sym("fail")
        elif al_equal(defs, old):
            return xa_be_a64_leaf_mir_ok_p(code, labels, tail(wl), seen, ret_ty)
        else:
            ins = al_at(code, pc)
            op = head(ins)
            dst = xa_be_a64_leaf_branch_pos(op)
            next = xa_be_a64_leaf_mins(ins, defs)
            target = (labels.get(nth(dst, ins)) if al_truthy(dst) else None)
            seen1 = map_put(seen, pc, defs)
            if (al_eq(next, sym("fail")) or (al_truthy(dst) and (target is None))):
                return sym("fail")
            elif al_eq(op, sym("ret")):
                if al_truthy((True if al_equal(ret_ty, "void") else (xa_be_a64_leaf_fread_p(0, defs) if al_equal(ret_ty, "f64") else xa_be_a64_leaf_read_p(0, defs, None)))):
                    return xa_be_a64_leaf_mir_ok_p(code, labels, tail(wl), seen1, ret_ty)
                else:
                    return sym("fail")
            else:
                return xa_be_a64_leaf_mir_ok_p(code, labels, (
                    lambda fall:
                        (cons(cons(target, next), fall) if al_truthy(dst) else fall)
                )((tail(wl) if al_eq(op, sym("b")) else cons(cons(al_wrap((pc + 1)), next), tail(wl)))), seen1, ret_ty)

# Allocate private labels by instruction index, independent of source spelling.
def xa_be_a64_leaf_label(pfx, pc):
    return (pfx + str(pc))

# Copy only verified instructions. Short local branches are in range by the
# clone size cap; no linker veneers or encoder scratch operands are needed.
def xa_be_a64_leaf_emit(code, i, labels, seen, pfx, ret_ty, acc):
    if (i >= al_len(code)):
        return reverse(acc)
    else:
        ins = al_at(code, i)
        op = head(ins)
        pos = xa_be_a64_leaf_branch_pos(op)
        l = (xa_be_a64_leaf_label(pfx, labels.get(nth(pos, ins))) if al_truthy(pos) else None)
        a = (acc if (not (i in seen)) else (cons([sym("lbl"), xa_be_a64_leaf_label(pfx, i)], acc) if al_eq(op, sym("lbl")) else (cons([sym("b"), l], acc) if al_eq(op, sym("b")) else (cons(
            [
                (lambda __xar_k: (sym("bcond") if al_equal(__xar_k, sym("bcond-far")) else (sym("cbz") if al_equal(__xar_k, sym("cbz-far")) else (sym("cbnz") if al_equal(__xar_k, sym("cbnz-far")) else op))))(op),
                nth(1, ins),
                l
            ],
            acc
        ) if al_truthy(xa_be_a64_in_list_p(
            op,
            [sym("bcond"), sym("bcond-far"), sym("cbz"), sym("cbnz"), sym("cbz-far"), sym("cbnz-far")]
        )) else (cons(
            [
                (
                    sym("tbz")
                    if al_truthy(xa_be_a64_in_list_p(op, [sym("tbz"), sym("tbz-far")]))
                    else sym("tbnz")
                ),
                nth(1, ins),
                nth(2, ins),
                l
            ],
            acc
        ) if (not (pos is None)) else (cons(
            ins,
            (cons([sym("sbfm"), 0, 0, 3, 63], acc) if (al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")) else (cons([sym("cset"), 0, "ne"], cons([sym("cmp-i"), 0, 7], acc)) if al_equal(ret_ty, "bool") else acc))
        ) if al_eq(op, sym("ret")) else cons(ins, acc)))))))
        return xa_be_a64_leaf_emit(code, al_wrap((i + 1)), labels, seen, pfx, ret_ty, a)

# Omit only the exact single-value return bookkeeping, which the C ABI cannot
# observe. Its reads and all other TC stores remain forbidden.
def xa_be_a64_leaf_strip_mv(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), [sym("str-x"), 31, 28, 224]):
        return xa_be_a64_leaf_strip_mv(tail(xs), acc)
    else:
        return xa_be_a64_leaf_strip_mv(tail(xs), cons(head(xs), acc))

# Drop zero-byte `-g` DWARF statement/marker labels (`xdbg_*`) before cloning so
# `-g` and non-`-g` builds produce byte-identical leaf clones (any branch to a
# stripped label fails closed in `xa-be-a64-leaf-mir-ok-p`).
def xa_be_a64_leaf_strip_dbg(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(head(xs)) and
        al_eq(head(head(xs)), sym("lbl")) and
        stringp(nth(1, head(xs))) and
        al_truthy(xa_dw_prefix_p(nth(1, head(xs)), "xdbg_"))):
        return xa_be_a64_leaf_strip_dbg(tail(xs), acc)
    else:
        return xa_be_a64_leaf_strip_dbg(tail(xs), cons(head(xs), acc))

# Verify and clone the compiled body with `ngpr` GPR and `nfpr` FPR inputs, or decline cleanly.
def xa_be_a64_leaf_clone_fp(ir, flbl, c_sym, fixr, ngpr, nfpr, ret_ty):
    rest = (
        xa_be_a64_leaf_strip_dbg(tail(ir), None)
        if (pairp(ir) and al_equal(head(ir), [sym("lbl"), flbl]))
        else sym("fail")
    )
    if ((not al_eq(rest, sym("fail"))) and (xa_list_len(rest) <= 2048)):
        body = xa_be_a64_leaf_strip_head(xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(rest), None), fixr, None)
        labels = xa_be_a64_leaf_labels(body, 0, {}, map_put({}, str(flbl), True))
        code = xa_air_list_to_vec(body)
        init_defs = (al_wrap((al_wrap((1 << (ngpr & 63))) - 1)) | al_wrap((al_wrap((al_wrap((1 << (nfpr & 63))) - 1)) << 24)))
        seen = (
            sym("fail")
            if al_eq(labels, sym("fail"))
            else xa_be_a64_leaf_mir_ok_p(code, labels, [cons(0, init_defs)], {}, ret_ty)
        )
        if al_eq(seen, sym("fail")):
            return None
        else:
            return xa_be_a64_leaf_emit(code, 0, labels, seen, (".Llf_a64_" + str(al_len(c_sym)) + "_" + c_sym + "_"), ret_ty, [[sym("lbl"), (".Lleaf_a64_" + c_sym)]])
    else:
        return None

# Verify and clone an integer/bool compiled body (zero FPR inputs) or decline without changing the export.
def xa_be_a64_leaf_clone(ir, flbl, c_sym, fixr, nargs, ret_ty):
    return xa_be_a64_leaf_clone_fp(ir, flbl, c_sym, fixr, nargs, 0, ret_ty)

# Reject out-of-range integer/pointer args before touching any incoming C
# register (`f64` params stay in `d0..d7` without advancing GPR index `i`).
def xa_be_a64_leaf_check_args(ps, i, slow, acc):
    if (ps is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(ps))
        if al_equal(fty, "f64"):
            return xa_be_a64_leaf_check_args(tail(ps), i, slow, acc)
        else:
            a = (cons([sym("bcond"), "ne", slow], cons([sym("cmp-r"), i, 9], cons([sym("sbfm"), 9, i, 0, 60], acc))) if (al_equal(fty, "i64") or al_equal(fty, "int")) else (cons(
                [sym("cbnz"), 9, slow],
                cons(
                    [
                        sym("ubfm"),
                        9,
                        i,
                        (56 if (al_equal(fty, "leaf-ptr56") or al_equal(fty, "leaf-rawptr56")) else 60),
                        63
                    ],
                    acc
                )
            ) if (al_equal(fty, "u64") or
                al_equal(fty, "c-ptr") or
                al_equal(fty, "leaf-ptr56") or
                al_equal(fty, "leaf-rawptr56")) else acc))
            return xa_be_a64_leaf_check_args(tail(ps), al_wrap((i + 1)), slow, a)

# Tag the integer/bool scalars after the last possible fallback (`f64` params stay raw in `d0..d7`).
def xa_be_a64_leaf_tag_args(ps, i, acc):
    if (ps is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(ps))
        if al_equal(fty, "f64"):
            return xa_be_a64_leaf_tag_args(tail(ps), i, acc)
        else:
            a = ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            cons([sym("csel"), i, 9, 10, "ne"], __th_4)
                                    )(cons([sym("tst-bm"), i, 0, 7], __th_3))
                            )(cons([sym("movz"), 10, 7, 0], __th_2))
                    )(cons([sym("adr-ldr-x"), 9, "rt_val_t"], __th_1))
            )(acc) if al_equal(fty, "bool") else (cons([sym("ubfm"), i, i, 61, 60], cons([sym("sbfm"), i, i, 0, 31], acc)) if al_equal(fty, "i32") else (cons([sym("ubfm"), i, i, 61, 31], acc) if al_equal(fty, "u32") else (acc if (al_equal(fty, "leaf-raw64") or al_equal(fty, "leaf-rawptr56")) else (cons([sym("cset"), i, "ne"], cons([sym("tst-bm"), i, 0, 7], acc)) if al_equal(fty, "leaf-rawbool") else cons([sym("ubfm"), i, i, 61, 60], acc))))))
            return xa_be_a64_leaf_tag_args(tail(ps), al_wrap((i + 1)), a)

# Leading entry label of compiled AArch64 IR list `ir` (skipping any leading alignment directives before `('lbl l)`).
def xa_be_a64_leaf_first_lbl(ir):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_eq(head(head(ir)), sym("lbl")) and stringp(nth(1, head(ir)))):
        return nth(1, head(ir))
    elif (pairp(head(ir)) and
        al_truthy(xa_be_x64_leaf_in_p(
            head(head(ir)),
            [sym("align"), sym("align8"), sym("align16"), sym("align32"), sym("p2align")]
        ))):
        return xa_be_a64_leaf_first_lbl(tail(ir))
    else:
        return None

# Pair each AIR function with its emitted AArch64 body, keyed by the backend
# entry label so the C declaration cannot pick a different implementation.
def xa_be_a64_leaf_index(funcs, irs, idx):
    if ((funcs is None) or (irs is None)):
        return idx
    else:
        ir = head(irs)
        l = xa_be_a64_leaf_first_lbl(ir)
        return xa_be_a64_leaf_index(tail(funcs), tail(irs), (map_put(idx, l, (None if (l in idx) else cons(head(funcs), ir))) if stringp(l) else idx))

# Build the verified AArch64 register-only leaf body clone of export d (target label flbl) from idx as
# `(clone . tags)` (tags nil for the int-only path), or nil. Unified clones holding a `(trap "leaf_bail")` decline:
# lowering it needs the explicit internal clone context of the framed Tier-2 codegen (Section 3.5).
def xa_be_a64_leaf_clone_try_tags(d, flbl, idx):
    hit = (None if (idx is None) else idx.get(flbl))
    c_sym = xa_ffi_exp_c_sym(d)
    ps = xa_ffi_exp_params(d)
    rt = str(xa_ffi_exp_ret(d))
    has_f64 = (True if al_equal(rt, "f64") else xa_be_leaf_has_f64_p(ps))
    ok_hdr = (
        (
            al_equal(string_downcase(str(xa_air_fn_name(head(hit)))), string_downcase(str(xa_ffi_exp_alien_fn(d))))
            if al_truthy(xa_be_a64_leaf_sig_ok_p(ps, rt, 0))
            else None
        )
        if pairp(hit)
        else None
    )
    if (not al_truthy(ok_hdr)):
        return None
    elif al_truthy(has_f64):
        u = xa_be_leaf_unbox_air_tags(head(hit), ps, rt)
        cl = (
            None
            if ((u is None) or al_truthy(xa_be_leaf_fn_has_bail_p(head(u))))
            else xa_be_a64_leaf_compile_clone_tags(head(u), flbl, c_sym, ps, tail(u))
        )
        if (cl is None):
            return None
        else:
            return cons(cl, tail(u))
    elif al_truthy(xa_be_x64_leaf_air_ok_p(head(hit), ps, rt)):
        cl = xa_be_a64_leaf_clone(tail(hit), flbl, c_sym, xa_be_a64_leaf_fix_regs(ps, 0, None), xa_list_len(ps), rt)
        if (cl is None):
            return None
        else:
            return cons(cl, None)
    else:
        return None

# Legacy clone entry for the shared freestanding trampoline (packs arguments without representation tags).
def xa_be_a64_leaf_clone_try(d, flbl, idx):
    r = xa_be_a64_leaf_clone_try_tags(d, flbl, idx)
    if (pairp(r) and al_truthy(xa_be_leaf_legacy_tags_p(tail(r)))):
        return head(r)
    else:
        return None

# Keep the ordinary trampoline unless both independent proofs pass (target-aware entry for Wave 4A-3).
def xa_be_a64_leaf_tramp_td(d, flbl, idx, general, td):
    return xa_be_a64_leaf_tramp3_try_td(d, flbl, idx, general, td)

# Load a 128-bit constant `{lo, hi}` into vector register `vd` using scratch `x9`, `x10`, `v23`.
# local
def xa_a64md_load_q(acc, vd, lo, hi):
    __th_1 = xa_be_a64_emit_imm64_onto(9, lo, acc)
    __th_2 = xa_be_a64_emit_imm64_onto(10, hi, __th_1)
    __th_3 = cons([sym("fmov-dx"), vd, 9], __th_2)
    __th_4 = cons([sym("fmov-dx"), 23, 10], __th_3)
    return cons([sym("v-zip1-d"), vd, vd, 23], __th_4)

# Store little-endian 32-bit words `ws` onto `[sp + off]` using scratch `x12`.
# local
def xa_a64md_stack_u32s(acc, ws, off):
    if (ws is None):
        return acc
    else:
        return xa_a64md_stack_u32s(cons([sym("str-w"), 12, 31, off], xa_be_a64_emit_imm64_onto(12, head(ws), acc)), tail(ws), (off + 4))

# Emit `rt_media_hw_probe(x0=envp) -> x0`: checks `ALIEN_NO_HW_MEDIA=1` and Linux `AT_HWCAP` bits 1 (ASIMD -> 5)
# and 4 (PMULL -> 7); returns 1 when envp is null or disabled.
# local
def xa_a64md_probe_ir(lbl):
    a0 = xa_a64md_stack_u32s(cons([sym("sub-i"), 31, 31, 32], [[sym("lbl"), lbl]]), [1162431553, 1330536270, 1599555679, 1229210957, 3226945], 0)
    return reverse((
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
                                                                                                                                                                                                                                                                            (lambda __th_34: cons([sym("ret")], __th_34))(cons([sym("str-x"), 31, 28, 224], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 31, 31, 32], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".La_md_ret"], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("movz"), 0, 7, 0], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("tbz"), 11, 4, ".La_md_ret"], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("movz"), 0, 5, 0], __th_28))
                                                                                                                                                                                                                            )(cons([sym("tbz"), 11, 1, ".La_md_ret"], __th_27))
                                                                                                                                                                                                                    )(cons([sym("bcond"), "ne", ".La_md_aux"], __th_26))
                                                                                                                                                                                                            )(cons([sym("cmp-i"), 10, 16], __th_25))
                                                                                                                                                                                                    )(cons([sym("cbz"), 10, ".La_md_ret"], __th_24))
                                                                                                                                                                                            )(cons([sym("add-i"), 9, 9, 16], __th_23))
                                                                                                                                                                                    )(cons([sym("ldr-x"), 11, 9, 8], __th_22))
                                                                                                                                                                            )(cons([sym("ldr-x"), 10, 9, 0], __th_21))
                                                                                                                                                                    )(cons([sym("lbl"), ".La_md_aux"], __th_20))
                                                                                                                                                            )(cons([sym("b"), ".La_md_ret"], __th_19))
                                                                                                                                                    )(cons([sym("bcond"), "lo", ".La_md_cmp"], __th_18))
                                                                                                                                            )(cons([sym("cmp-i"), 11, 20], __th_17))
                                                                                                                                    )(cons([sym("add-i"), 11, 11, 1], __th_16))
                                                                                                                            )(cons([sym("add-i"), 10, 10, 1], __th_15))
                                                                                                                    )(cons([sym("cbz"), 13, ".La_md_ret"], __th_14))
                                                                                                            )(cons([sym("bcond"), "ne", ".La_md_env"], __th_13))
                                                                                                    )(cons([sym("cmp-r"), 12, 13], __th_12))
                                                                                            )(cons([sym("ldr-rb"), 13, 31, 11, 0], __th_11))
                                                                                    )(cons([sym("ldr-b"), 12, 10, 0], __th_10))
                                                                            )(cons([sym("lbl"), ".La_md_cmp"], __th_9))
                                                                    )(cons([sym("movz"), 11, 0, 0], __th_8))
                                                            )(cons([sym("cbz"), 10, ".La_md_aux"], __th_7))
                                                    )(cons([sym("add-i"), 9, 9, 8], __th_6))
                                            )(cons([sym("ldr-x"), 10, 9, 0], __th_5))
                                    )(cons([sym("lbl"), ".La_md_env"], __th_4))
                            )(cons([sym("cbz"), 9, ".La_md_ret"], __th_3))
                    )(cons([sym("movz"), 0, 1, 0], __th_2))
            )(cons([sym("mov-rr"), 9, 0], __th_1))
    )(a0))

# Fold one 128-bit PMULL accumulator `v` by key `kv` (`{k_lo, k_hi}`) and XOR with `[x1 + off]`.
# local
def xa_a64md_crc_fold_mem(acc, v, kv, off):
    __th_1 = acc
    __th_2 = cons([sym("v-pmull"), 4, v, kv], __th_1)
    __th_3 = cons([sym("v-pmull2"), 6, v, kv], __th_2)
    __th_4 = cons([sym("ldr-q"), 7, 1, off], __th_3)
    __th_5 = cons([sym("v-eor"), v, 4, 6], __th_4)
    return cons([sym("v-eor"), v, v, 7], __th_5)

# Fold 128-bit accumulator `src` into `dst` using key `kv` (`{rk3, rk4}`).
# local
def xa_a64md_crc_fold_reg(acc, src, dst, kv):
    __th_1 = acc
    __th_2 = cons([sym("v-pmull"), 4, src, kv], __th_1)
    __th_3 = cons([sym("v-pmull2"), 7, src, kv], __th_2)
    __th_4 = cons([sym("v-eor"), dst, dst, 4], __th_3)
    return cons([sym("v-eor"), dst, dst, 7], __th_4)

# Emit `rt_crc32_ieee_hw(x0=seed_u32, x1=ptr, x2=len16, x3=mode) -> x0=crc_u32` (len16 >= 16, multiple of 16).
# 4-way 64-byte PMULL/PMULL2 folding (>= 64B) or short 16-byte fold (16..48B) + Barrett reduction for IEEE 0xEDB88320.
# local
def xa_a64md_crc32_ieee_ir(lbl):
    a0 = (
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
                                                                                                                    cons([sym("bcond"), "lo", ".La_crc_f4"], __th_14)
                                                                                                            )(cons([sym("cmp-i"), 2, 64], __th_13))
                                                                                                    )(cons([sym("sub-i"), 2, 2, 64], __th_12))
                                                                                            )(cons([sym("add-i"), 1, 1, 64], __th_11))
                                                                                    )(cons([sym("v-eor"), 0, 0, 4], __th_10))
                                                                            )(cons([sym("fmov-dx"), 4, 0], __th_9))
                                                                    )(cons([sym("ubfm"), 0, 0, 0, 31], __th_8))
                                                            )(cons([sym("mvn-r"), 0, 0], __th_7))
                                                    )(cons([sym("ldr-q"), 3, 1, 48], __th_6))
                                            )(cons([sym("ldr-q"), 2, 1, 32], __th_5))
                                    )(cons([sym("ldr-q"), 1, 1, 16], __th_4))
                            )(cons([sym("ldr-q"), 0, 1, 0], __th_3))
                    )(cons([sym("bcond"), "lo", ".La_crc_short"], __th_2))
            )(cons([sym("cmp-i"), 2, 64], __th_1))
    )([[sym("lbl"), lbl]])
    a1 = cons([sym("lbl"), ".La_crc_lp64"], xa_a64md_load_q(a0, 5, 5708721108, 7631803798))
    a2 = xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(a1, 0, 5, 0), 1, 5, 16), 2, 5, 32), 3, 5, 48)
    a3 = xa_a64md_load_q((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons([sym("lbl"), ".La_crc_f4"], __th_5)
                                    )(cons([sym("bcond"), "hs", ".La_crc_lp64"], __th_4))
                            )(cons([sym("cmp-i"), 2, 64], __th_3))
                    )(cons([sym("sub-i"), 2, 2, 64], __th_2))
            )(cons([sym("add-i"), 1, 1, 64], __th_1))
    )(a2), 6, 6259578832, 3433693342)
    a4 = xa_a64md_crc_fold_reg(xa_a64md_crc_fold_reg(xa_a64md_crc_fold_reg(a3, 0, 1, 6), 1, 2, 6), 2, 3, 6)
    a4s = xa_a64md_load_q((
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
                                                                    (lambda __th_9: cons([sym("sub-i"), 2, 2, 16], __th_9))(cons([sym("add-i"), 1, 1, 16], __th_8))
                                                            )(cons([sym("v-eor"), 3, 3, 4], __th_7))
                                                    )(cons([sym("fmov-dx"), 4, 0], __th_6))
                                            )(cons([sym("ubfm"), 0, 0, 0, 31], __th_5))
                                    )(cons([sym("mvn-r"), 0, 0], __th_4))
                            )(cons([sym("ldr-q"), 3, 1, 0], __th_3))
                    )(cons([sym("lbl"), ".La_crc_short"], __th_2))
            )(cons([sym("b"), ".La_crc_lp16"], __th_1))
    )(a4), 6, 6259578832, 3433693342)
    a5 = (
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
                                                                                                                                    cons([sym("v-eor"), 3, 3, 4], __th_16)
                                                                                                                            )(cons([sym("v-pmull"), 3, 3, 18], __th_15))
                                                                                                                    )(cons([sym("v-ext"), 18, 6, 17, 8], __th_14))
                                                                                                            )(cons([sym("v-ext"), 4, 3, 17, 8], __th_13))
                                                                                                    )(cons([sym("v-movi0"), 17], __th_12))
                                                                                            )(cons([sym("lbl"), ".La_crc_red"], __th_11))
                                                                                    )(cons([sym("b"), ".La_crc_lp16"], __th_10))
                                                                            )(cons([sym("sub-i"), 2, 2, 16], __th_9))
                                                                    )(cons([sym("add-i"), 1, 1, 16], __th_8))
                                                            )(cons([sym("v-eor"), 3, 3, 16], __th_7))
                                                    )(cons([sym("v-eor"), 3, 4, 7], __th_6))
                                            )(cons([sym("ldr-q"), 16, 1, 0], __th_5))
                                    )(cons([sym("v-pmull2"), 7, 3, 6], __th_4))
                            )(cons([sym("v-pmull"), 4, 3, 6], __th_3))
                    )(cons([sym("bcond"), "lo", ".La_crc_red"], __th_2))
            )(cons([sym("cmp-i"), 2, 16], __th_1))
    )(cons([sym("lbl"), ".La_crc_lp16"], a4s))
    a6 = xa_a64md_load_q(xa_a64md_load_q(a5, 5, 5969371428, 0), 19, 4294967295, 0)
    a7 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: cons([sym("v-eor"), 3, 3, 4], __th_4))(cons([sym("v-pmull"), 3, 3, 5], __th_3))
                    )(cons([sym("v-and"), sym("b16"), 3, 3, 19], __th_2))
            )(cons([sym("v-ext"), 4, 3, 17, 4], __th_1))
    )(a6)
    a8 = xa_a64md_load_q(xa_a64md_load_q(a7, 5, 8439010881, 0), 6, 7976584769, 0)
    return reverse(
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
                                                                                                (lambda __th_12: cons([sym("ret")], __th_12))(cons([sym("str-x"), 31, 28, 224], __th_11))
                                                                                        )(cons([sym("ubfm"), 0, 0, 0, 31], __th_10))
                                                                                )(cons([sym("mvn-r"), 0, 0], __th_9))
                                                                        )(cons([sym("ubfm"), 0, 0, 32, 63], __th_8))
                                                                )(cons([sym("v-umov-d"), 0, 3, 0], __th_7))
                                                        )(cons([sym("v-eor"), 3, 3, 4], __th_6))
                                                )(cons([sym("v-pmull"), 3, 3, 6], __th_5))
                                        )(cons([sym("v-and"), sym("b16"), 3, 3, 19], __th_4))
                                )(cons([sym("v-pmull"), 3, 3, 5], __th_3))
                        )(cons([sym("v-and"), sym("b16"), 3, 3, 19], __th_2))
                )(cons([sym("v-mov"), 4, 3], __th_1))
        )(a8)
    )

# Emit `rt_adler32_hw(x0=state_u32, x1=ptr, x2=len16, x3=mode) -> x0=state_u32` (len16 >= 16, multiple of 16).
# Baseline ARMv8.0 NEON 16B/iter loop (caller-saved v0..v7, v16..v23 only; max chunk 128*16 = 2048 B).
# local
def xa_a64md_adler32_ir(lbl):
    a0 = xa_a64md_load_q([[sym("lbl"), lbl]], 4, 71777214294589695, 71777214294589695)
    a1 = xa_a64md_load_q(a0, 5, 2814801307631632, 562967133683720)
    a2 = xa_a64md_load_q(a1, 6, 2533322035888143, 281487861940231)
    return reverse((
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
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        lambda __th_35:
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                lambda __th_36:
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        lambda __th_37:
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                lambda __th_38:
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        lambda __th_39:
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                lambda __th_40:
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        lambda __th_41:
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                lambda __th_42:
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        lambda __th_43:
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                lambda __th_44:
                                                                                                                                                                                                                                                                                                                                                                    (lambda __th_45: cons([sym("ret")], __th_45))(cons([sym("str-x"), 31, 28, 224], __th_44))
                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("madd"), 0, 5, 9, 4], __th_43))
                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("movz"), 9, 1, 1], __th_42))
                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cbnz"), 2, ".La_adl_out"], __th_41))
                                                                                                                                                                                                                                                                                                                                    )(cons([sym("msub"), 5, 9, 8, 5], __th_40))
                                                                                                                                                                                                                                                                                                                            )(cons([sym("udiv"), 9, 5, 8], __th_39))
                                                                                                                                                                                                                                                                                                                    )(cons([sym("msub"), 4, 9, 8, 4], __th_38))
                                                                                                                                                                                                                                                                                                            )(cons([sym("udiv"), 9, 4, 8], __th_37))
                                                                                                                                                                                                                                                                                                    )(cons([sym("v-umov-s"), 5, 1, 0], __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("v-addv"), sym("s4"), 1, 1], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("v-umov-s"), 4, 0, 0], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("v-addv"), sym("s4"), 0, 0], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("v-add"), sym("s4"), 1, 1, 2], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("v-shl-s4"), 2, 2, 4], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("cbnz"), 6, ".La_adl_in"], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("sub-i"), 6, 6, 1], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("add-i"), 1, 1, 16], __th_28))
                                                                                                                                                                                                                            )(cons([sym("v-add"), sym("s4"), 1, 1, 18], __th_27))
                                                                                                                                                                                                                    )(cons([sym("v-saddlp-s4"), 18, 18], __th_26))
                                                                                                                                                                                                            )(cons([sym("v-mla"), sym("h8"), 18, 16, 6], __th_25))
                                                                                                                                                                                                    )(cons([sym("v-mul"), sym("h8"), 18, 7, 5], __th_24))
                                                                                                                                                                                            )(cons([sym("v-add"), sym("s4"), 0, 0, 17], __th_23))
                                                                                                                                                                                    )(cons([sym("v-saddlp-s4"), 17, 17], __th_22))
                                                                                                                                                                            )(cons([sym("v-add"), sym("h8"), 17, 7, 16], __th_21))
                                                                                                                                                                    )(cons([sym("v-ushr"), sym("h8"), 16, 3, 8], __th_20))
                                                                                                                                                            )(cons([sym("v-and"), sym("b16"), 7, 3, 4], __th_19))
                                                                                                                                                    )(cons([sym("v-add"), sym("s4"), 2, 2, 0], __th_18))
                                                                                                                                            )(cons([sym("ldr-q"), 3, 1, 0], __th_17))
                                                                                                                                    )(cons([sym("lbl"), ".La_adl_in"], __th_16))
                                                                                                                            )(cons([sym("v-movi0"), 2], __th_15))
                                                                                                                    )(cons([sym("fmov-dx"), 1, 5], __th_14))
                                                                                                            )(cons([sym("fmov-dx"), 0, 4], __th_13))
                                                                                                    )(cons([sym("sub-r"), 2, 2, 7], __th_12))
                                                                                            )(cons([sym("mul"), 7, 6, 7], __th_11))
                                                                                    )(cons([sym("movz"), 7, 16, 0], __th_10))
                                                                            )(cons([sym("lbl"), ".La_adl_k"], __th_9))
                                                                    )(cons([sym("movz"), 6, 128, 0], __th_8))
                                                            )(cons([sym("bcond"), "ls", ".La_adl_k"], __th_7))
                                                    )(cons([sym("cmp-i"), 6, 128], __th_6))
                                            )(cons([sym("ubfm"), 6, 2, 4, 63], __th_5))
                                    )(cons([sym("lbl"), ".La_adl_out"], __th_4))
                            )(cons([sym("movz"), 8, 65521, 0], __th_3))
                    )(cons([sym("ubfm"), 5, 0, 16, 31], __th_2))
            )(cons([sym("ubfm"), 4, 0, 0, 15], __th_1))
    )(a2))

# Dispatch hand-assembled AArch64 `a64-media-hw` checksum leaves by routine name.
def xa_a64_media_leaf_ir(fname, lbl):
    r4 = xa_a64_r4_media_leaf_ir(fname, lbl)
    if (not (r4 is None)):
        return r4
    elif al_equal(fname, "rt_media_hw_probe"):
        return xa_a64md_probe_ir(lbl)
    elif al_equal(fname, "rt_crc32_ieee_hw"):
        return xa_a64md_crc32_ieee_ir(lbl)
    elif al_equal(fname, "rt_adler32_hw"):
        return xa_a64md_adler32_ir(lbl)
    else:
        raise RuntimeError(("xa-a64-media-leaf-ir: unknown a64-media-hw leaf " + fname))

