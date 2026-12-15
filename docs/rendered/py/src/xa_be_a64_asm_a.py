# [Alien pure view (python) | 157 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Read-only presence check for `r` in copy alist to avoid allocating when absent.
def xa_be_a64_peep_al_has_copy_p(r: int, al: XaBeA64RegPairList) -> bool:
    if (al is None):
        return None
    elif (al_num_eq(head(head(al)), r) or al_num_eq(tail(head(al)), r)):
        return True
    else:
        return xa_be_a64_peep_al_has_copy_p(r, tail(al))

# Remove all register-copy entries mentioning `r`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
def xa_be_a64_peep_al_del_copy_loop(r: int, al: XaBeA64RegPairList, peer: int, acc: XaBeA64RegPairList) -> XaBeA64RegPairList:
    if (al is None):
        return acc
    else:
        p = head(al)
        if (al_num_eq(head(p), r) or al_num_eq(tail(p), r)):
            other = (tail(p) if al_num_eq(head(p), r) else head(p))
            if al_num_eq(other, r):
                return xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            elif (peer < 0):
                return xa_be_a64_peep_al_del_copy_loop(r, tail(al), other, acc)
            elif al_num_eq(other, peer):
                return xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            else:
                return xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, cons(cons(other, peer), acc))
        else:
            return xa_be_a64_peep_al_del_copy_loop(r, tail(al), peer, cons(p, acc))

# Remove register-copy entries mentioning `r`, returning `al` unchanged without allocation when absent.
def xa_be_a64_peep_al_del_copy(r: int, al: XaBeA64RegPairList, acc: XaBeA64RegPairList) -> XaBeA64RegPairList:
    if ((acc is None) and (not al_truthy(xa_be_a64_peep_al_has_copy_p(r, al)))):
        return al
    else:
        return xa_be_a64_peep_al_del_copy_loop(r, al, -1, acc)

# Read-only presence check for `r` in CSE alist (including 2-reg `orr-r` entries) to avoid allocating when absent.
def xa_be_a64_peep_al_has_and_p(r: int, al) -> bool:
    if (al is None):
        return None
    elif al_truthy((
        lambda p:
            (
                al_bool(al_num_eq(head(p), r)) or
                (
                    al_bool(al_num_eq(head(tail(p)), r)) or
                    (al_eq(nth(1, tail(p)), sym("orr-r")) and al_bool(al_num_eq(nth(2, tail(p)), r)))
                )
            )
    )(head(al))):
        return True
    else:
        return xa_be_a64_peep_al_has_and_p(r, tail(al))

# Tail-recursive filter removing CSE entries mentioning `r` (including 2-reg `orr-r` entries).
def xa_be_a64_peep_al_del_and_loop(r: int, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        if (al_num_eq(head(p), r) or
            al_num_eq(head(tail(p)), r) or
            (al_eq(nth(1, tail(p)), sym("orr-r")) and al_num_eq(nth(2, tail(p)), r))):
            return xa_be_a64_peep_al_del_and_loop(r, tail(al), acc)
        else:
            return xa_be_a64_peep_al_del_and_loop(r, tail(al), cons(p, acc))

# Remove all bitmask-AND/CSE cache entries whose target or source register equals `r` (zero-alloc when absent).
def xa_be_a64_peep_al_del_and(r: int, al, acc):
    if ((acc is None) and (not al_truthy(xa_be_a64_peep_al_has_and_p(r, al)))):
        return al
    else:
        return xa_be_a64_peep_al_del_and_loop(r, al, acc)

# Read-only presence check for register `r` in slot cache alist.
def xa_be_a64_peep_al_has_slot_reg_p(r: int, al: XaBeA64RegPairList) -> bool:
    if (al is None):
        return None
    elif al_num_eq(tail(head(al)), r):
        return True
    else:
        return xa_be_a64_peep_al_has_slot_reg_p(r, tail(al))

# Tail-recursive filter removing slot-cache entries holding register `r`.
def xa_be_a64_peep_al_del_slot_reg_loop(r: int, al: XaBeA64RegPairList, acc: XaBeA64RegPairList) -> XaBeA64RegPairList:
    if (al is None):
        return acc
    else:
        p = head(al)
        if al_num_eq(tail(p), r):
            return xa_be_a64_peep_al_del_slot_reg_loop(r, tail(al), acc)
        else:
            return xa_be_a64_peep_al_del_slot_reg_loop(r, tail(al), cons(p, acc))

# Invalidate cached stack-slot entries holding register `r` (zero-alloc when absent).
def xa_be_a64_peep_al_del_slot_reg(r: int, al: XaBeA64RegPairList, acc: XaBeA64RegPairList) -> XaBeA64RegPairList:
    if ((acc is None) and (not al_truthy(xa_be_a64_peep_al_has_slot_reg_p(r, al)))):
        return al
    else:
        return xa_be_a64_peep_al_del_slot_reg_loop(r, al, acc)

# Read-only presence check for offset `off` in slot cache alist.
def xa_be_a64_peep_al_has_slot_off_p[V](off: int, al: XaBeA64Alist[int, V]) -> bool:
    if (al is None):
        return None
    elif al_num_eq(head(head(al)), off):
        return True
    else:
        return xa_be_a64_peep_al_has_slot_off_p(off, tail(al))

# Tail-recursive filter removing slot-cache entries for frame offset `off`.
def xa_be_a64_peep_al_del_slot_off_loop[V](off: int, al: XaBeA64Alist[int, V], acc: XaBeA64Alist[int, V]) -> XaBeA64Alist[int, V]:
    if (al is None):
        return acc
    else:
        p = head(al)
        if al_num_eq(head(p), off):
            return xa_be_a64_peep_al_del_slot_off_loop(off, tail(al), acc)
        else:
            return xa_be_a64_peep_al_del_slot_off_loop(off, tail(al), cons(p, acc))

# Invalidate cached stack-slot entries for frame offset `off` (zero-alloc when absent).
def xa_be_a64_peep_al_del_slot_off[V](off: int, al: XaBeA64Alist[int, V], acc: XaBeA64Alist[int, V]) -> XaBeA64Alist[int, V]:
    if ((acc is None) and (not al_truthy(xa_be_a64_peep_al_has_slot_off_p(off, al)))):
        return al
    else:
        return xa_be_a64_peep_al_del_slot_off_loop(off, al, acc)

# Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
def xa_be_a64_peep_al_del_slot_overlap[V](off: int, w: int, al: XaBeA64Alist[int, V], acc: XaBeA64Alist[int, V]) -> XaBeA64Alist[int, V]:
    if (al is None):
        return acc
    else:
        p = head(al)
        k = head(p)
        if ((al_wrap((k + w)) > off) and (k < al_wrap((off + w)))):
            return xa_be_a64_peep_al_del_slot_overlap(off, w, tail(al), acc)
        else:
            return xa_be_a64_peep_al_del_slot_overlap(off, w, tail(al), cons(p, acc))

# Collect the set of all labels referenced by branches, address loads, or jump-table entries in an AArch64 IR list.
def xa_be_a64_peep_count_refs(xs, ref_m):
    if (xs is None):
        return ref_m
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            l = nth(1, ins)
            return xa_be_a64_peep_count_refs(tail(xs), (ref_m if (l in ref_m) else map_put(ref_m, l, True)))
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            l = nth(2, ins)
            return xa_be_a64_peep_count_refs(tail(xs), (ref_m if (l in ref_m) else map_put(ref_m, l, True)))
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("adr-str-x")):
            l = nth(3, ins)
            return xa_be_a64_peep_count_refs(tail(xs), (ref_m if (l in ref_m) else map_put(ref_m, l, True)))
        else:
            return xa_be_a64_peep_count_refs(tail(xs), ref_m)

# Return the first non-label tail `(ins . after)` at or after the front of `xs`, or nil.
def xa_be_a64_peep_first_nonlbl_tail(xs):
    if (xs is None):
        return None
    elif al_eq(head(head(xs)), sym("lbl")):
        return xa_be_a64_peep_first_nonlbl_tail(tail(xs))
    else:
        return xs

# Map local labels whose first non-label instruction is `(b M)` to `M` in `jmp-m`, and local labels starting with
# `cbz`/`cbnz`/`tbz`/`tbnz` to `(op r bit-or-nil tgt fall-lbl)` in `cond-m`, while tracking fallthrough `(b L)` in one pass.
def xa_be_a64_peep_build_jmp_map_ex(xs, jmp_m, cond_m, has_ft):
    if (xs is None):
        return [jmp_m, cond_m, has_ft]
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if (al_eq(op, sym("lbl")) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
            l = nth(1, ins)
            tl = xa_be_a64_peep_first_nonlbl_tail(r1)
            nxt = (None if (tl is None) else head(tl))
            nop = (None if (nxt is None) else head(nxt))
            if (pairp(r1) and
                al_eq(head(head(r1)), sym("lbl")) and
                al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(r1)))) and
                (not al_equal(nth(1, head(r1)), l))):
                return xa_be_a64_peep_build_jmp_map_ex(r1, map_put(jmp_m, l, nth(1, head(r1))), cond_m, has_ft)
            elif (al_eq(nop, sym("b")) and
                al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, nxt))) and
                (not al_equal(nth(1, nxt), l))):
                return xa_be_a64_peep_build_jmp_map_ex(r1, map_put(jmp_m, l, nth(1, nxt)), cond_m, has_ft)
            elif (al_eq(nop, sym("cbz")) or al_eq(nop, sym("cbnz"))):
                aft = tail(tl)
                fl = (
                    nth(1, head(aft))
                    if (pairp(aft) and
                        al_eq(head(head(aft)), sym("lbl")) and
                        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(aft)))))
                    else None
                )
                return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, map_put(cond_m, l, [nop, nth(1, nxt), None, nth(2, nxt), fl]), has_ft)
            elif (al_eq(nop, sym("tbz")) or al_eq(nop, sym("tbnz"))):
                aft = tail(tl)
                fl = (
                    nth(1, head(aft))
                    if (pairp(aft) and
                        al_eq(head(head(aft)), sym("lbl")) and
                        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(aft)))))
                    else None
                )
                return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, map_put(cond_m, l, [nop, nth(1, nxt), nth(2, nxt), nth(3, nxt), fl]), has_ft)
            else:
                return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, has_ft)
        elif ((not al_truthy(has_ft)) and
            al_eq(op, sym("b")) and
            al_truthy(xa_be_a64_peep_leading_lbl_p(r1, nth(1, ins)))):
            return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, True)
        else:
            return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, has_ft)

# Follow a local jump-threading chain up to `fuel` hops, stopping on cycles or non-threaded targets.
def xa_be_a64_peep_resolve_jmp(lbl, jmp_m, fuel):
    if (fuel <= 0):
        return lbl
    else:
        nxt = jmp_m.get(lbl)
        if ((nxt is None) or al_equal(nxt, lbl)):
            return lbl
        else:
            return xa_be_a64_peep_resolve_jmp(nxt, jmp_m, al_wrap((fuel - 1)))

# Thread a `cbz`/`cbnz`/`tbz`/`tbnz` target past a known-condition branch at `l` using `cond-m` and `jmp-m`.
# local
def xa_be_a64_peep_thread_cond_tgt(op, r, bit, l, jmp_m, cond_m, fuel):
    if ((fuel <= 0) or (cond_m is None) or (not (l in cond_m))):
        return l
    else:
        ci = cond_m.get(l)
        cop = nth(0, ci)
        cr = nth(1, ci)
        cbit = nth(2, ci)
        ctgt = nth(3, ci)
        cfl = nth(4, ci)
        if ((not al_equal(cr, r)) or (not al_equal(cbit, bit))):
            return l
        elif (al_eq(op, cop) and al_truthy(xa_be_x64_peep_local_lbl_p(ctgt)) and (not al_equal(ctgt, l))):
            nl = (
                xa_be_a64_peep_resolve_jmp(ctgt, jmp_m, 8)
                if ((not (jmp_m is None)) and (ctgt in jmp_m))
                else ctgt
            )
            if al_equal(nl, l):
                return l
            else:
                return xa_be_a64_peep_thread_cond_tgt(op, r, bit, nl, jmp_m, cond_m, al_wrap((fuel - 1)))
        elif ((not (cfl is None)) and
            (not al_equal(cfl, l)) and
            ((al_eq(op, sym("cbz")) and al_eq(cop, sym("cbnz"))) or
                (al_eq(op, sym("cbnz")) and al_eq(cop, sym("cbz"))) or
                (al_eq(op, sym("tbz")) and al_eq(cop, sym("tbnz"))) or
                (al_eq(op, sym("tbnz")) and al_eq(cop, sym("tbz"))))):
            nl = (
                xa_be_a64_peep_resolve_jmp(cfl, jmp_m, 8)
                if ((not (jmp_m is None)) and (cfl in jmp_m))
                else cfl
            )
            if al_equal(nl, l):
                return l
            else:
                return xa_be_a64_peep_thread_cond_tgt(op, r, bit, nl, jmp_m, cond_m, al_wrap((fuel - 1)))
        else:
            return l

# Rewrite local branch targets through `jmp-m` and `cond-m` and drop fallthrough `(b L)` right before `(lbl L)`.
def xa_be_a64_peep_rewrite_jmps_ex(xs, jmp_m, cond_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("b")):
            l = nth(1, ins)
            nl = (xa_be_a64_peep_resolve_jmp(l, jmp_m, 8) if ((not (jmp_m is None)) and (l in jmp_m)) else l)
            if al_truthy(xa_be_a64_peep_leading_lbl_p(r1, nl)):
                return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, acc)
            else:
                return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons((ins if al_equal(nl, l) else [sym("b"), nl]), acc))
        elif al_equal(__xar_case_k, sym("bcond")):
            l = nth(2, ins)
            nl = (xa_be_a64_peep_resolve_jmp(l, jmp_m, 8) if ((not (jmp_m is None)) and (l in jmp_m)) else l)
            nins = (ins if al_equal(nl, l) else [sym("bcond"), nth(1, ins), nl])
            return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(nins, acc))
        elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
            r = nth(1, ins)
            l = nth(2, ins)
            l1 = (xa_be_a64_peep_resolve_jmp(l, jmp_m, 8) if ((not (jmp_m is None)) and (l in jmp_m)) else l)
            nl = xa_be_a64_peep_thread_cond_tgt(op, r, None, l1, jmp_m, cond_m, 4)
            nins = (ins if al_equal(nl, l) else [op, r, nl])
            return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(nins, acc))
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
            r = nth(1, ins)
            bit = nth(2, ins)
            l = nth(3, ins)
            l1 = (xa_be_a64_peep_resolve_jmp(l, jmp_m, 8) if ((not (jmp_m is None)) and (l in jmp_m)) else l)
            nl = xa_be_a64_peep_thread_cond_tgt(op, r, bit, l1, jmp_m, cond_m, 4)
            nins = (ins if al_equal(nl, l) else [op, r, bit, nl])
            return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(nins, acc))
        else:
            return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, cons(ins, acc))

# Thread local `L: b M` chains, known-condition `cbz`/`cbnz`/`tbz`/`tbnz` targets, and prune fallthrough `(b L)`.
def xa_be_a64_peep_thread_jmps(ir_list):
    r = xa_be_a64_peep_build_jmp_map_ex(ir_list, {}, {}, None)
    jm = nth(0, r)
    cm = nth(1, r)
    has_jm = al_bool((al_len(jm) > 0))
    has_cm = al_bool((al_len(cm) > 0))
    if (al_truthy(has_jm) or al_truthy(has_cm) or al_truthy(nth(2, r))):
        return xa_be_a64_peep_rewrite_jmps_ex(ir_list, (jm if al_truthy(has_jm) else None), (cm if al_truthy(has_cm) else None), None)
    else:
        return ir_list

# Remove unreferenced local `(lbl L)` definitions so adjacent instructions across fallthrough boundaries fuse.
def xa_be_a64_peep_strip_unref_lbls_loop(xs, ref_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("lbl")) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in ref_m))):
            return xa_be_a64_peep_strip_unref_lbls_loop(tail(xs), ref_m, acc)
        else:
            return xa_be_a64_peep_strip_unref_lbls_loop(tail(xs), ref_m, cons(ins, acc))

# Check whether `xs` contains any unreferenced local `(lbl L)` entry.
def xa_be_a64_peep_has_unref_lbl_p(xs, ref_m):
    if (xs is None):
        return None
    elif (al_eq(head(head(xs)), sym("lbl")) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))) and
        (not (nth(1, head(xs)) in ref_m))):
        return True
    else:
        return xa_be_a64_peep_has_unref_lbl_p(tail(xs), ref_m)

# Strip unreferenced local labels from `xs` only when at least one exists (zero-alloc fast path).
def xa_be_a64_peep_strip_unref_lbls(xs, ref_m):
    if al_truthy(xa_be_a64_peep_has_unref_lbl_p(xs, ref_m)):
        return xa_be_a64_peep_strip_unref_lbls_loop(xs, ref_m, None)
    else:
        return xs

# Skip consecutive unreferenced local `(lbl ...)` entries at the front of `xs`.
def xa_be_a64_peep_skip_unref_lbls(xs, ref_m):
    if (xs is None):
        return xs
    elif (al_eq(head(head(xs)), sym("lbl")) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))) and
        (not (nth(1, head(xs)) in ref_m))):
        return xa_be_a64_peep_skip_unref_lbls(tail(xs), ref_m)
    else:
        return xs

# Identify instructions that unconditionally overwrite NZCV flags or transfer across a flag-clobbering ABI boundary.
def xa_be_a64_peep_flag_sink_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("brk")):
        return True
    else:
        return None

# Identify instructions that read NZCV condition flags (including `mrs-sysreg` which can read `NZCV`).
def xa_be_a64_peep_flag_reader_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")):
        return True
    else:
        return None

# Look up to `fuel` flag-transparent instructions ahead (and across known-dead `b` targets) to prove NZCV flags dead.
def xa_be_a64_peep_flags_dead_next_p(rest, flag_m, fuel):
    if (rest is None):
        return True
    elif (fuel <= 0):
        return None
    else:
        ins = head(rest)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_flag_sink_p(op)):
            return True
        elif al_truthy(xa_be_a64_peep_flag_reader_p(op)):
            return None
        elif al_eq(op, sym("b")):
            return (
                al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) or
                (al_bool((not (flag_m is None))) and al_bool((nth(1, ins) in flag_m)))
            )
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far"))):
            if ((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) or
                ((not (flag_m is None)) and (nth(2, ins) in flag_m))):
                return xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))):
            if ((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(3, ins)))) or
                ((not (flag_m is None)) and (nth(3, ins) in flag_m))):
                return xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_eq(op, sym("b-far")) or al_eq(op, sym("br"))):
            return None
        else:
            return xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))

# Single-block lookahead (up to `fuel` steps) proving NZCV flags dead BEFORE falling out of the current block.
# Unlike `flags-dead-next-p`, reaching `(null rest)` returns `nil` because a basic block may fall through to a flag reader.
def xa_be_a64_peep_flags_dead_blk_p(rest, flag_m, fuel):
    if ((rest is None) or (fuel <= 0)):
        return None
    else:
        ins = head(rest)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_flag_sink_p(op)):
            return True
        elif al_truthy(xa_be_a64_peep_flag_reader_p(op)):
            return None
        elif al_eq(op, sym("b")):
            return (
                al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) or
                (al_bool((not (flag_m is None))) and al_bool((nth(1, ins) in flag_m)))
            )
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("br"))):
            return None
        else:
            return xa_be_a64_peep_flags_dead_blk_p(tail(rest), flag_m, al_wrap((fuel - 1)))

# Scan up to `fuel` straight-line flag-transparent ops at a label entry; return `'dead`, `'live`, or `(cons 'jmp tgt)`.
# local
def xa_be_a64_peep_flags_dead_or_jmp(rest, fuel):
    if (rest is None):
        return sym("dead")
    elif (fuel <= 0):
        return sym("live")
    else:
        ins = head(rest)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_flag_sink_p(op)):
            return sym("dead")
        elif al_truthy(xa_be_a64_peep_flag_reader_p(op)):
            return sym("live")
        elif al_eq(op, sym("b")):
            tgt = nth(1, ins)
            if al_truthy(xa_be_x64_peep_local_lbl_p(tgt)):
                return cons(sym("jmp"), tgt)
            else:
                return sym("dead")
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("br"))):
            return sym("live")
        else:
            return xa_be_a64_peep_flags_dead_or_jmp(tail(rest), al_wrap((fuel - 1)))

# Propagate `flag-m` across local unconditional jump stubs `(l . tgt)` until convergence (bounded at 3 passes).
# local
def xa_be_a64_peep_flag_jmp_pass(fjmps, flag_m, rem, changed):
    if (fjmps is None):
        return cons(changed, cons(flag_m, rem))
    else:
        pr = head(fjmps)
        l = head(pr)
        tgt = tail(pr)
        if (tgt in flag_m):
            return xa_be_a64_peep_flag_jmp_pass(tail(fjmps), map_put(flag_m, l, True), rem, True)
        else:
            return xa_be_a64_peep_flag_jmp_pass(tail(fjmps), flag_m, cons(pr, rem), changed)

# Resolve collected `(lbl . tgt)` flag-forwarding stubs against `flag-m` with up to `iters` fixed-point sweeps.
# local
def xa_be_a64_peep_flag_jmp_resolve(fjmps, flag_m, iters):
    if ((fjmps is None) or (iters <= 0)):
        return flag_m
    else:
        r = xa_be_a64_peep_flag_jmp_pass(fjmps, flag_m, None, None)
        if al_truthy(head(r)):
            return xa_be_a64_peep_flag_jmp_resolve(tail(tail(r)), head(tail(r)), al_wrap((iters - 1)))
        else:
            return head(tail(r))

# Prove NZCV flags are dead on both the fallthrough path and the branch target `tgt`.
def xa_be_a64_peep_flags_dead_both_p(rest, tgt, flag_m):
    return (
        (al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt)))) or al_bool((tgt in flag_m)))
        if al_truthy(xa_be_a64_peep_flags_dead_next_p(rest, flag_m, 16))
        else None
    )

# Return true when a straight-line label body reaches single-GPR `ret` (`str-x 31 28 224` + epilogue + `ret`)
# without reading any caller-saved GPR `x1..x17`.
def xa_be_a64_peep_ret1_body_p(xs, seen_clr, fuel):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("ret")):
            return seen_clr
        elif al_equal(__xar_case_k, sym("lbl")):
            return xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
        elif al_equal(__xar_case_k, sym("str-x")):
            if (al_equal(nth(1, ins), 31) and al_equal(nth(2, ins), 28) and al_equal(nth(3, ins), 224)):
                return xa_be_a64_peep_ret1_body_p(tail(xs), True, al_wrap((fuel - 1)))
            else:
                return None
        elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            if al_equal(nth(1, ins), 0):
                return xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            else:
                return None
        elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")):
            if ((al_equal(nth(1, ins), 0) and al_equal(nth(2, ins), 0)) or
                (al_equal(nth(2, ins), 29) and (nth(1, ins) >= 19) and (nth(1, ins) <= 28))):
                return xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            else:
                return None
        elif al_equal(__xar_case_k, sym("ldp-off")):
            if (al_equal(nth(3, ins), 29) and
                (nth(1, ins) >= 19) and
                (nth(1, ins) <= 28) and
                (nth(2, ins) >= 19) and
                (nth(2, ins) <= 28)):
                return xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            else:
                return None
        elif al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldp-d-off")):
            if al_equal(nth((3 if al_eq(op, sym("ldp-d-off")) else 2), ins), 29):
                return xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            else:
                return None
        elif al_equal(__xar_case_k, sym("mov-rr")):
            if ((al_equal(nth(1, ins), 31) and al_equal(nth(2, ins), 29)) or
                (al_equal(nth(1, ins), 0) and (nth(2, ins) >= 19) and (nth(2, ins) <= 28))):
                return xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            else:
                return None
        elif al_equal(__xar_case_k, sym("ldp-post")):
            if (al_equal(nth(1, ins), 29) and al_equal(nth(2, ins), 30) and al_equal(nth(3, ins), 31)):
                return xa_be_a64_peep_ret1_body_p(tail(xs), seen_clr, al_wrap((fuel - 1)))
            else:
                return None
        else:
            return None

