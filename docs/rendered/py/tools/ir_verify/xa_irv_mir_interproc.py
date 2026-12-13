# [Alien pure view (python) | 226 fns, 0 structs | 0 effectful]
from __future__ import annotations
from collections.abc import Sequence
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# SysV GPR argument mask for a fixed arity `n` (rdi, rsi, rdx, rcx, r8, r9 in order; 6 or more means all six).
# local
def xav_amir_arity_mask(n: int) -> int:
    __xar_case_k = n
    if al_equal(__xar_case_k, 0):
        return 0
    elif al_equal(__xar_case_k, 1):
        return 128
    elif al_equal(__xar_case_k, 2):
        return 192
    elif al_equal(__xar_case_k, 3):
        return 196
    elif al_equal(__xar_case_k, 4):
        return 198
    elif al_equal(__xar_case_k, 5):
        return 454
    else:
        return 966

# GPRs a direct `rt_*` call or jump reads as arguments (the registers xav-amir-call-prov-err checks), or 0 for a trap.
# rt_tail_guard reads all nine it forwards (xav-amir-check-tg-regs): rdi..r9, the closure environment r10, the guard
# code rax and the target address r11.
# local
def xav_amir_rt_use_mask(tgt: str) -> int:
    if al_equal(tgt, "rt_call_clo"):
        return 196
    elif al_truthy(xav_rt_variadic_name_p(tgt)):
        return 192
    elif al_equal(tgt, "rt_unwind_return"):
        return 128
    elif al_truthy(xav_trap_label_p(tgt)):
        return 0
    elif al_equal(tgt, "rt_tail_guard"):
        return 4039
    elif al_equal(tgt, "rt_tail_guard_chk"):
        return 2049
    elif al_equal(tgt, "rt_x64_wr_slow"):
        return 1024
    elif al_equal(tgt, "rt_alloc_clo"):
        return 198
    else:
        return xav_amir_arity_mask(xav_amir_rt_arity(tgt))

# Locate the `lea-rip r11, lbl` target of a `rt_tail_guard` transfer within the preceding `rem` instructions of
# the same straight-line code, or nil.
# local
def xav_amir_tg_target(imap: XaiInstVec, i: int, rem: int):
    if ((i < 0) or (rem < 0)):
        return None
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_num_eq(op, 15) and al_equal(xav_i1(ins), 11) and stringp(xav_i2(ins))):
            return xav_i2(ins)
        elif (al_num_eq(op, 0) or al_num_eq(op, 9) or al_num_eq(op, 59)):
            return None
        elif (not al_num_eq((xav_gpr_write_superset(ins) & 2048), 0)):
            return None
        else:
            return xav_amir_tg_target(imap, al_wrap((i - 1)), al_wrap((rem - 1)))

# Proven SysV argument mask of the dynamic closure dispatch through `treg` at `i + 1`: scanning backward within
# straight-line code, `treg` must be last written by the code-pointer load `(2 treg clo 4)`, and `clo` (followed back
# through plain `mov` copies, never otherwise rewritten) must have passed the exact arity guard
# `(2 r clo 12) (10 r K) (5|6 "ne" ...)` whose fallthrough reaches the dispatch, proving `K` (0..6) arguments. The
# guard may also test a register copied to or from `clo` before it (xav-amir-clo-chk-scan), across a label the scanned
# path alone enters (xav-amir-lbl-pred-idx), or via the frame slot `clo` was reloaded from (xav-amir-clo-slot-scan).
# Anything else (no guard, no branch, another register, a call, or a label another path may enter on the way) fails
# closed to all six (966).
# local
def xav_amir_clo_arity_mask(imap: XaiInstVec, i: int, treg: int) -> int:
    return xav_amir_clo_tgt_scan(imap, i, 24, treg)

# Find the code-pointer load `(2 treg clo 4)` that last wrote `treg`, then look for `clo`'s arity guard.
# local
def xav_amir_clo_tgt_scan(imap: XaiInstVec, i: int, rem: int, treg: int) -> int:
    if ((i < 0) or (rem < 0)):
        return 966
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_num_eq(op, 0) or al_num_eq(op, 9) or al_num_eq(op, 59)):
            return 966
        elif al_num_eq((xav_gpr_write_superset(ins) & xav_bitm(treg)), 0):
            return xav_amir_clo_tgt_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), treg)
        elif (al_num_eq(op, 2) and
            al_equal(xav_i1(ins), treg) and
            al_equal(xav_i3(ins), 4) and
            al_truthy(fixnump(xav_i2(ins))) and
            (not al_num_eq(xav_i2(ins), treg))):
            return xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), 2, xav_i2(ins), -1, 0)
        else:
            return 966

# The exact arity guard `(2 r x 12) (10 r K) (5|6 "ne" ...)` ending at `i`: `(x . K)`, `x` the closure register whose
# arity field is tested and `K` its proven argument count (0..6), or nil. Callers check the loaded `r` themselves.
# local
def xav_amir_clo_guard_at(imap: XaiInstVec, i: int):
    ins = al_at(imap, i)
    if ((i >= 2) and
        (al_num_eq(head(ins), 5) or al_num_eq(head(ins), 6)) and
        al_equal(xav_i1(ins), "ne")):
        cmp = al_at(imap, al_wrap((i - 1)))
        ld = al_at(imap, al_wrap((i - 2)))
        if (al_num_eq(head(cmp), 10) and
            al_num_eq(head(ld), 2) and
            al_equal(xav_i1(cmp), xav_i1(ld)) and
            al_equal(xav_i3(ld), 12) and
            al_truthy(fixnump(xav_i2(ld))) and
            al_truthy(fixnump(xav_i2(cmp))) and
            (xav_i2(cmp) >= 0) and
            (xav_i2(cmp) <= 6)):
            return cons(xav_i2(ld), xav_i2(cmp))
        else:
            return None
    else:
        return None

# True when `ins` never continues at the next instruction: a jmp, ret, jmp-r or call of a non-returning trap (the
# transfers xav-block-succs gives no fallthrough edge).
# local
def xav_amir_no_fall_p(ins: list[Any]) -> bool:
    op = head(ins)
    return (
        True
        if al_num_eq(op, 7)
        else (
            True
            if al_num_eq(op, 8)
            else (
                True
                if al_num_eq(op, 21)
                else (True if al_num_eq(op, 60) else (xav_trap_label_p(xav_i1(ins)) if al_num_eq(op, 9) else None))
            )
        )
    )

# Number of operands in `xs` that may name the numeric label `lbl`: a number equal to it, its key string `key` (which
# xav-lbl-key resolves to the same label), or a nested list.
# local
def xav_amir_lbl_opnd_refs(xs: list[Any], lbl: int, key: str, acc: int) -> int:
    if (not pairp(xs)):
        return acc
    elif (pairp(head(xs)) or (numberp(head(xs)) and al_num_eq(head(xs), lbl)) or al_equal(head(xs), key)):
        return xav_amir_lbl_opnd_refs(tail(xs), lbl, key, al_wrap((acc + 1)))
    else:
        return xav_amir_lbl_opnd_refs(tail(xs), lbl, key, acc)

# References to the numeric label `lbl` (key `key`, defined at `def-i`) in `imap[j..n)`: `(values count branch-idx
# jmp-r-p)`, with every operand outside the definition that may name it counted (xav-amir-lbl-opnd-refs), `branch-idx`
# a direct jcc or jmp targeting the number itself (-1 when none), and `jmp-r-p` true once the function has an
# indirect jump (whose jump-table metadata may name `lbl`). It stops early at a second reference or an indirect jump.
# local
def xav_amir_lbl_refs(imap: XaiInstVec, j: int, n: int, def_i: int, lbl: int, key: str, cnt: int, bi: int, jr: bool) -> tuple[int, int, bool]:
    if ((j >= n) or al_truthy(jr) or (cnt > 1)):
        return (cnt, bi, jr)
    else:
        ins = al_at(imap, j)
        op = head(ins)
        k = (0 if al_num_eq(j, def_i) else xav_amir_lbl_opnd_refs(tail(ins), lbl, key, 0))
        tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (xav_i1(ins) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else None))
        return xav_amir_lbl_refs(imap, al_wrap((j + 1)), n, def_i, lbl, key, al_wrap((cnt + k)), (j if (al_num_eq(k, 1) and al_equal(tgt, lbl)) else bi), al_bool(al_num_eq(op, 60)))

# Largest function, in MIR instructions, whose labels a closure scan may cross: each crossing rescans the whole
# function (xav-amir-lbl-refs), so larger functions keep the fail-closed mask instead of a quadratic cost.
# local
def xav_amir_lbl_cross_max() -> int:
    return 4096

# Index a backward closure scan continues at from the numeric label `(0 L)` at `i`, when the scanned path is the only
# one into it: `i - 1` when nothing names L and the previous instruction falls into it, or `p - 1` when the only
# reference is the direct jcc or jmp at `p` (its taken edge reaches L, so a guard ending at `p` proves nothing) and the
# previous instruction never falls through (xav-amir-no-fall-p). Any other reference (a second branch, a catch
# handler's lea-rip, a data word), an indirect jump anywhere in the function, a string label or a function longer
# than xav-amir-lbl-cross-max gives -1.
# local
def xav_amir_lbl_pred_idx(imap: XaiInstVec, i: int) -> int:
    lbl = xav_i1(al_at(imap, i))
    if ((i < 1) or (not al_truthy(fixnump(lbl))) or (al_len(imap) > xav_amir_lbl_cross_max())):
        return -1
    else:
        cnt, bi, jr = xav_amir_lbl_refs(imap, 0, al_len(imap), i, lbl, xav_lbl_key(lbl), 0, -1, None)
        nofall = xav_amir_no_fall_p(al_at(imap, al_wrap((i - 1))))
        if al_truthy(jr):
            return -1
        elif (al_num_eq(cnt, 0) and (not al_truthy(nofall))):
            return al_wrap((i - 1))
        elif (al_num_eq(cnt, 1) and (bi >= 1) and al_truthy(nofall)):
            return al_wrap((bi - 1))
        else:
            return -1

# Look backward for the arity guard of closure register `clo`, following plain `mov clo, src` copies to `src`; any
# other write to `clo` or a call fails closed (966), and so does a label unless the scanned path is the only one into
# it (xav-amir-lbl-pred-idx; at most `nx` more labels). A guard on another register `x` stays pending (`px` with
# arity `pk`; `px` -1 when none) and proves `pk` when the nearest earlier write to `clo` or `x` is the copy
# `mov clo, x` or `mov x, clo`, so `x` held the closure at the guard (any other write to `x` drops it). A reload
# `(2 clo 5 off)` from a frame slot continues with that slot's guards (xav-amir-clo-slot-scan).
# local
def xav_amir_clo_chk_scan(imap: XaiInstVec, i: int, rem: int, nx: int, clo: int, px: int, pk: int) -> int:
    if ((i < 2) or (rem < 0)):
        return 966
    else:
        ins = al_at(imap, i)
        op = head(ins)
        w = xav_gpr_write_superset(ins)
        g = xav_amir_clo_guard_at(imap, i)
        if al_num_eq(op, 0):
            p = (xav_amir_lbl_pred_idx(imap, i) if (nx > 0) else -1)
            if (p < 0):
                return 966
            else:
                return xav_amir_clo_chk_scan(imap, p, al_wrap((rem - 1)), al_wrap((nx - 1)), clo, px, pk)
        elif (al_num_eq(op, 9) or al_num_eq(op, 59)):
            return 966
        elif ((px >= 0) and
            al_num_eq(op, 1) and
            ((al_equal(xav_i1(ins), clo) and al_equal(xav_i2(ins), px)) or
                (al_equal(xav_i1(ins), px) and al_equal(xav_i2(ins), clo)))):
            return xav_amir_arity_mask(pk)
        elif (pairp(g) and
            al_equal(head(g), clo) and
            (not al_equal(xav_i1(al_at(imap, al_wrap((i - 2)))), clo))):
            return xav_amir_arity_mask(tail(g))
        elif (pairp(g) and
            (not al_equal(head(g), clo)) and
            (not al_equal(xav_i1(al_at(imap, al_wrap((i - 2)))), clo))):
            return xav_amir_clo_chk_scan(imap, al_wrap((i - 3)), al_wrap((rem - 3)), nx, clo, head(g), tail(g))
        elif al_num_eq((w & xav_bitm(clo)), 0):
            return xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), nx, clo, (-1 if ((px >= 0) and (not al_num_eq((w & xav_bitm(px)), 0))) else px), pk)
        elif (al_num_eq(op, 1) and al_equal(xav_i1(ins), clo) and al_truthy(fixnump(xav_i2(ins)))):
            return xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), nx, xav_i2(ins), (-1 if al_equal(xav_i2(ins), px) else px), pk)
        elif (al_num_eq(op, 2) and
            al_equal(xav_i1(ins), clo) and
            al_equal(xav_i2(ins), 5) and
            al_truthy(fixnump(xav_i3(ins)))):
            return xav_amir_clo_slot_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), xav_i3(ins), -1, 0)
        else:
            return 966

# True when `ins` may write the 8-byte frame slot `[rbp + off]`: a store to an overlapping rbp offset, any store
# through another base or a SIB address (a frame address can escape into a register), a `push r` or `push imm`
# (xav-amir-mem-info classes neither as a store, and after a `pop` or an rsp adjustment `[rsp - 8]` may be the slot),
# a string move or syscall, or any write to rbp, which moves the slot (MIR rejects such writes on its own). A call
# writes its return address below rsp: it writes every GPR in xav-gpr-write-superset, rbp included.
# local
def xav_amir_may_write_slot_p(ins: list[Any], off: int) -> bool:
    op = head(ins)
    return (
        True
        if al_num_eq(op, 18)
        else (
            True
            if al_num_eq(op, 20)
            else (
                True
                if al_num_eq(op, 53)
                else (
                    True
                    if al_num_eq(op, 54)
                    else (
                        True
                        if al_num_eq(op, 55)
                        else (
                            True
                            if al_num_eq(op, 243)
                            else (
                                True
                                if al_num_eq(op, 244)
                                else (
                                    True
                                    if al_num_eq(op, 72)
                                    else (
                                        True
                                        if al_num_eq(op, 73)
                                        else (
                                            True
                                            if al_num_eq(op, 74)
                                            else (
                                                True
                                                if (not al_num_eq((xav_gpr_write_superset(ins) & 32), 0))
                                                else (
                                                    lambda mk, b, d, w:
                                                        (
                                                            al_bool(al_num_eq(mk, 7)) or
                                                            (
                                                                (al_bool(al_num_eq(mk, 3)) or (al_bool(al_num_eq(mk, 4)) or al_bool(al_num_eq(mk, 5)))) and
                                                                (
                                                                    al_bool((not al_equal(b, 5))) or
                                                                    (
                                                                        al_bool((not al_truthy(fixnump(d)))) or
                                                                        (
                                                                            al_bool((not al_truthy(fixnump(w)))) or
                                                                            (al_bool((d < al_wrap((off + 8)))) and al_bool((off < al_wrap((d + w)))))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                )(*(xav_amir_mem_info(ins)))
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

# Look backward for the arity guard of the closure held in frame slot `[rbp + off]` while nothing between the guard
# or save and the dispatch's reload may write the slot (xav-amir-may-write-slot-p); a call, label or non-fallthrough
# transfer fails closed (966). Accepts a guard on a reload `(2 y 5 off)` of the same slot (directly or with
# intervening non-clobbering instructions), a save-then-check pattern where `(3 5 off x)` saved `x` before an arity
# guard on `x` (tracked as pending `px`/`pk`, killed on any write to `px`, and followed back through plain `mov`
# copies), or a guard-then-save where `(3 5 off y)` is reached with no pending guard (handing off straight-line to
# xav-amir-clo-chk-scan on `y`).
# local
def xav_amir_clo_slot_scan(imap: XaiInstVec, i: int, rem: int, off: int, px: int, pk: int) -> int:
    if ((i < 0) or (rem < 0) or ((px < 0) and (i < 2))):
        return 966
    else:
        ins = al_at(imap, i)
        op = head(ins)
        w = xav_gpr_write_superset(ins)
        g = xav_amir_clo_guard_at(imap, i)
        if (al_num_eq(op, 0) or
            al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_truthy(xav_amir_no_fall_p(ins))):
            return 966
        elif ((px >= 0) and
            ((al_num_eq(op, 3) and
                    al_equal(xav_i1(ins), 5) and
                    al_equal(xav_i2(ins), off) and
                    al_equal(xav_i3(ins), px)) or
                (al_num_eq(op, 2) and
                    al_equal(xav_i1(ins), px) and
                    al_equal(xav_i2(ins), 5) and
                    al_equal(xav_i3(ins), off)))):
            return xav_amir_arity_mask(pk)
        elif (pairp(g) and
            (not al_equal(head(g), 5)) and
            (not al_truthy(xav_amir_may_write_slot_p(al_at(imap, al_wrap((i - 2))), off)))):
            if ((i >= 3) and
                al_num_eq(head(al_at(imap, al_wrap((i - 3)))), 2) and
                al_equal(xav_i1(al_at(imap, al_wrap((i - 3)))), head(g)) and
                al_equal(xav_i2(al_at(imap, al_wrap((i - 3)))), 5) and
                al_equal(xav_i3(al_at(imap, al_wrap((i - 3)))), off)):
                return xav_amir_arity_mask(tail(g))
            else:
                return xav_amir_clo_slot_scan(imap, al_wrap((i - 3)), al_wrap((rem - 3)), off, head(g), tail(g))
        elif ((px < 0) and
            al_num_eq(op, 3) and
            al_equal(xav_i1(ins), 5) and
            al_equal(xav_i2(ins), off) and
            al_truthy(fixnump(xav_i3(ins))) and
            (not al_equal(xav_i3(ins), 5))):
            return xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), 0, xav_i3(ins), -1, 0)
        elif al_truthy(xav_amir_may_write_slot_p(ins, off)):
            return 966
        elif ((px >= 0) and
            al_num_eq(op, 1) and
            al_equal(xav_i1(ins), px) and
            al_truthy(fixnump(xav_i2(ins))) and
            (not al_equal(xav_i2(ins), 5))):
            return xav_amir_clo_slot_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), off, xav_i2(ins), pk)
        else:
            return xav_amir_clo_slot_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), off, (-1 if ((px >= 0) and (not al_num_eq((w & xav_bitm(px)), 0))) else px), pk)

# True when block `[idx, end)` is a trap-only leaf: it touches no memory and no stack (no load, store, lea, push,
# pop or string move) and ends in a non-returning trap transfer, so frame spills feeding only it are dead.
# local
def xav_amir_trap_leaf_blk_p(imap: XaiInstVec, idx: int, end: int, saw_trap: bool) -> bool:
    if (idx >= end):
        return saw_trap
    else:
        ins = al_at(imap, idx)
        op = head(ins)
        if ((al_num_eq(op, 9) or al_num_eq(op, 7) or al_num_eq(op, 8)) and
            al_truthy(xav_trap_label_p(xav_i1(ins)))):
            return xav_amir_trap_leaf_blk_p(imap, al_wrap((idx + 1)), end, True)
        elif (al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 21) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 14) or
            al_num_eq(op, 18) or
            al_num_eq(op, 19) or
            al_num_eq(op, 20) or
            al_num_eq(op, 53) or
            al_num_eq(op, 54) or
            al_num_eq(op, 55) or
            al_num_eq(op, 243) or
            al_num_eq(op, 244) or
            al_num_eq(op, 148)):
            return None
        elif (al_num_eq(op, 1) and (al_equal(xav_i2(ins), 4) or al_equal(xav_i2(ins), 5))):
            return None
        elif al_truthy((lambda mk, _b, _d, _w: al_bool((not al_num_eq(mk, 0))))(*(xav_amir_mem_info(ins)))):
            return None
        else:
            return xav_amir_trap_leaf_blk_p(imap, al_wrap((idx + 1)), end, saw_trap)

# Scan backward before a `ret` at `i + 1` within straight-line code for the explicit publication `(4 11 K)
# (71 216 11)` or `(150 216 K)` plus a `(71 224 r)` marker with no intervening call, label, branch, syscall or
# `(150 224 0)`: the proven count 2..4, or 1 when unproven. The count must come from the gs:[216] write closest to
# the `ret`, so any other gs:[216] or gs:[224] immediate write, a second gs:[216] write, or an r11 rewrite between
# `(4 11 K)` and `(71 216 11)` fails closed to 1.
# local
def xav_amir_ret_mv_k_loop(imap: XaiInstVec, i: int, rem: int, has224: bool, saw216: bool, k: int) -> int:
    if ((i < 0) or (rem < 0) or (al_truthy(has224) and (k >= 2))):
        if (al_truthy(has224) and (k >= 2)):
            if (k > 4):
                return 4
            else:
                return k
        else:
            return 1
    else:
        ins = al_at(imap, i)
        op = head(ins)
        gs_off = (xav_i1(ins) if (al_num_eq(op, 71) or al_num_eq(op, 150)) else -1)
        if (al_num_eq(op, 0) or
            al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_num_eq(op, 53) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 21) or
            al_num_eq(op, 60)):
            return 1
        elif (al_num_eq(op, 71) and al_equal(gs_off, 224)):
            return xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), True, saw216, k)
        elif ((al_num_eq(op, 150) and al_equal(gs_off, 224)) or
            (al_equal(gs_off, 216) and (al_truthy(saw216) or (k >= 2)))):
            return 1
        elif (al_num_eq(op, 71) and al_equal(gs_off, 216)):
            if al_equal(xav_i2(ins), 11):
                return xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, True, k)
            else:
                return 1
        elif (al_num_eq(op, 150) and al_equal(gs_off, 216)):
            iv = xav_i2(ins)
            if (al_truthy(fixnump(iv)) and (iv >= 2) and (iv <= 8)):
                return xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, None, iv)
            else:
                return 1
        elif (al_truthy(saw216) and al_num_eq(op, 4) and al_equal(xav_i1(ins), 11)):
            iv = xav_i2(ins)
            if (al_truthy(fixnump(iv)) and (iv >= 2) and (iv <= 8)):
                return xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, None, iv)
            else:
                return 1
        elif (al_truthy(saw216) and (not al_num_eq((xav_gpr_write_superset(ins) & 2048), 0))):
            return 1
        else:
            return xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, saw216, k)

# Uses of a direct, conditional or indirect transfer `ins` at `idx` for xav-amir-blk-arg-sum:
# `(values use-mask def-mask callee)`, `callee` a user target string whose live-on-entry mask also flows in, or nil.
# local
def xav_amir_xfer_arg_use(imap: XaiInstVec, ins: list[Any], idx: int, is_jtbl: bool) -> tuple[int, int, Any]:
    op = head(ins)
    tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else xav_i1(ins))
    call_p = (al_bool(al_num_eq(op, 9)) or al_bool(al_num_eq(op, 59)))
    if (al_num_eq(op, 59) or al_num_eq(op, 60)):
        return ((xav_bitm(tgt) | (
            0
            if (al_num_eq(op, 60) and al_truthy(is_jtbl))
            else (1024 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), tgt))
        )), (263 if al_truthy(call_p) else 0), None)
    elif al_equal(tgt, "rt_tail_guard"):
        rtgt = xav_amir_tg_target(imap, al_wrap((idx - 1)), 12)
        if (al_equal(rtgt, "rt_b_apply") or al_equal(rtgt, "rt_b_funcall")):
            return (2241, 0, None)
        elif (stringp(rtgt) and (not al_truthy(string_eq_at(rtgt, 0, "rt_")))):
            return (2049, 0, rtgt)
        else:
            return ((3073 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), 11)), 0, None)
    elif (stringp(tgt) and al_truthy(string_eq_at(tgt, 0, "rt_"))):
        return ((
            (1024 | 263)
            if ((not al_truthy(call_p)) and al_equal(tgt, "rt_x64_wr_slow"))
            else xav_amir_rt_use_mask(tgt)
        ), (0 if (not al_truthy(call_p)) else (1024 if al_equal(tgt, "rt_x64_wr_slow") else (263 if (al_equal(tgt, "rt_b_funcall") or al_equal(tgt, "rt_b_apply") or al_equal(tgt, "rt_call_clo")) else 1))), None)
    elif stringp(tgt):
        return (0, (263 if al_truthy(call_p) else 0), tgt)
    else:
        return (966, (263 if al_truthy(call_p) else 0), None)

# True when `imap[i..n)` is a pure x86-64 epilogue restore tail ending in `mov rsp, rbp; pop rbp; ret`.
# local
def xav_amir_isr_epi_tail_p(imap: XaiInstVec, i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_equal(ins, [1, 4, 5]) and
            (al_wrap((i + 2)) < n) and
            al_equal(al_at(imap, al_wrap((i + 1))), [19, 5]) and
            al_equal(al_at(imap, al_wrap((i + 2))), [21])):
            return True
        elif (al_num_eq(op, 2) and al_equal(xav_i2(ins), 5)):
            return xav_amir_isr_epi_tail_p(imap, al_wrap((i + 1)), n)
        else:
            return None

# True when `imap[i..save-idx)` consists solely of contiguous prologue saves `(3 5 off r)` to negative slots distinct
# from `slot`.
# local
def xav_amir_isr_pro_saves_p(imap: XaiInstVec, i: int, save_idx: int, slot: int) -> bool:
    if (i >= save_idx):
        return True
    else:
        ins = al_at(imap, i)
        return (
            (
                (
                    (
                        (
                            xav_amir_isr_pro_saves_p(imap, al_wrap((i + 1)), save_idx, slot)
                            if (not al_num_eq(xav_i2(ins), slot))
                            else None
                        )
                        if (xav_i2(ins) <= -16)
                        else None
                    )
                    if al_truthy(fixnump(xav_i2(ins)))
                    else None
                )
                if al_equal(xav_i1(ins), 5)
                else None
            )
            if al_num_eq(head(ins), 3)
            else None
        )

# True when `imap[0..save-idx)` matches the exact uncounted ISR prologue: entry label(s) `(0 lbl)`, `push rbp`,
# `mov rbp, rsp`, `push tag`, `sub rsp, frame` covering `[rbp + slot]`, and contiguous prologue saves.
# local
def xav_amir_isr_pro_ok_p(imap: XaiInstVec, i: int, save_idx: int, slot: int) -> bool:
    if ((slot > -16) or (not al_num_eq((slot & 7), 0))):
        return None
    elif ((i < save_idx) and al_num_eq(head(al_at(imap, i)), 0)):
        return xav_amir_isr_pro_ok_p(imap, al_wrap((i + 1)), save_idx, slot)
    elif (al_num_eq(i, 0) or (al_wrap((save_idx - i)) < 4)):
        return None
    else:
        i0 = al_at(imap, i)
        i1 = al_at(imap, al_wrap((i + 1)))
        i2 = al_at(imap, al_wrap((i + 2)))
        i3 = al_at(imap, al_wrap((i + 3)))
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xav_amir_isr_pro_saves_p(imap, al_wrap((i + 4)), save_idx, slot)
                                        if (xav_i2(i3) >= al_wrap((al_wrap((0 - slot)) - 8)))
                                        else None
                                    )
                                    if al_truthy(fixnump(xav_i2(i3)))
                                    else None
                                )
                                if al_equal(xav_i1(i3), 4)
                                else None
                            )
                            if al_num_eq(head(i3), 12)
                            else None
                        )
                        if al_truthy(fixnump(xav_i1(i2)))
                        else None
                    )
                    if al_num_eq(head(i2), 20)
                    else None
                )
                if al_equal(i1, [1, 5, 4])
                else None
            )
            if al_equal(i0, [18, 5])
            else None
        )

# True when `op` is a modelled zero-GPR-mask x86-64 MIR op that touches neither `rsp`/`rbp` nor stack memory.
# local
def xav_amir_isr_zero_rw_ok_p(op: int) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 191):
        return True
    else:
        return None

