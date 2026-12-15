# [Alien pure view (python) | 194 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Classify a hoistable stub move as `(list kind dst read-key)`: kind 'reg (GPR destination) or 'slot (8-byte
# `[rbp + off]` destination below the GC count header), read-key the GPR id or slot offset it reads (nil for an
# immediate). Only non-faulting, flag-free moves qualify; anything else is nil.
def xa_be_x64_sh_mov_info(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_num_eq(d, 4) or
            al_num_eq(d, 5) or
            al_num_eq(d, 12) or
            al_num_eq(d, 13) or
            al_num_eq(d, s) or
            al_num_eq(s, 4) or
            al_num_eq(s, 5)):
            return None
        else:
            return [sym("reg"), d, s]
    elif al_equal(__xar_case_k, 2):
        d = nth(1, ins)
        off = nth(3, ins)
        if (al_num_eq(nth(2, ins), 5) and
            (off < -8) and
            al_num_eq((off & 7), 0) and
            (not al_num_eq(d, 4)) and
            (not al_num_eq(d, 5)) and
            (not al_num_eq(d, 12)) and
            (not al_num_eq(d, 13))):
            return [sym("reg"), d, off]
        else:
            return None
    elif al_equal(__xar_case_k, 3):
        off = nth(2, ins)
        s = nth(3, ins)
        if (al_num_eq(nth(1, ins), 5) and
            (off < -8) and
            al_num_eq((off & 7), 0) and
            (not al_num_eq(s, 4)) and
            (not al_num_eq(s, 5))):
            return [sym("slot"), off, s]
        else:
            return None
    elif al_equal(__xar_case_k, 4):
        d = nth(1, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(d, 12) or al_num_eq(d, 13)):
            return None
        else:
            return [sym("reg"), d, None]
    elif al_equal(__xar_case_k, 142):
        off = nth(2, ins)
        if (al_num_eq(nth(1, ins), 5) and (off < -8) and al_num_eq((off & 7), 0)):
            return [sym("slot"), off, None]
        else:
            return None
    else:
        return None

# Return `(cons moves lt)` when the instructions from index `i` are 1..2 hoistable moves then `(7 lt)` to a local
# label, else nil.
def xa_be_x64_sh_stub(iv, i, n, k, acc):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = head(ins)
        if al_num_eq(op, 7):
            lt = nth(1, ins)
            if ((k > 0) and al_truthy(xa_be_x64_peep_local_lbl_p(lt))):
                return cons(reverse(acc), lt)
            else:
                return None
        elif (k >= 2):
            return None
        elif (xa_be_x64_sh_mov_info(ins) is None):
            return None
        else:
            return xa_be_x64_sh_stub(iv, al_wrap((i + 1)), n, al_wrap((k + 1)), cons(ins, acc))

# True when the access `[disp, disp + w)` overlaps the 8-byte slot at `off`.
def xa_be_x64_sh_overlap_p(disp, w, off):
    return (al_bool((disp < al_wrap((off + 8)))) and al_bool((al_wrap((disp + w)) > off)))

# Classify how `ins` touches the 8-byte frame slot `[rbp + off]`: 'kill (exact full overwrite, or the frame teardown
# `mov rsp, rbp` after which no slot is read), 'use (any read, partial or wide overlap, rbp-based address escape or
# copy, rbp as a SIB base or index, indirect call, arena call, or, when `groot` marks a counted GC-root slot, any
# call: every call is a GC safepoint that scans counted slots), or nil (no interaction).
def xa_be_x64_sh_slot_touch(ins, off, groot):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        if (not al_num_eq(nth(2, ins), 5)):
            return None
        elif al_num_eq(nth(1, ins), 4):
            return sym("kill")
        else:
            return sym("use")
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 142):
        if al_num_eq(nth(1, ins), 5):
            d = nth(2, ins)
            if al_num_eq(d, off):
                return sym("kill")
            elif al_truthy(xa_be_x64_sh_overlap_p(d, 8, off)):
                return sym("use")
            else:
                return None
        else:
            return None
    elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 151) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128):
        if (al_num_eq(nth(1, ins), 5) and al_truthy(xa_be_x64_sh_overlap_p(nth(2, ins), 32, off))):
            return sym("use")
        else:
            return None
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 127):
        if (al_num_eq(nth(2, ins), 5) and al_truthy(xa_be_x64_sh_overlap_p(nth(3, ins), 32, off))):
            return sym("use")
        else:
            return None
    elif al_equal(__xar_case_k, 14):
        if al_num_eq(nth(2, ins), 5):
            return sym("use")
        else:
            return None
    elif al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        if (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)):
            return sym("use")
        else:
            return None
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
        if (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5)):
            return sym("use")
        else:
            return None
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        if al_num_eq(nth(1, ins), 5):
            return sym("use")
        else:
            return None
    elif al_equal(__xar_case_k, 9):
        tgt = nth(1, ins)
        if (al_truthy(groot) or (not stringp(tgt)) or (string_find(tgt, "arena", 0) >= 0)):
            return sym("use")
        else:
            return None
    elif al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return sym("use")
    else:
        return None

# True when the `pause` at index `i` is the unreachable tail of a noreturn trap call (any other `pause`, such as a
# spin-wait hint, falls through like an ordinary instruction).
def xa_be_x64_sh_pause_exit_p(iv, i):
    return (
        (
            lambda p:
                (xa_be_x64_gcd_noreturn_lbl_p(nth(1, p)) if al_num_eq(head(p), 9) else None)
        )(al_vec_ref(iv, al_wrap((i - 1))))
        if (i > 0)
        else None
    )

# At a function exit or noreturn transfer reading GPR mask `mask`, a raw slot is dead and a register is dead unless
# read; a counted GC-root slot ('groot) is not, since the frame may still be scanned (only the teardown kills it).
def xa_be_x64_sh_exit_ok_p(kind, dst, mask):
    if al_eq(kind, sym("slot")):
        return True
    elif al_eq(kind, sym("groot")):
        return None
    else:
        return al_bool(al_num_eq((mask & al_wrap((1 << (dst & 63)))), 0))

# Pop the next unvisited path start from `wl` and walk it, or succeed when every path is proven.
# local
# !unique: seen: !map
def xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen: dict[Any, Any], budget):
    if (wl is None):
        return True
    elif (head(wl) in seen):
        return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, tail(wl), seen, budget)
    else:
        return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, xa_be_x64_sh_path_body(iv, n, head(wl)), tail(wl), map_put(seen, head(wl), True), budget)

# First instruction index of a path starting at `s`: a path start at a label (already marked covered) begins at the
# instruction after it.
def xa_be_x64_sh_path_body(iv, n, s):
    if ((s < n) and al_num_eq(head(al_vec_ref(iv, s)), 0)):
        return al_wrap((s + 1))
    else:
        return s

# Forward walk from index `i` proving that location `dst` ('reg GPR id or 'slot rbp offset) is overwritten before any
# read on every path or the function exits; local branch targets join the worklist `wl`. The shared instruction
# budget, unknown transfers and missing labels fail closed (nil).
# local
# !unique: seen: !map
def xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, i, wl, seen: dict[Any, Any], budget):
    if ((budget <= 0) or (i >= n)):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = head(ins)
        b1 = al_wrap((budget - 1))
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            if (i in seen):
                return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
            else:
                return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, map_put(seen, i, True), b1)
        elif al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
            return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
            tgt = nth(2, ins)
            ti = lbl_pos.get(tgt)
            if (not (ti is None)):
                return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), cons(ti, wl), seen, b1)
            elif al_truthy(xa_be_x64_peep_local_lbl_p(tgt)):
                return None
            elif ((al_eq(kind, sym("slot")) or al_eq(kind, sym("groot"))) and
                (not al_equal(tgt, "rt_sb_stack_err"))):
                return None
            elif al_truthy(xa_be_x64_sh_exit_ok_p(kind, dst, (12336 if al_equal(tgt, "rt_sb_stack_err") else 65535))):
                return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
            else:
                return None
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            tgt = nth(1, ins)
            ti = lbl_pos.get(tgt)
            if (not (ti is None)):
                return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, cons(ti, wl), seen, b1)
            elif al_truthy(xa_be_x64_peep_local_lbl_p(tgt)):
                return None
            elif al_truthy(xa_be_x64_sh_exit_ok_p(kind, dst, (49160 | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)))):
                return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
            else:
                return None
        elif al_equal(__xar_case_k, 21):
            if (al_eq(kind, sym("groot")) or al_truthy(xa_be_x64_sh_exit_ok_p(kind, dst, 61759))):
                return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
            else:
                return None
        elif al_equal(__xar_case_k, 60):
            return None
        elif al_equal(__xar_case_k, 75):
            if al_truthy(xa_be_x64_sh_pause_exit_p(iv, i)):
                return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
            else:
                return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
        else:
            if (al_eq(kind, sym("slot")) or al_eq(kind, sym("groot"))):
                tc = xa_be_x64_sh_slot_touch(ins, dst, al_eq(kind, sym("groot")))
                if al_eq(tc, sym("use")):
                    return None
                elif al_eq(tc, sym("kill")):
                    return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                else:
                    return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
            else:
                bit = al_wrap((1 << (dst & 63)))
                u = xa_be_x64_lv_step(ins, 0, None, None, call_arity_m, 61759)
                a = xa_be_x64_lv_step(ins, 131071, None, None, call_arity_m, 61759)
                if (not al_num_eq((u & bit), 0)):
                    return None
                elif al_num_eq((a & bit), 0):
                    return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                else:
                    return xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)

# True when every destination of `moves` is dead at instruction index `start`; slot destinations at or above `gc-lo`
# (the counted GC-root region) are walked as 'groot.
def xa_be_x64_sh_moves_dead_p(moves, iv, n, lbl_pos, start, call_arity_m, gc_lo):
    if (moves is None):
        return True
    else:
        mi = xa_be_x64_sh_mov_info(head(moves))
        k0 = head(mi)
        k = (sym("groot") if (al_eq(k0, sym("slot")) and (nth(1, mi) >= gc_lo)) else k0)
        return (
            xa_be_x64_sh_moves_dead_p(tail(moves), iv, n, lbl_pos, start, call_arity_m, gc_lo)
            if al_truthy(xa_be_x64_sh_dead_p(iv, n, lbl_pos, k, nth(1, mi), call_arity_m, [start], {}, 96))
            else None
        )

# Lowest offset of the counted GC-root slot region `[rbp - 8 * (count + 1), rbp - 16]` of a framed function, read from
# its prologue `push rbp; mov rbp, rsp; push count`; fail-closed (every slot counted) when no such prologue is found or
# the count header `[rbp - 8]` is ever written.
def xa_be_x64_sh_gc_lo(iv, n):
    pidx = xa_be_x64_sh_find_push(iv, 0, (n if (n < 16) else 16))
    if ((pidx < 0) or
        (al_wrap((pidx + 2)) >= n) or
        (not al_truthy(xa_be_x64_rtc_ins3_p(al_vec_ref(iv, al_wrap((pidx + 1))), 1, 5, 4))) or
        (not al_num_eq(head(al_vec_ref(iv, al_wrap((pidx + 2)))), 20)) or
        (not numberp(nth(1, al_vec_ref(iv, al_wrap((pidx + 2)))))) or
        (nth(1, al_vec_ref(iv, al_wrap((pidx + 2)))) < 0) or
        al_truthy(xa_be_x64_sh_hdr_written_p(iv, al_wrap((pidx + 3)), n))):
        return -1000000000
    else:
        return al_wrap((-8 - al_wrap((8 * nth(1, al_vec_ref(iv, al_wrap((pidx + 2))))))))

# Index of the first frame push `push rbp` in `iv` before index `lim`, or -1.
def xa_be_x64_sh_find_push(iv, i, lim):
    if (i >= lim):
        return -1
    elif al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i))):
        return i
    else:
        return xa_be_x64_sh_find_push(iv, al_wrap((i + 1)), lim)

# True when some instruction from index `i` stores to (any byte of) the count header `[rbp - 8]`.
def xa_be_x64_sh_hdr_written_p(iv, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda ins:
            (lambda __xar_k: ((xa_be_x64_sh_overlap_p(nth(2, ins), 32, -8) if al_num_eq(nth(1, ins), 5) else None) if al_equal(__xar_k, 3) or al_equal(__xar_k, 142) or al_equal(__xar_k, 39) or al_equal(__xar_k, 136) or al_equal(__xar_k, 144) or al_equal(__xar_k, 96) or al_equal(__xar_k, 115) or al_equal(__xar_k, 98) or al_equal(__xar_k, 151) or al_equal(__xar_k, 107) or al_equal(__xar_k, 122) or al_equal(__xar_k, 128) else None))(head(ins))
    )(al_vec_ref(iv, i))):
        return True
    else:
        return xa_be_x64_sh_hdr_written_p(iv, al_wrap((i + 1)), n)

# GPR read mask of a cmp/test flag setter (ops 10/13 read one register, 22/28 two), or -1 for any other op.
def xa_be_x64_sh_flag_src_mask(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    else:
        return -1

# Static branch prediction for hoisting: true when the `jcc cc` after flag setter `fs` is predicted taken. Against a
# constant (`cmp-ri`) or zero (`test r, r`), equality is predicted false (`ne` taken) and signed orderings taken; a
# tag/bit-mask test is predicted clean (`e` taken, `ne` not); sign/overflow traps are predicted clear. Register
# pair equality/ordering and unsigned range checks have no prior and are never hoisted.
def xa_be_x64_sh_hot_arm_p(fs, cc):
    op = head(fs)
    zero_test = (al_bool(al_num_eq(op, 28)) and al_bool(al_num_eq(nth(1, fs), nth(2, fs))))
    mask_test = (
        al_bool(al_num_eq(op, 13)) or
        (al_bool(al_num_eq(op, 28)) and al_bool((not al_truthy(zero_test))))
    )
    vs_const = (True if al_num_eq(op, 10) else zero_test)
    k = xa_be_x64_sh_cc_class(cc)
    if al_num_eq(k, 4):
        return True
    elif al_truthy(mask_test):
        return al_bool(al_num_eq(k, 1))
    elif (not al_truthy(vs_const)):
        return None
    else:
        return (al_bool(al_num_eq(k, 2)) or al_bool(al_num_eq(k, 3)))

# Classify a condition-code string by its bytes: 1 `e`, 2 `ne`, 3 signed ordering (`g`/`ge`/`l`/`le`), 4 `ns`/`no`,
# 0 anything else.
def xa_be_x64_sh_cc_class(cc):
    n = al_len(cc)
    if al_num_eq(n, 1):
        c0 = al_at(cc, 0)
        if al_num_eq(c0, 101):
            return 1
        elif (al_num_eq(c0, 103) or al_num_eq(c0, 108)):
            return 3
        else:
            return 0
    elif al_num_eq(n, 2):
        c0 = al_at(cc, 0)
        c1 = al_at(cc, 1)
        if (al_num_eq(c0, 110) and al_num_eq(c1, 101)):
            return 2
        elif ((al_num_eq(c0, 103) or al_num_eq(c0, 108)) and al_num_eq(c1, 101)):
            return 3
        elif (al_num_eq(c0, 110) and (al_num_eq(c1, 115) or al_num_eq(c1, 111))):
            return 4
        else:
            return 0
    else:
        return 0

# GPR write mask of hoistable `moves`.
def xa_be_x64_sh_moves_wmask(moves, acc):
    if (moves is None):
        return acc
    else:
        mi = xa_be_x64_sh_mov_info(head(moves))
        return xa_be_x64_sh_moves_wmask(tail(moves), ((acc | al_wrap((1 << (nth(1, mi) & 63)))) if al_eq(head(mi), sym("reg")) else acc))

# Location keys (GPR ids 0..15 and negative slot offsets) that `moves` read or write, prepended onto `acc`.
def xa_be_x64_sh_locs(moves, acc):
    if (moves is None):
        return acc
    else:
        mi = xa_be_x64_sh_mov_info(head(moves))
        a1 = cons(nth(1, mi), acc)
        return xa_be_x64_sh_locs(tail(moves), (a1 if (nth(2, mi) is None) else cons(nth(2, mi), a1)))

# Map each local label to its instruction index.
# local
# !unique: m: !map
def xa_be_x64_sh_lbl_pos(iv, i, n, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        return xa_be_x64_sh_lbl_pos(iv, al_wrap((i + 1)), n, (
            map_put(m, nth(1, ins), i)
            if (al_num_eq(head(ins), 0) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))
            else m
        ))

# Map every label defined in `iv` from index `i` onward (both local labels and non-local intra-function labels such as
# switch `xjta_*` / `xjtd_*` blocks) so CFG walks never mistake an internal target for an external exit.
# local
# !unique: m: !map
def xa_be_x64_sh_body_lbl_pos(iv, i, n, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        return xa_be_x64_sh_body_lbl_pos(iv, al_wrap((i + 1)), n, (map_put(m, nth(1, ins), i) if al_num_eq(head(ins), 0) else m))

# True when `iv` from index `i` contains `(140 "e" _)` (`sete`), the idiom that can seed fixnum-flag implications.
def xa_be_x64_sh_has_sete_p(iv, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda ins:
            (al_bool(al_num_eq(head(ins), 140)) and al_equal(nth(1, ins), "e"))
    )(al_vec_ref(iv, i))):
        return True
    else:
        return xa_be_x64_sh_has_sete_p(iv, al_wrap((i + 1)), n)

# True when any move in `moves` stores a register into a frame slot (`mov [rbp + off], r`): alien-ir-verify carries
# fixnum provenance ('fx) through every aligned rbp slot, counted GC root or raw area alike, and a reload restores
# it, so such a store must stay below the fixnum-proving `test r, 7`.
def xa_be_x64_sh_moves_reg_store_p(moves):
    if (moves is None):
        return None
    elif al_truthy((
        lambda ins:
            (al_bool(al_num_eq(head(ins), 3)) and al_bool(al_num_eq(nth(1, ins), 5)))
    )(head(moves))):
        return True
    else:
        return xa_be_x64_sh_moves_reg_store_p(tail(moves))

# True when any move in `moves` copies or stores a register (`mov-rr` / `mov-mr`): only those can read the witness
# register an implied `test f, f` guard proves, since a slot load or an immediate never reads a register.
def xa_be_x64_sh_moves_read_reg_p(moves):
    if (moves is None):
        return None
    elif al_truthy((lambda op: (al_bool(al_num_eq(op, 1)) or al_bool(al_num_eq(op, 3))))(head(head(moves)))):
        return True
    else:
        return xa_be_x64_sh_moves_read_reg_p(tail(moves))

# True when the straight-line code from index `i` back toward the block start definitely writes register `r` (a
# plain move, load, lea, cmov or ALU write) or calls out before reaching any `(141 f)` that could complete a `sete`
# idiom for flag `f`: alien-ir-verify kills an implication `(f . w)` on every write of `f` or `w` and on every call,
# so with `r` = `f`, or `r` = a would-be witness `w`, no implied proof through it reaches the following `test f, f`.
# A label, a transfer or `(141 f)` ends the scan with nil (an implication may reach the test).
def xa_be_x64_sh_reg_killed_p(iv, i, r, f):
    if (i < 0):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = head(ins)
        if (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 21) or
            al_num_eq(op, 60)):
            return None
        elif al_num_eq(op, 141):
            if al_num_eq(nth(1, ins), f):
                return None
            else:
                return xa_be_x64_sh_reg_killed_p(iv, al_wrap((i - 1)), r, f)
        elif (al_num_eq(op, 9) or al_num_eq(op, 59)):
            return True
        elif (al_num_eq(op, 76) and al_num_eq(nth(2, ins), r)):
            return True
        elif ((al_num_eq(op, 1) or
                al_num_eq(op, 2) or
                al_num_eq(op, 4) or
                al_num_eq(op, 14) or
                al_num_eq(op, 11) or
                al_num_eq(op, 12) or
                al_num_eq(op, 23) or
                al_num_eq(op, 24) or
                al_num_eq(op, 25) or
                al_num_eq(op, 26) or
                al_num_eq(op, 27) or
                al_num_eq(op, 31) or
                al_num_eq(op, 32) or
                al_num_eq(op, 33) or
                al_num_eq(op, 34) or
                al_num_eq(op, 35) or
                al_num_eq(op, 36) or
                al_num_eq(op, 37)) and
            al_num_eq(nth(1, ins), r)):
            return True
        else:
            return xa_be_x64_sh_reg_killed_p(iv, al_wrap((i - 1)), r, f)

# True when every register a `mov-rr` / `mov-mr` in `moves` reads is killed before the flag test at `fi`
# (xa-be-x64-sh-reg-killed-p), so none of them can be the witness of an implied proof on flag `f`.
def xa_be_x64_sh_srcs_killed_p(moves, iv, fi, f):
    if (moves is None):
        return True
    elif al_truthy((
        lambda ins:
            (
                lambda op:
                    (
                        (al_bool(al_num_eq(op, 1)) or al_bool(al_num_eq(op, 3))) and
                        al_bool((not al_truthy(xa_be_x64_sh_reg_killed_p(iv, al_wrap((fi - 1)), (nth(2, ins) if al_num_eq(op, 1) else nth(3, ins)), f))))
                    )
            )(head(ins))
    )(head(moves))):
        return None
    else:
        return xa_be_x64_sh_srcs_killed_p(tail(moves), iv, fi, f)

# True when inserting `moves` before flag setter `iv[fi]` would split a multi-instruction fixnum guard (`or + test 7`,
# `mov-rm + test 7`, `and 7 + test/cmp 0`), move a register store above a fixnum-proving `test r, 7`, or move a
# register copy/store above the `test f, f; jne` of a function holding the `sete` idiom when an implied fixnum proof
# may reach it through a register the move reads: only the `ne` edge carries one (alien-ir-verify
# xav-impl-guard-edge; `je` is never a hot arm of `test f, f`), and none survives an in-block write of `f` or of the
# witness (xa-be-x64-sh-reg-killed-p).
def xa_be_x64_sh_guard_hazard_p(iv, fi, moves, has_sete_p):
    fs = al_vec_ref(iv, fi)
    op = head(fs)
    prev = (al_vec_ref(iv, al_wrap((fi - 1))) if (fi > 0) else None)
    pop = (-1 if (prev is None) else head(prev))
    if (al_num_eq(op, 13) and al_equal(nth(2, fs), 7)):
        return (
            True
            if (al_num_eq(pop, 25) and al_num_eq(nth(1, prev), nth(1, fs)))
            else (
                True
                if (al_num_eq(pop, 2) and al_num_eq(nth(1, prev), nth(1, fs)) and al_num_eq(nth(2, prev), 5))
                else xa_be_x64_sh_moves_reg_store_p(moves)
            )
        )
    elif ((al_num_eq(op, 28) and al_num_eq(nth(1, fs), nth(2, fs))) or
        (al_num_eq(op, 10) and al_equal(nth(2, fs), 0))):
        return (
            True
            if (al_num_eq(pop, 31) and al_num_eq(nth(1, prev), nth(1, fs)) and al_equal(nth(2, prev), 7))
            else (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xa_be_x64_sh_reg_killed_p(iv, al_wrap((fi - 1)), nth(1, fs), nth(1, fs))))) and
                                al_bool((not al_truthy(xa_be_x64_sh_srcs_killed_p(moves, iv, fi, nth(1, fs)))))
                            )
                            if al_truthy(xa_be_x64_sh_moves_read_reg_p(moves))
                            else None
                        )
                        if al_equal(nth(1, al_vec_ref(iv, al_wrap((fi + 1)))), "ne")
                        else None
                    )
                    if al_num_eq(op, 28)
                    else None
                )
                if al_truthy(has_sete_p)
                else None
            )
        )
    else:
        return None

# Index of the first local label after the entry label (the end of the straight-line entry prefix), or `n`.
def xa_be_x64_sh_first_lbl(iv, i, n):
    if (i >= n):
        return n
    elif (al_num_eq(head(al_vec_ref(iv, i)), 0) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, al_vec_ref(iv, i))))):
        return i
    else:
        return xa_be_x64_sh_first_lbl(iv, al_wrap((i + 1)), n)

# Collect rewrites `(list flag-idx jcc-idx moves lt)` for every `cmp/test; (5 cc Ls)` past the entry prefix whose
# stub moves leave the flag setter's inputs intact, preserve fixnum-guard R1 patterns, and are dead on fall-through.
# A candidate touching a location an earlier accepted candidate touches is skipped, so rewrites stay independent.
def xa_be_x64_sh_collect(iv, i, n, lbl_pos, call_arity_m, safe_min, gc_lo, has_sete_p, touched, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(iv, i)
        if (al_num_eq(head(ins), 5) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))):
            fs = al_vec_ref(iv, al_wrap((i - 1)))
            fm = (xa_be_x64_sh_flag_src_mask(fs) if al_truthy(xa_be_x64_sh_hot_arm_p(fs, nth(1, ins))) else -1)
            si = (None if (fm < 0) else lbl_pos.get(nth(2, ins)))
            sb = (None if (si is None) else xa_be_x64_sh_stub(iv, al_wrap((si + 1)), n, 0, None))
            ks = (None if (sb is None) else xa_be_x64_sh_locs(head(sb), None))
            if ((not (sb is None)) and
                (not al_equal(tail(sb), nth(2, ins))) and
                (not (lbl_pos.get(tail(sb)) is None)) and
                al_num_eq((fm & xa_be_x64_sh_moves_wmask(head(sb), 0)), 0) and
                al_truthy(xa_be_x64_sh_moves_safe_p(head(sb), safe_min)) and
                (not al_truthy(xa_be_x64_sh_guard_hazard_p(iv, al_wrap((i - 1)), head(sb), has_sete_p))) and
                (not al_truthy(xa_air_sroa_any_in_p(ks, touched))) and
                al_truthy(xa_be_x64_sh_moves_dead_p(head(sb), iv, n, lbl_pos, al_wrap((i + 1)), call_arity_m, gc_lo))):
                return xa_be_x64_sh_collect(iv, al_wrap((i + 1)), n, lbl_pos, call_arity_m, safe_min, gc_lo, has_sete_p, xa_obj_x64_str_set(ks, touched), cons([al_wrap((i - 1)), i, head(sb), tail(sb)], acc))
            else:
                return xa_be_x64_sh_collect(iv, al_wrap((i + 1)), n, lbl_pos, call_arity_m, safe_min, gc_lo, has_sete_p, touched, acc)
        else:
            return xa_be_x64_sh_collect(iv, al_wrap((i + 1)), n, lbl_pos, call_arity_m, safe_min, gc_lo, has_sete_p, touched, acc)

# Rebuild the IR inserting each candidate's moves before its flag setter (`ins-m`) and retargeting its branch (`tgt-m`).
def xa_be_x64_sh_apply(iv, i, n, ins_m, tgt_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(iv, i)
        pre = ins_m.get(i)
        acc1 = (acc if (pre is None) else xa_rev_prepend(pre, acc))
        nt = tgt_m.get(i)
        return xa_be_x64_sh_apply(iv, al_wrap((i + 1)), n, ins_m, tgt_m, cons((ins if (nt is None) else [5, nth(1, ins), nt]), acc1))

# Index candidate rewrites as `(cons flag-idx -> moves, jcc-idx -> lt)` maps.
def xa_be_x64_sh_maps(cands, ins_m, tgt_m):
    if (cands is None):
        return cons(ins_m, tgt_m)
    else:
        c = head(cands)
        return xa_be_x64_sh_maps(tail(cands), map_put(ins_m, nth(0, c), nth(2, c)), map_put(tgt_m, nth(1, c), nth(3, c)))

# True when every slot destination among `moves` lies at or above `safe-min` (slots below it may be aliased).
def xa_be_x64_sh_moves_safe_p(moves, safe_min):
    if (moves is None):
        return True
    elif al_truthy((
        lambda mi:
            (al_eq(head(mi), sym("slot")) and al_bool((nth(1, mi) < safe_min)))
    )(xa_be_x64_sh_mov_info(head(moves)))):
        return None
    else:
        return xa_be_x64_sh_moves_safe_p(tail(moves), safe_min)

# True when the stub starting after a label at `xs` is 1..2 hoistable moves then a jump to a local label.
def xa_be_x64_sh_stub_list_p(xs, k):
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 7):
        return (xa_be_x64_peep_local_lbl_p(nth(1, head(xs))) if (k > 0) else None)
    elif (k >= 2):
        return None
    elif (xa_be_x64_sh_mov_info(head(xs)) is None):
        return None
    else:
        return xa_be_x64_sh_stub_list_p(tail(xs), al_wrap((k + 1)))

