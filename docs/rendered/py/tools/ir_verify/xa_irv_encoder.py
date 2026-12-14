# [Alien pure view (python) | 64 fns, 0 structs | 12 effectful]
from __future__ import annotations
# Alien semantics helpers used below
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Format a single raw IR instruction as S-expression text (tail-recursive, zero-overhead)
# Escape quotes, backslashes, and newlines when serializing IR string operands.
def xav_esc_str_loop(s: str, i: int, n: int, acc: XaiStrList) -> str:
    if (i >= n):
        return bytes_concat(cons("\"", reverse(cons("\"", acc))))
    else:
        cc = al_at(s, i)
        if al_num_eq(cc, 34):
            return xav_esc_str_loop(s, al_wrap((i + 1)), n, cons("\\\"", acc))
        elif al_num_eq(cc, 92):
            return xav_esc_str_loop(s, al_wrap((i + 1)), n, cons("\\\\", acc))
        elif al_num_eq(cc, 10):
            return xav_esc_str_loop(s, al_wrap((i + 1)), n, cons("\\n", acc))
        else:
            return xav_esc_str_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))

# Format a single IR operand atom as S-expression text.
def xav_fmt_atom(x) -> str:
    if stringp(x):
        return xav_esc_str_loop(x, 0, al_len(x), None)
    elif numberp(x):
        return str(x)
    elif (x is None):
        return "nil"
    elif al_eq(x, True):
        return "t"
    else:
        return str(x)

# Format one raw IR instruction list as a parenthesized S-expression line.
def xav_fmt_inst_args(xs: list[Any], acc: XaiStrList) -> str:
    if (xs is None):
        return bytes_concat(cons("(", reverse(cons(")\n", acc))))
    else:
        acc1 = (acc if (acc is None) else cons(" ", acc))
        return xav_fmt_inst_args(tail(xs), cons(xav_fmt_atom(head(xs)), acc1))

# Serialize a list of raw IR instructions into S-expression text for encoder testing.
def xav_fmt_ir_loop(insts: list[Any], acc: XaiStrList) -> str:
    if (insts is None):
        return bytes_concat(reverse(acc))
    else:
        return xav_fmt_ir_loop(tail(insts), cons(xav_fmt_inst_args(head(insts), None), acc))

# Exhaustive generator helpers (all 177 active opcodes in 0..179, tricky REX/ModRM/SIB/VEX edge cases!)
# Emit mov-rm, mov-mr, and lea-rm test cases across displacements for one base register.
def xav_gen_mov_rm_mr_disps(base: int, disps: XaiIntList, acc: list[Any]) -> list[Any]:
    if (disps is None):
        return acc
    else:
        d = head(disps)
        __th_1 = acc
        __th_2 = cons([2, 0, base, d], __th_1)
        __th_3 = cons([2, 15, base, d], __th_2)
        __th_4 = cons([3, base, d, 0], __th_3)
        __th_5 = cons([3, base, d, 15], __th_4)
        __th_6 = cons([14, 8, base, d], __th_5)
        return xav_gen_mov_rm_mr_disps(base, tail(disps), __th_6)

# Sweep mov/lea memory encodings across all tricky base registers (rsp/rbp/r12/r13) and displacements.
def xav_gen_mov_mem_bases(bases: XaiIntList, disps: XaiIntList, acc: list[Any]) -> list[Any]:
    if (bases is None):
        return acc
    else:
        return xav_gen_mov_mem_bases(tail(bases), disps, xav_gen_mov_rm_mr_disps(head(bases), disps, acc))

# Generate mov-ri encoding tests across registers and 8/32/64-bit signed/unsigned immediate classes.
def xav_gen_mov_ri_imms(regs: XaiIntList, imms: list[Any], acc: list[Any]) -> list[Any]:
    if (regs is None):
        return acc
    else:
        return xav_gen_mov_ri_imms(tail(regs), imms, xav_gen_mov_ri_for_reg(head(regs), imms, acc))

# Emit mov-ri test instructions for one destination register over all immediate values.
def xav_gen_mov_ri_for_reg(r: int, imms: list[Any], acc: list[Any]) -> list[Any]:
    if (imms is None):
        return acc
    else:
        return xav_gen_mov_ri_for_reg(r, tail(imms), cons([4, r, head(imms)], acc))

# Emit conditional jump instructions (short or near) across all 14 x86-64 condition codes.
def xav_gen_jcc_all(op: int, ccs: XaiStrList, lbl: str, acc: list[Any]) -> list[Any]:
    if (ccs is None):
        return acc
    else:
        return xav_gen_jcc_all(op, tail(ccs), lbl, cons([op, head(ccs), lbl], acc))

# Emit low- and high-register cmovcc instructions across all 14 condition codes.
def xav_gen_cmov_all(ccs: XaiStrList, acc: list[Any]) -> list[Any]:
    if (ccs is None):
        return acc
    else:
        cc = head(ccs)
        __th_1 = acc
        __th_2 = cons([76, cc, 0, 3], __th_1)
        __th_3 = cons([76, cc, 15, 8], __th_2)
        return xav_gen_cmov_all(tail(ccs), __th_3)

# Emit 1/4/8-byte SIB indexed load and store tests for one base register across valid index registers.
def xav_gen_sib_for_base(base: int, idxs: XaiIntList, acc: list[Any]) -> list[Any]:
    if (idxs is None):
        return acc
    else:
        idx = head(idxs)
        __th_1 = acc
        __th_2 = cons([40, 0, base, idx], __th_1)
        __th_3 = cons([40, 15, base, idx], __th_2)
        __th_4 = cons([41, base, idx, 7], __th_3)
        __th_5 = cons([41, base, idx, 15], __th_4)
        __th_6 = cons([42, 0, base, idx], __th_5)
        __th_7 = cons([42, 12, base, idx], __th_6)
        __th_8 = cons([43, base, idx, 1], __th_7)
        __th_9 = cons([43, base, idx, 14], __th_8)
        __th_10 = cons([44, 0, base, idx], __th_9)
        __th_11 = cons([44, 13, base, idx], __th_10)
        __th_12 = cons([45, base, idx, 2], __th_11)
        __th_13 = cons([45, base, idx, 15], __th_12)
        __th_14 = cons([187, 0, base, idx], __th_13)
        __th_15 = cons([187, 13, base, idx], __th_14)
        __th_16 = cons([188, base, idx, 2], __th_15)
        __th_17 = cons([188, base, idx, 15], __th_16)
        __th_18 = cons([246, 0, base, idx], __th_17)
        __th_19 = cons([246, 15, base, idx], __th_18)
        __th_20 = cons([247, 0, base, idx], __th_19)
        __th_21 = cons([247, 12, base, idx], __th_20)
        __th_22 = cons([248, base, idx, 1], __th_21)
        __th_23 = cons([248, base, idx, 14], __th_22)
        __th_24 = cons([190, base, idx, 3, 0, 26], __th_23)
        __th_25 = cons([190, base, idx, 14, 0, 23], __th_24)
        __th_26 = cons([196, 0, base, idx, 0, 0], __th_25)
        __th_27 = cons([196, 15, base, idx, 0, 3], __th_26)
        __th_28 = cons([197, 8, base, idx, 0, 2], __th_27)
        __th_29 = cons([197, 7, base, idx, 0, 1], __th_28)
        return xav_gen_sib_for_base(base, tail(idxs), __th_29)

# Sweep all SIB indexed load/store opcodes (40..45, 187, 188, 190, 196, 197) across tricky bases and non-rsp indices.
def xav_gen_sib_all(bases: XaiIntList, idxs: XaiIntList, acc: list[Any]) -> list[Any]:
    if (bases is None):
        return acc
    else:
        return xav_gen_sib_all(tail(bases), idxs, xav_gen_sib_for_base(head(bases), idxs, acc))

# Generate register-immediate ALU/shift encoder tests across opcodes, registers, and immediates.
def xav_gen_aluri_ops(ops: XaiIntList, regs: XaiIntList, imms: XaiIntList, acc: list[Any]) -> list[Any]:
    if (ops is None):
        return acc
    else:
        return xav_gen_aluri_ops(tail(ops), regs, imms, xav_gen_aluri_regs(head(ops), regs, imms, acc))

# The integers lo, lo+1, ..., hi-1 in increasing order (operand sweeps for the encoder cross-check).
def xav_int_range(lo: int, hi: int, acc: XaiIntList) -> XaiIntList:
    if (lo >= hi):
        return reverse(acc)
    else:
        return xav_int_range(al_wrap((lo + 1)), hi, cons(lo, acc))