# True when `imap[i..n)` after an exact ISR prologue save at `save-idx` never escapes `rbp` or aliases `[rbp + slot]`
# via `rsp`, never runs stack/TLS/string/syscall/indirect/unmodelled ops, only accesses `[rbp + slot]` via epilogue
# reloads into `reg`, and sees at least one such epilogue reload (`seen-reload`). Only sound for the 8 caller-saved
# GPRs (mask 4038), never `rax`.
# local
def xav_amir_isr_slot_ok_p(imap: XaiInstVec, i: int, n: int, save_idx: int, slot: int, reg: int, seen_reload: bool) -> bool:
    if (i >= n):
        return seen_reload
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_num_eq(op, 70) or
            al_num_eq(op, 71) or
            al_num_eq(op, 150) or
            al_num_eq(op, 18) or
            al_num_eq(op, 20) or
            al_num_eq(op, 53) or
            al_num_eq(op, 54) or
            al_num_eq(op, 55) or
            al_num_eq(op, 243) or
            al_num_eq(op, 244) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 103) or
            al_num_eq(op, 104)):
            return None
        elif al_num_eq(op, 19):
            return (
                (
                    (
                        (
                            (
                                xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
                                if al_equal(al_at(imap, al_wrap((i + 1))), [21])
                                else None
                            )
                            if (al_wrap((i + 1)) < n)
                            else None
                        )
                        if al_equal(al_at(imap, al_wrap((i - 1))), [1, 4, 5])
                        else None
                    )
                    if (i > 0)
                    else None
                )
                if al_equal(ins, [19, 5])
                else None
            )
        elif al_equal(ins, [1, 4, 5]):
            return (
                (
                    (
                        xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
                        if al_equal(al_at(imap, al_wrap((i + 2))), [21])
                        else None
                    )
                    if al_equal(al_at(imap, al_wrap((i + 1))), [19, 5])
                    else None
                )
                if (al_wrap((i + 2)) < n)
                else None
            )
        elif (al_num_eq(op, 2) and al_equal(xav_i2(ins), 5) and al_truthy(fixnump(xav_i3(ins)))):
            o = xav_i3(ins)
            if ((o < al_wrap((slot + 8))) and (al_wrap((o + 8)) > slot)):
                return (
                    (
                        (
                            xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, True)
                            if al_truthy(xav_amir_isr_epi_tail_p(imap, al_wrap((i + 1)), n))
                            else None
                        )
                        if al_equal(xav_i1(ins), reg)
                        else None
                    )
                    if al_num_eq(o, slot)
                    else None
                )
            else:
                return xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
        elif (al_num_eq(op, 3) and al_equal(xav_i1(ins), 5) and al_truthy(fixnump(xav_i2(ins)))):
            o = xav_i2(ins)
            if ((o < al_wrap((slot + 8))) and (al_wrap((o + 8)) > slot)):
                return None
            else:
                return xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
        elif al_truthy(xav_amir_isr_zero_rw_ok_p(op)):
            return xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
        else:
            rm, wm, xr, xw = xav_amir_rw_masks(ins)
            if ((not al_num_eq(((rm | wm) & 48), 0)) or
                (al_num_eq(rm, 0) and al_num_eq(wm, 0) and al_num_eq(xr, 0) and al_num_eq(xw, 0))):
                return None
            else:
                return xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)

# True when `imap[i]` (not the save at `si`) cannot observe the frame slot `[rbp + off]` that the save parks register
# `r` in: it reads no rsp/rbp, or is an exact reload `(2 r 5 off)`, an 8-byte rbp load or store missing the slot whose
# stored value is no frame register, a frame setup before the save, the epilogue pair `mov rsp, rbp; pop rbp` directly
# followed by an exit (xav-amir-tsv-exit-p, so no instruction of the function runs on the caller's rbp), a push of
# another register or an immediate, `sub rsp, imm` with `imm >= 0`, or the stack-guard compare. A lea or copy of
# rsp/rbp, an rsp-based or other rbp access, any other pop or `mov rsp, rbp` (which may read the frame or let a push
# land on the frame header), `add rsp` and string or system ops fail closed. So no frame address escapes, rsp never
# climbs back into the frame, and an access through any other register (SIB forms included) misses the frame.
# local
def xav_amir_tsv_ins_ok_p(imap: XaiInstVec, i: int, si: int, off: int, r: int, lmap: XaiStrIntMap) -> bool:
    ins = al_at(imap, i)
    op = head(ins)
    n = al_len(imap)
    if (al_num_eq(op, 53) or
        al_num_eq(op, 54) or
        al_num_eq(op, 55) or
        al_num_eq(op, 243) or
        al_num_eq(op, 244) or
        al_num_eq(op, 72) or
        al_num_eq(op, 73) or
        al_num_eq(op, 74)):
        return None
    elif al_equal(ins, [1, 4, 5]):
        return (
            (
                xav_amir_tsv_exit_p(al_at(imap, al_wrap((i + 2))), lmap)
                if al_equal(al_at(imap, al_wrap((i + 1))), [19, 5])
                else None
            )
            if (al_wrap((i + 2)) < n)
            else None
        )
    elif al_equal(ins, [19, 5]):
        return (
            (
                (
                    xav_amir_tsv_exit_p(al_at(imap, al_wrap((i + 1))), lmap)
                    if al_equal(al_at(imap, al_wrap((i - 1))), [1, 4, 5])
                    else None
                )
                if (al_wrap((i + 1)) < n)
                else None
            )
            if (i > 0)
            else None
        )
    elif al_num_eq(op, 19):
        return None
    elif (al_equal(ins, [18, 5]) or al_equal(ins, [1, 5, 4])):
        return al_bool((i < si))
    elif al_num_eq(op, 18):
        return (
            (al_bool((not al_num_eq(xav_i1(ins), 4))) and al_bool((not al_num_eq(xav_i1(ins), 5))))
            if al_truthy(fixnump(xav_i1(ins)))
            else None
        )
    elif al_num_eq(op, 20):
        return True
    elif (al_num_eq(op, 12) and al_equal(xav_i1(ins), 4) and al_truthy(fixnump(xav_i2(ins)))):
        return al_bool((xav_i2(ins) >= 0))
    elif (al_num_eq(op, 22) and
        al_equal(xav_i1(ins), 4) and
        al_truthy(fixnump(xav_i2(ins))) and
        (not al_num_eq(xav_i2(ins), 4)) and
        (not al_num_eq(xav_i2(ins), 5))):
        return True
    elif ((al_num_eq(op, 2) or al_num_eq(op, 3) or al_num_eq(op, 142)) and
        al_equal(xav_amir_tsv_mop(op, 2, ins), 5) and
        al_truthy(fixnump(xav_amir_tsv_mop(op, 3, ins)))):
        o = xav_amir_tsv_mop(op, 3, ins)
        if (al_num_eq(op, 2) and al_equal(xav_i1(ins), r) and al_num_eq(o, off)):
            return True
        elif ((o < al_wrap((off + 8))) and (off < al_wrap((o + 8)))):
            return None
        elif al_num_eq(op, 2):
            return (
                (al_bool((not al_num_eq(xav_i1(ins), 4))) and al_bool((not al_num_eq(xav_i1(ins), 5))))
                if al_truthy(fixnump(xav_i1(ins)))
                else None
            )
        elif al_num_eq(op, 3):
            return (
                (al_bool((not al_num_eq(xav_i3(ins), 4))) and al_bool((not al_num_eq(xav_i3(ins), 5))))
                if al_truthy(fixnump(xav_i3(ins)))
                else None
            )
        else:
            return True
    else:
        rm, wm, _xr, _xw = xav_amir_rw_masks(ins)
        return al_bool(al_num_eq(((rm | wm) & 48), 0))

# The base (`k = 2`) or offset (`k = 3`) operand of a load `(2 dst base off)` or a store `(3 base off src)` or
# `(142 base off imm)`.
# local
def xav_amir_tsv_mop(op: int, k: int, ins: list[Any]):
    if al_num_eq(op, 2):
        if al_num_eq(k, 2):
            return xav_i2(ins)
        else:
            return xav_i3(ins)
    elif al_num_eq(k, 2):
        return xav_i1(ins)
    else:
        return xav_i2(ins)

# True when every instruction of `imap[i..n)` but the save at `si` passes xav-amir-tsv-ins-ok-p.
# local
def xav_amir_tsv_slot_ok_p(imap: XaiInstVec, i: int, n: int, si: int, off: int, r: int, lmap: XaiStrIntMap) -> bool:
    if (i >= n):
        return True
    elif (al_num_eq(i, si) or al_truthy(xav_amir_tsv_ins_ok_p(imap, i, si, off, r, lmap))):
        return xav_amir_tsv_slot_ok_p(imap, al_wrap((i + 1)), n, si, off, r, lmap)
    else:
        return None

# True when `ins` leaves the function at once: `ret`, or a direct jump to a label this function does not define
# (`lmap`, xav-amir-tsv-lbl-idx): a tail call, a runtime tail transfer or a trap.
# local
def xav_amir_tsv_exit_p(ins: list[Any], lmap: XaiStrIntMap) -> bool:
    return (
        al_equal(ins, [21]) or
        (
            al_bool(al_num_eq(head(ins), 7)) and
            (stringp(xav_i1(ins)) and al_bool((not (xav_lbl_key(xav_i1(ins)) in lmap))))
        )
    )

# True when transfer `ins` may continue inside this function: a direct jump, conditional jump or call to one of its
# own labels (`lmap`; a target that is no label name fails closed too), an indirect call or jump, or a jump table.
# local
def xav_amir_tsv_local_xfer_p(ins: list[Any], lmap: XaiStrIntMap) -> bool:
    op = head(ins)
    tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (xav_i1(ins) if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)) else None))
    if (al_num_eq(op, 59) or al_num_eq(op, 60)):
        return True
    elif (not (al_num_eq(op, 5) or
        al_num_eq(op, 6) or
        al_num_eq(op, 7) or
        al_num_eq(op, 8) or
        al_num_eq(op, 9))):
        return None
    elif (not (stringp(tgt) or al_truthy(fixnump(tgt)))):
        return True
    else:
        return al_bool((xav_lbl_key(tgt) in lmap))

# Index of the frame setup `mov rbp, rsp` that a temporary save at `si` relies on, or -1: the only `(1 5 4)` before
# `si`, directly after `push rbp`, with no label between the entry and it and no transfer before it that may continue
# inside the function (xav-amir-tsv-local-xfer-p). Every path then runs that setup before any later instruction, and
# xav-amir-tsv-ins-ok-p keeps rbp fixed until an epilogue that leaves at once, so every instruction after it reads the
# function's own frame; an exact reload counts only there (an unframed path would read the caller's frame instead).
# local
def xav_amir_tsv_frame_idx(imap: XaiInstVec, i: int, si: int, lmap: XaiStrIntMap, fs: int) -> int:
    if (i >= si):
        return fs
    else:
        ins = al_at(imap, i)
        if al_equal(ins, [1, 5, 4]):
            if ((fs < 0) and (i >= 2) and al_equal(al_at(imap, al_wrap((i - 1))), [18, 5])):
                return xav_amir_tsv_frame_idx(imap, al_wrap((i + 1)), si, lmap, i)
            else:
                return -1
        elif (fs >= 0):
            return xav_amir_tsv_frame_idx(imap, al_wrap((i + 1)), si, lmap, fs)
        elif (al_num_eq(head(ins), 0) or al_truthy(xav_amir_tsv_local_xfer_p(ins, lmap))):
            return -1
        else:
            return xav_amir_tsv_frame_idx(imap, al_wrap((i + 1)), si, lmap, fs)

# The GC slot count a frame header value `v` (a push-i or `(142 5 -8 v)` immediate) makes a collection scan, folded into
# `hi`: `v` itself in 1..65535 (rt_gc_run scans `[rbp - 8*(v+1), rbp - 8)`), 6 for a no-heap-regs header (its save
# slots `[rbp - 8q]`, q 2..6, are what rt_restore_heap_regs reloads r12/r13 from), `hi` for any other value (no scan),
# and -1 for an operand that is no fixnum.
# local
def xav_amir_tsv_hdr_hi(v, hi: int) -> int:
    if (not al_truthy(fixnump(v))):
        return -1
    elif al_num_eq((v >> 8), 5921370):
        if (hi > 6):
            return hi
        else:
            return 6
    elif ((v > 0) and (v < 65536) and (v > hi)):
        return v
    else:
        return hi

# True when the push-i at `i` may be a frame header push: no push lies between it and the nearest earlier label or
# `mov rbp, rsp`. A framed path has rsp <= rbp, so after any push this push-i writes at or below `[rbp-16]`: the
# per-function check takes only a push-i made with rsp = rbp as the header, refuses a register push there, and refuses
# any later push onto `[rbp-8, rbp)`.
# local
def xav_amir_tsv_hdr_pos_p(imap: XaiInstVec, i: int) -> bool:
    if (i < 1):
        return True
    else:
        ins = al_at(imap, al_wrap((i - 1)))
        op = head(ins)
        if (al_num_eq(op, 0) or al_equal(ins, [1, 5, 4])):
            return True
        elif (al_num_eq(op, 18) or al_num_eq(op, 20)):
            return None
        else:
            return xav_amir_tsv_hdr_pos_p(imap, al_wrap((i - 1)))

# Largest GC slot count the frame header `[rbp-8]` of `imap[i..n)` may hold while a collection scans the frame, from
# `hi` (the declared meta-ngc) up: every push-i that may be a header push (xav-amir-tsv-hdr-pos-p) and every
# running-count store `(142 5 -8 c)` (xav-amir-tsv-hdr-hi). Any other store that may write the header bytes
# `[rbp-8, rbp)` (a register store, a misaligned or partial count store) gives -1, so the scanned window is unbounded.
# local
def xav_amir_tsv_gc_hi(imap: XaiInstVec, i: int, n: int, hi: int) -> int:
    if ((i >= n) or (hi < 0)):
        return hi
    else:
        ins = al_at(imap, i)
        op = head(ins)
        return xav_amir_tsv_gc_hi(imap, al_wrap((i + 1)), n, ((xav_amir_tsv_hdr_hi(xav_i1(ins), hi) if al_truthy(xav_amir_tsv_hdr_pos_p(imap, i)) else hi) if al_num_eq(op, 20) else (hi if (not ((al_num_eq(op, 3) or al_num_eq(op, 142)) and al_equal(xav_i1(ins), 5))) else (-1 if (not al_truthy(fixnump(xav_i2(ins)))) else (hi if ((xav_i2(ins) <= -16) or (xav_i2(ins) >= 0)) else (xav_amir_tsv_hdr_hi(xav_i3(ins), hi) if (al_num_eq(op, 142) and al_num_eq(xav_i2(ins), -8)) else -1))))))

# True when direct `gs:` store `ins` (op 71 or 150) may write the multi-value count gs:[216] or marker gs:[224]: its
# 8 bytes overlap gs:[216..232) or its offset is no fixnum, but the marker clear `(150 224 0)`.
# local
def xav_amir_tsv_gs_mv_p(ins: list[Any]) -> bool:
    return (
        (
            (
                lambda o:
                    (
                        al_bool((not al_truthy(fixnump(o)))) or
                        (al_bool((o < 232)) and al_bool((al_wrap((o + 8)) > 216)))
                    )
            )(xav_i1(ins))
            if (not al_equal(ins, [150, 224, 0]))
            else None
        )
        if (al_num_eq(head(ins), 71) or al_num_eq(head(ins), 150))
        else None
    )

# True when `ins` loads the thread-context base gs:[0] (op 70 at offset 0, or at an offset that is no fixnum): the only
# source of the exact TC pointer through which unprivileged code may store into gs:[216..264) (xav-tc-writable-p).
# local
def xav_amir_tsv_tcb_p(ins: list[Any]) -> bool:
    return (
        (lambda o: (al_bool((not al_truthy(fixnump(o)))) or al_bool(al_num_eq(o, 0))))(xav_i2(ins))
        if al_num_eq(head(ins), 70)
        else None
    )

# Multi-value exposure of `imap[i..n)` for xav-amir-tsv-dead-p, folded into `acc`: bits 0..15 the registers besides
# rax a `ret` may return, rdx/rcx/r8 (mask 262) when the function may write the multi-value count gs:[216] or marker
# gs:[224] (a direct `gs:` store there, xav-amir-tsv-gs-mv-p, or a load of the TC base, xav-amir-tsv-tcb-p, through
# which any store may reach `[tcb+216]`), since the per-function check of a published return (xav-amir-ret-prov-err)
# trusts those registers as the values its caller reads; bit 16 (65536) when the function loads the TC base.
# local
def xav_amir_tsv_ret_mask(imap: XaiInstVec, i: int, n: int, acc: int) -> int:
    if ((i >= n) or al_num_eq(acc, 65798)):
        return acc
    else:
        ins = al_at(imap, i)
        return xav_amir_tsv_ret_mask(imap, al_wrap((i + 1)), n, (65798 if al_truthy(xav_amir_tsv_tcb_p(ins)) else ((acc | 262) if al_truthy(xav_amir_tsv_gs_mv_p(ins)) else acc)))

# True when `ins` may store into the multi-value words gs:[216..232) of a function of multi-value exposure `rret`
# (xav-amir-tsv-ret-mask): a direct `gs:` store there, or, when the function loads the TC base (bit 16), any memory
# store whose base is not rsp or rbp (a TC pointer reaches `[tcb+216]` through a copy, an `add` or any register).
# local
def xav_amir_tsv_mv_store_p(ins: list[Any], rret: int) -> bool:
    return al_or(
        xav_amir_tsv_gs_mv_p(ins),
        lambda: (
            (
                lambda mk, base, _disp, _w:
                    (
                        (
                            al_bool(al_num_eq(mk, 3)) or
                            (al_bool(al_num_eq(mk, 4)) or (al_bool(al_num_eq(mk, 5)) or al_bool(al_num_eq(mk, 7))))
                        ) and
                        (al_bool((not al_equal(base, 4))) and al_bool((not al_equal(base, 5))))
                    )
            )(*(xav_amir_mem_info(ins)))
            if (not al_num_eq((rret & 65536), 0))
            else None
        )
    )

# Map of every local label key of `imap[i..n)` to its instruction index.
# local
def xav_amir_tsv_lbl_idx(imap: XaiInstVec, i: int, n: int, m: XaiStrIntMap) -> XaiStrIntMap:
    if (i >= n):
        return m
    else:
        ins = al_at(imap, i)
        return xav_amir_tsv_lbl_idx(imap, al_wrap((i + 1)), n, (map_put(m, xav_lbl_key(xav_i1(ins)), i) if al_num_eq(head(ins), 0) else m))

# True when GPR bit `rb` is dead on every path from `i`: each path fully rewrites it (never cmov, setcc or another
# partial write) or ends in `ud2`, a `ret` that returns no register of `rret` (xav-amir-tsv-ret-mask), or a runtime
# tail transfer whose xav-amir-rt-use-mask omits it, before any read. A store that may write the multi-value count or
# marker (xav-amir-tsv-mv-store-p) reads rdx/rcx/r8, a runtime call its argument mask and leaves `rb` as it was; a user
# call or transfer, an indirect one, a jump table, any transfer to rt_unwind_return (which hands the unwind target the
# multi-value registers too), an unknown label or running out of `fuel` fails closed. Labels already walked (`seen`)
# count as covered, which closes loops. Returns `(values dead seen fuel)`.
# local
def xav_amir_tsv_dead_p(imap: XaiInstVec, n: int, lmap: XaiStrIntMap, rb: int, rret: int, i: int, seen: XaiIntSet, fuel: int) -> tuple[bool, XaiIntSet, int]:
    if ((i >= n) or (fuel <= 0)):
        return (None, seen, 0)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if al_num_eq(op, 0):
            if (i in seen):
                return (True, seen, fuel)
            else:
                return xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), map_put(seen, i, True), al_wrap((fuel - 1)))
        elif al_num_eq(op, 21):
            return (al_bool(al_num_eq(((rret & 65535) & rb), 0)), seen, fuel)
        elif al_num_eq(op, 75):
            return (True, seen, fuel)
        elif (al_num_eq(op, 5) or al_num_eq(op, 7) or al_num_eq(op, 9)):
            return xav_amir_tsv_dead_xfer(imap, n, lmap, rb, rret, i, ins, op, seen, fuel)
        elif (al_num_eq(op, 6) or al_num_eq(op, 8) or al_num_eq(op, 59) or al_num_eq(op, 60)):
            return (None, seen, fuel)
        else:
            rm, wm, _xr, _xw = xav_amir_rw_masks(ins)
            rm1 = ((rm | 262) if al_truthy(xav_amir_tsv_mv_store_p(ins, rret)) else rm)
            if (not al_num_eq((rm1 & rb), 0)):
                return (None, seen, fuel)
            elif ((not al_num_eq((wm & rb), 0)) and
                (not (al_num_eq(op, 76) or
                    al_num_eq(op, 140) or
                    al_num_eq(op, 78) or
                    al_num_eq(op, 139) or
                    al_num_eq(op, 53)))):
                return (True, seen, fuel)
            else:
                return xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), seen, al_wrap((fuel - 1)))

# xav-amir-tsv-dead-p step for a direct call `(9 tgt)`, jump `(7 tgt)` or conditional jump `(5 cc tgt)` at `i`.
# local
def xav_amir_tsv_dead_xfer(imap: XaiInstVec, n: int, lmap: XaiStrIntMap, rb: int, rret: int, i: int, ins: list[Any], op: int, seen: XaiIntSet, fuel: int) -> tuple[bool, XaiIntSet, int]:
    tgt = (xav_i2(ins) if al_num_eq(op, 5) else xav_i1(ins))
    li = (
        al_map_get_or(lmap, xav_lbl_key(tgt), -1)
        if ((not al_num_eq(op, 9)) and (stringp(tgt) or al_truthy(fixnump(tgt))))
        else -1
    )
    if ((li >= 0) and al_num_eq(op, 7)):
        return xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, li, seen, al_wrap((fuel - 1)))
    elif (li >= 0):
        ok, s2, f2 = xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, li, seen, al_wrap((fuel - 1)))
        if al_truthy(ok):
            return xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), s2, f2)
        else:
            return (None, s2, f2)
    elif (not (stringp(tgt) and al_truthy(string_eq_at(tgt, 0, "rt_")))):
        return (None, seen, fuel)
    elif al_equal(tgt, "rt_unwind_return"):
        return (None, seen, fuel)
    elif (not al_num_eq((xav_amir_rt_use_mask(tgt) & rb), 0)):
        return (None, seen, fuel)
    elif (al_num_eq(op, 7) and al_equal(tgt, "rt_x64_wr_slow")):
        return (None, seen, fuel)
    elif al_num_eq(op, 7):
        return (True, seen, fuel)
    else:
        return xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), seen, al_wrap((fuel - 1)))

# True when `imap[i..n)` has an exact reload `(2 r 5 off)` (or `seen` one already) and every one leaves `r` dead
# (xav-amir-tsv-dead-p, `ret` returning the registers of `rret`).
# local
def xav_amir_tsv_reloads_dead_p(imap: XaiInstVec, i: int, n: int, off: int, r: int, lmap: XaiStrIntMap, rret: int, seen: bool) -> bool:
    if (i >= n):
        return seen
    elif al_truthy((
        lambda ins:
            (
                al_bool(al_num_eq(head(ins), 2)) and
                (al_equal(xav_i1(ins), r) and (al_equal(xav_i2(ins), 5) and al_equal(xav_i3(ins), off)))
            )
    )(al_at(imap, i))):
        ok, _s, _f = xav_amir_tsv_dead_p(imap, n, lmap, xav_bitm(r), rret, al_wrap((i + 1)), {}, 16384)
        return (
            xav_amir_tsv_reloads_dead_p(imap, al_wrap((i + 1)), n, off, r, lmap, rret, True)
            if al_truthy(ok)
            else None
        )
    else:
        return xav_amir_tsv_reloads_dead_p(imap, al_wrap((i + 1)), n, off, r, lmap, rret, seen)

# True when the spill `(3 5 off r)` at `si` of caller-saved `r` only parks r for reloads that leave r dead: the slot is
# an aligned frame word below every GC slot a collection may scan (xav-amir-tsv-gc-hi from the declared `ngc`, so the
# parked word, which may be any caller's dead, frame or thread-context value, is never a root), nothing else can
# observe `[rbp + off]` (xav-amir-tsv-slot-ok-p), at least one exact reload exists after the frame setup
# (xav-amir-tsv-frame-idx, so it reads the function's own slot), and r is dead after every such reload, so the parked
# value reaches no use and the spill reads nothing that matters, in whichever block it sits. The x86-64 RA emits such a
# temporary save around a hoisted computation (the `lib/sat_gen.aln` `shuffle` loop preheader parks rcx in `[rbp-80]`
# below its 5 GC slots, just after the stack-guard block), and counting it as a read made a tail caller's dead,
# clobbered rcx an argument.
# local
def xav_amir_tsv_save_p(imap: XaiInstVec, si: int, off: int, r: int, ngc: int) -> bool:
    n = al_len(imap)
    hi = xav_amir_tsv_gc_hi(imap, 0, n, ngc)
    return (
        (
            (
                (
                    lambda lmap:
                        (
                            lambda fs:
                                (
                                    (
                                        xav_amir_tsv_reloads_dead_p(imap, al_wrap((fs + 1)), n, off, r, lmap, xav_amir_tsv_ret_mask(imap, 0, n, 0), None)
                                        if al_truthy(xav_amir_tsv_slot_ok_p(imap, 0, n, si, off, r, lmap))
                                        else None
                                    )
                                    if (fs >= 0)
                                    else None
                                )
                        )(xav_amir_tsv_frame_idx(imap, 1, si, lmap, -1))
                )(xav_amir_tsv_lbl_idx(imap, 0, n, {}))
                if (off <= al_wrap((-8 * al_wrap((hi + 2)))))
                else None
            )
            if al_num_eq((off & 7), 0)
            else None
        )
        if (hi >= 0)
        else None
    )

# Summarize block `[idx, end)` for conservative live-on-entry GPR reads (mask 53199: every GPR but rsp/rbp/r12/r13):
# `(values use-mask def-mask user-callees)` where each user callee is `(tgt . avail)`, `avail` the registers the
# block has not yet defined at the transfer. Only full writes define a register (cmov, setcc, bsf/bsr, partial and
# implicit writes never do), and so do the two pairs that never read their destination: setcc + movzx and bsf/bsr +
# cmove (xav-amir-bsx-cmove-p); a frame spill feeding a trap-only leaf successor (`trap-succ`), a pure ISR prologue
# callee-save restored only in epilogue tails, or a spill whose reloads all leave the register dead
# (xav-amir-tsv-save-p) is no use. A multi-value count store `(71 216 r)` or `(150 216 K)` uses the
# rdx/rcx/r8 registers its count returns (all three when the count is not an adjacent constant), since a caller reads
# them as values after the call.
# local
def xav_amir_blk_arg_sum(imap: XaiInstVec, idx: int, end: int, l2b: XaiStrIntMap, is_jtbl: bool, trap_succ: bool, entry_p: bool, ngc: int, used: int, defd: int, callees: list[Any]):
    if (idx >= end):
        return (used, defd, callees)
    else:
        ins = al_at(imap, idx)
        op = head(ins)
        avail = (53199 & (defd ^ 65535))
        __xar_case_k = op
        if al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            if (xav_lbl_key((xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else xav_i1(ins))) in l2b):
                return xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees)
            else:
                return xav_amir_blk_arg_xfer(imap, ins, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60):
            return xav_amir_blk_arg_xfer(imap, ins, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 21):
            return xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (1 & avail)), defd, callees)
        elif al_equal(__xar_case_k, 18):
            if (al_num_eq(al_wrap((idx + 20)), end) and
                al_truthy(xav_amir_catch_arena_unwind_p(imap, idx, end))):
                return ((used | (512 & avail)), defd, callees)
            else:
                return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 4):
            if (al_num_eq(al_wrap((idx + 11)), end) and al_truthy(xav_amir_catch_ret_tail_p(imap, idx, end))):
                k = xav_i2(ins)
                rm = (902 if (k >= 4) else (646 if al_num_eq(k, 3) else 644))
                return ((used | (rm & avail)), defd, callees)
            else:
                return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 71):
            if al_equal(xav_i1(ins), 216):
                r = xav_i2(ins)
                prv = (al_at(imap, al_wrap((idx - 1))) if (idx > 0) else None)
                k = (
                    xav_i2(prv)
                    if (pairp(prv) and
                        al_num_eq(head(prv), 4) and
                        al_equal(xav_i1(prv), r) and
                        al_truthy(fixnump(xav_i2(prv))))
                    else 4
                )
                rm = (xav_bitm(r) | xav_amir_mv_need_mask(k))
                return xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), defd, callees)
            else:
                return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 150):
            if al_equal(xav_i1(ins), 216):
                iv = xav_i2(ins)
                rm = xav_amir_mv_need_mask((iv if al_truthy(fixnump(iv)) else 4))
                return xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), defd, callees)
            else:
                return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 140):
            if ((al_wrap((idx + 1)) < end) and
                al_truthy(xav_amir_setcc_zext_p(al_at(imap, al_wrap((idx + 1))), ins))):
                return xav_amir_blk_arg_sum(imap, al_wrap((idx + 2)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, (defd | (xav_bitm(xav_i2(ins)) & 53199)), callees)
            else:
                return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 139):
            if ((al_wrap((idx + 1)) < end) and
                al_truthy(xav_amir_bsx_cmove_p(al_at(imap, al_wrap((idx + 1))), ins))):
                rm = (xav_bitm(xav_i2(ins)) | xav_bitm(nth(3, al_at(imap, al_wrap((idx + 1))))))
                return xav_amir_blk_arg_sum(imap, al_wrap((idx + 2)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), (defd | (xav_bitm(xav_i1(ins)) & 53199)), callees)
            else:
                return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        elif al_equal(__xar_case_k, 3):
            if (al_equal(xav_i1(ins), 5) and
                (al_truthy(trap_succ) or
                    (al_truthy(fixnump(xav_i2(ins))) and
                        al_truthy(fixnump(xav_i3(ins))) and
                        (not al_num_eq((xav_bitm(xav_i3(ins)) & 4038), 0)) and
                        ((al_truthy(entry_p) and
                                al_truthy(xav_amir_isr_pro_ok_p(imap, 0, idx, xav_i2(ins))) and
                                al_truthy(xav_amir_isr_slot_ok_p(imap, al_wrap((idx + 1)), al_len(imap), idx, xav_i2(ins), xav_i3(ins), None))) or
                            ((not al_num_eq((xav_bitm(xav_i3(ins)) & avail), 0)) and
                                al_truthy(xav_amir_tsv_save_p(imap, idx, xav_i2(ins), xav_i3(ins), ngc))))))):
                return xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees)
            else:
                return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
        else:
            return xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)