# Branch-site edge-stub hoisting over one function's IR; declined when the frame pointer escapes (`l.fp.get`), when
# the function exits an arena or installs a catch handler, and for slot stores below `safe-min` (alloca region).
def xa_be_x64_stub_hoist(ir, has_fp_get_p, call_arity_m, safe_min):
    if ((ir is None) or al_truthy(has_fp_get_p)):
        return ir
    else:
        pf = xa_be_x64_steady_prescan(ir, None, None, None, 0)
        if (al_num_eq((pf & 1), 1) and al_num_eq((pf & 4), 0)):
            return xa_be_x64_stub_hoist_run(ir, call_arity_m, safe_min)
        else:
            return ir

# Stub-hoisting machinery for a function whose prechecks passed: label map, candidate collection, rewrite and
# join-reload forwarding.
def xa_be_x64_stub_hoist_run(ir, call_arity_m, safe_min):
    if (ir is None):
        return ir
    else:
        iv = xa_air_list_to_vec(ir)
        n = al_len(iv)
        body0 = xa_be_x64_gs_skip_lbls(iv, 0, n)
        lbl_pos = xa_be_x64_sh_body_lbl_pos(iv, body0, n, {})
        start = xa_be_x64_sh_first_lbl(iv, 1, n)
        cands = (
            None
            if (start >= n)
            else xa_be_x64_sh_collect(iv, al_wrap((start + 1)), n, lbl_pos, call_arity_m, safe_min, xa_be_x64_sh_gc_lo(iv, n), xa_be_x64_sh_has_sete_p(iv, body0, n), {}, None)
        )
        if (cands is None):
            return ir
        else:
            ms = xa_be_x64_sh_maps(cands, {}, {})
            return xa_be_x64_join_reload_fwd(xa_be_x64_sh_apply(iv, 0, n, head(ms), tail(ms), None))

# The register `r` with `[rbp + off] == r` guaranteed on the edge leaving index `j` (a store at `j`, or a store at
# `j - 1` followed by a register-only cmp/test at `j`), or nil.
def xa_be_x64_jrf_fact(iv, j, off):
    if (j < 0):
        return None
    else:
        ins = al_vec_ref(iv, j)
        if (al_num_eq(head(ins), 3) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), off)):
            return nth(3, ins)
        elif ((xa_be_x64_sh_flag_src_mask(ins) >= 0) and (j > 0)):
            p = al_vec_ref(iv, al_wrap((j - 1)))
            if (al_num_eq(head(p), 3) and al_num_eq(nth(1, p), 5) and al_num_eq(nth(2, p), off)):
                return nth(3, p)
            else:
                return None
        else:
            return None

# Collect, per local label, the list of predecessor facts for jumps (`r`, or 'bad), and mark labels whose address
# escapes (RIP-relative use or data reference) as 'bad.
# local
# !unique: m: !map
def xa_be_x64_jrf_preds(iv, i, n, lbl_pos, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = head(ins)
        l = (nth(2, ins) if (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 15) or al_num_eq(op, 16)) else (nth(1, ins) if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 17) or al_num_eq(op, 47)) else None))
        if ((l is None) or (not (l in lbl_pos))):
            return xa_be_x64_jrf_preds(iv, al_wrap((i + 1)), n, lbl_pos, m)
        else:
            tgt = lbl_pos.get(l)
            first = xa_be_x64_gs_skip_lbls(iv, tgt, n)
            ld = (al_vec_ref(iv, first) if (first < n) else None)
            off = (nth(3, ld) if (pairp(ld) and al_num_eq(head(ld), 2) and al_num_eq(nth(2, ld), 5)) else None)
            f = (sym("bad") if (off is None) else (xa_be_x64_jrf_fact(iv, al_wrap((i - 1)), off) if (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 7) or al_num_eq(op, 8)) else sym("bad")))
            old = m.get(l)
            return xa_be_x64_jrf_preds(iv, al_wrap((i + 1)), n, lbl_pos, map_put(m, l, cons((sym("bad") if (f is None) else f), (None if (old is None) else old))))

# True when every element of `fs` is the register `r`.
def xa_be_x64_jrf_all_p(fs, r):
    if (fs is None):
        return True
    elif al_equal(head(fs), r):
        return xa_be_x64_jrf_all_p(tail(fs), r)
    else:
        return None

# Rewrite pass: for each label run starting a reload `(2 d 5 off)`, forward the agreed register when the fall-through
# predecessor (if any) and every jump predecessor store the same register to the slot.
def xa_be_x64_jrf_rw(iv, i, n, pm, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(iv, i)
        if (al_num_eq(head(ins), 2) and
            al_num_eq(nth(2, ins), 5) and
            (i > 0) and
            al_num_eq(head(al_vec_ref(iv, al_wrap((i - 1)))), 0)):
            ls = xa_be_x64_jrf_run_lbls(iv, al_wrap((i - 1)), None)
            lstart = al_wrap((i - xa_list_len(ls)))
            prev = (al_vec_ref(iv, al_wrap((lstart - 1))) if (lstart > 0) else None)
            falls = (pairp(prev) and al_bool((not al_truthy(xa_be_x64_jrf_term_p(prev)))))
            ff = (xa_be_x64_jrf_fact(iv, al_wrap((lstart - 1)), nth(3, ins)) if al_truthy(falls) else None)
            jf = xa_be_x64_jrf_label_facts(ls, pm, None)
            r = (None if al_eq(jf, sym("bad")) else (ff if al_truthy(falls) else (head(jf) if pairp(jf) else None)))
            if ((not (r is None)) and
                (not al_eq(jf, sym("bad"))) and
                al_truthy(xa_be_x64_jrf_all_p(jf, r)) and
                (not al_num_eq(r, 4)) and
                (not al_num_eq(r, 5)) and
                (not al_num_eq(r, 11))):
                return xa_be_x64_jrf_rw(iv, al_wrap((i + 1)), n, pm, (acc if al_num_eq(r, nth(1, ins)) else cons([1, nth(1, ins), r], acc)))
            else:
                return xa_be_x64_jrf_rw(iv, al_wrap((i + 1)), n, pm, cons(ins, acc))
        else:
            return xa_be_x64_jrf_rw(iv, al_wrap((i + 1)), n, pm, cons(ins, acc))

# Labels of the run of consecutive label instructions ending at index `j` (scanning backwards).
def xa_be_x64_jrf_run_lbls(iv, j, acc):
    if ((j >= 0) and al_num_eq(head(al_vec_ref(iv, j)), 0)):
        return xa_be_x64_jrf_run_lbls(iv, al_wrap((j - 1)), cons(nth(1, al_vec_ref(iv, j)), acc))
    else:
        return acc

# True when `ins` never falls through (unconditional jump, return or indirect jump). A `pause` is treated as
# falling through, which only forgoes forwarding after an unreachable trap tail.
def xa_be_x64_jrf_term_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 60):
        return True
    else:
        return None

# Concatenate the jump-predecessor facts of labels `ls`; 'bad when any label is non-local or has a bad fact.
def xa_be_x64_jrf_label_facts(ls, pm, acc):
    if (ls is None):
        return acc
    elif (not al_truthy(xa_be_x64_peep_local_lbl_p(head(ls)))):
        return sym("bad")
    else:
        fs = pm.get(head(ls))
        if al_truthy(xa_be_x64_jrf_any_bad_p(fs)):
            return sym("bad")
        else:
            return xa_be_x64_jrf_label_facts(tail(ls), pm, xa_append_fast(fs, acc))

# True when the fact list `fs` contains 'bad.
def xa_be_x64_jrf_any_bad_p(fs):
    if (fs is None):
        return None
    elif al_eq(head(fs), sym("bad")):
        return True
    else:
        return xa_be_x64_jrf_any_bad_p(tail(fs))

# Join-reload forwarding over a function's IR.
def xa_be_x64_join_reload_fwd(ir):
    iv = xa_air_list_to_vec(ir)
    n = al_len(iv)
    lbl_pos = xa_be_x64_sh_lbl_pos(iv, 0, n, {})
    pm = xa_be_x64_jrf_preds(iv, 0, n, lbl_pos, {})
    return xa_be_x64_jrf_rw(iv, 0, n, pm, None)

# True when `ins` is the 3-field instruction `(op a b)` over fixnum operands (no generic list equality).
def xa_be_x64_rtc_ins3_p(ins, op, a, b):
    return (
        al_bool(al_num_eq(head(ins), op)) and
        (al_bool(al_num_eq(nth(1, ins), a)) and al_bool(al_num_eq(nth(2, ins), b)))
    )

# True for the MV-marker clear `mov qword gs:[224], 0`.
def xa_be_x64_rtc_mv_clear_p(ins):
    return (
        al_bool(al_num_eq(head(ins), 150)) and
        (al_bool(al_num_eq(nth(1, ins), 224)) and al_equal(nth(2, ins), 0))
    )

# Return the epilogue instructions starting `xs` (callee-saved restores from rbp slots, `mov rsp, rbp; pop rbp`)
# when they end in `ret`, as `(cons epi-list rest-after-ret)`, else nil.
def xa_be_x64_rtc_epi(xs, k, acc):
    if (xs is None):
        return None
    elif ((k < 5) and
        al_num_eq(head(head(xs)), 2) and
        al_num_eq(nth(2, head(xs)), 5) and
        (nth(3, head(xs)) < 0) and
        al_truthy((
            lambda r:
                (
                    al_bool(al_num_eq(r, 3)) or
                    (
                        al_bool(al_num_eq(r, 12)) or
                        (al_bool(al_num_eq(r, 13)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
                    )
                )
        )(nth(1, head(xs))))):
        return xa_be_x64_rtc_epi(tail(xs), al_wrap((k + 1)), cons(head(xs), acc))
    elif (al_truthy(xa_be_x64_rtc_ins3_p(head(xs), 1, 4, 5)) and
        pairp(tail(xs)) and
        al_num_eq(head(nth(1, xs)), 19) and
        al_num_eq(nth(1, nth(1, xs)), 5) and
        pairp(tail(tail(xs))) and
        al_num_eq(head(nth(2, xs)), 21)):
        return cons(reverse(cons([19, 5], cons([1, 4, 5], acc))), tail(tail(tail(xs))))
    else:
        return None

# One combined list scan deciding the steady-state peephole passes for a function, returned as a bit mask:
# 1 a stub-hoisting candidate (a predicted-taken `cmp/test; jcc` targets a hoistable stub), 2 a convertible runtime
# call-then-return, 4 an arena call or catch-frame push (stub hoisting declined), 8 a frame-address escape (rbp-based
# `lea`) or catch-frame push (tail-call conversion declined).
def xa_be_x64_steady_prescan(xs, prev, stubs, jccs, flags):
    if (xs is None):
        if (pairp(jccs) and
            pairp(stubs) and
            al_truthy(xa_air_sroa_any_in_p(jccs, xa_obj_x64_str_set(stubs, {})))):
            return (flags | 1)
        else:
            return flags
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            return xa_be_x64_steady_prescan(tail(xs), ins, (
                cons(nth(1, ins), stubs)
                if (al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
                    al_truthy(xa_be_x64_sh_stub_list_p(tail(xs), 0)))
                else stubs
            ), jccs, flags)
        elif al_num_eq(op, 5):
            return xa_be_x64_steady_prescan(tail(xs), ins, stubs, (
                cons(nth(2, ins), jccs)
                if (pairp(prev) and
                    (xa_be_x64_sh_flag_src_mask(prev) >= 0) and
                    al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins))) and
                    al_truthy(xa_be_x64_sh_hot_arm_p(prev, nth(1, ins))))
                else jccs
            ), flags)
        elif al_num_eq(op, 9):
            tgt = nth(1, ins)
            f1 = ((flags | 4) if ((not stringp(tgt)) or (not (string_find(tgt, "arena", 0) < 0))) else flags)
            f2 = (
                (f1 | 2)
                if (al_num_eq((f1 & 2), 0) and
                    al_truthy(xa_be_x64_tco_rt_ok_p(tgt)) and
                    (not (xa_be_x64_rtc_epi((
                        tail(tail(xs))
                        if (pairp(tail(xs)) and al_truthy(xa_be_x64_rtc_mv_clear_p(nth(1, xs))))
                        else tail(xs)
                    ), 0, None) is None)))
                else f1
            )
            return xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, f2)
        elif (al_num_eq(op, 71) and al_num_eq(nth(1, ins), 208)):
            return xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, (flags | 12))
        elif al_truthy(xa_be_x64_sh_rbp_escape_p(ins)):
            return xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, (flags | 12))
        else:
            return xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, flags)

# True when `ins` lets the frame address escape: an rbp-based `lea` (base or SIB index), a register copy of rbp other
# than the teardown `mov rsp, rbp`, or rbp stored to memory or thread context.
def xa_be_x64_sh_rbp_escape_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 14):
        return al_bool(al_num_eq(nth(2, ins), 5))
    elif al_equal(__xar_case_k, 148):
        return (al_bool(al_num_eq(nth(2, ins), 5)) or al_bool(al_num_eq(nth(3, ins), 5)))
    elif al_equal(__xar_case_k, 1):
        return (al_bool(al_num_eq(nth(2, ins), 5)) and al_bool((not al_num_eq(nth(1, ins), 4))))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 145):
        return al_bool(al_num_eq(nth(3, ins), 5))
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79):
        return al_bool(al_num_eq(nth(2, ins), 5))
    else:
        return None

# Run the steady-state peephole passes a prescan mask selected: stub hoisting (with join-reload forwarding), then
# the runtime tail-call conversion. Declined wholesale when the frame pointer escapes (`l.fp.get`) and in sandbox or
# module-less builds.
def xa_be_x64_steady_peep(ir, fr, has_fp_get_p, call_arity_m, safe_min, cmod_out):
    if ((ir is None) or
        al_truthy(has_fp_get_p) or
        (cmod_out is None) or
        al_truthy(xa_cmod_sandbox_p(cmod_out))):
        return ir
    else:
        pf = xa_be_x64_steady_prescan(ir, None, None, None, 0)
        ir1 = (
            xa_be_x64_stub_hoist_run(ir, call_arity_m, safe_min)
            if (al_num_eq((pf & 1), 1) and al_num_eq((pf & 4), 0))
            else ir
        )
        if (al_num_eq((pf & 2), 2) and
            al_num_eq((pf & 8), 0) and
            (not (xa_be_x64_fr_alloca_base(fr) < 0)) and
            al_truthy(xa_be_x64_rt_tailcall_any_p(ir1))):
            return xa_be_x64_rt_tailcall(ir1, None)
        else:
            return ir1

# Runtime helpers `xa-be-x64-rt-tailcall` may tail-jump to: single-value allocators whose only failure, out of
# memory, is a fatal exit (shared with AArch64 TCO). Raising helpers (`rt_b_vec_ref`, `rt_add2`, ...)
# stay calls so runtime backtraces preserve the calling frame.
def xa_be_x64_tco_rt_ok_p(lbl):
    return (
        stringp(lbl) and
        (al_equal(lbl, "rt_alloc") or (al_equal(lbl, "rt_alloc_slow") or al_equal(lbl, "rt_b_cons")))
    )

# True when `xa-be-x64-rt-tailcall` would rewrite some call of `xs` (its first rewrite site is the first position
# passing the same test), so a list without one is kept as is.
def xa_be_x64_rt_tailcall_any_p(xs):
    if (xs is None):
        return None
    elif al_truthy((
        lambda ins:
            (
                (
                    (
                        lambda r1:
                            al_bool((not (xa_be_x64_rtc_epi(r1, 0, None) is None)))
                    )((
                            tail(tail(xs))
                            if (pairp(tail(xs)) and al_truthy(xa_be_x64_rtc_mv_clear_p(nth(1, xs))))
                            else tail(xs)
                        ))
                    if al_truthy(xa_be_x64_tco_rt_ok_p(nth(1, ins)))
                    else None
                )
                if al_num_eq(head(ins), 9)
                else None
            )
    )(head(xs))):
        return True
    else:
        return xa_be_x64_rt_tailcall_any_p(tail(xs))

# Rewrite every eligible runtime call-then-return into a tail jump.
def xa_be_x64_rt_tailcall(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 9) and al_truthy(xa_be_x64_tco_rt_ok_p(nth(1, ins)))):
            r1 = (
                tail(tail(xs))
                if (pairp(tail(xs)) and al_truthy(xa_be_x64_rtc_mv_clear_p(nth(1, xs))))
                else tail(xs)
            )
            ep = xa_be_x64_rtc_epi(r1, 0, None)
            if (ep is None):
                return xa_be_x64_rt_tailcall(tail(xs), cons(ins, acc))
            else:
                return xa_be_x64_rt_tailcall(tail(ep), cons([7, nth(1, ins)], xa_rev_prepend(head(ep), acc)))
        else:
            return xa_be_x64_rt_tailcall(tail(xs), cons(ins, acc))

# True when `ins` may grow the stack: a call, push, push-imm, `sub rsp`, `add rsp` with a negative or unknown
# immediate, or any other instruction writing rsp (fail closed).
def xa_be_x64_gs_grow_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 20):
        return True
    elif al_equal(__xar_case_k, 12):
        return al_bool(al_num_eq(nth(1, ins), 4))
    elif al_equal(__xar_case_k, 11):
        return (
            al_bool(al_num_eq(nth(1, ins), 4)) and
            al_bool((not (numberp(nth(2, ins)) and (nth(2, ins) >= 0))))
        )
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return al_bool(al_num_eq(nth(3, ins), 4))
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        return al_bool(al_num_eq(nth(2, ins), 4))
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 177) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return al_bool(al_num_eq(nth(1, ins), 4))
    else:
        return None

# Worklist walk over instruction indices reachable from the entry without crossing a frame push `(18 5)`: true when
# none of them grows the stack and every transfer is understood (body labels, external error/tail exits, returns).
# local
# !unique: seen: !map
def xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen: dict[Any, Any], budget):
    if (wl is None):
        return True
    elif (head(wl) in seen):
        return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, tail(wl), seen, budget)
    else:
        return xa_be_x64_gs_reach_walk(iv, n, lbl_pos, xa_be_x64_sh_path_body(iv, n, head(wl)), tail(wl), map_put(seen, head(wl), True), budget)

# Straight-line part of `xa-be-x64-gs-reach-ok-p` from index `i`; a label already covered ends the path.
# local
# !unique: seen: !map
def xa_be_x64_gs_reach_walk(iv, n, lbl_pos, i, wl, seen: dict[Any, Any], budget):
    if ((budget <= 0) or (i >= n)):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = head(ins)
        b1 = al_wrap((budget - 1))
        if al_num_eq(op, 0):
            if (i in seen):
                return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
            else:
                return xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, map_put(seen, i, True), b1)
        elif al_truthy(xa_be_x64_gs_push_rbp_p(ins)):
            return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
        elif al_truthy(xa_be_x64_gs_grow_p(ins)):
            return None
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            ti = lbl_pos.get(tgt)
            if (not (ti is None)):
                return xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), cons(ti, wl), seen, b1)
            elif al_truthy(xa_be_x64_peep_local_lbl_p(tgt)):
                return None
            else:
                return xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            tgt = nth(1, ins)
            ti = lbl_pos.get(tgt)
            if (not (ti is None)):
                return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, cons(ti, wl), seen, b1)
            elif al_truthy(xa_be_x64_peep_local_lbl_p(tgt)):
                return None
            else:
                return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
        elif (al_num_eq(op, 21) or (al_num_eq(op, 75) and al_truthy(xa_be_x64_sh_pause_exit_p(iv, i)))):
            return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
        elif al_num_eq(op, 60):
            return None
        else:
            return xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)

# Collect the indices of every frame push `(18 5)` in `iv`, requiring each to be followed by `mov rbp, rsp`;
# returns -1 on a malformed frame push.
def xa_be_x64_gs_pushes(iv, i, n, acc):
    if (i >= n):
        return acc
    elif al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i))):
        if ((al_wrap((i + 1)) < n) and
            al_truthy(xa_be_x64_rtc_ins3_p(al_vec_ref(iv, al_wrap((i + 1))), 1, 5, 4))):
            return xa_be_x64_gs_pushes(iv, al_wrap((i + 1)), n, cons(i, acc))
        else:
            return -1
    else:
        return xa_be_x64_gs_pushes(iv, al_wrap((i + 1)), n, acc)

# True when the flags register is dead at index `i`: every forward path rewrites RFLAGS before a conditional
# branch, cmov, setcc or carry use reads them (bounded; unknown transfers fail closed).
# local
# !unique: seen: !map
def xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen: dict[Any, Any], budget):
    if (wl is None):
        return True
    elif (head(wl) in seen):
        return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, tail(wl), seen, budget)
    else:
        return xa_be_x64_gs_flags_walk(iv, n, lbl_pos, xa_be_x64_sh_path_body(iv, n, head(wl)), tail(wl), map_put(seen, head(wl), True), budget)

# Straight-line part of `xa-be-x64-gs-flags-dead-p` from index `i`; a label already covered ends the path.
# local
# !unique: seen: !map
def xa_be_x64_gs_flags_walk(iv, n, lbl_pos, i, wl, seen: dict[Any, Any], budget):
    if ((budget <= 0) or (i >= n)):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = head(ins)
        b1 = al_wrap((budget - 1))
        if al_num_eq(op, 0):
            if (i in seen):
                return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
            else:
                return xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, map_put(seen, i, True), b1)
        elif (al_num_eq(op, 51) or al_num_eq(op, 191) or al_num_eq(op, 267)):
            return xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 60)):
            return None
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            tgt = nth(1, ins)
            ti = lbl_pos.get(tgt)
            if (not (ti is None)):
                return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, cons(ti, wl), seen, b1)
            elif al_truthy(xa_be_x64_peep_local_lbl_p(tgt)):
                return None
            else:
                return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
        elif (al_num_eq(op, 21) or (al_num_eq(op, 75) and al_truthy(xa_be_x64_sh_pause_exit_p(iv, i)))):
            return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
        else:
            u = xa_be_x64_lv_step(ins, 0, None, None, None, 61759)
            a = xa_be_x64_lv_step(ins, 131071, None, None, None, 61759)
            if (not al_num_eq((u & 65536), 0)):
                return None
            elif al_num_eq((a & 65536), 0):
                return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
            else:
                return xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)

# True when r11 and RFLAGS are dead at every frame-push index in `ps`.
def xa_be_x64_gs_clobber_ok_p(ps, iv, n, lbl_pos):
    if (ps is None):
        return True
    else:
        lc = xa_be_x64_gs_local_clobber(iv, head(ps), n, None, None, 24)
        if al_eq(lc, sym("live")):
            return None
        elif ((not al_eq(lc, sym("dead"))) and
            (not al_truthy(xa_be_x64_sh_dead_p(iv, n, lbl_pos, sym("reg"), 11, None, [head(ps)], {}, 512)))):
            return None
        elif ((not al_eq(lc, sym("dead"))) and
            (not al_truthy(xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, [head(ps)], {}, 512)))):
            return None
        else:
            return xa_be_x64_gs_clobber_ok_p(tail(ps), iv, n, lbl_pos)

# Straight-line r11/RFLAGS check from frame push index `i`: 'dead once both are written before any read, 'live on a
# read first, 'unknown at control flow, a label or after `k` instructions (the caller then runs the CFG walks).
def xa_be_x64_gs_local_clobber(iv, i, n, r11_done, fl_done, k):
    if ((i >= n) or (k <= 0)):
        return sym("unknown")
    else:
        ins = al_vec_ref(iv, i)
        op = head(ins)
        if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 0) or al_equal(__xar_k, 5) or al_equal(__xar_k, 6) or al_equal(__xar_k, 7) or al_equal(__xar_k, 8) or al_equal(__xar_k, 21) or al_equal(__xar_k, 51) or al_equal(__xar_k, 191) or al_equal(__xar_k, 267) or al_equal(__xar_k, 60) or al_equal(__xar_k, 75) else None))(op)):
            return sym("unknown")
        else:
            u = xa_be_x64_lv_step(ins, 0, None, None, None, 61759)
            a = xa_be_x64_lv_step(ins, 131071, None, None, None, 61759)
            if ((not al_truthy(r11_done)) and (not al_num_eq((u & 2048), 0))):
                return sym("live")
            elif ((not al_truthy(fl_done)) and (not al_num_eq((u & 65536), 0))):
                return sym("live")
            else:
                r1 = (r11_done if al_truthy(r11_done) else al_bool(al_num_eq((a & 2048), 0)))
                f1 = (fl_done if al_truthy(fl_done) else al_bool(al_num_eq((a & 65536), 0)))
                if (al_truthy(r1) and al_truthy(f1)):
                    return sym("dead")
                else:
                    return xa_be_x64_gs_local_clobber(iv, al_wrap((i + 1)), n, r1, f1, al_wrap((k - 1)))

# Rebuild `iv` from index `i` (dropping the entry guard at `g0 .. g0 + 2`) with the fast guard before each frame push.
def xa_be_x64_gs_rebuild(iv, i, n, g0, acc):
    if (i >= n):
        return reverse(acc)
    elif ((i >= g0) and (i < al_wrap((g0 + 3)))):
        return xa_be_x64_gs_rebuild(iv, al_wrap((i + 1)), n, g0, acc)
    elif al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i))):
        return xa_be_x64_gs_rebuild(iv, al_wrap((i + 1)), n, g0, cons(
            al_vec_ref(iv, i),
            cons([5, "be", "rt_sb_stack_err"], cons([22, 4, 11], cons([70, 11, 504], acc)))
        ))
    else:
        return xa_be_x64_gs_rebuild(iv, al_wrap((i + 1)), n, g0, cons(al_vec_ref(iv, i), acc))

# Cheap list precheck for guard sinking: the entry labels are followed by the fast guard, something other than the
# frame push comes next, and some frame push exists later.
def xa_be_x64_gs_precheck(xs):
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 0):
        return xa_be_x64_gs_precheck(tail(xs))
    else:
        return (
            (
                (
                    (
                        (
                            xa_be_x64_gs_has_push_p(tail(tail(tail(xs))))
                            if (not al_truthy(xa_be_x64_gs_push_rbp_p(nth(3, xs))))
                            else None
                        )
                        if al_truthy(xa_be_x64_gs_fast_guard_p(head(xs), nth(1, xs), nth(2, xs)))
                        else None
                    )
                    if pairp(tail(tail(tail(xs))))
                    else None
                )
                if pairp(tail(tail(xs)))
                else None
            )
            if pairp(tail(xs))
            else None
        )

# True when `xs` contains a frame push `(18 5)`.
def xa_be_x64_gs_has_push_p(xs):
    if (xs is None):
        return None
    elif al_truthy(xa_be_x64_gs_push_rbp_p(head(xs))):
        return True
    else:
        return xa_be_x64_gs_has_push_p(tail(xs))

# True for a frame push `push rbp` `(18 5)`.
def xa_be_x64_gs_push_rbp_p(ins):
    return (al_bool(al_num_eq(head(ins), 18)) and al_bool(al_num_eq(nth(1, ins), 5)))

# True when `a b c` are the 3-instruction fast stack guard `mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err`.
def xa_be_x64_gs_fast_guard_p(a, b, c):
    return (
        (
            (
                al_bool(al_num_eq(head(c), 5)) and
                (al_equal(nth(2, c), "rt_sb_stack_err") and al_equal(nth(1, c), "be"))
            )
            if al_truthy(xa_be_x64_rtc_ins3_p(b, 22, 4, 11))
            else None
        )
        if al_truthy(xa_be_x64_rtc_ins3_p(a, 70, 11, 504))
        else None
    )

# Index of the first non-label instruction of `iv` from `i`.
def xa_be_x64_gs_skip_lbls(iv, i, n):
    if ((i < n) and al_num_eq(head(al_vec_ref(iv, i)), 0)):
        return xa_be_x64_gs_skip_lbls(iv, al_wrap((i + 1)), n)
    else:
        return i

# Sink a function's entry fast guard onto its frame pushes when that leaves some path guard-free (outside sandbox
# builds); otherwise return `ir` unchanged.
def xa_be_x64_guard_sink(ir, cmod):
    if ((ir is None) or
        (cmod is None) or
        al_truthy(xa_cmod_sandbox_p(cmod)) or
        (not al_truthy(xa_be_x64_gs_precheck(ir)))):
        return ir
    elif al_truthy(xa_be_x64_gs_traps_only_p(ir)):
        return xa_be_x64_gs_sink_list(ir, None, None)
    else:
        return xa_be_x64_guard_sink_cfg(ir)