# Increment a label reference count in `ref-m`, saturating at 2 since consumers only distinguish 0, 1, or >=2.
def xa_be_a64_peep_bump_ref(ref_m, l):
    c = ref_m.get(l)
    if (c is None):
        return map_put(ref_m, l, 1)
    elif al_num_eq(c, 1):
        return map_put(ref_m, l, 2)
    else:
        return ref_m

# Internal loop collecting label refs, flag-dead labels (+ forwarding jump stubs), single-return labels, and back-edge labels.
# local
def xa_be_a64_peep_label_info_loop(xs, ref_m, flag_m, fjmps, ret1_m, seen, back_m):
    if (xs is None):
        return [ref_m, xa_be_a64_peep_flag_jmp_resolve(fjmps, flag_m, 3), ret1_m, back_m]
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            l = head(tail(ins))
            fd = xa_be_a64_peep_flags_dead_or_jmp(rest, 16)
            fm1 = (map_put(flag_m, l, True) if al_eq(fd, sym("dead")) else flag_m)
            fj1 = (cons(cons(l, tail(fd)), fjmps) if pairp(fd) else fjmps)
            r1m = (map_put(ret1_m, l, True) if al_truthy(xa_be_a64_peep_ret1_body_p(rest, None, 14)) else ret1_m)
            return xa_be_a64_peep_label_info_loop(rest, ref_m, fm1, fj1, r1m, map_put(seen, l, True), back_m)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            l = head(tail(ins))
            return xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (map_put(back_m, l, True) if ((l in seen) and (not (l in back_m))) else back_m))
        elif al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            l = head(tail(ins))
            return xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (back_m if (l in back_m) else map_put(back_m, l, True)))
        elif al_equal(__xar_case_k, sym("bl")):
            l = head(tail(ins))
            if al_truthy(xa_be_x64_peep_local_lbl_p(l)):
                return xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (back_m if (l in back_m) else map_put(back_m, l, True)))
            else:
                return xa_be_a64_peep_label_info_loop(rest, ref_m, flag_m, fjmps, ret1_m, seen, back_m)
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")):
            l = nth(2, ins)
            return xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (map_put(back_m, l, True) if ((l in seen) and (not (l in back_m))) else back_m))
        elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            l = nth(2, ins)
            return xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (back_m if (l in back_m) else map_put(back_m, l, True)))
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            l = nth(3, ins)
            return xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (map_put(back_m, l, True) if ((l in seen) and (not (l in back_m))) else back_m))
        elif al_equal(__xar_case_k, sym("adr-str-x")):
            l = nth(3, ins)
            return xa_be_a64_peep_label_info_loop(rest, xa_be_a64_peep_bump_ref(ref_m, l), flag_m, fjmps, ret1_m, seen, (back_m if (l in back_m) else map_put(back_m, l, True)))
        else:
            return xa_be_a64_peep_label_info_loop(rest, ref_m, flag_m, fjmps, ret1_m, seen, back_m)

# Collect label reference counts (`ref-m`, saturated at 2), labels discarding NZCV flags (`flag-m`),
# single-return labels (`ret1-m`), and back-edge/address-taken labels (`back-m`) in one linear pass.
def xa_be_a64_peep_label_info_ex(xs, ref_m, flag_m, ret1_m, seen, back_m):
    return xa_be_a64_peep_label_info_loop(xs, ref_m, flag_m, None, ret1_m, seen, back_m)

# Map an unscaled/scaled GPR or FP/SIMD load opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
def xa_be_a64_peep_load_rx_info(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")):
        return cons(sym("ldr-rx"), 3)
    elif al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-w")):
        return cons(sym("ldr-rw"), 2)
    elif al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-x")):
        return cons(sym("ldrsw-rx"), 2)
    elif al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-h")):
        return cons(sym("ldr-rh"), 1)
    elif al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-x")):
        return cons(sym("ldrsh-rx"), 1)
    elif al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-b")):
        return cons(sym("ldr-rb"), 0)
    elif al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-x")):
        return cons(sym("ldrsb-rx"), 0)
    elif al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-d")):
        return cons(sym("ldr-rd"), 3)
    elif al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-s")):
        return cons(sym("ldr-rs"), 2)
    elif al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-q")):
        return cons(sym("ldr-rq"), 4)
    else:
        return None

# Map an unscaled/scaled GPR or FP/SIMD store opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
def xa_be_a64_peep_store_rx_info(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")):
        return cons(sym("str-rx"), 3)
    elif al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")):
        return cons(sym("str-rw"), 2)
    elif al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")):
        return cons(sym("str-rh"), 1)
    elif al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")):
        return cons(sym("str-rb"), 0)
    elif al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")):
        return cons(sym("str-rd"), 3)
    elif al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")):
        return cons(sym("str-rs"), 2)
    elif al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
        return cons(sym("str-rq"), 4)
    else:
        return None

# Return true when a register-offset load/store targets an FP/SIMD register (destination/value is not a GPR).
def xa_be_a64_peep_fp_rx_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        return True
    else:
        return None

# Map an AArch64 integer load opcode to its width/signedness kind symbol (`x`/`w`/`sw`/`h`/`sh`/`b`/`sb`), or nil.
def xa_be_a64_peep_load_wk(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")):
        return sym("x")
    elif al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")):
        return sym("w")
    elif al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")):
        return sym("sw")
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")):
        return sym("h")
    elif al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")):
        return sym("sh")
    elif al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")):
        return sym("b")
    elif al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")):
        return sym("sb")
    else:
        return None

# Fold `add-i`/`sub-i rd, base, imm` into an immediately following load from `[rd + off]` into `rd`, or nil.
def xa_be_a64_peep_fold_add_load(ins, ins1):
    op = head(ins)
    rd = nth(1, ins)
    base = nth(2, ins)
    imm = nth(3, ins)
    wk = xa_be_a64_peep_load_wk(head(ins1))
    if ((wk is None) or
        (not (rd < 31)) or
        (not (base < 31)) or
        (not al_equal(nth(1, ins1), rd)) or
        (not al_equal(nth(2, ins1), rd))):
        return None
    else:
        delta = ((0 - imm) if al_eq(op, sym("sub-i")) else imm)
        sum_2 = (delta + nth(3, ins1))
        sc = xa_be_a64_wk_scale(wk)
        if ((sum_2 >= 0) and (sum_2 <= al_wrap((4095 * sc))) and al_num_eq((sum_2 % sc), 0)):
            return [xa_be_a64_ld_scaled_op(wk), rd, base, sum_2]
        elif ((sum_2 >= -256) and (sum_2 <= 255)):
            return [xa_be_a64_ld_unscaled_op(wk), rd, base, sum_2]
        else:
            return None

# Invert a conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`) to jump to `tgt`, or nil for unconditional `al`/`nv`.
def xa_be_a64_peep_invert_br(ins, tgt):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bcond")):
        cc = nth(1, ins)
        if (xa_be_a64_cc_code(cc) >= 14):
            return None
        else:
            return [sym("bcond"), xa_be_a64_invert_cc(cc), tgt]
    elif al_equal(__xar_case_k, sym("cbz")):
        return [sym("cbnz"), nth(1, ins), tgt]
    elif al_equal(__xar_case_k, sym("cbnz")):
        return [sym("cbz"), nth(1, ins), tgt]
    elif al_equal(__xar_case_k, sym("tbz")):
        return [sym("tbnz"), nth(1, ins), nth(2, ins), tgt]
    elif al_equal(__xar_case_k, sym("tbnz")):
        return [sym("tbz"), nth(1, ins), nth(2, ins), tgt]
    else:
        return None

# Extract the target label of a conditional branch instruction, or nil.
def xa_be_a64_peep_br_tgt(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
        return nth(2, ins)
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        return nth(3, ins)
    else:
        return None

# Test whether `target-lbl` appears among consecutive leading `(lbl ...)` forms at the front of `xs`.
def xa_be_a64_peep_leading_lbl_p(xs, target_lbl):
    if (xs is None):
        return None
    elif (not al_eq(head(head(xs)), sym("lbl"))):
        return None
    elif al_equal(nth(1, head(xs)), target_lbl):
        return True
    else:
        return xa_be_a64_peep_leading_lbl_p(tail(xs), target_lbl)

# Test whether `ins` unconditionally overwrites all 64 bits of GPR `d` without reading `d`.
def xa_be_a64_peep_kills_gpr_p(ins, d):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-ldr-w")) or al_equal(__xar_case_k, sym("adr-ldr-h")) or al_equal(__xar_case_k, sym("adr-ldr-b")) or al_equal(__xar_case_k, sym("adrp-lbl")) or al_equal(__xar_case_k, sym("adrp-add-lbl")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return al_bool(al_num_eq(nth(1, ins), d))
    elif al_equal(__xar_case_k, sym("mov-fp-sp")):
        return al_bool(al_num_eq(d, 29))
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-x")):
        return (al_bool(al_num_eq(nth(1, ins), d)) and al_bool((not al_num_eq(nth(2, ins), d))))
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        return (
            al_bool(al_num_eq(nth(1, ins), d)) and
            (al_bool((not al_num_eq(nth(2, ins), d))) and al_bool((not al_num_eq(nth(3, ins), d))))
        )
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return (
            al_bool(al_num_eq(nth(1, ins), d)) and
            (
                al_bool((not al_num_eq(nth(2, ins), d))) and
                (al_bool((not al_num_eq(nth(3, ins), d))) and al_bool((not al_num_eq(nth(4, ins), d))))
            )
        )
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")):
        return (
            (al_bool(al_num_eq(nth(1, ins), d)) or al_bool(al_num_eq(nth(2, ins), d))) and
            al_bool((not al_num_eq(nth(3, ins), d)))
        )
    elif al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("adr-str-w")) or al_equal(__xar_case_k, sym("adr-str-h")) or al_equal(__xar_case_k, sym("adr-str-b")) or al_equal(__xar_case_k, sym("adrp-str-lbl")):
        return (al_bool(al_num_eq(nth(2, ins), d)) and al_bool((not al_num_eq(nth(1, ins), d))))
    else:
        return None

# Fold `(mov-rr d s)` directly into a following instruction that unconditionally overwrites all 64 bits of `d`.
def xa_be_a64_peep_fold_mov_op(d, s, ins1):
    op1 = head(ins1)
    __xar_case_k = op1
    if al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")):
        if (al_num_eq(nth(1, ins1), d) and al_num_eq(nth(2, ins1), d)):
            return [op1, d, s]
        else:
            return None
    elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-x")):
        if (al_num_eq(nth(1, ins1), d) and al_num_eq(nth(2, ins1), d)):
            return [op1, d, s, nth(3, ins1)]
        else:
            return None
    elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        if (al_num_eq(nth(1, ins1), d) and al_num_eq(nth(2, ins1), d)):
            return [op1, d, s, nth(3, ins1), nth(4, ins1)]
        else:
            return None
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")):
        if (al_num_eq(nth(1, ins1), d) and (al_num_eq(nth(2, ins1), d) or al_num_eq(nth(3, ins1), d))):
            return xa_be_leaf_keep_div_tag(
                ins1,
                [
                    op1,
                    d,
                    (s if al_num_eq(nth(2, ins1), d) else nth(2, ins1)),
                    (s if al_num_eq(nth(3, ins1), d) else nth(3, ins1))
                ]
            )
        else:
            return None
    elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        if (al_num_eq(nth(1, ins1), d) and (al_num_eq(nth(2, ins1), d) or al_num_eq(nth(3, ins1), d))):
            return [
                op1,
                d,
                (s if al_num_eq(nth(2, ins1), d) else nth(2, ins1)),
                (s if al_num_eq(nth(3, ins1), d) else nth(3, ins1)),
                nth(4, ins1)
            ]
        else:
            return None
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        if (al_num_eq(nth(1, ins1), d) and
            (al_num_eq(nth(2, ins1), d) or al_num_eq(nth(3, ins1), d) or al_num_eq(nth(4, ins1), d))):
            return [
                op1,
                d,
                (s if al_num_eq(nth(2, ins1), d) else nth(2, ins1)),
                (s if al_num_eq(nth(3, ins1), d) else nth(3, ins1)),
                (s if al_num_eq(nth(4, ins1), d) else nth(4, ins1))
            ]
        else:
            return None
    else:
        return None

# Return true when straight-line instruction `ins` definitely does not read GPR `d`.
def xa_be_a64_peep_not_reads_gpr_p(ins, d):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-ldr-w")) or al_equal(__xar_case_k, sym("adr-ldr-h")) or al_equal(__xar_case_k, sym("adr-ldr-b")) or al_equal(__xar_case_k, sym("adrp-lbl")) or al_equal(__xar_case_k, sym("adrp-add-lbl")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")):
        return True
    elif al_equal(__xar_case_k, sym("mov-fp-sp")) or al_equal(__xar_case_k, sym("sub-sp")) or al_equal(__xar_case_k, sym("add-sp")):
        return al_bool((not al_num_eq(d, 31)))
    elif al_equal(__xar_case_k, sym("mov-sp-fp")):
        return al_bool((not al_num_eq(d, 29)))
    elif al_equal(__xar_case_k, sym("sub-sp-r")):
        return (al_bool((not al_num_eq(d, 31))) and al_bool((not al_num_eq(nth(1, ins), d))))
    elif al_equal(__xar_case_k, sym("movk")):
        return al_bool((not al_num_eq(nth(1, ins), d)))
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")):
        return al_bool((not al_num_eq(nth(2, ins), d)))
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        return al_bool((not al_num_eq(nth(3, ins), d)))
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
        return (al_bool((not al_num_eq(nth(2, ins), d))) and al_bool((not al_num_eq(nth(3, ins), d))))
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return (
            al_bool((not al_num_eq(nth(2, ins), d))) and
            (al_bool((not al_num_eq(nth(3, ins), d))) and al_bool((not al_num_eq(nth(4, ins), d))))
        )
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("adr-str-w")) or al_equal(__xar_case_k, sym("adr-str-h")) or al_equal(__xar_case_k, sym("adr-str-b")) or al_equal(__xar_case_k, sym("adrp-str-lbl")):
        return al_bool((not al_num_eq(nth(1, ins), d)))
    elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return (al_bool((not al_num_eq(nth(1, ins), d))) and al_bool((not al_num_eq(nth(2, ins), d))))
    elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")):
        return (al_bool((not al_num_eq(nth(1, ins), d))) and al_bool((not al_num_eq(nth(2, ins), d))))
    elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
        return (
            al_bool((not al_num_eq(nth(1, ins), d))) and
            (al_bool((not al_num_eq(nth(2, ins), d))) and al_bool((not al_num_eq(nth(3, ins), d))))
        )
    elif al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
        return al_bool((not al_num_eq(nth(2, ins), d)))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-pre")):
        return (
            al_bool((not al_num_eq(nth(1, ins), d))) and
            (al_bool((not al_num_eq(nth(2, ins), d))) and al_bool((not al_num_eq(nth(3, ins), d))))
        )
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        return al_bool((not al_num_eq(nth(3, ins), d)))
    else:
        return None

# Prove GPR `d` is dead before being read within `fuel` steps (overwritten, or caller-saved temp x12..x17 reaching bl/ret/tail-b).
def xa_be_a64_peep_gpr_dead_in_p(xs, d, fuel):
    tmp_p = (al_bool((d >= 12)) and al_bool((d <= 17)))
    if (xs is None):
        return (al_bool(al_num_eq(d, 16)) or al_bool(al_num_eq(d, 17)))
    elif (fuel <= 0):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_kills_gpr_p(ins, d)):
            return True
        elif (al_truthy(tmp_p) and
            (al_eq(op, sym("bl")) or
                al_eq(op, sym("ret")) or
                (al_eq(op, sym("b")) and (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))))):
            return True
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, d)):
            return xa_be_a64_peep_gpr_dead_in_p(tail(xs), d, al_wrap((fuel - 1)))
        else:
            return None

# Fold `(mov-rr d s)` on scratch `x16`/`x17` into a following load/store mentioning `d` when `d` is proven dead.
def xa_be_a64_peep_fold_mov_mem(d, s, ins1, rest):
    if (not (al_num_eq(d, 16) or al_num_eq(d, 17))):
        return None
    else:
        op1 = head(ins1)
        __xar_case_k = op1
        if al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
            if (al_equal(nth(2, ins1), d) and al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, d, 4))):
                return [op1, nth(1, ins1), s, nth(3, ins1)]
            else:
                return None
        elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")):
            if ((al_equal(nth(1, ins1), d) or al_equal(nth(2, ins1), d)) and
                al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, d, 4))):
                return [
                    op1,
                    (s if al_equal(nth(1, ins1), d) else nth(1, ins1)),
                    (s if al_equal(nth(2, ins1), d) else nth(2, ins1)),
                    nth(3, ins1)
                ]
            else:
                return None
        else:
            return None

# Retarget a 3-address GPR-defining instruction directly to `rd2` when followed by `mov-rr rd2 rd; <kills rd>`.
def xa_be_a64_peep_try_retarget(ins, r1):
    if (not (pairp(r1) and al_eq(head(head(r1)), sym("mov-rr")) and pairp(tail(r1)))):
        return None
    else:
        rd = nth(1, ins)
        mv = head(r1)
        rd2 = nth(1, mv)
        ms = nth(2, mv)
        if ((rd < 31) and
            (not al_num_eq(rd, 29)) and
            al_equal(ms, rd) and
            (rd2 < 31) and
            (not al_num_eq(rd2, 29)) and
            (not al_num_eq(rd2, rd)) and
            (not (al_truthy(xa_be_a64_in_list_p(head(ins), [sym("ldr-x"), sym("ldr-w"), sym("ldrsw-x"), sym("ldr-b")])) and
                al_equal(nth(2, ins), 29) and
                numberp(nth(3, ins)) and
                (nth(3, ins) >= 16))) and
            al_truthy(xa_be_a64_peep_kills_gpr_p(head(tail(r1)), rd))):
            return cons(head(ins), cons(rd2, tail(tail(ins))))
        else:
            return None

# True when `ins` unconditionally overwrites scalar FP register `d` without reading it.
def xa_be_a64_peep_kills_fpr_p(ins, d):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")):
        return al_equal(nth(1, ins), d)
    elif al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")):
        return (al_equal(nth(1, ins), d) and al_bool((not al_equal(nth(2, ins), d))))
    elif al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")):
        return (
            al_equal(nth(1, ins), d) and
            (al_bool((not al_equal(nth(2, ins), d))) and al_bool((not al_equal(nth(3, ins), d))))
        )
    elif al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")):
        return (
            al_equal(nth(1, ins), d) and
            (
                al_bool((not al_equal(nth(2, ins), d))) and
                (al_bool((not al_equal(nth(3, ins), d))) and al_bool((not al_equal(nth(4, ins), d))))
            )
        )
    else:
        return None

# Retarget pure FP producer `(fop rd ...)` directly into `rd2` when followed by `(fmov-dd/ss rd2 rd)` and `rd` is immediately killed.
def xa_be_a64_peep_try_fp_retarget(ins, r1):
    if (not (pairp(r1) and pairp(tail(r1)))):
        return None
    else:
        op = head(ins)
        mv = head(r1)
        mop = head(mv)
        is_d = (lambda __xar_k: (True if al_equal(__xar_k, sym("fadd-d")) or al_equal(__xar_k, sym("fsub-d")) or al_equal(__xar_k, sym("fmul-d")) or al_equal(__xar_k, sym("fdiv-d")) or al_equal(__xar_k, sym("fsqrt-d")) or al_equal(__xar_k, sym("frintm-d")) or al_equal(__xar_k, sym("frintp-d")) or al_equal(__xar_k, sym("frintz-d")) or al_equal(__xar_k, sym("fmadd-d")) or al_equal(__xar_k, sym("fmsub-d")) or al_equal(__xar_k, sym("fcvt-ds")) else None))(op)
        is_s = (lambda __xar_k: (True if al_equal(__xar_k, sym("fadd-s")) or al_equal(__xar_k, sym("fsub-s")) or al_equal(__xar_k, sym("fmul-s")) or al_equal(__xar_k, sym("fdiv-s")) or al_equal(__xar_k, sym("fsqrt-s")) or al_equal(__xar_k, sym("fmadd-s")) or al_equal(__xar_k, sym("fmsub-s")) or al_equal(__xar_k, sym("fcvt-sd")) else None))(op)
        ok_mv = al_or(
            (al_eq(mop, sym("fmov-dd")) if al_truthy(is_d) else None),
            lambda: (al_eq(mop, sym("fmov-ss")) if al_truthy(is_s) else None)
        )
        if (not al_truthy(ok_mv)):
            return None
        else:
            rd = nth(1, ins)
            rd2 = nth(1, mv)
            ms = nth(2, mv)
            if (al_equal(ms, rd) and
                (not al_equal(rd2, rd)) and
                al_truthy(xa_be_a64_peep_kills_fpr_p(head(tail(r1)), rd))):
                return cons(op, cons(rd2, tail(tail(ins))))
            else:
                return None

# Fold two consecutive `add-i`/`sub-i` instructions writing GPR `d < 29` when their combined delta fits in `[-4095, 4095]`.
def xa_be_a64_peep_fold_add_add(ins, ins1):
    op2 = head(ins1)
    if (not (al_eq(op2, sym("add-i")) or al_eq(op2, sym("sub-i")))):
        return None
    else:
        d = nth(1, ins)
        base = nth(2, ins)
        if ((not (d < 29)) or
            (not (base < 29)) or
            (not al_equal(nth(1, ins1), d)) or
            (not al_equal(nth(2, ins1), d))):
            return None
        else:
            d1 = (al_wrap((0 - nth(3, ins))) if al_eq(head(ins), sym("sub-i")) else nth(3, ins))
            d2 = (al_wrap((0 - nth(3, ins1))) if al_eq(op2, sym("sub-i")) else nth(3, ins1))
            tot = al_wrap((d1 + d2))
            if al_num_eq(tot, 0):
                if al_num_eq(d, base):
                    return sym("nop")
                else:
                    return [sym("mov-rr"), d, base]
            elif ((tot > 0) and (tot <= 4095)):
                return [sym("add-i"), d, base, tot]
            elif ((tot < 0) and (tot >= -4095)):
                return [sym("sub-i"), d, base, al_wrap((0 - tot))]
            else:
                return None