# xav-amir-blk-arg-sum step for a non-local transfer (xav-amir-xfer-arg-use): its argument uses, return-register
# definitions and user callee edge.
# local
def xav_amir_blk_arg_xfer(imap: XaiInstVec, ins: list[Any], idx: int, end: int, l2b: XaiStrIntMap, is_jtbl: bool, trap_succ: bool, entry_p: bool, ngc: int, used: int, defd: int, callees: list[Any], avail: int):
    rm, dm, callee = xav_amir_xfer_arg_use(imap, ins, idx, is_jtbl)
    return xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), (defd | (dm & 53199)), (callees if (callee is None) else cons(cons(callee, avail), callees)))

# xav-amir-blk-arg-sum step for any other instruction: its GPR reads are uses, and only a full write (never cmov,
# setcc, bsf/bsr or syscall) defines its destination.
# local
def xav_amir_blk_arg_plain(imap: XaiInstVec, ins: list[Any], op: int, idx: int, end: int, l2b: XaiStrIntMap, is_jtbl: bool, trap_succ: bool, entry_p: bool, ngc: int, used: int, defd: int, callees: list[Any], avail: int):
    rm, wm, _xr, _xw = xav_amir_rw_masks(ins)
    full_w = al_bool((not (al_num_eq(op, 76) or
        al_num_eq(op, 140) or
        al_num_eq(op, 78) or
        al_num_eq(op, 139) or
        al_num_eq(op, 53))))
    return xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), ((defd | (wm & 53199)) if al_truthy(full_w) else defd), callees)

# Summarize every block `b` in `[b, nb)` of one MIR function into `!vec` slot `b` = `(vec use-mask def-mask succs callees)`.
# local
# !unique: acc: (!vec any)
def xav_amir_fn_arg_blks(b: int, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str, ngc: int, has_jtbl: bool, jtbl_map: XaiJtblMap, acc: list[Any], acyc: bool, cl: list[Any]):
    if (b >= nb):
        return (True, acc, acyc, cl)
    else:
        succs, is_jtbl, err, _dt = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jtbl_map)
        if (not (err is None)):
            return xav_amir_fn_arg_blks(al_wrap((b + 1)), nb, bmap, imap, llist, l2b, fn_name, ngc, has_jtbl, jtbl_map, map_put(acc, b, [53199, 0, None, None]), acyc, cl)
        else:
            br = al_at(bmap, b)
            trap_succ = (
                (
                    (
                        lambda sbr:
                            xav_amir_trap_leaf_blk_p(imap, head(sbr), tail(sbr), None)
                    )(al_at(bmap, head(succs)))
                    if (tail(succs) is None)
                    else None
                )
                if pairp(succs)
                else None
            )
            u, d, cs = xav_amir_blk_arg_sum(imap, head(br), tail(br), l2b, is_jtbl, trap_succ, al_bool(al_num_eq(b, 0)), ngc, 0, 0, None)
            return xav_amir_fn_arg_blks(al_wrap((b + 1)), nb, bmap, imap, llist, l2b, fn_name, ngc, has_jtbl, jtbl_map, map_put(acc, b, [u, d, succs, cs]), (xav_amir_succs_after_p(succs, b) if al_truthy(acyc) else None), (
                lambda cl1:
                    (cons(fn_name, cl1) if al_truthy(xav_amir_has_blk_p(succs, 0)) else cl1)
            )((cl if (cs is None) else xav_amir_cs_tgts(cs, cl))))

# True when block id `k` is in `succs`.
# local
def xav_amir_has_blk_p(succs: XaiIntList, k: int) -> bool:
    if (succs is None):
        return None
    elif al_num_eq(head(succs), k):
        return True
    else:
        return xav_amir_has_blk_p(tail(succs), k)

# True when every successor block id in `succs` is greater than `b` (no back edge or self loop).
# local
def xav_amir_succs_after_p(succs: XaiIntList, b: int) -> bool:
    if (succs is None):
        return True
    elif (head(succs) <= b):
        return None
    else:
        return xav_amir_succs_after_p(tail(succs), b)

# Live-on-entry mask of block 0 under the current callee masks using a flat `!i64-vec` (slot `nb` = changed flag).
# local
def xav_amir_fn_live_in(nb: int, bsum: list[Any], masks: XaiStrIntMap, acyc: bool) -> int:
    if (nb <= 0):
        return 0
    elif al_truthy(acyc):
        return (xav_amir_fn_liveness_pass(al_wrap((nb - 1)), nb, bsum, masks, ([0] * (al_wrap((nb + 1))))))[0]
    else:
        return xav_amir_fn_liveness_fix(nb, bsum, masks, ([0] * (al_wrap((nb + 1)))), al_wrap((24 + nb)))

# Union the live-in masks `lin` (borrowed `&i64-vec`) of successor blocks `succs`.
# local
def xav_amir_succ_live_or(succs: XaiIntList, lin: Sequence[int], acc: int) -> int:
    if (succs is None):
        return acc
    else:
        return xav_amir_succ_live_or(tail(succs), lin, (acc | al_vec_ref(lin, head(succs))))

# Fold the current callee masks `masks` over one block's `(tgt . avail)` callee list.
# local
def xav_amir_arg_edges_or(cs: list[Any], masks: XaiStrIntMap, acc: int) -> int:
    if (cs is None):
        return acc
    else:
        c = head(cs)
        return xav_amir_arg_edges_or(tail(cs), masks, (acc | (al_map_get_or(masks, head(c), 53199) & tail(c))))

# One in-place backward liveness pass over blocks `b` down to 0 on `!i64-vec` `lin` (sets `lin[nb] = 1` on change).
# local
# !unique: lin: !i64-vec, -> !i64-vec
def xav_amir_fn_liveness_pass(b: int, nb: int, bsum: list[Any], masks: XaiStrIntMap, lin: list[int]) -> list[int]:
    if (b < 0):
        return lin
    else:
        v = al_at(bsum, b)
        cs = al_at(v, 3)
        u = (al_at(v, 0) if (cs is None) else xav_amir_arg_edges_or(cs, masks, al_at(v, 0)))
        nv = (u | (xav_amir_succ_live_or(al_at(v, 2), lin, 0) & (53199 & (al_at(v, 1) ^ 65535))))
        ov = al_vec_ref(lin, b)
        if al_num_eq(nv, ov):
            return xav_amir_fn_liveness_pass(al_wrap((b - 1)), nb, bsum, masks, lin)
        else:
            return xav_amir_fn_liveness_pass(al_wrap((b - 1)), nb, bsum, masks, i64_vec_set(i64_vec_set(lin, b, nv), nb, 1))

# Iterate intra-procedural liveness to its fixed point in place on `!i64-vec` and return block 0's live-in mask.
# local
# !unique: lin: !i64-vec
def xav_amir_fn_liveness_fix(nb: int, bsum: list[Any], masks: XaiStrIntMap, lin: list[int], steps: int) -> int:
    if (steps <= 0):
        return 53199
    else:
        lin2: list[int] = xav_amir_fn_liveness_pass(al_wrap((nb - 1)), nb, bsum, masks, i64_vec_set(lin, nb, 0))  # !unique
        if al_num_eq(al_vec_ref(lin2, nb), 1):
            return xav_amir_fn_liveness_fix(nb, bsum, masks, lin2, al_wrap((steps - 1)))
        else:
            return lin2[0]

# True when some block in `[b, nb)` has a user callee.
# local
def xav_amir_fn_has_callees_p(b: int, nb: int, bsum: list[Any]) -> bool:
    if (b >= nb):
        return None
    elif (not (al_at(al_at(bsum, b), 3) is None)):
        return True
    else:
        return xav_amir_fn_has_callees_p(al_wrap((b + 1)), nb, bsum)

# Minimum straight-line MV count over every `ret` of a function and its non-local tail callees: (values k callees);
# an indirect tail jump that is no verified jump-table dispatch, or a tail transfer into the runtime, proves only 1.
# local
def xav_amir_fn_mv_scan(imap: XaiInstVec, i: int, n: int, l2b: XaiStrIntMap, mink: int, tcallees: list[Any]):
    if ((i >= n) or (mink <= 1)):
        return (mink, tcallees)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if al_num_eq(op, 21):
            k = xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), 16, None, None, 0)
            return xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, (k if (k < mink) else mink), tcallees)
        elif (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else xav_i1(ins))
            if ((xav_lbl_key(tgt) in l2b) or al_truthy(xav_trap_label_p(tgt))):
                return xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, tcallees)
            elif (stringp(tgt) and (not al_truthy(string_eq_at(tgt, 0, "rt_")))):
                return xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, cons(tgt, tcallees))
            else:
                return (1, None)
        elif al_num_eq(op, 60):
            _jl, tlbl = xav_amir_jtbl_load_site(imap, 0, al_wrap((i - 1)), xav_i1(ins), 3)
            if (tlbl is None):
                return (1, None)
            else:
                return xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, tcallees)
        else:
            return xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, tcallees)

# Targets of one block's `(tgt . avail)` callee list consed onto `acc`, a self transfer included (a function that
# reads r10 and calls or jumps to itself is a closure-environment sink, xav-amir-env-callers).
# local
def xav_amir_cs_tgts(cs: list[Any], acc) -> list[Any]:
    if (cs is None):
        return acc
    else:
        return xav_amir_cs_tgts(tail(cs), cons(head(head(cs)), acc))

# Per-function pre-pass: index one well-formed MIR function entry (kept in `icache` for xav-amir-verify-fn) and fold
# its argument-liveness block summaries, local live-in mask and MV-count scan into `(masks cfgs mvmap edges)`, and
# its references to other user functions (direct transfers, lea-rip entry addresses) and static closure records into
# `xrefs` as `(fn callees erefs crefs)` (xav-amir-env-callers, xav-env-ungrounded, xav-sclo-roots).
# local
def xav_amir_interproc_fn(fe, masks: XaiStrIntMap, cfgs: list[Any], mvmap: XaiStrIntMap, edges: list[Any], icache: dict[Any, Any], xrefs: list[Any]):
    fn_name = str(nth(0, fe))
    idx_res = xav_index_fn(nth(4, fe))
    n = nth(0, idx_res)
    imap = nth(1, idx_res)
    bmap = nth(2, idx_res)
    nb = nth(3, idx_res)
    l2b = nth(4, idx_res)
    llist = nth(5, idx_res)
    has_jtbl = al_bool(al_num_eq(xav_list_len(fe), 6))
    jmap = (
        (
            lambda jok, _je, jm, _cl:
                (jm if al_truthy(jok) else {})
        )(*(xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, {}, {})))
        if al_truthy(has_jtbl)
        else {}
    )
    ok_s, bsum, acyc, cl = xav_amir_fn_arg_blks(0, nb, bmap, imap, llist, l2b, fn_name, nth(1, fe), has_jtbl, jmap, ([None] * nb), True, None)
    mk, tcs = xav_amir_fn_mv_scan(imap, 0, n, l2b, 5, None)
    m0 = (xav_amir_fn_live_in(nb, bsum, masks, acyc) if al_truthy(ok_s) else 53199)
    init_k = (1 if (mk <= 1) else ((1 if (tcs is None) else 4) if (mk > 4) else mk))
    er = nth(9, idx_res)
    cr = nth(10, idx_res)
    return (map_put(masks, fn_name, m0), (
        cons([fn_name, nb, bsum, acyc], cfgs)
        if (al_truthy(ok_s) and al_truthy(xav_amir_fn_has_callees_p(0, nb, bsum)))
        else cfgs
    ), (map_put(mvmap, fn_name, init_k) if (init_k > 1) else mvmap), (cons(cons(fn_name, tcs), edges) if ((init_k > 1) and (not (tcs is None))) else edges), map_put(icache, fn_name, idx_res), (
        xrefs
        if ((cl is None) and (er is None) and (cr is None))
        else cons([fn_name, cl, er, cr], xrefs)
    ))

# Run the Analysis 1 bounds check (xav-amir-fn-bounds-err with the local labels of `llmaps`, rt context `bx` =
# `(fn-entries code-lbls strict-p)`) and then xav-amir-interproc-fn over every function entry in order, so each
# function's code is walked while it is cache-hot and the summaries only ever read operands that passed the check:
# (values berr masks cfgs mvmap edges icache xrefs), berr the first bounds error (the walk stops there).
# local
def xav_amir_interproc_init(fents: list[Any], llmaps: list[Any], bx: list[Any], masks: XaiStrIntMap, cfgs: list[Any], mvmap: XaiStrIntMap, edges: list[Any], icache: dict[Any, Any], xrefs: list[Any]):
    if (fents is None):
        return (None, masks, cfgs, mvmap, edges, icache, xrefs)
    else:
        berr = xav_amir_fn_bounds_err(
            head(fents),
            (head(llmaps) if pairp(llmaps) else None),
            nth(0, bx),
            nth(1, bx),
            nth(2, bx),
            (nth(3, bx) if (xav_list_len(bx) >= 4) else None)
        )
        if (not (berr is None)):
            return (berr, masks, cfgs, mvmap, edges, icache, xrefs)
        else:
            m1, c1, v1, e1, i1, x1 = xav_amir_interproc_fn(head(fents), masks, cfgs, mvmap, edges, icache, xrefs)
            return xav_amir_interproc_init(tail(fents), (tail(llmaps) if pairp(llmaps) else None), bx, m1, c1, v1, e1, i1, x1)

# One inter-procedural least-fixed-point pass of the argument masks over the summaries `cfgs`: (values masks chg).
# local
def xav_amir_arg_masks_pass(cfgs: list[Any], masks: XaiStrIntMap, chg: bool):
    if (cfgs is None):
        return (masks, chg)
    else:
        e = head(cfgs)
        fn = nth(0, e)
        ov = al_map_get_or(masks, fn, 0)
        nv = (ov | xav_amir_fn_live_in(nth(1, e), nth(2, e), masks, nth(3, e)))
        if al_num_eq(nv, ov):
            return xav_amir_arg_masks_pass(tail(cfgs), masks, chg)
        else:
            return xav_amir_arg_masks_pass(tail(cfgs), map_put(masks, fn, nv), True)

# Set every function of `cfgs` to the all-GPR mask 53199 (fail closed when the fixed point is not reached).
# local
def xav_amir_arg_masks_top(cfgs: list[Any], masks: XaiStrIntMap) -> XaiStrIntMap:
    if (cfgs is None):
        return masks
    else:
        return xav_amir_arg_masks_top(tail(cfgs), map_put(masks, nth(0, head(cfgs)), 53199))

# Iterate the argument masks to their least fixed point; each pass grows some mask by a bit, so 16 bits per function
# plus one bound it, and an unconverged result fails closed to 53199 for every function with callees.
# local
def xav_amir_arg_masks_fix(cfgs: list[Any], masks: XaiStrIntMap, steps: int) -> XaiStrIntMap:
    if (steps <= 0):
        return xav_amir_arg_masks_top(cfgs, masks)
    else:
        m2, chg = xav_amir_arg_masks_pass(cfgs, masks, None)
        if al_truthy(chg):
            return xav_amir_arg_masks_fix(cfgs, m2, al_wrap((steps - 1)))
        else:
            return m2

# Minimum MV count over the tail callees `tcs` (an unknown callee counts as 1).
# local
def xav_amir_mv_min_tcs(tcs: list[Any], mvmap: XaiStrIntMap, acc: int) -> int:
    if ((tcs is None) or (acc <= 1)):
        return acc
    else:
        ck = al_map_get_or(mvmap, head(tcs), 1)
        return xav_amir_mv_min_tcs(tail(tcs), mvmap, (ck if (ck < acc) else acc))

# One greatest-fixed-point pruning pass of `fn-mv-min` over the tail-call edges: (values mvmap chg).
# local
def xav_amir_mv_min_pass(edges: list[Any], mvmap: XaiStrIntMap, chg: bool):
    if (edges is None):
        return (mvmap, chg)
    else:
        e = head(edges)
        fn = head(e)
        ov = al_map_get_or(mvmap, fn, 1)
        nv = xav_amir_mv_min_tcs(tail(e), mvmap, ov)
        if al_num_eq(nv, ov):
            return xav_amir_mv_min_pass(tail(edges), mvmap, chg)
        else:
            return xav_amir_mv_min_pass(tail(edges), (map_del(mvmap, fn) if (nv <= 1) else map_put(mvmap, fn, nv)), True)

# Iterate `fn-mv-min` pruning to convergence; an unconverged result fails closed to the empty map (every count 1).
# local
def xav_amir_mv_min_fix(edges: list[Any], mvmap: XaiStrIntMap, steps: int) -> XaiStrIntMap:
    if (steps <= 0):
        return {}
    else:
        m2, chg = xav_amir_mv_min_pass(edges, mvmap, None)
        if al_truthy(chg):
            return xav_amir_mv_min_fix(edges, m2, al_wrap((steps - 1)))
        else:
            return m2

# Seed every function of the dump with mask 0 (the least-fixed-point bottom); callees outside the dump default to 53199.
# It runs before the bounds check of xav-amir-interproc-init, so a malformed (non-list) entry is skipped here.
# local
def xav_amir_arg_masks_seed(fents: list[Any], masks: XaiStrIntMap) -> XaiStrIntMap:
    if (not pairp(fents)):
        return masks
    elif (not pairp(head(fents))):
        return xav_amir_arg_masks_seed(tail(fents), masks)
    else:
        return xav_amir_arg_masks_seed(tail(fents), map_put(masks, str(nth(0, head(fents))), 0))

# True when `masks` marks user function `lbl` of this dump as reading r10 on entry (live-on-entry bit 1024).
# local
def xav_amir_reads_r10_p(lbl, masks: XaiStrIntMap) -> bool:
    return (
        stringp(lbl) and
        (al_bool((lbl in masks)) and al_bool((not al_num_eq((masks.get(lbl) & 1024), 0))))
    )

# True when some target in `ts` reads r10 on entry (xav-amir-reads-r10-p).
# local
def xav_amir_any_r10_reader_p(ts: list[Any], masks: XaiStrIntMap) -> bool:
    if (ts is None):
        return None
    elif al_truthy(xav_amir_reads_r10_p(head(ts), masks)):
        return True
    else:
        return xav_amir_any_r10_reader_p(tail(ts), masks)

# Functions of the `(fn callees erefs)` references `xrefs` with a direct transfer (a self transfer included) into
# an r10-reading closure body under the final masks: CFI sinks, so their CFI words are tracked (xav-amir-verify-fn).
# local
def xav_amir_env_callers(xrefs: list[Any], masks: XaiStrIntMap, callers: XaiStrSet) -> XaiStrSet:
    if (xrefs is None):
        return callers
    else:
        x = head(xrefs)
        return xav_amir_env_callers(tail(xrefs), masks, (
            map_put(callers, nth(0, x), True)
            if al_truthy(xav_amir_any_r10_reader_p(nth(1, x), masks))
            else callers
        ))

# Reference graph `(fn . targets)` of every function entry of `fents`, the targets its direct transfers name and the
# entries whose exact address it takes (the `xrefs` of xav-amir-interproc-fn), for xav-env-ungrounded.
# local
def xav_amir_env_adjl(fents: list[Any], xm: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (not pairp(fents)):
        return acc
    else:
        fn = (str(nth(0, head(fents))) if pairp(head(fents)) else "")
        return xav_amir_env_adjl(tail(fents), xm, cons(cons(fn, al_map_get_or(xm, fn, None)), acc))

# Map from each function of `xrefs` to its callee and entry-address targets.
# local
def xav_amir_xrefs_map(xrefs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xrefs is None):
        return m
    else:
        x = head(xrefs)
        return xav_amir_xrefs_map(tail(xrefs), map_put(m, nth(0, x), xav_append_fast(nth(1, x), nth(2, x))))

# Functions of `fents` that read r10 on entry (xav-amir-reads-r10-p), as a set.
# local
def xav_amir_r10_readers(fents: list[Any], masks: XaiStrIntMap, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(fents)):
        return acc
    else:
        fn = (str(nth(0, head(fents))) if pairp(head(fents)) else "")
        return xav_amir_r10_readers(tail(fents), masks, (map_put(acc, fn, True) if al_truthy(xav_amir_reads_r10_p(fn, masks)) else acc))

# True when `lbl` names the program's synthetic top-level entry, which the runtime start code calls by name
# (`xfn___air_top_init*`, or the XAO `xa_top_*` / `xfn_xa_top_*` init of an object module).
def xav_amir_top_entry_lbl_p(lbl) -> bool:
    return (
        (
            True
            if (string_find(lbl, "__air_top_init", 0) >= 0)
            else al_or(string_eq_at(lbl, 0, "xa_top_"), lambda: string_eq_at(lbl, 0, "xfn_xa_top_"))
        )
        if stringp(lbl)
        else None
    )

# True when `lbl` names an externally callable entry (`xfn:*` bare or object-prefixed, non-lambda `<objpfx>xfn_*`,
# or C-ABI `alien_*`) whose entry or 0-capture static closure record another unit or C caller may invoke without a
# verified closure environment (matching the cross-unit complement of xav-sclo-same-unit-p).
def xav_env_ext_entry_p(lbl) -> bool:
    return (
        al_or(
            xav_amir_user_ns_p(lbl, "xfn:"),
            lambda: al_or(
                xav_str_starts_with_p(lbl, "alien_"),
                lambda: (
                    (
                        al_bool((not al_truthy(xav_amir_user_ns_p(lbl, "xfn_lam_"))))
                        if al_truthy(xav_amir_user_ns_p(lbl, "xfn_"))
                        else None
                    )
                    if (xav_amir_objpfx_len(lbl) > 0)
                    else None
                )
            )
        )
        if stringp(lbl)
        else None
    )

# True when another Tier A unit may branch to, call, or take the entry address of undefined code label `lbl`:
# an externally callable Alien entry (xav-env-ext-entry-p), never a C-ABI `alien_*` wrapper, `rt_*`, or a
# runtime-reserved namespace. Exact caller-side dual of xav-env-ext-entry-p.
def xav_env_ext_call_p(lbl) -> bool:
    return (
        (
            (
                (xav_env_ext_entry_p(lbl) if (not al_truthy(xav_amir_rt_reserved_lbl_p(lbl))) else None)
                if (not al_truthy(xav_str_starts_with_p(lbl, "alien_")))
                else None
            )
            if (not al_truthy(xav_str_starts_with_p(lbl, "rt_")))
            else None
        )
        if stringp(lbl)
        else None
    )

# True when `lbl` may be defined as a function entry in an AArch64 MIR dump: user code namespaces (`xfn_*` / `xfn:*`,
# bare or behind an XAO object prefix), or (only for Tier B `a64-alien-s` Layer-0 leaf modules, `s-mode-p`) non-data,
# non-local identifiers; never `rt_*`, runtime-reserved namespaces, or C/M4b trampolines (`main`, `alien_*`).
def xav_a64_fn_lbl_ok_p(lbl, s_mode_p: bool) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xav_a64_data_lbl_p(lbl)))) and
                                al_bool((not al_truthy(xav_a64_local_lbl_p(lbl))))
                            )
                            if al_truthy(s_mode_p)
                            else al_or(xav_amir_user_ns_p(lbl, "xfn_"), lambda: xav_amir_user_ns_p(lbl, "xfn:"))
                        )
                        if (not al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl)))
                        else None
                    )
                    if (not al_truthy(xav_amir_rt_reserved_lbl_p(lbl)))
                    else None
                )
                if (not al_truthy(xav_str_starts_with_p(lbl, "rt_")))
                else None
            )
            if (al_len(lbl) > 0)
            else None
        )
        if stringp(lbl)
        else None
    )

# Reverse edges of the reference graph `adjl` (`(fn . targets)` pairs) restricted to the functions of `nset`: a map
# from each such target to its referrers other than itself.
# local
def xav_env_rev(adjl: list[Any], nset: XaiStrSet, rev: dict[Any, Any]) -> dict[Any, Any]:
    if (adjl is None):
        return rev
    else:
        return xav_env_rev(tail(adjl), nset, xav_env_rev_tgts(tail(head(adjl)), head(head(adjl)), nset, rev))

# xav-env-rev over the targets `ts` of function `fn`.
# local
def xav_env_rev_tgts(ts: list[Any], fn, nset: XaiStrSet, rev: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(ts)):
        return rev
    elif (al_equal(head(ts), fn) or (not (head(ts) in nset))):
        return xav_env_rev_tgts(tail(ts), fn, nset, rev)
    else:
        return xav_env_rev_tgts(tail(ts), fn, nset, map_put(rev, head(ts), cons(fn, al_map_get_or(rev, head(ts), None))))

# True when every label of `ls` is in `m`.
# local
def xav_env_all_in_p(ls: list[Any], m) -> bool:
    if (ls is None):
        return True
    elif (not (head(ls) in m)):
        return None
    else:
        return xav_env_all_in_p(tail(ls), m)

# One pass of the dead-lambda greatest fixed point over the lambda names `ls`: drop from `dead` every lambda with a
# referrer outside `dead`; (values dead changed).
# local
def xav_env_dead_pass(ls: list[Any], rev: dict[Any, Any], dead: XaiStrSet, chg: bool) -> tuple[XaiStrSet, bool]:
    if (ls is None):
        return (dead, chg)
    elif ((head(ls) in dead) and
        (not al_truthy(xav_env_all_in_p(al_map_get_or(rev, head(ls), None), dead)))):
        return xav_env_dead_pass(tail(ls), rev, map_del(dead, head(ls)), True)
    else:
        return xav_env_dead_pass(tail(ls), rev, dead, chg)

# Iterate xav-env-dead-pass until no lambda leaves `dead` (at most one pass per lambda plus one).
# local
def xav_env_dead_fix(ls: list[Any], rev: dict[Any, Any], dead: XaiStrSet, k: int) -> XaiStrSet:
    d2, chg = xav_env_dead_pass(ls, rev, dead, None)
    if (al_truthy(chg) and (k > 0)):
        return xav_env_dead_fix(ls, rev, d2, al_wrap((k - 1)))
    else:
        return d2

# Forward closure of the grounded set `g` from the worklist `wl` over the reference map `adj`.
# local
def xav_env_ground(wl: list[Any], adj: dict[Any, Any], g: XaiStrSet) -> XaiStrSet:
    if (wl is None):
        return g
    else:
        g2, wl2 = xav_env_ground_tgts(al_map_get_or(adj, head(wl), None), g, tail(wl))
        return xav_env_ground(wl2, adj, g2)