# Emit register-immediate tests for one ALU opcode across a list of target registers.
def xav_gen_aluri_regs(op: int, regs: XaiIntList, imms: XaiIntList, acc: list[Any]) -> list[Any]:
    if (regs is None):
        return acc
    else:
        return xav_gen_aluri_regs(op, tail(regs), imms, xav_gen_aluri_imms(op, head(regs), imms, acc))

# Emit register-immediate tests for one opcode/register pair over all immediate classes.
def xav_gen_aluri_imms(op: int, r: int, imms: XaiIntList, acc: list[Any]) -> list[Any]:
    if (imms is None):
        return acc
    else:
        return xav_gen_aluri_imms(op, r, tail(imms), cons([op, r, head(imms)], acc))

# Generate register-register encoder tests across a list of opcodes and register pairs.
def xav_gen_rr_ops(ops: XaiIntList, pairs: XaiIntPairList, acc: list[Any]) -> list[Any]:
    if (ops is None):
        return acc
    else:
        return xav_gen_rr_ops(tail(ops), pairs, xav_gen_rr_pairs(head(ops), pairs, acc))

# Emit one register-register opcode across low/high REX-boundary register pairs.
def xav_gen_rr_pairs(op: int, pairs: XaiIntPairList, acc: list[Any]) -> list[Any]:
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        return xav_gen_rr_pairs(op, tail(pairs), cons([op, head(p), tail(p)], acc))

# Generate SSE2/AVX2/32-bit memory-operand encoder tests across registers, bases, and displacements.
def xav_gen_sse_mem(op: int, xregs: XaiIntList, bases: XaiIntList, disps: XaiIntList, acc: list[Any]) -> list[Any]:
    if (xregs is None):
        return acc
    else:
        return xav_gen_sse_mem(op, tail(xregs), bases, disps, xav_gen_sse_mem_bases(op, head(xregs), bases, disps, acc))

# Sweep one SSE/AVX memory opcode for a fixed vector/GPR register across tricky base registers.
def xav_gen_sse_mem_bases(op: int, xr: int, bases: XaiIntList, disps: XaiIntList, acc: list[Any]) -> list[Any]:
    if (bases is None):
        return acc
    else:
        return xav_gen_sse_mem_bases(op, xr, tail(bases), disps, xav_gen_sse_mem_disps(op, xr, head(bases), disps, acc))

# Emit load or store memory-operand test instructions across displacements for one reg/base pair.
def xav_gen_sse_mem_disps(op: int, xr: int, base: int, disps: XaiIntList, acc: list[Any]) -> list[Any]:
    if (disps is None):
        return acc
    else:
        d = head(disps)
        ins = (
            [op, base, d, xr]
            if (al_num_eq(op, 96) or
                al_num_eq(op, 98) or
                al_num_eq(op, 107) or
                al_num_eq(op, 136) or
                al_num_eq(op, 115) or
                al_num_eq(op, 122) or
                al_num_eq(op, 128) or
                al_num_eq(op, 151))
            else [op, xr, base, d]
        )
        return xav_gen_sse_mem_disps(op, xr, base, tail(disps), cons(ins, acc))

# Emit k 1-byte push-rax instructions to step alignment offset before testing align16 padding.
def xav_push_rax_n(k: int, acc: list[Any]) -> list[Any]:
    if (k <= 0):
        return acc
    else:
        return xav_push_rax_n(al_wrap((k - 1)), cons([18, 0], acc))

# Loop over alignment shifts 1..15 to cover every multi-byte NOP length emitted by align16.
def xav_gen_align16_shifts_loop(k: int, acc: list[Any]) -> list[Any]:
    if (k > 15):
        return acc
    else:
        __th_1 = acc
        __th_2 = xav_push_rax_n(k, __th_1)
        __th_3 = cons([51], __th_2)
        return xav_gen_align16_shifts_loop(al_wrap((k + 1)), __th_3)

# Exercise all 15 16-byte alignment residues (testing all 7 NOP lengths 1..7 in xa-push-nops-raw!)
def xav_gen_align16_shifts(acc: list[Any]) -> list[Any]:
    return xav_gen_align16_shifts_loop(1, cons([51], acc))

# Exercise all 31 32-byte alignment residues of align32 (191), covering pads of 1..31 bytes.
def xav_gen_align32_shifts_loop(k: int, acc: list[Any]) -> list[Any]:
    if (k > 31):
        return acc
    else:
        __th_1 = acc
        __th_2 = xav_push_rax_n(k, __th_1)
        __th_3 = cons([191], __th_2)
        return xav_gen_align32_shifts_loop(al_wrap((k + 1)), __th_3)

# Exercise all 63 64-byte alignment residues of align64 (267), covering pads of 1..63 bytes.
def xav_gen_align64_shifts_loop(k: int, acc: list[Any]) -> list[Any]:
    if (k > 63):
        return acc
    else:
        __th_1 = acc
        __th_2 = xav_push_rax_n(k, __th_1)
        __th_3 = cons([267], __th_2)
        return xav_gen_align64_shifts_loop(al_wrap((k + 1)), __th_3)

# Cross product helpers for the R5 opcodes 140..150 and indexed-with-displacement forms:
# (xav-gen-cross op (list vals1 vals2 ...) acc) conses (op v1 v2 ...) for every combination.
# Extend every accumulated operand prefix tuple with each candidate value for Cartesian test generation.
def xav_cross_ext(prefixes: list[list[Any]], vals: list[Any], acc: list[list[Any]]) -> list[list[Any]]:
    if (prefixes is None):
        return acc
    else:
        return xav_cross_ext(tail(prefixes), vals, xav_cross_ext_vals(head(prefixes), vals, acc))

# Append each value in a domain list onto a single operand prefix tuple.
def xav_cross_ext_vals(p: list[Any], vals: list[Any], acc: list[list[Any]]) -> list[list[Any]]:
    if (vals is None):
        return acc
    else:
        return xav_cross_ext_vals(p, tail(vals), cons(cons(head(vals), p), acc))

# Build the full Cartesian product of operand value lists for exhaustive encoder matrix tests.
def xav_cross_loop(prefixes: list[list[Any]], lists: list[Any]) -> list[list[Any]]:
    if (lists is None):
        return prefixes
    else:
        return xav_cross_loop(xav_cross_ext(prefixes, head(lists), None), tail(lists))

# Prepend an opcode onto each generated operand tuple and push onto the IR accumulator.
def xav_cross_emit(op: int, tuples: list[list[Any]], acc: list[Any]) -> list[Any]:
    if (tuples is None):
        return acc
    else:
        return xav_cross_emit(op, tail(tuples), cons(cons(op, reverse(head(tuples))), acc))

# Emit instructions for the Cartesian product of operand lists under one opcode.
def xav_gen_cross(op: int, lists: list[Any], acc: list[Any]) -> list[Any]:
    return xav_cross_emit(op, xav_cross_loop([None], lists), acc)