# Fold `(mul d rn rm)` + `(add-r/sub-r xd ...)` into single-instruction `madd`/`msub` when `d` is overwritten or dead in `rest`.
def xa_be_a64_peep_fold_mul_add_ex(ins, ins1, rest):
    d = nth(1, ins)
    op1 = head(ins1)
    if ((not (d < 31)) or
        al_num_eq(d, 29) or
        (not (al_eq(op1, sym("add-r")) or al_eq(op1, sym("sub-r"))))):
        return None
    else:
        xd = nth(1, ins1)
        a = nth(2, ins1)
        b = nth(3, ins1)
        if ((not (xd < 31)) or
            al_num_eq(xd, 29) or
            (not (al_equal(xd, d) or al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, d, 16))))):
            return None
        elif al_eq(op1, sym("add-r")):
            if (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                return [sym("madd"), xd, nth(2, ins), nth(3, ins), b]
            elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                return [sym("madd"), xd, nth(2, ins), nth(3, ins), a]
            else:
                return None
        elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
            return [sym("msub"), xd, nth(2, ins), nth(3, ins), a]
        else:
            return None

# Map unshifted 3-reg ALU/logical op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
def xa_be_a64_peep_sh_op(op1, sk):
    __xar_case_k = op1
    if al_equal(__xar_case_k, sym("add-r")):
        __xar_case_k_2 = sk
        if al_equal(__xar_case_k_2, sym("lsl")):
            return sym("add-r-lsl")
        elif al_equal(__xar_case_k_2, sym("lsr")):
            return sym("add-r-lsr")
        else:
            return sym("add-r-asr")
    elif al_equal(__xar_case_k, sym("sub-r")):
        __xar_case_k_2 = sk
        if al_equal(__xar_case_k_2, sym("lsl")):
            return sym("sub-r-lsl")
        elif al_equal(__xar_case_k_2, sym("lsr")):
            return sym("sub-r-lsr")
        else:
            return sym("sub-r-asr")
    elif al_equal(__xar_case_k, sym("and-r")):
        __xar_case_k_2 = sk
        if al_equal(__xar_case_k_2, sym("lsl")):
            return sym("and-r-lsl")
        elif al_equal(__xar_case_k_2, sym("lsr")):
            return sym("and-r-lsr")
        else:
            return sym("and-r-asr")
    elif al_equal(__xar_case_k, sym("orr-r")):
        __xar_case_k_2 = sk
        if al_equal(__xar_case_k_2, sym("lsl")):
            return sym("orr-r-lsl")
        elif al_equal(__xar_case_k_2, sym("lsr")):
            return sym("orr-r-lsr")
        else:
            return sym("orr-r-asr")
    elif al_equal(__xar_case_k, sym("eor-r")):
        __xar_case_k_2 = sk
        if al_equal(__xar_case_k_2, sym("lsl")):
            return sym("eor-r-lsl")
        elif al_equal(__xar_case_k_2, sym("lsr")):
            return sym("eor-r-lsr")
        else:
            return sym("eor-r-asr")
    else:
        return None

# Map unshifted 2-reg compare/test op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
def xa_be_a64_peep_sh_cmp_op(op1, sk):
    __xar_case_k = op1
    if al_equal(__xar_case_k, sym("cmp-r")):
        __xar_case_k_2 = sk
        if al_equal(__xar_case_k_2, sym("lsl")):
            return sym("cmp-r-lsl")
        elif al_equal(__xar_case_k_2, sym("lsr")):
            return sym("cmp-r-lsr")
        else:
            return sym("cmp-r-asr")
    elif al_equal(__xar_case_k, sym("tst-r")):
        __xar_case_k_2 = sk
        if al_equal(__xar_case_k_2, sym("lsl")):
            return sym("tst-r-lsl")
        elif al_equal(__xar_case_k_2, sym("lsr")):
            return sym("tst-r-lsr")
        else:
            return sym("tst-r-asr")
    else:
        return None

# Core shift + ALU/compare fusion when `d-dead-p` proves the shifted temp `d` is dead after `ins1` (or overwritten).
def xa_be_a64_peep_fold_shift_alu_core(ins, ins1, d_dead_p):
    op0 = head(ins)
    d = nth(1, ins)
    rn = nth(2, ins)
    immr = nth(3, ins)
    imms = nth(4, ins)
    op1 = head(ins1)
    sh_info = (cons(sym("lsr"), immr) if (al_eq(op0, sym("ubfm")) and al_num_eq(imms, 63)) else (cons(sym("asr"), immr) if (al_eq(op0, sym("sbfm")) and al_num_eq(imms, 63)) else (cons(sym("lsl"), al_wrap((64 - immr))) if (al_eq(op0, sym("ubfm")) and (immr >= 1) and al_num_eq(imms, al_wrap((immr - 1)))) else None)))
    if ((sh_info is None) or (not (d < 31)) or al_num_eq(d, 29) or (not (rn < 31))):
        return None
    else:
        mop = xa_be_a64_peep_sh_op(op1, head(sh_info))
        if (not (mop is None)):
            xd = nth(1, ins1)
            a = nth(2, ins1)
            b = nth(3, ins1)
            if ((xd < 31) and (not al_num_eq(xd, 29)) and (al_equal(xd, d) or al_truthy(d_dead_p))):
                if (al_eq(op1, sym("sub-r")) and
                    al_eq(head(sh_info), sym("lsl")) and
                    al_num_eq(tail(sh_info), 2) and
                    al_equal(a, d) and
                    al_equal(b, rn) and
                    (not al_equal(d, rn))):
                    return [sym("add-r-lsl"), xd, rn, rn, 1]
                elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                    return [mop, xd, a, rn, tail(sh_info)]
                elif ((not al_eq(op1, sym("sub-r"))) and al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                    return [mop, xd, b, rn, tail(sh_info)]
                else:
                    return None
            else:
                return None
        else:
            cop = xa_be_a64_peep_sh_cmp_op(op1, head(sh_info))
            if ((not (cop is None)) and al_truthy(d_dead_p)):
                a = nth(1, ins1)
                b = nth(2, ins1)
                if (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                    return [cop, a, rn, tail(sh_info)]
                elif (al_eq(op1, sym("tst-r")) and al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                    return [cop, b, rn, tail(sh_info)]
                else:
                    return None
            else:
                return None

# Fold constant shift (`ubfm`/`sbfm`) + 3-reg ALU/logical or `cmp-r`/`tst-r` into one shifted-register instruction
# when the shifted temp `d` is overwritten by `ins1` or proven dead in `rest`, respecting SP/XZR operand rules.
def xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, rest):
    d = nth(1, ins)
    op1 = head(ins1)
    ov = (
        al_bool((not al_eq(op1, sym("cmp-r")))) and
        (al_bool((not al_eq(op1, sym("tst-r")))) and al_equal(nth(1, ins1), d))
    )
    dead_p = (ov if al_truthy(ov) else (xa_be_a64_peep_gpr_dead_in_p(rest, d, 16) if (d < 31) else None))
    if al_truthy(dead_p):
        return xa_be_a64_peep_fold_shift_alu_core(ins, ins1, dead_p)
    else:
        return None

# Tail-recursive filter removing extension-knowledge entries for register `r`.
def xa_be_a64_peep_al_del_ext_loop(r, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        if al_num_eq(head(p), r):
            return xa_be_a64_peep_al_del_ext_loop(r, tail(al), acc)
        else:
            return xa_be_a64_peep_al_del_ext_loop(r, tail(al), cons(p, acc))

# Remove any extension-knowledge entry for register `r` from `ext-m` (zero-alloc when absent).
def xa_be_a64_peep_al_del_ext(r, al, acc):
    if ((acc is None) and (not al_truthy(xa_be_x64_peep_al_has_slot_off_p(r, al)))):
        return al
    else:
        return xa_be_a64_peep_al_del_ext_loop(r, al, acc)

# Return known sign/zero-extension tag for `(movz _ imm hw)` when `hw = 0`, or nil.
def xa_be_a64_peep_movz_ext(imm, hw):
    if (not al_num_eq(hw, 0)):
        return None
    elif (imm <= 1):
        return cons(sym("zext"), 0)
    elif (imm <= 127):
        return cons(sym("zext"), 6)
    elif (imm <= 255):
        return cons(sym("zext"), 7)
    elif (imm <= 32767):
        return cons(sym("zext"), 14)
    else:
        return cons(sym("zext"), 15)

# Return known sign-extension tag for `(movn _ imm hw)` when `hw = 0`, or nil.
def xa_be_a64_peep_movn_ext(imm, hw):
    if (not al_num_eq(hw, 0)):
        return None
    elif (imm <= 127):
        return cons(sym("sext"), 7)
    elif (imm <= 32767):
        return cons(sym("sext"), 15)
    else:
        return cons(sym("sext"), 31)

# Resolve a read GPR operand through `copy-m`, substituting an active canonical source `0..28` without extending scratch
# lifetimes or rewriting the closure-environment register `x9` away from its inline `call.clo` tag/arity guard.
def xa_be_a64_peep_cp_reg(r, copy_m):
    if ((copy_m is None) or (not (r < 31)) or al_num_eq(r, 29) or al_num_eq(r, 9)):
        return r
    else:
        s = xa_air_ra_alist_get_int(r, copy_m)
        if ((not (s is None)) and
            (s >= 0) and
            (s <= 28) and
            (al_num_eq(r, 16) or al_num_eq(r, 17) or ((not al_num_eq(s, 16)) and (not al_num_eq(s, 17))))):
            return s
        else:
            return r

# Forward-propagate active register copies from `copy-m` into read-only GPR operands of `ins`, preserving stored value
# registers of frame stores (through `x29`, `x17` far-frame addresses, or any `fpd` x29-derived base) so cold-safepoint
# save/reload plans keep exact register identity.
def xa_be_a64_peep_copy_prop_fpd(ins, copy_m, fpd):
    if (copy_m is None):
        return ins
    else:
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("mov-rr")):
            s = nth(2, ins)
            ns = xa_be_a64_peep_cp_reg(s, copy_m)
            if al_num_eq(ns, s):
                return ins
            else:
                return [sym("mov-rr"), nth(1, ins), ns]
        elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
            a = nth(1, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            if al_num_eq(na, a):
                return ins
            else:
                return [op, na, nth(2, ins)]
        elif al_equal(__xar_case_k, sym("ccmp-i")):
            a = nth(1, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            if al_num_eq(na, a):
                return ins
            else:
                return [sym("ccmp-i"), na, nth(2, ins), nth(3, ins), nth(4, ins)]
        elif al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
            a = nth(1, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            if al_num_eq(na, a):
                return ins
            else:
                return [op, na, nth(2, ins), nth(3, ins)]
        elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("tst-r")):
            a = nth(1, ins)
            b = nth(2, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b)):
                return ins
            else:
                return [op, na, nb]
        elif al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
            a = nth(1, ins)
            b = nth(2, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b)):
                return ins
            else:
                return [op, na, nb, nth(3, ins)]
        elif al_equal(__xar_case_k, sym("cmp-sp")):
            b = nth(2, ins)
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            if al_num_eq(nb, b):
                return ins
            else:
                return [sym("cmp-sp"), nth(1, ins), nb]
        elif al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
            a = nth(2, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            if al_num_eq(na, a):
                return ins
            else:
                return [op, nth(1, ins), na]
        elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
            a = nth(2, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            if al_num_eq(na, a):
                return ins
            else:
                return [op, nth(1, ins), na, nth(3, ins)]
        elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
            a = nth(2, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            if al_num_eq(na, a):
                return ins
            else:
                return [op, nth(1, ins), na, nth(3, ins), nth(4, ins)]
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")):
            a = nth(2, ins)
            b = nth(3, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b)):
                return ins
            else:
                return xa_be_leaf_keep_div_tag(ins, [op, nth(1, ins), na, nb])
        elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
            a = nth(2, ins)
            b = nth(3, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b)):
                return ins
            else:
                return [op, nth(1, ins), na, nb, nth(4, ins)]
        elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
            a = nth(2, ins)
            b = nth(3, ins)
            c = nth(4, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            nc = xa_be_a64_peep_cp_reg(c, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b) and al_num_eq(nc, c)):
                return ins
            else:
                return [op, nth(1, ins), na, nb, nc]
        elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")):
            a = nth(1, ins)
            b = nth(2, ins)
            fp_base = al_or(xa_be_a64_peep_fpd_src_p(b, fpd), lambda: al_bool(al_num_eq(b, 17)))
            na = (a if (al_truthy(fp_base) and (not al_num_eq(a, 17))) else xa_be_a64_peep_cp_reg(a, copy_m))
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b)):
                return ins
            else:
                return [op, na, nb, nth(3, ins)]
        elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
            a = nth(1, ins)
            b = nth(2, ins)
            c = nth(3, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            nb = xa_be_a64_peep_cp_reg(b, copy_m)
            nc = xa_be_a64_peep_cp_reg(c, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b) and al_num_eq(nc, c)):
                return ins
            else:
                return [op, na, nb, nc, nth(4, ins)]
        elif al_equal(__xar_case_k, sym("adr-str-x")):
            a = nth(1, ins)
            rd = nth(2, ins)
            na = xa_be_a64_peep_cp_reg(a, copy_m)
            if (al_num_eq(na, a) or al_num_eq(na, rd)):
                return ins
            else:
                return [sym("adr-str-x"), na, rd, nth(3, ins)]
        elif al_equal(__xar_case_k, sym("stp-off")):
            a = nth(1, ins)
            b = nth(2, ins)
            c = nth(3, ins)
            fp_base = al_or(xa_be_a64_peep_fpd_src_p(c, fpd), lambda: al_bool(al_num_eq(c, 17)))
            na = (a if (al_truthy(fp_base) and (not al_num_eq(a, 17))) else xa_be_a64_peep_cp_reg(a, copy_m))
            nb = (b if (al_truthy(fp_base) and (not al_num_eq(b, 17))) else xa_be_a64_peep_cp_reg(b, copy_m))
            nc = xa_be_a64_peep_cp_reg(c, copy_m)
            if (al_num_eq(na, a) and al_num_eq(nb, b) and al_num_eq(nc, c)):
                return ins
            else:
                return [sym("stp-off"), na, nb, nc, nth(4, ins)]
        elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
            c = nth(3, ins)
            nc = xa_be_a64_peep_cp_reg(c, copy_m)
            if al_num_eq(nc, c):
                return ins
            else:
                return [op, nth(1, ins), nth(2, ins), nc, nth(4, ins)]
        else:
            return ins

# Join two `ext-m` extension tags `(sext|zext . top-bit)` for both arms of `csel`, or nil if unknown.
def xa_be_a64_peep_join_ext(ea, eb):
    if ((ea is None) or (eb is None)):
        return None
    else:
        ka = head(ea)
        ba = tail(ea)
        kb = head(eb)
        bb = tail(eb)
        if (al_eq(ka, sym("zext")) and al_eq(kb, sym("zext"))):
            return cons(sym("zext"), (ba if (ba >= bb) else bb))
        elif (al_eq(ka, sym("sext")) and al_eq(kb, sym("sext"))):
            return cons(sym("sext"), (ba if (ba >= bb) else bb))
        else:
            bz = (ba if al_eq(ka, sym("zext")) else bb)
            bs = (ba if al_eq(ka, sym("sext")) else bb)
            b1 = al_wrap((bz + 1))
            if (b1 <= 63):
                return cons(sym("sext"), (b1 if (b1 >= bs) else bs))
            else:
                return None

# Look up extension tag for GPR `r` (treating `xzr=31` as `(zext . 0)`).
def xa_be_a64_peep_reg_ext(r, ext_m):
    if al_num_eq(r, 31):
        return cons(sym("zext"), 0)
    elif (ext_m is None):
        return None
    else:
        return xa_air_ra_alist_get_int(r, ext_m)

# Return the known sign/zero-extension tag `(sext|zext . top-bit)` produced by a single-GPR-def opcode, or nil.
def xa_be_a64_peep_op_ext(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        return cons(sym("sext"), 7)
    elif al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-rx")):
        return cons(sym("sext"), 15)
    elif al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-rx")):
        return cons(sym("sext"), 31)
    elif al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-rb")):
        return cons(sym("zext"), 7)
    elif al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-rh")):
        return cons(sym("zext"), 15)
    elif al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("udiv32")):
        return cons(sym("zext"), 31)
    elif al_equal(__xar_case_k, sym("clz")):
        return cons(sym("zext"), 6)
    elif al_equal(__xar_case_k, sym("cset")):
        return cons(sym("zext"), 0)
    else:
        return None

# Return true when `ext-entry` proves `(sbfm/ubfm _ rn 0 imms)` is a no-op (`sxt-p` selects sign- vs zero-extension).
def xa_be_a64_peep_ext_redundant_p(ext_entry, sxt_p, imms):
    if (ext_entry is None):
        return None
    else:
        ek = head(ext_entry)
        eb = tail(ext_entry)
        if al_truthy(sxt_p):
            return (
                (al_eq(ek, sym("sext")) and al_bool((eb <= imms))) or
                (al_eq(ek, sym("zext")) and al_bool((eb < imms)))
            )
        else:
            return (al_eq(ek, sym("zext")) and al_bool((eb <= imms)))

# Extract `(kind is-ld rt rn off sz)` for a single 64-bit GPR, 64-bit FP, or 128-bit SIMD load/store, else nil.
def xa_be_a64_peep_mem_info(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")):
        return [sym("x"), True, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")):
        return [sym("x"), None, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    elif al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")):
        return [sym("d"), True, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    elif al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")):
        return [sym("d"), None, nth(1, ins), nth(2, ins), nth(3, ins), 8]
    elif al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")):
        return [sym("q"), True, nth(1, ins), nth(2, ins), nth(3, ins), 16]
    elif al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
        return [sym("q"), None, nth(1, ins), nth(2, ins), nth(3, ins), 16]
    else:
        return None

# Attempt to merge two adjacent loads or two adjacent stores into one `ldp-*`/`stp-*` pair instruction, or nil.
def xa_be_a64_peep_try_pair_ldst(ins0, ins1):
    m0 = xa_be_a64_peep_mem_info(ins0)
    if (m0 is None):
        return None
    else:
        m1 = xa_be_a64_peep_mem_info(ins1)
        if (m1 is None):
            return None
        else:
            k0 = nth(0, m0)
            ld0 = nth(1, m0)
            rt0 = nth(2, m0)
            rn0 = nth(3, m0)
            o0 = nth(4, m0)
            sz = nth(5, m0)
            k1 = nth(0, m1)
            ld1 = nth(1, m1)
            rt1 = nth(2, m1)
            rn1 = nth(3, m1)
            o1 = nth(4, m1)
            if (not (al_eq(k0, k1) and al_eq(ld0, ld1) and al_num_eq(rn0, rn1))):
                return None
            else:
                fwd = al_bool(al_num_eq(o1, al_wrap((o0 + sz))))
                rev = (al_bool((not al_truthy(fwd))) and al_bool(al_num_eq(o0, al_wrap((o1 + sz)))))
                if (not (al_truthy(fwd) or al_truthy(rev))):
                    return None
                else:
                    lo = (o0 if al_truthy(fwd) else o1)
                    rlo = (rt0 if al_truthy(fwd) else rt1)
                    rhi = (rt1 if al_truthy(fwd) else rt0)
                    ok_align = al_bool(al_num_eq((lo % sz), 0))
                    q = (al_div(lo, sz) if al_truthy(ok_align) else 999)
                    ok_range = (
                        (
                            (
                                (ld0 if al_truthy(ld0) else (al_bool((not al_num_eq(rn0, 28))) or al_bool((lo >= 232))))
                                if (q <= 63)
                                else None
                            )
                            if (q >= -64)
                            else None
                        )
                        if al_truthy(ok_align)
                        else None
                    )
                    ok_regs = (
                        (
                            al_bool((not al_num_eq(rt0, rt1))) and
                            (
                                al_bool((not al_eq(k0, sym("x")))) or
                                (al_bool((rt0 < 31)) and (al_bool((rt1 < 31)) and al_bool((not al_num_eq(rt0, rn0)))))
                            )
                        )
                        if al_truthy(ld0)
                        else True
                    )
                    if (al_truthy(ok_range) and al_truthy(ok_regs)):
                        pop = (lambda __xar_k: ((sym("ldp-off") if al_truthy(ld0) else sym("stp-off")) if al_equal(__xar_k, sym("x")) else ((sym("ldp-d-off") if al_truthy(ld0) else sym("stp-d-off")) if al_equal(__xar_k, sym("d")) else (sym("ldp-q-off") if al_truthy(ld0) else sym("stp-q-off")))))(k0)
                        return [pop, rlo, rhi, rn0, q]
                    else:
                        return None

# Check whether `mid` is a pure GPR-only non-branch non-flag non-memory instruction safe to slide across a load/store.
def xa_be_a64_peep_pure_reg_mid_p(mid):
    op = head(mid)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")):
        return (al_bool((nth(1, mid) < 31)) and al_bool((not al_num_eq(nth(1, mid), 29))))
    else:
        return None

# Check whether pure register op `mid` reads GPR `r`.
def xa_be_a64_peep_mid_reads_p(mid, r):
    op = head(mid)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")):
        return None
    elif al_equal(__xar_case_k, sym("movk")):
        return al_equal(nth(1, mid), r)
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")):
        return al_equal(nth(2, mid), r)
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return (al_equal(nth(2, mid), r) or (al_equal(nth(3, mid), r) or al_equal(nth(4, mid), r)))
    else:
        return (al_equal(nth(2, mid), r) or al_equal(nth(3, mid), r))

# A pure register instruction can cross a load/store only if it preserves the base and transferred value.
# local
def xa_be_a64_peep_mem_cross_p(mem, mid):
    d = head(tail(mid))
    r = nth(2, mem)
    return (
        al_bool((not al_equal(d, nth(3, mem)))) and
        (
            al_bool((not al_eq(head(mem), sym("x")))) or
            (
                al_bool((not al_equal(d, r))) and
                (
                    al_bool((not al_truthy(nth(1, mem)))) or
                    al_bool((not al_truthy(xa_be_a64_peep_mid_reads_p(mid, r))))
                )
            )
        )
    )

# Describe an `x29`-based private frame load/store as `(is-ld off width r1 r2 rcls)`, or nil for other ops.
# local
def xa_be_a64_peep_fp_mid_info(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")):
        if al_equal(nth(2, ins), 29):
            return [True, nth(3, ins), 8, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")):
        if al_equal(nth(2, ins), 29):
            return [None, nth(3, ins), 8, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")):
        if al_equal(nth(2, ins), 29):
            return [True, nth(3, ins), 4, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")):
        if al_equal(nth(2, ins), 29):
            return [None, nth(3, ins), 4, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")):
        if al_equal(nth(2, ins), 29):
            return [True, nth(3, ins), 2, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")):
        if al_equal(nth(2, ins), 29):
            return [None, nth(3, ins), 2, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")):
        if al_equal(nth(2, ins), 29):
            return [True, nth(3, ins), 1, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")):
        if al_equal(nth(2, ins), 29):
            return [None, nth(3, ins), 1, nth(1, ins), -1, sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")):
        if al_equal(nth(2, ins), 29):
            return [True, nth(3, ins), 8, nth(1, ins), -1, sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")):
        if al_equal(nth(2, ins), 29):
            return [None, nth(3, ins), 8, nth(1, ins), -1, sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")):
        if al_equal(nth(2, ins), 29):
            return [True, nth(3, ins), 4, nth(1, ins), -1, sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")):
        if al_equal(nth(2, ins), 29):
            return [None, nth(3, ins), 4, nth(1, ins), -1, sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")):
        if al_equal(nth(2, ins), 29):
            return [True, nth(3, ins), 16, nth(1, ins), -1, sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
        if al_equal(nth(2, ins), 29):
            return [None, nth(3, ins), 16, nth(1, ins), -1, sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldp-off")):
        if al_equal(nth(3, ins), 29):
            return [True, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("stp-off")):
        if al_equal(nth(3, ins), 29):
            return [None, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("x")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldp-d-off")):
        if al_equal(nth(3, ins), 29):
            return [True, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("stp-d-off")):
        if al_equal(nth(3, ins), 29):
            return [None, al_wrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("ldp-q-off")):
        if al_equal(nth(3, ins), 29):
            return [True, al_wrap((nth(4, ins) * 16)), 32, nth(1, ins), nth(2, ins), sym("f")]
        else:
            return None
    elif al_equal(__xar_case_k, sym("stp-q-off")):
        if al_equal(nth(3, ins), 29):
            return [None, al_wrap((nth(4, ins) * 16)), 32, nth(1, ins), nth(2, ins), sym("f")]
        else:
            return None
    else:
        return None

# True when `mid` is safe to slide across a load/store in `mem` (either a pure reg op or a strictly disjoint `[x29]` access).
# local
def xa_be_a64_peep_mid_can_cross_p(mem, mid):
    if al_truthy(xa_be_a64_peep_pure_reg_mid_p(mid)):
        return xa_be_a64_peep_mem_cross_p(mem, mid)
    elif al_num_eq(nth(3, mem), 29):
        fi = xa_be_a64_peep_fp_mid_info(mid)
        if (fi is None):
            return None
        else:
            o0 = nth(4, mem)
            sz0 = nth(5, mem)
            mld = nth(0, fi)
            mo = nth(1, fi)
            mw = nth(2, fi)
            mr1 = nth(3, fi)
            mr2 = nth(4, fi)
            mk = nth(5, fi)
            k0 = (sym("x") if al_eq(nth(0, mem), sym("x")) else sym("f"))
            ld0 = nth(1, mem)
            rt0 = nth(2, mem)
            return (
                (
                    (
                        (
                            True
                            if (not al_eq(k0, mk))
                            else (
                                (al_bool((not al_num_eq(rt0, mr1))) and al_bool((not al_num_eq(rt0, mr2))))
                                if al_truthy(ld0)
                                else (
                                    al_bool((not al_truthy(mld))) or
                                    (al_bool((not al_num_eq(rt0, mr1))) and al_bool((not al_num_eq(rt0, mr2))))
                                )
                            )
                        )
                        if ((not al_truthy(mld)) or
                            (not al_eq(mk, sym("x"))) or
                            ((not al_num_eq(mr1, 29)) and (not al_num_eq(mr2, 29))))
                        else None
                    )
                    if ((not al_truthy(ld0)) or (not al_eq(k0, sym("x"))) or (not al_num_eq(rt0, 29)))
                    else None
                )
                if ((al_wrap((o0 + sz0)) <= mo) or (al_wrap((mo + mw)) <= o0))
                else None
            )
    else:
        return None

# True when `mid` can potentially be crossed by `m0` (pure GPR op or disjoint `[x29]` access when `m0` is `[x29]`).
# local
def xa_be_a64_peep_mid_cand_p(m0, mid):
    return al_or(
        xa_be_a64_peep_pure_reg_mid_p(mid),
        lambda: (
            al_bool(al_num_eq(nth(3, m0), 29)) and
            al_bool((not (xa_be_a64_peep_fp_mid_info(mid) is None)))
        )
    )

# Pair across one middle instruction, sinking the first op if possible. Return (suffix . replacement).
# local
def xa_be_a64_peep_pair_over_one(i0, m0, r1):
    mid = head(r1)
    i2 = head(tail(r1))
    p = xa_be_a64_peep_try_pair_ldst(i0, i2)
    if (p is None):
        return None
    elif al_truthy(xa_be_a64_peep_mid_can_cross_p(m0, mid)):
        return cons(tail(tail(r1)), [mid, p])
    elif al_truthy(xa_be_a64_peep_mid_can_cross_p(xa_be_a64_peep_mem_info(i2), mid)):
        return cons(tail(tail(r1)), [p, mid])
    else:
        return None

# Pair across two middle instructions without swapping the two middle instructions.
# local
def xa_be_a64_peep_pair_over_two(i0, m0, mid0, r2):
    mid1 = head(r2)
    i3 = head(tail(r2))
    p = xa_be_a64_peep_try_pair_ldst(i0, i3)
    if (p is None):
        return None
    else:
        sink0 = xa_be_a64_peep_mid_can_cross_p(m0, mid0)
        m3 = xa_be_a64_peep_mem_info(i3)
        if (al_truthy(sink0) and al_truthy(xa_be_a64_peep_mid_can_cross_p(m0, mid1))):
            return cons(tail(tail(r2)), [mid0, mid1, p])
        elif (al_truthy(sink0) and al_truthy(xa_be_a64_peep_mid_can_cross_p(m3, mid1))):
            return cons(tail(tail(r2)), [mid0, p, mid1])
        elif (al_truthy(xa_be_a64_peep_mid_can_cross_p(m3, mid0)) and
            al_truthy(xa_be_a64_peep_mid_can_cross_p(m3, mid1))):
            return cons(tail(tail(r2)), [p, mid0, mid1])
        else:
            return None

# Pair across three middle instructions without reordering the middle instructions.
# local
def xa_be_a64_peep_pair_over_three(i0, m0, mid0, mid1, r3):
    mid2 = head(r3)
    i4 = head(tail(r3))
    p = xa_be_a64_peep_try_pair_ldst(i0, i4)
    if (p is None):
        return None
    else:
        s0 = xa_be_a64_peep_mid_can_cross_p(m0, mid0)
        s1 = (xa_be_a64_peep_mid_can_cross_p(m0, mid1) if al_truthy(s0) else None)
        s2 = (xa_be_a64_peep_mid_can_cross_p(m0, mid2) if al_truthy(s1) else None)
        m4 = xa_be_a64_peep_mem_info(i4)
        h2 = xa_be_a64_peep_mid_can_cross_p(m4, mid2)
        h1 = (xa_be_a64_peep_mid_can_cross_p(m4, mid1) if al_truthy(h2) else None)
        h0 = (xa_be_a64_peep_mid_can_cross_p(m4, mid0) if al_truthy(h1) else None)
        if al_truthy(s2):
            return cons(tail(tail(r3)), [mid0, mid1, mid2, p])
        elif (al_truthy(s1) and al_truthy(h2)):
            return cons(tail(tail(r3)), [mid0, mid1, p, mid2])
        elif (al_truthy(s0) and al_truthy(h1)):
            return cons(tail(tail(r3)), [mid0, p, mid1, mid2])
        elif al_truthy(h0):
            return cons(tail(tail(r3)), [p, mid0, mid1, mid2])
        else:
            return None

# Detect a 4-instruction `x16`/`x17` 16-byte copy between disjoint `x28`/`x29` bases (`ldr/ldur t; str/stur t` x2)
# and fuse it into `ldp-off` + `stp-off` (adjacent sources) or `ld; ld; stp-off` (non-adjacent `x29` sources) when
# both `x16` and `x17` are proven dead in the suffix and `[x28 + < 232]` control slots are never paired.
# local
def xa_be_a64_peep_pair_copy16(xs, x16_ok, x17_ok):
    if (not (pairp(xs) and pairp(tail(xs)) and pairp(tail(tail(xs))) and pairp(tail(tail(tail(xs)))))):
        return None
    else:
        i0 = nth(0, xs)
        i1 = nth(1, xs)
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        m0 = xa_be_a64_peep_mem_info(i0)
        m1 = xa_be_a64_peep_mem_info(i1)
        m2 = xa_be_a64_peep_mem_info(i2)
        m3 = xa_be_a64_peep_mem_info(i3)
        treg = (nth(2, m0) if (not (m0 is None)) else -1)
        otreg = (17 if al_num_eq(treg, 16) else 16)
        ot_ok = (x17_ok if al_num_eq(otreg, 17) else x16_ok)
        if (al_truthy(ot_ok) and
            (al_num_eq(treg, 16) or al_num_eq(treg, 17)) and
            (not (m0 is None)) and
            (not (m1 is None)) and
            (not (m2 is None)) and
            (not (m3 is None)) and
            al_eq(nth(0, m0), sym("x")) and
            al_truthy(nth(1, m0)) and
            al_num_eq(nth(2, m0), treg) and
            al_eq(nth(0, m1), sym("x")) and
            (not al_truthy(nth(1, m1))) and
            al_num_eq(nth(2, m1), treg) and
            al_eq(nth(0, m2), sym("x")) and
            al_truthy(nth(1, m2)) and
            al_num_eq(nth(2, m2), treg) and
            al_eq(nth(0, m3), sym("x")) and
            (not al_truthy(nth(1, m3))) and
            al_num_eq(nth(2, m3), treg) and
            al_num_eq(nth(3, m0), nth(3, m2)) and
            al_num_eq(nth(3, m1), nth(3, m3)) and
            ((al_num_eq(nth(3, m0), 28) and al_num_eq(nth(3, m1), 29)) or
                (al_num_eq(nth(3, m0), 29) and al_num_eq(nth(3, m1), 28)) or
                (al_num_eq(nth(3, m0), 29) and
                    al_num_eq(nth(3, m1), 29) and
                    al_truthy((
                        lambda s0, s1, d0, d1:
                            (
                                (al_bool((al_wrap((s0 + 8)) <= d0)) or al_bool((al_wrap((d0 + 8)) <= s0))) and
                                (
                                    (al_bool((al_wrap((s0 + 8)) <= d1)) or al_bool((al_wrap((d1 + 8)) <= s0))) and
                                    (
                                        (al_bool((al_wrap((s1 + 8)) <= d0)) or al_bool((al_wrap((d0 + 8)) <= s1))) and
                                        (al_bool((al_wrap((s1 + 8)) <= d1)) or al_bool((al_wrap((d1 + 8)) <= s1)))
                                    )
                                )
                            )
                    )(nth(4, m0), nth(4, m2), nth(4, m1), nth(4, m3)))))):
            s0 = nth(4, m0)
            s1 = nth(4, m2)
            d0 = nth(4, m1)
            d1 = nth(4, m3)
            sfwd = al_bool(al_num_eq(s1, al_wrap((s0 + 8))))
            srev = (al_bool((not al_truthy(sfwd))) and al_bool(al_num_eq(s0, al_wrap((s1 + 8)))))
            dfwd = al_bool(al_num_eq(d1, al_wrap((d0 + 8))))
            drev = (al_bool((not al_truthy(dfwd))) and al_bool(al_num_eq(d0, al_wrap((d1 + 8)))))
            tail_2 = tail(tail(tail(tail(xs))))
            if ((al_truthy(dfwd) or al_truthy(drev)) and
                al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 8)) and
                al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail_2, 17, 8))):
                dlo = (d0 if al_truthy(dfwd) else d1)
                dq = (al_div(dlo, 8) if al_num_eq((dlo % 8), 0) else 999)
                dq_ok = (
                    al_bool((dq >= -64)) and
                    (
                        al_bool((dq <= 63)) and
                        (
                            (al_bool((not al_num_eq(nth(3, m1), 28))) or al_bool((dlo >= 232))) and
                            al_bool((not (al_num_eq(nth(3, m1), 29) and (dlo >= -16) and (dlo <= 8))))
                        )
                    )
                )
                if (not al_truthy(dq_ok)):
                    return None
                elif (al_truthy(sfwd) or al_truthy(srev)):
                    slo = (s0 if al_truthy(sfwd) else s1)
                    sq = (al_div(slo, 8) if al_num_eq((slo % 8), 0) else 999)
                    if ((sq >= -64) and (sq <= 63)):
                        lr0 = (16 if al_truthy(sfwd) else 17)
                        lr1 = (17 if al_truthy(sfwd) else 16)
                        sr0 = (16 if al_truthy(dfwd) else 17)
                        sr1 = (17 if al_truthy(dfwd) else 16)
                        return cons(
                            tail_2,
                            [[sym("ldp-off"), lr0, lr1, nth(3, m0), sq], [sym("stp-off"), sr0, sr1, nth(3, m1), dq]]
                        )
                    else:
                        return None
                elif (al_num_eq(nth(3, m0), 29) and al_num_eq(nth(3, m1), 29)):
                    sr0 = (treg if al_truthy(dfwd) else otreg)
                    sr1 = (otreg if al_truthy(dfwd) else treg)
                    ld1 = [head(i2), otreg, 29, s1]
                    return cons(tail_2, [i0, ld1, [sym("stp-off"), sr0, sr1, 29, dq]])
                else:
                    return None
            else:
                return None
        else:
            return None

# Pair `(movz/movn 16 c0 hw0); (str/stur 16 b o0); (movz/movn 16 c1 hw1); (str/stur 16 b o1)` into 2 or 3 insns
# using `stp-off`, preserving `x16 = c1` and refusing `[x28 + < 232]` TC control slots and `[x29 - 8]` GC headers.
# local
def xa_be_a64_peep_pair_st2imm(xs, x17_ok):
    if (not (pairp(xs) and pairp(tail(xs)) and pairp(tail(tail(xs))) and pairp(tail(tail(tail(xs)))))):
        return None
    else:
        i0 = nth(0, xs)
        i1 = nth(1, xs)
        i2 = nth(2, xs)
        i3 = nth(3, xs)
        op0 = head(i0)
        op2 = head(i2)
        if ((al_eq(op0, sym("movz")) or al_eq(op0, sym("movn"))) and
            al_equal(nth(1, i0), 16) and
            (al_eq(op2, sym("movz")) or al_eq(op2, sym("movn"))) and
            al_equal(nth(1, i2), 16) and
            (al_eq(head(i1), sym("str-x")) or al_eq(head(i1), sym("stur-x"))) and
            al_equal(nth(1, i1), 16) and
            (al_eq(head(i3), sym("str-x")) or al_eq(head(i3), sym("stur-x"))) and
            al_equal(nth(1, i3), 16)):
            b = nth(2, i1)
            o0 = nth(3, i1)
            o1 = nth(3, i3)
            fwd = al_bool(al_num_eq(o1, al_wrap((o0 + 8))))
            rev = (al_bool((not al_truthy(fwd))) and al_bool(al_num_eq(o0, al_wrap((o1 + 8)))))
            lo = (o0 if al_truthy(fwd) else o1)
            q = (al_div(lo, 8) if ((al_truthy(fwd) or al_truthy(rev)) and al_num_eq((lo % 8), 0)) else 999)
            tail_2 = tail(tail(tail(tail(xs))))
            if (al_num_eq(b, nth(2, i3)) and
                (b < 31) and
                (not al_num_eq(b, 16)) and
                (not al_num_eq(b, 17)) and
                (al_truthy(fwd) or al_truthy(rev)) and
                (q >= -64) and
                (q <= 63) and
                ((not al_num_eq(b, 28)) or (lo >= 232)) and
                (not (al_num_eq(b, 29) and (lo >= -16) and (lo <= 8)))):
                if al_equal(i0, i2):
                    return cons(tail_2, [i0, [sym("stp-off"), 16, 16, b, q]])
                elif (al_truthy(x17_ok) and al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail_2, 17, 8))):
                    rlo = (17 if al_truthy(fwd) else 16)
                    rhi = (16 if al_truthy(fwd) else 17)
                    return cons(tail_2, [[op0, 17, nth(2, i0), nth(3, i0)], i2, [sym("stp-off"), rlo, rhi, b, q]])
                else:
                    return None
            else:
                return None
        else:
            return None

# Prefer the nearest pair; never cross a label, branch, flag op, or potentially aliasing memory access.
# When `fp-only` is true (functions with volatile ops), pair only `x29` frame accesses so MMIO ops never merge.
# local
def xa_be_a64_peep_pair_at(xs, fp_only, x16_ok, x17_ok):
    i0 = head(xs)
    st2 = (None if al_truthy(fp_only) else xa_be_a64_peep_pair_st2imm(xs, x17_ok))
    if (not (st2 is None)):
        return st2
    else:
        m0 = xa_be_a64_peep_mem_info(i0)
        r1 = tail(xs)
        if ((m0 is None) or (r1 is None) or (al_truthy(fp_only) and (not al_num_eq(nth(3, m0), 29)))):
            return None
        else:
            i1 = head(r1)
            r2 = tail(r1)
            p = xa_be_a64_peep_try_pair_ldst(i0, i1)
            if al_truthy(p):
                return cons(r2, [p])
            elif ((not al_truthy(fp_only)) and al_truthy(xa_be_a64_peep_pair_copy16(xs, x16_ok, x17_ok))):
                return xa_be_a64_peep_pair_copy16(xs, x16_ok, x17_ok)
            elif ((not al_truthy(fp_only)) and al_truthy(xa_be_a64_pair_gap1_store(xs, x17_ok))):
                return xa_be_a64_pair_gap1_store(xs, x17_ok)
            elif (pairp(r2) and al_truthy(xa_be_a64_peep_mid_cand_p(m0, i1))):
                return al_or(
                    xa_be_a64_peep_pair_over_one(i0, m0, r1),
                    lambda: (
                        (
                            al_or(
                                xa_be_a64_peep_pair_over_two(i0, m0, i1, r2),
                                lambda: (
                                    (
                                        xa_be_a64_peep_pair_over_three(i0, m0, i1, head(r2), tail(r2))
                                        if al_truthy(xa_be_a64_peep_mid_cand_p(m0, head(tail(r2))))
                                        else None
                                    )
                                    if pairp(tail(tail(r2)))
                                    else None
                                )
                            )
                            if al_truthy(xa_be_a64_peep_mid_cand_p(m0, head(r2)))
                            else None
                        )
                        if pairp(tail(r2))
                        else None
                    )
                )
            else:
                return None

# Scan for the first pair so pair-free functions can retain their original list.
# local
def xa_be_a64_peep_has_pair_p(xs, fp_only, x16_ok, x17_ok):
    return (
        (
            al_or(
                xa_be_a64_peep_pair_at(xs, fp_only, x16_ok, x17_ok),
                lambda: xa_be_a64_peep_has_pair_p(tail(xs), fp_only, x16_ok, x17_ok)
            )
            if pairp(tail(xs))
            else None
        )
        if pairp(xs)
        else None
    )

# True when `xs` holds any register-offset 128-bit NEON load or store (`ldr-rq` / `str-rq`).
# local
def xa_be_a64_peep_has_rq_p(xs):
    return (
        (
            True
            if al_eq(head(head(xs)), sym("ldr-rq"))
            else (True if al_eq(head(head(xs)), sym("str-rq")) else xa_be_a64_peep_has_rq_p(tail(xs)))
        )
        if pairp(xs)
        else None
    )

# Remove all entries of `add16-m` whose key or value equals overwritten GPR `r`.
# local
def xa_be_a64_peep_a16_kill(ks, r, m):
    if (ks is None):
        return m
    elif (al_equal(head(ks), r) or al_equal(m.get(head(ks)), r)):
        return xa_be_a64_peep_a16_kill(tail(ks), r, map_del(m, head(ks)))
    else:
        return xa_be_a64_peep_a16_kill(tail(ks), r, m)

# Advance the per-block `rd -> rn` (`rd == rn + 16`) map across one instruction `ins`.
# local
def xa_be_a64_peep_a16_step(ins, m):
    op = head(ins)
    if (al_eq(op, sym("add-i")) and al_equal(nth(3, ins), 16)):
        rd = nth(1, ins)
        rn = nth(2, ins)
        m1 = xa_be_a64_peep_a16_kill(map_keys(m), rd, m)
        if ((rd < 28) and
            (rn < 28) and
            (not al_num_eq(rd, rn)) and
            (not al_num_eq(rd, 16)) and
            (not al_num_eq(rn, 16)) and
            (not al_num_eq(rd, 17)) and
            (not al_num_eq(rn, 17))):
            return map_put(m1, rd, rn)
        else:
            return m1
    elif al_truthy(xa_be_a64_peep_single_gpr_def_p(op)):
        return xa_be_a64_peep_a16_kill(map_keys(m), nth(1, ins), m)
    elif al_eq(op, sym("ldp-off")):
        m1 = xa_be_a64_peep_a16_kill(map_keys(m), nth(1, ins), m)
        return xa_be_a64_peep_a16_kill(map_keys(m1), nth(2, ins), m1)
    elif al_eq(op, sym("ldp-post")):
        m1 = xa_be_a64_peep_a16_kill(map_keys(m), nth(1, ins), m)
        m2 = xa_be_a64_peep_a16_kill(map_keys(m1), nth(2, ins), m1)
        return xa_be_a64_peep_a16_kill(map_keys(m2), nth(3, ins), m2)
    elif al_eq(op, sym("stp-pre")):
        return xa_be_a64_peep_a16_kill(map_keys(m), nth(3, ins), m)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rs")) or al_equal(__xar_k, sym("ldr-rq")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("ldp-q-off")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) or al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("str-rb")) or al_equal(__xar_k, sym("str-rd")) or al_equal(__xar_k, sym("str-rs")) or al_equal(__xar_k, sym("str-rq")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) or al_equal(__xar_k, sym("v-add")) or al_equal(__xar_k, sym("v-sub")) or al_equal(__xar_k, sym("v-mul")) or al_equal(__xar_k, sym("v-mla")) or al_equal(__xar_k, sym("v-smin")) or al_equal(__xar_k, sym("v-smax")) or al_equal(__xar_k, sym("v-cmeq")) or al_equal(__xar_k, sym("v-cmgt")) or al_equal(__xar_k, sym("v-fadd")) or al_equal(__xar_k, sym("v-fsub")) or al_equal(__xar_k, sym("v-fmul")) or al_equal(__xar_k, sym("v-fdiv")) or al_equal(__xar_k, sym("v-fsqrt")) or al_equal(__xar_k, sym("v-fmla")) or al_equal(__xar_k, sym("v-fmls")) or al_equal(__xar_k, sym("v-fcmeq")) or al_equal(__xar_k, sym("v-fcmgt")) or al_equal(__xar_k, sym("v-orr")) or al_equal(__xar_k, sym("v-and")) or al_equal(__xar_k, sym("v-eor")) or al_equal(__xar_k, sym("v-bsl")) or al_equal(__xar_k, sym("v-mov")) or al_equal(__xar_k, sym("v-movi0")) or al_equal(__xar_k, sym("v-dup-elt")) or al_equal(__xar_k, sym("v-dup-gpr")) or al_equal(__xar_k, sym("v-dup-s")) or al_equal(__xar_k, sym("v-dup-d")) or al_equal(__xar_k, sym("v-fcvtl")) or al_equal(__xar_k, sym("v-fcvtl2")) or al_equal(__xar_k, sym("v-sxtl")) or al_equal(__xar_k, sym("v-ushr")) or al_equal(__xar_k, sym("v-usra")) or al_equal(__xar_k, sym("v-addv")) or al_equal(__xar_k, sym("v-sminv")) or al_equal(__xar_k, sym("v-smaxv")) or al_equal(__xar_k, sym("v-addp-d")) or al_equal(__xar_k, sym("v-faddp-d")) or al_equal(__xar_k, sym("fadd-d")) or al_equal(__xar_k, sym("fsub-d")) or al_equal(__xar_k, sym("fmul-d")) or al_equal(__xar_k, sym("fdiv-d")) or al_equal(__xar_k, sym("fsqrt-d")) or al_equal(__xar_k, sym("frintm-d")) or al_equal(__xar_k, sym("frintp-d")) or al_equal(__xar_k, sym("frintz-d")) or al_equal(__xar_k, sym("fadd-s")) or al_equal(__xar_k, sym("fsub-s")) or al_equal(__xar_k, sym("fmul-s")) or al_equal(__xar_k, sym("fdiv-s")) or al_equal(__xar_k, sym("fsqrt-s")) or al_equal(__xar_k, sym("fmov-dd")) or al_equal(__xar_k, sym("fmov-ss")) or al_equal(__xar_k, sym("fcvt-ds")) or al_equal(__xar_k, sym("fcvt-sd")) or al_equal(__xar_k, sym("cmp-r")) or al_equal(__xar_k, sym("cmp-i")) or al_equal(__xar_k, sym("cmn-i")) or al_equal(__xar_k, sym("cmp-i12")) or al_equal(__xar_k, sym("cmn-i12")) or al_equal(__xar_k, sym("tst-r")) or al_equal(__xar_k, sym("tst-bm")) or al_equal(__xar_k, sym("fcmp-d")) or al_equal(__xar_k, sym("fcmp-s")) else None))(op)):
        return m
    else:
        return {}

# Pair adjacent `ldr-rq`/`str-rq` at `[rn, rm0]` and `[rn, rm0 + 16]` into `add-r x16, rn, rm0` + `ldp-q-off`/`stp-q-off`.
# local
def xa_be_a64_peep_try_pair_rq(i0, i1, a16):
    op0 = head(i0)
    op1 = head(i1)
    if (not (al_eq(op0, op1) and
        (al_eq(op0, sym("ldr-rq")) or al_eq(op0, sym("str-rq"))) and
        al_num_eq(nth(4, i0), 0) and
        al_num_eq(nth(4, i1), 0))):
        return None
    else:
        ld_p = al_eq(op0, sym("ldr-rq"))
        rt0 = nth(1, i0)
        rn0 = nth(2, i0)
        rm0 = nth(3, i0)
        rt1 = nth(1, i1)
        rn1 = nth(2, i1)
        rm1 = nth(3, i1)
        fwd = (al_bool((rm1 in a16)) and al_equal(a16.get(rm1), rm0))
        rev = (al_bool((not al_truthy(fwd))) and (al_bool((rm0 in a16)) and al_equal(a16.get(rm0), rm1)))
        boff = (rm0 if al_truthy(fwd) else rm1)
        rlo = (rt0 if al_truthy(fwd) else rt1)
        rhi = (rt1 if al_truthy(fwd) else rt0)
        if ((al_truthy(fwd) or al_truthy(rev)) and
            al_num_eq(rn0, rn1) and
            (rn0 < 28) and
            (not al_num_eq(rn0, 16)) and
            (not al_num_eq(rn0, 17)) and
            (boff < 28) and
            (not al_num_eq(boff, 16)) and
            (not al_num_eq(boff, 17)) and
            ((not al_truthy(ld_p)) or (not al_num_eq(rt0, rt1)))):
            return [
                [sym("add-r"), 16, rn0, boff],
                [(sym("ldp-q-off") if al_truthy(ld_p) else sym("stp-q-off")), rlo, rhi, 16, 0]
            ]
        else:
            return None

# Linear peephole loop pairing contiguous `ldr-rq`/`str-rq` pairs via `a16` (`rd -> rn` for `rd = rn + 16`),
# only when scratch `x16` is proven dead in the suffix (never clobbering live `x16`).
# local
def xa_be_a64_peep_pair_rq_loop(xs, a16, x16_ok, acc):
    if (xs is None):
        return reverse(acc)
    else:
        i0 = head(xs)
        r1 = tail(xs)
        tail_2 = (tail(r1) if pairp(r1) else None)
        pr = (
            xa_be_a64_peep_try_pair_rq(i0, head(r1), a16)
            if (pairp(r1) and
                (al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 16)) or
                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok, 16))))
            else None
        )
        if (not (pr is None)):
            return xa_be_a64_peep_pair_rq_loop(tail_2, a16, x16_ok, xa_rev_prepend(pr, acc))
        else:
            return xa_be_a64_peep_pair_rq_loop(r1, xa_be_a64_peep_a16_step(i0, a16), x16_ok, cons(i0, acc))

# True when `ins` is safe to cross while scanning straight-line prologue stores for a dead-init `[x29, off]` overwrite.
# local
def xa_be_a64_peep_fpinit_cross_p(ins, off):
    op = head(ins)
    if (al_eq(op, sym("lbl")) or
        al_eq(op, sym("b")) or
        al_eq(op, sym("b-far")) or
        al_eq(op, sym("bcond")) or
        al_eq(op, sym("bcond-far")) or
        al_eq(op, sym("cbz")) or
        al_eq(op, sym("cbnz")) or
        al_eq(op, sym("cbz-far")) or
        al_eq(op, sym("cbnz-far")) or
        al_eq(op, sym("tbz")) or
        al_eq(op, sym("tbnz")) or
        al_eq(op, sym("tbz-far")) or
        al_eq(op, sym("tbnz-far")) or
        al_eq(op, sym("bl")) or
        al_eq(op, sym("blr")) or
        al_eq(op, sym("br")) or
        al_eq(op, sym("ret")) or
        al_eq(op, sym("brk")) or
        al_eq(op, sym("svc"))):
        return None
    elif al_eq(op, sym("stp-off")):
        return (
            (
                lambda o:
                    (al_bool((al_wrap((o + 16)) <= off)) or al_bool((al_wrap((off + 8)) <= o)))
            )(al_wrap((nth(4, ins) * 8)))
            if al_num_eq(nth(3, ins), 29)
            else None
        )
    elif (al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))):
        return (
            (
                lambda o:
                    (al_bool((al_wrap((o + 8)) <= off)) or al_bool((al_wrap((off + 8)) <= o)))
            )(nth(3, ins))
            if al_num_eq(nth(2, ins), 29)
            else None
        )
    elif (al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))):
        return (
            (
                (
                    lambda o:
                        (al_bool((al_wrap((o + 8)) <= off)) or al_bool((al_wrap((off + 8)) <= o)))
                )(nth(3, ins))
                if (not al_num_eq(nth(1, ins), 29))
                else None
            )
            if al_num_eq(nth(2, ins), 29)
            else None
        )
    elif al_eq(op, sym("ldp-off")):
        return (
            (
                (
                    (
                        lambda o:
                            (al_bool((al_wrap((o + 16)) <= off)) or al_bool((al_wrap((off + 8)) <= o)))
                    )(al_wrap((nth(4, ins) * 8)))
                    if (not al_num_eq(nth(2, ins), 29))
                    else None
                )
                if (not al_num_eq(nth(1, ins), 29))
                else None
            )
            if al_num_eq(nth(3, ins), 29)
            else None
        )
    elif al_truthy(xa_be_a64_peep_pure_reg_mid_p(ins)):
        return al_bool((not al_equal(nth(1, ins), 29)))
    else:
        return None

# Scan up to `fuel` straight-line instructions after a prologue `stp-off` for an overwriting `stur-x`/`str-x` at `[x29, off]`
# whose stored reg `rv` was not written along the way; returns `(rv . rest-without-store)` or nil.
# local
def xa_be_a64_peep_fpinit_find(xs, off, fuel, written_m, pref_rev):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
            al_num_eq(nth(2, ins), 29) and
            al_num_eq(nth(3, ins), off) and
            al_truthy((
                lambda rv:
                    (
                        al_bool((rv >= 0)) and
                        (
                            al_bool((rv <= 31)) and
                            (al_bool((not al_num_eq(rv, 29))) and al_bool((not (rv in written_m))))
                        )
                    )
            )(nth(1, ins)))):
            return cons(nth(1, ins), xa_rev_prepend(pref_rev, tail(xs)))
        elif al_truthy(xa_be_a64_peep_fpinit_cross_p(ins, off)):
            wm1 = (map_put(map_put(written_m, nth(1, ins), True), nth(2, ins), True) if al_eq(op, sym("ldp-off")) else (map_put(written_m, nth(1, ins), True) if (al_eq(op, sym("ldur-x")) or
                al_eq(op, sym("ldr-x")) or
                al_truthy(xa_be_a64_peep_single_gpr_def_p(op))) else written_m))
            return xa_be_a64_peep_fpinit_find(tail(xs), off, al_wrap((fuel - 1)), wm1, cons(ins, pref_rev))
        else:
            return None

# Fold straight-line dead nil-init `stp-off` halves (`x16` at `[x29, off]`, `off < -8`) directly with a subsequent
# `stur-x`/`str-x rv, [x29, off]`, eliminating redundant prologue argument-spill stores before the first branch/call.
# local
def xa_be_a64_peep_fold_dead_fp_init(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (((not (acc is None)) and al_eq(op, sym("lbl"))) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("brk")) or
            al_eq(op, sym("svc"))):
            return xa_rev_prepend(acc, xs)
        elif (al_eq(op, sym("stp-off")) and
            al_num_eq(nth(3, ins), 29) and
            (al_num_eq(nth(1, ins), 16) or al_num_eq(nth(2, ins), 16))):
            rt1 = nth(1, ins)
            rt2 = nth(2, ins)
            q = nth(4, ins)
            o1 = al_wrap((q * 8))
            o2 = al_wrap((o1 + 8))
            h1 = (
                xa_be_a64_peep_fpinit_find(r1, o1, 16, {}, None)
                if (al_num_eq(rt1, 16) and (o1 < -8))
                else None
            )
            rt1n = (rt1 if (h1 is None) else head(h1))
            r1a = (r1 if (h1 is None) else tail(h1))
            h2 = (
                xa_be_a64_peep_fpinit_find(r1a, o2, 16, {}, None)
                if (al_num_eq(rt2, 16) and (o2 < -8))
                else None
            )
            rt2n = (rt2 if (h2 is None) else head(h2))
            r1b = (r1a if (h2 is None) else tail(h2))
            if ((h1 is None) and (h2 is None)):
                return xa_be_a64_peep_fold_dead_fp_init(r1, cons(ins, acc))
            else:
                return xa_be_a64_peep_fold_dead_fp_init(r1b, cons([sym("stp-off"), rt1n, rt2n, 29, q], acc))
        else:
            return xa_be_a64_peep_fold_dead_fp_init(r1, cons(ins, acc))

# True when `ins` is a pure framed-epilogue restore/teardown instruction (callee-saved GPR/FP restores,
# `mov sp, x29`, `ldp x29, x30, [sp], #16`, or `add sp, sp, #imm`) eligible for suffix-aware tail-merging.
# local
def xa_be_a64_peep_epi_op_p(ins):
    op = head(ins)
    return (
        al_equal(ins, [sym("mov-rr"), 31, 29]) or
        (
            al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]) or
            (
                (
                    al_eq(op, sym("ldp-off")) and
                    (
                        al_bool(al_num_eq(nth(3, ins), 29)) and
                        (
                            al_bool((nth(1, ins) >= 19)) and
                            (
                                al_bool((nth(1, ins) <= 28)) and
                                (al_bool((nth(2, ins) >= 19)) and al_bool((nth(2, ins) <= 28)))
                            )
                        )
                    )
                ) or
                (
                    (
                        (al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))) and
                        (
                            al_bool(al_num_eq(nth(2, ins), 29)) and
                            (al_bool((nth(1, ins) >= 19)) and al_bool((nth(1, ins) <= 28)))
                        )
                    ) or
                    (
                        (
                            al_eq(op, sym("ldp-d-off")) and
                            (
                                al_bool(al_num_eq(nth(3, ins), 29)) and
                                (
                                    al_bool((nth(1, ins) >= 8)) and
                                    (
                                        al_bool((nth(1, ins) <= 15)) and
                                        (al_bool((nth(2, ins) >= 8)) and al_bool((nth(2, ins) <= 15)))
                                    )
                                )
                            )
                        ) or
                        (
                            (
                                (al_eq(op, sym("ldur-d")) or al_eq(op, sym("ldr-d"))) and
                                (
                                    al_bool(al_num_eq(nth(2, ins), 29)) and
                                    (al_bool((nth(1, ins) >= 8)) and al_bool((nth(1, ins) <= 15)))
                                )
                            ) or
                            (
                                al_eq(op, sym("add-i")) and
                                (al_bool(al_num_eq(nth(1, ins), 31)) and al_bool(al_num_eq(nth(2, ins), 31)))
                            )
                        )
                    )
                )
            )
        )
    )

# Extract pure framed-epilogue core immediately before `term` from reversed prefix `rev-pref`.
# local
def xa_be_a64_peep_epi_take(rev_pref, acc, n):
    if ((rev_pref is None) or (n >= 12) or (not al_truthy(xa_be_a64_peep_epi_op_p(head(rev_pref))))):
        return [n, acc, rev_pref]
    else:
        return xa_be_a64_peep_epi_take(tail(rev_pref), cons(head(rev_pref), acc), al_wrap((n + 1)))

# True when `ins` is a tail-mergeable return or external tail-call terminator.
# local
def xa_be_a64_peep_epi_term_p(ins):
    op = head(ins)
    return (
        al_eq(op, sym("ret")) or
        (
            al_eq(op, sym("b")) and
            (stringp(nth(1, ins)) and al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))))
        )
    )