# True when every stack-growing instruction of `xs` sits inside a trap frame `push rbp; mov rbp, rsp; call trap;
# pause` (a frameless function whose only growth is its noreturn trap paths): there r11 and RFLAGS are dead at the
# frame push (the trap call clobbers both and never returns), so the guard moves without any CFG walk.
def xa_be_x64_gs_traps_only_p(xs):
    if (xs is None):
        return True
    elif al_truthy(xa_be_x64_gs_push_rbp_p(head(xs))):
        return (
            xa_be_x64_gs_traps_only_p(tail(tail(tail(tail(xs)))))
            if al_truthy(xa_be_x64_fgs_trap_frame_p(xs))
            else None
        )
    elif al_truthy(xa_be_x64_gs_grow_p(head(xs))):
        return None
    else:
        return xa_be_x64_gs_traps_only_p(tail(xs))

# True when `xs` starts with a trap frame `(18 5) (1 5 4) (9 trap) (75)` calling a noreturn runtime trap.
def xa_be_x64_fgs_trap_frame_p(xs):
    return (
        (
            (
                (
                    (
                        (pairp(tail(tail(tail(xs)))) and al_bool(al_num_eq(head(nth(3, xs)), 75)))
                        if al_truthy(xa_be_x64_gcd_noreturn_lbl_p(nth(1, nth(2, xs))))
                        else None
                    )
                    if al_num_eq(head(nth(2, xs)), 9)
                    else None
                )
                if pairp(tail(tail(xs)))
                else None
            )
            if al_truthy(xa_be_x64_rtc_ins3_p(nth(1, xs), 1, 5, 4))
            else None
        )
        if pairp(tail(xs))
        else None
    )

# Rebuild list `xs` without its entry guard (the first one seen, after the entry labels) and with the fast guard in
# front of every frame push, onto reversed `acc`.
def xa_be_x64_gs_sink_list(xs, dropped, acc):
    if (xs is None):
        return reverse(acc)
    elif ((not al_truthy(dropped)) and al_num_eq(head(head(xs)), 70)):
        return xa_be_x64_gs_sink_list(tail(tail(tail(xs))), True, acc)
    elif al_truthy(xa_be_x64_gs_push_rbp_p(head(xs))):
        return xa_be_x64_gs_sink_list(tail(xs), dropped, cons(head(xs), cons([5, "be", "rt_sb_stack_err"], cons([22, 4, 11], cons([70, 11, 504], acc)))))
    else:
        return xa_be_x64_gs_sink_list(tail(xs), dropped, cons(head(xs), acc))

# Guard sinking for functions with framed regions: CFG walks prove that no stack growth is reachable before a frame
# push and that r11 and RFLAGS are dead at every frame push.
def xa_be_x64_guard_sink_cfg(ir):
    if (ir is None):
        return ir
    else:
        iv = xa_air_list_to_vec(ir)
        n = al_len(iv)
        g0 = xa_be_x64_gs_skip_lbls(iv, 0, n)
        if (not ((al_wrap((g0 + 3)) < n) and
            al_truthy(xa_be_x64_gs_fast_guard_p(al_vec_ref(iv, g0), al_vec_ref(iv, al_wrap((g0 + 1))), al_vec_ref(iv, al_wrap((g0 + 2))))) and
            (not al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, al_wrap((g0 + 3)))))))):
            return ir
        else:
            ps = xa_be_x64_gs_pushes(iv, al_wrap((g0 + 3)), n, None)
            if ((not pairp(ps)) or (xa_list_len(ps) > 64)):
                return ir
            else:
                lbl_pos = xa_be_x64_sh_body_lbl_pos(iv, al_wrap((g0 + 3)), n, {})
                if (al_truthy(xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, [al_wrap((g0 + 3))], {}, 4096)) and
                    al_truthy(xa_be_x64_gs_clobber_ok_p(ps, iv, n, lbl_pos))):
                    return xa_be_x64_gs_rebuild(iv, 0, n, g0, None)
                else:
                    return ir

# Counts the `(blk-ref name ...)` operands naming each block anywhere in the worklist of operand trees, so a block
# reached by any branch, switch arm or handler edge other than the one being examined is never treated as single-entry.
# local
def xa_be_x64_nzc_refs(stk, m):
    if (stk is None):
        return m
    elif (not pairp(head(stk))):
        return xa_be_x64_nzc_refs(tail(stk), m)
    elif (al_eq(head(head(stk)), sym("blk-ref")) and pairp(tail(head(stk)))):
        nm = nth(1, head(stk))
        return xa_be_x64_nzc_refs(cons(tail(tail(head(stk))), tail(stk)), map_put(m, nm, al_wrap(((m.get(nm) if (nm in m) else 0) + 1))))
    else:
        return xa_be_x64_nzc_refs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), m)

# Pushes every instruction's and terminator's args of blocks i..n-1 onto acc, the worklist xa-be-x64-nzc-refs scans.
# local
def xa_be_x64_nzc_all_forms(blks, i, n, acc):
    if (i >= n):
        return acc
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        tm = xa_air_blk_term(b)
        return xa_be_x64_nzc_all_forms(blks, al_wrap((i + 1)), n, xa_be_x64_nzc_insts_forms(insts, 0, xa_air_v_ninsts(insts), (acc if (tm is None) else cons(xa_air_term_args(tm), acc))))

# Pushes the operand lists of instructions i..n-1 of one block onto acc.
# local
def xa_be_x64_nzc_insts_forms(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_x64_nzc_insts_forms(insts, al_wrap((i + 1)), n, cons(xa_air_inst_args(xa_air_v_inst_at(insts, i)), acc))

# Maps every single-destination instruction's SSA name to that instruction (AIR-L defines each name once).
# local
def xa_be_x64_nzc_defs(blks, i, n, m):
    if (i >= n):
        return m
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i))
        return xa_be_x64_nzc_defs(blks, al_wrap((i + 1)), n, xa_be_x64_nzc_defs_insts(insts, 0, xa_air_v_ninsts(insts), m))

# Adds the single-destination definitions of instructions i..n-1 to m.
# local
def xa_be_x64_nzc_defs_insts(insts, i, n, m):
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        return xa_be_x64_nzc_defs_insts(insts, al_wrap((i + 1)), n, (map_put(m, xa_air_v_dst_name(head(ds)), ins) if (pairp(ds) and (tail(ds) is None)) else m))

# Splits an `l.ne`/`l.eq` of an i64 variable and an integer immediate (either order) into (var-name . k), else nil.
# local
def xa_be_x64_nzc_var_imm(args, valtbl):
    a = nth(0, args)
    b = nth(1, args)
    if (al_eq(xa_air_v_op_tag(a), sym("var")) and
        al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
        al_equal(str(xa_air_v_op_type(a, valtbl)), "i64")):
        return cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b))
    elif (al_eq(xa_air_v_op_tag(b), sym("var")) and
        al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
        al_equal(str(xa_air_v_op_type(b, valtbl)), "i64")):
        return cons(xa_air_v_op_arg1(b), xa_air_v_op_arg1(a))
    else:
        return None

# True when `v` is `(l.val.bits p)` of a proven fixnum `p` (low 3 bits zero, so `v != 0` iff `(v >> 3) != 0`).
# local
def xa_be_x64_nzc_fix_bits_p(v, defs, valtbl):
    vd = defs.get(v)
    vargs = (
        xa_air_inst_args(vd)
        if ((not (vd is None)) and al_equal(str(xa_air_inst_op(vd)), "l.val.bits"))
        else None
    )
    p = (
        xa_air_v_op_arg1(head(vargs))
        if (pairp(vargs) and al_eq(xa_air_v_op_tag(head(vargs)), sym("var")))
        else None
    )
    vt = (None if (p is None) else valtbl.get(p))
    fs = (nth(2, vt) if pairp(vt) else None)
    pd = (None if (p is None) else defs.get(p))
    return (
        al_or(
            xa_air_v_has_fact_p(fs, "fix"),
            lambda: (al_bool((not (pd is None))) and al_equal(str(xa_air_inst_op(pd)), "l.fix.word"))
        )
        if (not (p is None))
        else None
    )

# True when i64 instruction `ins` computes zero exactly when var v equals k: `v ^ k`, `v - k`, `v + (-k)`,
# `~v` for k = -1, or `(l.sar v 3)` when `v-fix-p` proves low 3 bits of `v` zero (`k = 0`).
# local
def xa_be_x64_nzc_diff_p(ins, v, k, v_fix_p):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    a = nth(0, args)
    b = nth(1, args)
    a_v = (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), v))
    b_v = (al_eq(xa_air_v_op_tag(b), sym("var")) and al_equal(xa_air_v_op_arg1(b), v))
    a_k = (al_eq(xa_air_v_op_tag(a), sym("imm-i")) and al_bool(al_num_eq(xa_air_v_op_arg1(a), k)))
    b_k = (al_eq(xa_air_v_op_tag(b), sym("imm-i")) and al_bool(al_num_eq(xa_air_v_op_arg1(b), k)))
    if (not al_equal(str(xa_air_v_param_type(head(xa_air_inst_dsts(ins)))), "i64")):
        return None
    elif al_equal(op, "l.xor"):
        return al_or((b_k if al_truthy(a_v) else None), lambda: (a_k if al_truthy(b_v) else None))
    elif al_equal(op, "l.sub"):
        return (b_k if al_truthy(a_v) else None)
    elif al_equal(op, "l.add"):
        return al_or(
            (
                (al_eq(xa_air_v_op_tag(b), sym("imm-i")) and al_bool(al_num_eq((xa_air_v_op_arg1(b) + k), 0)))
                if al_truthy(a_v)
                else None
            ),
            lambda: (
                (al_eq(xa_air_v_op_tag(a), sym("imm-i")) and al_bool(al_num_eq((xa_air_v_op_arg1(a) + k), 0)))
                if al_truthy(b_v)
                else None
            )
        )
    elif al_equal(op, "l.not"):
        return (al_bool(al_num_eq(k, -1)) if al_truthy(a_v) else None)
    elif al_equal(op, "l.sar"):
        return (
            (
                (al_eq(xa_air_v_op_tag(b), sym("imm-i")) and al_bool(al_num_eq(xa_air_v_op_arg1(b), 3)))
                if al_truthy(a_v)
                else None
            )
            if al_truthy(v_fix_p)
            else None
        )
    else:
        return None

# Scans the instructions of a single-entry block in which v != k holds, adding to res the destination of each i64
# `l.ctz` whose operand is v (k = 0) or an earlier value of the block that is zero only when v = k.
# local
def xa_be_x64_nzc_scan(insts, i, n, v, k, v_fix_p, nzs, res):
    if (i >= n):
        return res
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        d = (head(ds) if (pairp(ds) and (tail(ds) is None)) else None)
        args = xa_air_inst_args(ins)
        a = (head(args) if pairp(args) else None)
        if (d is None):
            return xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, nzs, res)
        elif (al_equal(str(xa_air_inst_op(ins)), "l.ctz") and
            al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_equal(str(xa_air_v_param_type(d)), "i64") and
            (xa_air_v_op_arg1(a) in nzs)):
            return xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, nzs, map_put(res, xa_air_v_dst_name(d), True))
        elif al_truthy(xa_be_x64_nzc_diff_p(ins, v, k, v_fix_p)):
            return xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, map_put(nzs, xa_air_v_dst_name(d), True), res)
        else:
            return xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, nzs, res)

# For block i ending in `br c T F` with c = `v != k` (or `v == k`), scans the arm where v != k when that arm is not
# the entry block, is not the other arm too, and has exactly one incoming reference (this branch).
# local
def xa_be_x64_nzc_blk(blks, i, defs, refs, valtbl, entry, res):
    tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
    targs = (xa_air_term_args(tm) if (not (tm is None)) else None)
    c = (head(targs) if pairp(targs) else None)
    cdef = (
        defs.get(xa_air_v_op_arg1(c))
        if ((not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "br") and
            al_eq(xa_air_v_op_tag(c), sym("var")) and
            (xa_air_v_op_arg1(c) in defs))
        else None
    )
    cop = ("" if (cdef is None) else str(xa_air_inst_op(cdef)))
    vk = (
        xa_be_x64_nzc_var_imm(xa_air_inst_args(cdef), valtbl)
        if (al_equal(cop, "l.ne") or al_equal(cop, "l.eq"))
        else None
    )
    tn = (None if (vk is None) else xa_air_v_op_arg1(nth(1, targs)))
    fn = (None if (vk is None) else xa_air_v_op_arg1(nth(2, targs)))
    sn = (tn if al_equal(cop, "l.ne") else fn)
    if ((vk is None) or
        (not stringp(tn)) or
        (not stringp(fn)) or
        al_equal(tn, fn) or
        al_equal(sn, entry) or
        (not (sn in refs)) or
        (not al_num_eq(refs.get(sn), 1))):
        return res
    else:
        return xa_be_x64_nzc_target(blks, 0, xa_air_v_nblks(blks), sn, head(vk), tail(vk), (xa_be_x64_nzc_fix_bits_p(head(vk), defs, valtbl) if al_num_eq(tail(vk), 0) else None), res)

# Finds block sn and scans it with v != k known (an initial nonzero set {v} when k = 0).
# local
def xa_be_x64_nzc_target(blks, j, n, sn, v, k, v_fix_p, res):
    if (j >= n):
        return res
    elif al_equal(xa_air_blk_name(xa_air_v_blk_at(blks, j)), sn):
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, j))
        return xa_be_x64_nzc_scan(insts, 0, xa_air_v_ninsts(insts), v, k, v_fix_p, (map_put({}, v, True) if al_num_eq(k, 0) else {}), res)
    else:
        return xa_be_x64_nzc_target(blks, al_wrap((j + 1)), n, sn, v, k, v_fix_p, res)

# Applies xa-be-x64-nzc-blk to blocks i..n-1.
# local
def xa_be_x64_nzc_blks(blks, i, n, defs, refs, valtbl, entry, res):
    if (i >= n):
        return res
    else:
        return xa_be_x64_nzc_blks(blks, al_wrap((i + 1)), n, defs, refs, valtbl, entry, xa_be_x64_nzc_blk(blks, i, defs, refs, valtbl, entry, res))

# True when some instruction of blocks i..n-1 is an `l.ctz` (so functions without one skip the analysis).
# local
def xa_be_x64_nzc_has_ctz_p(blks, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_be_x64_nzc_insts_ctz_p(xa_air_blk_insts(xa_air_v_blk_at(blks, i)), 0, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, i))))):
        return True
    else:
        return xa_be_x64_nzc_has_ctz_p(blks, al_wrap((i + 1)), n)

# True when one of instructions i..n-1 is an `l.ctz`.
# local
def xa_be_x64_nzc_insts_ctz_p(insts, i, n):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "l.ctz"):
        return True
    else:
        return xa_be_x64_nzc_insts_ctz_p(insts, al_wrap((i + 1)), n)

# Map of the `l.ctz` destinations whose i64 operand is nonzero on every path: the ctz sits in the sole successor
# reached when a dominating `v != k` branch holds, and its operand is v (k = 0) or a value zero only at v = k.
# Returns nil for functions without l.ctz. The x86-64 backend then emits a bare tzcnt (op 189).
def xa_be_x64_nz_ctz_map(air_fn):
    blks = xa_air_fn_blocks(air_fn)
    n = xa_air_v_nblks(blks)
    if (al_num_eq(n, 0) or (not al_truthy(xa_be_x64_nzc_has_ctz_p(blks, 0, n)))):
        return None
    else:
        refs = xa_be_x64_nzc_refs(xa_be_x64_nzc_all_forms(blks, 0, n, None), {})
        defs = xa_be_x64_nzc_defs(blks, 0, n, {})
        return xa_be_x64_nzc_blks(blks, 0, n, defs, refs, xa_air_fn_valtbl(air_fn), xa_air_blk_name(xa_air_v_blk_at(blks, 0)), {})

# True when ctx (slot 14, xa-be-x64-nz-ctz-map) proves the source of the `l.ctz` with destination d0 nonzero.
def xa_be_x64_nz_ctz_p(ctx, d0):
    m = (al_at(ctx, 14) if (al_len(ctx) > 14) else None)
    return (al_bool((not (m is None))) and al_bool((xa_air_v_dst_name(d0) in m)))

# MIR ALU opcode (23 add, 24 sub, 25 or, 26 and, 27 xor) of an i64 combine whose one operand is var w (the left
# one for sub), or 0.
# local
def xa_be_x64_rmw_op(ins, w):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    a = nth(0, args)
    b = nth(1, args)
    a_w = (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), w))
    b_w = (al_eq(xa_air_v_op_tag(b), sym("var")) and al_equal(xa_air_v_op_arg1(b), w))
    code = (23 if al_equal(op, "l.add") else (24 if al_equal(op, "l.sub") else (25 if al_equal(op, "l.or") else (26 if al_equal(op, "l.and") else (27 if al_equal(op, "l.xor") else 0)))))
    if (al_num_eq(code, 0) or (al_truthy(a_w) and al_truthy(b_w))):
        return 0
    elif al_num_eq(code, 24):
        if al_truthy(a_w):
            return 24
        else:
            return 0
    elif (al_truthy(a_w) or al_truthy(b_w)):
        return code
    else:
        return 0

# True for the AIR-L ops that may sit between the fused load and its combine: register-only and unable to trap,
# store or call, so delaying the load past them changes nothing.
# local
def xa_be_x64_rmw_pure_p(ins):
    return xa_air_rt_in_list_p(
        str(xa_air_inst_op(ins)),
        [
            "l.add",
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.not",
            "l.neg",
            "l.ctz",
            "l.clz",
            "l.popcnt",
            "l.eq",
            "l.ne",
            "l.lt",
            "l.le",
            "l.gt",
            "l.ge",
            "l.ult",
            "l.ule",
            "l.ugt",
            "l.uge",
            "l.zext",
            "l.sext",
            "l.trunc"
        ]
    )

# Index of the combine using w within the next `fuel` instructions after i (all pure until then), or -1.
# local
def xa_be_x64_rmw_find_op(insts, k, n, w, fuel):
    if ((k >= n) or (fuel <= 0)):
        return -1
    elif (xa_be_x64_rmw_op(xa_air_v_inst_at(insts, k), w) > 0):
        return k
    elif al_truthy(xa_be_x64_rmw_pure_p(xa_air_v_inst_at(insts, k))):
        return xa_be_x64_rmw_find_op(insts, al_wrap((k + 1)), n, w, al_wrap((fuel - 1)))
    else:
        return -1

# GPR of var operand o under the function's allocation, or -1 when it is not a register-resident var.
# local
def xa_be_x64_rmw_gpr(o, ctx):
    if al_eq(xa_air_v_op_tag(o), sym("var")):
        return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(o), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4)))
    else:
        return -1

# True when `ins` is a plain i64 `l.load`/`l.store` whose first two non-type operands are vars named p and o.
# local
def xa_be_x64_rmw_mem_p(ins, opname, p, o):
    args = xa_air_inst_args(ins)
    return (
        al_equal(str(xa_air_inst_op(ins)), opname) and
        (
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) and
            (
                al_equal(str(xa_air_v_op_arg1(head(args))), "i64") and
                (
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                    (
                        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
                        (
                            al_bool((p is None)) or
                            (al_equal(xa_air_v_op_arg1(nth(1, args)), p) and al_equal(xa_air_v_op_arg1(nth(2, args)), o))
                        )
                    )
                )
            )
        )
    )

# Records one fusible triple starting at load index i of a block in m: the load and combine are skipped and the
# store becomes `(op [b+i], x)`. Requires single-use i64 results, the combine directly before the store, the same
# register-resident base/offset vars on both memory ops, and only pure ops between load and combine.
# local
def xa_be_x64_rmw_at(insts, i, n, ctx, m):
    ld = xa_air_v_inst_at(insts, i)
    ds = xa_air_inst_dsts(ld)
    if (not (pairp(ds) and
        (tail(ds) is None) and
        al_equal(str(xa_air_v_param_type(head(ds))), "i64") and
        al_truthy(xa_be_x64_rmw_mem_p(ld, "l.load", None, None)))):
        return m
    else:
        w = xa_air_v_dst_name(head(ds))
        args = xa_air_inst_args(ld)
        p = xa_air_v_op_arg1(nth(1, args))
        o = xa_air_v_op_arg1(nth(2, args))
        k = (
            xa_be_x64_rmw_find_op(insts, al_wrap((i + 1)), n, w, 8)
            if al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), w), 1)
            else -1
        )
        a = (xa_air_v_inst_at(insts, k) if (k >= 0) else None)
        ads = (None if (a is None) else xa_air_inst_dsts(a))
        nw = (
            xa_air_v_dst_name(head(ads))
            if (pairp(ads) and (tail(ads) is None) and al_equal(str(xa_air_v_param_type(head(ads))), "i64"))
            else None
        )
        s = (
            xa_air_v_inst_at(insts, al_wrap((k + 1)))
            if ((not (nw is None)) and (al_wrap((k + 1)) < n))
            else None
        )
        sv = (None if (s is None) else nth(3, xa_air_inst_args(s)))
        bg = xa_be_x64_rmw_gpr(nth(1, args), ctx)
        ig = xa_be_x64_rmw_gpr(nth(2, args), ctx)
        if (not ((not (s is None)) and
            al_truthy(xa_be_x64_rmw_mem_p(s, "l.store", p, o)) and
            al_eq(xa_air_v_op_tag(sv), sym("var")) and
            al_equal(xa_air_v_op_arg1(sv), nw) and
            al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), nw), 1) and
            (al_truthy(xa_be_x64_sib_regs_ok_p(bg, ig)) or al_truthy(xa_be_x64_sib_regs_ok_p(ig, bg))))):
            return m
        else:
            aargs = xa_air_inst_args(a)
            x = (
                nth(1, aargs)
                if (al_eq(xa_air_v_op_tag(head(aargs)), sym("var")) and al_equal(xa_air_v_op_arg1(head(aargs)), w))
                else head(aargs)
            )
            swap = al_bool((not al_truthy(xa_be_x64_sib_regs_ok_p(bg, ig))))
            if (not (al_eq(xa_air_v_op_tag(x), sym("var")) or
                (al_eq(xa_air_v_op_tag(x), sym("imm-i")) and al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(x)))))):
                return m
            else:
                return map_put(map_put(map_put(m, ("s:" + w), True), ("s:" + nw), True), ("r:" + nw), [(ig if al_truthy(swap) else bg), (bg if al_truthy(swap) else ig), x, xa_be_x64_rmw_op(a, w)])

# Scans instructions i..n-1 of one block for fusible read-modify-write triples.
# local
def xa_be_x64_rmw_insts(insts, i, n, ctx, m):
    if (i >= n):
        return m
    else:
        return xa_be_x64_rmw_insts(insts, al_wrap((i + 1)), n, ctx, xa_be_x64_rmw_at(insts, i, n, ctx, m))

# Scans blocks i..n-1.
# local
def xa_be_x64_rmw_blks(blks, i, n, ctx, m):
    if (i >= n):
        return m
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i))
        return xa_be_x64_rmw_blks(blks, al_wrap((i + 1)), n, ctx, xa_be_x64_rmw_insts(insts, 0, xa_air_v_ninsts(insts), ctx, m))

# Map of the fused read-modify-write triples of a function (keys "s:<load or combine dst>" are skipped,
# "r:<combine dst>" gives the store's `(base-gpr idx-gpr x-operand alu-op)`), or nil when there is none.
def xa_be_x64_rmw_map(air_fn, ctx):
    blks = xa_air_fn_blocks(air_fn)
    m = xa_be_x64_rmw_blks(blks, 0, xa_air_v_nblks(blks), ctx, {})
    if al_num_eq(al_len(m), 0):
        return None
    else:
        return m

# True for the ALU opcodes a read-modify-write (190) may name.
def xa_be_x64_rmw_alu_p(op):
    return (numberp(op) and (al_bool((not f64p(op))) and (al_bool((op >= 23)) and al_bool((op <= 27)))))

# The fusion entry of AIR instruction ins (ctx slot 15): 'skip for a fused load or combine, the store's entry for a
# fused store, else nil.
def xa_be_x64_rmw_entry(ctx, ins):
    m = (al_at(ctx, 15) if (al_len(ctx) > 15) else None)
    if (m is None):
        return None
    else:
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and (tail(ds) is None) and (("s:" + xa_air_v_dst_name(head(ds))) in m)):
            return sym("skip")
        elif ((ds is None) and
            al_equal(str(xa_air_inst_op(ins)), "l.store") and
            pairp(tail(tail(tail(xa_air_inst_args(ins))))) and
            al_eq(xa_air_v_op_tag(nth(3, xa_air_inst_args(ins))), sym("var"))):
            return m.get(("r:" + xa_air_v_op_arg1(nth(3, xa_air_inst_args(ins)))))
        else:
            return None

# True when one of instructions i..j-1 (below n) belongs to a fused read-modify-write triple, so no lookahead
# fusion may consume it (its load or combine is skipped and its store reads the operands' registers).
def xa_be_x64_rmw_near_p(ctx, insts, i, j, n):
    if ((i >= j) or (i >= n) or (not (al_len(ctx) > 15)) or (al_at(ctx, 15) is None)):
        return None
    elif (not (xa_be_x64_rmw_entry(ctx, xa_air_v_inst_at(insts, i)) is None)):
        return True
    else:
        return xa_be_x64_rmw_near_p(ctx, insts, al_wrap((i + 1)), j, n)

# Emits a fused store `(190 b i x 0 op)`, loading an immediate or spilled combine operand into r11 first.
def xa_be_x64_emit_rmw(e, ctx, st):
    x = nth(2, e)
    xg = xa_be_x64_rmw_gpr(x, ctx)
    if (xg >= 0):
        return xa_be_x64_emit([190, nth(0, e), nth(1, e), xg, 0, nth(3, e)], st)
    else:
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(
            x,
            11,
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            None,
            al_at(ctx, 1),
            __th_1
        )
        return xa_be_x64_emit([190, nth(0, e), nth(1, e), 11, 0, nth(3, e)], __th_2)