# Add the targets `ts` not yet in `g` to `g` and to the worklist `wl`: (values g wl).
# local
def xav_env_ground_tgts(ts: list[Any], g: XaiStrSet, wl: list[Any]) -> tuple[XaiStrSet, list[Any]]:
    if (not pairp(ts)):
        return (g, wl)
    elif (head(ts) in g):
        return xav_env_ground_tgts(tail(ts), g, wl)
    else:
        return xav_env_ground_tgts(tail(ts), map_put(g, head(ts), True), cons(head(ts), wl))

# Environment readers of the reference graph `adjl` (`(fn . targets)` for every function of the dump) with no verified
# producer: maps each refused reader name (`readers`) to `t` when it is the named program entry
# (xav-amir-top-entry-lbl-p), an externally callable entry (xav-env-ext-entry-p), or ungrounded (no non-reader outside
# the dead lambdas reaches it, unless dead itself), and to `'wp-top` when it is a locally grounded bare whole-program
# top-level function (`xfn_*` outside `xfn_lam_*`, which the host can enter via its static closure record or C/lib
# trampoline). O(V + E) apart from the dead-lambda fixpoint.
def xav_env_ungrounded(adjl: list[Any], readers: XaiStrSet) -> dict[Any, Any]:
    nset = xav_list_fold((lambda acc, c: map_put(acc, head(c), True)), {}, adjl)
    adj = xav_list_fold((lambda acc, c: map_put(acc, head(c), tail(c))), {}, adjl)
    rev = xav_env_rev(adjl, nset, {})
    lams = xav_list_fold(
        (lambda acc, c: (cons(head(c), acc) if al_truthy(xav_amir_user_ns_p(head(c), "xfn_lam_")) else acc)),
        None,
        adjl
    )
    dead = xav_env_dead_fix(lams, rev, xav_list_fold((lambda acc, l: map_put(acc, l, True)), {}, lams), al_wrap((xav_list_len(lams) + 1)))
    seeds = xav_list_fold(
        (lambda acc, c: (acc if ((head(c) in readers) or (head(c) in dead)) else cons(head(c), acc))),
        None,
        adjl
    )
    g = xav_env_ground(seeds, adj, xav_list_fold((lambda acc, l: map_put(acc, l, True)), {}, seeds))
    return xav_list_fold(
        (lambda acc, c: (
            lambda fn:
                (acc if (not (fn in readers)) else (map_put(acc, fn, True) if (al_truthy(xav_amir_top_entry_lbl_p(fn)) or
                    al_truthy(xav_env_ext_entry_p(fn)) or
                    ((not (fn in g)) and (not (fn in dead)))) else (map_put(acc, fn, sym("wp-top")) if (al_truthy(xav_amir_user_ns_p(fn, "xfn_")) and
                    (not al_truthy(xav_amir_user_ns_p(fn, "xfn_lam_")))) else acc)))
        )(head(c))),
        {},
        adjl
    )

# True when `lbl` names a static closure record of the user namespace (`xclo_*` / `xclo:*`, bare or behind an object
# prefix, xav-amir-user-ns-p).
def xav_sclo_lbl_p(lbl) -> bool:
    return (
        al_or(xav_amir_user_ns_p(lbl, "xclo_"), lambda: xav_amir_user_ns_p(lbl, "xclo:"))
        if stringp(lbl)
        else None
    )

# Index `k` of the `<digits>` that end `lbl` at `n` when its rest from `i` is `lam_t_<digits>` or
# `lam_f<digits>_<digits>` (a lifted-lambda record), else -1.
# local
def xav_sclo_lam_idx(lbl: str, i: int, n: int) -> int:
    if (not ((al_wrap((i + 5)) < n) and al_truthy(string_eq_at(lbl, i, "lam_")))):
        return -1
    elif al_truthy(string_eq_at(lbl, al_wrap((i + 4)), "t_")):
        k = al_wrap((i + 6))
        if ((k < n) and al_num_eq(xav_amir_digit_end(lbl, k, n), n)):
            return k
        else:
            return -1
    elif al_truthy(string_eq_at(lbl, al_wrap((i + 4)), "f")):
        e = xav_amir_digit_end(lbl, al_wrap((i + 5)), n)
        if ((e > al_wrap((i + 5))) and
            (al_wrap((e + 1)) < n) and
            al_num_eq(al_at(lbl, e), 95) and
            al_num_eq(xav_amir_digit_end(lbl, al_wrap((e + 1)), n), n)):
            return al_wrap((e + 1))
        else:
            return -1
    else:
        return -1

# Function labels static closure record `lbl` may hold under the compiler's naming (the lambda body and, for an
# `xclo_lam_*` record, also the plain `xfn_lam_*` reading, so either spelling is checked), or nil when `lbl` is no
# static closure record (xav-sclo-lbl-p).
def xav_sclo_code_lbls(lbl) -> list[Any]:
    if (not al_truthy(xav_sclo_lbl_p(lbl))):
        return None
    else:
        p = xav_amir_objpfx_len(lbl)
        n = al_len(lbl)
        pf = al_sub(lbl, 0, p)
        rest = al_sub(lbl, al_wrap((p + 5)), n)
        if al_truthy(string_eq_at(lbl, p, "xclo:")):
            return [(pf + "xfn:" + rest)]
        else:
            k = xav_sclo_lam_idx(lbl, al_wrap((p + 5)), n)
            direct = (pf + "xfn_" + rest)
            if (k < 0):
                return [direct]
            else:
                return [(pf + "xfn_lam_" + al_sub(lbl, k, n)), direct]

# First label of `ls` in `m`, or nil.
# local
def xav_sclo_first_in(ls, m):
    if (ls is None):
        return None
    elif (head(ls) in m):
        return head(ls)
    else:
        return xav_sclo_first_in(tail(ls), m)

# True when static closure record `lbl` must hold a function of the dump itself: any lambda record (`<pfx>xclo_lam_*`,
# since the entire lambda namespace is private to its unit and never externally callable) or an unprefixed `xclo_*`
# record. Exact complement of xav-env-ext-entry-p on user static closure records: only non-lambda `<pfx>xclo_*` or
# exported `xclo:` records may name code outside the dump in Tier A.
# local
def xav_sclo_same_unit_p(lbl: str) -> bool:
    p = xav_amir_objpfx_len(lbl)
    return (
        (True if al_num_eq(p, 0) else string_eq_at(lbl, p, "xclo_lam_"))
        if al_truthy(string_eq_at(lbl, p, "xclo_"))
        else None
    )

# Why the dump may not materialize static closure record `lbl`, or nil: its function (xav-sclo-code-lbls) reads the
# closure environment register `env` on entry (`readers`), or it is none of the dump's functions `fns` while the record
# is a same-unit one (xav-sclo-same-unit-p) or Tier B (`strict-p`) is on. In Tier A a top-level record of another unit
# names an externally callable entry (xav-env-ext-entry-p), which that unit forbids from reading the environment.
def xav_sclo_err(lbl, fns, readers: XaiStrSet, env: str, strict_p: bool) -> str | None:
    cs = xav_sclo_code_lbls(lbl)
    rd = xav_sclo_first_in(cs, readers)
    if (cs is None):
        return None
    elif (not (rd is None)):
        return ("static closure record " + lbl + " materialized for " + rd + ", which reads " + env + " as its closure environment (its captured slots lie past the 0-capture static record)")
    elif ((xav_sclo_first_in(cs, fns) is None) and
        (al_truthy(strict_p) or al_truthy(xav_sclo_same_unit_p(lbl)))):
        return ("static closure record " + lbl + " of a function this dump does not define")
    else:
        return None

# First refusal (xav-sclo-err) among the static closure labels `ls` (a function's lea-rip `(idx . lbl)` records when
# `pairs`, else its AArch64 transfer and `adr-lbl` targets, of which only static closure records count), or nil.
# local
def xav_sclo_first_err(ls: list[Any], pairs: bool, fns, readers: XaiStrSet, env: str, strict_p: bool) -> str | None:
    if (ls is None):
        return None
    else:
        l = (tail(head(ls)) if al_truthy(pairs) else head(ls))
        e = (
            xav_sclo_err(l, fns, readers, env, strict_p)
            if (stringp(l) and (string_find(l, "xclo", 0) >= 0))
            else None
        )
        if (e is None):
            return xav_sclo_first_err(tail(ls), pairs, fns, readers, env, strict_p)
        elif al_truthy(pairs):
            return ("@" + str(head(head(ls))) + ": " + e)
        else:
            return (": " + e)

# Environment roots `roots` (xav-env-ungrounded) plus every function of `refs` (`(fn . labels)` pairs, see
# xav-sclo-first-err) that materializes a refused static closure record, mapped to its diagnostic suffix; a function
# already rejected as a root keeps that diagnostic (xav-amir-verify-fn, xav-a64-verify-fns-loop report both after
# the function's own body verifies).
def xav_sclo_roots(refs: list[Any], pairs: bool, fns, readers: XaiStrSet, env: str, strict_p: bool, roots) -> dict[Any, Any]:
    if (refs is None):
        return roots
    else:
        fn = head(head(refs))
        e = (
            None
            if (fn in roots)
            else xav_sclo_first_err(tail(head(refs)), pairs, fns, readers, env, strict_p)
        )
        return xav_sclo_roots(tail(refs), pairs, fns, readers, env, strict_p, (roots if (e is None) else map_put(roots, fn, e)))

# Module-wide Analysis 1 bounds check fused with the inter-procedural summaries of a dump whose shape and labels
# passed (xav-amir-dump-pre; `llmaps` its local label maps, `bx` = `(fn-entries code-lbls strict-p)`): (values berr
# fn-amasks fn-mv-min icache env-callers env-roots env-ext), berr nil or the first bounds error (then no summary is
# used), `icache` each function's xav-index-fn result, reused by xav-amir-verify-fn instead of indexing the function
# twice, `env-callers` (xav-amir-env-callers), `env-roots` the r10 readers with no verified producer
# (xav-env-ungrounded, value t) plus the functions materializing a refused static closure record (xav-sclo-roots,
# value its diagnostic), and `env-ext` each r10 reader's capture extent (xav-amir-env-extents).
def xav_amir_compute_interproc(fents: list[Any], llmaps: list[Any], bx: list[Any]) -> tuple[str | None, XaiStrIntMap, XaiStrIntMap, dict[Any, Any], XaiStrSet, dict[Any, Any], XaiStrIntMap]:
    berr, masks0, cfgs, mvmap, edges, icache, xrefs = xav_amir_interproc_init(fents, llmaps, bx, xav_amir_arg_masks_seed(fents, {}), None, {}, None, {}, None)
    if (not (berr is None)):
        return (berr, {}, {}, {}, {}, {}, {})
    else:
        nf = xav_list_len(fents)
        masks = (
            masks0
            if (cfgs is None)
            else xav_amir_arg_masks_fix(cfgs, masks0, al_wrap((2 + al_wrap((16 * nf)))))
        )
        readers = xav_amir_r10_readers(fents, masks, {})
        return (None, masks, (
            mvmap
            if (edges is None)
            else xav_amir_mv_min_fix(edges, mvmap, al_wrap((2 + al_wrap((3 * nf)))))
        ), icache, xav_amir_env_callers(xrefs, masks, {}), xav_sclo_roots(xav_amir_sclo_refs(xrefs, None), True, masks, readers, "r10", nth(2, bx), xav_env_ungrounded(xav_amir_env_adjl(fents, xav_amir_xrefs_map(xrefs, {}), None), readers)), (
            {}
            if al_num_eq(al_len(readers), 0)
            else xav_amir_env_extents(fents, readers, icache, masks, {})
        ))

# `(fn . crefs)` pairs of the functions of `xrefs` (`(fn callees erefs crefs)`) that materialize static closure records.
# local
def xav_amir_sclo_refs(xrefs: list[Any], acc: list[Any]) -> list[Any]:
    if (xrefs is None):
        return acc
    else:
        x = head(xrefs)
        return xav_amir_sclo_refs(tail(xrefs), (acc if (nth(3, x) is None) else cons(cons(nth(0, x), reverse(nth(3, x))), acc)))

# Capture extent no allocation satisfies (an environment read at an unknown offset, or escaping): fail closed.
def xav_env_unbounded() -> int:
    return 1073741824

# Byte offset of an environment-derived pointer whose offset is unknown (xav-env-acc-ext makes any access unbounded).
# local
def xav_env_unk() -> int:
    return 1099511627776

# Extent `ext` widened by an access of `w` bytes at byte offset `a` from the tagged environment pointer: the head
# `[env - 4, env + 36)` holds no captured slot and slot k covers `[env + 36 + 8k, env + 44 + 8k)`; an access below the
# head or at an unknown or huge offset is unbounded.
# local
def xav_env_acc_ext(ext: int, a: int, w: int) -> int:
    if ((a < -4) or (a >= 1000000000)):
        return xav_env_unbounded()
    elif (al_wrap((a + w)) <= 36):
        return ext
    else:
        k = (al_wrap((al_wrap((a + w)) + -29)) >> 3)
        if (k > ext):
            return k
        else:
            return ext

# Environment byte offset of GPR `r` in extent state `s` (`(vec mask offsets)` over x0..x30 / rax..r15), or nil.
# local
def xav_env_off(s: list[Any], r):
    if (al_truthy(fixnump(r)) and
        (r >= 0) and
        (r < 31) and
        (not al_num_eq((al_at(s, 0) & xav_bit(r)), 0))):
        return (al_at(s, 1)).get(r)
    else:
        return None

# Extent state `s` with GPR `r` holding an environment pointer at offset `o` (none when `o` is nil); `s` itself when
# nothing changes, so a join that adds nothing is recognized by identity (xav-env-prop).
# local
def xav_env_put(s: list[Any], r: int, o) -> list[Any]:
    b = xav_bit(r)
    if (not (o is None)):
        if al_equal(xav_env_off(s, r), o):
            return s
        else:
            return [(al_at(s, 0) | b), map_put(al_at(s, 1), r, o)]
    elif al_num_eq((al_at(s, 0) & b), 0):
        return s
    else:
        return [(al_at(s, 0) & (b ^ -1)), map_del(al_at(s, 1), r)]

# Extent state `s` with no environment pointer left in the GPRs of mask `k`.
# local
def xav_env_kill(s: list[Any], k: int) -> list[Any]:
    hit = (al_at(s, 0) & k)
    if al_num_eq(hit, 0):
        return s
    else:
        return [(al_at(s, 0) & (hit ^ -1)), xav_a64_del_mask_loop(al_at(s, 1), hit, 0)]

# Extent state `s` with every GPR of mask `m` (from bit `r` up) holding an environment pointer of unknown offset.
# local
def xav_env_unk_mask(s: list[Any], m: int, r: int) -> list[Any]:
    if (al_num_eq(m, 0) or (r >= 31)):
        return s
    elif al_num_eq((m & 1), 0):
        return xav_env_unk_mask(s, (m >> 1), al_wrap((r + 1)))
    else:
        return xav_env_unk_mask(xav_env_put(s, r, xav_env_unk()), (m >> 1), al_wrap((r + 1)))

# Environment offset `o` (nil: none) shifted by the immediate `k`: unknown once it leaves [-10^9, 10^9] (an access there
# is unbounded anyway, xav-env-acc-ext) or `k` is no fixnum, so no chain of shifts walks an unknown offset back.
# local
def xav_env_shift(o, k):
    if (o is None):
        return None
    elif (not (al_truthy(fixnump(k)) and (k < 1000000000) and (k > -1000000000))):
        return xav_env_unk()
    else:
        r = al_wrap((o + k))
        if ((r > 1000000000) or (r < -1000000000)):
            return xav_env_unk()
        else:
            return r

# Join of two environment offsets (a CFG merge or a conditional move): one side's when the other holds none, else
# the common offset or unknown.
# local
def xav_env_join_off(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    elif al_num_eq(a, b):
        return a
    else:
        return xav_env_unk()

# Extent state `a` joined with `b` from GPR `r` up (xav-env-join-off per register of `b`); `a` itself when it already
# covers `b`.
# local
def xav_env_join(a: list[Any], b: list[Any], r: int) -> list[Any]:
    if ((r >= 31) or al_num_eq((al_at(b, 0) >> (r & 63)), 0)):
        return a
    elif al_num_eq((al_at(b, 0) & xav_bit(r)), 0):
        return xav_env_join(a, b, al_wrap((r + 1)))
    else:
        return xav_env_join(xav_env_put(a, r, xav_env_join_off(xav_env_off(a, r), xav_env_off(b, r))), b, al_wrap((r + 1)))

# Merge the post-block state `s` into the in-states `ins-m` of successors `succs`, pushing each that grew onto `wl`.
# local
def xav_env_prop(succs: list[Any], s: list[Any], ins_m: dict[Any, Any], wl: list[Any]) -> tuple[dict[Any, Any], list[Any]]:
    if (succs is None):
        return (ins_m, wl)
    else:
        sb = head(succs)
        old = al_map_get_or(ins_m, sb, None)
        j = (s if (old is None) else xav_env_join(old, s, 0))
        if al_eq(j, old):
            return xav_env_prop(tail(succs), s, ins_m, wl)
        else:
            return xav_env_prop(tail(succs), s, map_put(ins_m, sb, j), cons(sb, wl))

# Extent step of a call (9 call / 59 call-r at `imap[i]`) from `s` (`masks` the live-on-entry masks of the dump's
# functions): the caller-saved GPRs lose their environment pointers, and one passed in a register the callee reads (a
# runtime routine's arguments, xav-amir-rt-use-mask; a user function's live-on-entry mask; a closure call's arguments,
# xav-amir-clo-arity-mask, all six unless an arity guard proves fewer; never r10, whose closure environment only the
# reader itself reads) may come back in the result registers rax, rcx, rdx and r8 at an unknown offset. A call
# through an environment pointer is unbounded.
# local
def xav_env_x_call(ins: list[Any], s: list[Any], ext: int, masks: XaiStrIntMap, imap: XaiInstVec, i: int) -> tuple[list[Any], int]:
    tgt = (xav_i1(ins) if al_num_eq(head(ins), 9) else None)
    use = ((
        xav_amir_clo_arity_mask(imap, al_wrap((i - 1)), xav_i1(ins))
        if al_truthy(fixnump(xav_i1(ins)))
        else 966
    ) if (not stringp(tgt)) else (xav_amir_rt_use_mask(tgt) if al_truthy(string_eq_at(tgt, 0, "rt_")) else (al_map_get_or(masks, tgt, 3015) & 3015)))
    if al_equal(tgt, "rt_x64_wr_slow"):
        if (not (xav_env_off(s, 10) is None)):
            return (s, xav_env_unbounded())
        else:
            return (xav_env_kill(s, 3072), ext)
    elif (al_num_eq(head(ins), 59) and (not (xav_env_off(s, xav_i1(ins)) is None))):
        return (s, xav_env_unbounded())
    elif al_num_eq((al_at(s, 0) & use), 0):
        return (xav_env_kill(s, 4039), ext)
    else:
        return (xav_env_unk_mask(xav_env_kill(s, 4039), 263, 0), ext)

# Environment registers written by non-memory instruction `ins` that reads one: `mov` copies the source's offset,
# `lea d, [b + k]` and `add` / `sub d, imm` shift it, `cmov` joins both sides, and any other write (ALU, setcc,
# partial or implicit, over the fail-closed write superset) may hold an environment-derived word of unknown offset.
# local
def xav_env_x_def(ins: list[Any], op: int, s: list[Any]) -> list[Any]:
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        return xav_env_put(s, xav_i1(ins), xav_env_off(s, xav_i2(ins)))
    elif al_equal(__xar_case_k, 14):
        return xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i2(ins)), xav_i3(ins)))
    elif al_equal(__xar_case_k, 11):
        return xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i1(ins)), xav_i2(ins)))
    elif al_equal(__xar_case_k, 12):
        return xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i1(ins)), (al_wrap((0 - xav_i2(ins))) if al_truthy(fixnump(xav_i2(ins))) else None)))
    elif al_equal(__xar_case_k, 76):
        return xav_env_put(s, xav_i2(ins), xav_env_join_off(xav_env_off(s, xav_i2(ins)), xav_env_off(s, xav_i3(ins))))
    else:
        return xav_env_unk_mask(s, xav_gpr_write_superset(ins), 0)

# GPR mask of the value operand x86-64 store `ins` (opcode `op`, xav-amir-mem-info kinds 3 and 4) writes to memory:
# the source of a qword, partial, exchange or add store, rax too for cmpxchg, so a store of the base register itself
# (`mov [r10 + 36], r10`) still stores that value.
# local
def xav_env_x_store_src(ins: list[Any], op: int) -> int:
    src = (xav_bit(xav_i3(ins)) if al_truthy(fixnump(xav_i3(ins))) else 0)
    __xar_case_k = op
    if al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return src
    elif al_equal(__xar_case_k, 74):
        return (1 | src)
    else:
        return 0

# xav-env-x-step for an instruction reading an environment register (GPR read mask `rm`, write mask `wm`, XMM write
# mask `xw`): an access through one widens the extent (indexed: unbounded), an environment value stored (its own
# base register included, xav-env-x-store-src), pushed, copied block-wise or moved into a vector register is
# unbounded, a memory access defines its destinations with loaded words, and any other instruction derives its writes
# (xav-env-x-def).
# local
def xav_env_x_read(ins: list[Any], op: int, s: list[Any], ext: int, rm: int, wm: int, xw: int) -> tuple[list[Any], int]:
    mk, base, disp, w = xav_amir_mem_info(ins)
    bd = ((fixnump(base) if (mk <= 5) else None) if (mk >= 1) else None)
    bo = (xav_env_off(s, base) if al_truthy(bd) else None)
    vt = (al_at(s, 0) & ((rm & ((xav_bit(base) if al_truthy(bd) else 0) ^ -1)) | (xav_env_x_store_src(ins, op) if (al_num_eq(mk, 3) or al_num_eq(mk, 4)) else 0)))
    ext1 = (xav_env_unbounded() if (al_num_eq(mk, 6) or al_num_eq(mk, 7)) else (ext if (bo is None) else xav_env_acc_ext(ext, xav_env_shift(bo, disp), w)))
    if ((not al_num_eq(vt, 0)) and
        (al_num_eq(mk, 3) or
            al_num_eq(mk, 4) or
            al_num_eq(mk, 5) or
            al_num_eq(op, 17) or
            al_num_eq(op, 18) or
            al_num_eq(op, 71) or
            al_num_eq(op, 54) or
            al_num_eq(op, 55) or
            al_num_eq(op, 243) or
            al_num_eq(op, 244) or
            (not al_num_eq(xw, 0)))):
        return (s, xav_env_unbounded())
    elif (mk >= 1):
        return (xav_env_kill(s, wm), ext1)
    else:
        return (xav_env_x_def(ins, op, s), ext1)

# Extent step of x86-64 instruction `ins` = `imap[i]` from state `s` with extent `ext`: (values state extent).
# local
def xav_env_x_step(ins: list[Any], s: list[Any], ext: int, masks: XaiStrIntMap, imap: XaiInstVec, i: int) -> tuple[list[Any], int]:
    op = head(ins)
    if (al_num_eq(op, 9) or al_num_eq(op, 59)):
        return xav_env_x_call(ins, s, ext, masks, imap, i)
    elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_equal(xav_i1(ins), "rt_x64_wr_slow")):
        return (s, xav_env_unbounded())
    elif al_num_eq(op, 53):
        if al_num_eq((al_at(s, 0) & 1989), 0):
            return (xav_env_kill(s, 2051), ext)
        else:
            return (s, xav_env_unbounded())
    else:
        rm, wm, _xr, xw = xav_amir_rw_masks(ins)
        if al_num_eq((al_at(s, 0) & rm), 0):
            return (xav_env_kill(s, wm), ext)
        else:
            return xav_env_x_read(ins, op, s, ext, rm, wm, xw)

# xav-env-x-step over the instructions `imap[i..e)` of one block; a state without environment pointers stays so.
# local
def xav_env_x_blk(imap: XaiInstVec, i: int, e: int, s: list[Any], ext: int, masks: XaiStrIntMap) -> tuple[list[Any], int]:
    if ((i >= e) or al_num_eq(al_at(s, 0), 0) or (ext >= xav_env_unbounded())):
        return (s, ext)
    else:
        s2, e2 = xav_env_x_step(al_at(imap, i), s, ext, masks, imap, i)
        return xav_env_x_blk(imap, al_wrap((i + 1)), e, s2, e2, masks)

# Worklist of the x86-64 capture extent over the blocks of `cx` = `(vec imap bmap nb l2b llist fn-name has-jtbl
# jtbl-map masks)` (in-states `ins-m`): the extent, unbounded when a reached block's successors are unresolved or `steps`
# runs out.
# local
def xav_env_x_wl(wl: list[Any], ins_m: dict[Any, Any], ext: int, cx: list[Any], steps: int) -> int:
    if (wl is None):
        return ext
    elif ((steps <= 0) or (ext >= xav_env_unbounded())):
        return xav_env_unbounded()
    else:
        b = head(wl)
        br = al_at(al_at(cx, 1), b)
        s2, e2 = xav_env_x_blk(al_at(cx, 0), head(br), tail(br), ins_m.get(b), ext, al_at(cx, 8))
        if al_num_eq(al_at(s2, 0), 0):
            return xav_env_x_wl(tail(wl), ins_m, e2, cx, al_wrap((steps - 1)))
        else:
            succs, _ij, err, _dt = xav_amir_block_succs(
    b,
    al_at(cx, 2),
    al_at(cx, 1),
    al_at(cx, 0),
    al_at(cx, 4),
    al_at(cx, 3),
    al_at(cx, 5),
    al_at(cx, 6),
    al_at(cx, 7)
)
            if (not (err is None)):
                return xav_env_unbounded()
            else:
                m2, wl2 = xav_env_prop(succs, s2, ins_m, tail(wl))
                return xav_env_x_wl(wl2, m2, e2, cx, al_wrap((steps - 1)))

# Capture extent of the x86-64 r10 reader `fe` (its xav-index-fn result `idx-res`, `masks` the dump's live-on-entry
# masks): r10 holds the environment at offset 0 on entry.
# local
def xav_amir_env_extent(fe, idx_res, masks: XaiStrIntMap) -> int:
    fn_name = str(nth(0, fe))
    nb = nth(3, idx_res)
    l2b = nth(4, idx_res)
    has_jtbl = al_bool(al_num_eq(xav_list_len(fe), 6))
    jmap = (
        (
            lambda jok, _je, jm, _cl:
                (jm if al_truthy(jok) else {})
        )(*(xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, {}, {})))
        if al_truthy(has_jtbl)
        else {}
    )
    if (nb <= 0):
        return xav_env_unbounded()
    else:
        return xav_env_x_wl([0], map_put({}, 0, [xav_bit(10), map_put({}, 10, 0)]), 0, [nth(1, idx_res), nth(2, idx_res), nb, l2b, nth(5, idx_res), fn_name, has_jtbl, jmap, masks], al_wrap((64 + al_wrap((40 * nb)))))

# Capture extents of the r10 readers `readers` among the function entries `fents` (their xav-index-fn results in
# `icache`, `masks` the live-on-entry masks), folded into `acc`: rt-tbls slot 12, read by xav-amir-alloc-clo-err.
# local
def xav_amir_env_extents(fents: list[Any], readers: XaiStrSet, icache: dict[Any, Any], masks: XaiStrIntMap, acc: XaiStrIntMap) -> XaiStrIntMap:
    if (not pairp(fents)):
        return acc
    else:
        fn = (str(nth(0, head(fents))) if pairp(head(fents)) else "")
        return xav_amir_env_extents(tail(fents), readers, icache, masks, (
            map_put(acc, fn, xav_amir_env_extent(head(fents), icache.get(fn), masks))
            if ((fn in readers) and (fn in icache))
            else acc
        ))