# True when `lbl` names an immutable non-quote `.data` constant safe for `(adr-ldr-x 0 lbl) (ret)` tail merging (excludes `xq_`).
# local
def xa_be_a64_peep_epi_const_lbl_p(lbl):
    return (
        (
            True
            if al_equal(lbl, "rt_val_t")
            else (
                True
                if al_equal(lbl, "rt_val_empty_str")
                else (
                    (
                        lambda p5:
                            (al_equal(p5, "xsym_") or (al_equal(p5, "xstr_") or al_equal(p5, "xbig_")))
                    )(al_sub(lbl, 0, 5))
                    if (al_len(lbl) >= 5)
                    else None
                )
            )
        )
        if stringp(lbl)
        else None
    )

# True when instruction list `xs` publishes a multi-value return count to `[x28 + 216]`.
# local
def xa_be_a64_peep_has_mv_store_p(xs):
    if (xs is None):
        return None
    elif al_truthy((
        lambda ins:
            (
                pairp(ins) and
                (
                    (al_eq(head(ins), sym("str-x")) or al_eq(head(ins), sym("stur-x"))) and
                    (al_equal(nth(2, ins), 28) and al_equal(nth(3, ins), 216))
                )
            )
    )(head(xs))):
        return True
    else:
        return xa_be_a64_peep_has_mv_store_p(tail(xs))