# Sweep extended encodings over their register, displacement, and immediate boundaries.
def xav_gen_r5_ops(ccs: XaiStrList, a0: list[Any]) -> list[Any]:
    regs16 = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
    dst = [0, 15]
    tb = [0, 3, 4, 5, 8, 12, 13, 15]
    ti = [0, 1, 5, 12, 13, 15]
    ds = [0, 1, -1, 127, -128, 128, -129, 65536, -65536]
    ids = [0, -128, 127, 128, -129, 70000]
    vds = [0, 8, 127, 128, -128, -129, 4096]
    __th_1 = a0
    __th_2 = xav_gen_cross(140, [ccs, regs16], __th_1)
    __th_3 = xav_gen_cross(141, [regs16], __th_2)
    __th_4 = xav_gen_cross(142, [tb, ds, [-1, -2147483648, 0, 127, 2147483647]], __th_3)
    __th_5 = xav_gen_cross(143, [[0, 8, 15], tb, ds], __th_4)
    __th_6 = xav_gen_cross(245, [[0, 8, 15], tb, ds], __th_5)
    __th_7 = xav_gen_cross(144, [tb, ds, [0, 3, 4, 5, 8, 12, 15]], __th_6)
    __th_8 = xav_gen_cross(145, [[8, 16, 32], [0, 5, 8, 15], regs16], __th_7)
    __th_9 = xav_gen_cross(148, [dst, [0, 3, 4, 5, 12, 13], ti, [0, 1, 2, 3], ids], __th_8)
    __th_10 = xav_gen_cross(150, [[0, 8, 4096, 65496, 63424, 2147483647], [-1, -2147483648, 0, 2147483647, 7]], __th_9)
    __th_11 = xav_gen_cross(40, [dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], ids], __th_10)
    __th_12 = xav_gen_cross(41, [[0, 4, 5, 12, 13], [1, 5, 12, 15], dst, ids], __th_11)
    __th_13 = xav_gen_cross(42, [dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], ids], __th_12)
    __th_14 = xav_gen_cross(43, [[0, 4, 5, 12, 13], [1, 5, 12, 15], dst, ids], __th_13)
    __th_15 = xav_gen_cross(44, [dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], ids], __th_14)
    __th_16 = xav_gen_cross(45, [[0, 4, 5, 12, 13], [1, 5, 12, 15], dst, ids], __th_15)
    __th_17 = xav_gen_cross(187, [dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], ids], __th_16)
    __th_18 = xav_gen_cross(188, [[0, 4, 5, 12, 13], [1, 5, 12, 15], dst, ids], __th_17)
    __th_19 = xav_gen_cross(246, [dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], ids], __th_18)
    __th_20 = xav_gen_cross(247, [dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], ids], __th_19)
    __th_21 = xav_gen_cross(248, [[0, 4, 5, 12, 13], [1, 5, 12, 15], dst, ids], __th_20)
    __th_22 = xav_gen_cross(190, [[0, 4, 5, 12, 13], [1, 5, 12, 15], dst, ids, [23, 24, 25, 26, 27]], __th_21)
    __th_23 = xav_gen_cross(120, [dst, [0, 4, 5, 12, 13], [1, 5, 12, 15], ids], __th_22)
    __th_24 = xav_gen_cross(196, [[0, 7, 8, 15], [0, 4, 5, 12, 13], [1, 5, 12, 15], ids, [0, 1, 2, 3]], __th_23)
    __th_25 = xav_gen_cross(197, [[0, 7, 8, 15], [0, 4, 5, 12, 13], [1, 5, 12, 15], ids, [0, 1, 2, 3]], __th_24)
    __th_26 = xav_gen_cross(210, [[0, 7, 8, 15], [0, 4, 5, 8, 12, 13], [0, 1, 5, 8, 12, 13], vds, [0, 3], [0, 1, 2, 3]], __th_25)
    __th_27 = xav_gen_cross(211, [[0, 4, 5, 8, 12, 13], [0, 1, 5, 8, 12, 13], [0, 7, 8, 15], vds, [0, 3], [0, 1, 2, 3]], __th_26)
    __th_28 = xav_gen_sse_mem(151, [0, 7, 8, 12, 15], [0, 4, 5, 12, 13], [0, 16, -16, 256], __th_27)
    __th_29 = xav_gen_rr_ops([
        152,
        153,
        154,
        156,
        158,
        159,
        160,
        179,
        181,
        184,
        185,
        192,
        193,
        194,
        195,
        198,
        199,
        200,
        201,
        202,
        203,
        204,
        205,
        206,
        208,
        209,
        240,
        241,
        242
    ], [cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0)], __th_28)
    __th_30 = xav_gen_cross(239, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 1, 2, 3]], __th_29)
    __th_31 = xav_gen_cross(155, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 14, 27, 177, 255]], __th_30)
    __th_32 = xav_gen_cross(157, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 4, 8, 12, 16, 255]], __th_31)
    __th_33 = xav_gen_cross(161, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], __th_32)
    __th_34 = xav_gen_cross(162, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], __th_33)
    __th_35 = xav_gen_cross(163, [regs16, regs16], __th_34)
    __th_36 = xav_gen_rr_ops([164, 165, 166, 167, 168, 169, 170, 173], [cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0)], __th_35)
    __th_37 = xav_gen_sse_mem(171, [0, 7, 8, 12, 15], [0, 4, 5, 12, 13], [0, 16, -16, 256], __th_36)
    __th_38 = xav_gen_cross(172, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], __th_37)
    __th_39 = xav_gen_cross(174, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], __th_38)
    __th_40 = xav_gen_cross(175, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], __th_39)
    __th_41 = xav_gen_cross(176, [[0, 8, 15], [0, 7, 12], [0, 8, 15]], __th_40)
    __th_42 = xav_gen_cross(212, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], __th_41)
    __th_43 = xav_gen_cross(213, [[0, 7, 8, 15], [0, 7, 8, 15], [0, 7, 8, 15]], __th_42)
    __th_44 = xav_gen_rr_ops([214], [cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0), cons(9, 9)], __th_43)
    __th_45 = xav_gen_fpx_ops(__th_44)
    __th_46 = xav_gen_cross(177, [regs16], __th_45)
    return xav_gen_cross(178, [regs16], __th_46)

# Exercise both REX/VEX extension bits and each VEX.vvvv extension independently.
# local
def xav_gen_fpx_ops(acc: list[Any]) -> list[Any]:
    r = [0, 7, 8, 15]
    rr = [r, r]
    rrr = [r, r, r]
    __th_1 = acc
    __th_2 = xav_gen_cross(215, rrr, __th_1)
    __th_3 = xav_gen_cross(216, rrr, __th_2)
    __th_4 = xav_gen_cross(217, rr, __th_3)
    __th_5 = xav_gen_cross(218, rr, __th_4)
    __th_6 = xav_gen_cross(219, rr, __th_5)
    __th_7 = xav_gen_cross(220, [r, [0, 8, 15]], __th_6)
    __th_8 = xav_gen_cross(221, [r, r, [0, 136, 221, 255]], __th_7)
    __th_9 = xav_gen_cross(222, rr, __th_8)
    __th_10 = xav_gen_cross(223, [r, r, [0, 3, 7]], __th_9)
    __th_11 = xav_gen_cross(224, rr, __th_10)
    __th_12 = xav_gen_cross(225, rr, __th_11)
    __th_13 = xav_gen_cross(226, [r, r, [0]], __th_12)
    __th_14 = xav_gen_cross(235, [[0, 3, 7, 8, 11, 15]], __th_13)
    __th_15 = xav_gen_cross(236, [[0, 3, 7, 8, 11, 15]], __th_14)
    __th_16 = xav_gen_cross(238, [[0, 3, 6, 7, 8, 11, 15]], __th_15)
    __th_17 = xav_gen_cross(249, rrr, __th_16)
    __th_18 = xav_gen_cross(250, rrr, __th_17)
    __th_19 = xav_gen_cross(251, rrr, __th_18)
    __th_20 = xav_gen_cross(252, rrr, __th_19)
    __th_21 = xav_gen_cross(253, [r, r, [0, 1, 27, 30, 31, 32, 63, 255]], __th_20)
    __th_22 = xav_gen_cross(254, [r, r, [0, 1, 27, 30, 31, 32, 63, 255]], __th_21)
    __th_23 = xav_gen_cross(255, [r, r, [0, 177, 238, 255]], __th_22)
    __th_24 = xav_gen_cross(256, rr, __th_23)
    __th_25 = xav_gen_cross(257, [r, r, r, [0, 1]], __th_24)
    __th_26 = xav_gen_cross(258, [r, r, [0, 1]], __th_25)
    __th_27 = xav_gen_cross(259, rr, __th_26)
    __th_28 = xav_gen_cross(260, rr, __th_27)
    __th_29 = xav_gen_cross(262, [r, r, [0, 1, 2, 3, 8, 9, 10, 11]], __th_28)
    __th_30 = xav_gen_cross(264, rrr, __th_29)
    __th_31 = xav_gen_cross(265, [r, r, [0, 1, 7, 31, 63, 128, 255]], __th_30)
    __th_32 = xav_gen_cross(268, rrr, __th_31)
    __th_33 = xav_gen_cross(269, rrr, __th_32)
    __th_34 = xav_gen_cross(270, [r, r, r, [0, 1, 2, 14, 17, 30, 31]], __th_33)
    __th_35 = xav_gen_cross(271, [[0, 4, 5, 7, 8, 12, 13, 15], r], __th_34)
    __th_36 = xav_gen_cross(272, [[0, 4, 5, 7, 8, 12, 13, 15], r], __th_35)
    return append([[227], [228], [229], [230], [231], [232], [233], [234], [237], [243], [244]], __th_36)