# AArch64 memory operand of `ins` for the capture extent: (values base off width wb), `base` -1 when no GPR addresses
# memory, `width` -1 for a register-offset, acquire / release, exclusive or atomic access (unbounded through an
# environment pointer) and `wb` the base writeback of `ldp-post` / `stp-pre` (else 0).
# local
def xav_env_a_mem(ins: list[Any]) -> tuple[int, int, int, int]:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldur-q")):
        return (xav_i2(ins), xav_i3(ins), xav_a64_load_width(op), 0)
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        return (xav_i3(ins), xav_a64_load_off(ins), xav_a64_load_width(op), 0)
    elif al_equal(__xar_case_k, sym("ldp-post")):
        return (xav_i3(ins), 0, 16, al_wrap((8 * xav_i4(ins))))
    elif al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")):
        return (xav_i2(ins), 0, -1, 0)
    elif al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return (xav_i3(ins), 0, -1, 0)
    else:
        is_st, base, lo, hi = xav_a64_store_span(ins)
        if al_truthy(is_st):
            return (base, lo, al_wrap((hi - lo)), (lo if al_eq(op, sym("stp-pre")) else 0))
        else:
            return (-1, 0, 0, 0)

# AArch64 argument registers x0..x7 a direct call to `tgt` may read: the arguments of a runtime routine (its SysV
# mask, xav-amir-rt-use-mask, mapped to x0..x5; a rax or r11 operand stands for all eight), else all eight.
# local
def xav_env_a_use_mask(tgt) -> int:
    if (not (stringp(tgt) and al_truthy(string_eq_at(tgt, 0, "rt_")))):
        return 255
    elif al_equal(tgt, "rt_tail_guard_chk"):
        return 1
    else:
        m = xav_amir_rt_use_mask(tgt)
        if (not al_num_eq((m & 2049), 0)):
            return 255
        else:
            return (((0 if al_num_eq((m & 128), 0) else 1) | (0 if al_num_eq((m & 64), 0) else 2)) | (((0 if al_num_eq((m & 4), 0) else 4) | (0 if al_num_eq((m & 2), 0) else 8)) | ((0 if al_num_eq((m & 256), 0) else 16) | (0 if al_num_eq((m & 512), 0) else 32))))

# Argument registers x0..x(K-1) of the closure call through `r` (code word phase `code`) before `imap[i + 1]`, the
# analog of xav-amir-clo-arity-mask: `r` last written by the code-word load `ldur-x r c 4`, then `c` (followed through
# `mov-rr` copies) past the arity guard `ldur-x t c 12; cmp-i t K; bcond ne` (K 0..8) or the zero-arity guard
# `ldur-x t c 12; cbnz t` proves K arguments; a label, call, other write or the scan limit `rem` first leaves all
# eight (255).
def xav_env_a_clo_use(imap: list[Any], i: int, rem: int, r: int, code: bool) -> int:
    if ((i < 0) or (rem < 0)):
        return 255
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_eq(op, sym("lbl")) or al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
            return 255
        elif ((not al_truthy(code)) and al_eq(op, sym("bcond")) and al_equal(xav_i1(ins), "ne") and (i >= 2)):
            cmp = al_at(imap, al_wrap((i - 1)))
            ld = al_at(imap, al_wrap((i - 2)))
            if (al_eq(head(cmp), sym("cmp-i")) and
                al_eq(head(ld), sym("ldur-x")) and
                al_equal(xav_i1(cmp), xav_i1(ld)) and
                al_equal(xav_i2(ld), r) and
                al_equal(xav_i3(ld), 12) and
                (not al_equal(xav_i1(ld), r)) and
                al_truthy(fixnump(xav_i2(cmp))) and
                (xav_i2(cmp) >= 0) and
                (xav_i2(cmp) <= 8)):
                return al_wrap((xav_bit(xav_i2(cmp)) - 1))
            else:
                return xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), r, code)
        elif ((not al_truthy(code)) and
            al_eq(op, sym("cbnz")) and
            (i >= 1) and
            al_truthy((
                lambda ld:
                    (
                        al_eq(head(ld), sym("ldur-x")) and
                        (
                            al_equal(xav_i1(ld), xav_i1(ins)) and
                            (
                                al_equal(xav_i2(ld), r) and
                                (al_equal(xav_i3(ld), 12) and al_bool((not al_equal(xav_i1(ld), r))))
                            )
                        )
                    )
            )(al_at(imap, al_wrap((i - 1)))))):
            return 0
        elif al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(r)), 0):
            return xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), r, code)
        elif (al_truthy(code) and
            al_eq(op, sym("ldur-x")) and
            al_equal(xav_i1(ins), r) and
            al_equal(xav_i3(ins), 4) and
            al_truthy(fixnump(xav_i2(ins))) and
            (xav_i2(ins) < 31) and
            (not al_equal(xav_i2(ins), r))):
            return xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), xav_i2(ins), None)
        elif ((not al_truthy(code)) and
            al_eq(op, sym("mov-rr")) and
            al_equal(xav_i1(ins), r) and
            al_truthy(fixnump(xav_i2(ins))) and
            (xav_i2(ins) < 31)):
            return xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), xav_i2(ins), None)
        else:
            return 255

# AArch64 analog of xav-env-x-call for `bl` / `blr` at `imap[i]`: the call clobbers its write mask, an environment
# pointer in an argument register the callee may read (a runtime routine's arguments, a closure call's guarded arity,
# else all eight; never x9) comes back in x0..x7 at an unknown offset, and a `blr` through one is unbounded.
# local
def xav_env_a_call(ins: list[Any], s: list[Any], ext: int, imap: list[Any], i: int) -> tuple[list[Any], int]:
    use = (xav_env_a_use_mask(xav_i1(ins)) if al_eq(head(ins), sym("bl")) else (xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, xav_i1(ins), True) if al_truthy(fixnump(xav_i1(ins))) else 255))
    k = xav_env_kill(s, xav_a64_gpr_write_mask(ins))
    if (al_eq(head(ins), sym("blr")) and (not (xav_env_off(s, xav_i1(ins)) is None))):
        return (s, xav_env_unbounded())
    elif al_num_eq((al_at(s, 0) & use), 0):
        return (k, ext)
    else:
        return (xav_env_unk_mask(k, 255, 0), ext)

# Environment registers written by AArch64 instruction `ins` that reads one as a value and accesses no memory:
# `mov-rr` copies, `add` / `sub` immediates shift (x31 is sp, never an environment pointer), `csel` joins both
# sources, and any other write may hold an environment-derived word of unknown offset.
# local
def xav_env_a_def(ins: list[Any], s: list[Any]) -> list[Any]:
    op = head(ins)
    d = xav_i1(ins)
    if (not (al_truthy(fixnump(d)) and (d >= 0) and (d < 31))):
        return xav_env_unk_mask(s, xav_a64_gpr_write_mask(ins), 0)
    elif al_eq(op, sym("mov-rr")):
        return xav_env_put(s, d, xav_env_off(s, xav_i2(ins)))
    elif (al_eq(op, sym("add-i")) or
        al_eq(op, sym("sub-i")) or
        al_eq(op, sym("add-i12")) or
        al_eq(op, sym("sub-i12"))):
        k = xav_i3(ins)
        mag = (
            al_wrap((k * 4096))
            if (al_truthy(fixnump(k)) and (al_eq(op, sym("add-i12")) or al_eq(op, sym("sub-i12"))))
            else k
        )
        return xav_env_put(s, d, xav_env_shift(xav_env_off(s, xav_i2(ins)), (None if (not al_truthy(fixnump(mag))) else (mag if (al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12"))) else al_wrap((0 - mag))))))
    elif al_eq(op, sym("csel")):
        return xav_env_put(s, d, xav_env_join_off(xav_env_off(s, xav_i2(ins)), xav_env_off(s, xav_i3(ins))))
    else:
        return xav_env_unk_mask(s, xav_a64_gpr_write_mask(ins), 0)

# Extent step of AArch64 instruction `ins` = `imap[i]` from state `s` (xav-env-x-step's analog): an access through an
# environment pointer widens the extent (register-offset, ordered or atomic ones: unbounded), one stored, moved to a
# global or into an FP/SIMD register is unbounded, a memory access defines its destinations with loaded words (a
# writeback base keeps its pointer, shifted), and a value read defines through xav-env-a-def.
# local
def xav_env_a_step(ins: list[Any], s: list[Any], ext: int, imap: list[Any], i: int) -> tuple[list[Any], int]:
    op = head(ins)
    if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
        return xav_env_a_call(ins, s, ext, imap, i)
    else:
        base, off, w, wb = xav_env_a_mem(ins)
        tv = (al_at(s, 0) & xav_a64_gpr_val_read_mask(ins))
        bo = xav_env_off(s, base)
        ti = xav_env_off(s, xav_a64_dyn_index(ins))
        if (al_num_eq(tv, 0) and (bo is None) and (ti is None)):
            return (xav_env_kill(s, xav_a64_gpr_write_mask(ins)), ext)
        elif ((w < 0) or (not (ti is None))):
            return (s, xav_env_unbounded())
        elif ((not al_num_eq(tv, 0)) and
            ((base >= 0) or
                al_eq(op, sym("adr-str-x")) or
                al_eq(op, sym("fmov-dx")) or
                al_eq(op, sym("fmov-sx")) or
                al_eq(op, sym("scvtf-dx")) or
                al_eq(op, sym("v-dup-gpr")))):
            return (s, xav_env_unbounded())
        elif (base >= 0):
            k = xav_env_kill(s, xav_a64_gpr_write_mask(ins))
            return ((
                k
                if (al_num_eq(wb, 0) or (bo is None) or al_num_eq(base, 31))
                else xav_env_put(k, base, xav_env_shift(bo, wb))
            ), (ext if (bo is None) else xav_env_acc_ext(ext, xav_env_shift(bo, off), w)))
        else:
            return (xav_env_a_def(ins, s), ext)

# xav-env-a-step over `imap[i..e)` of one AArch64 block (a state without environment pointers stays so).
# local
def xav_env_a_blk(imap: list[Any], i: int, e: int, s: list[Any], ext: int) -> tuple[list[Any], int]:
    if ((i >= e) or al_num_eq(al_at(s, 0), 0) or (ext >= xav_env_unbounded())):
        return (s, ext)
    else:
        s2, e2 = xav_env_a_step(al_at(imap, i), s, ext, imap, i)
        return xav_env_a_blk(imap, al_wrap((i + 1)), e, s2, e2)

# Worklist of the AArch64 capture extent over liveness CFG `cfg` (xav-a64-x9-cfg; its successors xav-a64-x9-succs,
# every address-taken handler block included, so a handler sees what any block may hold).
# local
def xav_env_a_wl(wl: list[Any], ins_m: dict[Any, Any], ext: int, cfg: list[Any], steps: int) -> int:
    if (wl is None):
        return ext
    elif ((steps <= 0) or (ext >= xav_env_unbounded())):
        return xav_env_unbounded()
    else:
        b = head(wl)
        imap = nth(0, cfg)
        bmap = nth(1, cfg)
        br = al_at(bmap, b)
        s2, e2 = xav_env_a_blk(imap, head(br), tail(br), ins_m.get(b), ext)
        if al_num_eq(al_at(s2, 0), 0):
            return xav_env_a_wl(tail(wl), ins_m, e2, cfg, al_wrap((steps - 1)))
        else:
            m2, wl2 = xav_env_prop(xav_a64_x9_succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)), s2, ins_m, tail(wl))
            return xav_env_a_wl(wl2, m2, e2, cfg, al_wrap((steps - 1)))

# Capture extents of the x9 readers of `cfgs` (`(name . cfg)` pairs; `env` marks the readers, xav-a64-env-fn-p),
# folded into `acc`: x9 holds the environment at offset 0 on entry.
def xav_a64_env_extents(cfgs: list[Any], env: XaiStrSet, acc: XaiStrIntMap) -> XaiStrIntMap:
    if (cfgs is None):
        return acc
    else:
        nm = head(head(cfgs))
        cfg = tail(head(cfgs))
        return xav_a64_env_extents(tail(cfgs), env, (
            map_put(acc, nm, xav_env_a_wl([0], map_put({}, 0, [xav_bit(9), map_put({}, 9, 0)]), 0, cfg, al_wrap((64 + al_wrap((40 * nth(2, cfg)))))))
            if (pairp(cfg) and al_truthy(xav_a64_env_fn_p(nm, env)) and (nth(2, cfg) > 0))
            else acc
        ))

# The value the last same-block write of GPR `r` before `imap[i]` gave it (scanning back at most `rem` instructions,
# following `mov-rr` copies): the label of an `adr-lbl` (`want-lbl`) or the constant of a `movz`, else nil (a label,
# branch, call, any other write or the limit first).
def xav_a64_blk_reg_src(imap: list[Any], i: int, r: int, rem: int, want_lbl: bool):
    if ((i < 0) or (rem < 0)):
        return None
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_eq(op, sym("lbl")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_truthy(xav_a64_term_op_p(op))):
            return None
        elif al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(r)), 0):
            return xav_a64_blk_reg_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)), want_lbl)
        elif (al_eq(op, sym("mov-rr")) and al_truthy(fixnump(xav_i2(ins))) and (xav_i2(ins) < 31)):
            return xav_a64_blk_reg_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)), want_lbl)
        elif (al_truthy(want_lbl) and al_eq(op, sym("adr-lbl")) and stringp(xav_i2(ins))):
            return xav_i2(ins)
        elif ((not al_truthy(want_lbl)) and
            al_eq(op, sym("movz")) and
            al_truthy(fixnump(xav_i2(ins))) and
            al_truthy(fixnump(xav_i3(ins)))):
            return al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63)))
        else:
            return None

# GPR mask (x0..x30) of the registers AArch64 `ins` reads: its value operands plus its memory base and index.
# local
def xav_a64_arg_read_mask(ins: list[Any]) -> int:
    base, _o, _w, _wb = xav_env_a_mem(ins)
    di = xav_a64_dyn_index(ins)
    return (xav_a64_gpr_val_read_mask(ins) | ((xav_bit(base) if ((base >= 0) and (base < 31)) else 0) | (xav_bit(di) if ((di >= 0) and (di < 31)) else 0)))

# True when `imap[i..i+13)` (inside `[i, e)`) is the exact AArch64 `h.catch-ret` save/restore bracket around
# `rt_arena_unwind_to` (`stp-pre` x0..x7 + x9/x30, `ldr-x 0 9 8; mov-rr 1 9; bl rt_arena_unwind_to`, `ldp-post` back),
# which preserves `x0..x7` identically without consuming dead argument lanes.
def xav_a64_arena_uw_bracket_p(imap: list[Any], i: int, e: int) -> bool:
    return (
        al_bool((al_wrap((i + 13)) <= e)) and
        (
            al_equal(al_at(imap, i), [sym("stp-pre"), 0, 1, 31, -2]) and
            (
                al_equal(al_at(imap, al_wrap((i + 1))), [sym("stp-pre"), 2, 3, 31, -2]) and
                (
                    al_equal(al_at(imap, al_wrap((i + 2))), [sym("stp-pre"), 4, 5, 31, -2]) and
                    (
                        al_equal(al_at(imap, al_wrap((i + 3))), [sym("stp-pre"), 6, 7, 31, -2]) and
                        (
                            al_equal(al_at(imap, al_wrap((i + 4))), [sym("stp-pre"), 9, 30, 31, -2]) and
                            (
                                al_equal(al_at(imap, al_wrap((i + 5))), [sym("ldr-x"), 0, 9, 8]) and
                                (
                                    al_equal(al_at(imap, al_wrap((i + 6))), [sym("mov-rr"), 1, 9]) and
                                    (
                                        al_equal(al_at(imap, al_wrap((i + 7))), [sym("bl"), "rt_arena_unwind_to"]) and
                                        (
                                            al_equal(al_at(imap, al_wrap((i + 8))), [sym("ldp-post"), 9, 30, 31, 2]) and
                                            (
                                                al_equal(al_at(imap, al_wrap((i + 9))), [sym("ldp-post"), 6, 7, 31, 2]) and
                                                (
                                                    al_equal(al_at(imap, al_wrap((i + 10))), [sym("ldp-post"), 4, 5, 31, 2]) and
                                                    (
                                                        al_equal(al_at(imap, al_wrap((i + 11))), [sym("ldp-post"), 2, 3, 31, 2]) and
                                                        al_equal(al_at(imap, al_wrap((i + 12))), [sym("ldp-post"), 0, 1, 31, 2])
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

# True when `imap[s..i)` contains a multi-value count store `[x28 + 216]` (whose delivered lanes `x1..x(K-1)` were
# already recorded by `xav-a64-arg-xfer-use`).
# local
def xav_a64_blk_has_mv_cnt_store_p(imap: list[Any], s: int, i: int) -> bool:
    if (s >= i):
        return None
    else:
        ins = al_at(imap, s)
        if (pairp(ins) and
            (al_eq(head(ins), sym("str-x")) or al_eq(head(ins), sym("stur-x"))) and
            al_equal(xav_i2(ins), 28) and
            al_equal(xav_i3(ins), 216)):
            return True
        else:
            return xav_a64_blk_has_mv_cnt_store_p(imap, al_wrap((s + 1)), i)

# Argument registers (x0..x7 mask) the transfer `ins` = `imap[i]` of the block starting at `s` passes beyond its value
# operands to a non-user target: a runtime routine's arguments (rt_tail_guard: the arity guard of the code word in
# x10), a closure call or tail its guarded arity (a verified jump-table `br` none; an inline catch unwind tail `x0`
# once `[x28 + 216]` was stored in the block, else all eight), `ret` x0, a multi-value count store [x28 + 216] of an
# adjacent `movz` count K x1..x(K-1) (else x1..x7); 0 for anything else.
# local
def xav_a64_arg_xfer_use(imap: list[Any], s: int, i: int, ins: list[Any], op: Any, tgt: Any, rt: bool) -> int:
    if (al_truthy(rt) and al_equal(tgt, "rt_tail_guard")):
        return xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, 10, True)
    elif al_truthy(rt):
        return xav_env_a_use_mask(tgt)
    elif al_eq(op, sym("blr")):
        if al_truthy(fixnump(xav_i1(ins))):
            return xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, xav_i1(ins), True)
        else:
            return 255
    elif al_eq(op, sym("br")):
        jt, _l, _r = xav_a64_match_jtbl_br(imap, s, i, xav_i1(ins))
        if al_truthy(jt):
            return 0
        elif (xav_a64_catch_unwind_len(imap, s, al_wrap((i + 1))) > 0):
            if al_truthy(xav_a64_blk_has_mv_cnt_store_p(imap, s, i)):
                return 1
            else:
                return 255
        elif al_truthy(fixnump(xav_i1(ins))):
            return xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, xav_i1(ins), True)
        else:
            return 255
    elif al_eq(op, sym("ret")):
        return 1
    elif ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and
        al_equal(xav_i2(ins), 28) and
        al_equal(xav_i3(ins), 216)):
        k = (xav_a64_blk_reg_src(imap, al_wrap((i - 1)), xav_i1(ins), 64, None) if (i > 0) else None)
        if (al_truthy(fixnump(k)) and (k >= 1) and (k <= 8)):
            return al_wrap((xav_bit(k) - 2))
        else:
            return 254
    else:
        return 0

# Return the bitmask of `x1..x7` saved by an ISR prologue store `ins = imap[i]` whose private frame slot is only
# restored verbatim in pure epilogue tails (never read/aliased in the body, no `[x28 + 216]` MV count store).
# local
def xav_a64_arg_pro_skip(imap: list[Any], i: int, ins: list[Any], bmap: list[Any], l2b: XaiStrIntMap) -> int:
    op = head(ins)
    n = al_len(imap)
    if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
        al_equal(xav_i2(ins), 29) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_truthy(fixnump(xav_i3(ins)))):
        r = xav_i1(ins)
        sl = xav_i3(ins)
        if ((r >= 1) and
            (r <= 7) and
            (sl >= -4096) and
            (sl <= -8) and
            al_truthy(xav_a64_reg_slot_ok_p(imap, 0, n, i, sl, r, None, 0, bmap, l2b))):
            return xav_bit(r)
        else:
            return 0
    elif (al_eq(op, sym("stp-off")) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_truthy(fixnump(xav_i2(ins))) and
        al_truthy(fixnump(xav_i4(ins))) and
        (not al_equal(xav_i1(ins), xav_i2(ins)))):
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        sl = al_wrap((8 * xav_i4(ins)))
        m1 = (
            xav_bit(r1)
            if ((r1 >= 1) and
                (r1 <= 7) and
                (sl >= -4096) and
                (sl <= -8) and
                al_truthy(xav_a64_reg_slot_ok_p(imap, 0, n, i, sl, r1, None, 0, bmap, l2b)))
            else 0
        )
        m2 = (
            xav_bit(r2)
            if ((r2 >= 1) and
                (r2 <= 7) and
                (al_wrap((sl + 8)) >= -4096) and
                (al_wrap((sl + 8)) <= -8) and
                al_truthy(xav_a64_reg_slot_ok_p(imap, 0, n, i, al_wrap((sl + 8)), r2, None, 0, bmap, l2b)))
            else 0
        )
        return (m1 | m2)
    else:
        return 0

# Argument summary of AArch64 block `imap[i..e)` (start `s`): (values use def callees), `use` the x0..x7 it reads before
# writing them, `def` those it writes (a call all eight) and `callees` its `(user-target . available-mask)` calls and
# tail transfers (an `rt_tail_guard` to a same-block `adr-lbl x10` of a user function counts as one; a verified
# `rt_arena_unwind_to` save/restore bracket is a transparent identity on `x0..x7`; pure ISR prologue saves of `x1..x7`
# in block 0 restored only in epilogue tails do not count as argument reads).
# local
def xav_a64_arg_blk(imap: list[Any], s: int, i: int, e: int, bmap: list[Any], l2b: XaiStrIntMap, entry_p: bool, use: int, def__2: int, cs: list[Any]) -> tuple[int, int, list[Any]]:
    if (i >= e):
        return (use, def__2, cs)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_eq(op, sym("stp-pre")) and al_truthy(xav_a64_arena_uw_bracket_p(imap, i, e))):
            return xav_a64_arg_blk(imap, s, al_wrap((i + 13)), e, bmap, l2b, entry_p, use, def__2, cs)
        else:
            avail = (255 & (def__2 ^ -1))
            tgt = (lambda __xar_k: (xav_i1(ins) if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("bl")) else (xav_i2(ins) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) else (xav_i3(ins) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else None))))(op)
            far = (stringp(tgt) and al_bool((not (xav_lbl_key(tgt) in l2b))))
            rt = (string_eq_at(tgt, 0, "rt_") if al_truthy(far) else None)
            tg = (
                xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 10, 256, True)
                if (al_truthy(rt) and al_equal(tgt, "rt_tail_guard"))
                else None
            )
            tgu = (stringp(tg) and al_bool((not al_truthy(string_eq_at(tg, 0, "rt_")))))
            xu = (0 if al_truthy(tgu) else xav_a64_arg_xfer_use(imap, s, i, ins, op, tgt, rt))
            pskip = (xav_a64_arg_pro_skip(imap, i, ins, bmap, l2b) if al_truthy(entry_p) else 0)
            rm = ((xav_a64_arg_read_mask(ins) & 255) & (pskip ^ -1))
            u1 = (use | ((rm | xu) & avail))
            return xav_a64_arg_blk(imap, s, al_wrap((i + 1)), e, bmap, l2b, entry_p, u1, (
                (def__2 | 255)
                if (al_eq(op, sym("bl")) or al_eq(op, sym("blr")))
                else (def__2 | (xav_a64_gpr_write_mask(ins) & 255))
            ), (cons(cons(tg, avail), cs) if al_truthy(tgu) else (cons(cons(tgt, avail), cs) if (al_truthy(far) and (not al_truthy(rt))) else cs)))

# Block summaries `(vec use def succs callees)` of liveness CFG `cfg` (xav-a64-x9-cfg) from block `b` up, consed onto
# `acc` in reverse block order.
# local
def xav_a64_arg_sums(cfg: list[Any], b: int, acc: list[Any]) -> list[Any]:
    if (b >= nth(2, cfg)):
        return acc
    else:
        imap = nth(0, cfg)
        bmap = nth(1, cfg)
        br = al_at(bmap, b)
        u, d, cs = xav_a64_arg_blk(imap, head(br), head(br), tail(br), bmap, nth(3, cfg), al_bool(al_num_eq(b, 0)), 0, 0, None)
        return xav_a64_arg_sums(cfg, al_wrap((b + 1)), cons(
            [u, d, xav_a64_x9_succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)), cs],
            acc
        ))

# Union of the argument masks of successors `succs` in `lin` (catch handlers of `addr` excluded: the unwinder enters
# them with its own x0..x7) and of the `(callee . available)` contributions `cs` under the callee masks `masks`.
# local
def xav_a64_arg_out(succs: list[Any], addr: list[Any], lin: dict[Any, Any], cs: list[Any], masks: XaiStrIntMap) -> int:
    return (xav_list_fold(
        (lambda acc, sb: (acc if al_truthy(xav_amir_has_blk_p(addr, sb)) else (acc | al_map_get_or(lin, sb, 0)))),
        0,
        succs
    ) | xav_list_fold((lambda acc, c: (acc | (al_map_get_or(masks, head(c), 255) & tail(c)))), 0, cs))

# One backward pass over the summaries `bs` (block `b` down to 0): (values lin changed).
# local
def xav_a64_arg_pass(bs: list[Any], b: int, addr: list[Any], masks: XaiStrIntMap, lin: dict[Any, Any], chg: bool) -> tuple[dict[Any, Any], bool]:
    if (b < 0):
        return (lin, chg)
    else:
        v = al_at(bs, b)
        out = xav_a64_arg_out(al_at(v, 2), addr, lin, None, masks)
        nv = (al_at(v, 0) | (xav_a64_arg_out(None, addr, lin, al_at(v, 3), masks) | (out & (al_at(v, 1) ^ -1))))
        if al_num_eq((nv & 255), al_map_get_or(lin, b, 0)):
            return xav_a64_arg_pass(bs, al_wrap((b - 1)), addr, masks, lin, chg)
        else:
            return xav_a64_arg_pass(bs, al_wrap((b - 1)), addr, masks, map_put(lin, b, (nv & 255)), True)

# Entry argument mask of one function's summaries `bs` (`addr` its handler blocks) under callee masks `masks`: the
# iterated backward passes, all eight when `k` passes do not converge.
# local
def xav_a64_arg_fn(bs: list[Any], addr: list[Any], masks: XaiStrIntMap, lin: dict[Any, Any], k: int) -> int:
    l2, chg = xav_a64_arg_pass(bs, al_wrap((al_len(bs) - 1)), addr, masks, lin, None)
    if (not al_truthy(chg)):
        return al_map_get_or(l2, 0, 0)
    elif (k > 0):
        return xav_a64_arg_fn(bs, addr, masks, l2, al_wrap((k - 1)))
    else:
        return 255

# Add unique valid in-module callees from `tgts` of caller `nm` into `callers` map and count them into `deg`.
# local
def xav_a64_cg_add_edges(nm: str, tgts: list[Any], cfgm: dict[Any, Any], seen: XaiStrSet, callers: dict[Any, Any], deg: int) -> tuple[dict[Any, Any], int]:
    if (tgts is None):
        return (callers, deg)
    else:
        t0 = head(tgts)
        if ((not stringp(t0)) or al_equal(t0, nm) or (t0 in seen) or (not (t0 in cfgm))):
            return xav_a64_cg_add_edges(nm, tail(tgts), cfgm, seen, callers, deg)
        else:
            return xav_a64_cg_add_edges(nm, tail(tgts), cfgm, map_put(seen, t0, True), map_put(callers, t0, cons(nm, al_map_get_or(callers, t0, None))), al_wrap((deg + 1)))

# Build `(values callers outdeg)` across `cfgs` over in-module direct/address-taken edges (`nth 6 cfg`).
# local
def xav_a64_cg_build(cfgs: list[Any], cfgm: dict[Any, Any], callers: dict[Any, Any], outdeg: XaiStrIntMap) -> tuple[dict[Any, Any], XaiStrIntMap]:
    if (cfgs is None):
        return (callers, outdeg)
    else:
        c = head(cfgs)
        nm = head(c)
        cfg = tail(c)
        if (not pairp(cfg)):
            return xav_a64_cg_build(tail(cfgs), cfgm, callers, outdeg)
        else:
            c1, d = xav_a64_cg_add_edges(nm, nth(6, cfg), cfgm, {}, callers, 0)
            return xav_a64_cg_build(tail(cfgs), cfgm, c1, map_put(outdeg, nm, d))

# Decrement Kahn out-degrees for `cs` (callers of a finished callee), pushing newly zero-degree callers onto `qb`.
# local
def xav_a64_cg_kahn_dec(cs: list[Any], outdeg: XaiStrIntMap, qb: list[Any]) -> tuple[XaiStrIntMap, list[Any]]:
    if (cs is None):
        return (outdeg, qb)
    else:
        c = head(cs)
        d = al_wrap((al_map_get_or(outdeg, c, 1) - 1))
        return xav_a64_cg_kahn_dec(tail(cs), map_put(outdeg, c, d), (cons(c, qb) if al_num_eq(d, 0) else qb))

# Kahn callee-first topological sort loop over FIFO queue `(qf, qb)`, returning `(values ord-rev done)`.
# local
def xav_a64_cg_kahn_loop(qf: list[Any], qb: list[Any], callers: dict[Any, Any], outdeg: XaiStrIntMap, ord_rev: list[Any], done: XaiStrSet) -> tuple[list[Any], XaiStrSet]:
    if ((qf is None) and (qb is None)):
        return (ord_rev, done)
    elif (qf is None):
        return xav_a64_cg_kahn_loop(reverse(qb), None, callers, outdeg, ord_rev, done)
    else:
        u = head(qf)
        if (u in done):
            return xav_a64_cg_kahn_loop(tail(qf), qb, callers, outdeg, ord_rev, done)
        else:
            od1, qb1 = xav_a64_cg_kahn_dec(al_map_get_or(callers, u, None), outdeg, qb)
            return xav_a64_cg_kahn_loop(tail(qf), qb1, callers, od1, cons(u, ord_rev), map_put(done, u, True))

# Append any cyclic functions of `cfgs` not yet in `done` to `ord-rev` and return callee-first list.
# local
def xav_a64_cg_append_rem(cfgs: list[Any], done: XaiStrSet, ord_rev: list[Any]) -> list[Any]:
    if (cfgs is None):
        return reverse(ord_rev)
    else:
        c = head(cfgs)
        nm = head(c)
        return xav_a64_cg_append_rem(tail(cfgs), done, (cons(nm, ord_rev) if (pairp(tail(c)) and (not (nm in done))) else ord_rev))

# Compute `(values order callers)` in O(V + E): `order` lists functions callee-before-caller via Kahn's algorithm
# (appending cycle members last), and `callers` maps each callee name to its unique in-module callers.
def xav_a64_cg_order_callers(cfgs: list[Any], cfgm: dict[Any, Any]) -> tuple[list[Any], dict[Any, Any]]:
    callers, outdeg = xav_a64_cg_build(cfgs, cfgm, {}, {})
    q0 = xav_list_fold(
        (lambda acc, c: (
            cons(head(c), acc)
            if (pairp(tail(c)) and al_num_eq(al_map_get_or(outdeg, head(c), 1), 0))
            else acc
        )),
        None,
        cfgs
    )
    ord_rev, done = xav_a64_cg_kahn_loop(q0, None, callers, outdeg, None, {})
    return (xav_a64_cg_append_rem(cfgs, done, ord_rev), callers)

# Enqueue callers `cs` that exist in `smap` and are not yet in `inq` onto FIFO tail `qb`.
# local
def xav_a64_wl_push_names(cs: list[Any], smap: dict[Any, Any], qb: list[Any], inq: XaiStrSet) -> tuple[list[Any], XaiStrSet]:
    if (cs is None):
        return (qb, inq)
    else:
        c = head(cs)
        if ((c in inq) or (not (c in smap))):
            return xav_a64_wl_push_names(tail(cs), smap, qb, inq)
        else:
            return xav_a64_wl_push_names(tail(cs), smap, cons(c, qb), map_put(inq, c, True))

# Amortized-O(1) FIFO worklist computing entry argument masks (x0..x7) in callee-first order; fails closed to 255 on
# fuel exhaustion.
# local
def xav_a64_arg_wl(qf: list[Any], qb: list[Any], inq: XaiStrSet, smap: dict[Any, Any], callers: dict[Any, Any], masks: XaiStrIntMap, order: list[Any], fuel: int) -> XaiStrIntMap:
    if ((qf is None) and (qb is None)):
        return masks
    elif (fuel <= 0):
        return xav_list_fold((lambda acc, nm: map_put(acc, nm, 255)), masks, order)
    elif (qf is None):
        return xav_a64_arg_wl(reverse(qb), None, inq, smap, callers, masks, order, fuel)
    else:
        nm = head(qf)
        qf1 = tail(qf)
        inq1 = map_del(inq, nm)
        e = smap.get(nm)
        ov = al_map_get_or(masks, nm, 0)
        nv = (ov | xav_a64_arg_fn(head(e), tail(e), masks, {}, al_wrap((2 + al_len(head(e))))))
        if al_num_eq(nv, ov):
            return xav_a64_arg_wl(qf1, qb, inq1, smap, callers, masks, order, al_wrap((fuel - 1)))
        else:
            qb1, inq2 = xav_a64_wl_push_names(al_map_get_or(callers, nm, None), smap, qb, inq1)
            return xav_a64_arg_wl(qf1, qb1, inq2, smap, callers, map_put(masks, nm, nv), order, al_wrap((fuel - 1)))

# Entry argument masks (x0..x7) of every function of the liveness CFGs `cfgs` (`(name . cfg)` pairs) in linear time.
def xav_a64_arg_masks(cfgs: list[Any]) -> XaiStrIntMap:
    cfgm = xav_list_fold(
        (lambda acc, c: (map_put(acc, head(c), tail(c)) if pairp(tail(c)) else acc)),
        {},
        cfgs
    )
    smap = xav_list_fold(
        (lambda acc, c: (
            map_put(acc, head(c), cons(vec(*(reverse(xav_a64_arg_sums(tail(c), 0, None)))), nth(4, tail(c))))
            if pairp(tail(c))
            else acc
        )),
        {},
        cfgs
    )
    order, callers = xav_a64_cg_order_callers(cfgs, cfgm)
    inq0 = xav_list_fold((lambda acc, nm: map_put(acc, nm, True)), {}, order)
    m0 = xav_list_fold((lambda acc, nm: map_put(acc, nm, 0)), {}, order)
    return xav_a64_arg_wl(order, None, inq0, smap, callers, m0, order, al_wrap((64 + al_wrap((16 * xav_list_len(order))))))

# Number of argument registers x0..x(K-1) up to the last one x0..x7 mask `m` holds.
# local
def xav_a64_arity_need(m: int) -> int:
    if al_num_eq((m & 255), 0):
        return 0
    else:
        return al_wrap((1 + xav_a64_hi_bit((m & 255), 7)))

# Index of the highest set bit of `m` at or below `b` (`m` non-zero).
# local
def xav_a64_hi_bit(m: int, b: int) -> int:
    if ((b <= 0) or (not al_num_eq((m & xav_bit(b)), 0))):
        return b
    else:
        return xav_a64_hi_bit(m, al_wrap((b - 1)))

# Why the transfer to rt_alloc_clo at `imap[i]` may not allocate its closure (xav-amir-alloc-clo-err's AArch64 analog
# over the dump's x9 readers `env`, their extents `ext` and the entry argument masks `am`), or nil: x0 must be a
# same-block `adr-lbl` of a function entry, x1 (arity) a same-block constant covering the argument registers its body
# reads, and x2 (nenv) a same-block constant covering the captured slots it reads.
# local
def xav_a64_alloc_clo_err(imap: list[Any], i: int, env: XaiStrSet, ext: XaiStrIntMap, am: XaiStrIntMap, strict_p: bool) -> str | None:
    l = xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 0, 256, True)
    k = (al_map_get_or(ext, l, 0) if stringp(l) else 0)
    need = (xav_a64_arity_need(am.get(l)) if (stringp(l) and (l in am)) else 0)
    arity = (xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 1, 256, None) if (need > 0) else 0)
    nenv = (xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 2, 256, None) if (k > 0) else 0)
    if (not stringp(l)):
        return ("@" + str(i) + ": rt_alloc_clo code pointer x0 is not a same-block adr-lbl of a function entry")
    elif ((not (l in env)) and (al_truthy(strict_p) or al_truthy(xav_amir_fn_same_unit_p(l)))):
        return ("@" + str(i) + ": rt_alloc_clo of " + l + ", a closure body this dump does not define (its captured slots are unknown)")
    elif ((need > 0) and ((not al_truthy(fixnump(arity))) or (arity < need))):
        return ("@" + str(i) + ": rt_alloc_clo of " + l + " declares arity " + (str(arity) if al_truthy(fixnump(arity)) else "<no same-block constant>") + " in x1, but its body reads " + str(need) + " argument registers")
    elif al_num_eq(k, 0):
        return None
    elif (k >= xav_env_unbounded()):
        return ("@" + str(i) + ": rt_alloc_clo of " + l + ", whose closure environment escapes or is read at an unknown offset")
    elif (not al_truthy(fixnump(nenv))):
        return ("@" + str(i) + ": rt_alloc_clo of " + l + " (its body reads " + str(k) + " captured slots) with no same-block constant nenv in x2")
    elif (nenv < k):
        return ("@" + str(i) + ": rt_alloc_clo of " + l + " allocates " + str(nenv) + " captured slots, but its body reads " + str(k))
    else:
        return None