# Collect a multi-value return publish prefix from reversed `rem` starting at `(str-x r 28 224)` (`r != 31`).
# Returns `(cons count fwd-seq)` covering optional preceding `(movz 16 k 0) (str-x 16 28 216) (ldr-x 16 29 0)`.
# local
def xa_be_a64_peep_epi_mv_pref(rem):
    s0 = head(rem)
    r = nth(1, s0)
    r1 = tail(rem)
    has_ldr = (
        al_equal(r, 16) and
        (
            pairp(r1) and
            (
                al_equal(head(r1), [sym("ldr-x"), 16, 29, 0]) or
                al_equal(head(r1), [sym("ldur-x"), 16, 29, 0])
            )
        )
    )
    r2 = (tail(r1) if al_truthy(has_ldr) else r1)
    has_cnt = (
        pairp(r2) and
        (
            al_equal(head(r2), [sym("str-x"), 16, 28, 216]) or
            al_equal(head(r2), [sym("stur-x"), 16, 28, 216])
        )
    )
    r3 = (tail(r2) if al_truthy(has_cnt) else r2)
    has_mov = (
        (
            pairp(r3) and
            (
                al_eq(head(head(r3)), sym("movz")) and
                (al_equal(nth(1, head(r3)), 16) and al_equal(nth(3, head(r3)), 0))
            )
        )
        if al_truthy(has_cnt)
        else None
    )
    p0 = [s0]
    p1 = (cons(head(r1), p0) if al_truthy(has_ldr) else p0)
    p2 = (cons(head(r2), p1) if al_truthy(has_cnt) else p1)
    p3 = (cons(head(r3), p2) if al_truthy(has_mov) else p2)
    n = al_wrap((1 + al_wrap(((1 if al_truthy(has_ldr) else 0) + al_wrap(((1 if al_truthy(has_cnt) else 0) + (1 if al_truthy(has_mov) else 0)))))))
    return cons(n, p3)

# Match a mergeable epilogue prefix immediately before `term` from reversed prefix `rev-pref`:
# returns `(list n has-clr key)` where `key` is `(cons term core-seq)`. Multi-value publish epilogues include
# their publish prefix in `core-seq` (whose first op is never in `epi-op-p`), keeping MV keys disjoint from SV keys.
# local
def xa_be_a64_peep_epi_match(term, rev_pref, has_mv):
    if (pairp(rev_pref) and al_equal(head(rev_pref), [sym("ldp-post"), 29, 30, 31, 2])):
        tk = xa_be_a64_peep_epi_take(rev_pref, None, 0)
        n = nth(0, tk)
        core = nth(1, tk)
        rem = nth(2, tk)
        has_clr = (pairp(rem) and al_equal(head(rem), [sym("str-x"), 31, 28, 224]))
        is_mv_pub = (
            (
                pairp(rem) and
                (
                    al_eq(head(head(rem)), sym("str-x")) and
                    (
                        al_equal(nth(2, head(rem)), 28) and
                        (al_equal(nth(3, head(rem)), 224) and al_bool((not al_equal(nth(1, head(rem)), 31))))
                    )
                )
            )
            if al_truthy(has_mv)
            else None
        )
        if (n < 2):
            return None
        elif al_truthy(is_mv_pub):
            mv = xa_be_a64_peep_epi_mv_pref(rem)
            return [al_wrap((n + head(mv))), None, cons(term, xa_append_fast(tail(mv), core))]
        else:
            return [n, has_clr, cons(term, core)]
    elif (al_eq(head(term), sym("ret")) and
        pairp(rev_pref) and
        al_equal(head(rev_pref), [sym("str-x"), 31, 28, 224]) and
        pairp(tail(rev_pref)) and
        al_eq(head(head(tail(rev_pref))), sym("adr-ldr-x")) and
        al_equal(nth(1, head(tail(rev_pref))), 0) and
        al_truthy(xa_be_a64_peep_epi_const_lbl_p(nth(2, head(tail(rev_pref)))))):
        return [2, None, [term, head(tail(rev_pref)), [sym("str-x"), 31, 28, 224]]]
    elif (al_eq(head(term), sym("ret")) and
        pairp(rev_pref) and
        al_eq(head(head(rev_pref)), sym("adr-ldr-x")) and
        al_equal(nth(1, head(rev_pref)), 0) and
        al_truthy(xa_be_a64_peep_epi_const_lbl_p(nth(2, head(rev_pref))))):
        return [1, None, [term, head(rev_pref)]]
    else:
        return None

# Scan `xs` to collect existing label names, per-core `(tot . clr)` occurrence counts, and deterministic key order.
# local
def xa_be_a64_peep_epi_scan(xs, rev_pref, lbls_m, cnt_m, order, has_mv):
    if (xs is None):
        return [lbls_m, cnt_m, reverse(order)]
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return xa_be_a64_peep_epi_scan(tail(xs), None, map_put(lbls_m, nth(1, ins), True), cnt_m, order, has_mv)
        elif al_truthy(xa_be_a64_peep_epi_term_p(ins)):
            mt = xa_be_a64_peep_epi_match(ins, rev_pref, has_mv)
            if (mt is None):
                return xa_be_a64_peep_epi_scan(tail(xs), None, lbls_m, cnt_m, order, has_mv)
            else:
                has_clr = nth(1, mt)
                key = nth(2, mt)
                prev = cnt_m.get(key)
                tot = al_wrap(((0 if (prev is None) else head(prev)) + 1))
                clr = al_wrap(((0 if (prev is None) else tail(prev)) + (1 if al_truthy(has_clr) else 0)))
                ord1 = (cons(key, order) if (prev is None) else order)
                return xa_be_a64_peep_epi_scan(tail(xs), None, lbls_m, map_put(cnt_m, key, cons(tot, clr)), ord1, has_mv)
        else:
            return xa_be_a64_peep_epi_scan(tail(xs), cons(ins, rev_pref), lbls_m, cnt_m, order, has_mv)

# Pick a collision-free module-unique local `.Ltm_<fn>_<n>` label name absent from `lbls-m`.
# local
def xa_be_a64_peep_epi_fresh_lbl(pfx, lbls_m, idx):
    cand = (pfx + str(idx))
    if (cand in lbls_m):
        return xa_be_a64_peep_epi_fresh_lbl(pfx, lbls_m, al_wrap((idx + 1)))
    else:
        return cons(cand, al_wrap((idx + 1)))

# Pre-assign tail-merge plans (`clr-only`, `core-only`, `one-clr`, or `dual`) for every core epilogue with `tot >= 2`.
# local
def xa_be_a64_peep_epi_plan(order, cnt_m, pfx, lbls_m, idx, plan_m):
    if (order is None):
        return plan_m
    else:
        key = head(order)
        cc = cnt_m.get(key)
        tot = head(cc)
        clr = tail(cc)
        if (tot < 2):
            return xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lbls_m, idx, plan_m)
        else:
            f0 = xa_be_a64_peep_epi_fresh_lbl(pfx, lbls_m, idx)
            l0 = head(f0)
            lm1 = map_put(lbls_m, l0, True)
            idx1 = tail(f0)
            if al_num_eq(clr, tot):
                return xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lm1, idx1, map_put(plan_m, key, [sym("clr-only"), l0]))
            elif al_num_eq(clr, 0):
                return xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lm1, idx1, map_put(plan_m, key, [sym("core-only"), l0]))
            elif al_num_eq(clr, 1):
                return xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, lm1, idx1, map_put(plan_m, key, [sym("one-clr"), l0]))
            else:
                f1 = xa_be_a64_peep_epi_fresh_lbl(pfx, lm1, idx1)
                l1 = head(f1)
                return xa_be_a64_peep_epi_plan(tail(order), cnt_m, pfx, map_put(lm1, l1, True), tail(f1), map_put(plan_m, key, [sym("dual"), l0, l1]))

# Rewrite duplicate framed/MV return & tail-call epilogues and `rt_val_t` return tails using pre-assigned `plan-m`.
# local
def xa_be_a64_peep_epi_rw(xs, plan_m, emitted_m, acc, chg, has_mv):
    if (xs is None):
        return cons(chg, reverse(acc))
    else:
        ins = head(xs)
        if al_truthy(xa_be_a64_peep_epi_term_p(ins)):
            mt = xa_be_a64_peep_epi_match(ins, acc, has_mv)
            plan = (None if (mt is None) else plan_m.get(nth(2, mt)))
            if (plan is None):
                return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(ins, acc), chg, has_mv)
            else:
                n = nth(0, mt)
                has_clr = nth(1, mt)
                key = nth(2, mt)
                seq = tail(key)
                base_core = xa_obj_bss_drop(acc, n)
                base_clr = (tail(base_core) if al_truthy(has_clr) else base_core)
                pk = nth(0, plan)
                l0 = nth(1, plan)
                done = al_bool((key in emitted_m))
                if al_eq(pk, sym("clr-only")):
                    if al_truthy(done):
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons([sym("b"), l0], base_clr), True, has_mv)
                    else:
                        acc1 = cons(ins, xa_rev_prepend(seq, cons([sym("str-x"), 31, 28, 224], cons([sym("lbl"), l0], base_clr))))
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, map_put(emitted_m, key, True), acc1, True, has_mv)
                elif al_eq(pk, sym("core-only")):
                    if al_truthy(done):
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons([sym("b"), l0], base_core), True, has_mv)
                    else:
                        acc1 = cons(ins, xa_rev_prepend(seq, cons([sym("lbl"), l0], base_core)))
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, map_put(emitted_m, key, True), acc1, True, has_mv)
                elif al_eq(pk, sym("one-clr")):
                    if al_truthy(has_clr):
                        acc1 = cons(ins, xa_rev_prepend(seq, cons([sym("lbl"), l0], base_core)))
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, acc1, True, has_mv)
                    else:
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons([sym("b"), l0], base_core), True, has_mv)
                else:
                    l1 = nth(2, plan)
                    if (not al_truthy(has_clr)):
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons([sym("b"), l1], base_core), True, has_mv)
                    elif al_truthy(done):
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons([sym("b"), l0], base_clr), True, has_mv)
                    else:
                        acc1 = cons(
                            ins,
                            xa_rev_prepend(
                                seq,
                                cons([sym("lbl"), l1], cons([sym("str-x"), 31, 28, 224], cons([sym("lbl"), l0], base_clr)))
                            )
                        )
                        return xa_be_a64_peep_epi_rw(tail(xs), plan_m, map_put(emitted_m, key, True), acc1, True, has_mv)
        else:
            return xa_be_a64_peep_epi_rw(tail(xs), plan_m, emitted_m, cons(ins, acc), chg, has_mv)