# Map each block id to the ids of its distinct CFG predecessors (terminator and `h.catch.enter` successors).
# !unique: acc: !map, -> !map
def xa_be_x64_pred_sets(blks, b, nb, bmap, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return acc
    else:
        return xa_be_x64_pred_sets(blks, al_wrap((b + 1)), nb, bmap, xa_be_x64_pred_add(b, xa_air_opt_blk_succs(xa_air_v_blk_at(blks, b), bmap), acc))

# Record block `b` as a predecessor of every successor id in `ss`.
# !unique: acc: !map, -> !map
def xa_be_x64_pred_add(b, ss, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ss is None):
        return acc
    else:
        return xa_be_x64_pred_add(b, tail(ss), map_put(acc, head(ss), cons(b, acc.get(head(ss)))))

# Layout align map with fallthrough-only blocks marked `'ft`; skipped when no non-entry block is a loop header.
def xa_be_x64_ft_align_m(ord, blks, bmap, align_m):
    nb = xa_air_v_nblks(blks)
    if ((nb <= 1) or (not al_truthy(xa_be_x64_blks_has_lh_p(blks, 1, nb)))):
        return align_m
    else:
        return xa_be_x64_ft_align_loop(ord, None, xa_be_x64_pred_sets(blks, 0, nb, bmap, {}), align_m)

# Walk the layout order `ord` (previous block id `prev`) marking fallthrough-only blocks with no align record.
def xa_be_x64_ft_align_loop(ord, prev, pc, align_m):
    if (ord is None):
        return align_m
    else:
        bid = head(ord)
        ps = (pc.get(bid) if (bid in pc) else None)
        ft = (
            al_bool((not (prev is None))) and
            (
                pairp(ps) and
                (
                    al_bool((tail(ps) is None)) and
                    (al_equal(head(ps), prev) and (al_bool((align_m is None)) or al_bool((not (bid in align_m)))))
                )
            )
        )
        return xa_be_x64_ft_align_loop(tail(ord), bid, pc, (map_put(({} if (align_m is None) else align_m), bid, sym("ft")) if al_truthy(ft) else align_m))

# Emit prologue, entry parameter setup, and lowered hot+cold blocks into one x86-64 IR instruction list with optional
# `sv-m` and `td`, finishing with stack-guard sinking onto the function's frame pushes.
def xa_be_x64_emit_fn_body_sv_td(air_l_fn, ra_res, loc_map, vmap, fr, fn_lbl_map, data_map, fn_lbl, entry_aliases, noguard_p, blk_lbl_map, bmap, use_cnt_m, bjoin_m, emit_ord, target, clo_self_vids, cmod1, sv_m, td):
    blks = xa_air_fn_blocks(air_l_fn)
    fscan_fl = (al_at(fr, 26) if (al_len(fr) > 26) else None)
    has_sw = (
        head(xa_be_x64_fn_has_jtbl_or_fp_p(blks, 0, xa_air_v_nblks(blks), None, None))
        if (fscan_fl is None)
        else al_bool((not al_num_eq((fscan_fl & 8), 0)))
    )
    has_fp_get = (
        tail(xa_be_x64_fn_has_jtbl_or_fp_p(blks, 0, xa_air_v_nblks(blks), None, None))
        if (fscan_fl is None)
        else al_bool((not al_num_eq((fscan_fl & 4), 0)))
    )
    jbl_res = (
        xa_be_x64_alloc_jtbl_blk_lbls(
            air_l_fn,
            emit_ord,
            bmap,
            bjoin_m,
            [
                fn_lbl_map,
                data_map,
                loc_map,
                vmap,
                fr,
                ra_res,
                blk_lbl_map,
                bmap,
                use_cnt_m,
                bjoin_m,
                None,
                None,
                None,
                td
            ],
            cmod1
        )
        if al_truthy(has_sw)
        else cons(None, cmod1)
    )
    jtbl_blk_m = head(jbl_res)
    cmod2 = tail(jbl_res)
    layout = xa_air_opt_loop_layout(emit_ord, blks, bmap, None, None)
    ctx0 = [
        fn_lbl_map,
        data_map,
        loc_map,
        vmap,
        fr,
        ra_res,
        blk_lbl_map,
        bmap,
        use_cnt_m,
        bjoin_m,
        xa_be_x64_ft_align_m(head(layout), blks, bmap, tail(layout)),
        xa_be_leaf_ut_al_map(xa_air_ra_res_save_plan(ra_res), {}),
        jtbl_blk_m,
        td,
        xa_be_x64_nz_ctz_map(air_l_fn),
        None
    ]
    ctx = vec_set(ctx0, 15, xa_be_x64_rmw_map(air_l_fn, ctx0))
    st0 = [None, None, xa_dws_x64_reset(cmod2)]
    st1 = xa_be_x64_emit_prologue_opts(fn_lbl, entry_aliases, noguard_p, fr, st0)
    st2 = xa_be_x64_emit_entry_params_dm(
        air_l_fn,
        ra_res,
        loc_map,
        vmap,
        fr,
        target,
        clo_self_vids,
        data_map,
        st1
    )
    st3 = xa_be_x64_lower_blks_loop(head(layout), air_l_fn, ctx, st2)
    dbg_m = xa_dws_x64_map(st3)
    cold_ir = reverse(nth(1, st3))
    ir_raw = xa_rev_prepend(nth(0, st3), cold_ir)
    cold_first = (None if (cold_ir is None) else head(cold_ir))
    cold_set0 = xa_be_x64_cold_lbl_set(head(layout), blks, bjoin_m, blk_lbl_map, None)
    gcd_cold_m = (
        map_put(({} if (cold_set0 is None) else cold_set0), nth(1, cold_first), True)
        if (pairp(cold_first) and al_num_eq(head(cold_first), 0))
        else cold_set0
    )
    call_ar_m = (
        None
        if al_num_eq(((17 if (fscan_fl is None) else fscan_fl) & 17), 0)
        else xa_be_x64_collect_fn_arities(blks, 0, xa_air_v_nblks(blks), fn_lbl_map, {})
    )
    isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "isr")
    leaf_cabi_p = al_bool((not (xa_be_leaf_ctx_of(data_map) is None)))
    mv_ret_p = al_bool((xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0) >= 2))
    ir_peep = (
        ir_raw
        if al_truthy(isr_p)
        else xa_be_x64_peephole_sv_ex(
            ir_raw,
            fr,
            has_sw,
            has_fp_get,
            cmod1,
            nth(2, st3),
            cold_first,
            call_ar_m,
            sv_m,
            mv_ret_p
        )
    )
    ir_rcs = (
        ir_peep
        if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
        else xa_be_x64_remap_callee_saved_ex(ir_peep, fr, clo_self_vids, has_fp_get, call_ar_m, mv_ret_p)
    )
    ir_gcd = (
        xa_be_x64_trim_frame(ir_rcs, fr)
        if al_truthy(isr_p)
        else xa_be_x64_gcd(xa_be_x64_trim_frame(ir_rcs, fr), fr, cmod1, nth(2, st3), gcd_cold_m)
    )
    ccw_res = (
        cons(ir_gcd, nth(2, st3))
        if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
        else xa_be_x64_cold_call_wrap(
            ir_gcd,
            air_l_fn,
            fr,
            gcd_cold_m,
            clo_self_vids,
            has_sw,
            has_fp_get,
            call_ar_m,
            nth(2, st3)
        )
    )
    sw_res = (
        ccw_res
        if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
        else xa_be_x64_shrink_wrap_ex(
            head(ccw_res),
            air_l_fn,
            fr,
            fn_lbl,
            noguard_p,
            sv_m,
            use_cnt_m,
            tail(ccw_res)
        )
    )
    fx_res = xa_be_x64_fix_ext_jcc(head(sw_res), fr, tail(sw_res), al_bool((not al_eq(ir_rcs, ir_peep))))
    ir_dead0 = xa_be_x64_drop_dead_blks(head(fx_res), None)
    ir_dead = (
        ir_dead0
        if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
        else xa_be_x64_guard_sink(ir_dead0, tail(fx_res))
    )
    ir_clean0 = (
        ir_dead
        if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
        else xa_be_x64_compact_raw_frame_ex(
            ir_dead,
            air_l_fn,
            fr,
            noguard_p,
            has_fp_get,
            (
                al_bool((not al_truthy(xa_tgt_win64_abi_p(target)))) and
                al_bool((not al_truthy(xa_cmod_sandbox_p(tail(fx_res)))))
            )
        )
    )
    ir_clean = (
        ir_clean0
        if (al_truthy(isr_p) or
            al_truthy(xa_cmod_sandbox_p(tail(fx_res))) or
            al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "ffi-export")) or
            (stringp(fn_lbl) and (al_len(fn_lbl) >= 3) and al_truthy(string_eq_at(fn_lbl, 0, "rt_"))))
        else (
            lambda no_eh:
                (
                    lambda o2_reloc:
                        (
                            lambda rets:
                                (
                                    lambda sr0:
                                        (
                                            lambda sr:
                                                xa_be_x64_pp_r2_pass_ex4(ir_clean0, sr, (no_eh if (not al_truthy(has_sw)) else None), o2_reloc)
                                        )((
                                                sym("sr1")
                                                if (al_truthy(sr0) and
                                                    ((rets is None) or
                                                        ((not al_equal(str(head(rets)), "i128")) and (not al_equal(str(head(rets)), "u128")))))
                                                else sr0
                                            ))
                                )((
                                        (
                                            xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "sv-nomv")
                                            if (xa_list_len(rets) <= 1)
                                            else None
                                        )
                                        if (not al_truthy(mv_ret_p))
                                        else None
                                    ))
                        )(xa_air_fn_rets(air_l_fn))
                )((
                        sym("o2")
                        if (al_truthy(no_eh) and al_truthy(xa_cmod_o2_p(cmod1)) and (not al_truthy(leaf_cabi_p)))
                        else no_eh
                    ))
        )(al_bool((not al_truthy(xa_air_ra_blocks_have_handler_p(blks, 0, xa_air_v_nblks(blks))))))
    )
    return xa_dws_x64_finish_fn(
        xa_be_x64_guard_sink(ir_clean, tail(fx_res)),
        dbg_m,
        fn_lbl,
        air_l_fn,
        loc_map,
        vmap,
        fr,
        al_bool((not al_eq(ir_rcs, ir_peep))),
        (
            al_bool((not al_truthy(xa_be_x64_fr_counted_p(fr)))) and
            (
                al_bool((not al_truthy(xa_be_x64_fr_frameless_p(fr)))) and
                al_bool((not al_eq(ir_clean0, ir_dead)))
            )
        ),
        tail(fx_res)
    )

# Split a counted frame's IR at the end of its prologue: entry labels, optional stack guard, push rbp,
# mov rbp, rsp, push-i N-TOT, the saved-root pushes ROOTS, exactly N-TOT - |ROOTS| nil pushes, then an optional
# sub rsp. Returns (reversed-prefix-with-push-i-of-|ROOTS| raw-sub rest), or nil for any other shape.
def xa_be_x64_gcd_split(xs, n_tot, roots, k, phase, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        __xar_case_k = phase
        if al_equal(__xar_case_k, 0):
            if al_num_eq(head(ins), 0):
                return xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
            elif al_equal(ins, [70, 11, 504]):
                return xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
            elif al_equal(ins, [22, 4, 11]):
                return xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
            elif al_equal(ins, [5, "be", "rt_sb_stack_err"]):
                return xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
            elif al_equal(ins, [18, 5]):
                return xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 1, cons(ins, acc))
            else:
                return None
        elif al_equal(__xar_case_k, 1):
            if al_equal(ins, [1, 5, 4]):
                return xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 2, cons(ins, acc))
            else:
                return None
        elif al_equal(__xar_case_k, 2):
            if al_equal(ins, [20, n_tot]):
                return xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 3, cons([20, k], acc))
            else:
                return None
        elif al_equal(__xar_case_k, 3):
            if (not (roots is None)):
                if al_equal(ins, [18, xa_be_x64_gpr_id(head(roots))]):
                    return xa_be_x64_gcd_split(tail(xs), n_tot, tail(roots), k, 3, cons(ins, acc))
                else:
                    return None
            else:
                return xa_be_x64_gcd_skip_nils(xs, al_wrap((n_tot - k)), acc)
        else:
            return None

# Drop exactly n nil pushes (push-i 7) and an optional following sub rsp (see xa-be-x64-gcd-split).
def xa_be_x64_gcd_skip_nils(xs, n, acc):
    if (n > 0):
        if ((not (xs is None)) and al_equal(head(xs), [20, 7])):
            return xa_be_x64_gcd_skip_nils(tail(xs), al_wrap((n - 1)), acc)
        else:
            return None
    elif ((not (xs is None)) and
        al_num_eq(head(head(xs)), 12) and
        al_equal(nth(1, head(xs)), 4) and
        numberp(nth(2, head(xs)))):
        return [acc, nth(2, head(xs)), tail(xs)]
    else:
        return [acc, 0, xs]

# True when `lbl` is a machine-checked fatal runtime trap emitted by `xa-be-x64-emit-trap-call*` or fuel tick
# that never returns to the instruction after `call` (so the trailing `pause` is an unreachable exit for `xa-gcd-run`).
def xa_be_x64_gcd_noreturn_lbl_p(lbl):
    return (
        stringp(lbl) and
        (
            al_bool((not al_equal(lbl, "rt_err_i64_msg"))) and
            (
                (al_bool((al_len(lbl) > 7)) and al_equal(al_sub(lbl, 0, 7), "rt_err_")) or
                (
                    al_equal(lbl, "rt_prim_oob") or
                    (
                        al_equal(lbl, "rt_prim_oob_val") or
                        (
                            al_equal(lbl, "rt_div_zero") or
                            (
                                al_equal(lbl, "rt_sb_cap_err") or
                                (
                                    al_equal(lbl, "rt_sb_stack_err") or
                                    (
                                        al_equal(lbl, "rt_sandbox_fuel_err") or
                                        (al_equal(lbl, "rt_gc_oom") or (al_equal(lbl, "rt_fatal_str") or al_equal(lbl, "rt_b_error")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Produce a 1-to-1 same-index shadow instruction list for `xa-gcd-run` where any `(75)` (`pause`) immediately after
# a fatal trap call becomes `(46 0)` (an unreachable exit event in `xa-gcd-fwd`), preventing GC-slot liveness from
# bleeding backward from unrelated cold blocks through `pause` to function entry.
def xa_be_x64_gcd_mark_traps(xs, prev_trap_p, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_truthy(prev_trap_p) and al_num_eq(op, 75)):
            return xa_be_x64_gcd_mark_traps(tail(xs), None, cons([46, 0], acc))
        else:
            return xa_be_x64_gcd_mark_traps(tail(xs), (xa_be_x64_gcd_noreturn_lbl_p(nth(1, ins)) if al_num_eq(op, 9) else None), cons(ins, acc))

# True when any planned dynamic GC count store falls inside hot code (`idx < cold-idx`).
def xa_be_x64_gcd_has_hot_plan_p(plan, cold_idx):
    if (plan is None):
        return None
    elif (head(head(plan)) < cold_idx):
        return True
    else:
        return xa_be_x64_gcd_has_hot_plan_p(tail(plan), cold_idx)

# Split the hot prefix `0 .. cold-idx - 1` into basic blocks `(vec bid max-plan succs ft-p has-ind)`
# and `lbl -> bid` map, recording the largest planned GC count store inside each hot block.
def xa_be_x64_gcd_hot_blks(xs, i, cold_idx, plan, bid, cur_mp, cur_succ, cur_ind, has_ins, lbl_m, acc):
    if ((xs is None) or (i >= cold_idx)):
        acc1 = (cons([bid, cur_mp, cur_succ, None, cur_ind], acc) if al_truthy(has_ins) else acc)
        return cons(xa_air_list_to_vec(reverse(acc1)), lbl_m)
    else:
        ins = head(xs)
        op = head(ins)
        p_hit = (pairp(plan) and al_bool(al_num_eq(head(head(plan)), i)))
        mp1 = (xa_be_x64_max2(cur_mp, nth(2, head(plan))) if al_truthy(p_hit) else cur_mp)
        plan1 = (tail(plan) if al_truthy(p_hit) else plan)
        if al_num_eq(op, 0):
            if (not al_truthy(has_ins)):
                return xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, bid, mp1, cur_succ, cur_ind, None, map_put(lbl_m, nth(1, ins), bid), acc)
            else:
                nbid = al_wrap((bid + 1))
                return xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, nbid, 0, None, None, None, map_put(lbl_m, nth(1, ins), nbid), cons([bid, cur_mp, cur_succ, True, cur_ind], acc))
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            return xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, bid, mp1, cons(nth(2, ins), cur_succ), cur_ind, True, lbl_m, acc)
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            return xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, al_wrap((bid + 1)), 0, None, None, None, lbl_m, cons([bid, mp1, cons(nth(1, ins), cur_succ), None, cur_ind], acc))
        elif (al_num_eq(op, 21) or al_num_eq(op, 46)):
            return xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, al_wrap((bid + 1)), 0, None, None, None, lbl_m, cons([bid, mp1, cur_succ, None, cur_ind], acc))
        elif al_num_eq(op, 60):
            return xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, al_wrap((bid + 1)), 0, None, None, None, lbl_m, cons([bid, mp1, cur_succ, None, True], acc))
        else:
            return xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, bid, mp1, cur_succ, cur_ind, True, lbl_m, acc)

# Return true if any label in `succs` resolves in `lbl-m` to a hot block id `<= bid` (a hot back-edge).
def xa_be_x64_gcd_has_back_p(succs, bid, lbl_m):
    if (succs is None):
        return None
    elif al_truthy((
        lambda tbid:
            (al_bool((not (tbid is None))) and al_bool((tbid <= bid)))
    )(lbl_m.get(head(succs)))):
        return True
    else:
        return xa_be_x64_gcd_has_back_p(tail(succs), bid, lbl_m)

# Seed `in-loop` with every hot block containing a direct hot back-edge (`tbid <= bid`).
def xa_be_x64_gcd_seed_back(blks, i, nb, lbl_m, m):
    if (i >= nb):
        return m
    else:
        b = al_vec_ref(blks, i)
        return xa_be_x64_gcd_seed_back(blks, al_wrap((i + 1)), nb, lbl_m, (map_put(m, i, True) if al_truthy(xa_be_x64_gcd_has_back_p(al_at(b, 2), i, lbl_m)) else m))

# Return true if any label in `succs` targets a block marked in `in-loop`.
def xa_be_x64_gcd_succ_in_loop_p(succs, lbl_m, in_loop):
    if (succs is None):
        return None
    elif al_truthy((
        lambda tbid:
            (al_bool((not (tbid is None))) and al_bool((tbid in in_loop)))
    )(lbl_m.get(head(succs)))):
        return True
    else:
        return xa_be_x64_gcd_succ_in_loop_p(tail(succs), lbl_m, in_loop)

# One backward sweep marking every hot block that can reach a hot back-edge (excluding indirect jump-table
# dispatch targets whose arms exit without looping).
def xa_be_x64_gcd_loop_sweep(blks, i, nb, lbl_m, in_loop, chg):
    if (i < 0):
        return cons(in_loop, chg)
    elif (i in in_loop):
        return xa_be_x64_gcd_loop_sweep(blks, al_wrap((i - 1)), nb, lbl_m, in_loop, chg)
    else:
        b = al_vec_ref(blks, i)
        reach = al_or(
            (
                (al_bool((al_wrap((i + 1)) < nb)) and al_bool((al_wrap((i + 1)) in in_loop)))
                if al_truthy(al_at(b, 3))
                else None
            ),
            lambda: xa_be_x64_gcd_succ_in_loop_p(al_at(b, 2), lbl_m, in_loop)
        )
        if al_truthy(reach):
            return xa_be_x64_gcd_loop_sweep(blks, al_wrap((i - 1)), nb, lbl_m, map_put(in_loop, i, True), True)
        else:
            return xa_be_x64_gcd_loop_sweep(blks, al_wrap((i - 1)), nb, lbl_m, in_loop, chg)

# Iterate backward hot-loop reachability to a fixed point (capped at 24 sweeps; returns nil on non-convergence).
def xa_be_x64_gcd_loop_fix(blks, nb, lbl_m, in_loop, iter):
    if (iter >= 24):
        return None
    else:
        r = xa_be_x64_gcd_loop_sweep(blks, al_wrap((nb - 1)), nb, lbl_m, in_loop, None)
        if al_truthy(tail(r)):
            return xa_be_x64_gcd_loop_fix(blks, nb, lbl_m, head(r), al_wrap((iter + 1)))
        else:
            return head(r)

# Raise floor `fl` to cover every planned GC count store that sits in a block reaching a hot loop back-edge.
def xa_be_x64_gcd_max_loop_plan(blks, i, nb, in_loop, fl):
    if (i >= nb):
        return fl
    else:
        b = al_vec_ref(blks, i)
        mp = al_at(b, 1)
        return xa_be_x64_gcd_max_loop_plan(blks, al_wrap((i + 1)), nb, in_loop, (mp if ((mp > fl) and (i in in_loop)) else fl))

# Compute a loop-safe prologue GC count floor so hot loops never execute per-iteration `[rbp-8]` count stores.
def xa_be_x64_gcd_safe_floor(body_gcd, cold_idx, plan, fl, n_tot):
    if (not al_truthy(xa_be_x64_gcd_has_hot_plan_p(plan, cold_idx))):
        return fl
    else:
        hb = xa_be_x64_gcd_hot_blks(body_gcd, 0, cold_idx, plan, 0, 0, None, None, None, {}, None)
        blks = head(hb)
        lbl_m = tail(hb)
        nb = al_len(blks)
        seed = xa_be_x64_gcd_seed_back(blks, 0, nb, lbl_m, {})
        if al_num_eq(al_len(seed), 0):
            return fl
        else:
            in_loop = xa_be_x64_gcd_loop_fix(blks, nb, lbl_m, seed, 0)
            if (in_loop is None):
                return n_tot
            else:
                return xa_be_x64_gcd_max_loop_plan(blks, 0, nb, in_loop, fl)

# Filter a dynamic GC count plan for a raised prologue floor `fl2`, dropping entries already covered by `fl2`
# and clearing fill bits for slots `< fl2` already nil-filled in the prologue.
def xa_be_x64_gcd_filter_plan(plan, fl2, clear_m, acc):
    if (plan is None):
        return reverse(acc)
    else:
        p = head(plan)
        cnt = nth(2, p)
        if (cnt <= fl2):
            return xa_be_x64_gcd_filter_plan(tail(plan), fl2, clear_m, acc)
        else:
            return xa_be_x64_gcd_filter_plan(tail(plan), fl2, clear_m, cons([nth(0, p), (nth(1, p) & clear_m), cnt], acc))

# Running GC slot counts for a counted -O2 frame (see xa-gcd-run): the prologue pushes the saved-root count instead
# of n-tot and reserves the remaining GC slots without nil-filling them; count stores and nil fills precede the
# safepoints that need them. Returns IR unchanged when the prologue has another shape or the pass declines.
def xa_be_x64_gcd(ir, fr, cmod_in, cmod_out, cold_first):
    if ((not al_truthy(xa_be_x64_fr_counted_p(fr))) or
        al_truthy(xa_be_x64_fr_frameless_p(fr)) or
        (not al_truthy(xa_cmod_o2_p(cmod_out)))):
        return ir
    else:
        n_tot = xa_be_x64_fr_n_tot(fr)
        roots = xa_be_x64_fr_saved_roots(fr)
        k = xa_list_len(roots)
        sp = (xa_be_x64_gcd_split(ir, n_tot, roots, k, 0, None) if (k < n_tot) else None)
        body_gcd = (None if (sp is None) else xa_be_x64_gcd_mark_traps(nth(2, sp), None, None))
        cold_idx = (1073741824 if (sp is None) else xa_be_x64_gcd_cold_idx(nth(2, sp), cold_first, 0))
        dyn = (
            None
            if (sp is None)
            else xa_gcd_run_ex(
                [body_gcd],
                n_tot,
                k,
                xa_cmod_xcmdata(cmod_out),
                xa_cmod_xcmdata(cmod_in),
                {},
                cold_idx
            )
        )
        if (dyn is None):
            return ir
        else:
            fl0 = nth(2, dyn)
            plan0 = nth(1, dyn)
            ekill = nth(3, dyn)
            fl = xa_be_x64_gcd_safe_floor(body_gcd, cold_idx, plan0, fl0, n_tot)
            init0 = head(dyn)
            initm = (
                init0
                if al_num_eq(fl, fl0)
                else (((xa_gcd_lowmask(fl) & (ekill ^ -1)) | init0) & (xa_gcd_lowmask(k) ^ -1))
            )
            fullm = (xa_gcd_lowmask(n_tot) & (xa_gcd_lowmask(k) ^ -1))
            if ((fl >= n_tot) and al_num_eq(initm, fullm)):
                return ir
            else:
                plan = (None if (fl >= n_tot) else (plan0 if al_num_eq(fl, fl0) else xa_be_x64_gcd_filter_plan(plan0, fl, (xa_gcd_lowmask(fl) ^ -1), None)))
                sub = al_wrap((al_wrap((8 * al_wrap((n_tot - k)))) + nth(1, sp)))
                pre = xa_be_x64_gcd_set_count(nth(0, sp), k, fl, None)
                acc = (cons([12, 4, sub], pre) if (sub > 0) else pre)
                return reverse(xa_gcd_rewrite(nth(2, sp), None, 0, plan, xa_gcd_emit_fills(initm, 0, acc)))

# Index in XS of the first label instruction matching COLD-SPEC (a single `(0 lbl)` instruction or a map of cold
# label names -> t) that starts the out-of-line cold code, or a huge index when absent.
def xa_be_x64_gcd_cold_idx(xs, cold_spec, i):
    if ((xs is None) or (cold_spec is None)):
        return 1073741824
    elif pairp(cold_spec):
        if (not al_eq(head(cold_spec), 0)):
            return 1073741824
        elif (al_eq(head(head(xs)), 0) and al_equal(head(xs), cold_spec)):
            return i
        else:
            return xa_be_x64_gcd_cold_idx(tail(xs), cold_spec, al_wrap((i + 1)))
    elif al_num_eq(al_len(cold_spec), 0):
        return 1073741824
    elif (al_eq(head(head(xs)), 0) and (nth(1, head(xs)) in cold_spec)):
        return i
    else:
        return xa_be_x64_gcd_cold_idx(tail(xs), cold_spec, al_wrap((i + 1)))

# Replace the prologue header push-i of the split prefix (a reversed list holding exactly one (20 k)) by the count
# xa-gcd-run chose (k in running mode, the largest needed count in static mode).
def xa_be_x64_gcd_set_count(xs, k, c, acc):
    if al_num_eq(k, c):
        return xs
    elif (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), [20, k]):
        return xa_rev_prepend(acc, cons([20, c], tail(xs)))
    else:
        return xa_be_x64_gcd_set_count(tail(xs), k, c, cons(head(xs), acc))

# local
def xa_be_x64_pp_hbm_pro(xs, st: int, ref_m, pfx, sm, cm, pw_m: int):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(st, 0):
            if al_num_eq(op, 18):
                if (al_num_eq(nth(1, ins), 5) and pairp(tail(xs)) and al_equal(head(tail(xs)), [1, 5, 4])):
                    return xa_be_x64_pp_hbm_pro(tail(tail(xs)), 1, ref_m, cons([1, 5, 4], cons(ins, pfx)), sm, cm, pw_m)
                else:
                    return None
            elif (al_num_eq(op, 0) or
                al_num_eq(op, 51) or
                al_num_eq(op, 191) or
                al_num_eq(op, 267) or
                al_num_eq(op, 70) or
                al_num_eq(op, 22) or
                ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
                    (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))))):
                return xa_be_x64_pp_hbm_pro(tail(xs), 0, ref_m, cons(ins, pfx), sm, cm, pw_m)
            else:
                return None
        elif al_num_eq(st, 1):
            if ((al_num_eq(op, 20) and
                    al_truthy((
                        lambda v:
                            (al_equal(v, 0) or (numberp(v) and (al_bool((v >= 1515870800)) and al_bool((v <= 1515870815)))))
                    )(nth(1, ins)))) or
                (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4))):
                return xa_be_x64_pp_hbm_pro(tail(xs), 1, ref_m, cons(ins, pfx), sm, cm, pw_m)
            elif (al_num_eq(op, 3) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < 0) and
                (al_num_eq(nth(3, ins), 3) or
                    al_num_eq(nth(3, ins), 12) or
                    al_num_eq(nth(3, ins), 13) or
                    al_num_eq(nth(3, ins), 14) or
                    al_num_eq(nth(3, ins), 15))):
                return xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), map_put(sm, nth(3, ins), nth(2, ins)), cm, pw_m)
            else:
                return None
        elif al_num_eq(st, 2):
            if (al_num_eq(op, 3) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < 0) and
                (al_num_eq(nth(3, ins), 3) or
                    al_num_eq(nth(3, ins), 12) or
                    al_num_eq(nth(3, ins), 13) or
                    al_num_eq(nth(3, ins), 14) or
                    al_num_eq(nth(3, ins), 15))):
                return xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), map_put(sm, nth(3, ins), nth(2, ins)), cm, pw_m)
            elif (al_num_eq(op, 51) or
                al_num_eq(op, 191) or
                al_num_eq(op, 267) or
                (al_num_eq(op, 0) and (not (nth(1, ins) in ref_m)))):
                return xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), sm, cm, pw_m)
            elif (al_num_eq(op, 1) and
                (not (nth(1, ins) in sm)) and
                (not (nth(1, ins) in cm)) and
                (not al_num_eq(nth(1, ins), 4)) and
                (not al_num_eq(nth(1, ins), 5))):
                return xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), sm, cm, (pw_m | al_wrap((1 << (nth(1, ins) & 63)))))
            elif (al_num_eq(op, 4) and
                al_truthy((
                    lambda r:
                        (
                            (
                                al_bool((r in sm)) or
                                (
                                    al_bool(al_num_eq(r, 0)) or
                                    (
                                        al_bool(al_num_eq(r, 1)) or
                                        (
                                            al_bool(al_num_eq(r, 2)) or
                                            (al_bool(al_num_eq(r, 8)) or (al_bool(al_num_eq(r, 9)) or al_bool(al_num_eq(r, 10))))
                                        )
                                    )
                                )
                            ) and
                            (al_bool((not (r in cm))) and al_bool(al_num_eq((pw_m & al_wrap((1 << (r & 63)))), 0)))
                        )
                )(nth(1, ins))) and
                numberp(nth(2, ins)) and
                (not al_equal(nth(2, ins), 0)) and
                al_truthy(xa_be_x64_i32_fits(nth(2, ins)))):
                return xa_be_x64_pp_hbm_pro(tail(xs), 3, ref_m, cons(ins, pfx), sm, map_put(cm, nth(1, ins), nth(2, ins)), pw_m)
            else:
                return [pfx, sm, xs, cm, pw_m]
        else:
            return [pfx, sm, xs, cm, pw_m]