# Build exhaustive executable IR covering all 172 executable opcodes in 0..179 (excluding data pseudos 46..50 and
# reserved 146, 147, 149) plus indexed-with-displacement forms (40..45, 120, 148).
def xav_build_enc_code_ir() -> list[Any]:
    ccs = ["e", "ne", "l", "le", "g", "ge", "b", "be", "a", "ae", "o", "no", "s", "ns"]
    tricky_bases = [0, 3, 4, 5, 8, 12, 13, 15]
    tricky_idxs = [0, 1, 5, 12, 13, 15]
    disps = [0, 1, -1, 127, -128, 128, -129, 65536, -65536]
    movri_imms = [
        0,
        1,
        -1,
        127,
        -128,
        128,
        2147483647,
        -2147483648,
        4294967295,
        -4294967296,
        1152921504606846975,
        -1152921504606846976,
        -9223372036854775808
    ]
    rr_pairs = [cons(0, 1), cons(3, 4), cons(5, 12), cons(8, 13), cons(14, 15), cons(15, 0)]
    x_pairs = [cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0)]
    xregs = [0, 7, 8, 12, 15]
    m_bases = [0, 4, 5, 12, 13]
    m_disps = [0, 16, -16, 256]
    a = xav_push_insts(None, 0(".Lstart"), 0("_start"))
    a_2 = xav_gen_rr_pairs(1, rr_pairs, a)
    a_3 = xav_gen_mov_mem_bases(tricky_bases, disps, a_2)
    a_4 = xav_gen_mov_ri_imms([0, 3, 4, 5, 8, 12, 13, 15], movri_imms, a_3)
    a_5 = xav_gen_jcc_all(5, ccs, ".Lfar", a_4)
    a_6 = xav_push_insts(a_5, 7(".Lfar"))
    a_7 = xav_push_insts(a_6, 9(".Lfar"))
    a_8 = xav_push_insts(a_7, 0(".Lsh_bwd"))
    a_9 = xav_gen_jcc_all(6, ccs, ".Lsh_fwd", a_8)
    a_10 = xav_push_insts(a_9, 8(".Lsh_fwd"))
    a_11 = xav_push_insts(a_10, 6("e", ".Lsh_bwd"))
    a_12 = xav_push_insts(a_11, 8(".Lsh_bwd"))
    a_13 = xav_push_insts(a_12, 0(".Lsh_fwd"))
    a_14 = xav_gen_aluri_ops([10, 11, 12, 31, 32, 33], [0, 4, 5, 8, 12, 15], [0, 1, -1, 127, -128, 128, -1000, 100000], a_13)
    a_15 = xav_gen_aluri_regs(13, [0, 1, 3, 4, 5, 7, 8, 12, 15], [0, 7, 127, 128, 65535, -1], a_14)
    a_16 = xav_push_insts(a_15, 15(0, ".Lfar"), 15(12, ".Lfar"), 15(15, ".Lstart"))
    a_17 = xav_push_insts(a_16, 16(0, ".Lfar"), 16(13, ".Lfar"), 16(15, ".Lstart"))
    a_18 = xav_push_insts(a_17, 17(".Lfar", 0), 17(".Lfar", 12), 17(".Lstart", 15))
    a_19 = xav_push_insts(a_18, 180(0, ".Lfar"), 180(7, ".Lfar"), 180(8, ".Lfar"), 180(15, ".Lstart"))
    a_20 = xav_push_insts(a_19, 18(0), 18(5), 18(8), 18(15))
    a_21 = xav_push_insts(a_20, 19(15), 19(8), 19(5), 19(0))
    a_22 = xav_push_insts(a_21, 20(0), 20(7), 20(-128), 20(127), 20(128), 20(100000), 20(-100000))
    a_23 = xav_gen_rr_ops([22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 263], rr_pairs, a_22)
    a_24 = xav_gen_aluri_ops([34, 35, 36], [0, 1, 8, 12, 15], [1, 3, 7, 31, 63], a_23)
    a_25 = xav_push_insts(a_24, 57(0), 57(12), 58(1), 58(15), 67(8), 67(13))
    a_26 = xav_push_insts(a_25, 38(0, 0, 0), 38(15, 4, 0), 38(8, 5, 0), 38(12, 12, 16), 38(13, 13, 128))
    a_27 = xav_push_insts(a_26, 39(0, 0, 0), 39(4, 0, 4), 39(5, 0, 7), 39(12, 16, 12), 39(13, 128, 15))
    a_28 = xav_gen_sib_all([0, 4, 5, 12, 13], tricky_idxs, a_27)
    a_29 = xav_gen_align16_shifts(a_28)
    a_30 = xav_gen_align32_shifts_loop(1, cons([191], a_29))
    a_31 = xav_gen_align64_shifts_loop(1, cons([267], a_30))
    a_32 = xav_push_insts(a_31, 52(), 53(), 54(), 55())
    a_33 = xav_gen_rr_pairs(56, rr_pairs, a_32)
    a_34 = xav_push_insts(a_33, 59(0), 59(11), 59(15), 60(2), 60(11), 60(12))
    a_35 = xav_push_insts(
        a_34,
        61(0),
        61(12),
        62(3),
        62(15),
        63(1),
        63(13),
        64(2),
        64(14),
        65(6),
        65(11),
        66(7),
        66(15),
        238(6),
        238(11)
    )
    a_36 = xav_push_insts(a_35, 68(), 75())
    a_37 = xav_gen_rr_ops([69, 78, 139, 189], rr_pairs, a_36)
    a_38 = xav_push_insts(a_37, 70(0, 0), 70(9, 224), 70(15, 65496), 71(0, 0), 71(216, 9), 71(65496, 15))
    a_39 = xav_push_insts(
        a_38,
        72(3, 0, 0),
        72(4, 8, 12),
        72(13, 0, 15),
        73(0, 0, 1),
        73(12, 16, 14),
        73(5, 0, 9),
        74(3, 0, 2),
        74(12, 128, 15),
        74(13, 0, 8)
    )
    a_40 = xav_gen_cmov_all(ccs, a_39)
    a_41 = xav_push_insts(a_40, 77(0, 3, 8), 77(8, 15, -128), 77(12, 13, 100000))
    a_42 = xav_gen_rr_ops([79, 80, 84, 92, 93], x_pairs, a_41)
    a_43 = xav_gen_sse_mem(81, xregs, m_bases, m_disps, a_42)
    a_44 = xav_gen_rr_ops([82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102], x_pairs, a_43)
    a_45 = xav_gen_sse_mem(95, xregs, m_bases, m_disps, a_44)
    a_46 = xav_gen_sse_mem(96, xregs, m_bases, m_disps, a_45)
    a_47 = xav_gen_sse_mem(97, xregs, m_bases, m_disps, a_46)
    a_48 = xav_gen_sse_mem(98, xregs, m_bases, m_disps, a_47)
    a_49 = xav_push_insts(a_48, 103(), 104(), 105())
    a_50 = xav_gen_sse_mem(106, xregs, m_bases, m_disps, a_49)
    a_51 = xav_gen_sse_mem(107, xregs, m_bases, m_disps, a_50)
    a_52 = xav_push_insts(a_51, 108(0, 7, 8), 108(8, 12, 15), 108(15, 0, 12))
    a_53 = xav_push_insts(a_52, 109(0, 7, 8), 109(12, 15, 0), 109(8, 8, 15))
    a_54 = xav_push_insts(a_53, 110(0, 7, 8), 110(8, 12, 15), 110(15, 8, 0), 110(15, 8, 12, 0))
    a_55 = xav_gen_sse_mem(111, xregs, m_bases, m_disps, a_54)
    a_56 = xav_push_insts(a_55, 112(0, 7, 0), 112(0, 7, 1), 112(8, 15, 0), 112(15, 12, 1))
    a_57 = xav_push_insts(a_56, 113(0, 0, 0), 113(8, 12, 15), 113(15, 15, 15))
    a_58 = xav_gen_sse_mem(114, xregs, m_bases, m_disps, a_57)
    a_59 = xav_gen_sse_mem(115, xregs, m_bases, m_disps, a_58)
    a_60 = xav_gen_rr_ops([116, 117, 118, 119, 132, 133], x_pairs, a_59)
    a_61 = xav_push_insts(a_60, 132(4, 0), 132(5, 8), 132(13, 15))
    a_62 = xav_push_insts(a_61, 120(0, 0, 1), 120(15, 4, 5), 120(8, 5, 12), 120(12, 12, 13), 120(14, 13, 15))
    a_63 = xav_gen_sse_mem(121, xregs, m_bases, m_disps, a_62)
    a_64 = xav_gen_sse_mem(134, xregs, m_bases, m_disps, a_63)
    a_65 = xav_gen_sse_mem(135, xregs, m_bases, m_disps, a_64)
    a_66 = xav_gen_sse_mem(261, xregs, m_bases, m_disps, a_65)
    a_67 = xav_gen_sse_mem(136, xregs, m_bases, m_disps, a_66)
    a_68 = xav_gen_aluri_ops([137], [0, 1, 3, 8, 12, 15], [0, 1, 7, 13, 16, 31], a_67)
    a_69 = xav_gen_aluri_ops([266], [0, 1, 3, 8, 12, 15], [-128, -1, 0, 1, 127, 1000, -1000], a_68)
    a_70 = xav_gen_aluri_ops([183], xav_int_range(0, 16, None), xav_int_range(1, 64, None), a_69)
    a_71 = xav_push_insts(a_70, 186(0), 186(1), 186(2))
    a_72 = xav_push_insts(a_71, 138(0), 138(1), 138(3), 138(7), 138(8), 138(12), 138(15))
    a_73 = xav_push_insts(
        a_72,
        207(0),
        207(1),
        207(3),
        207(4),
        207(5),
        207(7),
        207(8),
        207(12),
        207(13),
        207(15)
    )
    a_74 = xav_gen_sse_mem(122, xregs, m_bases, m_disps, a_73)
    a_75 = xav_push_insts(a_74, 123(0, 7, 8), 123(8, 12, 15), 123(15, 0, 12))
    a_76 = xav_push_insts(a_75, 124(0, 7, 8), 124(12, 15, 0), 124(8, 8, 15))
    a_77 = xav_push_insts(a_76, 125(0, 7, 8), 125(8, 12, 15), 125(15, 8, 0), 125(0, 15, 8, 0))
    a_78 = xav_gen_sse_mem(126, xregs, m_bases, m_disps, a_77)
    a_79 = xav_gen_sse_mem(127, xregs, m_bases, m_disps, a_78)
    a_80 = xav_gen_sse_mem(128, xregs, m_bases, m_disps, a_79)
    a_81 = xav_push_insts(a_80, 129(0, 7, 8), 129(8, 12, 15), 129(15, 0, 12))
    a_82 = xav_push_insts(a_81, 130(0, 7, 8), 130(12, 15, 0), 130(8, 8, 15))
    a_83 = xav_push_insts(a_82, 131(0, 7, 8), 131(8, 12, 15), 131(15, 8, 0))
    a_84 = xav_gen_r5_ops(ccs, a_83)
    a_85 = xav_push_insts(a_84, 21(), 0(".Lfar"))
    return reverse(a_85)