# Take a straight-line 2..12-insn block ending in `(ret)` (no labels, calls, branches, or directives), or nil.
# local
def xa_be_a64_peep_retblk_take(xs, acc, n):
    if ((xs is None) or (n >= 12)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("ret")):
            if (n >= 1):
                return cons(reverse(cons(ins, acc)), tail(xs))
            else:
                return None
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz-far")) or al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("brk")) or al_equal(__xar_k, sym("svc")) or al_equal(__xar_k, sym("nop")) or al_equal(__xar_k, sym("dmb-ish")) or al_equal(__xar_k, sym("dmb-ishld")) or al_equal(__xar_k, sym("dmb-osh")) or al_equal(__xar_k, sym("dmb-oshld")) or al_equal(__xar_k, sym("dsb-ish")) or al_equal(__xar_k, sym("dsb-ishst")) or al_equal(__xar_k, sym("dsb-sy")) or al_equal(__xar_k, sym("isb")) or al_equal(__xar_k, sym("wfi")) or al_equal(__xar_k, sym("yield")) or al_equal(__xar_k, sym("clrex")) or al_equal(__xar_k, sym("align8")) or al_equal(__xar_k, sym("align16")) or al_equal(__xar_k, sym("align32")) or al_equal(__xar_k, sym("bytes")) or al_equal(__xar_k, sym("zeros")) or al_equal(__xar_k, sym("u32")) or al_equal(__xar_k, sym("u64")) or al_equal(__xar_k, sym("u64-lbl")) or al_equal(__xar_k, sym("addr")) or al_equal(__xar_k, sym("air-mark")) else None))(op)):
            return None
        else:
            return xa_be_a64_peep_retblk_take(tail(xs), cons(ins, acc), al_wrap((n + 1)))

# Scan `xs` for identical unreachable-by-fallthrough local-labeled `ret` blocks, building `dup-m` (`L_dup -> L_first`).
# local
def xa_be_a64_peep_retblk_scan(xs, dead_ft, nonbr_m, seen_m, dup_m):
    if (xs is None):
        return dup_m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_truthy(dead_ft) and
            al_eq(op, sym("lbl")) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in nonbr_m))):
            tk = xa_be_a64_peep_retblk_take(r1, None, 0)
            if (tk is None):
                return xa_be_a64_peep_retblk_scan(r1, None, nonbr_m, seen_m, dup_m)
            else:
                l = nth(1, ins)
                body = head(tk)
                first = seen_m.get(body)
                if (first is None):
                    return xa_be_a64_peep_retblk_scan(tail(tk), True, nonbr_m, map_put(seen_m, body, l), dup_m)
                else:
                    return xa_be_a64_peep_retblk_scan(tail(tk), True, nonbr_m, seen_m, map_put(dup_m, l, first))
        else:
            dft1 = (
                al_eq(op, sym("b")) or
                (
                    al_eq(op, sym("b-far")) or
                    (al_eq(op, sym("ret")) or (al_eq(op, sym("brk")) or al_eq(op, sym("br"))))
                )
            )
            return xa_be_a64_peep_retblk_scan(r1, dft1, nonbr_m, seen_m, dup_m)

# Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (ret)` blocks.
# local
def xa_be_a64_peep_retblk_rw(xs, dup_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_eq(op, sym("lbl")) and (nth(1, ins) in dup_m)):
            tk = xa_be_a64_peep_retblk_take(r1, None, 0)
            if (tk is None):
                return xa_be_a64_peep_retblk_rw(r1, dup_m, cons(ins, acc))
            else:
                return xa_be_a64_peep_retblk_rw(tail(tk), dup_m, acc)
        elif (al_eq(op, sym("b")) or al_eq(op, sym("b-far"))):
            hit = dup_m.get(nth(1, ins))
            return xa_be_a64_peep_retblk_rw(r1, dup_m, cons((ins if (hit is None) else [op, hit]), acc))
        elif (al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbnz-far"))):
            hit = dup_m.get(nth(2, ins))
            return xa_be_a64_peep_retblk_rw(r1, dup_m, cons((ins if (hit is None) else [op, nth(1, ins), hit]), acc))
        elif (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbnz-far"))):
            hit = dup_m.get(nth(3, ins))
            return xa_be_a64_peep_retblk_rw(r1, dup_m, cons((ins if (hit is None) else [op, nth(1, ins), nth(2, ins), hit]), acc))
        else:
            return xa_be_a64_peep_retblk_rw(r1, dup_m, cons(ins, acc))

# Deduplicate identical unreachable-by-fallthrough local-labeled `ret` blocks (preserving `bp-lbls`; zero extra dynamic insns).
# local
def xa_be_a64_peep_dedup_ret_blks(xs, bp_lbls):
    if ((xa_be_a64_ir_count_op_loop(xs, sym("ret"), 0) < 2) or
        al_truthy(xa_be_a64_peep_has_op_p(xs, sym("br")))):
        return xs
    else:
        nonbr0 = ({} if (bp_lbls is None) else bp_lbls)
        nonbr_m = xa_be_a64_peep_trap_nonbr_refs(xs, nonbr0)
        dup_m = xa_be_a64_peep_retblk_scan(xs, None, nonbr_m, {}, {})
        if al_num_eq(al_len(dup_m), 0):
            return xs
        else:
            return xa_be_a64_peep_retblk_rw(xs, dup_m, None)

# Tail-merge identical framed/MV return & tail-call epilogues, `rt_val_t` return tails,
# and identical unreachable-by-fallthrough `ret` blocks inside functions (preserving `bp-lbls`).
# local
def xa_be_a64_peep_merge_epilogues_bp(xs, bp_lbls):
    if ((not (pairp(xs) and al_eq(head(head(xs)), sym("lbl")) and stringp(head(tail(head(xs)))))) or
        al_truthy(xa_be_a64_str_pfx_p(head(tail(head(xs))), "__xat_"))):
        return xs
    else:
        has_mv = xa_be_a64_peep_has_mv_store_p(xs)
        sc = xa_be_a64_peep_epi_scan(xs, None, {}, {}, None, has_mv)
        lbls_m = nth(0, sc)
        cnt_m = nth(1, sc)
        order = nth(2, sc)
        xs1 = (
            xs
            if al_num_eq(al_len(cnt_m), 0)
            else (
                lambda pfx:
                    (
                        lambda plan_m:
                            (
                                xs
                                if al_num_eq(al_len(plan_m), 0)
                                else (
                                    lambda rw:
                                        (
                                            xa_be_a64_peep_strip_dead_blks(xa_be_a64_peep_thread_jmps_bp(tail(rw), bp_lbls))
                                            if al_truthy(head(rw))
                                            else xs
                                        )
                                )(xa_be_a64_peep_epi_rw(xs, plan_m, {}, None, None, has_mv))
                            )
                    )(xa_be_a64_peep_epi_plan(order, cnt_m, pfx, lbls_m, 0, {}))
            )((".Ltm_" + (head(tail(head(xs))) + "_")))
        )
        return xa_be_a64_peep_dedup_ret_blks(xs1, bp_lbls)

# Linear post-peephole X/D/Q pairing across up to three pure-reg or disjoint `[x29]` ops (restricted to `x29` when `fp-only` is true).
# Runs a second pass when pass 1 makes progress, folds dead prologue nil-init stores, and merges duplicate epilogues preserving `bp-lbls`.
def xa_be_a64_peep_pair_ldst_ex_bp(xs, acc, fp_only, bp_lbls):
    ue = (3 if al_truthy(fp_only) else xa_be_a64_peep_regs1617_ue_loop(xs, None, None, 0))
    x16_ok = al_bool(al_num_eq((ue & 1), 0))
    x17_ok = al_bool(al_num_eq((ue & 2), 0))
    xs1 = (
        xs
        if ((acc is None) and (not al_truthy(xa_be_a64_peep_has_pair_p(xs, fp_only, x16_ok, x17_ok))))
        else xa_be_a64_peep_pair_ldst_loop(xs, acc, fp_only, x16_ok, x17_ok)
    )
    xs2 = (
        xa_be_a64_peep_pair_ldst_loop(xs1, None, fp_only, x16_ok, x17_ok)
        if ((not al_eq(xs1, xs)) and al_truthy(xa_be_a64_peep_has_pair_p(xs1, fp_only, x16_ok, x17_ok)))
        else xs1
    )
    xs3 = (
        xa_be_a64_peep_pair_rq_loop(xs2, {}, al_bool((not al_truthy(xa_be_a64_peep_x16_ue_p(xs2, None)))), None)
        if ((not al_truthy(fp_only)) and al_truthy(xa_be_a64_peep_has_rq_p(xs2)))
        else xs2
    )
    xs4 = (
        xa_be_a64_peep_fold_dead_fp_init(xs3, None)
        if ((not al_truthy(fp_only)) and (acc is None))
        else xs3
    )
    if ((not al_truthy(fp_only)) and (acc is None)):
        return xa_be_a64_peep_merge_epilogues_bp(xs4, bp_lbls)
    else:
        return xs4

def xa_be_a64_peep_pair_ldst_ex(xs, acc, fp_only):
    return xa_be_a64_peep_pair_ldst_ex_bp(xs, acc, fp_only, None)

# Emit each replacement in order and advance past its consumed instructions.
# local
def xa_be_a64_peep_pair_ldst_loop(xs, acc, fp_only, x16_ok, x17_ok):
    if (xs is None):
        return reverse(acc)
    else:
        paired = xa_be_a64_peep_pair_at(xs, fp_only, x16_ok, x17_ok)
        if (paired is None):
            return xa_be_a64_peep_pair_ldst_loop(tail(xs), cons(head(xs), acc), fp_only, x16_ok, x17_ok)
        else:
            return xa_be_a64_peep_pair_ldst_loop(head(paired), xa_rev_prepend(tail(paired), acc), fp_only, x16_ok, x17_ok)

# Return true when opcode `op` defines a single GPR in operand slot 1.
def xa_be_a64_peep_single_gpr_def_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        return True
    else:
        return None

# Clean up fallthrough b/cond-br or cond-br-over-b at the tail of acc immediately before label lbl.
def xa_be_a64_peep_trim_acc_lbl(acc, lbl):
    if (acc is None):
        return acc
    else:
        p0 = head(acc)
        op0 = head(p0)
        if (al_eq(op0, sym("b")) and al_equal(nth(1, p0), lbl)):
            return xa_be_a64_peep_trim_acc_lbl(tail(acc), lbl)
        elif ((al_eq(op0, sym("bcond")) or
                al_eq(op0, sym("cbz")) or
                al_eq(op0, sym("cbnz")) or
                al_eq(op0, sym("tbz")) or
                al_eq(op0, sym("tbnz"))) and
            al_equal(xa_be_a64_peep_br_tgt(p0), lbl)):
            return xa_be_a64_peep_trim_acc_lbl(tail(acc), lbl)
        elif (al_eq(op0, sym("b")) and
            pairp(tail(acc)) and
            al_truthy((
                lambda p1:
                    (
                        lambda op1:
                            (
                                (
                                    al_eq(op1, sym("bcond")) or
                                    (
                                        al_eq(op1, sym("cbz")) or
                                        (al_eq(op1, sym("cbnz")) or (al_eq(op1, sym("tbz")) or al_eq(op1, sym("tbnz"))))
                                    )
                                ) and
                                al_equal(xa_be_a64_peep_br_tgt(p1), lbl)
                            )
                    )(head(p1))
            )(head(tail(acc))))):
            inv = xa_be_a64_peep_invert_br(head(tail(acc)), nth(1, p0))
            if (not (inv is None)):
                return cons(inv, tail(tail(acc)))
            else:
                return acc
        else:
            return acc

# Fold `(add-r rd rn rm)` or `(add-r-lsl rd rn rm sh)` into a following `[rd, #0]` load (overwriting `rd`, or with `rd` dead for FP/SIMD)
# or store (when `rd` is proven dead afterwards) using register-offset `ldr-r*` / `str-r*`.
def xa_be_a64_peep_fold_addr_rx(ins, ins1, rest):
    op = head(ins)
    rd = nth(1, ins)
    rn = nth(2, ins)
    rm = nth(3, ins)
    sh = (nth(4, ins) if al_eq(op, sym("add-r-lsl")) else 0)
    if (not ((rd < 31) and
        (rn < 31) and
        (rm < 31) and
        (not al_num_eq(rd, 29)) and
        al_equal(nth(2, ins1), rd) and
        al_equal(nth(3, ins1), 0))):
        return None
    else:
        li = xa_be_a64_peep_load_rx_info(head(ins1))
        if ((not (li is None)) and
            al_truthy((
                xa_be_a64_peep_gpr_dead_in_p(rest, rd, 4)
                if al_truthy(xa_be_a64_peep_fp_rx_op_p(head(li)))
                else (True if al_equal(nth(1, ins1), rd) else xa_be_a64_peep_gpr_dead_in_p(rest, rd, 4))
            ))):
            if al_num_eq(sh, 0):
                return [head(li), nth(1, ins1), rn, rm, 0]
            elif ((tail(li) > 0) and al_num_eq(sh, tail(li))):
                return [head(li), nth(1, ins1), rn, rm, 1]
            else:
                return None
        else:
            si = xa_be_a64_peep_store_rx_info(head(ins1))
            if ((not (si is None)) and
                (al_truthy(xa_be_a64_peep_fp_rx_op_p(head(si))) or (not al_equal(nth(1, ins1), rd))) and
                al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, rd, 4))):
                if al_num_eq(sh, 0):
                    return [head(si), nth(1, ins1), rn, rm, 0]
                elif ((tail(si) > 0) and al_num_eq(sh, tail(si))):
                    return [head(si), nth(1, ins1), rn, rm, 1]
                else:
                    return None
            else:
                return None

# Fold `(mov-rr d s) (cmp-i/tst-bm d ...) (bcond cc tgt) <op overwriting d>` when `1 <= d <= 17` and `tgt` is in `ret1-m`.
def xa_be_a64_peep_fold_mov_cmp_br(d, s, r1, ret1_m):
    if (not ((d >= 1) and (d <= 17) and pairp(r1) and pairp(tail(r1)) and pairp(tail(tail(r1))))):
        return None
    else:
        ins1 = head(r1)
        op1 = head(ins1)
        ins2 = head(tail(r1))
        ins3 = head(tail(tail(r1)))
        if ((al_eq(op1, sym("cmp-i")) or al_eq(op1, sym("tst-bm")) or al_eq(op1, sym("tst-bm0"))) and
            al_equal(nth(1, ins1), d) and
            al_eq(head(ins2), sym("bcond")) and
            (nth(2, ins2) in ret1_m)):
            f3 = xa_be_a64_peep_fold_mov_op(d, s, ins3)
            if (f3 is None):
                return None
            else:
                i1p = (
                    [sym("cmp-i"), s, nth(2, ins1)]
                    if al_eq(op1, sym("cmp-i"))
                    else [op1, s, nth(2, ins1), nth(3, ins1)]
                )
                return cons(i1p, cons(ins2, cons(f3, tail(tail(tail(r1))))))
        else:
            return None