# Verified zero-arg `() -> ()` `(attrs noguard noreturn)` Alien runtime trap stubs in `src/xa_air_rt_core.aln` &
# `src/xa_air_rt_w1_data.aln` (every one is `(tailcall "rt_fatal_str" (data "..."))` and never reads `%rax`!).
# local
def xa_be_x64_pp_hbm_trap_sym_p(sym_2) -> bool:
    return (
        stringp(sym_2) and
        (
            al_equal(sym_2, "rt_err_i32_rng") or
            (
                al_equal(sym_2, "rt_err_u8_rng") or
                (
                    al_equal(sym_2, "rt_prim_oob") or
                    (
                        al_equal(sym_2, "rt_div_zero") or
                        (
                            al_equal(sym_2, "rt_err_type") or
                            (
                                al_equal(sym_2, "rt_err_pair") or
                                (
                                    al_equal(sym_2, "rt_err_not_num") or
                                    (
                                        al_equal(sym_2, "rt_err_arity") or
                                        (
                                            al_equal(sym_2, "rt_err_i64raw_ovf") or
                                            (
                                                al_equal(sym_2, "rt_sb_cap_err") or
                                                (
                                                    al_equal(sym_2, "rt_sb_stack_err") or
                                                    (
                                                        al_equal(sym_2, "rt_sandbox_fuel_err") or
                                                        (al_equal(sym_2, "rt_gc_oom") or al_equal(sym_2, "rt_err_catch_depth"))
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

# True ONLY when `ins` is a verified zero-arg noreturn runtime trap call followed immediately by `op 75` (pause)
# + label/end, OR by `(9 trap-sym) (75)` + label/end (`(unreachable)` after `rt_err_i32_rng`), ensuring a returning
# user call can NEVER be exempted from `%rax` blocking!
# local
def xa_be_x64_pp_hbm_trap_tail_p(ins, r1) -> bool:
    return (
        (
            (
                True
                if (al_num_eq(head(head(r1)), 75) and ((tail(r1) is None) or al_num_eq(head(head(tail(r1))), 0)))
                else (
                    (
                        (
                            pairp(tail(r1)) and
                            (
                                al_bool(al_num_eq(head(head(tail(r1))), 75)) and
                                (al_bool((tail(tail(r1)) is None)) or al_bool(al_num_eq(head(nth(2, r1)), 0)))
                            )
                        )
                        if al_truthy(xa_be_x64_pp_hbm_trap_sym_p(nth(1, head(r1))))
                        else None
                    )
                    if al_num_eq(head(head(r1)), 9)
                    else None
                )
            )
            if pairp(r1)
            else None
        )
        if al_truthy(xa_be_x64_pp_hbm_trap_sym_p(nth(1, ins)))
        else None
    )

# Advance past a verified canonical terminal epilogue ending in `(1 4 5) (19 5) (21)`.
# local
def xa_be_x64_pp_hbm_skip_epi(xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), [21]):
        return tail(xs)
    else:
        return xa_be_x64_pp_hbm_skip_epi(tail(xs))

# Verify `xs` starting at a callee-saved restore `(2 r 5 sm[r])` is a genuine canonical terminal epilogue ending in `(21)`.
# local
def xa_be_x64_pp_hbm_epi_p(xs, sm, k: int) -> bool:
    if ((xs is None) or (k > 8)):
        return None
    elif (al_equal(head(xs), [1, 4, 5]) and
        pairp(tail(xs)) and
        al_equal(head(tail(xs)), [19, 5]) and
        pairp(tail(tail(xs))) and
        al_equal(nth(2, xs), [21])):
        return True
    elif al_truthy((
        lambda ins:
            (
                al_bool(al_num_eq(head(ins), 2)) and
                (
                    al_bool(al_num_eq(nth(2, ins), 5)) and
                    (al_bool((nth(1, ins) in sm)) and al_bool(al_num_eq(nth(3, ins), sm.get(nth(1, ins)))))
                )
            )
    )(head(xs))):
        return xa_be_x64_pp_hbm_epi_p(tail(xs), sm, al_wrap((k + 1)))
    else:
        return None

# Exact intra-block backward liveness at the start of `xs` using precomputed exact CFG `live-in-m` (stops at first
# label `(0 L)` or block terminator `5/6/7/8/21`, reading exact `live-in-m` at branch targets!). Returns live-in mask or -1.
# local
def xa_be_x64_pp_hbm_blk_rev(xs, lbl_to_bid, acc, k: int):
    if ((xs is None) or (k <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) and (nth(1, ins) in lbl_to_bid)):
            return cons(nth(1, ins), acc)
        elif al_num_eq(op, 0):
            return xa_be_x64_pp_hbm_blk_rev(tail(xs), lbl_to_bid, acc, al_wrap((k - 1)))
        elif (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 21)):
            return cons(None, cons(ins, acc))
        else:
            return xa_be_x64_pp_hbm_blk_rev(tail(xs), lbl_to_bid, cons(ins, acc), al_wrap((k - 1)))

# local
def xa_be_x64_pp_hbm_step_rev(rev, live: int, lbl_to_bid, live_in_m, ret_mask: int) -> int:
    if ((rev is None) or (live < 0)):
        return live
    else:
        return xa_be_x64_pp_hbm_step_rev(tail(rev), xa_be_x64_lv_step(head(rev), live, lbl_to_bid, live_in_m, None, ret_mask), lbl_to_bid, live_in_m, ret_mask)

# Exact live-in bitmask at the head of `xs` (returns -1 on bailout).
# local
def xa_be_x64_pp_hbm_live_at(xs, lbl_to_bid, live_in_m, ret_mask: int) -> int:
    br = xa_be_x64_pp_hbm_blk_rev(xs, lbl_to_bid, None, 256)
    if (br is None):
        return -1
    else:
        nlbl = head(br)
        rev = tail(br)
        seed = (0 if (nlbl is None) else xa_be_x64_lv_tgt_in(nlbl, lbl_to_bid, live_in_m))
        if (seed < 0):
            return -1
        else:
            return xa_be_x64_pp_hbm_step_rev(rev, seed, lbl_to_bid, live_in_m, ret_mask)

# local
def xa_be_x64_pp_hbm_reg_dead_p(r: int, xs, lbl_to_bid, live_in_m, ret_mask: int) -> bool:
    lv = xa_be_x64_pp_hbm_live_at(xs, lbl_to_bid, live_in_m, ret_mask)
    return (al_bool((lv >= 0)) and al_bool(al_num_eq((lv & al_wrap((1 << (r & 63)))), 0)))

# local
def xa_be_x64_pp_hbm_cread_p(ins, r1, r: int, lbl_to_bid, live_in_m, ret_mask: int) -> int:
    op = head(ins)
    if (al_num_eq(op, 1) and al_num_eq(nth(2, ins), r) and (not al_num_eq(nth(1, ins), r))):
        return 0
    elif (al_num_eq(op, 145) and
        al_num_eq(nth(1, ins), 32) and
        al_num_eq(nth(3, ins), r) and
        (not al_num_eq(nth(2, ins), r))):
        return 0
    elif (al_num_eq(op, 136) and
        al_num_eq(nth(3, ins), r) and
        (not al_num_eq(nth(1, ins), r)) and
        (not al_num_eq(nth(1, ins), 11)) and
        al_truthy(xa_be_x64_pp_hbm_reg_dead_p(11, r1, lbl_to_bid, live_in_m, ret_mask))):
        return 1
    elif (al_num_eq(op, 43) and
        al_num_eq(nth(3, ins), r) and
        (not al_num_eq(nth(1, ins), r)) and
        (not al_num_eq(nth(2, ins), r)) and
        (not al_num_eq(nth(1, ins), 11)) and
        (not al_num_eq(nth(2, ins), 11)) and
        al_truthy(xa_be_x64_pp_hbm_reg_dead_p(11, r1, lbl_to_bid, live_in_m, ret_mask))):
        return 1
    else:
        return -1

# Check EVERY `cm` register touched by `gm` (never stopping at the first!) so multi-`cm` instructions update `bcm` & `rc` completely.
# local
def xa_be_x64_pp_hbm_chk_cm(rs, ins, r1, gm: int, cm, lbl_to_bid, live_in_m, ret_mask: int, bcm: int, rc: int):
    if (rs is None):
        return cons(bcm, rc)
    else:
        r = head(rs)
        if ((not (r in cm)) or al_num_eq((gm & al_wrap((1 << (r & 63)))), 0)):
            return xa_be_x64_pp_hbm_chk_cm(tail(rs), ins, r1, gm, cm, lbl_to_bid, live_in_m, ret_mask, bcm, rc)
        else:
            ccost = xa_be_x64_pp_hbm_cread_p(ins, r1, r, lbl_to_bid, live_in_m, ret_mask)
            return xa_be_x64_pp_hbm_chk_cm(tail(rs), ins, r1, gm, cm, lbl_to_bid, live_in_m, ret_mask, ((bcm | al_wrap((1 << (r & 63)))) if (ccost < 0) else bcm), (al_wrap((rc + ccost)) if (ccost > 0) else rc))

# local
def xa_be_x64_pp_hbm_scan(xs, sm, cm, lbl_to_bid, live_in_m, ret_mask: int, um: int, bcm: int, rc: int, km):
    if (xs is None):
        return [um, km, bcm, rc]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 59) or al_num_eq(op, 60) or al_num_eq(op, 53) or al_num_eq(op, 180)):
            return None
        elif (al_num_eq(op, 1) and
            al_num_eq(nth(1, ins), 0) and
            (not al_num_eq(nth(2, ins), 0)) and
            al_truthy(xa_be_x64_pp_hbm_epi_p(r1, sm, 0))):
            smask = al_wrap((1 << (nth(2, ins) & 63)))
            return xa_be_x64_pp_hbm_scan(xa_be_x64_pp_hbm_skip_epi(r1), sm, cm, lbl_to_bid, live_in_m, ret_mask, (um | smask), (bcm | smask), rc, km)
        elif (al_num_eq(op, 8) or
            (al_num_eq(op, 7) and (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) or
            ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
                (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) and
                (not al_truthy(xa_be_x64_pp_hbm_trap_sym_p(nth(2, ins))))) or
            ((al_num_eq(op, 71) or al_num_eq(op, 150)) and
                numberp(nth(1, ins)) and
                (al_num_eq(nth(1, ins), 208) or al_num_eq(nth(1, ins), 70016) or al_num_eq(nth(1, ins), 70024))) or
            (al_num_eq(op, 9) and (not al_truthy(xa_be_x64_pp_hbm_trap_tail_p(ins, r1))))):
            rm = (1991 | (al_wrap((1 << (nth(2, ins) & 63))) if al_num_eq(op, 71) else 0))
            return xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, (um | rm), (bcm | rm), rc, km)
        elif al_num_eq(op, 21):
            return xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, (um | 1), (bcm | 1), rc, km)
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 9) or
            al_num_eq(op, 51) or
            al_num_eq(op, 75) or
            al_num_eq(op, 191) or
            al_num_eq(op, 267) or
            (al_num_eq(op, 19) and al_num_eq(nth(1, ins), 5))):
            return xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um, bcm, rc, km)
        elif (al_num_eq(op, 2) and
            al_num_eq(nth(2, ins), 5) and
            (nth(1, ins) in sm) and
            al_num_eq(nth(3, ins), sm.get(nth(1, ins))) and
            al_truthy(xa_be_x64_pp_hbm_epi_p(xs, sm, 0))):
            return xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um, bcm, rc, km)
        else:
            gm = xa_be_x64_ccw_ins_gpr_mask(ins)
            if (gm < 0):
                return None
            else:
                um1 = (um | gm)
                cr = xa_be_x64_pp_hbm_chk_cm([3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10], ins, r1, gm, cm, lbl_to_bid, live_in_m, ret_mask, bcm, rc)
                km1 = (
                    (lambda k: map_put(km, k, al_wrap(((km.get(k) if (k in km) else 0) + 1))))(nth(2, ins))
                    if (al_num_eq(op, 4) and
                        numberp(nth(2, ins)) and
                        (not al_truthy(xa_be_x64_i32_fits(nth(2, ins)))) and
                        pairp(r1) and
                        al_num_eq(head(head(r1)), 263) and
                        al_num_eq(nth(1, head(r1)), nth(1, ins)) and
                        (not al_num_eq(nth(2, head(r1)), nth(1, ins))) and
                        al_truthy(xa_be_x64_pp_hbm_reg_dead_p(nth(1, ins), tail(r1), lbl_to_bid, live_in_m, ret_mask)))
                    else km
                )
                return xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um1, head(cr), tail(cr), km1)

# local
def xa_be_x64_pp_hbm_best_k(ks, km, best_k, best_c: int):
    if (ks is None):
        if (best_c >= 3):
            return cons(best_k, best_c)
        else:
            return None
    else:
        k = head(ks)
        c = km.get(k)
        if (c > best_c):
            return xa_be_x64_pp_hbm_best_k(tail(ks), km, k, c)
        else:
            return xa_be_x64_pp_hbm_best_k(tail(ks), km, best_k, best_c)

# local
def xa_be_x64_pp_hbm_pick_reg(cands, sm, um: int) -> int:
    if (cands is None):
        return -1
    elif ((head(cands) in sm) and al_num_eq((um & al_wrap((1 << (head(cands) & 63)))), 0)):
        return head(cands)
    else:
        return xa_be_x64_pp_hbm_pick_reg(tail(cands), sm, um)

# local
def xa_be_x64_pp_hbm_rw(xs, kreg: int, kv, cval, lbl_to_bid, live_in_m, ret_mask: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((not (cval is None)) and
            al_num_eq(op, 1) and
            al_num_eq(nth(2, ins), kreg) and
            (not al_num_eq(nth(1, ins), kreg))):
            return xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons([4, nth(1, ins), cval], acc))
        elif ((not (cval is None)) and
            al_num_eq(op, 145) and
            al_num_eq(nth(1, ins), 32) and
            al_num_eq(nth(3, ins), kreg) and
            (not al_num_eq(nth(2, ins), kreg))):
            return xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons([4, nth(2, ins), cval], acc))
        elif ((not (cval is None)) and al_num_eq(op, 136) and al_num_eq(nth(3, ins), kreg)):
            return xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons([136, nth(1, ins), nth(2, ins), 11], cons([4, 11, cval], acc)))
        elif ((not (cval is None)) and al_num_eq(op, 43) and al_num_eq(nth(3, ins), kreg)):
            st43 = (
                [43, nth(1, ins), nth(2, ins), 11, nth(4, ins)]
                if al_num_eq(xa_list_len(ins), 5)
                else [43, nth(1, ins), nth(2, ins), 11]
            )
            return xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(st43, cons([4, 11, cval], acc)))
        elif (al_num_eq(op, 4) and
            al_equal(nth(2, ins), kv) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 263) and
            al_num_eq(nth(1, head(r1)), nth(1, ins)) and
            (not al_num_eq(nth(2, head(r1)), nth(1, ins))) and
            al_truthy(xa_be_x64_pp_hbm_reg_dead_p(nth(1, ins), tail(r1), lbl_to_bid, live_in_m, ret_mask))):
            return xa_be_x64_pp_hbm_rw(tail(r1), kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons([263, kreg, nth(2, head(r1))], acc))
        else:
            return xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(ins, acc))

# local
def xa_be_x64_pp_hbm_replace_init(pfx, kreg: int, kv, cval):
    if ((not (cval is None)) and pairp(pfx) and al_equal(head(pfx), [4, kreg, cval])):
        return cons([4, kreg, kv], tail(pfx))
    else:
        return cons([4, kreg, kv], pfx)

# local
def xa_be_x64_pp_hbm_has_bt_p(xs) -> bool:
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 263):
        return True
    else:
        return xa_be_x64_pp_hbm_has_bt_p(tail(xs))