# First refusal (xav-a64-alloc-clo-err) among the rt_alloc_clo transfer sites of a function's `scl` list (the fixnum
# instruction indexes xav-a64-addr-tgts records next to its static closure labels), or nil.
# local
def xav_a64_alloc_first_err(scl: list[Any], imap: list[Any], env: XaiStrSet, ext: XaiStrIntMap, am: XaiStrIntMap, strict_p: bool) -> str | None:
    if (scl is None):
        return None
    elif (not al_truthy(fixnump(head(scl)))):
        return xav_a64_alloc_first_err(tail(scl), imap, env, ext, am, strict_p)
    else:
        e = xav_a64_alloc_clo_err(imap, head(scl), env, ext, am, strict_p)
        if (e is None):
            return xav_a64_alloc_first_err(tail(scl), imap, env, ext, am, strict_p)
        else:
            return e

# Loop of xav-a64-alloc-roots over the remaining `cfgs` with the entry argument masks `am`.
# local
def xav_a64_alloc_roots_loop(cfgs: list[Any], env: XaiStrSet, ext: XaiStrIntMap, am: XaiStrIntMap, strict_p: bool, roots) -> dict[Any, Any]:
    if (cfgs is None):
        return roots
    else:
        nm = head(head(cfgs))
        cfg = tail(head(cfgs))
        e = (
            None
            if ((not pairp(cfg)) or (nm in roots))
            else xav_a64_alloc_first_err(nth(8, cfg), nth(0, cfg), env, ext, am, strict_p)
        )
        return xav_a64_alloc_roots_loop(tail(cfgs), env, ext, am, strict_p, (roots if (e is None) else map_put(roots, nm, e)))

# Environment roots `roots` (xav-a64-env-roots) plus every function of `cfgs` whose rt_alloc_clo under-declares the
# arity or the captured slots of its closure body (xav-a64-alloc-first-err), mapped to the diagnostic suffix; reported
# like a root once the function's own body verifies (xav-a64-verify-fns-loop). Reuses precomputed argument masks `am`
# when non-nil, else computes them only for a dump with an rt_alloc_clo site.
def xav_a64_alloc_roots_with_am(cfgs: list[Any], env: XaiStrSet, ext: XaiStrIntMap, am: Any, strict_p: bool, roots) -> dict[Any, Any]:
    if (not al_truthy(xav_list_fold(
        (lambda acc, c: (
            acc
            if al_truthy(acc)
            else (
                xav_list_fold((lambda a, x: (a if al_truthy(a) else fixnump(x))), None, nth(8, tail(c)))
                if pairp(tail(c))
                else None
            )
        )),
        None,
        cfgs
    ))):
        return roots
    else:
        return xav_a64_alloc_roots_loop(cfgs, env, ext, (xav_a64_arg_masks(cfgs) if (am is None) else am), strict_p, roots)

# Compatibility wrapper for `xav-a64-alloc-roots-with-am` computing argument masks lazily only when `rt_alloc_clo` is present.
def xav_a64_alloc_roots(cfgs: list[Any], env: XaiStrSet, ext: XaiStrIntMap, strict_p: bool, roots) -> dict[Any, Any]:
    return xav_a64_alloc_roots_with_am(cfgs, env, ext, None, strict_p, roots)

# Compute `(values roots am)` where `am` is the dump's entry argument-mask map when `rt_alloc_clo` is present, else nil.
def xav_a64_alloc_roots_am(cfgs: list[Any], env: XaiStrSet, ext: XaiStrIntMap, strict_p: bool, roots) -> tuple[dict[Any, Any], Any]:
    if (not al_truthy(xav_list_fold(
        (lambda acc, c: (
            acc
            if al_truthy(acc)
            else (
                xav_list_fold((lambda a, x: (a if al_truthy(a) else fixnump(x))), None, nth(8, tail(c)))
                if pairp(tail(c))
                else None
            )
        )),
        None,
        cfgs
    ))):
        return (roots, None)
    else:
        am = xav_a64_arg_masks(cfgs)
        return (xav_a64_alloc_roots_loop(cfgs, env, ext, am, strict_p, roots), am)

# Collect the `(name . cfg)` subgraph of `cfgm` reachable from worklist `wl` via each CFG's `tgts` (slot 6).
# local
def xav_a64_reach_cfgs(wl: list[Any], cfgm: dict[Any, Any], seen: XaiStrSet, acc: list[Any]) -> list[Any]:
    if (wl is None):
        return acc
    else:
        nm = head(wl)
        if ((not stringp(nm)) or (nm in seen) or (not (nm in cfgm))):
            return xav_a64_reach_cfgs(tail(wl), cfgm, seen, acc)
        else:
            cfg = cfgm.get(nm)
            if (not pairp(cfg)):
                return xav_a64_reach_cfgs(tail(wl), cfgm, map_put(seen, nm, True), acc)
            else:
                return xav_a64_reach_cfgs(append(nth(6, cfg), tail(wl)), cfgm, map_put(seen, nm, True), cons(cons(nm, cfg), acc))

# Exact entry `x0..x7` live-in bitmask of `tgt` on demand over the reachable subgraph of `cfgm` (255 if absent).
def xav_a64_arg_mask_for(tgt: str, cfgm: dict[Any, Any]) -> int:
    if (not (tgt in cfgm)):
        return 255
    else:
        return al_map_get_or(xav_a64_arg_masks(xav_a64_reach_cfgs([tgt], cfgm, {}, None)), tgt, 255)

# True when function label `lbl` must name a function of the dump itself: a lifted lambda (`xfn_lam_*`, private to
# its unit behind any object prefix) or an unprefixed `xfn_*` function; only another unit's exports may be missing.
def xav_amir_fn_same_unit_p(lbl: str) -> bool:
    p = xav_amir_objpfx_len(lbl)
    return (
        (True if al_num_eq(p, 0) else string_eq_at(lbl, al_wrap((p + 4)), "lam_"))
        if al_truthy(string_eq_at(lbl, p, "xfn_"))
        else None
    )

# True when transfer target `lbl` is a function of the dump that reads x9 on entry: fn-entries holds the key
# newline + `lbl` (xav-a64-env-cfgs; no function label starts with a newline, and a stray key could only add checks).
# Only a function entry of the dump can carry the mark, so other labels skip building the key.
# local
def xav_a64_env_fn_p(lbl, env: XaiStrSet) -> bool:
    return (stringp(lbl) and (al_bool((lbl in env)) and al_bool((("\n" + lbl) in env))))

# True when x9 of `st` still holds the closure this x9 reader was entered with (env-w EN, slot 30).
# local
def xav_a64_env_en_p(st: list[Any]) -> bool:
    return al_bool((not al_num_eq((al_at(st, 30) & 288230376151711744), 0)))

# Why state `st` may not enter an x9 reader (xav-a64-sink-err; `self-p` a self transfer): guard, static record, then
# identity (another closure, even a guarded one, may hold fewer captured slots than the body reads).
# local
def xav_a64_env_entry_why(st: list[Any], self_p: bool) -> str:
    if al_num_eq((al_at(st, 11) & 512), 0):
        return "with an x9 that is not a guarded closure"
    elif (not al_num_eq((al_at(st, 25) & 549755814400), 0)):
        return "with a static closure record in x9 (no captured slots)"
    elif al_truthy(self_p):
        return "again with an x9 other than its unmodified entry closure"
    else:
        return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"

# Marker value in `consts` of a register holding the address of the current x9 reader's own entry (xav-a64-step-consts):
# a rt_tail_guard target only while x9 is still its unmodified entry closure (xav-a64-env-en-p).
# local
def xav_a64_self_entry_mark() -> int:
    return -1152921504606846967

# True when `ins` may read GPR x9: as a value operand (xav-a64-gpr-val-read-mask), a memory base or index register, or
# by a direct transfer to a function of `env` that reads x9 on entry.
# local
def xav_a64_x9_read_p(ins: list[Any], env: XaiStrSet) -> bool:
    op = head(ins)
    return (
        True
        if (not al_num_eq((xav_a64_gpr_val_read_mask(ins) & 512), 0))
        else (lambda __xar_k: (al_equal(xav_i2(ins), 9) if al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("ldr-w")) or al_equal(__xar_k, sym("ldrsw-x")) or al_equal(__xar_k, sym("ldr-h")) or al_equal(__xar_k, sym("ldrsh-x")) or al_equal(__xar_k, sym("ldr-b")) or al_equal(__xar_k, sym("ldrsb-x")) or al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("ldursw-x")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("ldursh-x")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("ldursb-x")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("ldar-x")) or al_equal(__xar_k, sym("ldar-w")) or al_equal(__xar_k, sym("ldar-h")) or al_equal(__xar_k, sym("ldar-b")) or al_equal(__xar_k, sym("ldaxr-x")) or al_equal(__xar_k, sym("ldaxr-w")) or al_equal(__xar_k, sym("ldaxr-h")) or al_equal(__xar_k, sym("ldaxr-b")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("stur-q")) or al_equal(__xar_k, sym("stlr-x")) or al_equal(__xar_k, sym("stlr-w")) or al_equal(__xar_k, sym("stlr-h")) or al_equal(__xar_k, sym("stlr-b")) else ((al_equal(xav_i2(ins), 9) or al_equal(xav_i3(ins), 9)) if al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldrsb-rx")) or al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rs")) or al_equal(__xar_k, sym("ldr-rq")) or al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("str-rb")) or al_equal(__xar_k, sym("str-rd")) or al_equal(__xar_k, sym("str-rs")) or al_equal(__xar_k, sym("str-rq")) else (al_equal(xav_i3(ins), 9) if al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) or al_equal(__xar_k, sym("ldp-post")) or al_equal(__xar_k, sym("ldp-off")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("ldp-q-off")) or al_equal(__xar_k, sym("stlxr-x")) or al_equal(__xar_k, sym("stlxr-w")) or al_equal(__xar_k, sym("stlxr-h")) or al_equal(__xar_k, sym("stlxr-b")) or al_equal(__xar_k, sym("casal-x")) or al_equal(__xar_k, sym("casal-w")) or al_equal(__xar_k, sym("casal-h")) or al_equal(__xar_k, sym("casal-b")) or al_equal(__xar_k, sym("ldaddal-x")) or al_equal(__xar_k, sym("ldaddal-w")) or al_equal(__xar_k, sym("ldaddal-h")) or al_equal(__xar_k, sym("ldaddal-b")) or al_equal(__xar_k, sym("swpal-x")) or al_equal(__xar_k, sym("swpal-w")) or al_equal(__xar_k, sym("swpal-h")) or al_equal(__xar_k, sym("swpal-b")) or al_equal(__xar_k, sym("ldsetal-x")) or al_equal(__xar_k, sym("ldsetal-w")) or al_equal(__xar_k, sym("ldclral-x")) or al_equal(__xar_k, sym("ldclral-w")) else (xav_a64_env_fn_p(xav_i1(ins), env) if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("bl")) else (xav_a64_env_fn_p(xav_i2(ins), env) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) else (xav_a64_env_fn_p(xav_i3(ins), env) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else None)))))))(op)
    )

# Frame slot (x29-relative byte offset, at least -4096) a store `ins` spills x9 into (`stur-x 9 29 off`, or x9 in an
# `stp-off` pair through x29), else -1000000: a spill the same block restores untouched (xav-a64-x9-restored-p) only
# saves x9 around a call (the compiler's slow-path allocation spills) and reads no environment.
# local
def xav_a64_x9_spill_slot(ins: list[Any]) -> int:
    op = head(ins)
    if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
        al_equal(xav_i1(ins), 9) and
        al_equal(xav_i2(ins), 29) and
        al_truthy(fixnump(xav_i3(ins)))):
        return xav_i3(ins)
    elif (al_eq(op, sym("stp-off")) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i4(ins))) and
        (not al_equal(xav_i1(ins), xav_i2(ins)))):
        if al_equal(xav_i1(ins), 9):
            return al_wrap((8 * xav_i4(ins)))
        elif al_equal(xav_i2(ins), 9):
            return al_wrap((al_wrap((8 * xav_i4(ins))) + 8))
        else:
            return -1000000
    else:
        return -1000000

# Frame byte range `(lo . hi)` accessed through x29 by a 64-bit or pair load/store `ins` (`nil` for any other op):
# used by xav-a64-x9-restore-idx to verify that nothing between an x9 save and its reload aliases or reads `slot`.
# local
def xav_a64_x29_slot_range(ins: list[Any]):
    op = head(ins)
    if ((al_eq(op, sym("ldur-x")) or
            al_eq(op, sym("ldr-x")) or
            al_eq(op, sym("ldur-d")) or
            al_eq(op, sym("ldr-d")) or
            al_eq(op, sym("stur-x")) or
            al_eq(op, sym("str-x")) or
            al_eq(op, sym("stur-d")) or
            al_eq(op, sym("str-d"))) and
        al_equal(xav_i2(ins), 29) and
        al_truthy(fixnump(xav_i3(ins)))):
        return cons(xav_i3(ins), al_wrap((xav_i3(ins) + 8)))
    elif ((al_eq(op, sym("ldp-off")) or
            al_eq(op, sym("ldp-d-off")) or
            al_eq(op, sym("stp-off")) or
            al_eq(op, sym("stp-d-off"))) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i4(ins)))):
        lo = al_wrap((8 * xav_i4(ins)))
        return cons(lo, al_wrap((lo + 16)))
    else:
        return None

# True when `ins` is any AArch64 memory load or store instruction (other than the safe x29 64-bit/pair forms checked
# separately): rejecting all other memory ops inside an x9 save/reload window blocks partial-width loads/stores and
# pre-aliased-base reads of `slot`.
# local
def xav_a64_any_mem_p(ins: list[Any]) -> bool:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return True
    else:
        return None

# Instruction index in `imap[i..e)` of the matching reload of x9 from frame slot `slot` (x29-relative), or -1 when
# not cleanly restored: rejects any overlapping x29 load/store, any other memory op (blocking partial-width and
# aliased-x29 accesses to `slot`), any x9 read, any x29 write/alias, rt_tail_guard, or control-flow op in between.
# local
def xav_a64_x9_restore_idx(imap: list[Any], i: int, e: int, slot: int, env: XaiStrSet) -> int:
    if (i >= e):
        return -1
    else:
        ins = al_at(imap, i)
        op = head(ins)
        rng = xav_a64_x29_slot_range(ins)
        lo = (head(rng) if pairp(rng) else -1000000)
        hi = (tail(rng) if pairp(rng) else -1000000)
        if ((al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))) and
            al_equal(xav_i1(ins), 9) and
            al_num_eq(lo, slot)):
            return i
        elif (al_eq(op, sym("ldp-off")) and
            al_equal(xav_i1(ins), 9) and
            (not al_equal(xav_i2(ins), 9)) and
            al_num_eq(lo, slot)):
            return i
        elif (al_eq(op, sym("ldp-off")) and
            al_equal(xav_i2(ins), 9) and
            (not al_equal(xav_i1(ins), 9)) and
            al_num_eq(al_wrap((lo + 8)), slot)):
            return i
        elif (pairp(rng) and (lo < al_wrap((slot + 8))) and (hi > slot)):
            return -1
        elif ((not pairp(rng)) and al_truthy(xav_a64_any_mem_p(ins))):
            return -1
        elif ((not pairp(rng)) and (not al_num_eq((xav_a64_gpr_val_read_mask(ins) & xav_bit(29)), 0))):
            return -1
        elif al_truthy(xav_a64_x9_read_p(ins, env)):
            return -1
        elif (al_eq(op, sym("adr-lbl")) and al_equal(xav_i1(ins), 10)):
            return -1
        elif ((al_eq(op, sym("b")) or al_eq(op, sym("bl"))) and al_equal(xav_i1(ins), "rt_tail_guard")):
            return -1
        elif (not al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(29)), 0)):
            return -1
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz"))):
            return -1
        else:
            return xav_a64_x9_restore_idx(imap, al_wrap((i + 1)), e, slot, env)

# True when instruction `ins` may matter to the x9 liveness of xav-a64-x9-blk-eff: it names register 9 or 10 in some
# operand (every explicit GPR read, write, spill and `adr-lbl x10` does), or it is a call (bl / blr clobber x9 and
# x10 implicitly) or a branch whose target may read x9. Any other instruction neither reads nor writes x9 or x10.
# local
def xav_a64_x9_cand_p(ins: list[Any]) -> bool:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        return True
    else:
        return xav_a64_names_9_10_p(tail(ins))

# True when some element of operand list `xs` is the register number 9 or 10.
# local
def xav_a64_names_9_10_p(xs) -> bool:
    if (not pairp(xs)):
        return None
    elif (al_eq(head(xs), 9) or al_eq(head(xs), 10)):
        return True
    else:
        return xav_a64_names_9_10_p(tail(xs))

# True when `imap[i..n)` is a pure AArch64 epilogue restore tail ending in `mov sp, x29; ldp x29, x30, [sp], #16; ret`,
# crossing shared epilogue labels `(lbl L)` and bounded local branches `(b L)` to tail-merged epilogues.
# local
def xav_a64_x9_epi_tail_p(imap: list[Any], i: int, n: int, bmap: list[Any], l2b: XaiStrIntMap, hops: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_eq(op, sym("mov-rr")) and
            al_equal(xav_i1(ins), 31) and
            al_equal(xav_i2(ins), 29) and
            (al_wrap((i + 2)) < n) and
            al_equal(al_at(imap, al_wrap((i + 1))), [sym("ldp-post"), 29, 30, 31, 2]) and
            al_equal(al_at(imap, al_wrap((i + 2))), [sym("ret")])):
            return True
        elif al_eq(op, sym("lbl")):
            return xav_a64_x9_epi_tail_p(imap, al_wrap((i + 1)), n, bmap, l2b, hops)
        elif (al_eq(op, sym("b")) and (hops > 0) and (xav_lbl_key(xav_i1(ins)) in l2b)):
            tb = l2b.get(xav_lbl_key(xav_i1(ins)))
            return xav_a64_x9_epi_tail_p(imap, head(al_at(bmap, tb)), n, bmap, l2b, al_wrap((hops - 1)))
        elif ((al_eq(op, sym("ldp-off")) or
                al_eq(op, sym("ldp-d-off")) or
                al_eq(op, sym("ldur-x")) or
                al_eq(op, sym("ldr-x")) or
                al_eq(op, sym("ldur-d")) or
                al_eq(op, sym("ldr-d"))) and
            al_equal((xav_i3(ins) if (al_eq(op, sym("ldp-off")) or al_eq(op, sym("ldp-d-off"))) else xav_i2(ins)), 29)):
            return xav_a64_x9_epi_tail_p(imap, al_wrap((i + 1)), n, bmap, l2b, hops)
        else:
            return None

# True when `ins` is a load from x29-relative `slot` exclusively into `reg` (and not aliasing `reg` with another reg).
# local
def xav_a64_reg_slot_reload_p(ins: list[Any], slot: int, reg: int) -> bool:
    op = head(ins)
    if ((al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))) and
        al_equal(xav_i1(ins), reg) and
        al_equal(xav_i2(ins), 29) and
        al_equal(xav_i3(ins), slot)):
        return True
    elif (al_eq(op, sym("ldp-off")) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i4(ins))) and
        (not al_equal(xav_i1(ins), xav_i2(ins)))):
        return (
            (al_equal(xav_i1(ins), reg) and al_bool(al_num_eq(al_wrap((8 * xav_i4(ins))), slot))) or
            (
                al_equal(xav_i2(ins), reg) and
                al_bool(al_num_eq(al_wrap((al_wrap((8 * xav_i4(ins))) + 8)), slot))
            )
        )
    else:
        return None