# Return true for single-value AIR runtime helpers guaranteed to return with `[x28 + 224] == 0`.
def xa_be_a64_peep_rt_sv_p(lbl):
    return (
        (
            (
                (
                    (
                        (lambda __xar_k: ((
                            al_equal(lbl, "rt_add2") or
                            (al_equal(lbl, "rt_add2_fold") or (al_equal(lbl, "rt_alloc") or al_equal(lbl, "rt_alloc_slow")))
                        ) if al_equal(__xar_k, 97) else ((
                            al_equal(lbl, "rt_b_vec_ref") or
                            (
                                al_equal(lbl, "rt_b_at") or
                                (
                                    al_equal(lbl, "rt_b_cons") or
                                    (
                                        al_equal(lbl, "rt_b_equal") or
                                        (
                                            al_equal(lbl, "rt_b_bytes_skip_ws") or
                                            (
                                                al_equal(lbl, "rt_b_bytes_find_html_special") or
                                                (
                                                    al_equal(lbl, "rt_b_bytes_scan_atom") or
                                                    (
                                                        al_equal(lbl, "rt_b_bytes_find_byte") or
                                                        (
                                                            al_equal(lbl, "rt_b_map_get") or
                                                            (
                                                                al_equal(lbl, "rt_b_map_put") or
                                                                (
                                                                    al_equal(lbl, "rt_b_map_get_raw") or
                                                                    (
                                                                        al_equal(lbl, "rt_b_map_get_sym_raw") or
                                                                        (
                                                                            al_equal(lbl, "rt_b_map_get_id_sub") or
                                                                            (
                                                                                al_equal(lbl, "rt_b_map_get_str_sub") or
                                                                                (
                                                                                    al_equal(lbl, "rt_b_map_has") or
                                                                                    (
                                                                                        al_equal(lbl, "rt_b_map_del") or
                                                                                        (
                                                                                            al_equal(lbl, "rt_b_map_keys") or
                                                                                            (
                                                                                                al_equal(lbl, "rt_b_make_map") or
                                                                                                (
                                                                                                    al_equal(lbl, "rt_b_reverse") or
                                                                                                    (
                                                                                                        al_equal(lbl, "rt_b_substring") or
                                                                                                        (
                                                                                                            al_equal(lbl, "rt_b_lt") or
                                                                                                            (
                                                                                                                al_equal(lbl, "rt_b_gt") or
                                                                                                                (
                                                                                                                    al_equal(lbl, "rt_b_le") or
                                                                                                                    (
                                                                                                                        al_equal(lbl, "rt_b_ge") or
                                                                                                                        (
                                                                                                                            al_equal(lbl, "rt_b_num_eq") or
                                                                                                                            (
                                                                                                                                al_equal(lbl, "rt_b_char_code_at") or
                                                                                                                                (
                                                                                                                                    al_equal(lbl, "rt_b_char_code") or
                                                                                                                                    (
                                                                                                                                        al_equal(lbl, "rt_b_int") or
                                                                                                                                        (
                                                                                                                                            al_equal(lbl, "rt_b_string_ref") or
                                                                                                                                            (
                                                                                                                                                al_equal(lbl, "rt_b_car") or
                                                                                                                                                (
                                                                                                                                                    al_equal(lbl, "rt_b_cdr") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(lbl, "rt_b_bytes_concat") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(lbl, "rt_b_string_append") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(lbl, "rt_b_string_downcase") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(lbl, "rt_b_format_sexp") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(lbl, "rt_b_str") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(lbl, "rt_b_sym") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(lbl, "rt_b_len") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(lbl, "rt_b_length") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(lbl, "rt_b_nth") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(lbl, "rt_b_elt") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(lbl, "rt_b_member") or
                                                                                                                                                                                                (al_equal(lbl, "rt_b_append") or (al_equal(lbl, "rt_b_assoc") or al_equal(lbl, "rt_b_put")))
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
                        ) if al_equal(__xar_k, 98) else (al_equal(lbl, "rt_cmp") if al_equal(__xar_k, 99) else (al_equal(lbl, "rt_div2") if al_equal(__xar_k, 100) else (al_equal(lbl, "rt_equal_bool") if al_equal(__xar_k, 101) else ((al_equal(lbl, "rt_fbip_reverse") or al_equal(lbl, "rt_fbip_map_put")) if al_equal(__xar_k, 102) else ((al_equal(lbl, "rt_mul2") or (al_equal(lbl, "rt_mod2") or al_equal(lbl, "rt_mul2_fold"))) if al_equal(__xar_k, 109) else (al_equal(lbl, "rt_neg") if al_equal(__xar_k, 110) else ((
                            al_equal(lbl, "rt_sub2") or
                            (
                                al_equal(lbl, "rt_str_append2") or
                                (
                                    al_equal(lbl, "rt_sub2_fold") or
                                    (al_equal(lbl, "rt_str_range_to_sym") or al_equal(lbl, "rt_str_range_to_str"))
                                )
                            )
                        ) if al_equal(__xar_k, 115) else None))))))))))(al_at(lbl, 3))
                        if al_num_eq(al_at(lbl, 2), 95)
                        else None
                    )
                    if al_num_eq(al_at(lbl, 1), 116)
                    else None
                )
                if al_num_eq(al_at(lbl, 0), 114)
                else None
            )
            if (al_len(lbl) >= 6)
            else None
        )
        if stringp(lbl)
        else None
    )

# Clear cached `cmp-sig` when GPR `d` is overwritten (returning `cmp-sig` unchanged when unaffected).
def xa_be_a64_peep_csig_kill(d, cmp_sig):
    if ((cmp_sig is None) or
        ((not al_num_eq(d, nth(1, cmp_sig))) and (not al_num_eq(d, nth(2, cmp_sig))))):
        return cmp_sig
    else:
        return None

# Sets (when `derived-p`) or clears GPR `d` in the mask `fpd` (x29, x30, SP and XZR are never tracked).
def xa_be_a64_peep_fpd_set(d, derived_p, fpd):
    bit = xa_be_a64_peep_gbit(d)
    if al_truthy(derived_p):
        return (fpd | bit)
    else:
        return (fpd ^ (fpd & bit))

# True when GPR operand `r` is x29 itself or may hold an x29-derived frame address per `fpd`.
def xa_be_a64_peep_fpd_src_p(r, fpd):
    return (al_bool(al_num_eq(r, 29)) or al_bool((not al_num_eq((fpd & xa_be_a64_peep_gbit(r)), 0))))

# True when the single-source ALU result of `ins` may be a frame address: its source is derived, or it is x29 and
# the result is not provably `x29 + k` with `k < ssm` (an `l.alloca` buffer, outside the forwarded slot range).
def xa_be_a64_peep_fpd_alu1_p(ins, op, fpd, ssm):
    s = nth(2, ins)
    if (not al_num_eq(s, 29)):
        return al_bool((not al_num_eq((fpd & xa_be_a64_peep_gbit(s)), 0)))
    elif al_eq(op, sym("mov-rr")):
        return al_bool((0 >= ssm))
    elif (al_eq(op, sym("add-i")) or al_eq(op, sym("adds-i"))):
        return al_bool((nth(3, ins) >= ssm))
    elif (al_eq(op, sym("sub-i")) or al_eq(op, sym("subs-i"))):
        return al_bool((al_wrap((0 - nth(3, ins))) >= ssm))
    elif (al_eq(op, sym("add-i12")) or al_eq(op, sym("adds-i12"))):
        return al_bool((al_wrap((nth(3, ins) * 4096)) >= ssm))
    elif (al_eq(op, sym("sub-i12")) or al_eq(op, sym("subs-i12"))):
        return al_bool((al_wrap((0 - al_wrap((nth(3, ins) * 4096)))) >= ssm))
    else:
        return True

# Mask entering label `l` per tracker env `(vec in-m gbr gcall addr-m entry esc)`: direct-branch sources, `br` sources
# at non-entry non-local or address-taken labels, and call sources (catch-handler entries) at address-taken labels.
def xa_be_a64_peep_fpd_lbl_in(env, l):
    in0 = env[0].get(l)
    in_ = (0 if (in0 is None) else in0)
    addr_p = al_bool((l in env[3]))
    in1 = (
        (in_ | env[1])
        if (al_truthy(addr_p) or
            ((not al_truthy(xa_be_x64_peep_local_lbl_p(l))) and (not al_equal(l, env[4]))))
        else in_
    )
    if al_truthy(addr_p):
        return (in1 | env[2])
    else:
        return in1

# Advances `fpd` over one IR instruction: results computed from x29 or a derived register become derived, loads clear
# theirs (unless `env` escaped), labels merge their entry mask, transfers end fallthrough, calls clobber x0..x17.
def xa_be_a64_peep_fpd_step(ins, fpd, env, ssm):
    op = head(ins)
    esc = env[5]
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")):
        if al_truthy(esc):
            return 536870911
        else:
            return (fpd | xa_be_a64_peep_fpd_lbl_in(env, nth(1, ins)))
    elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")):
        return 0
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        return xa_be_a64_peep_fpd_set(nth(1, ins), xa_be_a64_peep_fpd_alu1_p(ins, op, fpd, ssm), fpd)
    elif al_equal(__xar_case_k, sym("movk")):
        return xa_be_a64_peep_fpd_set(nth(1, ins), xa_be_a64_peep_fpd_src_p(nth(1, ins), fpd), fpd)
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")):
        return xa_be_a64_peep_fpd_set(nth(1, ins), al_or(
            xa_be_a64_peep_fpd_src_p(nth(2, ins), fpd),
            lambda: xa_be_a64_peep_fpd_src_p(nth(3, ins), fpd)
        ), fpd)
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return xa_be_a64_peep_fpd_set(nth(1, ins), al_or(
            xa_be_a64_peep_fpd_src_p(nth(2, ins), fpd),
            lambda: al_or(
                xa_be_a64_peep_fpd_src_p(nth(3, ins), fpd),
                lambda: xa_be_a64_peep_fpd_src_p(nth(4, ins), fpd)
            )
        ), fpd)
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
        return xa_be_a64_peep_fpd_set(nth(1, ins), None, fpd)
    elif al_equal(__xar_case_k, sym("adr-str-x")):
        return xa_be_a64_peep_fpd_set(nth(2, ins), None, fpd)
    elif al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return xa_be_a64_peep_fpd_set(nth(1, ins), esc, fpd)
    elif al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return xa_be_a64_peep_fpd_set(nth(2, ins), esc, fpd)
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")):
        return xa_be_a64_peep_fpd_set(nth(2, ins), esc, xa_be_a64_peep_fpd_set(nth(1, ins), esc, fpd))
    elif al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")):
        if al_truthy(esc):
            return (fpd | 262143)
        else:
            return (fpd ^ (fpd & 262143))
    elif al_equal(__xar_case_k, sym("svc")):
        return xa_be_a64_peep_fpd_set(0, esc, fpd)
    elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("dc-cvau")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("msr-tpidr")) or al_equal(__xar_case_k, sym("msr-sysreg")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("zeros")) or al_equal(__xar_case_k, sym("bytes")) or al_equal(__xar_case_k, sym("u64")) or al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
        return fpd
    else:
        return 536870911

# True when store `ins` addresses memory through a base or index register that may hold an x29-derived address.
def xa_be_a64_peep_fpd_store_hit_p(ins, fpd):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")):
        return al_bool((not al_num_eq((fpd & xa_be_a64_peep_gbit(nth(2, ins))), 0)))
    elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        return al_bool((not al_num_eq((fpd & (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))), 0)))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return al_bool((not al_num_eq((fpd & xa_be_a64_peep_gbit(nth(3, ins))), 0)))
    else:
        return None

# True when storing data register `r` through base `b` may let a frame address escape: a derived register anywhere, or
# x29 itself into this frame (via x29, SP or a derived base). The runtime alone reloads x29 kept in TC/catch records.
def xa_be_a64_peep_fpd_esc_data_p(r, b, fpd):
    if (not al_num_eq((fpd & xa_be_a64_peep_gbit(r)), 0)):
        return True
    elif (not al_num_eq(r, 29)):
        return None
    else:
        return (
            al_bool(al_num_eq(b, 29)) or
            (al_bool(al_num_eq(b, 31)) or al_bool((not al_num_eq((fpd & xa_be_a64_peep_gbit(b)), 0))))
        )

# True when `ins` lets a frame address escape to memory, FP/SIMD or TPIDR where a later load could return it; the
# `stp x29, x30, [sp]` frame-record save is exempt (it holds the caller's frame pointer).
def xa_be_a64_peep_fpd_escape_p(ins, fpd):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
        return xa_be_a64_peep_fpd_esc_data_p(nth(1, ins), nth(2, ins), fpd)
    elif al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")):
        return xa_be_a64_peep_fpd_esc_data_p(nth(2, ins), nth(3, ins), fpd)
    elif al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return xa_be_a64_peep_fpd_esc_data_p(nth(1, ins), nth(3, ins), fpd)
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-pre")):
        return (
            al_or(
                xa_be_a64_peep_fpd_esc_data_p(nth(1, ins), nth(3, ins), fpd),
                lambda: xa_be_a64_peep_fpd_esc_data_p(nth(2, ins), nth(3, ins), fpd)
            )
            if (not (al_num_eq(nth(1, ins), 29) and al_num_eq(nth(2, ins), 30) and al_num_eq(nth(3, ins), 31)))
            else None
        )
    elif al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("msr-tpidr")) or al_equal(__xar_case_k, sym("msr-sysreg")):
        return xa_be_a64_peep_fpd_src_p(nth(1, ins), fpd)
    elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
        return xa_be_a64_peep_fpd_src_p(nth(2, ins), fpd)
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        return xa_be_a64_peep_fpd_src_p(nth(3, ins), fpd)
    else:
        return None

# Collects the labels whose address is taken (`adr-lbl`, `adr-lbl-add`, `u64-lbl`, `addr`): indirect-entry points.
def xa_be_a64_peep_fpd_addr_lbls(xs, acc):
    if (xs is None):
        return acc
    else:
        ins = head(xs)
        return xa_be_a64_peep_fpd_addr_lbls(tail(xs), (lambda __xar_k: (map_put(acc, nth(2, ins), True) if al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) else (map_put(acc, nth(1, ins), True) if al_equal(__xar_k, sym("u64-lbl")) or al_equal(__xar_k, sym("addr")) else acc)))(head(ins)))

# Joins `fpd` into the entry mask of label `l` in `r` = `(vec in-m gbr gcall changed)`, flagging growth.
def xa_be_a64_peep_fpd_join(r, l, fpd):
    in_m = r[0]
    old0 = in_m.get(l)
    old = (0 if (old0 is None) else old0)
    new = (old | fpd)
    if al_num_eq(new, old):
        return r
    else:
        return [map_put(in_m, l, new), r[1], r[2], True]

# One linear pass of the tracker over `xs` under `env`: joins the mask at every branch into its target label (`br`
# and calls into the indirect-entry masks); returns `(vec in-m gbr gcall changed)`, or nil when an address escapes.
def xa_be_a64_peep_fpd_scan(xs, fpd, env, ssm, r):
    if (xs is None):
        return r
    else:
        ins = head(xs)
        if al_truthy(xa_be_a64_peep_fpd_escape_p(ins, fpd)):
            return None
        else:
            return xa_be_a64_peep_fpd_scan(tail(xs), xa_be_a64_peep_fpd_step(ins, fpd, env, ssm), env, ssm, (
                r
                if al_num_eq(fpd, 0)
                else (lambda __xar_k: (xa_be_a64_peep_fpd_join(r, nth(1, ins), fpd) if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) else (xa_be_a64_peep_fpd_join(r, nth(2, ins), fpd) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) else (xa_be_a64_peep_fpd_join(r, nth(3, ins), fpd) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) else ((r if al_num_eq((r[1] | fpd), r[1]) else [r[0], (r[1] | fpd), r[2], True]) if al_equal(__xar_k, sym("br")) else ((r if al_num_eq((r[2] | fpd), r[2]) else [r[0], r[1], (r[2] | fpd), True]) if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) else r))))))(head(ins))
            ))

# Iterates the pre-scan until every label's entry mask is stable (masks only grow over 29 bits), returning the env
# for `xa-be-a64-peep-run-loop`; an escape or the bound yields the escape env, where every register counts as derived.
def xa_be_a64_peep_fpd_fix(xs, env, ssm, iters):
    r = xa_be_a64_peep_fpd_scan(xs, 0, env, ssm, [env[0], env[1], env[2], None])
    if ((r is None) or (al_truthy(r[3]) and (iters <= 0))):
        return [{}, 536870911, 536870911, env[3], env[4], True]
    elif (not al_truthy(r[3])):
        return env
    else:
        return xa_be_a64_peep_fpd_fix(xs, [r[0], r[1], r[2], env[3], env[4], None], ssm, al_wrap((iters - 1)))

# Zero-alloc prescan checking whether any instruction in `xs` can derive or escape an `x29` frame address from `fpd == 0`.
# local
def xa_be_a64_peep_fpd_may_derive_p(xs, ssm):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("dc-cvau")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("zeros")) or al_equal(__xar_case_k, sym("bytes")) or al_equal(__xar_case_k, sym("u64")) or al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
            if (al_num_eq(nth(2, ins), 29) and
                (head(tail(ins)) < 29) and
                al_truthy(xa_be_a64_peep_fpd_alu1_p(ins, op, 0, ssm))):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")):
            if ((head(tail(ins)) < 29) and (al_num_eq(nth(2, ins), 29) or al_num_eq(nth(3, ins), 29))):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
            if ((head(tail(ins)) < 29) and
                (al_num_eq(nth(2, ins), 29) or al_num_eq(nth(3, ins), 29) or al_num_eq(nth(4, ins), 29))):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
            if (al_num_eq(head(tail(ins)), 29) and (al_num_eq(nth(2, ins), 29) or al_num_eq(nth(2, ins), 31))):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")):
            if (al_num_eq(nth(2, ins), 29) and (al_num_eq(nth(3, ins), 29) or al_num_eq(nth(3, ins), 31))):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
            if (al_num_eq(nth(1, ins), 29) and (al_num_eq(nth(3, ins), 29) or al_num_eq(nth(3, ins), 31))):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-pre")):
            if ((not (al_num_eq(head(tail(ins)), 29) and al_num_eq(nth(2, ins), 30) and al_num_eq(nth(3, ins), 31))) and
                (al_num_eq(head(tail(ins)), 29) or al_num_eq(nth(2, ins), 29)) and
                (al_num_eq(nth(3, ins), 29) or al_num_eq(nth(3, ins), 31))):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("msr-tpidr")) or al_equal(__xar_case_k, sym("msr-sysreg")):
            if al_num_eq(head(tail(ins)), 29):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
            if al_num_eq(nth(2, ins), 29):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        elif al_equal(__xar_case_k, sym("v-dup-gpr")):
            if al_num_eq(nth(3, ins), 29):
                return True
            else:
                return xa_be_a64_peep_fpd_may_derive_p(tail(xs), ssm)
        else:
            return True

# Builds the frame-address tracker env for `xs` (nil when slot forwarding is off or no instruction can derive from `x29`).
def xa_be_a64_peep_fpd_env(xs, ssm):
    if ((ssm >= 0) or (not al_truthy(xa_be_a64_peep_fpd_may_derive_p(xs, ssm)))):
        return None
    else:
        return xa_be_a64_peep_fpd_fix(xs, [
            {},
            0,
            0,
            xa_be_a64_peep_fpd_addr_lbls(xs, {}),
            (nth(1, head(xs)) if (pairp(xs) and al_eq(head(head(xs)), sym("lbl"))) else None),
            None
        ], ssm, 64)

# Fold `(cset d cc); (and-r/orr-r xd a b)` into 1-insn `(csel xd other 31 cc)` / `(csinc xd other 31 (inv cc))`
# when `other` is proven boolean (`(zext . 0)` in `ext-m`) and `d` is overwritten or dead in `tail`.
def xa_be_a64_peep_fold_cset_bitop(ins, ins1, tail_2, ext_m):
    op1 = head(ins1)
    if (not (al_eq(head(ins), sym("cset")) and
        (al_eq(op1, sym("and-r")) or al_eq(op1, sym("orr-r"))) and
        (xa_be_a64_cc_code(nth(2, ins)) < 14))):
        return None
    else:
        d = nth(1, ins)
        cc = nth(2, ins)
        xd = nth(1, ins1)
        a = nth(2, ins1)
        b = nth(3, ins1)
        other = (b if (al_equal(a, d) and (not al_equal(b, d))) else (a if (al_equal(b, d) and (not al_equal(a, d))) else -1))
        if ((d >= 0) and
            (d <= 28) and
            (xd >= 0) and
            (xd <= 28) and
            (other >= 0) and
            (other <= 28) and
            al_equal(xa_be_a64_peep_reg_ext(other, ext_m), cons(sym("zext"), 0)) and
            (al_num_eq(xd, d) or al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail_2, d, 16)))):
            if al_eq(op1, sym("and-r")):
                return [sym("csel"), xd, other, 31, cc]
            else:
                return [sym("csinc"), xd, other, 31, xa_be_a64_invert_cc(cc)]
        else:
            return None

# Fold two equality compares against constants differing in exactly one bit `(A ^ B == 1 << k)`:
# 1) `cmp r, A; b.eq L; cmp r, B; b.eq L`       -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.eq L`
# 2) `cmp r, A; b.eq L_in; cmp r, B; b.ne L_out; L_in:` -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.ne L_out`
def xa_be_a64_peep_fold_cmp_1bit(r, a, r1, flag_m, x16_ok_p, copy_m):
    if ((not al_truthy(x16_ok_p)) or
        (flag_m is None) or
        (r < 0) or
        (r > 28) or
        al_num_eq(r, 16) or
        (a < 0) or
        (a > 4095) or
        (not (pairp(r1) and pairp(tail(r1)) and pairp(tail(tail(r1)))))):
        return None
    else:
        b1 = nth(0, r1)
        c2 = nth(1, r1)
        b2 = nth(2, r1)
        tail_2 = tail(tail(tail(r1)))
        if (not (al_eq(head(b1), sym("bcond")) and
            (al_equal(nth(1, b1), "eq") or al_equal(nth(1, b1), "e")) and
            al_eq(head(c2), sym("cmp-i")) and
            al_num_eq(xa_be_a64_peep_cp_reg(nth(1, c2), copy_m), r) and
            (nth(2, c2) >= 0) and
            (nth(2, c2) <= 4095) and
            al_eq(head(b2), sym("bcond")))):
            return None
        else:
            b = nth(2, c2)
            diff = (a ^ b)
            k = (0 if al_num_eq(diff, 1) else xa_be_a64_imm_pow2_k(diff))
            hi = (a | b)
            l1 = nth(2, b1)
            cc2 = nth(1, b2)
            l2 = nth(2, b2)
            if ((k < 0) or (k > 11) or (hi > 4095)):
                return None
            else:
                orr_ins = [sym("orr-bm"), 16, r, (al_wrap((64 - k)) & 63), 0]
                cmp_ins = [sym("cmp-i"), 16, hi]
                if ((al_equal(cc2, "eq") or al_equal(cc2, "e")) and
                    al_equal(l1, l2) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail_2, l1, flag_m)) and
                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok_p, 12))):
                    return cons(orr_ins, cons(cmp_ins, cons([sym("bcond"), "eq", l1], tail_2)))
                elif (al_equal(cc2, "ne") and
                    al_truthy(xa_be_a64_peep_leading_lbl_p(tail_2, l1)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail_2, l2, flag_m)) and
                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok_p, 12))):
                    return cons(orr_ins, cons(cmp_ins, cons([sym("bcond"), "ne", l2], tail_2)))
                else:
                    return None

# True when `ins` is a straight-line non-flag-touching op safe to factor out of an identical-tail branch diamond.
# local
def xa_be_a64_peep_td_s_ok_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("v-mov")):
        return True
    else:
        return None

# True when `ins` is safe inside the hoisted test block `T` of a tail-diamond (no labels, calls, far branches, or frame/TC stores).
# local
def xa_be_a64_peep_td_t_ok_p(ins, tgt):
    op = head(ins)
    if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) or al_equal(__xar_k, sym("svc")) or al_equal(__xar_k, sym("hvc")) or al_equal(__xar_k, sym("smc")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("ldp-post")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz-far")) else None))(op)):
        return None
    elif (al_eq(op, sym("bcond")) or
        al_eq(op, sym("cbz")) or
        al_eq(op, sym("cbnz")) or
        al_eq(op, sym("tbz")) or
        al_eq(op, sym("tbnz"))):
        return al_bool((not al_equal(xa_be_a64_peep_br_tgt(ins), tgt)))
    elif al_truthy((lambda __xar_k: ((al_equal(nth(2, ins), 29) or (al_equal(nth(2, ins), 28) or al_equal(nth(2, ins), 31))) if al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) else ((al_equal(nth(3, ins), 29) or (al_equal(nth(3, ins), 28) or al_equal(nth(3, ins), 31))) if al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) else None)))(op)):
        return None
    else:
        return True

# Extract `(list seq-s ljoin after-mid)` from `r1` matching `S(0..4); (b ljoin); (lbl tgt)`.
# local
def xa_be_a64_peep_td_take_s(xs, tgt, rem, acc):
    if (xs is None):
        return None
    elif (al_eq(head(head(xs)), sym("b")) and
        pairp(tail(xs)) and
        al_eq(head(head(tail(xs))), sym("lbl")) and
        al_equal(nth(1, head(tail(xs))), tgt) and
        (not al_equal(nth(1, head(xs)), tgt))):
        return [reverse(acc), nth(1, head(xs)), tail(tail(xs))]
    elif ((rem <= 0) or (not al_truthy(xa_be_a64_peep_td_s_ok_p(head(xs))))):
        return None
    else:
        return xa_be_a64_peep_td_take_s(tail(xs), tgt, al_wrap((rem - 1)), cons(head(xs), acc))

# Match exact prefix `seq` at the front of `xs`, returning the suffix after `seq`, or `'no`.
# local
def xa_be_a64_peep_td_match_seq(xs, seq):
    if (seq is None):
        return xs
    elif ((xs is None) or (not al_equal(head(xs), head(seq)))):
        return sym("no")
    else:
        return xa_be_a64_peep_td_match_seq(tail(xs), tail(seq))

# Scan `1..6` test insns `T` at `after-mid` for a duplicate `seq-s` followed by `(b ljoin)` or `(lbl ljoin)`.
# local
def xa_be_a64_peep_td_scan_t(xs, br, tgt, seq_s, ljoin, rem, t_acc):
    if ((xs is None) or (rem <= 0) or (not al_truthy(xa_be_a64_peep_td_t_ok_p(head(xs), tgt)))):
        return None
    else:
        t1 = cons(head(xs), t_acc)
        nxt = tail(xs)
        aft = xa_be_a64_peep_td_match_seq(nxt, seq_s)
        if ((not al_eq(aft, sym("no"))) and
            ((pairp(aft) and al_eq(head(head(aft)), sym("b")) and al_equal(nth(1, head(aft)), ljoin)) or
                al_truthy(xa_be_a64_peep_leading_lbl_p(aft, ljoin)))):
            if (not (seq_s is None)):
                return cons(xa_be_a64_peep_invert_br(br, tgt), xa_append_fast(reverse(t1), cons([sym("lbl"), tgt], nxt)))
            elif al_truthy(xa_be_x64_peep_local_lbl_p(ljoin)):
                return cons(xa_be_a64_peep_invert_br(br, ljoin), xa_append_fast(reverse(t1), aft))
            else:
                return None
        else:
            return xa_be_a64_peep_td_scan_t(nxt, br, tgt, seq_s, ljoin, al_wrap((rem - 1)), t1)

# True when `xs` (`seq-s` of a tail-diamond) has no upward-exposed read of AArch64 IP0/IP1 scratch `x16`/`x17`
# (mask `196608`), treating `movk` as read+write so factoring `seq-s` below `(lbl tgt)` never leaves `x16`/`x17` live across a label.
# local
def xa_be_a64_peep_td_s_no_x1617_ue_p(xs, defd):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None)
        u = (ud & 536870911)
        d = (xa_be_a64_peep_gbit(nth(1, ins)) if al_eq(op, sym("movk")) else (ud >> 29))
        if (al_num_eq(ud, 536870911) or (not al_num_eq(((u & (defd ^ 536870911)) & 196608), 0))):
            return None
        else:
            return xa_be_a64_peep_td_s_no_x1617_ue_p(tail(xs), (defd | d))

# Hoist an identical-tail branch diamond (`br L_mid; S; b L_j; L_mid: T; S; (b|lbl) L_j`) into
# `(inv br) L_mid; T; L_mid: S; (b|lbl) L_j`, eliminating duplicate edge copies and an unconditional branch.
def xa_be_a64_peep_fold_tail_diamond(br, r1, tgt, ref_m, back_m):
    if ((ref_m is None) or
        (not al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) or
        (not al_equal(ref_m.get(tgt), 1)) or
        (tgt in back_m) or
        (xa_be_a64_peep_invert_br(br, tgt) is None)):
        return None
    else:
        sp = xa_be_a64_peep_td_take_s(r1, tgt, 4, None)
        if ((sp is None) or (not al_truthy(xa_be_a64_peep_td_s_no_x1617_ue_p(nth(0, sp), 0)))):
            return None
        else:
            return xa_be_a64_peep_td_scan_t(nth(2, sp), br, tgt, nth(0, sp), nth(1, sp), 6, None)

# True when `op` is a vector/word reg-indexed load/store safe for `(idx, 11)` payload-offset sharing (excludes byte `xstr` loads).
# local
def xa_be_a64_post_idx11_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rq")):
        return True
    else:
        return None

# True when `(add-i 16 base 11); (op rt 16 idx 0)` is an unscaled vector-payload indexed access with non-`x16` base/idx/dest.
# local
def xa_be_a64_post_idx11_pair_p(i0, i1):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_bool((not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("str-rw")) else None))(head(i1))))) or
                                        al_bool((not al_equal(nth(1, i1), 16)))
                                    )
                                    if al_truthy((
                                        lambda idx:
                                            (al_bool((idx >= 0)) and (al_bool((idx <= 28)) and al_bool((not al_num_eq(idx, 16)))))
                                    )(nth(3, i1)))
                                    else None
                                )
                                if al_equal(nth(4, i1), 0)
                                else None
                            )
                            if al_equal(nth(2, i1), 16)
                            else None
                        )
                        if al_truthy(xa_be_a64_post_idx11_op_p(head(i1)))
                        else None
                    )
                    if al_truthy((
                        lambda b:
                            (al_bool((b >= 0)) and (al_bool((b <= 28)) and al_bool((not al_num_eq(b, 16)))))
                    )(nth(2, i0)))
                    else None
                )
                if al_equal(nth(3, i0), 11)
                else None
            )
            if al_equal(nth(1, i0), 16)
            else None
        )
        if al_eq(head(i0), sym("add-i"))
        else None
    )