# Strict `mir-nhr`-aligned non-returning fatal trap allowlist (exact subset of `xav-amir-nhr-fatal-trap-p` and
# `xa-be-x64-noreturn-rt-p`; excludes `rt_b_error`, `rt_err_user`, `rt_fatal_str`, and returning `rt_err_i64_msg`).
# local
def xa_be_x64_crf_nhr_fatal_trap_p(tgt: str) -> bool:
    return (
        al_equal(tgt, "rt_prim_oob") or
        (
            al_equal(tgt, "rt_prim_oob_val") or
            (
                al_equal(tgt, "rt_div_zero") or
                (
                    al_equal(tgt, "rt_gc_oom") or
                    (
                        al_equal(tgt, "rt_sb_stack_err") or
                        (
                            al_equal(tgt, "rt_sandbox_fuel_err") or
                            (
                                al_equal(tgt, "rt_err_pair") or
                                (
                                    al_equal(tgt, "rt_err_pair_val") or
                                    (
                                        al_equal(tgt, "rt_err_not_num") or
                                        (
                                            al_equal(tgt, "rt_err_not_num_val") or
                                            (
                                                al_equal(tgt, "rt_err_not_str") or
                                                (
                                                    al_equal(tgt, "rt_err_not_str_val") or
                                                    (
                                                        al_equal(tgt, "rt_err_not_vec") or
                                                        (
                                                            al_equal(tgt, "rt_err_arity") or
                                                            (
                                                                al_equal(tgt, "rt_err_notfn") or
                                                                (
                                                                    al_equal(tgt, "rt_err_type") or
                                                                    (
                                                                        al_equal(tgt, "rt_err_type_val") or
                                                                        (
                                                                            al_equal(tgt, "rt_err_i64raw_ovf") or
                                                                            (
                                                                                al_equal(tgt, "rt_err_not_map") or
                                                                                (
                                                                                    al_equal(tgt, "rt_err_not_slice") or
                                                                                    (
                                                                                        al_equal(tgt, "rt_err_i32_rng") or
                                                                                        (
                                                                                            al_equal(tgt, "rt_err_u8_rng") or
                                                                                            (
                                                                                                al_equal(tgt, "rt_err_depth") or
                                                                                                (
                                                                                                    al_equal(tgt, "rt_err_str_big") or
                                                                                                    (
                                                                                                        al_equal(tgt, "rt_err_str_big_val") or
                                                                                                        (
                                                                                                            al_equal(tgt, "rt_err_i64_val") or
                                                                                                            (
                                                                                                                al_equal(tgt, "rt_err_expects") or
                                                                                                                (
                                                                                                                    al_equal(tgt, "rt_err_arity_clo") or
                                                                                                                    (
                                                                                                                        al_equal(tgt, "rt_err_len_type") or
                                                                                                                        (
                                                                                                                            al_equal(tgt, "rt_err_vsz") or
                                                                                                                            (
                                                                                                                                al_equal(tgt, "rt_err_not_f64") or
                                                                                                                                (
                                                                                                                                    al_equal(tgt, "rt_err_not_i64v") or
                                                                                                                                    (
                                                                                                                                        al_equal(tgt, "rt_err_not_f64v") or
                                                                                                                                        (
                                                                                                                                            al_equal(tgt, "rt_err_not_f32v") or
                                                                                                                                            (
                                                                                                                                                al_equal(tgt, "rt_err_not_i32v") or
                                                                                                                                                (
                                                                                                                                                    al_equal(tgt, "rt_err_not_u8v") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(tgt, "rt_err_f32add_len") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(tgt, "rt_err_i32add_len") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(tgt, "rt_err_nul") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(tgt, "rt_err_io") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(tgt, "rt_err_f64_int") or
                                                                                                                                                                        (al_equal(tgt, "rt_err_arena_depth") or al_equal(tgt, "rt_err_catch_depth"))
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

# True when `ir` satisfies `mir-nhr` self-recursive non-allocating rules: zero TC alloc/catch writes, zero `r12`/`r13`,
# and every `(9 tgt)` call strictly targets `fn-lbl` or an audited `mir-nhr` fatal trap.
# local
def xa_be_x64_crf_self_nogc_scan(xs, fn_lbl: str) -> bool:
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 53) or
            al_num_eq(op, 54) or
            al_num_eq(op, 55) or
            al_num_eq(op, 243) or
            al_num_eq(op, 244) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 177) or
            al_num_eq(op, 178)):
            return None
        elif ((al_num_eq(op, 71) or al_num_eq(op, 150)) and
            numberp(nth(1, ins)) and
            (al_num_eq(nth(1, ins), 208) or al_num_eq(nth(1, ins), 70016) or al_num_eq(nth(1, ins), 70024))):
            return None
        elif al_num_eq(op, 9):
            tgt = nth(1, ins)
            if (stringp(tgt) and (al_equal(tgt, fn_lbl) or al_truthy(xa_be_x64_crf_nhr_fatal_trap_p(tgt)))):
                return xa_be_x64_crf_self_nogc_scan(tail(xs), fn_lbl)
            else:
                return None
        else:
            return xa_be_x64_crf_self_nogc_scan(tail(xs), fn_lbl)

# Reachability walk checking that `want-epi` (`t` = post-prologue body, `nil` = pre-prologue shrink-wrap prefix)
# reaches ONLY matching exits (matched epilogues iff `want-epi`, bare `(21)` iff `not want-epi`), never calls `(9 ...)`
# before `(18 5)` (preserving 16-byte stack alignment), and never re-enters `(18 5)`.
# local
def xa_be_x64_crf_exits_wl(xs, wl, seen, tails, saves, want_epi: bool, fuel: int) -> bool:
    if (fuel <= 0):
        return None
    elif (xs is None):
        if (wl is None):
            return True
        else:
            return xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
    else:
        ins = head(xs)
        op = head(ins)
        if al_equal(ins, [18, 5]):
            if al_truthy(want_epi):
                return None
            elif (wl is None):
                return True
            else:
                return xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
        elif ((not al_truthy(want_epi)) and al_num_eq(op, 9)):
            return None
        elif al_truthy((lambda em: al_bool((not (em is None))))(xa_be_x64_crf_match_epi(xs, saves))):
            if (not al_truthy(want_epi)):
                return None
            elif (wl is None):
                return True
            else:
                return xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
        elif al_num_eq(op, 21):
            if al_truthy(want_epi):
                return None
            elif (wl is None):
                return True
            else:
                return xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in tails)):
            lbl = nth(1, ins)
            if (lbl in seen):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            else:
                return xa_be_x64_crf_exits_wl(tails.get(lbl), wl, map_put(seen, lbl, True), tails, saves, want_epi, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 75)):
            if (wl is None):
                return True
            else:
                return xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (nth(2, ins) in tails)):
            lbl = nth(2, ins)
            if (lbl in seen):
                return xa_be_x64_crf_exits_wl(tail(xs), wl, seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            else:
                return xa_be_x64_crf_exits_wl(tail(xs), cons(tails.get(lbl), wl), map_put(seen, lbl, True), tails, saves, want_epi, al_wrap((fuel - 1)))
        elif al_num_eq(op, 0):
            lbl = nth(1, ins)
            if (lbl in seen):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            else:
                return xa_be_x64_crf_exits_wl(tail(xs), wl, map_put(seen, lbl, True), tails, saves, want_epi, al_wrap((fuel - 1)))
        else:
            return xa_be_x64_crf_exits_wl(tail(xs), wl, seen, tails, saves, want_epi, al_wrap((fuel - 1)))

# Find the instruction tail immediately after the matched prologue `(18 5) ...`, or nil.
# local
def xa_be_x64_crf_after_pro(xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), [18, 5]):
        pm = xa_be_x64_crf_match_pro(xs)
        if (pm is None):
            return None
        else:
            return tail(pm)
    else:
        return xa_be_x64_crf_after_pro(tail(xs))

# True when `ir` is eligible for SysV self-recursive zero-alloc push/pop compaction (disjoint pre/post exits, no r12/r13).
def xa_be_x64_crf_self_nogc_ok_p(ir, saves, used_cs: int, has_trap_jmp) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda after, tails:
                                        (
                                            (
                                                xa_be_x64_crf_exits_wl(after, None, {}, tails, saves, True, 2048)
                                                if al_truthy(xa_be_x64_crf_exits_wl(ir, None, {}, tails, saves, None, 2048))
                                                else None
                                            )
                                            if (not (after is None))
                                            else None
                                        )
                                )(xa_be_x64_crf_after_pro(ir), xa_be_x64_pp_lbl_tails(ir, {}))
                                if al_truthy(xa_be_x64_crf_self_nogc_scan(ir, nth(1, head(ir))))
                                else None
                            )
                            if stringp(nth(1, head(ir)))
                            else None
                        )
                        if al_num_eq(head(head(ir)), 0)
                        else None
                    )
                    if pairp(ir)
                    else None
                )
                if (not al_truthy(xa_be_x64_crf_has_heap_p(saves)))
                else None
            )
            if al_num_eq((used_cs & 12288), 0)
            else None
        )
        if (not al_truthy(has_trap_jmp))
        else None
    )

# Run final x86-64 MIR polish passes (`inv-br` -> `hoist-bt-mask` -> `demote-movsxd-rx32` -> `reloc-bridge` -> `thread-cmp-jmp` -> `align-back-loops`).
def xa_be_x64_pp_hoist_bt_mask_ex(ir, no_mv_ret_p, reloc_ok_p):
    ir0 = xa_be_x64_pp_inv_br_rw(ir, None)
    hbm = (
        cons(ir0, None)
        if (not al_truthy(xa_be_x64_pp_hbm_has_bt_p(ir0)))
        else (
            lambda ref_m:
                (
                    lambda pro:
                        (
                            cons(ir0, None)
                            if (pro is None)
                            else (
                                lambda pfx:
                                    (
                                        lambda sm:
                                            (
                                                lambda rest:
                                                    (
                                                        lambda cm:
                                                            (
                                                                lambda pw_m:
                                                                    (
                                                                        lambda sp:
                                                                            (
                                                                                lambda blks_raw:
                                                                                    (
                                                                                        lambda lbl_to_bid:
                                                                                            (
                                                                                                lambda ret_mask:
                                                                                                    (
                                                                                                        lambda ret_blk:
                                                                                                            (
                                                                                                                lambda blks:
                                                                                                                    (
                                                                                                                        lambda live_in_m:
                                                                                                                            (
                                                                                                                                cons(ir0, None)
                                                                                                                                if (live_in_m is None)
                                                                                                                                else (
                                                                                                                                    lambda sc:
                                                                                                                                        (
                                                                                                                                            cons(ir0, [lbl_to_bid, live_in_m, ret_mask, -1])
                                                                                                                                            if ((sc is None) or al_num_eq(al_len(nth(1, sc)), 0))
                                                                                                                                            else (
                                                                                                                                                lambda bk:
                                                                                                                                                    (
                                                                                                                                                        lambda kv:
                                                                                                                                                            (
                                                                                                                                                                lambda bc:
                                                                                                                                                                    (
                                                                                                                                                                        lambda fr:
                                                                                                                                                                            (
                                                                                                                                                                                lambda cr:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda kreg:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda cval:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        cons(ir0, [lbl_to_bid, live_in_m, ret_mask, -1])
                                                                                                                                                                                                        if (kreg < 0)
                                                                                                                                                                                                        else cons(
                                                                                                                                                                                                            xa_rev_prepend(
                                                                                                                                                                                                                xa_be_x64_pp_hbm_replace_init(pfx, kreg, kv, cval),
                                                                                                                                                                                                                xa_be_x64_pp_hbm_rw(rest, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, None)
                                                                                                                                                                                                            ),
                                                                                                                                                                                                            [lbl_to_bid, live_in_m, ret_mask, kreg]
                                                                                                                                                                                                        )
                                                                                                                                                                                                    )
                                                                                                                                                                                            )((cm.get(cr) if ((fr < 0) and (cr >= 0)) else None))
                                                                                                                                                                                    )((fr if (fr >= 0) else cr))
                                                                                                                                                                            )((
                                                                                                                                                                                    xa_be_x64_pp_hbm_pick_reg([3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10], cm, nth(2, sc))
                                                                                                                                                                                    if ((fr < 0) and (not (kv is None)) and (bc >= 5) and (al_wrap((2 * bc)) > nth(3, sc)))
                                                                                                                                                                                    else -1
                                                                                                                                                                                ))
                                                                                                                                                                    )((-1 if (kv is None) else xa_be_x64_pp_hbm_pick_reg([14, 15, 3, 12, 13], sm, nth(0, sc))))
                                                                                                                                                            )((0 if (bk is None) else tail(bk)))
                                                                                                                                                    )((None if (bk is None) else head(bk)))
                                                                                                                                            )(xa_be_x64_pp_hbm_best_k(map_keys(nth(1, sc)), nth(1, sc), None, 0))
                                                                                                                                        )
                                                                                                                                )(xa_be_x64_pp_hbm_scan(rest, sm, cm, lbl_to_bid, live_in_m, ret_mask, (pw_m | ret_blk), ret_blk, 0, {}))
                                                                                                                            )
                                                                                                                    )((None if (blks is None) else xa_be_x64_lv_solve(blks, al_len(blks))))
                                                                                                            )((
                                                                                                                    None
                                                                                                                    if (blks_raw is None)
                                                                                                                    else xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, None, ret_mask, None)
                                                                                                                ))
                                                                                                    )((263 if al_truthy(nth(2, sp)) else (0 if al_eq(no_mv_ret_p, sym("sr1")) else 4)))
                                                                                            )((61759 if al_truthy(nth(2, sp)) else (61497 if al_eq(no_mv_ret_p, sym("sr1")) else 61501)))
                                                                                    )(nth(1, sp))
                                                                            )(nth(0, sp))
                                                                    )(xa_be_x64_lv_split(
                                                                            ir0,
                                                                            ref_m,
                                                                            None,
                                                                            0,
                                                                            None,
                                                                            None,
                                                                            None,
                                                                            al_bool((not al_truthy(no_mv_ret_p))),
                                                                            None,
                                                                            {}
                                                                        ))
                                                            )(nth(4, pro))
                                                    )(nth(3, pro))
                                            )(nth(2, pro))
                                    )(nth(1, pro))
                            )(nth(0, pro))
                        )
                )(xa_be_x64_pp_hbm_pro(ir0, 0, ref_m, None, {}, {}, 0))
        )(xa_be_x64_collect_ref_lbls(ir0, {}))
    )
    ir_dm0 = xa_be_x64_pp_demote_movsxd_rx32_ex(head(hbm), no_mv_ret_p, tail(hbm))
    sld_r = (
        xa_be_x64_pp_sink_ld32_cmp_ex(ir_dm0, no_mv_ret_p, tail(hbm))
        if al_eq(reloc_ok_p, sym("o2"))
        else cons(ir_dm0, tail(hbm))
    )
    ir_sld = head(sld_r)
    ir_lc = (
        xa_be_x64_pp_lc_stlf(ir_sld, no_mv_ret_p, (tail(sld_r) if al_eq(ir_sld, ir_dm0) else None))
        if al_eq(reloc_ok_p, sym("o2"))
        else ir_sld
    )
    ir_dm1 = (
        xa_be_x64_pp_cmov_stlf_fwd(ir_lc, no_mv_ret_p, (tail(hbm) if (al_eq(ir_lc, ir_sld) and al_eq(ir_sld, ir_dm0)) else None))
        if al_truthy(reloc_ok_p)
        else ir_lc
    )
    ir_dm = xa_be_x64_pp_thread_cmp_jmp(ir_dm1)
    ir_rb = (xa_be_x64_pp_reloc_bridge(ir_dm) if al_truthy(reloc_ok_p) else ir_dm)
    return xa_be_x64_pp_align_back_loops_ex(ir_rb, al_eq(reloc_ok_p, sym("o2")))

def xa_be_x64_pp_hoist_bt_mask(ir, no_mv_ret_p):
    return xa_be_x64_pp_hoist_bt_mask_ex(ir, no_mv_ret_p, None)

def xa_be_x64_pp_dm120_lbl_map(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_be_x64_pp_dm120_lbl_map(tail(xs), (
            map_put(m, nth(1, ins), tail(xs))
            if (al_num_eq(head(ins), 0) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))
            else m
        ))

# True when `d` is dead at `xs`: either proven dead by `xa-be-x64-pp-r2-dead-sr-p`, or `d == 0` (`%rax`)
# immediately before a direct Alien `xfn_` call (never varargs; never reads `%rax` on entry; overwrites `%rax`).
# local
def xa_be_x64_pp_dm120_dead_p(d: int, xs, lt_m, no_mv_ret_p) -> bool:
    return al_or(
        xa_be_x64_pp_r2_dead_sr_p(d, xs, lt_m, no_mv_ret_p, 96),
        lambda: (
            (
                (
                    lambda i0:
                        (
                            lambda o0:
                                (
                                    lambda c_ins:
                                        (
                                            (
                                                (string_eq_at(nth(1, c_ins), 0, "xfn_") if (al_len(nth(1, c_ins)) >= 4) else None)
                                                if stringp(nth(1, c_ins))
                                                else None
                                            )
                                            if (not (c_ins is None))
                                            else None
                                        )
                                )((i0 if al_num_eq(o0, 9) else (head(tail(xs)) if (al_num_eq(o0, 1) and
                                        (not al_num_eq(nth(2, i0), 0)) and
                                        pairp(tail(xs)) and
                                        al_num_eq(head(head(tail(xs))), 9)) else None)))
                        )(head(i0))
                )(head(xs))
                if pairp(xs)
                else None
            )
            if al_num_eq(d, 0)
            else None
        )
    )

# True when `d` is only read in low-32-bit positions (`43`/`136` value operand) across a straight-line window `k`
# of non-clobbering 32-bit loads/stores and is dead afterwards (demotes interleaved 2-load/2-store swaps!).
# local
def xa_be_x64_pp_dm120_low32_win_p(d: int, xs, k: int, lt_m, no_mv_ret_p, seen) -> bool:
    if (al_truthy(seen) and al_truthy(xa_be_x64_pp_dm120_dead_p(d, xs, lt_m, no_mv_ret_p))):
        return True
    elif ((xs is None) or (k <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 43) and (not al_num_eq(nth(1, ins), d)) and (not al_num_eq(nth(2, ins), d))):
            return xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, (seen if al_truthy(seen) else al_bool(al_num_eq(nth(3, ins), d))))
        elif (al_num_eq(op, 136) and (not al_num_eq(nth(1, ins), d))):
            return xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, (seen if al_truthy(seen) else al_bool(al_num_eq(nth(3, ins), d))))
        elif ((al_num_eq(op, 120) or al_num_eq(op, 42)) and
            (not al_num_eq(nth(1, ins), d)) and
            (not al_num_eq(nth(2, ins), d)) and
            (not al_num_eq(nth(3, ins), d))):
            return xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, seen)
        elif (al_num_eq(op, 135) and (not al_num_eq(nth(1, ins), d)) and (not al_num_eq(nth(2, ins), d))):
            return xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, seen)
        else:
            return None

# True when `d` is consumed solely by a zero-testing `or` chain (`(25 a b)` -> `[(25 ...)]` -> `[(28 a a)]` -> `(5|6 "e"|"ne" L)`)
# across up to `k` non-clobbering 32-bit loads, with every `or`-accumulated reg & RFLAGS dead on both exits.
# Bit-exact: `(sext32(x) | y) == 0 <=> (zext32(x) | y) == 0` when `y`'s high 32 bits match `0` iff `y == 0` (true for all zext32/sext32)!
# local
def xa_be_x64_pp_dm120_or0_p(d: int, xs, k: int, lt_m, no_mv_ret_p, or_done: bool) -> bool:
    if ((xs is None) or (k <= 0)):
        return None
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if (al_truthy(or_done) and
            (al_num_eq(op, 5) or al_num_eq(op, 6)) and
            (al_equal(nth(1, ins), "e") or al_equal(nth(1, ins), "ne"))):
            tl = lt_m.get(nth(2, ins))
            return (
                (
                    (
                        xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
                        if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r1, lt_m, 16))
                        else None
                    )
                    if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, cons(ins, r1), lt_m, no_mv_ret_p, 96))
                    else None
                )
                if (not (tl is None))
                else None
            )
        elif (al_truthy(or_done) and
            al_num_eq(op, 28) and
            al_num_eq(nth(1, ins), d) and
            al_num_eq(nth(2, ins), d)):
            return xa_be_x64_pp_dm120_or0_p(d, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, True)
        elif (al_num_eq(op, 25) and
            (al_num_eq(nth(1, ins), d) or al_num_eq(nth(2, ins), d)) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5))):
            dst = nth(1, ins)
            return (
                xa_be_x64_pp_dm120_or0_p(dst, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, True)
                if al_truthy((True if al_num_eq(dst, d) else xa_be_x64_pp_r2_dead_sr_p(d, r1, lt_m, no_mv_ret_p, 96)))
                else None
            )
        elif ((al_num_eq(op, 120) or al_num_eq(op, 42)) and
            (not al_num_eq(nth(1, ins), d)) and
            (not al_num_eq(nth(2, ins), d)) and
            (not al_num_eq(nth(3, ins), d))):
            return xa_be_x64_pp_dm120_or0_p(d, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, or_done)
        elif ((al_num_eq(op, 135) or al_num_eq(op, 261)) and
            (not al_num_eq(nth(1, ins), d)) and
            (not al_num_eq(nth(2, ins), d))):
            return xa_be_x64_pp_dm120_or0_p(d, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, or_done)
        else:
            return None

# Helper for `dm120` Case (C): true when `xs` starts with `(28 d d | 10 d K)` (`0 <= K <= 2^31-1`) + `(5 "e"|"ne" L)`
# with flags dead and `d` dead (or low-32-store-only) on both exits.
# local
def xa_be_x64_pp_dm120_c_p(d: int, xs, lt_m, no_mv_ret_p) -> bool:
    if ((not pairp(xs)) or (not pairp(tail(xs)))):
        return None
    else:
        i1 = head(xs)
        i2 = head(tail(xs))
        r2 = tail(tail(xs))
        o1 = head(i1)
        o2 = head(i2)
        return (
            (
                (
                    (
                        lambda tl:
                            (
                                (
                                    (
                                        al_or(
                                            xa_be_x64_pp_r2_dead_sr_p(d, cons(i2, r2), lt_m, no_mv_ret_p, 96),
                                            lambda: (
                                                xa_be_x64_pp_dm120_low32_win_p(d, r2, 2, lt_m, no_mv_ret_p, None)
                                                if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))
                                                else None
                                            )
                                        )
                                        if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r2, lt_m, 16))
                                    else None
                                )
                                if (not (tl is None))
                                else None
                            )
                    )(lt_m.get(nth(2, i2)))
                    if ((al_num_eq(o1, 28) and al_num_eq(nth(1, i1), d) and al_num_eq(nth(2, i1), d)) or
                        (al_num_eq(o1, 10) and
                            al_num_eq(nth(1, i1), d) and
                            numberp(nth(2, i1)) and
                            (not f64p(nth(2, i1))) and
                            (nth(2, i1) >= 0) and
                            (nth(2, i1) <= 2147483647)))
                    else None
                )
                if (al_equal(nth(1, i2), "e") or al_equal(nth(1, i2), "ne"))
                else None
            )
            if al_num_eq(o2, 5)
            else None
        )

# Helper for `dm120` Case (C2): skip one independent `(22|10|28) + (5 cc L0)` (with `d` untouched and dead at `L0`)
# before a Case (C) test/cmp on `d`, plus Case (F): optional `(0 L)` followed by `(145 32 d2 d)` (`sext32`, reads only low 32b).
# local
def xa_be_x64_pp_dm120_ext_p(d: int, r1, lt_m, no_mv_ret_p) -> bool:
    i1 = head(r1)
    i2 = head(tail(r1))
    r2 = tail(tail(r1))
    o1 = head(i1)
    o2 = head(i2)
    return al_or(
        (
            (
                (
                    lambda tl0:
                        (
                            (
                                xa_be_x64_pp_dm120_c_p(d, r2, lt_m, no_mv_ret_p)
                                if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl0, lt_m, no_mv_ret_p, 96))
                                else None
                            )
                            if (not (tl0 is None))
                            else None
                        )
                )(lt_m.get(nth(2, i2)))
                if (((al_num_eq(o1, 22) or al_num_eq(o1, 28)) and
                        (not al_num_eq(nth(1, i1), d)) and
                        (not al_num_eq(nth(2, i1), d))) or
                    (al_num_eq(o1, 10) and (not al_num_eq(nth(1, i1), d))))
                else None
            )
            if al_num_eq(o2, 5)
            else None
        ),
        lambda: (
            lambda nx:
                (
                    lambda rn:
                        (
                            (
                                (
                                    (True if al_num_eq(nth(2, nx), d) else xa_be_x64_pp_r2_dead_sr_p(d, rn, lt_m, no_mv_ret_p, 96))
                                    if al_num_eq(nth(3, nx), d)
                                    else None
                                )
                                if al_num_eq(nth(1, nx), 32)
                                else None
                            )
                            if al_num_eq(head(nx), 145)
                            else None
                        )
                )((r2 if al_num_eq(o1, 0) else tail(r1)))
        )((i2 if al_num_eq(o1, 0) else i1))
    )

# local
def xa_be_x64_pp_dm120_ok_p(d: int, r1, lt_m, no_mv_ret_p) -> bool:
    if (al_num_eq(d, 4) or al_num_eq(d, 5) or (not pairp(r1)) or (not pairp(tail(r1)))):
        return None
    else:
        i1 = head(r1)
        i2 = head(tail(r1))
        r2 = tail(tail(r1))
        o1 = head(i1)
        o2 = head(i2)
        if (al_num_eq(o1, 263) and
            al_num_eq(nth(2, i1), d) and
            (not al_num_eq(nth(1, i1), d)) and
            al_num_eq(o2, 5) and
            (al_equal(nth(1, i2), "b") or al_equal(nth(1, i2), "ae"))):
            tl1 = lt_m.get(nth(2, i2))
            return (
                (
                    al_or(
                        xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, 96),
                        lambda: (
                            (
                                (
                                    lambda c3:
                                        (
                                            lambda j3:
                                                (
                                                    lambda r3:
                                                        (
                                                            lambda tl2:
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            xa_be_x64_pp_r2_flags_dead_lt_p(tl2, lt_m, 16)
                                                                                                            if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r3, lt_m, 16))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, cons(j3, r3), lt_m, no_mv_ret_p, 96))
                                                                                                        else None
                                                                                                    )
                                                                                                    if (not (tl2 is None))
                                                                                                    else None
                                                                                                )
                                                                                                if (al_equal(nth(1, j3), "e") or al_equal(nth(1, j3), "ne"))
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(head(j3), 5)
                                                                                            else None
                                                                                        )
                                                                                        if (nth(2, c3) <= 2147483647)
                                                                                        else None
                                                                                    )
                                                                                    if (nth(2, c3) >= 0)
                                                                                    else None
                                                                                )
                                                                                if (not f64p(nth(2, c3)))
                                                                                else None
                                                                            )
                                                                            if numberp(nth(2, c3))
                                                                            else None
                                                                        )
                                                                        if al_num_eq(nth(1, c3), d)
                                                                        else None
                                                                    )
                                                                    if al_num_eq(head(c3), 10)
                                                                    else None
                                                                )
                                                        )((lt_m.get(nth(2, j3)) if al_num_eq(head(j3), 5) else None))
                                                )(tail(tail(r2)))
                                        )(head(tail(r2)))
                                )(head(r2))
                                if pairp(tail(r2))
                                else None
                            )
                            if pairp(r2)
                            else None
                        )
                    )
                    if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl1, lt_m, no_mv_ret_p, 96))
                    else None
                )
                if (not (tl1 is None))
                else None
            )
        elif ((al_num_eq(o1, 31) or al_num_eq(o1, 32) or al_num_eq(o1, 33)) and
            al_num_eq(nth(1, i1), d) and
            ((al_num_eq(o2, 43) and
                    al_num_eq(nth(3, i2), d) and
                    (not al_num_eq(nth(1, i2), d)) and
                    (not al_num_eq(nth(2, i2), d))) or
                (al_num_eq(o2, 136) and al_num_eq(nth(3, i2), d) and (not al_num_eq(nth(1, i2), d)))) and
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, 96)) and
            al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r2, lt_m, 16))):
            return True
        elif al_truthy(xa_be_x64_pp_dm120_c_p(d, r1, lt_m, no_mv_ret_p)):
            return True
        elif al_truthy(xa_be_x64_pp_dm120_ext_p(d, r1, lt_m, no_mv_ret_p)):
            return True
        elif al_truthy(xa_be_x64_pp_dm120_low32_win_p(d, r1, 4, lt_m, no_mv_ret_p, None)):
            return True
        elif al_truthy(xa_be_x64_pp_dm120_or0_p(d, r1, 5, lt_m, no_mv_ret_p, None)):
            return True
        else:
            return None

# Demote `op 120` (`movsxd r64, dword [b+i*4+d]`) -> zero-extending `op 42` (`mov r32, dword [b+i*4+d]`)
# whenever `d`'s upper 32 bits are provably unobservable (Patterns A/B/C/D), eliminating Zen 4's ~12-cycle
# 32->64 sign-extending STLF replay stall with ZERO extra instructions!
# R21-2: Parallelize 32-bit in-place `+1` overflow checks & break serial copy chains:
#   (1) `(135 d b o) (145 32 d d) (11 d 1) (10 d 2147483647) (5 "g" L) [(0 Lmid-unref)] (136 b o d)` with `d` & flags
#       dead at `L` and after `(136 b o d)` -> `(135 d b o) (10 d 2147483647) (5 "e" L) (11 d 1) (136 b o d)`.
#   (2) `(1 b a) (1 c b)` -> `(1 b a) (1 c a)`, and `(1 b a) (10 b K)` -> `(1 b a) (10 a K)` (breaks serial chains!).
# R24-3: Exact 32-bit `add32-ri` (`op 266`) + `jo` overflow-check fusion for in-place `i32` `+K` (`1 <= K <= 127`)
# increments on `[b+o]` (eliminates `movslq` + 7-byte `cmp $0x7fffffff` while preserving exact `INT32_MAX` trap).
# local
def xa_be_x64_pp_i32_inc_try(xs, lt_m, ref_m, has_ind: bool, no_mv_ret_p):
    if ((xs is None) or
        (tail(xs) is None) or
        (tail(tail(xs)) is None) or
        (tail(tail(tail(xs))) is None) or
        (tail(tail(tail(tail(xs)))) is None)):
        return None
    else:
        i0 = head(xs)
        i1 = head(tail(xs))
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        i4 = nth(4, xs)
        t5 = tail(tail(tail(tail(tail(xs)))))
        if (al_num_eq(head(i0), 135) and
            pairp(t5) and
            al_truthy((
                lambda skip_l:
                    (
                        lambda i5:
                            (
                                lambda rest:
                                    (
                                        lambda d:
                                            (
                                                lambda b:
                                                    (
                                                        lambda o:
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        lambda tl:
                                                                                                                            (
                                                                                                                                (
                                                                                                                                    (
                                                                                                                                        (
                                                                                                                                            xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, 16)
                                                                                                                                            if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, rest, lt_m, no_mv_ret_p, 96))
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if (not (tl is None))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                    )(lt_m.get(nth(2, i4)))
                                                                                                                    if al_equal(i5, [136, b, o, d])
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_equal(nth(1, i4), "g")
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_num_eq(head(i4), 5)
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_equal(i3, [10, d, 2147483647])
                                                                                                        else None
                                                                                                    )
                                                                                                    if (nth(2, i2) <= 127)
                                                                                                    else None
                                                                                                )
                                                                                                if (nth(2, i2) >= 1)
                                                                                                else None
                                                                                            )
                                                                                            if (not f64p(nth(2, i2)))
                                                                                            else None
                                                                                        )
                                                                                        if numberp(nth(2, i2))
                                                                                        else None
                                                                                    )
                                                                                    if al_num_eq(nth(1, i2), d)
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(head(i2), 11)
                                                                                else None
                                                                            )
                                                                            if al_equal(i1, [145, 32, d, d])
                                                                            else None
                                                                        )
                                                                        if (not al_num_eq(d, b))
                                                                        else None
                                                                    )
                                                                    if (not al_num_eq(d, 5))
                                                                    else None
                                                                )
                                                                if (not al_num_eq(d, 4))
                                                                else None
                                                            )
                                                    )(nth(3, i0))
                                            )(nth(2, i0))
                                    )(nth(1, i0))
                            )((tail(tail(t5)) if al_truthy(skip_l) else tail(t5)))
                    )((head(tail(t5)) if al_truthy(skip_l) else head(t5)))
            )((
                    (
                        (
                            (
                                al_bool((not (nth(1, head(t5)) in ref_m)))
                                if al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(t5))))
                                else None
                            )
                            if al_num_eq(head(head(t5)), 0)
                            else None
                        )
                        if pairp(tail(t5))
                        else None
                    )
                    if (not al_truthy(has_ind))
                    else None
                )))):
            skip_l = (
                (
                    (
                        (
                            al_bool((not (nth(1, head(t5)) in ref_m)))
                            if al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(t5))))
                            else None
                        )
                        if al_num_eq(head(head(t5)), 0)
                        else None
                    )
                    if pairp(tail(t5))
                    else None
                )
                if (not al_truthy(has_ind))
                else None
            )
            i5 = (head(tail(t5)) if al_truthy(skip_l) else head(t5))
            rest = (tail(tail(t5)) if al_truthy(skip_l) else tail(t5))
            return cons([i0, [266, nth(1, i0), nth(2, i2)], [5, "o", nth(2, i4)], i5], rest)
        elif (al_num_eq(head(i0), 135) and
            al_truthy((
                lambda d, b, o:
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        lambda tl:
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            xa_be_x64_pp_r2_flags_dead_lt_p(t5, lt_m, 16)
                                                                            if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, t5, lt_m, no_mv_ret_p, 96))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))
                                                                    else None
                                                                )
                                                                if (not (tl is None))
                                                                else None
                                                            )
                                                    )(lt_m.get(nth(2, i2)))
                                                    if al_equal(i4, [136, b, o, d])
                                                    else None
                                                )
                                                if al_equal(i3, [11, d, 1])
                                                else None
                                            )
                                            if al_equal(nth(1, i2), "e")
                                            else None
                                        )
                                        if al_num_eq(head(i2), 5)
                                        else None
                                    )
                                    if al_equal(i1, [10, d, 2147483647])
                                    else None
                                )
                                if (not al_num_eq(d, b))
                                else None
                            )
                            if (not al_num_eq(d, 5))
                            else None
                        )
                        if (not al_num_eq(d, 4))
                        else None
                    )
            )(nth(1, i0), nth(2, i0), nth(3, i0)))):
            return cons([i0, [266, nth(1, i0), 1], [5, "o", nth(2, i2)], i4], t5)
        else:
            return None

# R24-3B: Exact 32-bit `add32-ri` (`op 266`) + `jo` fusion for indexed `i32` `-1` decrements (also folding trailing
# `cmp d, 1; je/jne L2` into the zero flag already set by `addl $-1, d32`, preserved across `jo` and `movl`!).
# local
def xa_be_x64_pp_i32_dec_try(xs, lt_m, no_mv_ret_p):
    if ((xs is None) or
        (tail(xs) is None) or
        (tail(tail(xs)) is None) or
        (tail(tail(tail(xs))) is None) or
        (tail(tail(tail(tail(xs)))) is None)):
        return None
    else:
        i0 = head(xs)
        i1 = head(tail(xs))
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        i4 = nth(4, xs)
        r5 = tail(tail(tail(tail(tail(xs)))))
        if (al_num_eq(head(i0), 120) and
            al_num_eq(head(i1), 14) and
            al_num_eq(head(i2), 10) and
            al_num_eq(head(i3), 5) and
            al_num_eq(head(i4), 43) and
            al_truthy((
                lambda d, b, ix, disp, r:
                    (
                        al_bool((not al_num_eq(d, 4))) and
                        (
                            al_bool((not al_num_eq(d, 5))) and
                            (
                                al_bool((not al_num_eq(r, 4))) and
                                (
                                    al_bool((not al_num_eq(r, 5))) and
                                    (
                                        al_bool((not al_num_eq(d, b))) and
                                        (
                                            al_bool((not al_num_eq(d, ix))) and
                                            (
                                                al_bool((not al_num_eq(r, d))) and
                                                (
                                                    al_bool((not al_num_eq(r, b))) and
                                                    (
                                                        al_bool((not al_num_eq(r, ix))) and
                                                        (
                                                            al_bool(al_num_eq(nth(2, i1), d)) and
                                                            (
                                                                al_equal(nth(3, i1), -1) and
                                                                (
                                                                    al_bool(al_num_eq(nth(1, i2), r)) and
                                                                    (
                                                                        al_equal(nth(2, i2), -2147483648) and
                                                                        (
                                                                            al_equal(nth(1, i3), "l") and
                                                                            (
                                                                                al_bool(al_num_eq(nth(1, i4), b)) and
                                                                                (
                                                                                    al_bool(al_num_eq(nth(2, i4), ix)) and
                                                                                    (al_bool(al_num_eq(nth(3, i4), r)) and al_bool(al_num_eq(xa_idx_disp(i4), disp)))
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
            )(nth(1, i0), nth(2, i0), nth(3, i0), xa_idx_disp(i0), nth(1, i1)))):
            d = nth(1, i0)
            b = nth(2, i0)
            ix = nth(3, i0)
            disp = xa_idx_disp(i0)
            r = nth(1, i1)
            tl = lt_m.get(nth(2, i3))
            st_d = ([43, b, ix, d, nth(4, i4)] if al_num_eq(xa_list_len(i4), 5) else [43, b, ix, d])
            tr_ok = (
                (
                    (
                        xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
                        if al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, tl, lt_m, no_mv_ret_p, 96))
                        else None
                    )
                    if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))
                    else None
                )
                if (not (tl is None))
                else None
            )
            if (not al_truthy(tr_ok)):
                return None
            else:
                if (pairp(r5) and
                    pairp(tail(r5)) and
                    al_equal(head(r5), [10, d, 1]) and
                    al_num_eq(head(head(tail(r5))), 5) and
                    (al_equal(nth(1, head(tail(r5))), "e") or al_equal(nth(1, head(tail(r5))), "ne")) and
                    al_truthy((
                        lambda j2:
                            (
                                lambda r7:
                                    (
                                        lambda tl2:
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    xa_be_x64_pp_r2_flags_dead_lt_p(r7, lt_m, 16)
                                                                    if al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, r7, lt_m, no_mv_ret_p, 96))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r7, lt_m, no_mv_ret_p, 96))
                                                                else None
                                                            )
                                                            if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tl2, lt_m, 16))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, tl2, lt_m, no_mv_ret_p, 96))
                                                        else None
                                                    )
                                                    if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl2, lt_m, no_mv_ret_p, 96))
                                                    else None
                                                )
                                                if (not (tl2 is None))
                                                else None
                                            )
                                    )(lt_m.get(nth(2, j2)))
                            )(tail(tail(r5)))
                    )(head(tail(r5))))):
                    return cons(
                        [[42, d, b, ix, disp], [266, d, -1], [5, "o", nth(2, i3)], st_d, head(tail(r5))],
                        tail(tail(r5))
                    )
                elif (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r5, lt_m, no_mv_ret_p, 96)) and
                    al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, r5, lt_m, no_mv_ret_p, 96)) and
                    al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r5, lt_m, 16))):
                    return cons([[42, d, b, ix, disp], [266, d, -1], [5, "o", nth(2, i3)], st_d], r5)
                else:
                    return None
        else:
            return None

# Forward copy `(1 b a)` through up to `k` straight-line instructions that do not modify `a` or `b`,
# replacing reads of `b` in `(1 c b)`, `(10 b K)`, `(28 b b)`, `(34|35|36)`-transparent ops with `a`;
# returns updated suffix `(cons chg new-r1)`. If `b` is dead in `new-r1`, the caller drops `(1 b a)`!
# local
def xa_be_x64_pp_cp_rw_win(b: int, a: int, xs, k: int, acc, chg):
    if ((xs is None) or (k <= 0)):
        return cons(chg, xa_rev_prepend(acc, xs))
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 1) and
            al_num_eq(nth(2, ins), b) and
            (not al_num_eq(nth(1, ins), a)) and
            (not al_num_eq(nth(1, ins), b)) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5))):
            return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons([1, nth(1, ins), a], acc), True)
        elif (al_num_eq(op, 10) and al_num_eq(nth(1, ins), b)):
            return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons([10, a, nth(2, ins)], acc), True)
        elif (al_num_eq(op, 22) and (al_num_eq(nth(1, ins), b) or al_num_eq(nth(2, ins), b))):
            return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(
                [
                    22,
                    (a if al_num_eq(nth(1, ins), b) else nth(1, ins)),
                    (a if al_num_eq(nth(2, ins), b) else nth(2, ins))
                ],
                acc
            ), True)
        elif (al_num_eq(op, 28) and al_num_eq(nth(1, ins), b) and al_num_eq(nth(2, ins), b)):
            return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons([28, a, a], acc), True)
        elif ((al_num_eq(op, 34) or
                al_num_eq(op, 35) or
                al_num_eq(op, 36) or
                al_num_eq(op, 11) or
                al_num_eq(op, 12) or
                al_num_eq(op, 31) or
                al_num_eq(op, 32) or
                al_num_eq(op, 33)) and
            (not al_num_eq(nth(1, ins), a)) and
            (not al_num_eq(nth(1, ins), b))):
            return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
        elif ((al_num_eq(op, 1) or al_num_eq(op, 4) or al_num_eq(op, 14)) and
            (not al_num_eq(nth(1, ins), a)) and
            (not al_num_eq(nth(1, ins), b)) and
            (al_num_eq(op, 4) or (not al_num_eq(nth(2, ins), b)))):
            return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
        elif (al_num_eq(op, 43) and (not al_num_eq(nth(1, ins), b)) and (not al_num_eq(nth(2, ins), b))):
            if al_num_eq(nth(3, ins), b):
                return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(
                    (
                        [43, nth(1, ins), nth(2, ins), a, nth(4, ins)]
                        if al_num_eq(xa_list_len(ins), 5)
                        else [43, nth(1, ins), nth(2, ins), a]
                    ),
                    acc
                ), True)
            else:
                return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
        elif (al_num_eq(op, 136) and (not al_num_eq(nth(1, ins), b))):
            if al_num_eq(nth(3, ins), b):
                return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons([136, nth(1, ins), nth(2, ins), a], acc), True)
            else:
                return xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
        else:
            return cons(chg, xa_rev_prepend(acc, xs))