# Base GPR index for any instruction matched by `xav-a64-any-mem-p`, or -1 for non-memory ops.
# local
def xav_a64_any_mem_base(ins: list[Any]) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return xav_i3(ins)
    elif al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")):
        return xav_i2(ins)
    else:
        return -1

# True when `imap[i..n)` never escapes `x29` or aliases `[x29 + slot]` via `sp`, only accesses `[x29 + slot]`
# via epilogue reloads into `reg`, balances any scratch `(stp-pre r1 r2 31 -2)`/`(ldp-post r1 r2 31 2)` pairs below
# `sp` (`depth` tracks push depth and must return to 0), sees at least one such epilogue reload (`seen-reload`), and
# for `reg != 9` (ISR callee-saves of `x1..x7`) never stores a multi-value count `[x28 + 216]`.
# local
def xav_a64_reg_slot_ok_p(imap: list[Any], i: int, n: int, save_idx: int, slot: int, reg: int, seen_reload: bool, depth: int, bmap: list[Any], l2b: XaiStrIntMap) -> bool:
    if (i >= n):
        return (al_bool(al_num_eq(depth, 0)) if al_truthy(seen_reload) else None)
    elif al_num_eq(i, save_idx):
        return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        rng = xav_a64_x29_slot_range(ins)
        if ((not al_num_eq(reg, 9)) and
            (al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and
            al_equal(xav_i2(ins), 28) and
            al_equal(xav_i3(ins), 216)):
            return None
        elif (not (rng is None)):
            if ((head(rng) < al_wrap((slot + 8))) and (tail(rng) > slot)):
                return (
                    (
                        xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, True, depth, bmap, l2b)
                        if al_truthy(xav_a64_x9_epi_tail_p(imap, al_wrap((i + 1)), n, bmap, l2b, 4))
                        else None
                    )
                    if al_truthy(xav_a64_reg_slot_reload_p(ins, slot, reg))
                    else None
                )
            else:
                return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        elif al_eq(op, sym("lbl")):
            return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        elif ((i < save_idx) and
            (al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) or
                al_equal(ins, [sym("mov-rr"), 29, 31]) or
                ((al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12")) or al_eq(op, sym("sub-ext"))) and
                    al_equal(xav_i1(ins), 31) and
                    al_equal(xav_i2(ins), 31)))):
            return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        elif ((i > save_idx) and
            al_equal(ins, [sym("mov-rr"), 31, 29]) and
            (al_wrap((i + 2)) < n) and
            al_equal(al_at(imap, al_wrap((i + 1))), [sym("ldp-post"), 29, 30, 31, 2]) and
            al_equal(al_at(imap, al_wrap((i + 2))), [sym("ret")])):
            return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        elif ((i > save_idx) and
            al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]) and
            (i > 0) and
            al_equal(al_at(imap, al_wrap((i - 1))), [sym("mov-rr"), 31, 29]) and
            (al_wrap((i + 1)) < n) and
            al_equal(al_at(imap, al_wrap((i + 1))), [sym("ret")])):
            return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        elif ((i > save_idx) and
            al_eq(op, sym("stp-pre")) and
            al_equal(xav_i3(ins), 31) and
            al_equal(xav_i4(ins), -2) and
            (not al_equal(xav_i1(ins), 29)) and
            (not al_equal(xav_i2(ins), 29)) and
            (not al_equal(xav_i1(ins), 31)) and
            (not al_equal(xav_i2(ins), 31))):
            return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, al_wrap((depth + 1)), bmap, l2b)
        elif ((i > save_idx) and
            (depth > 0) and
            al_eq(op, sym("ldp-post")) and
            al_equal(xav_i3(ins), 31) and
            al_equal(xav_i4(ins), 2) and
            (not al_equal(xav_i1(ins), 29)) and
            (not al_equal(xav_i2(ins), 29)) and
            (not al_equal(xav_i1(ins), 31)) and
            (not al_equal(xav_i2(ins), 31))):
            return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, al_wrap((depth - 1)), bmap, l2b)
        elif (al_eq(op, sym("stp-pre")) or al_eq(op, sym("ldp-post"))):
            return None
        elif al_truthy(xav_a64_any_mem_p(ins)):
            b = xav_a64_any_mem_base(ins)
            ix = xav_a64_any_mem_idx_reg(ins)
            if (al_num_eq(b, 29) or
                al_num_eq(b, 31) or
                al_num_eq(ix, 29) or
                (not al_num_eq((xav_a64_gpr_val_read_mask(ins) & (xav_bit(29) | xav_bit(31))), 0)) or
                (not al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(29)), 0))):
                return None
            else:
                return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        elif ((not al_num_eq((xav_a64_gpr_val_read_mask(ins) & (xav_bit(29) | xav_bit(31))), 0)) or
            (not al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(29)), 0)) or
            (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("mov-rr")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("add-ext")) or al_equal(__xar_k, sym("sub-ext")) else None))(op)) and
                al_equal(xav_i1(ins), 31))):
            return None
        else:
            return xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)

# Index GPR for register-indexed AArch64 loads/stores (`ldr-r*`/`str-r*`), or -1 for all other instructions.
# local
def xav_a64_any_mem_idx_reg(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        return xav_i3(ins)
    else:
        return -1

# x9 effect of the instructions `imap[i..e)` of a block: 1 when one may read the x9 the block was entered with
# (xav-a64-x9-read-p, or a rt_tail_guard transfer while x10 holds a same-block `adr-lbl` of an x9 reader, `x10e`),
# 2 when x9 is overwritten first, 0 when neither; a frame spill of x9 cleanly restored in the same block (or an ISR
# prologue callee-save in block 0 restored only in epilogue tails) is treated as a pass-through.
# local
def xav_a64_x9_blk_eff(imap: list[Any], i: int, e: int, env: XaiStrSet, x10e: bool, entry_p: bool, bmap: list[Any], l2b: XaiStrIntMap) -> int:
    if (i >= e):
        return 0
    elif (not al_truthy(xav_a64_x9_cand_p(al_at(imap, i)))):
        return xav_a64_x9_blk_eff(imap, al_wrap((i + 1)), e, env, x10e, entry_p, bmap, l2b)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        wm = xav_a64_gpr_write_mask(ins)
        sl = xav_a64_x9_spill_slot(ins)
        ri = (xav_a64_x9_restore_idx(imap, al_wrap((i + 1)), e, sl, env) if (sl >= -4096) else -1)
        if (ri >= 0):
            return xav_a64_x9_blk_eff(imap, al_wrap((ri + 1)), e, env, x10e, entry_p, bmap, l2b)
        elif (al_truthy(entry_p) and
            (sl >= -4096) and
            (sl <= -8) and
            al_truthy(xav_a64_reg_slot_ok_p(imap, 0, al_len(imap), i, sl, 9, None, 0, bmap, l2b))):
            return xav_a64_x9_blk_eff(imap, al_wrap((i + 1)), e, env, x10e, None, bmap, l2b)
        elif (al_truthy(xav_a64_x9_read_p(ins, env)) or
            (al_truthy(x10e) and
                (al_eq(op, sym("b")) or al_eq(op, sym("bl"))) and
                al_equal(xav_i1(ins), "rt_tail_guard"))):
            return 1
        elif (not al_num_eq((wm & 512), 0)):
            return 2
        else:
            return xav_a64_x9_blk_eff(imap, al_wrap((i + 1)), e, env, (xav_a64_env_fn_p(xav_i2(ins), env) if (al_eq(op, sym("adr-lbl")) and al_equal(xav_i1(ins), 10)) else (None if (not al_num_eq((wm & 1024), 0)) else x10e)), entry_p, bmap, l2b)

# CFG successors of block `b` (of `nb`, `bmap` holding `(s . e)` ranges) for the x9 liveness pre-pass: its local branch
# targets and fallthrough, the jump-table arms after a `br` (xav-a64-br-arms; a `br` outside a verified dispatch
# leaves the function), and the address-taken blocks `addr` (catch handlers, entered by the unwinder from any throw point).
# local
def xav_a64_x9_succs(imap: list[Any], bmap: list[Any], b: int, nb: int, l2b: XaiStrIntMap, addr: list[Any], jt: list[Any]) -> list[Any]:
    ins = al_at(imap, al_wrap((tail(al_at(bmap, b)) - 1)))
    op = head(ins)
    tl = (lambda __xar_k: (xav_i1(ins) if al_equal(__xar_k, sym("b")) else (xav_i2(ins) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) else (xav_i3(ins) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else None))))(op)
    tb = ([l2b.get(xav_lbl_key(tl))] if ((not (tl is None)) and (xav_lbl_key(tl) in l2b)) else None)
    fall = ([al_wrap((b + 1))] if (al_wrap((b + 1)) < nb) else None)
    return append(
        addr,
        (lambda __xar_k: (tb if al_equal(__xar_k, sym("b")) else (append(tb, fall) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else (xav_a64_br_arms(imap, head(al_at(bmap, b)), al_wrap((tail(al_at(bmap, b)) - 1)), jt) if al_equal(__xar_k, sym("br")) else (None if al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) else fall)))))(op)
    )

# Successor blocks of the `br` at `imap[i0]` (its block starts at `s`) under the arms `jt` (xav-a64-jt-blks): a
# dispatch through table T (xav-a64-match-jtbl-br; xav-a64-verify-fn proves its index inside T's span) reaches only
# T's own arms, and any other `br` keeps every arm of every table.
# local
def xav_a64_br_arms(imap: list[Any], s: int, i0: int, jt: list[Any]) -> list[Any]:
    r = xav_i1(al_at(imap, i0))
    if (not al_truthy(fixnump(r))):
        return al_at(jt, 0)
    else:
        is_jt, tlbl, _ir = xav_a64_match_jtbl_br(imap, s, i0, r)
        if (al_truthy(is_jt) and (tlbl in al_at(jt, 1))):
            return (al_at(jt, 1)).get(tlbl)
        else:
            return al_at(jt, 0)

# Arm blocks of the function's jump-table metadata `jtbls` (`(xjtbl_* lbl ...)` lists) as `#(all by)`: `all` those of
# every table and `by` each table label's own (the union over repeated metadata entries of one label).
# local
def xav_a64_jt_blks(jtbls, l2b: XaiStrIntMap, all: list[Any], by) -> list[Any]:
    if (not pairp(jtbls)):
        return [all, by]
    else:
        tb = head(jtbls)
        bs = (
            xav_list_fold(
                (lambda a, l: (cons(l2b.get(xav_lbl_key(l)), a) if (xav_lbl_key(l) in l2b) else a)),
                None,
                tail(tb)
            )
            if pairp(tb)
            else None
        )
        return xav_a64_jt_blks(tail(jtbls), l2b, append(bs, all), (
            map_put(by, head(tb), append(bs, al_map_get_or(by, head(tb), None)))
            if (pairp(tb) and stringp(head(tb)))
            else by
        ))

# One backward pass of the x9 liveness of a function: the blocks from `b` down to 0 joining `live` (a set), returning
# `(values live changed)`.
# local
def xav_a64_x9_pass(cfg: list[Any], b: int, env: XaiStrSet, live: XaiIntSet, changed: bool) -> tuple[XaiIntSet, bool]:
    if (b < 0):
        return (live, changed)
    else:
        imap = nth(0, cfg)
        bmap = nth(1, cfg)
        nb = nth(2, cfg)
        l2b = nth(3, cfg)
        addr = nth(4, cfg)
        jt = nth(5, cfg)
        eff = (
            3
            if (b in live)
            else xav_a64_x9_blk_eff(imap, head(al_at(bmap, b)), tail(al_at(bmap, b)), env, None, al_bool(al_num_eq(b, 0)), bmap, l2b)
        )
        on = (
            True
            if al_num_eq(eff, 1)
            else (
                xav_list_fold(
                    (lambda acc, sb: (acc if al_truthy(acc) else al_bool((sb in live)))),
                    None,
                    xav_a64_x9_succs(imap, bmap, b, nb, l2b, addr, jt)
                )
                if al_num_eq(eff, 0)
                else None
            )
        )
        if ((not al_num_eq(eff, 3)) and al_truthy(on)):
            return xav_a64_x9_pass(cfg, al_wrap((b - 1)), env, map_put(live, b, True), True)
        else:
            return xav_a64_x9_pass(cfg, al_wrap((b - 1)), env, live, changed)

# True when the function of `cfg` (xav-a64-x9-cfg) may read the x9 it was entered with on some path (backward passes
# until no block changes; a pass budget `k` that runs out answers t, fail closed).
# local
def xav_a64_x9_live_in_p(cfg: list[Any], env: XaiStrSet, live: XaiIntSet, k: int) -> bool:
    nlive, ch = xav_a64_x9_pass(cfg, al_wrap((nth(2, cfg) - 1)), env, live, None)
    if (0 in nlive):
        return True
    elif (not al_truthy(ch)):
        return None
    elif (k > 0):
        return xav_a64_x9_live_in_p(cfg, env, nlive, al_wrap((k - 1)))
    else:
        return True

# Liveness CFG `(imap bmap nb l2b addr jt tgts llbls scl)` of the function entry `fe`, or nil when it is malformed or
# fails the operand pre-check (xav-a64-verify-fn rejects it then); `tgts` the labels its transfers and `adr-lbl`s name
# and `scl` the static closure records its `adr-lbl`s name (xav-a64-addr-tgts), and the whole CFG is reused by
# xav-a64-verify-fn instead of indexing the function twice.
# local
def xav_a64_x9_cfg(fe, strict_p: bool) -> list[Any]:
    if (not (pairp(fe) and (xav_list_len(fe) >= 5) and stringp(nth(0, fe)) and pairp(nth(4, fe)))):
        return None
    else:
        insts = nth(4, fe)
        imap = vec(*insts)
        n = al_len(imap)
        if (not al_equal(xav_a64_precheck_loop(imap, 0, n, None, nth(0, fe), strict_p), "")):
            return None
        else:
            ix = xav_a64_index_loop(insts, 0, 0, 0, None, None, {}, {})
            bmap = vec(*(nth(0, ix)))
            l2b = nth(1, ix)
            addr, tgts, scl = xav_a64_addr_tgts(imap, 0, n, l2b, nth(0, fe), None, None, None)
            return [
                imap,
                bmap,
                al_len(bmap),
                l2b,
                addr,
                xav_a64_jt_blks((nth(5, fe) if (xav_list_len(fe) >= 6) else None), l2b, None, {}),
                tgts,
                nth(2, ix),
                reverse(scl)
            ]

# One walk over `imap[i..n)` (function `fn`): (values addr tgts scl), `addr` the blocks of the local labels that
# `adr-lbl` / `adr-lbl-add` take the address of (catch handlers, xav-a64-x9-succs), `tgts` the labels other than `fn`
# that the transfers (b, bl, b.cond, cbz/cbnz, tbz/tbnz) and `adr-lbl`s name: the functions whose x9 summary can change
# this function's (its callees and rt_tail_guard targets), and the references that give a function a verified caller
# (xav-a64-env-roots), and `scl` the static closure records (`xclo_*` / `xclo:*`) the `adr-lbl`s name (xav-sclo-roots)
# and the indexes of the transfers to rt_alloc_clo (xav-a64-alloc-roots).
# local
def xav_a64_addr_tgts(imap: list[Any], i: int, n: int, l2b: XaiStrIntMap, fn: str, addr: list[Any], tgts: list[Any], scl: list[Any]):
    if (i >= n):
        return (addr, tgts, scl)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        l = (lambda __xar_k: (xav_i1(ins) if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("bl")) else (xav_i2(ins) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) else (xav_i3(ins) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else None))))(op)
        adr = (al_eq(op, sym("adr-lbl")) or al_eq(op, sym("adr-lbl-add")))
        return xav_a64_addr_tgts(imap, al_wrap((i + 1)), n, l2b, fn, (cons(l2b.get(xav_lbl_key(l)), addr) if (al_truthy(adr) and (xav_lbl_key(l) in l2b)) else addr), (cons(l, tgts) if (stringp(l) and (not al_equal(l, fn))) else tgts), (cons(l, scl) if (al_truthy(adr) and stringp(l) and (string_find(l, "xclo", 0) >= 0)) else (cons(i, scl) if ((not al_truthy(adr)) and al_equal(l, "rt_alloc_clo")) else scl)))

# True when some label of `ts` is in `fresh` (the functions the previous round marked).
# local
def xav_a64_any_fresh_p(ts: list[Any], fresh: XaiStrSet) -> bool:
    if (ts is None):
        return None
    elif (head(ts) in fresh):
        return True
    else:
        return xav_a64_any_fresh_p(tail(ts), fresh)

# One round of the inter-procedural x9 summary: mark in `env` (xav-a64-env-fn-p) every function of `cfgs` (`(name . cfg)` pairs)
# that reads x9 on entry, transfers to such a function included; `(values env added)`. Only the first round (`fresh`
# nil) evaluates every function: a later one re-evaluates only a function naming one that the previous round added
# (`fresh`), since nothing else its liveness reads has changed.
# local
def xav_a64_env_round(cfgs: list[Any], env: XaiStrSet, fresh: Any, added: XaiStrSet) -> tuple[XaiStrSet, XaiStrSet]:
    if (cfgs is None):
        return (env, added)
    else:
        nm = head(head(cfgs))
        cfg = tail(head(cfgs))
        if ((cfg is None) or
            al_truthy(xav_a64_env_fn_p(nm, env)) or
            ((not (fresh is None)) and (not al_truthy(xav_a64_any_fresh_p(nth(6, cfg), fresh)))) or
            (not al_truthy(xav_a64_x9_live_in_p(cfg, env, {}, al_wrap((nth(2, cfg) + 2)))))):
            return xav_a64_env_round(tail(cfgs), env, fresh, added)
        else:
            return xav_a64_env_round(tail(cfgs), map_put(env, ("\n" + nm), True), fresh, map_put(added, nm, True))

# First round of the inter-procedural x9 summary fused with building the liveness CFGs, so each function's code is
# walked while it is still cache-hot: (values cfgs env added), `cfgs` the `(name . cfg)` pairs (xav-a64-x9-cfg) of the
# dump functions `fents`, `env` the function entries with every function found to read x9 on entry marked
# (xav-a64-env-fn-p, as in xav-a64-env-round), and `added` the functions this round marked.
def xav_a64_env_cfgs(fents, env: XaiStrSet, strict_p: bool) -> tuple[list[Any], XaiStrSet, XaiStrSet]:
    return xav_a64_env_cfgs_loop((fents if pairp(fents) else None), None, env, {}, strict_p)

# Loop of xav-a64-env-cfgs over the remaining entries `fents`.
# local
def xav_a64_env_cfgs_loop(fents: list[Any], cfgs: list[Any], env: XaiStrSet, added: XaiStrSet, strict_p: bool) -> tuple[list[Any], XaiStrSet, XaiStrSet]:
    if (not pairp(fents)):
        return (cfgs, env, added)
    else:
        fe = head(fents)
        nm = (head(fe) if pairp(fe) else None)
        cfg = xav_a64_x9_cfg(fe, strict_p)
        if (pairp(cfg) and
            stringp(nm) and
            (not al_truthy(xav_a64_env_fn_p(nm, env))) and
            al_truthy(xav_a64_x9_live_in_p(cfg, env, {}, al_wrap((nth(2, cfg) + 2))))):
            return xav_a64_env_cfgs_loop(tail(fents), cons(cons(nm, cfg), cfgs), map_put(env, ("\n" + nm), True), map_put(added, nm, True), strict_p)
        else:
            return xav_a64_env_cfgs_loop(tail(fents), cons(cons(nm, cfg), cfgs), env, added, strict_p)

# Environment readers of an AArch64 dump with no verified producer (xav-env-ungrounded over the liveness CFGs `cfgs`,
# whose targets are the labels each function transfers to or takes the address of; `env` the x9 readers of
# xav-a64-env-fix-rounds), value t, plus the functions whose `adr-lbl` / `adr-lbl-add` name a refused static closure
# record (xav-sclo-roots over each CFG's `scl`, value its diagnostic), as on x86-64.
def xav_a64_env_roots(cfgs: list[Any], env: XaiStrSet, strict_p: bool) -> dict[Any, Any]:
    adjl = xav_list_fold(
        (lambda acc, c: cons(cons(head(c), (nth(6, tail(c)) if pairp(tail(c)) else None)), acc)),
        None,
        cfgs
    )
    refs = xav_list_fold(
        (lambda acc, c: (
            cons(cons(head(c), nth(8, tail(c))), acc)
            if (pairp(tail(c)) and pairp(nth(8, tail(c))))
            else acc
        )),
        None,
        cfgs
    )
    readers = xav_list_fold(
        (lambda acc, c: (map_put(acc, head(c), True) if al_truthy(xav_a64_env_fn_p(head(c), env)) else acc)),
        {},
        cfgs
    )
    return xav_sclo_roots(refs, None, env, readers, "x9", strict_p, xav_env_ungrounded(adjl, readers))

# Function entries `env` marked (xav-a64-env-fn-p) for each function of `cfgs` that reads x9 (its closure
# environment) on entry, a least fixed point over direct and tail transfers: after the first round (xav-a64-env-cfgs),
# iterate xav-a64-env-round from the functions `fresh` the previous round added until a round adds none or `k` rounds
# ran. A function that loads through or computes from its entry x9 is found in the first round; a summary that has not
# converged can only miss functions that merely forward x9 to a reader, whose own forwarding transfer then fails
# xav-a64-sink-err, so it never accepts more.
def xav_a64_env_fix_rounds(cfgs: list[Any], env: XaiStrSet, fresh, k: int) -> XaiStrSet:
    env2, added = xav_a64_env_round(cfgs, env, fresh, {})
    if ((al_len(added) > 0) and (k > 0)):
        return xav_a64_env_fix_rounds(cfgs, env2, added, al_wrap((k - 1)))
    else:
        return env2

# Scan one `mir-nhr` function's instruction list for IPRA eligibility and local written caller-saved GPR mask:
# returns `(values w0 deps)` with `w0 = -1` if disqualified.
# local
def xav_amir_ipra_scan_insts(insts: list[Any], idx: int, blk_start: int, imap, l2b: XaiStrIntMap, mir_nhr: XaiStrIntMap, jtbls, w0: int, deps: list[Any]) -> tuple[int, list[Any]]:
    if (insts is None):
        return (w0, deps)
    elif (not pairp(head(insts))):
        return (-1, None)
    else:
        ins = head(insts)
        op = head(ins)
        next_bs = (
            al_wrap((idx + 1))
            if (al_num_eq(op, 0) or
                al_num_eq(op, 5) or
                al_num_eq(op, 6) or
                al_num_eq(op, 7) or
                al_num_eq(op, 8) or
                al_num_eq(op, 21) or
                al_num_eq(op, 60))
            else blk_start
        )
        _rm, _wm, xrm, xwm = xav_amir_rw_masks(ins)
        if (al_num_eq(op, 53) or
            al_num_eq(op, 54) or
            al_num_eq(op, 55) or
            al_num_eq(op, 243) or
            al_num_eq(op, 244) or
            al_num_eq(op, 59) or
            al_num_eq(op, 70) or
            al_num_eq(op, 71) or
            al_num_eq(op, 103) or
            al_num_eq(op, 104) or
            al_num_eq(op, 105) or
            al_num_eq(op, 150) or
            al_num_eq(op, 177) or
            al_num_eq(op, 178) or
            al_num_eq(op, 180) or
            (not al_num_eq((xrm | xwm), 0))):
            return (-1, None)
        elif al_num_eq(op, 60):
            tlbl = (
                xav_amir_jtbl_find_mov(imap, blk_start, al_wrap((idx - 1)), xav_i1(ins), 3)
                if (pairp(jtbls) and (not (imap is None)))
                else None
            )
            if ((not (tlbl is None)) and al_truthy(xav_amir_jtbl_meta_local_p(jtbls, tlbl, l2b))):
                return xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, deps)
            else:
                return (-1, None)
        elif (al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9)):
            tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else xav_i1(ins))
            if ((not al_num_eq(op, 9)) and (xav_lbl_key(tgt) in l2b)):
                return xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, deps)
            elif (stringp(tgt) and al_truthy(xav_amir_ipra_noreturn_p(tgt))):
                return xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, deps)
            elif (stringp(tgt) and (tgt in mir_nhr)):
                return xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, cons(tgt, deps))
            else:
                return (-1, None)
        else:
            iw = (xav_gpr_write_superset(ins) & 4039)
            return xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, (w0 | iw), deps)

# Collect optimistic IPRA candidates (`wmap`: fn -> local caller-saved write mask) and callee edges across `fents`.
# local
def xav_amir_ipra_init(fents: list[Any], mir_nhr: XaiStrIntMap, icache: dict[Any, Any], wmap: XaiStrIntMap, edges: list[Any]) -> tuple[XaiStrIntMap, list[Any]]:
    if (fents is None):
        return (wmap, edges)
    else:
        fe = head(fents)
        flen = (xav_list_len(fe) if pairp(fe) else -1)
        nm = (str(nth(0, fe)) if (flen >= 5) else None)
        if ((nm is None) or (not (nm in mir_nhr)) or (icache is None) or (not (nm in icache))):
            return xav_amir_ipra_init(tail(fents), mir_nhr, icache, wmap, edges)
        else:
            ix = icache.get(nm)
            imap = nth(1, ix)
            l2b = nth(4, ix)
            jtbls = (nth(5, fe) if al_num_eq(flen, 6) else None)
            w0, deps = xav_amir_ipra_scan_insts(nth(4, fe), 0, 0, imap, l2b, mir_nhr, jtbls, 0, None)
            if (w0 < 0):
                return xav_amir_ipra_init(tail(fents), mir_nhr, icache, wmap, edges)
            else:
                return xav_amir_ipra_init(tail(fents), mir_nhr, icache, map_put(wmap, nm, w0), (edges if (deps is None) else cons(cons(nm, deps), edges)))

# True when every callee target in `ds` remains in IPRA map `wmap`.
# local
def xav_amir_ipra_deps_ok_p(ds: list[Any], wmap: XaiStrIntMap) -> bool:
    if (ds is None):
        return True
    elif (not (head(ds) in wmap)):
        return None
    else:
        return xav_amir_ipra_deps_ok_p(tail(ds), wmap)

# One GFP eligibility pruning pass over IPRA callee edges: drops any function calling a disqualified callee.
# local
def xav_amir_ipra_prune_pass(edges: list[Any], wmap: XaiStrIntMap, keep: list[Any], chg: bool) -> tuple[XaiStrIntMap, list[Any], bool]:
    if (edges is None):
        return (wmap, keep, chg)
    else:
        e = head(edges)
        nm = head(e)
        if (not (nm in wmap)):
            return xav_amir_ipra_prune_pass(tail(edges), wmap, keep, chg)
        elif al_truthy(xav_amir_ipra_deps_ok_p(tail(e), wmap)):
            return xav_amir_ipra_prune_pass(tail(edges), wmap, cons(e, keep), chg)
        else:
            return xav_amir_ipra_prune_pass(tail(edges), map_del(wmap, nm), keep, True)

# Iterate IPRA GFP pruning until all surviving functions call only surviving IPRA functions.
# local
def xav_amir_ipra_prune_fix(edges: list[Any], wmap: XaiStrIntMap) -> tuple[XaiStrIntMap, list[Any]]:
    w2, k2, chg = xav_amir_ipra_prune_pass(edges, wmap, None, None)
    if al_truthy(chg):
        return xav_amir_ipra_prune_fix(k2, w2)
    else:
        return (w2, k2)

# Bitwise OR of `wmap[t]` over all callee labels `ds`.
# local
def xav_amir_ipra_union_deps(ds: list[Any], wmap: XaiStrIntMap, acc: int) -> int:
    if (ds is None):
        return acc
    else:
        return xav_amir_ipra_union_deps(tail(ds), wmap, (acc | al_map_get_or(wmap, head(ds), 4039)))