# Collect a straight-line run of instructions sharing `(add-i 16 idx 11)` across `>= 2` `(add-i 16 base 11); (op rt 16 idx 0)` pairs.
# Returns `(list cnt rev-out tail)` where `rev-out` holds rewritten instructions (after the leading `(add-i 16 idx 11)`).
# local
def xa_be_a64_post_idx11_run(xs, idx, cnt, rev_out):
    if (xs is None):
        return [cnt, rev_out, None]
    elif (pairp(tail(xs)) and
        al_truthy(xa_be_a64_post_idx11_pair_p(head(xs), head(tail(xs)))) and
        al_equal(nth(3, head(tail(xs))), idx)):
        i0 = head(xs)
        i1 = head(tail(xs))
        ni1 = [head(i1), nth(1, i1), nth(2, i0), 16, 0]
        tail_2 = tail(tail(xs))
        kills_idx = (
            al_equal(nth(1, i1), idx)
            if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) else None))(head(i1)))
            else None
        )
        if al_truthy(kills_idx):
            return [al_wrap((cnt + 1)), cons(ni1, rev_out), tail_2]
        else:
            return xa_be_a64_post_idx11_run(tail_2, idx, al_wrap((cnt + 1)), cons(ni1, rev_out))
    else:
        ins = head(xs)
        op = head(ins)
        ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None)
        u = (ud & 536870911)
        d = (xa_be_a64_peep_gbit(nth(1, ins)) if al_eq(op, sym("movk")) else (ud >> 29))
        if (al_eq(op, sym("lbl")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("brk")) or
            al_eq(op, sym("svc")) or
            (not al_num_eq(((u | d) & 65536), 0)) or
            (not al_num_eq((d & xa_be_a64_peep_gbit(idx)), 0))):
            return [cnt, rev_out, xs]
        else:
            return xa_be_a64_post_idx11_run(tail(xs), idx, cnt, cons(ins, rev_out))

# Share `(add-i 16 idx 11)` across multi-array indexed vector loads/stores within one basic block `fwd` (live-out `lout`).
def xa_be_a64_post_share_idx11_blk(fwd, lout, acc, chg):
    if (fwd is None):
        return cons(chg, reverse(acc))
    elif (pairp(tail(fwd)) and al_truthy(xa_be_a64_post_idx11_pair_p(head(fwd), head(tail(fwd))))):
        idx = nth(3, head(tail(fwd)))
        run = xa_be_a64_post_idx11_run(fwd, idx, 0, None)
        cnt = nth(0, run)
        rev_out = nth(1, run)
        tail_2 = nth(2, run)
        if ((cnt >= 2) and al_truthy(xa_be_a64_post_x16_dead_blk_p(tail_2, lout))):
            return xa_be_a64_post_share_idx11_blk(tail_2, lout, xa_append_fast(rev_out, cons([sym("add-i"), 16, idx, 11], acc)), True)
        else:
            return xa_be_a64_post_share_idx11_blk(tail(fwd), lout, cons(head(fwd), acc), chg)
    else:
        return xa_be_a64_post_share_idx11_blk(tail(fwd), lout, cons(head(fwd), acc), chg)

# True when `mid` is flag-neutral, straight-line, and neither reads nor writes GPR bit `rbit` (and never writes `extra-wbit`).
# local
def xa_be_a64_post_cset_mid_ok_p(mid, rbit, extra_wbit):
    op = head(mid)
    if (al_truthy(xa_be_a64_peep_flag_sink_p(op)) or
        al_truthy(xa_be_a64_peep_flag_reader_p(op)) or
        al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) or al_equal(__xar_k, sym("svc")) or al_equal(__xar_k, sym("hvc")) or al_equal(__xar_k, sym("smc")) or al_equal(__xar_k, sym("adcs")) or al_equal(__xar_k, sym("adc")) or al_equal(__xar_k, sym("msr-sysreg")) else None))(op))):
        return None
    else:
        ud = xa_be_a64_peep_live_ud(mid, 477630463, 477626369, None)
        u = (ud & 536870911)
        d = (ud >> 29)
        return (
            al_bool(al_num_eq(((u | d) & rbit), 0)) and
            (al_bool(al_num_eq(extra_wbit, 0)) or al_bool(al_num_eq((d & extra_wbit), 0)))
        )

# Scan backward up to `fuel` neutral instructions in `rev-tail` for `(cset r cc)` or 1-bit `(and-bm r rn immr 0)`.
# Returns `(cons new-br-op remaining-rev-without-def)` or nil.
# local
def xa_be_a64_post_find_cset_def(rev_tail, bop, r, rbit, tgt, fuel, mids_fwd):
    if ((rev_tail is None) or (fuel < 0)):
        return None
    else:
        ins = head(rev_tail)
        op = head(ins)
        if (al_eq(op, sym("cset")) and al_equal(nth(1, ins), r) and (xa_be_a64_cc_code(nth(2, ins)) < 14)):
            cc = (xa_be_a64_invert_cc(nth(2, ins)) if al_eq(bop, sym("cbz")) else nth(2, ins))
            return cons([sym("bcond"), cc, tgt], xa_rev_prepend(mids_fwd, tail(rev_tail)))
        elif (al_eq(op, sym("and-bm")) and
            al_equal(nth(1, ins), r) and
            al_equal(nth(4, ins), 0) and
            (nth(2, ins) < 31) and
            ((mids_fwd is None) or
                ((nth(2, ins) >= 0) and
                    (nth(2, ins) <= 28) and
                    al_truthy(xa_be_a64_post_mids_no_write_p(mids_fwd, xa_be_a64_peep_gbit(nth(2, ins))))))):
            bit = (al_wrap((64 - nth(3, ins))) & 63)
            return cons(
                [(sym("tbz") if al_eq(bop, sym("cbz")) else sym("tbnz")), nth(2, ins), bit, tgt],
                xa_rev_prepend(mids_fwd, tail(rev_tail))
            )
        elif ((fuel > 0) and al_truthy(xa_be_a64_post_cset_mid_ok_p(ins, rbit, 0))):
            return xa_be_a64_post_find_cset_def(tail(rev_tail), bop, r, rbit, tgt, al_wrap((fuel - 1)), cons(ins, mids_fwd))
        else:
            return None

# True when no instruction in `mids` writes any GPR in bitmask `wbit`.
# local
def xa_be_a64_post_mids_no_write_p(mids, wbit):
    if ((mids is None) or al_num_eq(wbit, 0)):
        return True
    elif al_truthy((
        lambda m:
            (
                lambda ud:
                    (
                        lambda d:
                            al_bool((not al_num_eq((d & wbit), 0)))
                    )((xa_be_a64_peep_gbit(nth(1, m)) if al_eq(head(m), sym("movk")) else (536870911 if al_num_eq(ud, 536870911) else (ud >> 29))))
            )(xa_be_a64_peep_live_ud(m, 477630463, 477626369, None))
    )(head(mids))):
        return None
    else:
        return xa_be_a64_post_mids_no_write_p(tail(mids), wbit)

# True when NZCV flags are proven dead entering the fallthrough block `next-fwd` (`nil` = end of function).
# local
def xa_be_a64_post_flags_dead_ft_p(next_fwd, flag_m):
    if (next_fwd is None):
        return True
    elif al_eq(head(head(next_fwd)), sym("lbl")):
        l = nth(1, head(next_fwd))
        return (
            True
            if ((not (flag_m is None)) and (l in flag_m))
            else xa_be_a64_peep_flags_dead_blk_p(xa_be_a64_peep_first_nonlbl_tail(next_fwd), flag_m, 16)
        )
    else:
        return xa_be_a64_peep_flags_dead_blk_p(next_fwd, flag_m, 16)

# Advance 29-bit `b1` (`{0, 1}` boolean) GPR bitmask across one AArch64 IR instruction `ins`.
# local
def xa_be_a64_post_b1_step(ins, b1m):
    op = head(ins)
    ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None)
    d = (xa_be_a64_peep_gbit(nth(1, ins)) if al_eq(op, sym("movk")) else (((ud >> 29) | 262144) if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))) else (536870911 if al_num_eq(ud, 536870911) else (ud >> 29))))
    b1a = (b1m & (536870911 ^ d))
    if (al_eq(op, sym("cset")) and (nth(1, ins) < 29)):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif (al_eq(op, sym("movz")) and
        (nth(1, ins) < 29) and
        al_num_eq(nth(3, ins), 0) and
        (nth(2, ins) >= 0) and
        (nth(2, ins) <= 1)):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif (al_eq(op, sym("and-bm")) and
        (nth(1, ins) < 29) and
        al_num_eq(nth(3, ins), 0) and
        al_num_eq(nth(4, ins), 0)):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif (al_eq(op, sym("eor-bm")) and
        (nth(1, ins) < 29) and
        al_num_eq(nth(3, ins), 0) and
        al_num_eq(nth(4, ins), 0) and
        (nth(2, ins) < 29) and
        (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(2, ins))), 0))):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif (al_eq(op, sym("mov-rr")) and
        (nth(1, ins) < 29) and
        (nth(2, ins) < 29) and
        (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(2, ins))), 0))):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif (al_eq(op, sym("and-r")) and
        (nth(1, ins) < 29) and
        (((nth(2, ins) < 29) and (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(2, ins))), 0))) or
            ((nth(3, ins) < 29) and (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(3, ins))), 0))))):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif ((al_eq(op, sym("orr-r")) or al_eq(op, sym("eor-r"))) and
        (nth(1, ins) < 29) and
        (nth(2, ins) < 29) and
        (nth(3, ins) < 29) and
        (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(2, ins))), 0)) and
        (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(3, ins))), 0))):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif (al_eq(op, sym("csel")) and
        (nth(1, ins) < 29) and
        (al_num_eq(nth(2, ins), 31) or
            ((nth(2, ins) < 29) and (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(2, ins))), 0)))) and
        (al_num_eq(nth(3, ins), 31) or
            ((nth(3, ins) < 29) and (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(3, ins))), 0))))):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    elif (al_eq(op, sym("csinc")) and
        (nth(1, ins) < 29) and
        al_num_eq(nth(3, ins), 31) and
        (al_num_eq(nth(2, ins), 31) or
            ((nth(2, ins) < 29) and (not al_num_eq((b1m & xa_be_a64_peep_gbit(nth(2, ins))), 0))))):
        return (b1a | xa_be_a64_peep_gbit(nth(1, ins)))
    else:
        return b1a

# Track `b1` (`{0, 1}`) GPR bitmask forward over `n` instructions of `fwd`.
# local
def xa_be_a64_post_b1_mask(fwd, n, b1m):
    if ((fwd is None) or (n <= 0)):
        return b1m
    else:
        return xa_be_a64_post_b1_mask(tail(fwd), al_wrap((n - 1)), xa_be_a64_post_b1_step(head(fwd), b1m))

# Meet outgoing `b1` mask `out` into successor block `sid` of map `bm` (first visit sets `out`, else bitwise AND).
# local
def xa_be_a64_post_b1_meet(bm, sid, out, chg):
    if ((sid is None) or (sid < 0)):
        return cons(chg, bm)
    else:
        prev = bm.get(sid)
        if (prev is None):
            return cons(True, map_put(bm, sid, out))
        elif al_num_eq((prev & out), prev):
            return cons(chg, bm)
        else:
            return cons(True, map_put(bm, sid, (prev & out)))

# Meet `out` into all local branch targets `tgts` via `lbl-m`.
# local
def xa_be_a64_post_b1_meet_tgts(tgts, lbl_m, out, bm, chg):
    if (tgts is None):
        return cons(chg, bm)
    else:
        sid = lbl_m.get(head(tgts))
        r = xa_be_a64_post_b1_meet(bm, sid, out, chg)
        return xa_be_a64_post_b1_meet_tgts(tail(tgts), lbl_m, out, tail(r), head(r))

# One forward sweep of cross-block `b1` dataflow across `bvec[i..n)`.
# local
def xa_be_a64_post_b1_sweep(bvec, i, n, lbl_m, bm, chg):
    if (i >= n):
        return cons(chg, bm)
    else:
        cur = bm.get(i)
        if (cur is None):
            return xa_be_a64_post_b1_sweep(bvec, al_wrap((i + 1)), n, lbl_m, bm, chg)
        else:
            blk = al_vec_ref(bvec, i)
            fwd = reverse(nth(1, blk))
            out = xa_be_a64_post_b1_mask(fwd, xa_list_len(fwd), cur)
            r1 = (
                xa_be_a64_post_b1_meet(bm, al_wrap((i + 1)), out, chg)
                if (al_truthy(nth(6, blk)) and (al_wrap((i + 1)) < n))
                else cons(chg, bm)
            )
            r2 = xa_be_a64_post_b1_meet_tgts(nth(4, blk), lbl_m, out, tail(r1), head(r1))
            return xa_be_a64_post_b1_sweep(bvec, al_wrap((i + 1)), n, lbl_m, tail(r2), head(r2))

# Bounded forward fixpoint solving per-block entry `b1` (`{0, 1}`) GPR bitmasks (`bm[0] = 0`);
# fails closed to `nil` (empty masks) if the iteration bound expires before convergence.
def xa_be_a64_post_b1_solve(bvec, lbl_m, bm, rem):
    if (rem <= 0):
        return None
    else:
        r = xa_be_a64_post_b1_sweep(bvec, 0, al_len(bvec), lbl_m, bm, None)
        if al_truthy(head(r)):
            return xa_be_a64_post_b1_solve(bvec, lbl_m, tail(r), al_wrap((rem - 1)))
        else:
            return tail(r)

# Compute forward list of per-instruction `live-after` GPR bitmasks from reversed block instructions `rev-ins` and `lout`.
# local
def xa_be_a64_post_live_after(rev_ins, live, call_use_m, acc):
    if (rev_ins is None):
        return acc
    else:
        ins = head(rev_ins)
        ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, call_use_m)
        u = (ud & 536870911)
        d = (ud >> 29)
        lprev = (u | (live & (536870911 ^ d)))
        return xa_be_a64_post_live_after(tail(rev_ins), lprev, call_use_m, cons(live, acc))

# Try exact-liveness `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`.
# local
def xa_be_a64_post_try_asr63_neg(i0, i1, i2, la2):
    if (not (al_eq(head(i0), sym("sbfm")) and
        al_equal(nth(3, i0), 63) and
        al_equal(nth(4, i0), 63) and
        al_eq(head(i1), sym("eor-r")) and
        al_eq(head(i2), sym("sub-r")))):
        return None
    else:
        d = nth(1, i0)
        s = nth(2, i0)
        xd = nth(1, i1)
        a = nth(2, i1)
        b = nth(3, i1)
        x = (b if (al_equal(a, d) and (not al_equal(b, d))) else (a if (al_equal(b, d) and (not al_equal(a, d))) else -1))
        if ((d >= 0) and
            (d <= 28) and
            (s >= 0) and
            (s <= 28) and
            (xd >= 0) and
            (xd <= 28) and
            (x >= 0) and
            (x <= 28) and
            (not al_num_eq(xd, d)) and
            (not al_num_eq(xd, s)) and
            al_equal(nth(1, i2), xd) and
            al_equal(nth(2, i2), xd) and
            al_equal(nth(3, i2), d) and
            al_num_eq((la2 & xa_be_a64_peep_gbit(d)), 0)):
            return [[sym("eor-r-asr"), xd, x, s, 63], [sym("sub-r-asr"), xd, xd, s, 63]]
        else:
            return None

# Intra-block exact-liveness fold of:
# 1) `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
# 2) `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`;
# 3) `(ubfm/sbfm d s ...); (alu/cmp/tst ...)` -> shifted-reg op when `d` is dead in `live-after`.
# local
def xa_be_a64_post_cset_bitop_loop(fwd, lafts, b1m, acc, chg):
    if (fwd is None):
        return cons(chg, reverse(acc))
    elif (pairp(tail(fwd)) and
        al_eq(head(head(fwd)), sym("cset")) and
        al_truthy((lambda op1: (al_eq(op1, sym("and-r")) or al_eq(op1, sym("orr-r"))))(head(head(tail(fwd)))))):
        i0 = head(fwd)
        i1 = head(tail(fwd))
        d = nth(1, i0)
        cc = nth(2, i0)
        op1 = head(i1)
        xd = nth(1, i1)
        a = nth(2, i1)
        b = nth(3, i1)
        other = (b if (al_equal(a, d) and (not al_equal(b, d))) else (a if (al_equal(b, d) and (not al_equal(a, d))) else -1))
        la1 = head(tail(lafts))
        if ((d >= 0) and
            (d <= 28) and
            (xd >= 0) and
            (xd <= 28) and
            (other >= 0) and
            (other <= 28) and
            (xa_be_a64_cc_code(cc) < 14) and
            (not al_num_eq((b1m & xa_be_a64_peep_gbit(other)), 0)) and
            (al_num_eq(xd, d) or al_num_eq((la1 & xa_be_a64_peep_gbit(d)), 0))):
            ni = (
                [sym("csel"), xd, other, 31, cc]
                if al_eq(op1, sym("and-r"))
                else [sym("csinc"), xd, other, 31, xa_be_a64_invert_cc(cc)]
            )
            b1n = xa_be_a64_post_b1_step(ni, b1m)
            return xa_be_a64_post_cset_bitop_loop(tail(tail(fwd)), tail(tail(lafts)), b1n, cons(ni, acc), True)
        else:
            return xa_be_a64_post_cset_bitop_loop(tail(fwd), tail(lafts), xa_be_a64_post_b1_step(i0, b1m), cons(i0, acc), chg)
    elif (pairp(tail(fwd)) and
        pairp(tail(tail(fwd))) and
        al_eq(head(head(fwd)), sym("sbfm")) and
        al_truthy((
            lambda an:
                al_bool((not (an is None)))
        )(xa_be_a64_post_try_asr63_neg(head(fwd), head(tail(fwd)), head(tail(tail(fwd))), head(tail(tail(lafts))))))):
        an = xa_be_a64_post_try_asr63_neg(head(fwd), head(tail(fwd)), head(tail(tail(fwd))), head(tail(tail(lafts))))
        b1a = xa_be_a64_post_b1_step(nth(0, an), b1m)
        b1b = xa_be_a64_post_b1_step(nth(1, an), b1a)
        return xa_be_a64_post_cset_bitop_loop(tail(tail(tail(fwd))), tail(tail(tail(lafts))), b1b, cons(nth(1, an), cons(nth(0, an), acc)), True)
    elif (pairp(tail(fwd)) and
        (al_eq(head(head(fwd)), sym("ubfm")) or al_eq(head(head(fwd)), sym("sbfm"))) and
        (nth(1, head(fwd)) >= 0) and
        (nth(1, head(fwd)) <= 28) and
        al_truthy((
            lambda d:
                (
                    lambda la1:
                        (
                            lambda dead_p:
                                al_bool((not (xa_be_a64_peep_fold_shift_alu_core(head(fwd), head(tail(fwd)), dead_p) is None)))
                        )(al_bool(al_num_eq((la1 & xa_be_a64_peep_gbit(d)), 0)))
                )(head(tail(lafts)))
        )(nth(1, head(fwd))))):
        d = nth(1, head(fwd))
        dead_p = al_bool(al_num_eq((head(tail(lafts)) & xa_be_a64_peep_gbit(d)), 0))
        ni = xa_be_a64_peep_fold_shift_alu_core(head(fwd), head(tail(fwd)), dead_p)
        return xa_be_a64_post_cset_bitop_loop(tail(tail(fwd)), tail(tail(lafts)), xa_be_a64_post_b1_step(ni, b1m), cons(ni, acc), True)
    else:
        return xa_be_a64_post_cset_bitop_loop(tail(fwd), tail(lafts), xa_be_a64_post_b1_step(head(fwd), b1m), cons(head(fwd), acc), chg)

# Rewrite one basic block's `cset` idioms using exact CFG liveness `lout` and cross-block `b1-in`:
# 1) intra-block `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
# 2) tail `(cset r cc)` / 1-bit `(and-bm r ...)` + 0..4 neutral insns + `(cbz/cbnz r tgt)` -> `bcond`/`tbz`/`tbnz`;
# 3) tail `(cset d cc); (tst-r other d); (bcond eq/ne tgt)` -> `(ccmp-i other 0 4 cc); (bcond eq/ne tgt)`.
def xa_be_a64_post_rw_blk_tail_ex(rev_ins, lout, b1_in, next_fwd, flag_m, call_use_m):
    if (not (pairp(rev_ins) and pairp(tail(rev_ins)))):
        return cons(None, rev_ins)
    else:
        fwd0 = reverse(rev_ins)
        lafts = xa_be_a64_post_live_after(rev_ins, lout, call_use_m, None)
        cr = xa_be_a64_post_cset_bitop_loop(fwd0, lafts, b1_in, None, None)
        chg0 = head(cr)
        rev1 = (reverse(tail(cr)) if al_truthy(chg0) else rev_ins)
        br = head(rev1)
        bop = head(br)
        if (not pairp(tail(rev1))):
            return cons(chg0, rev1)
        elif (al_eq(bop, sym("cbz")) or al_eq(bop, sym("cbnz"))):
            r = nth(1, br)
            tgt = nth(2, br)
            rbit = xa_be_a64_peep_gbit(r)
            if ((r >= 0) and (r <= 28) and al_num_eq((lout & rbit), 0)):
                hit = xa_be_a64_post_find_cset_def(tail(rev1), bop, r, rbit, tgt, 4, None)
                if (hit is None):
                    return cons(chg0, rev1)
                else:
                    return cons(True, cons(head(hit), tail(hit)))
            else:
                return cons(chg0, rev1)
        elif (al_eq(bop, sym("bcond")) and
            (al_equal(nth(1, br), "eq") or al_equal(nth(1, br), "e") or al_equal(nth(1, br), "ne")) and
            (not (flag_m is None)) and
            pairp(tail(tail(rev1))) and
            al_eq(head(head(tail(rev1))), sym("tst-r")) and
            al_eq(head(head(tail(tail(rev1)))), sym("cset"))):
            tst = head(tail(rev1))
            cs = head(tail(tail(rev1)))
            d = nth(1, cs)
            cc = nth(2, cs)
            a = nth(1, tst)
            b = nth(2, tst)
            other = (b if (al_equal(a, d) and (not al_equal(b, d))) else (a if (al_equal(b, d) and (not al_equal(a, d))) else -1))
            tgt = nth(2, br)
            if ((d >= 0) and
                (d <= 28) and
                (other >= 0) and
                (other <= 28) and
                (xa_be_a64_cc_code(cc) < 14) and
                al_num_eq((lout & xa_be_a64_peep_gbit(d)), 0) and
                ((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) or (tgt in flag_m)) and
                al_truthy(xa_be_a64_post_flags_dead_ft_p(next_fwd, flag_m)) and
                al_truthy((
                    lambda fwd1:
                        (
                            lambda b1m:
                                al_bool((not al_num_eq((b1m & xa_be_a64_peep_gbit(other)), 0)))
                        )(xa_be_a64_post_b1_mask(fwd1, al_wrap((xa_list_len(fwd1) - 3)), b1_in))
                )((tail(cr) if al_truthy(chg0) else fwd0)))):
                return cons(True, cons(br, cons([sym("ccmp-i"), other, 0, 4, cc], tail(tail(tail(rev1))))))
            else:
                return cons(chg0, rev1)
        else:
            return cons(chg0, rev1)