# Build IR for xa-check-enc-sizes covering all 177 active opcodes in 0..179 (adds data pseudos 46..50).
def xav_build_enc_all114_ir() -> list[Any]:
    tail_2: list[Any] = [[50], [46, 123456789], [47, "_start"], [48, "hello_alien"], [49, 13], [50], [51]]
    return xav_append_fast(xav_build_enc_code_ir(), tail_2)

# Skip one horizontal whitespace run without constructing a list of individual bytes.
# local
def xav_skip_hws(s: str, i: int, n: int) -> int:
    if ((i < n) and
        al_truthy((lambda b: (al_bool(al_num_eq(b, 32)) or al_bool(al_num_eq(b, 9))))(al_at(s, i)))):
        return xav_skip_hws(s, al_wrap((i + 1)), n)
    else:
        return i

# Preserve existing single spaces and slice only at tabs or runs that actually need normalizing.
# local
def xav_collapse_ws_loop(s: str, i: int, n: int, start: int, acc: XaiStrList) -> str:
    if (i >= n):
        if (acc is None):
            return s
        else:
            return bytes_concat(reverse(cons(al_sub(s, start, n), acc)))
    else:
        b = al_at(s, i)
        if (al_num_eq(b, 32) or al_num_eq(b, 9)):
            end = xav_skip_hws(s, al_wrap((i + 1)), n)
            if (al_num_eq(b, 32) and al_num_eq(end, al_wrap((i + 1)))):
                return xav_collapse_ws_loop(s, end, n, start, acc)
            else:
                return xav_collapse_ws_loop(s, end, n, end, cons(" ", cons(al_sub(s, start, i), acc)))
        else:
            return xav_collapse_ws_loop(s, al_wrap((i + 1)), n, start, acc)

# Trim and normalize horizontal whitespace without changing instruction boundaries or operands.
def xav_collapse_ws(s: str) -> str:
    t1 = xav_trim(s)
    return xav_collapse_ws_loop(t1, 0, al_len(t1), 0, None)

# Truncate a disassembly line at the first occurrence of a delimiter byte (e.g. '#' or '<').
def xav_strip_from_char(s: str, ch_byte: int) -> str:
    p = bytes_find_byte(s, 0, ch_byte)
    if (p < 0):
        return s
    else:
        return al_sub(s, 0, p)

# Extract the resolved hex target address from an objdump '# <hex>' RIP-relative comment.
def xav_extract_comment_addr(raw: str):
    h = bytes_find_byte(raw, 0, 35)
    if (h < 0):
        return None
    else:
        after = xav_trim(al_sub(raw, al_wrap((h + 1)), al_len(raw)))
        sp = bytes_find_byte(after, 0, 32)
        tok = (after if (sp < 0) else al_sub(after, 0, sp))
        return xav_parse_hex(tok)

# Strip objdump comments, symbol tags, extra whitespace, and redundant bare 'rex ' prefixes.
def xav_pre_clean_disasm(raw: str) -> str:
    s0 = xav_strip_from_char(raw, 35)
    s1 = xav_strip_from_char(s0, 60)
    s2 = xav_collapse_ws(s1)
    if al_truthy(xav_str_starts_with_p(s2, "rex ")):
        return al_sub(s2, 4, al_len(s2))
    else:
        return s2

# Replace [rip+...] / [rip-...] with exact resolved target index TGT#<idx> or offset OFF#<off>!
def xav_norm_rip_expr(s: str, rip_tgt, a2i: XaiIntIntMap, base_addr):
    p0 = string_find(s, "[rip+", 0)
    p = (p0 if (p0 >= 0) else string_find(s, "[rip-", 0))
    if (p < 0):
        return (True, s, None)
    else:
        rb = bytes_find_byte(s, p, 93)
        if (rb < 0):
            return (None, s, "malformed [rip...] operand")
        elif (rip_tgt is None):
            return (None, s, ("missing resolved target address for RIP-relative insn: " + s))
        else:
            rep = (
                ("[rip->TGT#" + str(a2i.get(rip_tgt)) + "]")
                if (rip_tgt in a2i)
                else ("[rip->OFF#" + str((rip_tgt - base_addr)) + "]")
            )
            return (True, (al_sub(s, 0, p) + rep + al_sub(s, al_wrap((rb + 1)), al_len(s))), None)

# Canonicalize 32-bit GPR names to 64-bit names when comparing zero-extending mov-u32 encodings.
def xav_reg32_to_64(r: str) -> str:
    if al_equal(r, "eax"):
        return "rax"
    elif al_equal(r, "ecx"):
        return "rcx"
    elif al_equal(r, "edx"):
        return "rdx"
    elif al_equal(r, "ebx"):
        return "rbx"
    elif al_equal(r, "esp"):
        return "rsp"
    elif al_equal(r, "ebp"):
        return "rbp"
    elif al_equal(r, "esi"):
        return "rsi"
    elif al_equal(r, "edi"):
        return "rdi"
    elif al_equal(r, "r8d"):
        return "r8"
    elif al_equal(r, "r9d"):
        return "r9"
    elif al_equal(r, "r10d"):
        return "r10"
    elif al_equal(r, "r11d"):
        return "r11"
    elif al_equal(r, "r12d"):
        return "r12"
    elif al_equal(r, "r13d"):
        return "r13"
    elif al_equal(r, "r14d"):
        return "r14"
    elif al_equal(r, "r15d"):
        return "r15"
    else:
        return r

# Canonicalize 8-bit GPR names to 64-bit names when comparing short test-imm7 encodings.
def xav_reg8_to_64(r: str) -> str:
    if al_equal(r, "al"):
        return "rax"
    elif al_equal(r, "cl"):
        return "rcx"
    elif al_equal(r, "dl"):
        return "rdx"
    elif al_equal(r, "bl"):
        return "rbx"
    elif al_equal(r, "spl"):
        return "rsp"
    elif al_equal(r, "bpl"):
        return "rbp"
    elif al_equal(r, "sil"):
        return "rsi"
    elif al_equal(r, "dil"):
        return "rdi"
    elif al_equal(r, "r8b"):
        return "r8"
    elif al_equal(r, "r9b"):
        return "r9"
    elif al_equal(r, "r10b"):
        return "r10"
    elif al_equal(r, "r11b"):
        return "r11"
    elif al_equal(r, "r12b"):
        return "r12"
    elif al_equal(r, "r13b"):
        return "r13"
    elif al_equal(r, "r14b"):
        return "r14"
    elif al_equal(r, "r15b"):
        return "r15"
    else:
        return r