# True when `lbl` appears in the leading run of `(0 Lx)` labels of `xs` (never crosses `(51)`/`(191)` align NOPs).
# local
def xa_be_x64_pp_inv_lead_lbl_p(xs, lbl) -> bool:
    if (xs is None):
        return None
    else:
        op = head(head(xs))
        if al_num_eq(op, 0):
            if al_equal(nth(1, head(xs)), lbl):
                return True
            else:
                return xa_be_x64_pp_inv_lead_lbl_p(tail(xs), lbl)
        else:
            return None

# Invert conditional-over-unconditional jump `(5|6 cc L1) (7|8 L2) (0 Lx)* (0 L1)` -> `(5 inv(cc) L2) ...`
# for local targets `L2` (preserves `fix-ext-jcc` invariant; always emits rel32 `op 5`; zero change to RFLAGS).
# local
def xa_be_x64_pp_inv_br_rw(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        i0 = head(xs)
        r1 = tail(xs)
        o0 = head(i0)
        if ((al_num_eq(o0, 5) or al_num_eq(o0, 6)) and
            al_truthy(xa_be_x64_invertible_cc_p(nth(1, i0))) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 7) or al_num_eq(head(head(r1)), 8)) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(r1)))) and
            (not al_equal(nth(2, i0), nth(1, head(r1)))) and
            al_truthy(xa_be_x64_pp_inv_lead_lbl_p(tail(r1), nth(2, i0)))):
            return xa_be_x64_pp_inv_br_rw(tail(r1), cons([5, xa_be_x64_invert_cc(nth(1, i0)), nth(1, head(r1))], acc))
        else:
            return xa_be_x64_pp_inv_br_rw(r1, cons(i0, acc))

# Pick a caller-saved scratch register dead at `xs` (all rewritten sites kill `tr` before reading it, preserving `live_in`).
# local
def xa_be_x64_pp_pick_dead_cs(cands, forb_m: int, xs, lt_m, no_mv_ret_p, lv_ctx) -> int:
    if (cands is None):
        return -1
    else:
        r = head(cands)
        if (al_num_eq((forb_m & al_wrap((1 << (r & 63)))), 0) and
            (al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, xs, lt_m, no_mv_ret_p, 96)) or
                ((not (lv_ctx is None)) and
                    (not al_num_eq(r, nth(3, lv_ctx))) and
                    al_truthy(xa_be_x64_pp_hbm_reg_dead_p(r, xs, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx)))))):
            return r
        else:
            return xa_be_x64_pp_pick_dead_cs(tail(cands), forb_m, xs, lt_m, no_mv_ret_p, lv_ctx)

# Replace `(10|22 cmp) (140 cc d) (141 d)` with zero-latency `(163 d d) (10|22 cmp) (140 cc d)` (dropping `movzbl`).
# When `d` aliases a `cmp` operand and is immediately stored by `(43|136 ... d)` then dead, uses a dead caller-saved reg `t`.
# local
def xa_be_x64_pp_setcc_z_try(xs, lt_m, no_mv_ret_p, lv_ctx):
    if ((xs is None) or (tail(xs) is None) or (tail(tail(xs)) is None)):
        return None
    else:
        i0 = head(xs)
        i1 = head(tail(xs))
        i2 = nth(2, xs)
        r3 = tail(tail(tail(xs)))
        o0 = head(i0)
        if ((al_num_eq(o0, 10) or al_num_eq(o0, 22)) and
            al_num_eq(head(i1), 140) and
            al_num_eq(head(i2), 141) and
            al_truthy((
                lambda d:
                    (
                        al_bool(al_num_eq(nth(1, i2), d)) and
                        (al_bool((not al_num_eq(d, 4))) and al_bool((not al_num_eq(d, 5))))
                    )
            )(nth(2, i1)))):
            d = nth(2, i1)
            a = nth(1, i0)
            b = (nth(2, i0) if al_num_eq(o0, 22) else -1)
            if ((not al_num_eq(d, a)) and (not al_num_eq(d, b))):
                return cons([[163, d, d], i0, i1], r3)
            elif pairp(r3):
                i3 = head(r3)
                r4 = tail(r3)
                o3 = head(i3)
                st_ok = (
                    (
                        al_bool(al_num_eq(o3, 43)) and
                        (
                            al_bool(al_num_eq(nth(3, i3), d)) and
                            (al_bool((not al_num_eq(nth(1, i3), d))) and al_bool((not al_num_eq(nth(2, i3), d))))
                        )
                    ) or
                    (
                        al_bool(al_num_eq(o3, 136)) and
                        (al_bool(al_num_eq(nth(3, i3), d)) and al_bool((not al_num_eq(nth(1, i3), d))))
                    )
                )
                if (al_truthy(st_ok) and
                    (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r4, lt_m, no_mv_ret_p, 96)) or
                        ((not (lv_ctx is None)) and
                            (not al_num_eq(d, nth(3, lv_ctx))) and
                            (not al_num_eq(d, 11)) and
                            al_truthy(xa_be_x64_pp_hbm_reg_dead_p(d, r4, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx)))))):
                    fm0 = (al_wrap((1 << (d & 63))) | al_wrap((1 << (a & 63))))
                    fm1 = ((fm0 | al_wrap((1 << (b & 63)))) if (b >= 0) else fm0)
                    fm2 = (fm1 | al_wrap((1 << (nth(1, i3) & 63))))
                    fm3 = ((fm2 | al_wrap((1 << (nth(2, i3) & 63)))) if al_num_eq(o3, 43) else fm2)
                    fm4 = (
                        (fm3 | al_wrap((1 << (nth(3, lv_ctx) & 63))))
                        if ((not (lv_ctx is None)) and (nth(3, lv_ctx) >= 0))
                        else fm3
                    )
                    tr = xa_be_x64_pp_pick_dead_cs([11, 10, 9, 8, 7, 6, 2, 1, 0], fm4, xs, lt_m, no_mv_ret_p, lv_ctx)
                    if (tr < 0):
                        return None
                    else:
                        ni3 = (
                            (
                                [43, nth(1, i3), nth(2, i3), tr, nth(4, i3)]
                                if al_num_eq(xa_list_len(i3), 5)
                                else [43, nth(1, i3), nth(2, i3), tr]
                            )
                            if al_num_eq(o3, 43)
                            else [136, nth(1, i3), nth(2, i3), tr]
                        )
                        return cons([[163, tr, tr], i0, [140, nth(1, i1), tr], ni3], r4)
                else:
                    return None
            else:
                return None
        else:
            return None

# R24-4a: Sink `(1 t s) (34 t k)` past `(10 s c) (5 "e"|"ne" L) (1 d t)` when `t` is dead at `L` & after `(1 d t)`
# and flags are dead after `(1 d t)`, eliminating speculative shift on loop exit and one copy on every iteration.
# Drops an intervening unreferenced local label (only when the fn has no indirect labels) so `lv-ctx` stays exact.
# local
def xa_be_x64_pp_sink_shl_try(xs, lt_m, ref_m, has_ind: bool, no_mv_ret_p, lv_ctx):
    if ((xs is None) or
        (tail(xs) is None) or
        (tail(tail(xs)) is None) or
        (tail(tail(tail(xs))) is None) or
        (tail(tail(tail(tail(xs)))) is None)):
        return None
    else:
        i0 = head(xs)
        i1 = head(tail(xs))
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        t4 = tail(tail(tail(tail(xs))))
        ulbl = (
            (
                (
                    (
                        (
                            al_bool((not (nth(1, head(t4)) in ref_m)))
                            if al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(t4))))
                            else None
                        )
                        if al_num_eq(head(head(t4)), 0)
                        else None
                    )
                    if pairp(tail(t4))
                    else None
                )
                if pairp(t4)
                else None
            )
            if (not al_truthy(has_ind))
            else None
        )
        i4 = (head(tail(t4)) if al_truthy(ulbl) else head(t4))
        r5 = (tail(tail(t4)) if al_truthy(ulbl) else tail(t4))
        if (al_num_eq(head(i0), 1) and
            al_num_eq(head(i1), 34) and
            al_num_eq(head(i2), 10) and
            al_num_eq(head(i3), 5) and
            al_num_eq(head(i4), 1) and
            al_truthy((
                lambda treg, s, d:
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        lambda tl:
                                                                            (
                                                                                (
                                                                                    (
                                                                                        al_or(
                                                                                            xa_be_x64_pp_r2_dead_sr_p(treg, r5, lt_m, no_mv_ret_p, 96),
                                                                                            lambda: (
                                                                                                (
                                                                                                    (
                                                                                                        xa_be_x64_pp_hbm_reg_dead_p(treg, r5, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))
                                                                                                        if (not al_num_eq(treg, 11))
                                                                                                        else None
                                                                                                    )
                                                                                                    if (not al_num_eq(treg, nth(3, lv_ctx)))
                                                                                                    else None
                                                                                                )
                                                                                                if (not (lv_ctx is None))
                                                                                                else None
                                                                                            )
                                                                                        )
                                                                                        if al_truthy(al_or(
                                                                                            xa_be_x64_pp_r2_dead_sr_p(treg, tl, lt_m, no_mv_ret_p, 96),
                                                                                            lambda: (
                                                                                                (
                                                                                                    (
                                                                                                        xa_be_x64_pp_hbm_reg_dead_p(treg, tl, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))
                                                                                                        if (not al_num_eq(treg, 11))
                                                                                                        else None
                                                                                                    )
                                                                                                    if (not al_num_eq(treg, nth(3, lv_ctx)))
                                                                                                    else None
                                                                                                )
                                                                                                if (not (lv_ctx is None))
                                                                                                else None
                                                                                            )
                                                                                        ))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r5, lt_m, 16))
                                                                                    else None
                                                                                )
                                                                                if (not (tl is None))
                                                                                else None
                                                                            )
                                                                    )(lt_m.get(nth(2, i3)))
                                                                    if (al_equal(nth(1, i3), "e") or al_equal(nth(1, i3), "ne"))
                                                                    else None
                                                                )
                                                                if al_num_eq(nth(2, i4), treg)
                                                                else None
                                                            )
                                                            if al_num_eq(nth(1, i2), s)
                                                            else None
                                                        )
                                                        if al_num_eq(nth(1, i1), treg)
                                                        else None
                                                    )
                                                    if (not al_num_eq(d, treg))
                                                    else None
                                                )
                                                if (not al_num_eq(d, 5))
                                                else None
                                            )
                                            if (not al_num_eq(d, 4))
                                            else None
                                        )
                                        if (not al_num_eq(s, 5))
                                        else None
                                    )
                                    if (not al_num_eq(s, 4))
                                    else None
                                )
                                if (not al_num_eq(treg, 5))
                                else None
                            )
                            if (not al_num_eq(treg, 4))
                            else None
                        )
                        if (not al_num_eq(treg, s))
                        else None
                    )
            )(nth(1, i0), nth(2, i0), nth(1, i4)))):
            s = nth(2, i0)
            d = nth(1, i4)
            sh = [34, d, nth(2, i1)]
            tail_2 = ([sh] if al_num_eq(d, s) else [[1, d, s], sh])
            return cons(cons(i2, cons(i3, tail_2)), r5)
        else:
            return None

# local
def xa_be_x64_pp_dm120_rw(xs, lt_m, ref_m, has_ind: bool, no_mv_ret_p, lv_ctx, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        r1 = tail(xs)
        inc_hit = xa_be_x64_pp_i32_inc_try(xs, lt_m, ref_m, has_ind, no_mv_ret_p)
        dec_hit = (xa_be_x64_pp_i32_dec_try(xs, lt_m, no_mv_ret_p) if (inc_hit is None) else None)
        sc_hit = (
            xa_be_x64_pp_setcc_z_try(xs, lt_m, no_mv_ret_p, lv_ctx)
            if ((inc_hit is None) and (dec_hit is None))
            else None
        )
        sh_hit = (
            xa_be_x64_pp_sink_shl_try(xs, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx)
            if ((inc_hit is None) and (dec_hit is None) and (sc_hit is None))
            else None
        )
        if (not (inc_hit is None)):
            return xa_be_x64_pp_dm120_rw(tail(inc_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(inc_hit), acc))
        elif (not (dec_hit is None)):
            return xa_be_x64_pp_dm120_rw(tail(dec_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(dec_hit), acc))
        elif (not (sc_hit is None)):
            return xa_be_x64_pp_dm120_rw(tail(sc_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(sc_hit), acc))
        elif (not (sh_hit is None)):
            return xa_be_x64_pp_dm120_rw(tail(sh_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(sh_hit), acc))
        elif (al_num_eq(head(ins), 145) and
            al_num_eq(nth(1, ins), 32) and
            al_num_eq(nth(2, ins), nth(3, ins)) and
            pairp(r1) and
            pairp(tail(r1)) and
            (al_num_eq(head(head(r1)), 43) or al_num_eq(head(head(r1)), 136)) and
            al_equal(head(tail(r1)), ins)):
            return xa_be_x64_pp_dm120_rw(tail(tail(r1)), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons(head(r1), cons(ins, acc)))
        elif (al_num_eq(head(ins), 145) and
            al_num_eq(nth(1, ins), 32) and
            al_num_eq(nth(2, ins), nth(3, ins)) and
            (not al_num_eq(nth(2, ins), 4)) and
            (not al_num_eq(nth(2, ins), 5)) and
            al_truthy(xa_be_x64_pp_dm120_low32_win_p(nth(2, ins), r1, 4, lt_m, no_mv_ret_p, None))):
            return xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, acc)
        elif (al_num_eq(head(ins), 135) and
            pairp(r1) and
            pairp(tail(r1)) and
            pairp(tail(tail(r1))) and
            al_truthy((
                lambda d:
                    (
                        lambda i1:
                            (
                                lambda i2:
                                    (
                                        lambda i3:
                                            (
                                                lambda r3:
                                                    (
                                                        lambda tl:
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
                                                                                                if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r3, lt_m, 16))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, cons(i3, r3), lt_m, no_mv_ret_p, 96))
                                                                                            else None
                                                                                        )
                                                                                        if (not (tl is None))
                                                                                        else None
                                                                                    )
                                                                                    if (al_equal(nth(1, i3), "e") or al_equal(nth(1, i3), "ne"))
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(head(i3), 5)
                                                                                else None
                                                                            )
                                                                            if al_equal(i2, [28, d, d])
                                                                            else None
                                                                        )
                                                                        if al_equal(i1, [145, 32, d, d])
                                                                        else None
                                                                    )
                                                                    if (not al_num_eq(d, 5))
                                                                    else None
                                                                )
                                                                if (not al_num_eq(d, 4))
                                                                else None
                                                            )
                                                    )((lt_m.get(nth(2, i3)) if al_num_eq(head(i3), 5) else None))
                                            )(tail(tail(tail(r1))))
                                    )(nth(2, r1))
                            )(head(tail(r1)))
                    )(head(r1))
            )(nth(1, ins)))):
            return xa_be_x64_pp_dm120_rw(tail(r1), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons(ins, acc))
        elif (al_num_eq(head(ins), 1) and
            pairp(r1) and
            (not al_num_eq(nth(1, ins), nth(2, ins))) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(2, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5)) and
            (not al_num_eq(nth(2, ins), 5))):
            b = nth(1, ins)
            a = nth(2, ins)
            cw = xa_be_x64_pp_cp_rw_win(b, a, r1, 4, None, None)
            nr1 = (tail(cw) if al_truthy(head(cw)) else r1)
            cs_safe = (al_bool((not al_num_eq(b, 3))) and al_bool((b < 12)))
            dead_b = (
                al_or(
                    (
                        (
                            (
                                xa_be_x64_pp_hbm_reg_dead_p(b, nr1, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))
                                if (not al_num_eq(b, 11))
                                else None
                            )
                            if (not al_num_eq(b, nth(3, lv_ctx)))
                            else None
                        )
                        if (not (lv_ctx is None))
                        else None
                    ),
                    lambda: al_or(
                        (xa_be_x64_pp_r2_dead_sr_p(b, nr1, lt_m, no_mv_ret_p, 96) if al_truthy(head(cw)) else None),
                        lambda: (xa_be_x64_pp_r2_dead_sr_p(b, nr1, lt_m, no_mv_ret_p, 12) if (lv_ctx is None) else None)
                    )
                )
                if al_truthy(cs_safe)
                else None
            )
            return xa_be_x64_pp_dm120_rw(nr1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, (acc if al_truthy(dead_b) else cons(ins, acc)))
        elif (al_num_eq(head(ins), 120) and
            al_truthy(xa_be_x64_pp_dm120_ok_p(nth(1, ins), r1, lt_m, no_mv_ret_p))):
            return xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons([42, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins)], acc))
        else:
            return xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons(ins, acc))

# R24-1: Zero-duplication tiny fallthrough-bridge block relocation (`xa-be-x64-pp-reloc-bridge`).
# Relocates a short local block `(0 H1)..(0 Hk) B... (7 F)` (`1 <= |B| <= 10`) into a `(7 Hi) (0 Lx)* (0 F)` site
# (dropping both `(7 Hi)` and `(7 F)` and leaving `(7 H1)` at the old site only if fallen into), collapsing split
# cross-page dispatch loops into single tight fallthrough loops with zero code duplication.
# local
def xa_be_x64_pp_rb_op_ok_p(ins) -> bool:
    op = head(ins)
    if al_num_eq(op, 5):
        return xa_be_x64_peep_local_lbl_p(nth(2, ins))
    elif (al_num_eq(op, 10) or
        al_num_eq(op, 13) or
        al_num_eq(op, 22) or
        al_num_eq(op, 28) or
        al_num_eq(op, 263)):
        return True
    elif (al_num_eq(op, 3) or
        al_num_eq(op, 39) or
        al_num_eq(op, 41) or
        al_num_eq(op, 43) or
        al_num_eq(op, 45) or
        al_num_eq(op, 136) or
        al_num_eq(op, 142) or
        al_num_eq(op, 144) or
        al_num_eq(op, 188) or
        al_num_eq(op, 248)):
        return True
    elif (al_num_eq(op, 1) or
        al_num_eq(op, 2) or
        al_num_eq(op, 4) or
        al_num_eq(op, 11) or
        al_num_eq(op, 12) or
        al_num_eq(op, 14) or
        al_num_eq(op, 23) or
        al_num_eq(op, 24) or
        al_num_eq(op, 25) or
        al_num_eq(op, 26) or
        al_num_eq(op, 27) or
        al_num_eq(op, 31) or
        al_num_eq(op, 32) or
        al_num_eq(op, 33) or
        al_num_eq(op, 34) or
        al_num_eq(op, 35) or
        al_num_eq(op, 36) or
        al_num_eq(op, 37) or
        al_num_eq(op, 38) or
        al_num_eq(op, 40) or
        al_num_eq(op, 42) or
        al_num_eq(op, 44) or
        al_num_eq(op, 56) or
        al_num_eq(op, 61) or
        al_num_eq(op, 62) or
        al_num_eq(op, 69) or
        al_num_eq(op, 76) or
        al_num_eq(op, 77) or
        al_num_eq(op, 78) or
        al_num_eq(op, 120) or
        al_num_eq(op, 135) or
        al_num_eq(op, 137) or
        al_num_eq(op, 138) or
        al_num_eq(op, 139) or
        al_num_eq(op, 140) or
        al_num_eq(op, 141) or
        al_num_eq(op, 143) or
        al_num_eq(op, 145) or
        al_num_eq(op, 148) or
        al_num_eq(op, 163) or
        al_num_eq(op, 183) or
        al_num_eq(op, 187) or
        al_num_eq(op, 189) or
        al_num_eq(op, 207) or
        al_num_eq(op, 245) or
        al_num_eq(op, 246) or
        al_num_eq(op, 247) or
        al_num_eq(op, 261) or
        al_num_eq(op, 266)):
        d = (
            nth(2, ins)
            if (al_num_eq(op, 76) or al_num_eq(op, 140) or al_num_eq(op, 145))
            else nth(1, ins)
        )
        return (numberp(d) and (al_bool((not al_num_eq(d, 4))) and al_bool((not al_num_eq(d, 5)))))
    else:
        return None

# local
def xa_be_x64_pp_rb_in_lbls_p(lbls, x) -> bool:
    if (lbls is None):
        return None
    elif al_equal(nth(1, head(lbls)), x):
        return True
    else:
        return xa_be_x64_pp_rb_in_lbls_p(tail(lbls), x)

# local
def xa_be_x64_pp_rb_lbl_run(xs, idx: int, acc):
    if (pairp(xs) and
        al_num_eq(head(head(xs)), 0) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(xs))))):
        return xa_be_x64_pp_rb_lbl_run(tail(xs), al_wrap((idx + 1)), cons(head(xs), acc))
    else:
        return [reverse(acc), xs, idx]

# local
def xa_be_x64_pp_rb_body(xs, idx: int, lim: int, ref_m, acc):
    if ((xs is None) or (lim < 0)):
        return None
    elif (al_num_eq(head(head(xs)), 7) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))) and
        pairp(acc)):
        return [reverse(acc), nth(1, head(xs)), tail(xs), al_wrap((idx + 1))]
    elif (al_num_eq(head(head(xs)), 0) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))) and
        (not (nth(1, head(xs)) in ref_m))):
        return xa_be_x64_pp_rb_body(tail(xs), al_wrap((idx + 1)), lim, ref_m, acc)
    elif ((lim > 0) and al_truthy(xa_be_x64_pp_rb_op_ok_p(head(xs)))):
        return xa_be_x64_pp_rb_body(tail(xs), al_wrap((idx + 1)), al_wrap((lim - 1)), ref_m, cons(head(xs), acc))
    else:
        return None

# local
def xa_be_x64_pp_rb_put_lbls(lbls, val, m):
    if (lbls is None):
        return m
    else:
        return xa_be_x64_pp_rb_put_lbls(tail(lbls), val, map_put(m, nth(1, head(lbls)), val))

# local
def xa_be_x64_pp_rb_scan(xs, idx: int, prev_op: int, ref_m, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        if ((idx > 0) and al_num_eq(op, 0) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
            lr = xa_be_x64_pp_rb_lbl_run(xs, idx, None)
            lbls = nth(0, lr)
            after_l = nth(1, lr)
            idx1 = nth(2, lr)
            bd = xa_be_x64_pp_rb_body(after_l, idx1, 10, ref_m, None)
            if ((not (bd is None)) and
                (not al_truthy(xa_be_x64_pp_rb_in_lbls_p(lbls, nth(1, bd)))) and
                (not al_truthy(xa_be_x64_pp_rb_lead_lbl_p(nth(2, bd), nth(1, bd))))):
                ft = al_bool((not (al_num_eq(prev_op, 7) or
                    al_num_eq(prev_op, 8) or
                    al_num_eq(prev_op, 21) or
                    al_num_eq(prev_op, 60))))
                ent = [idx, nth(3, bd), lbls, nth(0, bd), nth(1, bd), ft]
                return xa_be_x64_pp_rb_scan(nth(2, bd), nth(3, bd), 7, ref_m, xa_be_x64_pp_rb_put_lbls(lbls, ent, m))
            else:
                return xa_be_x64_pp_rb_scan(after_l, idx1, 0, ref_m, m)
        else:
            return xa_be_x64_pp_rb_scan(tail(xs), al_wrap((idx + 1)), op, ref_m, m)

# True when `lbl` appears in the leading run of `(0 Lx)` / `(51)` / `(191)` immediately after an unconditional `(7 H)`.
# local
def xa_be_x64_pp_rb_lead_lbl_p(xs, lbl) -> bool:
    if (xs is None):
        return None
    else:
        op = head(head(xs))
        if al_num_eq(op, 0):
            if al_equal(nth(1, head(xs)), lbl):
                return True
            else:
                return xa_be_x64_pp_rb_lead_lbl_p(tail(xs), lbl)
        elif (al_num_eq(op, 51) or al_num_eq(op, 191) or al_num_eq(op, 267)):
            return xa_be_x64_pp_rb_lead_lbl_p(tail(xs), lbl)
        else:
            return None

# local
def xa_be_x64_pp_rb_skip_aln_cnt(xs, k: int):
    if (pairp(xs) and
        (al_num_eq(head(head(xs)), 51) or
            al_num_eq(head(head(xs)), 191) or
            al_num_eq(head(head(xs)), 267))):
        return xa_be_x64_pp_rb_skip_aln_cnt(tail(xs), al_wrap((k + 1)))
    else:
        return cons(xs, k)

# local
def xa_be_x64_pp_rb_find_site(xs, idx: int, cm):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        r1 = tail(xs)
        if (al_num_eq(head(ins), 7) and (nth(1, ins) in cm)):
            ent = cm.get(nth(1, ins))
            s = nth(0, ent)
            e = nth(1, ent)
            f = nth(4, ent)
            if (((idx < s) or (idx >= e)) and
                al_truthy(xa_be_x64_pp_rb_lead_lbl_p(r1, f)) and
                (not al_truthy(xa_be_x64_pp_rb_lead_lbl_p(r1, nth(1, ins))))):
                return cons(idx, ent)
            else:
                return xa_be_x64_pp_rb_find_site(r1, al_wrap((idx + 1)), cm)
        else:
            return xa_be_x64_pp_rb_find_site(r1, al_wrap((idx + 1)), cm)

# local
def xa_be_x64_pp_rb_apply(xs, idx: int, site: int, s: int, e: int, lbls, body, ft: bool, has_s: int, acc):
    if (xs is None):
        if al_num_eq(has_s, 0):
            return reverse(acc)
        else:
            return xa_be_x64_pp_abl_widen_rev(acc, None)
    else:
        ins = head(xs)
        op = head(ins)
        hs1 = (1 if (al_num_eq(op, 6) or al_num_eq(op, 8)) else has_s)
        if al_num_eq(idx, site):
            sr = xa_be_x64_pp_rb_skip_aln_cnt(tail(xs), 0)
            return xa_be_x64_pp_rb_apply(head(sr), al_wrap((idx + al_wrap((1 + tail(sr))))), site, s, e, lbls, body, ft, hs1, xa_rev_prepend(body, xa_rev_prepend(lbls, acc)))
        elif al_num_eq(idx, s):
            return xa_be_x64_pp_rb_apply(tail(xs), al_wrap((idx + 1)), site, s, e, lbls, body, ft, hs1, (cons([7, nth(1, head(lbls))], acc) if al_truthy(ft) else acc))
        elif ((idx > s) and (idx < e)):
            return xa_be_x64_pp_rb_apply(tail(xs), al_wrap((idx + 1)), site, s, e, lbls, body, ft, hs1, acc)
        else:
            return xa_be_x64_pp_rb_apply(tail(xs), al_wrap((idx + 1)), site, s, e, lbls, body, ft, hs1, cons(ins, acc))

# local
def xa_be_x64_pp_rb_rounds(ir, rem: int):
    if (rem <= 0):
        return ir
    else:
        ref_m = xa_be_x64_collect_ref_lbls(ir, {})
        cm = xa_be_x64_pp_rb_scan(ir, 0, -1, ref_m, {})
        hit = (None if al_num_eq(al_len(cm), 0) else xa_be_x64_pp_rb_find_site(ir, 0, cm))
        if (hit is None):
            return ir
        else:
            ent = tail(hit)
            return xa_be_x64_pp_rb_rounds(xa_be_x64_pp_rb_apply(ir, 0, head(hit), nth(0, ent), nth(1, ent), nth(2, ent), nth(3, ent), nth(5, ent), 0, None), al_wrap((rem - 1)))

# R24-5: Non-speculative STLF-breaking forwarding across `store -> cmp/cmov -> store(disjoint) -> shl -> load`
#   (Variant 1: constant-offset store `[b+o1]` matching `d_ld + 4*(K<<sh) == o1` on the `cmov` arm;
#    Variant 2: dynamic strided store `[b+(r_tid<<sh)*4+d_ld]` modularly disjoint from `[b+o2]` on the `cmov` arm).
#   Splits the `cmov` into an inline fast path (forwarding `nb` straight from register, zero STLF & zero `shl`/`sar`
#   chain) and an out-of-line slow fallback appended past the function's non-fallthrough tail (100% bit-exact!).
# local
def xa_be_x64_pp_csf_flags_dead_p(xs, lt_m) -> bool:
    return al_or(
        xa_be_x64_pp_r2_flags_dead_lt_p(xs, lt_m, 16),
        lambda: (
            (
                (
                    (
                        (
                            (
                                lambda tl:
                                    (
                                        (
                                            xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
                                            if al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tail(tail(xs)), lt_m, 16))
                                            else None
                                        )
                                        if (not (tl is None))
                                        else None
                                    )
                            )(lt_m.get(nth(2, head(tail(xs)))))
                            if (al_equal(nth(1, head(tail(xs))), "b") or al_equal(nth(1, head(tail(xs))), "ae"))
                            else None
                        )
                        if al_num_eq(head(head(tail(xs))), 5)
                        else None
                    )
                    if al_num_eq(head(head(xs)), 263)
                    else None
                )
                if pairp(tail(xs))
                else None
            )
            if pairp(xs)
            else None
        )
    )