# One LFP pass propagating transitive caller-saved GPR write masks across surviving IPRA edges.
# local
def xav_amir_ipra_lfp_pass(edges: list[Any], wmap: XaiStrIntMap, chg: bool) -> tuple[XaiStrIntMap, bool]:
    if (edges is None):
        return (wmap, chg)
    else:
        e = head(edges)
        nm = head(e)
        ov = al_map_get_or(wmap, nm, 4039)
        nv = xav_amir_ipra_union_deps(tail(e), wmap, ov)
        if al_num_eq(nv, ov):
            return xav_amir_ipra_lfp_pass(tail(edges), wmap, chg)
        else:
            return xav_amir_ipra_lfp_pass(tail(edges), map_put(wmap, nm, nv), True)

# Iterate IPRA LFP write-mask propagation to convergence, failing closed to empty map if the step cap expires.
# local
def xav_amir_ipra_lfp_fix(edges: list[Any], wmap: XaiStrIntMap, steps: int) -> XaiStrIntMap:
    if (steps <= 0):
        return {}
    else:
        w2, chg = xav_amir_ipra_lfp_pass(edges, wmap, None)
        if al_truthy(chg):
            return xav_amir_ipra_lfp_fix(edges, w2, al_wrap((steps - 1)))
        else:
            return w2

# Independently compute per-function conservative caller-saved GPR clobber masks (`0..4039`) for closed `no-tc`
# integer-only `mir-nhr` functions in `fents` (rt-tbls slot 13).
def xav_amir_compute_ipra(fents: list[Any], mir_nhr: XaiStrIntMap, icache: dict[Any, Any]) -> XaiStrIntMap:
    if ((fents is None) or al_num_eq(al_len(mir_nhr), 0)):
        return {}
    else:
        w0, edges0 = xav_amir_ipra_init(fents, mir_nhr, icache, {}, None)
        if (edges0 is None):
            return w0
        else:
            w1, edges1 = xav_amir_ipra_prune_fix(edges0, w0)
            if (edges1 is None):
                return w1
            else:
                return xav_amir_ipra_lfp_fix(edges1, w1, al_wrap((2 + al_wrap((16 * al_len(w1))))))

# True when TC byte span `[lo, hi)` overlaps any user-writable data TC slot (`extra-argc` 200, `mv-count` 216,
# `mv-roots` [232, 264), `extra-args` [512, 8704), or FFI scratch [70016, 70064)).
def xav_a64_tc_wr_overlap_p(lo: int, hi: int) -> bool:
    return (
        (al_bool((lo < 208)) and al_bool((hi > 200))) or
        (
            (al_bool((lo < 224)) and al_bool((hi > 216))) or
            (
                (al_bool((lo < 264)) and al_bool((hi > 232))) or
                (
                    (al_bool((lo < 8704)) and al_bool((hi > 512))) or
                    (al_bool((lo < 70064)) and al_bool((hi > 70016)))
                )
            )
        )
    )

# True when TC word map `tcf` holds static-label taint in any writable TC slot (or callee sentinel `-16`).
def xav_a64_tcf_has_sa_p(tcf: XaiIntIntMap) -> bool:
    return (
        (
            True
            if (-16 in tcf)
            else al_map_fold((lambda acc, k, v: (acc if al_truthy(acc) else (al_bool((k >= 0)) and al_bool((not al_num_eq((v & 2), 0)))))), None, tcf)
        )
        if (al_len(tcf) > 0)
        else None
    )

# Format diagnostic when static-label-tainted input mask `hit` (bits 0..7 GPR, bit 8 FP, bit 9 TC) enters `who`.
def xav_a64_sa_sink_msg(hit: int, who: str, fn_name: str, idx: int) -> str:
    return (fn_name + "@" + str(idx) + ": forbidden static code/data label address passed in " + (("x" + str(xav_a64_first_bit((hit & 255), 0))) if (not al_num_eq((hit & 255), 0)) else ("fp" if (not al_num_eq((hit & 256), 0)) else "tc")) + " to " + who + " (stores through parameter)")

# Clear clean-overwrite bit 16 on every key in `tcf` when a callee sets sentinel `-16` (`tc-out`).
def xav_a64_tcf_clr_ovr(tcf: XaiIntIntMap) -> XaiIntIntMap:
    if al_num_eq(al_len(tcf), 0):
        return tcf
    else:
        return al_map_fold((lambda m, k, v: (
            m
            if al_num_eq((v & 16), 0)
            else (lambda nv: (map_del(m, k) if al_num_eq(nv, 0) else map_put(m, k, nv)))((v & 15))
        )), tcf, tcf)

# Join two packed TC-read masks `a` and `b`: bitwise OR on bits 0..50 and `max` on the 8-bit `hi-n` slot count (bits 51..58).
def xav_a64_sa_tr_or(a: int, b: int) -> int:
    ha = ((a >> 51) & 255)
    hb = ((b >> 51) & 255)
    hm = (ha if (ha > hb) else hb)
    return (((a & 2251799813685247) | (b & 2251799813685247)) | al_wrap((hm << 51)))

# True when `tcf` has static-label taint on any high TC extra-arg slot `k` in `[k, end)` (`[512+8*k]`).
# local
def xav_a64_tcf_hits_hi_p(tcf: XaiIntIntMap, k: int, end: int) -> bool:
    if (k >= end):
        return None
    else:
        lo = al_wrap((512 + al_wrap((k * 8))))
        v = al_map_get_or(tcf, lo, 0)
        if ((not al_num_eq((v & 2), 0)) or ((-16 in tcf) and al_num_eq((v & 16), 0))):
            return True
        else:
            return xav_a64_tcf_hits_hi_p(tcf, al_wrap((k + 1)), end)

# True when `tcf` has static-label taint on any TC slot read by mask `tcrd` (bits 0..31 = `[512+8k]`, bit 32 = wildcard,
# bits 51..58 = high slots `32..32+hi-n-1`); respects bit 16 clean overwrites performed after a callee set sentinel `-16`.
def xav_a64_tcf_hits_rd_p(tcf: XaiIntIntMap, tcrd: int) -> bool:
    hn = ((tcrd >> 51) & 255)
    if (al_num_eq(tcrd, 0) or al_num_eq(al_len(tcf), 0)):
        return None
    elif (not al_num_eq((tcrd & 4294967296), 0)):
        return xav_a64_tcf_has_sa_p(tcf)
    elif ((hn > 0) and al_truthy(xav_a64_tcf_hits_hi_p(tcf, 32, al_wrap((32 + hn))))):
        return True
    else:
        lo32 = (tcrd & 4294967295)
        if al_num_eq(lo32, 0):
            return None
        else:
            k = xav_a64_first_bit(lo32, 0)
            lo = al_wrap((512 + al_wrap((k * 8))))
            v = al_map_get_or(tcf, lo, 0)
            if ((not al_num_eq((v & 2), 0)) or ((-16 in tcf) and al_num_eq((v & 16), 0))):
                return True
            else:
                return xav_a64_tcf_hits_rd_p(tcf, (lo32 & al_wrap((lo32 - 1))))

# Read the 12-bit provenance mask of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 regs per word).
# Extract 12-bit provenance of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 lanes per word) via balanced split.
def xav_a64_p_get(r: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int) -> int:
    if (r < 15):
        if (r < 5):
            if ((r < 0) or al_num_eq(p0, 0)):
                return 0
            else:
                return ((p0 >> (al_wrap((r * 12)) & 63)) & 4095)
        elif (r < 10):
            if al_num_eq(p1, 0):
                return 0
            else:
                return ((p1 >> (al_wrap((al_wrap((r - 5)) * 12)) & 63)) & 4095)
        else:
            if al_num_eq(p2, 0):
                return 0
            else:
                return ((p2 >> (al_wrap((al_wrap((r - 10)) * 12)) & 63)) & 4095)
    elif (r < 20):
        if al_num_eq(p3, 0):
            return 0
        else:
            return ((p3 >> (al_wrap((al_wrap((r - 15)) * 12)) & 63)) & 4095)
    elif (r < 25):
        if al_num_eq(p4, 0):
            return 0
        else:
            return ((p4 >> (al_wrap((al_wrap((r - 20)) * 12)) & 63)) & 4095)
    elif (r < 30):
        if al_num_eq(p5, 0):
            return 0
        else:
            return ((p5 >> (al_wrap((al_wrap((r - 25)) * 12)) & 63)) & 4095)
    else:
        return 0

# Replace 12-bit slot `idx` (0..4) in packed 60-bit word `w` with `v`.
def xav_a64_p_put_w(w: int, idx: int, v: int) -> int:
    sh = al_wrap((idx * 12))
    clr = (al_wrap((4095 << (sh & 63))) ^ 1152921504606846975)
    return ((w & clr) | al_wrap(((v & 4095) << (sh & 63))))

# Return updated `(p0..p5)` with GPR `r` (0..29) set to 12-bit provenance `v`.
def xav_a64_p_set(r: int, v: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int) -> tuple[int, int, int, int, int, int]:
    if ((r < 0) or (r >= 30)):
        return (p0, p1, p2, p3, p4, p5)
    elif (r < 5):
        return (xav_a64_p_put_w(p0, r, v), p1, p2, p3, p4, p5)
    elif (r < 10):
        return (p0, xav_a64_p_put_w(p1, al_wrap((r - 5)), v), p2, p3, p4, p5)
    elif (r < 15):
        return (p0, p1, xav_a64_p_put_w(p2, al_wrap((r - 10)), v), p3, p4, p5)
    elif (r < 20):
        return (p0, p1, p2, xav_a64_p_put_w(p3, al_wrap((r - 15)), v), p4, p5)
    elif (r < 25):
        return (p0, p1, p2, p3, xav_a64_p_put_w(p4, al_wrap((r - 20)), v), p5)
    else:
        return (p0, p1, p2, p3, p4, xav_a64_p_put_w(p5, al_wrap((r - 25)), v))

# Union of 12-bit provenances across all GPRs set in 30-bit mask `rm`.
def xav_a64_p_read_mask(rm: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, acc: int) -> int:
    if al_num_eq(rm, 0):
        return acc
    else:
        r = xav_a64_first_bit(rm, 0)
        return xav_a64_p_read_mask((rm & al_wrap((rm - 1))), p0, p1, p2, p3, p4, p5, (acc | xav_a64_p_get(r, p0, p1, p2, p3, p4, p5)))

# Write 12-bit provenance `v` into every GPR set in 30-bit mask `wm`.
def xav_a64_p_set_mask(wm: int, v: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int) -> tuple[int, int, int, int, int, int]:
    if al_num_eq(wm, 0):
        return (p0, p1, p2, p3, p4, p5)
    else:
        r = xav_a64_first_bit(wm, 0)
        q0, q1, q2, q3, q4, q5 = xav_a64_p_set(r, v, p0, p1, p2, p3, p4, p5)
        return xav_a64_p_set_mask((wm & al_wrap((wm - 1))), v, q0, q1, q2, q3, q4, q5)

# Read 12-bit provenance of FP register `d` (0..31) from `(fp0, fp1, fph)`.
def xav_a64_fp_get(d: int, fp0: int, fp1: int, fph: int) -> int:
    if ((d < 0) or (d >= 32)):
        return 0
    elif (d < 5):
        return ((fp0 >> (al_wrap((d * 12)) & 63)) & 4095)
    elif (d < 8):
        return ((fp1 >> (al_wrap((al_wrap((d - 5)) * 12)) & 63)) & 4095)
    elif (d < 16):
        return ((fp1 >> 48) & 4095)
    else:
        return ((0 if al_num_eq((fph & xav_bit(al_wrap((d - 16)))), 0) else ((fp1 >> 36) & 4095)) | (0 if al_num_eq((fph & xav_bit(d)), 0) else 256))

# Union of 12-bit provenances across all FP registers set in 32-bit mask `fm`.
def xav_a64_fp_read_mask(fm: int, fp0: int, fp1: int, fph: int, acc: int) -> int:
    if al_num_eq(fm, 0):
        return acc
    else:
        d = xav_a64_first_bit(fm, 0)
        return xav_a64_fp_read_mask((fm & al_wrap((fm - 1))), fp0, fp1, fph, (acc | xav_a64_fp_get(d, fp0, fp1, fph)))

# Write 12-bit provenance `v` into FP register `d` (0..31) in `(fp0, fp1, fph)`.
def xav_a64_fp_set(d: int, v: int, fp0: int, fp1: int, fph: int) -> tuple[int, int, int]:
    if ((d < 0) or (d >= 32)):
        return (fp0, fp1, fph)
    elif (d < 5):
        return (xav_a64_p_put_w(fp0, d, v), fp1, fph)
    elif (d < 8):
        return (fp0, xav_a64_p_put_w(fp1, al_wrap((d - 5)), v), fph)
    elif (d < 16):
        return (fp0, (fp1 | al_wrap(((v & 4095) << 48))), fph)
    else:
        gb = xav_bit(al_wrap((d - 16)))
        ib = xav_bit(d)
        h0 = (fph & (ib ^ 4294967295))
        if al_num_eq(v, 0):
            return (fp0, fp1, (h0 & (gb ^ 4294967295)))
        else:
            return (fp0, (fp1 | al_wrap(((v & 4095) << 36))), (h0 | gb))

# Write 12-bit provenance `v` into every FP register set in 32-bit mask `dm`.
def xav_a64_fp_set_mask(dm: int, v: int, fp0: int, fp1: int, fph: int) -> tuple[int, int, int]:
    if al_num_eq(dm, 0):
        return (fp0, fp1, fph)
    else:
        d = xav_a64_first_bit(dm, 0)
        q0, q1, qh = xav_a64_fp_set(d, v, fp0, fp1, fph)
        return xav_a64_fp_set_mask((dm & al_wrap((dm - 1))), v, q0, q1, qh)

# Union of all caller-saved FP provenances (`d0..d7` and active `d16..d31`) for passing `fp-in` into a callee.
def xav_a64_fp_caller_union(fp0: int, fp1: int, fph: int) -> int:
    return ((fp0 & 4095) | (((fp0 >> 12) & 4095) | (((fp0 >> 24) & 4095) | (((fp0 >> 36) & 4095) | (((fp0 >> 48) & 4095) | ((fp1 & 4095) | (((fp1 >> 12) & 4095) | (((fp1 >> 24) & 4095) | ((0 if al_num_eq((fph & 65535), 0) else ((fp1 >> 36) & 4095)) | (0 if al_num_eq((fph >> 16), 0) else 256))))))))))

# Apply a 10-bit callee input dependency mask `dep` to caller's current `(p0, p1, afp, atc)` -> 12-bit provenance.
def xav_a64_sa_apply_dep(dep: int, p0: int, p1: int, afp: int, atc: int) -> int:
    if al_num_eq(dep, 0):
        return 0
    else:
        return (((0 if al_num_eq((dep & 1), 0) else (p0 & 4095)) | ((0 if al_num_eq((dep & 2), 0) else ((p0 >> 12) & 4095)) | ((0 if al_num_eq((dep & 4), 0) else ((p0 >> 24) & 4095)) | ((0 if al_num_eq((dep & 8), 0) else ((p0 >> 36) & 4095)) | (0 if al_num_eq((dep & 16), 0) else ((p0 >> 48) & 4095)))))) | ((0 if al_num_eq((dep & 32), 0) else (p1 & 4095)) | ((0 if al_num_eq((dep & 64), 0) else ((p1 >> 12) & 4095)) | ((0 if al_num_eq((dep & 128), 0) else ((p1 >> 24) & 4095)) | ((0 if al_num_eq((dep & 256), 0) else afp) | (0 if al_num_eq((dep & 512), 0) else atc))))))

# Union of 12-bit provenances in `x29`-slot map `sp-sa` whose 8-byte word overlaps `[lo, lo + w)`, plus `sp-unk`.
def xav_a64_sa_stk_read(sp_sa, sp_unk: int, lo: int, w: int) -> int:
    if (sp_sa is None):
        return sp_unk
    else:
        hi = al_wrap((lo + w))
        return al_map_fold((lambda acc, k, v: ((acc | v) if ((k < hi) and (al_wrap((k + 8)) > lo)) else acc)), sp_unk, sp_sa)

# Union of all 12-bit provenances stored anywhere in `sp-sa` plus `sp-unk` (for unknown-offset `sp`/`spm` loads).
def xav_a64_sa_stk_all(sp_sa, sp_unk: int) -> int:
    if (sp_sa is None):
        return sp_unk
    else:
        return al_map_fold((lambda acc, _k, v: (acc | v)), sp_unk, sp_sa)

# Update one exact 8-byte `x29` stack slot `lo` in `sp-sa` to 12-bit provenance `v` (dropping 0 entries).
def xav_a64_sa_stk_put(sp_sa, lo: int, v: int):
    if al_num_eq(v, 0):
        if ((not (sp_sa is None)) and (lo in sp_sa)):
            m1 = map_del(sp_sa, lo)
            if al_num_eq(al_len(m1), 0):
                return None
            else:
                return m1
        else:
            return sp_sa
    elif (sp_sa is None):
        return map_put({}, lo, v)
    else:
        return map_put(sp_sa, lo, v)

# Join two `x29`-slot provenance maps by pointwise bitwise OR of 12-bit masks.
def xav_a64_sa_stk_join(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    elif al_eq(a, b):
        return a
    else:
        return al_map_fold((lambda acc, k, v: (
            lambda ov:
                (acc if al_num_eq((ov | v), ov) else map_put(acc, k, (ov | v)))
        )(al_map_get_or(acc, k, 0))), a, b)

# Exact equality of two `x29`-slot provenance maps.
def xav_a64_sa_stk_eq_p(a, b) -> bool:
    if al_eq(a, b):
        return True
    elif ((a is None) or (b is None)):
        return None
    elif (not al_num_eq(al_len(a), al_len(b))):
        return None
    else:
        return al_map_fold((lambda acc, k, v: (al_bool(al_num_eq(al_map_get_or(b, k, -1), v)) if al_truthy(acc) else None)), True, a)

# Accumulate a single 12-bit provenance `v` for return GPR lane `r` (0..7) into `(gen, g0, g1)`.
def xav_a64_sa_acc_gpr(r: int, v: int, gen: int, g0: int, g1: int) -> tuple[int, int, int]:
    if al_num_eq(v, 0):
        return (gen, g0, g1)
    else:
        ng = (gen if al_num_eq((v & 1024), 0) else (gen | xav_bit(r)))
        d = ((v & 1023) | (0 if al_num_eq((v & 2048), 0) else 512))
        if (r < 4):
            return (ng, (g0 | al_wrap((d << (al_wrap((r * 10)) & 63)))), g1)
        else:
            return (ng, g0, (g1 | al_wrap((d << (al_wrap((al_wrap((r - 4)) * 10)) & 63)))))

# Accumulate a single 12-bit provenance `v` for return FP lane `d` (0..7) into `(gen, f0, f1)`.
def xav_a64_sa_acc_fp(d: int, v: int, gen: int, f0: int, f1: int) -> tuple[int, int, int]:
    if al_num_eq(v, 0):
        return (gen, f0, f1)
    else:
        ng = (gen if al_num_eq((v & 1024), 0) else (gen | xav_bit(al_wrap((d + 8)))))
        dep = ((v & 1023) | (0 if al_num_eq((v & 2048), 0) else 512))
        if (d < 4):
            return (ng, (f0 | al_wrap((dep << (al_wrap((d * 10)) & 63)))), f1)
        else:
            return (ng, f0, (f1 | al_wrap((dep << (al_wrap((al_wrap((d - 4)) * 10)) & 63)))))

# Union of all 12-bit provenances written to TC slots in `tc` (`nil` or `(cons tc-map tc-unk)`).
def xav_a64_sa_tc_out(tc) -> int:
    if (tc is None):
        return 0
    else:
        return al_map_fold((lambda acc, _k, v: (acc | v)), tail(tc), head(tc))

# Convert TC read `[lo, lo + w)` to a 33-bit read mask (bits 0..31 = exact 8B slots `[512..768)`, bit 32 = any other);
# `[216, 224)` (`mv-count`) is tracked lazily via provenance bit 11 (`2048`) and promotes to bit 32 only if it reaches
# a store, call argument, or return.
def xav_a64_sa_tc_rd_bit(lo: int, w: int) -> int:
    if (not al_truthy(xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + w))))):
        return 0
    elif (al_num_eq(lo, 216) and al_num_eq(w, 8)):
        return 0
    elif (al_num_eq(w, 8) and (lo >= 512) and (lo < 768) and al_num_eq((lo & 7), 0)):
        return xav_bit((al_wrap((lo - 512)) >> 3))
    elif (al_num_eq(w, 8) and (lo >= 768) and (lo < 2808) and al_num_eq((lo & 7), 0)):
        return al_wrap((al_wrap(((al_wrap((lo - 512)) >> 3) - 31)) << 51))
    else:
        return 4294967296

# Fold high TC extra-arg slots `k` in `[k, end)` (`lo = 512 + 8*k >= 768`) against caller TC state `tc`.
# local
def xav_a64_sa_tc_arg_hi(tc, k: int, end: int, acc_v: int, acc_r: int) -> tuple[int, int]:
    if (k >= end):
        return (acc_v, acc_r)
    else:
        lo = al_wrap((512 + al_wrap((k * 8))))
        if ((not (tc is None)) and (lo in head(tc))):
            return xav_a64_sa_tc_arg_hi(tc, al_wrap((k + 1)), end, (acc_v | (head(tc).get(lo) | tail(tc))), acc_r)
        else:
            return xav_a64_sa_tc_arg_hi(tc, al_wrap((k + 1)), end, (acc_v | (512 | (0 if (tc is None) else tail(tc)))), xav_a64_sa_tr_or(acc_r, al_wrap((al_wrap((k - 31)) << 51))))

# Compute `(values atc pass-tcrd)` for a callee reading TC slot mask `tcrd` under caller TC state `tc`: slots
# overwritten in `tc` pass their stored provenance (not `tc-in`), while unwritten slots pass `512` (or exact slot bit
# `1 << k` when `tc-probe` is set for `k < 8`) and propagate upward.
def xav_a64_sa_tc_arg_for(tc, tcrd: int, acc_v: int, acc_r: int, tc_probe: int) -> tuple[int, int]:
    hn = ((tcrd >> 51) & 255)
    if al_num_eq(tcrd, 0):
        return (acc_v, acc_r)
    elif (not al_num_eq((tcrd & 4294967296), 0)):
        return ((acc_v | (512 | xav_a64_sa_tc_out(tc))), xav_a64_sa_tr_or(acc_r, 4294967296))
    elif (hn > 0):
        av1, ar1 = xav_a64_sa_tc_arg_hi(tc, 32, al_wrap((32 + hn)), acc_v, acc_r)
        return xav_a64_sa_tc_arg_for(tc, (tcrd & 4294967295), av1, ar1, tc_probe)
    else:
        k = xav_a64_first_bit(tcrd, 0)
        lo = al_wrap((512 + al_wrap((k * 8))))
        rest = (tcrd & al_wrap((tcrd - 1)))
        ib = (xav_bit(k) if (al_num_eq(tc_probe, 1) and (k < 8)) else (xav_bit(al_wrap((k - 8))) if (al_num_eq(tc_probe, 2) and (k >= 8) and (k < 16)) else 512))
        if ((not (tc is None)) and (lo in head(tc))):
            return xav_a64_sa_tc_arg_for(tc, rest, (acc_v | (head(tc).get(lo) | tail(tc))), acc_r, tc_probe)
        else:
            return xav_a64_sa_tc_arg_for(tc, rest, (acc_v | (ib | (0 if (tc is None) else tail(tc)))), xav_a64_sa_tr_or(acc_r, xav_bit(k)), tc_probe)

# Read `(values prov rd-bit)` for TC bytes `[lo, lo + w)` under `tc`: overwritten exact slots yield their stored
# provenance and `rd-bit = 0`, `[216, 224)` yields lazy bit 11 (`2048`), and other untouched writable slots yield `512`
# (or exact slot bit `1 << (k - 8*(tc-probe - 1))` when `tc-probe` is `1` for `0..7` or `2` for `8..15`).
def xav_a64_sa_tc_read_info(tc, lo: int, w: int, tc_probe: int) -> tuple[int, int]:
    is_mv = (al_bool(al_num_eq(lo, 216)) and al_bool(al_num_eq(w, 8)))
    in_ea = xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + w)))
    in_bit = (2048 if al_truthy(is_mv) else (xav_bit((al_wrap((lo - 512)) >> 3)) if (al_num_eq(tc_probe, 1) and
        al_num_eq(w, 8) and
        (lo >= 512) and
        (lo < 576) and
        al_num_eq((lo & 7), 0)) else (xav_bit(al_wrap(((al_wrap((lo - 512)) >> 3) - 8))) if (al_num_eq(tc_probe, 2) and
        al_num_eq(w, 8) and
        (lo >= 576) and
        (lo < 640) and
        al_num_eq((lo & 7), 0)) else (512 if al_truthy(in_ea) else 0))))
    if (tc is None):
        if al_num_eq(in_bit, 0):
            return (0, 0)
        else:
            return (in_bit, xav_a64_sa_tc_rd_bit(lo, w))
    elif (al_num_eq(w, 8) and (lo in head(tc))):
        return ((head(tc).get(lo) | tail(tc)), 0)
    else:
        return ((in_bit | tail(tc)), (0 if al_num_eq(in_bit, 0) else xav_a64_sa_tc_rd_bit(lo, w)))

# Record an exact 8-byte TC extra-arg store at `lo` with provenance `v` (preserving 0 to clear `tc-in` at `lo`).
def xav_a64_sa_tc_put(tc, lo: int, v: int):
    if (tc is None):
        return cons(map_put({}, lo, v), 0)
    else:
        return cons(map_put(head(tc), lo, v), tail(tc))

# Record an unknown-offset or callee-returned TC taint `v` into `tc`.
def xav_a64_sa_tc_or_unk(tc, v: int):
    if al_num_eq(v, 0):
        return tc
    elif (tc is None):
        return cons({}, v)
    else:
        return cons(head(tc), (tail(tc) | v))

# Sound join of two TC state representations `a` and `b` (an extra-arg slot overwritten on only one edge keeps `512`).
def xav_a64_sa_tc_join(a, b):
    if al_eq(a, b):
        return a
    elif (a is None):
        return cons(al_map_fold((lambda m, k, v: map_put(m, k, (v | 512))), {}, head(b)), tail(b))
    elif (b is None):
        return cons(al_map_fold((lambda m, k, v: map_put(m, k, (v | 512))), {}, head(a)), tail(a))
    else:
        ma = head(a)
        mb = head(b)
        m1 = al_map_fold((lambda m, k, va: map_put(m, k, (va | (mb.get(k) if (k in mb) else 512)))), {}, ma)
        m2 = al_map_fold((lambda m, k, vb: (m if (k in m) else map_put(m, k, (vb | 512)))), m1, mb)
        return cons(m2, (tail(a) | tail(b)))

# Exact equality of two TC state representations `a` and `b`.
def xav_a64_sa_tc_eq_p(a, b) -> bool:
    if al_eq(a, b):
        return True
    elif ((a is None) or (b is None)):
        return None
    elif (not al_num_eq(tail(a), tail(b))):
        return None
    else:
        return xav_a64_sa_stk_eq_p(head(a), head(b))

# Flat-lattice join for `err-k` (slot 6 of 7-vec summary): `-281474976710658` = empty (no tainted-`x1` return yet),
# any 48-bit constant (`xav-a64-k48-p`) = single proven `x0` discriminant, `-281474976710657` = multiple/unknown.
def xav_a64_sa_errk_join(a: int, b: int) -> int:
    if al_num_eq(a, -281474976710658):
        return b
    elif al_num_eq(b, -281474976710658):
        return a
    elif al_num_eq(a, b):
        return a
    else:
        return -281474976710657

# Update tracked exact 48-bit `x0` constant `x0k` (`-281474976710657` = unknown) across `movz`/`movk` on `x0`.
def xav_a64_sa_step_x0k(op: str, ins: list[Any], x0k: int) -> int:
    if (not al_equal(xav_i1(ins), 0)):
        return x0k
    elif (al_eq(op, sym("movz")) and (xav_i3(ins) <= 2)):
        return al_wrap((xav_i2(ins) << (al_wrap((xav_i3(ins) * 16)) & 63)))
    elif (al_eq(op, sym("movk")) and al_truthy(xav_a64_k48_p(x0k)) and (xav_i3(ins) <= 2)):
        hw = xav_i3(ins)
        lo = (x0k & 281474976710655)
        nlo = ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63))))
        if (x0k < 0):
            return al_wrap((nlo - 281474976710656))
        else:
            return nlo
    else:
        return -281474976710657