# Return true if a disassembled mnemonic is an x86-64 direct jump, call, or conditional branch.
def xav_is_branch_mnem_p(m: str) -> bool:
    return (
        al_equal(m, "jmp") or
        (
            al_equal(m, "call") or
            (
                al_equal(m, "je") or
                (
                    al_equal(m, "jne") or
                    (
                        al_equal(m, "jl") or
                        (
                            al_equal(m, "jle") or
                            (
                                al_equal(m, "jg") or
                                (
                                    al_equal(m, "jge") or
                                    (
                                        al_equal(m, "jb") or
                                        (
                                            al_equal(m, "jbe") or
                                            (
                                                al_equal(m, "ja") or
                                                (
                                                    al_equal(m, "jae") or
                                                    (al_equal(m, "jo") or (al_equal(m, "jno") or (al_equal(m, "js") or al_equal(m, "jns"))))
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

# Tight NOP filter: match ONLY genuine NOP encodings (never arbitrary "data16 ..." instructions!)
def xav_is_nop_line_p(s: str) -> bool:
    return (
        True
        if al_equal(s, "nop")
        else al_or(
            xav_str_starts_with_p(s, "nop "),
            lambda: al_or(
                xav_str_starts_with_p(s, "cs nop"),
                lambda: al_or(
                    xav_str_starts_with_p(s, "data16 cs nop"),
                    lambda: al_or(
                        xav_str_starts_with_p(s, "data16 nop"),
                        lambda: (al_equal(s, "data16 xchg ax,ax") or al_equal(s, "xchg ax,ax"))
                    )
                )
            )
        )
    )

# Canonicalize one objdump Intel-syntax instruction, resolving exact branch and RIP targets to indices.
def xav_norm_disasm_insn(raw: str, a2i: XaiIntIntMap, base_addr):
    rip_tgt = xav_extract_comment_addr(raw)
    s3 = xav_pre_clean_disasm(raw)
    s4 = (
        ("mov " + al_sub(s3, 7, al_len(s3)))
        if al_truthy(xav_str_starts_with_p(s3, "movabs "))
        else s3
    )
    ok_r, s5, err_r = xav_norm_rip_expr(s4, rip_tgt, a2i, base_addr)
    if (ok_r is None):
        return (None, s5, err_r)
    else:
        sp = bytes_find_byte(s5, 0, 32)
        if (sp < 0):
            return (True, s5, None)
        else:
            mnem = al_sub(s5, 0, sp)
            ops = al_sub(s5, al_wrap((sp + 1)), al_len(s5))
            cm = bytes_find_byte(ops, 0, 44)
            if (al_truthy(xav_is_branch_mnem_p(mnem)) and
                al_truthy(xav_all_hex_p((al_sub(ops, 2, al_len(ops)) if al_truthy(xav_str_starts_with_p(ops, "0x")) else ops)))):
                btgt = xav_parse_hex(ops)
                if ((not (btgt is None)) and (btgt in a2i)):
                    return (True, (mnem + " TGT#" + str(a2i.get(btgt))), None)
                else:
                    return (None, s5, ("branch/call target address " + ops + " does not land on an instruction boundary"))
            elif ((al_equal(mnem, "shl") or
                    al_equal(mnem, "shr") or
                    al_equal(mnem, "sar") or
                    al_equal(mnem, "ror")) and
                al_truthy(xav_str_ends_with_p(ops, ",1"))):
                return (True, (mnem + " " + al_sub(ops, 0, al_wrap((al_len(ops) - 2))) + ",0x1"), None)
            elif (al_equal(mnem, "mov") and (cm > 0)):
                lhs = al_sub(ops, 0, cm)
                rhs = al_sub(ops, al_wrap((cm + 1)), al_len(ops))
                if (al_truthy(xav_str_starts_with_p(rhs, "0x")) and (al_len(rhs) <= 10)):
                    return (True, ("mov " + xav_reg32_to_64(lhs) + "," + rhs), None)
                else:
                    return (True, s5, None)
            elif (al_equal(mnem, "test") and (cm > 0)):
                lhs = al_sub(ops, 0, cm)
                rhs = al_sub(ops, al_wrap((cm + 1)), al_len(ops))
                if al_truthy(xav_str_starts_with_p(rhs, "0x")):
                    v = xav_parse_hex(rhs)
                    if ((not (v is None)) and (v >= 0) and (v <= 127)):
                        return (True, ("test " + xav_reg8_to_64(lhs) + "," + rhs), None)
                    else:
                        return (True, s5, None)
                else:
                    return (True, s5, None)
            else:
                return (True, s5, None)

# Pass 1: collect (addr . body) for non-NOP insns, build addr->next-real-idx map, reject "(bad)"!
def xav_parse_objdump_p1(lines: XaiStrList, cur_idx: int, base_addr, a2i: XaiIntIntMap, acc: list[tuple[int, str]]):
    if (lines is None):
        return (True, reverse(acc), a2i, base_addr, None)
    else:
        ln = head(lines)
        tab = bytes_find_byte(ln, 0, 9)
        if (tab < 0):
            return xav_parse_objdump_p1(tail(lines), cur_idx, base_addr, a2i, acc)
        else:
            pfx = xav_trim(al_sub(ln, 0, tab))
            plen = al_len(pfx)
            if (al_num_eq(plen, 0) or (not al_num_eq(al_at(pfx, al_wrap((plen - 1))), 58))):
                return xav_parse_objdump_p1(tail(lines), cur_idx, base_addr, a2i, acc)
            else:
                addr = xav_parse_hex(al_sub(pfx, 0, al_wrap((plen - 1))))
                body = xav_trim(al_sub(ln, al_wrap((tab + 1)), al_len(ln)))
                if ((addr is None) or al_num_eq(al_len(body), 0)):
                    return xav_parse_objdump_p1(tail(lines), cur_idx, base_addr, a2i, acc)
                elif al_truthy(xav_str_contains_p(body, "(bad)")):
                    return (None, None, a2i, base_addr, ("illegal/bad x86-64 encoding at " + pfx + " " + body))
                else:
                    base2 = (addr if (base_addr is None) else base_addr)
                    a2i2 = map_put(a2i, addr, cur_idx)
                    clean = xav_pre_clean_disasm(body)
                    if al_truthy(xav_is_nop_line_p(clean)):
                        return xav_parse_objdump_p1(tail(lines), cur_idx, base2, a2i2, acc)
                    else:
                        return xav_parse_objdump_p1(tail(lines), al_wrap((cur_idx + 1)), base2, a2i2, cons(cons(addr, body), acc))

# Pass 2: normalize every instruction resolving exact branch & RIP target indices!
def xav_parse_objdump_p2(raw_list: list[tuple[int, str]], a2i: XaiIntIntMap, base_addr, acc: XaiStrList):
    if (raw_list is None):
        return (True, reverse(acc), None)
    else:
        body = tail(head(raw_list))
        ok, norm, err = xav_norm_disasm_insn(body, a2i, base_addr)
        if (ok is None):
            return (None, None, err)
        else:
            return xav_parse_objdump_p2(tail(raw_list), a2i, base_addr, cons(norm, acc))

# Parse objdump output into normalized instruction list with exact branch/RIP target verification!
# Returns (values ok-p norm-insts err-msg)
def xav_parse_objdump(lines: XaiStrList):
    ok1, raw_list, a2i, base_addr, err1 = xav_parse_objdump_p1(lines, 0, None, {}, None)
    if (ok1 is None):
        return (None, None, err1)
    else:
        return xav_parse_objdump_p2(raw_list, a2i, base_addr, None)

# Compare normalized direct-ELF64 and GNU-as disassembly streams 1-to-1 and report the first divergence.
def xav_cmp_disasm_loop(xs: XaiStrList, ys: XaiStrList, idx: int):
    if ((xs is None) and (ys is None)):
        return (True, idx, None)
    elif ((xs is None) or (ys is None)):
        return (None, idx, ("instruction count mismatch at #" + str(idx) + " (ELF=" + ("<EOF>" if (xs is None) else head(xs)) + ", GAS=" + ("<EOF>" if (ys is None) else head(ys)) + ")"))
    elif (not al_equal(head(xs), head(ys))):
        return (None, idx, ("disassembly mismatch at #" + str(idx) + ": ELF='" + head(xs) + "' vs GAS='" + head(ys) + "'"))
    else:
        return xav_cmp_disasm_loop(tail(xs), tail(ys), al_wrap((idx + 1)))

# Disassemble an ELF64 binary (handles sectionless Alien ELF64 via PT_LOAD[0] p_filesz!)
# !caps: (!fs-ro !exec)
def xav_disasm_elf(objdump: str, elf_path: str):
    return xav_bind_ok(
        xav_fail3,
        (ok1(out1)(
            xav_run_cmd([objdump, "-d", "-M", "intel", "--no-show-raw-insn", elf_path], "objdump ELF"),
            out1
        ))((pok1(ins1, err1))(xav_parse_objdump(xav_split_lines(out1)))),
        (
            (True, ins1, None)
            if (not (ins1 is None))
            else (
                lambda raw:
                    (
                        lambda rlen:
                            (
                                (None, None, "ELF binary smaller than 192 bytes")
                                if (rlen < 192)
                                else (
                                    lambda entry:
                                        (
                                            lambda code_off:
                                                (
                                                    lambda code_end:
                                                        (
                                                            (None, None, ("invalid ELF entry/PT_LOAD[0] code-off=" + str(code_off) + " filesz=" + str(code_end)))
                                                            if ((code_off < 176) or
                                                                (not al_num_eq((code_off & 31), 0)) or
                                                                (code_end < code_off) or
                                                                (code_end > rlen))
                                                            else xav_bind_ok(
                                                                xav_fail3,
                                                                (ok2(out2)(
                                                                    xav_run_cmd(
                                                                        [
                                                                            objdump,
                                                                            "-D",
                                                                            "-b",
                                                                            "binary",
                                                                            "-m",
                                                                            "i386:x86-64",
                                                                            "-M",
                                                                            "intel",
                                                                            "--no-show-raw-insn",
                                                                            ("--start-address=" + str(code_off)),
                                                                            ("--stop-address=" + str(code_end)),
                                                                            elf_path
                                                                        ],
                                                                        "objdump binary ELF"
                                                                    ),
                                                                    out2
                                                                ))(),
                                                                xav_parse_objdump(xav_split_lines(out2))
                                                            )
                                                        )
                                                )(bytes_u64_at(raw, 96))
                                        )((entry - 4194304))
                                )(bytes_u64_at(raw, 24))
                            )
                    )(al_len(raw))
            )(read_file(elf_path))
        )
    )

# Full Part B encoder cross-checker
# Returns (values ok-p summary-msg)
# Fallback encoder gate returning (values ok msg skip-line) without stdout I/O so workers never interleave output.
# !caps: (!fs !exec)
def xav_run_check_sizes_only_quiet(comp: str, td: str):
    p_all = xav_path_join(td, "enc_all114.ir")
    skip_msg = "[SKIP] encoder ELF64-vs-objdump (and GAS) cross-check: objdump not found"
    write_file(p_all, xav_fmt_ir_loop(xav_build_enc_all114_ir(), None))
    ok_sz, out_sz = xav_run_cmd([comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", p_all], "xa-check-enc-sizes")
    if (ok_sz is None):
        return (None, out_sz, skip_msg)
    else:
        s_sz = xav_trim(out_sz)
        if (not al_truthy(xav_str_contains_p(s_sz, "OK:"))):
            return (None, ("xa-check-enc-sizes did not report OK:<N>: " + s_sz), skip_msg)
        else:
            return (True, ("sizes=" + s_sz + " elf_vs_gas=SKIPPED(objdump not found)"), skip_msg)

# Compare exact bytes at a fixed ELF offset without depending on a host disassembler.
# local
def xav_enc_hex_at_p(raw: str, off: int, hex: str, i: int) -> bool:
    return (
        True
        if al_num_eq(i, al_len(hex))
        else (
            lambda want:
                (
                    xav_enc_hex_at_p(raw, al_wrap((off + 1)), hex, al_wrap((i + 2)))
                    if al_num_eq(al_at(raw, off), want)
                    else None
                )
        )(al_wrap((al_wrap((xav_hex_val(al_at(hex, i)) << 4)) + xav_hex_val(al_at(hex, al_wrap((i + 1)))))))
    )

# Pin the compact encodings, including the rel8 cutoffs and the label that blocks TC-store reuse.
# local
# !caps: (!fs !exec)
def xav_check_compact_encoding(comp: str, td: str) -> tuple[bool, str]:
    path = xav_path_join(td, "enc_compact.elf")
    args = ("(((0 \"_start\") (10 0 127) (10 0 128) (34 13 1) (163 0 0) (150 224 0) (0 42) (150 224 0) " + "(7 1) (49 127) (0 1) (5 \"e\" 2) (49 128) (0 2) (49 126) (7 2) " + "(0 3) (49 127) (5 \"ne\" 3) (21)) ((46 1)) 0)")
    ok, msg = xav_run_cmd(
    [comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
    "compact x86 encoder fixture"
)
    if (ok is None):
        return (None, msg)
    else:
        raw = read_file(path)
        if ((al_len(raw) >= 754) and
            al_num_eq(bytes_u64_at(raw, 24), 4194496) and
            al_num_eq(bytes_u64_at(raw, 96), 754) and
            al_truthy(xav_enc_hex_at_p(raw, 176, "00000000000000000000000000000000", 0)) and
            al_truthy(xav_enc_hex_at_p(raw, 192, ("4883f87f483d8000000049d1e531c0" + "6548890425e0000000" + "6548c70425e000000000000000eb7f"), 0)) and
            al_truthy(xav_enc_hex_at_p(raw, 358, "0f8480000000", 0)) and
            al_truthy(xav_enc_hex_at_p(raw, 618, "eb80", 0)) and
            al_truthy(xav_enc_hex_at_p(raw, 747, "0f857bffffffc3", 0))):
            return (True, "compact_bytes=OK")
        else:
            return (None, "compact x86 encoding fixture: text bytes or rel8 cutoffs differ")

# Part B encoder cross-checker returning (values ok msg skip-line) for race-free worker execution.
# local
# !caps: (!fs !exec !try)
def xav_run_check_enc_vs_gas_quiet(comp: str, td: str):
    objdump = xav_resolve_tool("objdump")
    gas = xav_resolve_tool("as")
    if (objdump is None):
        return xav_run_check_sizes_only_quiet(comp, td)
    else:
        ir114 = xav_build_enc_all114_ir()
        ircode = xav_build_enc_code_ir()
        p_all = xav_path_join(td, "enc_all114.ir")
        p_code = xav_path_join(td, "enc_code.ir")
        p_elf = xav_path_join(td, "enc_direct.elf")
        p_gas = xav_path_join(td, "enc_gas.s")
        p_obj = xav_path_join(td, "enc_gas.o")
        write_file(p_all, xav_fmt_ir_loop(ir114, None))
        write_file(p_code, xav_fmt_ir_loop(ircode, None))
        ok_sz, out_sz = xav_run_cmd([comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", p_all], "xa-check-enc-sizes")
        if (ok_sz is None):
            return (None, out_sz, None)
        else:
            s_sz = xav_trim(out_sz)
            if (not al_truthy(xav_str_contains_p(s_sz, "OK:"))):
                return (None, ("xa-check-enc-sizes did not report OK:<N>: " + s_sz), None)
            else:
                ok_elf, out_elf = xav_run_cmd(
    [comp, "--call", "xa-assemble-raw-ir-elf", "--aln-file-arg", p_code, "--out-elf", p_elf],
    "xa-assemble-raw-ir-elf"
)
                if (ok_elf is None):
                    return (None, out_elf, None)
                else:
                    ok_de, elf_ins, err_de = xav_disasm_elf(objdump, p_elf)
                    if (ok_de is None):
                        return (None, err_de, None)
                    else:
                        n_elf = xav_list_len(elf_ins)
                        if al_num_eq(n_elf, 0):
                            return (None, "ELF disassembly produced 0 instructions", None)
                        elif (gas is None):
                            return (True, ("sizes=" + s_sz + " elf_insns=" + str(n_elf) + " elf_vs_gas=SKIPPED(as not found)"), "[SKIP] encoder ELF64-vs-GAS cross-check: as not found")
                        else:
                            ok_g, out_g = xav_run_cmd(
    [comp, "--call", "xa-emit-raw-ir-gas-to", "--aln-file-arg", p_code, "--arg", p_gas],
    "xa-emit-raw-ir-gas-to"
)
                            if (ok_g is None):
                                return (None, out_g, None)
                            else:
                                ok_as, out_as = xav_run_cmd([gas, "--64", p_gas, "-o", p_obj], "gnu-as")
                                if (ok_as is None):
                                    return (None, out_as, None)
                                else:
                                    ok_dg, out_dg = xav_run_cmd([objdump, "-d", "-M", "intel", "--no-show-raw-insn", p_obj], "objdump GAS .o")
                                    if (ok_dg is None):
                                        return (None, out_dg, None)
                                    else:
                                        pok_g, gas_ins, err_g = xav_parse_objdump(xav_split_lines(out_dg))
                                        if (pok_g is None):
                                            return (None, err_g, None)
                                        else:
                                            ok_cmp, cnt, cerr = xav_cmp_disasm_loop(elf_ins, gas_ins, 0)
                                            if (ok_cmp is None):
                                                return (None, cerr, None)
                                            else:
                                                return (True, ("sizes=" + s_sz + " elf_vs_gas=" + str(cnt) + "/" + str(cnt) + " exact_match=100%"), None)

# Pin every W13-D opcode against independently assembled bytes, including reversed F16C narrow ModRM operands.
# local
# !caps: (!fs !exec)
def xav_check_fpx_encoding(comp: str, td: str) -> tuple[bool, str]:
    path = xav_path_join(td, "enc_fpx.elf")
    args = ("(((0 \"_start\") (215 15 8 12) (216 0 15 8) (217 15 8) (218 0 15) (219 8 0) (220 15 8) " + "(221 8 15 136) (222 12 0) (223 15 8 3) (224 0 8) (225 15 8) (226 15 0 0) " + "(110 15 8 12 0) (125 0 15 8 0) (21)) ((46 1)) 0)")
    hex = ("c442b9bdfcc4c201bdc066450ff5f866410f60c766440f68c066410f71e708" + "450fc6c78866440f6be0450fc2f80366410fdfc0c4427913f8c4c3791dc700c442b9b8fcc4c201b8c0c3")
    ok, msg = xav_run_cmd(
    [comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
    "numeric SIMD x86 encoder fixture"
)
    if (ok is None):
        return (None, msg)
    else:
        raw = read_file(path)
        if ((al_len(raw) >= 255) and al_truthy(xav_enc_hex_at_p(raw, 192, hex, 0))):
            return (True, "fpx_bytes=OK")
        else:
            return (None, "numeric SIMD x86 fixture: text bytes differ")

# Pin every 256-bit AVX/AVX2 integer/compare/movemask & VEX.128 vmovq opcode 249..260, 268..272 against exact VEX bytes.
# local
# !caps: (!fs !exec)
def xav_check_avx2_int_encoding(comp: str, td: str) -> tuple[bool, str]:
    path = xav_path_join(td, "enc_avx2_int.elf")
    args = ("(((0 \"_start\") (249 15 8 12) (250 0 15 8) (251 8 15 0) (252 15 0 8) " + "(253 15 8 30) (254 0 15 32) (255 8 15 177) (256 15 8) " + "(257 15 8 7 1) (258 8 15 1) (259 15 8) (260 8 15) " + "(268 15 8 12) (269 0 15 8) (270 10 4 10 1) (271 13 10) (272 13 10) (21)) ((46 1)) 0)")
    hex = ("c4413dfbfcc4c105dbc0c46105f4c0c4417d6cf8c4c10573d01ec4c17d73f720" + "c4417d70c7b1c4427d59f8c4633d38ff01c4437d39f801c441f96ef8c441f97ef8" + "c4413d64fcc4c10566c0c4415dc2d201c4417c50eac4417d50eac3")
    ok, msg = xav_run_cmd(
    [comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
    "AVX2 integer x86 encoder fixture"
)
    if (ok is None):
        return (None, msg)
    else:
        raw = read_file(path)
        if ((al_len(raw) >= 284) and al_truthy(xav_enc_hex_at_p(raw, 192, hex, 0))):
            return (True, "avx2_int_bytes=OK")
        else:
            return (None, "AVX2 integer x86 fixture: text bytes differ")

# Check exact bytes and code size before disassembly comparison, even on hosts without assembler tools.
# !caps: (!fs !exec !try)
def xav_run_check_encoder_quiet(comp: str, td: str):
    ok, msg = xav_check_compact_encoding(comp, td)
    if (ok is None):
        return (None, msg, None)
    else:
        ok_f, fpx_msg = xav_check_fpx_encoding(comp, td)
        if (ok_f is None):
            return (None, fpx_msg, None)
        else:
            ok_a, avx_msg = xav_check_avx2_int_encoding(comp, td)
            if (ok_a is None):
                return (None, avx_msg, None)
            else:
                ok_g, gas_msg, skip_msg = xav_run_check_enc_vs_gas_quiet(comp, td)
                if al_truthy(ok_g):
                    return (True, (msg + " " + fpx_msg + " " + avx_msg + " " + gas_msg), skip_msg)
                else:
                    return (None, gas_msg, skip_msg)

# Part B driver: verify opcode size predictions, direct ELF64 disassembly, and 1-to-1 ELF64 vs GNU-as parity.
# !caps: (!io !fs !exec !try)
def xav_run_check_encoder(comp: str, td: str):
    ok, msg, skip_msg = xav_run_check_encoder_quiet(comp, td)
    if (not (skip_msg is None)):
        print(skip_msg)
    return (ok, msg)

# Print a list of buffered diagnostic lines in canonical order.
# !caps: !io
def xav_print_lines(lines: XaiStrList):
    if (lines is None):
        return None
    else:
        print(head(lines))
        return xav_print_lines(tail(lines))

# Write the N-22 AIR multi-value `(return-val (values ...))` regression source file into `td` and return its path.
# !caps: !fs
def xav_write_n22_reg(td: str) -> str:
    lp = (td + "/reg_n22.aln")
    _w = write_file(
        lp,
        ("(def throw2 () (return-val (values 10 20)))\n" + "(def throw3 () (return-val (values 10 20 30)))\n" + "(def throw8 () (return-val (values 1 2 3 4 5 6 7 8)))\n" + "(def throw-loop ((i i64) (n i64))\n" + "  (if (>= i n)\n" + "    (return-val (values i (+ i 1) (+ i 2)))\n" + "    (if (= i 3)\n" + "      (return-val (values 100 200))\n" + "      (throw-loop (+ i 1) n))))\n" + "(def throw-arena ((x i64))\n" + "  (with-arena\n" + "    (let ((xs (list x (+ x 1))))\n" + "      (return-val (values (car xs) (car (cdr xs)))))))\n" + "(def main ()\n" + "  (list\n" + "    (mv-let (a b) (catch-return (throw2)) (list a b))\n" + "    (mv-let (a b c) (catch-return (throw3)) (list a b c))\n" + "    (mv-let (a b c d e f g h) (catch-return (throw8)) (list a b c d e f g h))\n" + "    (mv-let (a b) (catch-return (throw-loop 0 5)) (list a b))\n" + "    (mv-let (a b c) (catch-return (throw-loop 4 6)) (list a b c))\n" + "    (mv-let (a b) (catch-return (throw-arena 41)) (list a b))))\n")
    )
    return lp

# Write the Opus-3 R3 AIR MIR false-positive regression source into `td` and return its path: two case jump tables in
# one loop whose edge-copy trampolines see different register state (one table also has an `xjtd_` default and the
# outer join has no direct arm), and fixnum lengths scaled by non-multiple-of-8 immediates live across allocations.
# Each was reported as an R1 violation before per-table .data jump-table targets, referenced-only `xjta_b_` aliases,
# and immediate-multiplier imul kinds.
# !caps: !fs
def xav_write_r3_reg(td: str) -> str:
    lp = (td + "/reg_r3.aln")
    _w = write_file(
        lp,
        ("(def lp0 (i acc a b)\n" + "  (if (<= i 0) acc\n" + "    (lp0 (- i 1) (case acc ((2 7) i) (1 (len (list 0 (case b (2 b) (10 a) (5 a) (11 b) (8 a) (6 a) (else b)))))\n" + "                   (10 i) (else 0)) a b)))\n" + "(def g (y) (cons y y))\n" + "(def scaled (x y) (let ((n (* (len x) 3))) (list n (g y))))\n" + "(def scaled-neg (x y) (let ((n (* (len x) -7))) (vec n (g y) (g n))))\n" + "(def main () (list (lp0 5 1 2 3) (lp0 7 1 6 8) (scaled \"abc\" 2) (scaled-neg (list 1 2) 3)))\n")
    )
    return lp

# Write the tail-call regression source into `td` and return its path: adjacent mutually recursive typed functions,
# an AIR tail call that the x64 backend folds into a conditional tail jcc to another function's entry, MV values
# returned through rt_b_funcall inside with-arena (re-tagged only by the gs:[224]/gs:[216] cmovle clamp), and a
# first-class `xa-try` builtin closure reference (`h.clo.new (sym xa-try)`).
# !caps: !fs
def xav_write_tailfall_reg(td: str) -> str:
    lp = (td + "/reg_tailfall.aln")
    _w = write_file(
        lp,
        ("(def tf-even ((n i64)) -> i64 (if (fx= n 0) 1 (tf-odd (fx- n 1))))\n" + "(def tf-odd ((n i64)) -> i64 (if (fx= n 0) 0 (tf-even (fx- n 1))))\n" + "(def tf-ping ((n i64)) -> i64 (if (= n 0) 0 (tf-pong (- n 1))))\n" + "(def tf-pong ((n i64)) -> i64 (tf-ping n))\n" + "(def tf-arena (x) (with-arena (funcall (lambda (y) (values (list y) (list y y))) x)))\n" + "(def tf-try-clo () (!try !dyn) (let ((f xa-try)) (funcall f (lambda () 42))))\n" + "(def main () (!try !dyn) (list (tf-even 10) (tf-odd 7) (tf-ping 5) (mv-let (a b) (tf-arena 3) (list a b)) (tf-try-clo)))\n")
    )
    return lp