# local
def xa_be_x64_pp_csf_last_nft_p(xs, last_op: int) -> bool:
    if (xs is None):
        return (
            al_bool(al_num_eq(last_op, 7)) or
            (
                al_bool(al_num_eq(last_op, 8)) or
                (al_bool(al_num_eq(last_op, 21)) or al_bool(al_num_eq(last_op, 60)))
            )
        )
    else:
        return xa_be_x64_pp_csf_last_nft_p(tail(xs), head(head(xs)))

# Reject split-frame / shrink-wrapped functions (where `push rbp` appears after any interior label, local branch,
# or return), while allowing the normal entry stack-guard `(5 "be" "rt_sb_stack_err")` before the main prologue;
# this guarantees every CSF site and its appended slow stub share one uniform frame state for ELF CFI & Win64 unwind.
def xa_be_x64_pp_csf_frame_split_p(xs, seen: bool) -> bool:
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_truthy(seen) and al_num_eq(op, 18) and al_num_eq(nth(1, ins), 5)):
            return True
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 21) or
            al_num_eq(op, 60) or
            ((al_num_eq(op, 5) or al_num_eq(op, 6)) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) or
            ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))):
            return xa_be_x64_pp_csf_frame_split_p(tail(xs), True)
        else:
            return xa_be_x64_pp_csf_frame_split_p(tail(xs), seen)

# local
def xa_be_x64_pp_csf_fresh_pair(pfx: str, k: int, lt_m, ref_m):
    ls = (".Lr24cs_" + pfx + "_" + str(k))
    lj = (".Lr24cj_" + pfx + "_" + str(k))
    if ((ls in lt_m) or (ls in ref_m) or (lj in lt_m) or (lj in ref_m)):
        return xa_be_x64_pp_csf_fresh_pair(pfx, al_wrap((k + 1)), lt_m, ref_m)
    else:
        return [ls, lj, al_wrap((k + 1))]

# local
def xa_be_x64_pp_csf_upd_shl(ins, pshl):
    op = head(ins)
    if (al_num_eq(op, 1) and
        (not al_num_eq(nth(1, ins), nth(2, ins))) and
        (not al_num_eq(nth(1, ins), 4)) and
        (not al_num_eq(nth(1, ins), 5)) and
        (not al_num_eq(nth(2, ins), 4)) and
        (not al_num_eq(nth(2, ins), 5))):
        return [sym("pend"), nth(1, ins), nth(2, ins)]
    elif (al_num_eq(op, 34) and
        pairp(pshl) and
        al_eq(head(pshl), sym("pend")) and
        al_num_eq(nth(1, ins), nth(1, pshl)) and
        numberp(nth(2, ins)) and
        (not f64p(nth(2, ins))) and
        (nth(2, ins) >= 1) and
        (nth(2, ins) <= 4)):
        return [nth(1, pshl), nth(2, pshl), nth(2, ins)]
    elif ((pshl is None) or al_eq(head(pshl), sym("pend"))):
        return None
    elif (al_num_eq(op, 5) or
        al_num_eq(op, 6) or
        al_num_eq(op, 10) or
        al_num_eq(op, 13) or
        al_num_eq(op, 22) or
        al_num_eq(op, 28) or
        al_num_eq(op, 263) or
        al_num_eq(op, 3) or
        al_num_eq(op, 39) or
        al_num_eq(op, 41) or
        al_num_eq(op, 43) or
        al_num_eq(op, 45) or
        al_num_eq(op, 136)):
        return pshl
    elif ((al_num_eq(op, 2) or
            al_num_eq(op, 4) or
            al_num_eq(op, 14) or
            al_num_eq(op, 40) or
            al_num_eq(op, 42) or
            al_num_eq(op, 44) or
            al_num_eq(op, 120) or
            al_num_eq(op, 135) or
            al_num_eq(op, 261)) and
        (not al_num_eq(nth(1, ins), nth(0, pshl))) and
        (not al_num_eq(nth(1, ins), nth(1, pshl)))):
        return pshl
    else:
        return None

# local
def xa_be_x64_pp_has_n_p(xs, n: int) -> bool:
    if (n <= 0):
        return True
    elif (xs is None):
        return None
    else:
        return xa_be_x64_pp_has_n_p(tail(xs), al_wrap((n - 1)))

# local
def xa_be_x64_pp_csf_v1_try(xs, pfx: str, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid: int):
    if (not al_truthy(xa_be_x64_pp_has_n_p(xs, 12))):
        return None
    else:
        i0 = nth(0, xs)
        i1 = nth(1, xs)
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        i4 = nth(4, xs)
        i5 = nth(5, xs)
        i6 = nth(6, xs)
        i7 = nth(7, xs)
        i8 = nth(8, xs)
        i9 = nth(9, xs)
        i10 = nth(10, xs)
        i11 = nth(11, xs)
        r12 = tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(xs))))))))))))
        if (al_num_eq(head(i0), 135) and
            (al_num_eq(head(i1), 31) or al_num_eq(head(i1), 32) or al_num_eq(head(i1), 33)) and
            al_num_eq(head(i2), 136) and
            al_num_eq(head(i3), 261) and
            al_num_eq(head(i4), 120) and
            al_num_eq(head(i5), 36) and
            al_num_eq(head(i6), 22) and
            al_num_eq(head(i7), 4) and
            al_num_eq(head(i8), 76) and
            al_num_eq(head(i9), 136) and
            al_num_eq(head(i10), 34) and
            al_num_eq(head(i11), 42)):
            d = nth(1, i0)
            b = nth(2, i0)
            o1 = nth(3, i0)
            m = nth(2, i1)
            r2 = nth(1, i4)
            idx = nth(3, i4)
            sh = nth(2, i5)
            cc = nth(1, i8)
            tk = nth(1, i7)
            kv = nth(2, i7)
            o2 = nth(2, i9)
            vd = nth(1, i11)
            d_ld = xa_idx_disp(i11)
            if ((not al_num_eq(d, 4)) and
                (not al_num_eq(d, 5)) and
                (not al_num_eq(b, 4)) and
                (not al_num_eq(b, 5)) and
                (not al_num_eq(idx, 4)) and
                (not al_num_eq(idx, 5)) and
                (not al_num_eq(idx, b)) and
                (not al_num_eq(r2, 4)) and
                (not al_num_eq(r2, 5)) and
                (not al_num_eq(tk, 4)) and
                (not al_num_eq(tk, 5)) and
                (not al_num_eq(vd, 4)) and
                (not al_num_eq(vd, 5)) and
                (not al_num_eq(d, b)) and
                (not al_num_eq(d, idx)) and
                (not al_num_eq(r2, b)) and
                (not al_num_eq(r2, idx)) and
                (not al_num_eq(r2, d)) and
                (not al_num_eq(tk, b)) and
                (not al_num_eq(tk, idx)) and
                (not al_num_eq(tk, d)) and
                (not al_num_eq(tk, r2)) and
                (not al_num_eq(vd, b)) and
                (not al_num_eq(vd, idx)) and
                al_num_eq(nth(1, i1), d) and
                numberp(m) and
                (not f64p(m)) and
                (m >= 0) and
                (m <= 2147483647) and
                al_num_eq(nth(1, i2), b) and
                al_num_eq(nth(2, i2), o1) and
                al_num_eq(nth(3, i2), d) and
                al_num_eq(nth(1, i3), d) and
                al_num_eq(nth(2, i3), b) and
                al_num_eq(nth(2, i4), b) and
                al_num_eq(nth(1, i5), idx) and
                numberp(sh) and
                (not f64p(sh)) and
                (sh >= 1) and
                (sh <= 4) and
                al_num_eq(nth(1, i6), d) and
                al_num_eq(nth(2, i6), r2) and
                numberp(kv) and
                (not f64p(kv)) and
                (kv >= 0) and
                (kv <= 1048576) and
                al_truthy(xa_be_x64_invertible_cc_p(cc)) and
                al_num_eq(nth(2, i8), idx) and
                al_num_eq(nth(3, i8), tk) and
                al_num_eq(nth(1, i9), b) and
                al_num_eq(nth(3, i9), idx) and
                (o1 >= 0) and
                (o1 <= 1073741824) and
                (o2 >= 0) and
                (o2 <= 1073741824) and
                al_truthy((al_bool((al_wrap((o2 - o1)) >= 4)) if (o1 <= o2) else al_bool((al_wrap((o1 - o2)) >= 4)))) and
                al_num_eq(nth(1, i10), idx) and
                al_num_eq(nth(2, i10), sh) and
                al_num_eq(nth(2, i11), b) and
                al_num_eq(nth(3, i11), idx) and
                (d_ld >= 0) and
                (d_ld <= 1073741824) and
                al_num_eq(al_wrap((d_ld + al_wrap((4 * al_wrap((kv << (sh & 63))))))), o1) and
                al_truthy(xa_be_x64_pp_csf_flags_dead_p(r12, lt_m))):
                fm0 = (al_wrap((1 << (b & 63))) | (al_wrap((1 << (d & 63))) | (al_wrap((1 << (idx & 63))) | (al_wrap((1 << (r2 & 63))) | (al_wrap((1 << (tk & 63))) | al_wrap((1 << (vd & 63))))))))
                fm1 = (
                    (fm0 | al_wrap((1 << (nth(3, lv_ctx) & 63))))
                    if ((not (lv_ctx is None)) and (nth(3, lv_ctx) >= 0))
                    else fm0
                )
                tr = xa_be_x64_pp_pick_dead_cs([10, 9, 8, 7, 6, 2, 1, 0], fm1, xs, lt_m, no_mv_ret_p, lv_ctx)
                if (tr < 0):
                    return None
                else:
                    fp = xa_be_x64_pp_csf_fresh_pair(pfx, kid, lt_m, ref_m)
                    ls = nth(0, fp)
                    lj = nth(1, fp)
                    nk = nth(2, fp)
                    fast = [
                        [135, tr, b, o1],
                        [head(i1), tr, m],
                        [136, b, o1, tr],
                        i3,
                        i4,
                        i6,
                        i7,
                        [5, xa_be_x64_invert_cc(cc), ls],
                        [136, b, o2, tk],
                        [4, idx, al_wrap((kv << (sh & 63)))],
                        [1, vd, tr],
                        [0, lj]
                    ]
                    slow = [[0, ls], i5, i9, i10, i11, [7, lj]]
                    return [fast, slow, r12, nk]
            else:
                return None
        else:
            return None

# local
def xa_be_x64_pp_csf_v2_try(xs, pfx: str, pshl, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid: int):
    if ((pshl is None) or (not al_truthy(xa_be_x64_pp_has_n_p(xs, 11)))):
        return None
    else:
        i0 = nth(0, xs)
        i1 = nth(1, xs)
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        i4 = nth(4, xs)
        i5 = nth(5, xs)
        i6 = nth(6, xs)
        i7 = nth(7, xs)
        i8 = nth(8, xs)
        i9 = nth(9, xs)
        i10 = nth(10, xs)
        r11 = tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(xs)))))))))))
        if (al_num_eq(head(i0), 42) and
            (al_num_eq(head(i1), 31) or al_num_eq(head(i1), 32) or al_num_eq(head(i1), 33)) and
            al_num_eq(head(i2), 43) and
            al_num_eq(head(i3), 120) and
            al_num_eq(head(i4), 120) and
            al_num_eq(head(i5), 22) and
            al_num_eq(head(i6), 1) and
            al_num_eq(head(i7), 76) and
            al_num_eq(head(i8), 136) and
            al_num_eq(head(i9), 34) and
            al_num_eq(head(i10), 42)):
            d = nth(1, i0)
            b = nth(2, i0)
            rtb = nth(3, i0)
            d_ld = xa_idx_disp(i0)
            m = nth(2, i1)
            r1 = nth(1, i3)
            r2 = nth(1, i4)
            idx = nth(3, i4)
            rcur = nth(2, i6)
            cc = nth(1, i7)
            rtid = nth(3, i7)
            o2 = nth(2, i8)
            sh = nth(2, i9)
            vd = nth(1, i10)
            s = al_wrap((4 << (sh & 63)))
            rem_m = (al_wrap((d_ld - o2)) & al_wrap((s - 1)))
            need_t = (al_bool(al_num_eq(d, r1)) or al_bool(al_num_eq(d, r2)))
            if (al_num_eq(rtb, nth(0, pshl)) and
                al_num_eq(rtid, nth(1, pshl)) and
                al_num_eq(sh, nth(2, pshl)) and
                (not al_num_eq(d, 4)) and
                (not al_num_eq(d, 5)) and
                (not al_num_eq(b, 4)) and
                (not al_num_eq(b, 5)) and
                (not al_num_eq(idx, 4)) and
                (not al_num_eq(idx, 5)) and
                (not al_num_eq(idx, b)) and
                (not al_num_eq(vd, 4)) and
                (not al_num_eq(vd, 5)) and
                (not al_num_eq(r1, 4)) and
                (not al_num_eq(r1, 5)) and
                (not al_num_eq(r2, 4)) and
                (not al_num_eq(r2, 5)) and
                (not al_num_eq(rcur, 4)) and
                (not al_num_eq(rcur, 5)) and
                (not al_num_eq(d, b)) and
                (not al_num_eq(d, rtb)) and
                (not al_num_eq(d, idx)) and
                (not al_num_eq(d, rcur)) and
                (not al_num_eq(d, rtid)) and
                (not al_num_eq(rtid, r1)) and
                (not al_num_eq(rtid, r2)) and
                (not al_num_eq(rtid, b)) and
                (not al_num_eq(rtid, idx)) and
                (not al_num_eq(rcur, r1)) and
                (not al_num_eq(rcur, r2)) and
                (not al_num_eq(rcur, b)) and
                (not al_num_eq(rcur, idx)) and
                (not al_num_eq(r1, r2)) and
                (not al_num_eq(r1, b)) and
                (not al_num_eq(r2, b)) and
                (not al_num_eq(vd, b)) and
                (not al_num_eq(vd, idx)) and
                al_num_eq(nth(1, i1), d) and
                numberp(m) and
                (not f64p(m)) and
                (m >= 0) and
                (m <= 2147483647) and
                al_num_eq(nth(1, i2), b) and
                al_num_eq(nth(2, i2), rtb) and
                al_num_eq(nth(3, i2), d) and
                al_num_eq(xa_idx_disp(i2), d_ld) and
                al_num_eq(nth(2, i3), b) and
                al_num_eq(nth(3, i3), rtb) and
                al_num_eq(nth(2, i4), b) and
                al_num_eq(nth(1, i5), r1) and
                al_num_eq(nth(2, i5), r2) and
                al_num_eq(nth(1, i6), idx) and
                al_truthy(xa_be_x64_invertible_cc_p(cc)) and
                al_num_eq(nth(2, i7), idx) and
                al_num_eq(nth(1, i8), b) and
                al_num_eq(nth(3, i8), idx) and
                al_num_eq(nth(1, i9), idx) and
                al_num_eq(nth(2, i10), b) and
                al_num_eq(nth(3, i10), idx) and
                al_num_eq(xa_idx_disp(i10), d_ld) and
                (d_ld >= 0) and
                (d_ld <= 1073741824) and
                (o2 >= 0) and
                (o2 <= 1073741824) and
                (s >= 8) and
                (rem_m >= 4) and
                (rem_m <= al_wrap((s - 4))) and
                al_truthy(xa_be_x64_pp_csf_flags_dead_p(r11, lt_m))):
                fm0 = (al_wrap((1 << (b & 63))) | (al_wrap((1 << (d & 63))) | (al_wrap((1 << (rtb & 63))) | (al_wrap((1 << (idx & 63))) | (al_wrap((1 << (r1 & 63))) | (al_wrap((1 << (r2 & 63))) | (al_wrap((1 << (rcur & 63))) | (al_wrap((1 << (rtid & 63))) | al_wrap((1 << (vd & 63)))))))))))
                fm1 = (
                    (fm0 | al_wrap((1 << (nth(3, lv_ctx) & 63))))
                    if ((not (lv_ctx is None)) and (nth(3, lv_ctx) >= 0))
                    else fm0
                )
                tr = (
                    d
                    if (not al_truthy(need_t))
                    else xa_be_x64_pp_pick_dead_cs([11, 10, 9, 8, 7, 6, 2, 1, 0], fm1, xs, lt_m, no_mv_ret_p, lv_ctx)
                )
                if (tr < 0):
                    return None
                else:
                    fp = xa_be_x64_pp_csf_fresh_pair(pfx, kid, lt_m, ref_m)
                    ls = nth(0, fp)
                    lj = nth(1, fp)
                    nk = nth(2, fp)
                    ni0 = ([42, tr, b, rtb, d_ld] if al_truthy(need_t) else i0)
                    ni1 = ([head(i1), tr, m] if al_truthy(need_t) else i1)
                    ni2 = (
                        ([43, b, rtb, tr, nth(4, i2)] if al_num_eq(xa_list_len(i2), 5) else [43, b, rtb, tr])
                        if al_truthy(need_t)
                        else i2
                    )
                    set_idx = (
                        (None if al_num_eq(idx, rtb) else [[1, idx, rtb]])
                        if ((not al_num_eq(rtb, r1)) and (not al_num_eq(rtb, r2)))
                        else [[1, idx, rtid], [34, idx, sh]]
                    )
                    mv_vd = ([[0, lj]] if al_num_eq(vd, tr) else [[1, vd, tr], [0, lj]])
                    fast = xa_append_fast(
                        [ni0, ni1, ni2, i3, i4, i5, [5, xa_be_x64_invert_cc(cc), ls], [136, b, o2, rtid]],
                        xa_append_fast(set_idx, mv_vd)
                    )
                    slow = [[0, ls], i6, i8, i9, i10, [7, lj]]
                    return [fast, slow, r11, nk]
            else:
                return None
        else:
            return None

# local
def xa_be_x64_pp_csf_rw(xs, pfx: str, pshl, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid: int, has_s: int, acc, stubs):
    if (xs is None):
        if (stubs is None):
            return None
        else:
            rev_all = xa_rev_prepend(reverse(stubs), acc)
            if al_num_eq(has_s, 0):
                return reverse(rev_all)
            else:
                return xa_be_x64_pp_abl_widen_rev(rev_all, None)
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        hs1 = (1 if (al_num_eq(op, 6) or al_num_eq(op, 8)) else has_s)
        h1 = (
            xa_be_x64_pp_csf_v1_try(xs, pfx, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid)
            if al_num_eq(op, 135)
            else None
        )
        h2 = (
            xa_be_x64_pp_csf_v2_try(xs, pfx, pshl, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid)
            if ((h1 is None) and al_num_eq(op, 42) and pairp(pshl) and (not al_eq(head(pshl), sym("pend"))))
            else None
        )
        hit = (h2 if (h1 is None) else h1)
        if (not (hit is None)):
            return xa_be_x64_pp_csf_rw(nth(2, hit), pfx, None, lt_m, ref_m, no_mv_ret_p, lv_ctx, nth(3, hit), hs1, xa_rev_prepend(nth(0, hit), acc), xa_rev_prepend(nth(1, hit), stubs))
        else:
            return xa_be_x64_pp_csf_rw(r1, pfx, xa_be_x64_pp_csf_upd_shl(ins, pshl), lt_m, ref_m, no_mv_ret_p, lv_ctx, kid, hs1, cons(ins, acc), stubs)

def xa_be_x64_pp_cmov_stlf_fwd(ir, no_mv_ret_p, lv_ctx):
    if ((ir is None) or
        al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir)) or
        (not al_truthy(xa_be_x64_pp_csf_last_nft_p(ir, -1))) or
        al_truthy(xa_be_x64_pp_csf_frame_split_p(tail(ir), None))):
        return ir
    else:
        pfx = (nth(1, head(ir)) if (al_num_eq(head(head(ir)), 0) and stringp(nth(1, head(ir)))) else "fn")
        lt_m = xa_be_x64_pp_dm120_lbl_map(ir, {})
        ref_m = xa_be_x64_collect_ref_lbls(ir, {})
        r = xa_be_x64_pp_csf_rw(ir, pfx, None, lt_m, ref_m, no_mv_ret_p, lv_ctx, 0, 0, None, None)
        if (r is None):
            return ir
        else:
            return r

def xa_be_x64_pp_reloc_bridge(ir):
    if ((ir is None) or al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir))):
        return ir
    else:
        return xa_be_x64_pp_rb_rounds(ir, 4)

# local
def xa_be_x64_pp_demote_movsxd_rx32_ex(ir0, no_mv_ret_p, lv_ctx):
    lt_m = xa_be_x64_pp_dm120_lbl_map(ir0, {})
    return xa_be_x64_pp_dm120_rw(ir0, lt_m, xa_be_x64_collect_ref_lbls(ir0, {}), xa_be_x64_pp_has_indirect_lbl_p(ir0), no_mv_ret_p, lv_ctx, None)

def xa_be_x64_pp_demote_movsxd_rx32(ir, no_mv_ret_p):
    return xa_be_x64_pp_demote_movsxd_rx32_ex(xa_be_x64_pp_inv_br_rw(ir, None), no_mv_ret_p, None)

# General-purpose 1-test dispatch block jump-threading (`xa-be-x64-pp-thread-cmp-jmp`):
# When local label `(0 H)` is immediately `(cmp/test ins) (5 cc T) (7 F)` (`T != H`, `F != H`),
# replace unconditional `(7 H)` jumps with `(cmp/test ins) (5 cc T) (7 F)` (up to 32 sites per fn),
# eliminating the extra unconditional taken branch on every loop backedge (100% semantically identical!).
# local
def xa_be_x64_pp_tcj_scan(xs, m):
    if ((xs is None) or
        (tail(xs) is None) or
        (tail(tail(xs)) is None) or
        (tail(tail(tail(xs))) is None)):
        return m
    else:
        i0 = head(xs)
        i1 = head(tail(xs))
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        if (al_num_eq(head(i0), 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, i0))) and
            (al_num_eq(head(i1), 10) or
                al_num_eq(head(i1), 22) or
                al_num_eq(head(i1), 28) or
                al_num_eq(head(i1), 263)) and
            al_num_eq(head(i2), 5) and
            al_num_eq(head(i3), 7) and
            (not al_equal(nth(2, i2), nth(1, i0))) and
            (not al_equal(nth(1, i3), nth(1, i0)))):
            return xa_be_x64_pp_tcj_scan(tail(xs), map_put(m, nth(1, i0), [i1, i2, i3]))
        else:
            return xa_be_x64_pp_tcj_scan(tail(xs), m)

# local
def xa_be_x64_pp_tcj_rw(xs, m, rem: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((rem > 0) and al_num_eq(op, 7) and (nth(1, ins) in m)):
            tri = m.get(nth(1, ins))
            return xa_be_x64_pp_tcj_rw(tail(xs), m, al_wrap((rem - 1)), cons(nth(2, tri), cons(nth(1, tri), cons(nth(0, tri), acc))))
        else:
            return xa_be_x64_pp_tcj_rw(tail(xs), m, rem, cons(ins, acc))

def xa_be_x64_pp_thread_cmp_jmp(ir):
    m = xa_be_x64_pp_tcj_scan(ir, {})
    if al_num_eq(al_len(m), 0):
        return ir
    else:
        return xa_be_x64_pp_tcj_rw(ir, m, 32, None)

# General-purpose backward-branch loop alignment (`xa-be-x64-pp-align-back-loops`):
# Insert `.p2align 4` (`(51)`) immediately before any local label `L` targeted by a backward conditional
# branch `(5 cc L)` when the preceding instruction is an unconditional non-fallthrough transfer (`7`/`8`/`21`/`60`),
# so rotated bottom-tested hot loops align cleanly to 16-byte fetch boundaries with ZERO dynamically executed NOPs!
def xa_be_x64_pp_abl_scan(xs, idx: int, pos_m, back_m):
    if (xs is None):
        return back_m
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
            return xa_be_x64_pp_abl_scan(tail(xs), al_wrap((idx + 1)), map_put(pos_m, nth(1, ins), idx), back_m)
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (nth(2, ins) in pos_m)):
            return xa_be_x64_pp_abl_scan(tail(xs), al_wrap((idx + 1)), pos_m, map_put(back_m, nth(2, ins), True))
        else:
            return xa_be_x64_pp_abl_scan(tail(xs), al_wrap((idx + 1)), pos_m, back_m)

# local
def xa_be_x64_pp_abl_widen_rev(xs, acc):
    if (xs is None):
        return acc
    else:
        ins = head(xs)
        op = head(ins)
        return xa_be_x64_pp_abl_widen_rev(tail(xs), cons(
            ([5, nth(1, ins), nth(2, ins)] if al_num_eq(op, 6) else ([7, nth(1, ins)] if al_num_eq(op, 8) else ins)),
            acc
        ))

# local
def xa_be_x64_pp_abl_rw(xs, back_m, prev_op: int, chg: int, has_s: int, tight_aln, acc):
    if (xs is None):
        if al_num_eq(chg, 0):
            return None
        elif al_num_eq(has_s, 0):
            return reverse(acc)
        else:
            return xa_be_x64_pp_abl_widen_rev(acc, None)
    else:
        ins = head(xs)
        op = head(ins)
        hs1 = (1 if (al_num_eq(op, 6) or al_num_eq(op, 8)) else has_s)
        if (al_num_eq(op, 0) and
            (nth(1, ins) in back_m) and
            (al_num_eq(prev_op, 7) or
                al_num_eq(prev_op, 8) or
                al_num_eq(prev_op, 21) or
                al_num_eq(prev_op, 60))):
            aln = (tight_aln if al_truthy(xa_be_x64_pp_tight_loop_p(nth(1, ins), tail(xs), 42)) else [51])
            return xa_be_x64_pp_abl_rw(tail(xs), back_m, 0, 1, hs1, tight_aln, cons(ins, cons(aln, acc)))
        elif (al_num_eq(op, 0) and
            (nth(1, ins) in back_m) and
            (al_num_eq(prev_op, 51) or (al_num_eq(head(tight_aln), 267) and al_num_eq(prev_op, 191))) and
            pairp(acc) and
            pairp(tail(acc)) and
            al_truthy((
                lambda pop:
                    (
                        al_bool(al_num_eq(pop, 7)) or
                        (al_bool(al_num_eq(pop, 8)) or (al_bool(al_num_eq(pop, 21)) or al_bool(al_num_eq(pop, 60))))
                    )
            )(head(head(tail(acc))))) and
            al_truthy(xa_be_x64_pp_tight_loop_p(nth(1, ins), tail(xs), 42))):
            return xa_be_x64_pp_abl_rw(tail(xs), back_m, 0, 1, hs1, tight_aln, cons(ins, cons(tight_aln, tail(acc))))
        else:
            return xa_be_x64_pp_abl_rw(tail(xs), back_m, op, chg, hs1, tight_aln, cons(ins, acc))

def xa_be_x64_pp_align_back_loops_ex(ir, align64_p):
    bm = xa_be_x64_pp_abl_scan(ir, 0, {}, {})
    if al_num_eq(al_len(bm), 0):
        return ir
    else:
        r = xa_be_x64_pp_abl_rw(ir, bm, -1, 0, 0, ([267] if al_truthy(align64_p) else [191]), None)
        if (r is None):
            return ir
        else:
            return r

def xa_be_x64_pp_align_back_loops(ir):
    return xa_be_x64_pp_align_back_loops_ex(ir, None)

