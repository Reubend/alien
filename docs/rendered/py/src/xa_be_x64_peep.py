# [Alien pure view (python) | 156 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Lookup integer key `k` in peephole alist `al`, returning its cdr or nil.
def xa_be_x64_peep_al_get(k, al):
    if (al is None):
        return None
    elif al_num_eq(head(head(al)), k):
        return tail(head(al))
    else:
        return xa_be_x64_peep_al_get(k, tail(al))

# Return true if GPR `r` appears as destination or source in register-copy alist `al`.
def xa_be_x64_peep_al_has_copy_p(r, al):
    if (al is None):
        return None
    elif (al_num_eq(head(head(al)), r) or al_num_eq(tail(head(al)), r)):
        return True
    else:
        return xa_be_x64_peep_al_has_copy_p(r, tail(al))

# Tail-recursively remove GPR `r` from copy alist `al`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
def xa_be_x64_peep_al_del_copy_loop(r, al, peer, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        if (al_num_eq(head(p), r) or al_num_eq(tail(p), r)):
            other = (tail(p) if al_num_eq(head(p), r) else head(p))
            if al_num_eq(other, r):
                return xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            elif (peer < 0):
                return xa_be_x64_peep_al_del_copy_loop(r, tail(al), other, acc)
            elif al_num_eq(other, peer):
                return xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, acc)
            else:
                return xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, cons(cons(other, peer), acc))
        else:
            return xa_be_x64_peep_al_del_copy_loop(r, tail(al), peer, cons(p, acc))

# Remove all register-copy cache entries involving GPR `r` (zero-alloc when absent), preserving transitive peer links.
def xa_be_x64_peep_al_del_copy(r, al, acc):
    if ((acc is None) and (not al_truthy(xa_be_x64_peep_al_has_copy_p(r, al)))):
        return al
    else:
        return xa_be_x64_peep_al_del_copy_loop(r, al, -1, acc)

# Return true if GPR `r` appears as result or input in cached `and`-mask alist `al`.
def xa_be_x64_peep_al_has_and_p(r, al):
    if (al is None):
        return None
    elif (al_num_eq(head(head(al)), r) or al_num_eq(head(tail(head(al))), r)):
        return True
    else:
        return xa_be_x64_peep_al_has_and_p(r, tail(al))

# Tail-recursively filter cached `and`-mask facts involving GPR `r`.
def xa_be_x64_peep_al_del_and_loop(r, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        return xa_be_x64_peep_al_del_and_loop(r, tail(al), (acc if (al_num_eq(head(p), r) or al_num_eq(head(tail(p)), r)) else cons(p, acc)))

# Remove all cached `and`-mask facts involving GPR `r` (zero-alloc when absent).
def xa_be_x64_peep_al_del_and(r, al, acc):
    if ((acc is None) and (not al_truthy(xa_be_x64_peep_al_has_and_p(r, al)))):
        return al
    else:
        return xa_be_x64_peep_al_del_and_loop(r, al, acc)

# Return true if any stack-slot cache entry currently maps to GPR `r`.
def xa_be_x64_peep_al_has_slot_reg_p(r, al):
    if (al is None):
        return None
    elif al_num_eq(tail(head(al)), r):
        return True
    else:
        return xa_be_x64_peep_al_has_slot_reg_p(r, tail(al))

# Tail-recursively filter stack-slot cache entries whose cached value resides in GPR `r`.
def xa_be_x64_peep_al_del_slot_reg_loop(r, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        return xa_be_x64_peep_al_del_slot_reg_loop(r, tail(al), (acc if al_num_eq(tail(p), r) else cons(p, acc)))

# Find another live GPR aliased to `r` in copy alist `cm`, or -1.
# local
def xa_be_x64_peep_copy_peer(r, cm):
    if (cm is None):
        return -1
    elif al_num_eq(head(head(cm)), r):
        return tail(head(cm))
    elif al_num_eq(tail(head(cm)), r):
        return head(head(cm))
    else:
        return xa_be_x64_peep_copy_peer(r, tail(cm))

# Rewrite stack-slot entries cached in `r` to peer GPR `p`.
# local
def xa_be_x64_peep_al_xfer_slot_loop(r, p, al, acc):
    if (al is None):
        return acc
    else:
        e = head(al)
        return xa_be_x64_peep_al_xfer_slot_loop(r, p, tail(al), cons((cons(head(e), p) if al_num_eq(tail(e), r) else e), acc))

# Transfer stack-slot entries cached in `r` to a live copy peer in `cm`, else drop them (zero-alloc when absent).
# local
def xa_be_x64_peep_al_xfer_slot_reg(r, cm, sm):
    if ((sm is None) or (not al_truthy(xa_be_x64_peep_al_has_slot_reg_p(r, sm)))):
        return sm
    else:
        p = (-1 if (cm is None) else xa_be_x64_peep_copy_peer(r, cm))
        if ((p >= 0) and (not al_num_eq(p, 4)) and (not al_num_eq(p, 5))):
            return xa_be_x64_peep_al_xfer_slot_loop(r, p, sm, None)
        else:
            return xa_be_x64_peep_al_del_slot_reg_loop(r, sm, None)

# Invalidate stack-slot cache entries whose cached value resides in GPR `r` (zero-alloc when absent).
def xa_be_x64_peep_al_del_slot_reg(r, al, acc):
    if ((acc is None) and (not al_truthy(xa_be_x64_peep_al_has_slot_reg_p(r, al)))):
        return al
    else:
        return xa_be_x64_peep_al_del_slot_reg_loop(r, al, acc)

# Return true if frame offset `off` is present in stack-slot cache `al`.
def xa_be_x64_peep_al_has_slot_off_p(off, al):
    if (al is None):
        return None
    elif al_num_eq(head(head(al)), off):
        return True
    else:
        return xa_be_x64_peep_al_has_slot_off_p(off, tail(al))

# Tail-recursively filter the stack-slot cache entry for frame offset `off`.
def xa_be_x64_peep_al_del_slot_off_loop(off, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        return xa_be_x64_peep_al_del_slot_off_loop(off, tail(al), (acc if al_num_eq(head(p), off) else cons(p, acc)))

# Invalidate the stack-slot cache entry for frame offset `off` (zero-alloc when absent).
def xa_be_x64_peep_al_del_slot_off(off, al, acc):
    if ((acc is None) and (not al_truthy(xa_be_x64_peep_al_has_slot_off_p(off, al)))):
        return al
    else:
        return xa_be_x64_peep_al_del_slot_off_loop(off, al, acc)

# Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
def xa_be_x64_peep_al_del_slot_overlap(off, w, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        k = head(p)
        if ((al_wrap((k + w)) > off) and (k < al_wrap((off + w)))):
            return xa_be_x64_peep_al_del_slot_overlap(off, w, tail(al), acc)
        else:
            return xa_be_x64_peep_al_del_slot_overlap(off, w, tail(al), cons(p, acc))

# Drops leading local labels that no jump references (fallthrough-only block entries) from an IR suffix
# (`ref-m` is the `(referenced-labels . flag-users)` pair of `xa-be-x64-peep-label-info`).
def xa_be_x64_peep_skip_unref_lbls(xs, ref_m):
    if (pairp(xs) and
        al_num_eq(head(head(xs)), 0) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))) and
        (not (nth(1, head(xs)) in head(ref_m)))):
        return xa_be_x64_peep_skip_unref_lbls(tail(xs), ref_m)
    else:
        return xs

# Return true if `lbl` is a function-local label (numeric ID or `.L`-prefixed string).
def xa_be_x64_peep_local_lbl_p(lbl):
    return (
        numberp(lbl) or
        (
            stringp(lbl) and
            (
                al_bool((al_len(lbl) >= 2)) and
                (al_bool(al_num_eq(al_at(lbl, 0), 46)) and al_bool(al_num_eq(al_at(lbl, 1), 76)))
            )
        )
    )

# Record a predecessor fact once. Any disagreement (including an unknown input) is absorbing.
# local
def xa_be_x64_peep_note_pred(m, lbl, fact):
    old = m.get(lbl)
    if al_eq(old, sym("bad")):
        return m
    elif (old is None):
        return map_put(m, lbl, fact)
    elif al_equal(old, fact):
        return m
    else:
        return map_put(m, lbl, sym("bad"))

# A single predecessor can supply either a slot store or a register copy, never both.
# local
def xa_be_x64_peep_pred_fact(ins):
    if (ins is None):
        return sym("bad")
    elif (al_num_eq(head(ins), 3) and
        al_num_eq(head(tail(ins)), 5) and
        (nth(2, ins) < 0) and
        (not al_num_eq(nth(3, ins), 5))):
        return cons(sym("slot"), cons(nth(2, ins), nth(3, ins)))
    elif al_num_eq(head(ins), 1):
        d = head(tail(ins))
        src = nth(2, ins)
        if (al_num_eq(d, src) or
            al_num_eq(d, 4) or
            al_num_eq(d, 5) or
            al_num_eq(src, 4) or
            al_num_eq(src, 5)):
            return sym("bad")
        else:
            return cons(sym("copy"), cons(d, src))
    else:
        return sym("bad")

# Collect refs, flags, back edges, and a uniform predecessor fact for each local target.
# A target with mixed or unknown inputs gets no fact, just as with separate store/copy tables.
# The labels already passed live in a bit table over the span of the fixnum labels `xs` defines when `seen` starts
# empty and the span is at most 65536 (`xa-be-x64-peep-label-info-bs`), else in the `seen` map.
def xa_be_x64_peep_label_info_r2(xs, ref_m, flag_m, seen, back_m, pred_m, prev_ins):
    rg = (xa_be_x64_peep_def_lbl_span(xs, 0, 0, None) if al_num_eq(al_len(seen), 0) else None)
    res = (
        xa_be_x64_peep_label_info_m(xs, ref_m, flag_m, seen, back_m, pred_m, prev_ins)
        if ((rg is None) or (al_wrap((tail(rg) - head(rg))) > 65535))
        else xa_be_x64_peep_label_info_bs(xs, ref_m, flag_m, ([0] * (al_wrap((al_wrap((tail(rg) - head(rg))) + 1)))), head(rg), tail(rg), seen, back_m, pred_m, prev_ins)
    )
    return [nth(0, res), nth(1, res), nth(2, res), xa_be_x64_peep_cold_clobs(xs, ref_m, nth(3, res))]

# `(lo . hi)` of the fixnum labels that label instructions of `xs` define, or nil when there are none.
def xa_be_x64_peep_def_lbl_span(xs, lo, hi, found):
    if (xs is None):
        if al_truthy(found):
            return cons(lo, hi)
        else:
            return None
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 0) and numberp(head(tail(ins)))):
            l = head(tail(ins))
            if al_truthy(found):
                return xa_be_x64_peep_def_lbl_span(tail(xs), (l if (l < lo) else lo), (l if (l > hi) else hi), True)
            else:
                return xa_be_x64_peep_def_lbl_span(tail(xs), l, l, True)
        else:
            return xa_be_x64_peep_def_lbl_span(tail(xs), lo, hi, found)

# xa-be-x64-peep-label-info-m with the passed fixnum labels `lo..hi` marked in slot `l - lo` of `sb`, filled in place
# (other labels go to the `seen` map).
# local
# !unique: sb: !i64-vec
def xa_be_x64_peep_label_info_bs(xs, ref_m, flag_m, sb: list[int], lo: int, hi: int, seen, back_m, pred_m, prev_ins):
    if (xs is None):
        return [ref_m, flag_m, back_m, pred_m]
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            l = head(tail(ins))
            in_p = (numberp(l) and (al_bool((l >= lo)) and al_bool((l <= hi))))
            return xa_be_x64_peep_label_info_bs(rest, ref_m, (
                map_put(flag_m, l, True)
                if al_truthy(xa_be_x64_peep_flags_dead_next_p(rest, None, 8))
                else flag_m
            ), (i64_vec_set(sb, al_wrap((l - lo)), 1) if al_truthy(in_p) else sb), lo, hi, (seen if al_truthy(in_p) else map_put(seen, l, True)), back_m, pred_m, None)
        elif al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191):
            return xa_be_x64_peep_label_info_bs(rest, ref_m, flag_m, sb, lo, hi, seen, back_m, pred_m, prev_ins)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            jcc = al_bool((op <= 6))
            l = (nth(2, ins) if al_truthy(jcc) else head(tail(ins)))
            pred1 = (
                xa_be_x64_peep_note_pred(pred_m, l, (sym("bad") if al_truthy(jcc) else xa_be_x64_peep_pred_fact(prev_ins)))
                if al_truthy(xa_be_x64_peep_local_lbl_p(l))
                else pred_m
            )
            seen_p = (
                al_bool(al_num_eq(al_vec_ref(sb, al_wrap((l - lo))), 1))
                if (numberp(l) and (l >= lo) and (l <= hi))
                else al_bool((l in seen))
            )
            return xa_be_x64_peep_label_info_bs(rest, (ref_m if (l in ref_m) else map_put(ref_m, l, True)), flag_m, sb, lo, hi, seen, (map_put(back_m, l, True) if al_truthy(seen_p) else back_m), pred1, None)
        elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
            l = (nth(2, ins) if (op <= 16) else head(tail(ins)))
            pred1 = (
                xa_be_x64_peep_note_pred(pred_m, l, sym("bad"))
                if al_truthy(xa_be_x64_peep_local_lbl_p(l))
                else pred_m
            )
            return xa_be_x64_peep_label_info_bs(rest, (ref_m if (l in ref_m) else map_put(ref_m, l, True)), flag_m, sb, lo, hi, seen, map_put(back_m, l, True), pred1, None)
        else:
            return xa_be_x64_peep_label_info_bs(rest, ref_m, flag_m, sb, lo, hi, seen, back_m, pred_m, ins)

# xa-be-x64-peep-label-info-r2 with every passed label in the `seen` map.
# local
def xa_be_x64_peep_label_info_m(xs, ref_m, flag_m, seen, back_m, pred_m, prev_ins):
    if (xs is None):
        return [ref_m, flag_m, back_m, pred_m]
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            l = head(tail(ins))
            return xa_be_x64_peep_label_info_m(rest, ref_m, (
                map_put(flag_m, l, True)
                if al_truthy(xa_be_x64_peep_flags_dead_next_p(rest, None, 8))
                else flag_m
            ), map_put(seen, l, True), back_m, pred_m, None)
        elif al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191):
            return xa_be_x64_peep_label_info_m(rest, ref_m, flag_m, seen, back_m, pred_m, prev_ins)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            jcc = al_bool((op <= 6))
            l = (nth(2, ins) if al_truthy(jcc) else head(tail(ins)))
            pred1 = (
                xa_be_x64_peep_note_pred(pred_m, l, (sym("bad") if al_truthy(jcc) else xa_be_x64_peep_pred_fact(prev_ins)))
                if al_truthy(xa_be_x64_peep_local_lbl_p(l))
                else pred_m
            )
            return xa_be_x64_peep_label_info_m(rest, (ref_m if (l in ref_m) else map_put(ref_m, l, True)), flag_m, seen, (map_put(back_m, l, True) if (l in seen) else back_m), pred1, None)
        elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
            l = (nth(2, ins) if (op <= 16) else head(tail(ins)))
            pred1 = (
                xa_be_x64_peep_note_pred(pred_m, l, sym("bad"))
                if al_truthy(xa_be_x64_peep_local_lbl_p(l))
                else pred_m
            )
            return xa_be_x64_peep_label_info_m(rest, (ref_m if (l in ref_m) else map_put(ref_m, l, True)), flag_m, seen, map_put(back_m, l, True), pred1, None)
        else:
            return xa_be_x64_peep_label_info_m(rest, ref_m, flag_m, seen, back_m, pred_m, ins)

# Single-pass IR label scan collecting referenced labels, flag-discarding label entries, and backward/indirect
# targets (`back-m`), returning `(list ref-m flag-m back-m)` so forward-only labels can safely intersect `copy-m`.
def xa_be_x64_peep_label_info_ex(xs, ref_m, flag_m, seen, back_m):
    r = xa_be_x64_peep_label_info_r2(xs, ref_m, flag_m, seen, back_m, {}, None)
    return [nth(0, r), nth(1, r), nth(2, r)]

# Collect referenced labels and independently prove which label entries discard incoming flags.
def xa_be_x64_peep_label_info(xs, ref_m, flag_m):
    r = xa_be_x64_peep_label_info_ex(xs, ref_m, flag_m, {}, {})
    return cons(nth(0, r), nth(1, r))

# Follow copy-m chains (max 4 hops) to find the canonical GPR holding the same value as r.
def xa_be_x64_peep_copy_root(r, copy_m, fuel):
    if ((copy_m is None) or (fuel <= 0)):
        return r
    else:
        hit = xa_be_x64_peep_al_get(r, copy_m)
        if (hit is None):
            return r
        else:
            return xa_be_x64_peep_copy_root(hit, copy_m, al_wrap((fuel - 1)))

# Substitute READ-ONLY GPR source operands of `ins` using `copy-m` so redundant copies become dead.
# Never substitutes into destination/RMW operands, never places rsp/r12 in a SIB index, never substitutes rbp
# (copy-m excludes rsp/rbp), and never rewrites `mov-ripr` to source r11 (far JIT invariant).
def xa_be_x64_peep_subst_ins(ins, copy_m):
    if (copy_m is None):
        return ins
    else:
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 1):
            d = nth(1, ins)
            s = nth(2, ins)
            s1 = xa_be_x64_peep_copy_root(s, copy_m, 4)
            if al_num_eq(s1, s):
                return ins
            else:
                return [1, d, s1]
        elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
            r = nth(1, ins)
            r1 = xa_be_x64_peep_copy_root(r, copy_m, 4)
            if al_num_eq(r1, r):
                return ins
            else:
                return [op, r1, nth(2, ins)]
        elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
            a = nth(1, ins)
            b = nth(2, ins)
            a1 = xa_be_x64_peep_copy_root(a, copy_m, 4)
            b1 = xa_be_x64_peep_copy_root(b, copy_m, 4)
            if (al_num_eq(a1, a) and al_num_eq(b1, b)):
                return ins
            else:
                return [op, a1, b1]
        elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
            b = nth(2, ins)
            b1 = (5 if al_num_eq(b, 5) else xa_be_x64_peep_copy_root(b, copy_m, 4))
            if al_num_eq(b1, b):
                return ins
            else:
                return [op, nth(1, ins), b1, nth(3, ins)]
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
            b = nth(1, ins)
            v = nth(3, ins)
            b1 = (5 if al_num_eq(b, 5) else xa_be_x64_peep_copy_root(b, copy_m, 4))
            v1 = xa_be_x64_peep_copy_root(v, copy_m, 4)
            if (al_num_eq(b1, b) and al_num_eq(v1, v)):
                return ins
            else:
                return [op, b1, nth(2, ins), v1]
        elif al_equal(__xar_case_k, 148):
            b = nth(2, ins)
            idx = nth(3, ins)
            b1 = (5 if al_num_eq(b, 5) else xa_be_x64_peep_copy_root(b, copy_m, 4))
            i0 = xa_be_x64_peep_copy_root(idx, copy_m, 4)
            i1 = (idx if al_num_eq((i0 & 7), 4) else i0)
            if (al_num_eq(b1, b) and al_num_eq(i1, idx)):
                return ins
            else:
                return [148, nth(1, ins), b1, i1, nth(4, ins), nth(5, ins)]
        elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            b = nth(2, ins)
            idx = nth(3, ins)
            b1 = (5 if al_num_eq(b, 5) else xa_be_x64_peep_copy_root(b, copy_m, 4))
            i0 = xa_be_x64_peep_copy_root(idx, copy_m, 4)
            i1 = (idx if al_num_eq((i0 & 7), 4) else i0)
            if (al_num_eq(b1, b) and al_num_eq(i1, idx)):
                return ins
            else:
                t4 = tail(tail(tail(tail(ins))))
                if pairp(t4):
                    return [op, nth(1, ins), b1, i1, head(t4)]
                else:
                    return [op, nth(1, ins), b1, i1]
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 248):
            b = nth(1, ins)
            idx = nth(2, ins)
            v = nth(3, ins)
            b1 = (5 if al_num_eq(b, 5) else xa_be_x64_peep_copy_root(b, copy_m, 4))
            i0 = xa_be_x64_peep_copy_root(idx, copy_m, 4)
            i1 = (idx if al_num_eq((i0 & 7), 4) else i0)
            v1 = xa_be_x64_peep_copy_root(v, copy_m, 4)
            if (al_num_eq(b1, b) and al_num_eq(i1, idx) and al_num_eq(v1, v)):
                return ins
            else:
                t4 = tail(tail(tail(tail(ins))))
                if pairp(t4):
                    return [op, b1, i1, v1, head(t4)]
                else:
                    return [op, b1, i1, v1]
        elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 139):
            d = nth(1, ins)
            s = nth(2, ins)
            if (al_num_eq(op, 27) and al_num_eq(d, s)):
                return ins
            else:
                s1 = xa_be_x64_peep_copy_root(s, copy_m, 4)
                if al_num_eq(s1, s):
                    return ins
                else:
                    return [op, d, s1]
        elif al_equal(__xar_case_k, 77):
            s = nth(2, ins)
            s1 = xa_be_x64_peep_copy_root(s, copy_m, 4)
            if al_num_eq(s1, s):
                return ins
            else:
                return [77, nth(1, ins), s1, nth(3, ins)]
        elif al_equal(__xar_case_k, 76):
            s = nth(3, ins)
            s1 = xa_be_x64_peep_copy_root(s, copy_m, 4)
            if al_num_eq(s1, s):
                return ins
            else:
                return [76, nth(1, ins), nth(2, ins), s1]
        elif al_equal(__xar_case_k, 145):
            s = nth(3, ins)
            s1 = xa_be_x64_peep_copy_root(s, copy_m, 4)
            if al_num_eq(s1, s):
                return ins
            else:
                return [145, nth(1, ins), nth(2, ins), s1]
        elif al_equal(__xar_case_k, 71):
            v = nth(2, ins)
            v1 = xa_be_x64_peep_copy_root(v, copy_m, 4)
            if al_num_eq(v1, v):
                return ins
            else:
                return [71, nth(1, ins), v1]
        elif al_equal(__xar_case_k, 17):
            v = nth(2, ins)
            v0 = xa_be_x64_peep_copy_root(v, copy_m, 4)
            v1 = (v if al_num_eq(v0, 11) else v0)
            if al_num_eq(v1, v):
                return ins
            else:
                return [17, nth(1, ins), v1]
        else:
            return ins

# Preserve a non-nested base flag fact (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`) across a flag-free def of GPR `d`.
def xa_be_x64_peep_base_flags_on_def(lf, d):
    if ((lf is None) or al_eq(head(lf), sym("logic"))):
        return None
    else:
        __xar_case_k = head(lf)
        if al_equal(__xar_case_k, sym("cmp-ri")) or al_equal(__xar_case_k, sym("test-ri")):
            if al_num_eq(nth(1, lf), d):
                return None
            else:
                return lf
        elif al_equal(__xar_case_k, sym("cmp-rr")) or al_equal(__xar_case_k, sym("test-rr")):
            if (al_num_eq(nth(1, lf), d) or al_num_eq(nth(2, lf), d)):
                return None
            else:
                return lf
        else:
            return None

# Preserve non-logic `last-flags` (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`/`setcc`) across flag-free defs that do not
# modify any compared register; `'logic` is invalidated to preserve existing `test`-after-`mov` expectations.
def xa_be_x64_peep_flags_on_def(last_flags, d):
    if ((last_flags is None) or al_eq(head(last_flags), sym("logic"))):
        return None
    elif al_eq(head(last_flags), sym("setcc")):
        b1 = xa_be_x64_peep_base_flags_on_def(nth(1, last_flags), d)
        if al_num_eq(nth(2, last_flags), d):
            return b1
        else:
            return [sym("setcc"), b1, nth(2, last_flags), nth(3, last_flags)]
    else:
        return xa_be_x64_peep_base_flags_on_def(last_flags, d)

# Upsert `(r . v)` into `const-m`, removing any prior binding for `r` (and skipping rsp/rbp).
def xa_be_x64_peep_const_set(r, v, const_m):
    if (al_num_eq(r, 4) or al_num_eq(r, 5)):
        return const_m
    else:
        return cons(cons(r, v), (None if (const_m is None) else xa_be_x64_peep_al_del_const(r, const_m, None)))

# Statically evaluate `(5 cc tgt)` against `last-flags` and `const-m`; returns `'taken`, `'not-taken`, or nil.
def xa_be_x64_peep_static_jcc(cc, last_flags, const_m):
    lf = (None if ((last_flags is None) or (const_m is None)) else (nth(1, last_flags) if al_eq(head(last_flags), sym("setcc")) else last_flags))
    if (lf is None):
        return None
    else:
        tag = head(lf)
        if ((al_eq(tag, sym("test-rr")) and al_num_eq(nth(1, lf), nth(2, lf))) or al_eq(tag, sym("logic"))):
            k = xa_be_x64_peep_al_get((tail(lf) if al_eq(tag, sym("logic")) else nth(1, lf)), const_m)
            k64 = ((k % 18446744073709551616) if numberp(k) else k)
            if (k64 is None):
                return None
            elif al_equal(k64, 0):
                match cc:
                    case "e":
                        return sym("taken")
                    case "ne":
                        return sym("not-taken")
                    case _:
                        return None
            elif (al_eq(k64, sym("nz")) or (numberp(k64) and (not al_equal(k64, 0)))):
                match cc:
                    case "e":
                        return sym("not-taken")
                    case "ne":
                        return sym("taken")
                    case _:
                        return None
            else:
                return None
        elif al_eq(tag, sym("cmp-ri")):
            imm = nth(2, lf)
            k = xa_be_x64_peep_al_get(nth(1, lf), const_m)
            if (al_eq(k, sym("nz")) and al_equal(imm, 0)):
                match cc:
                    case "e":
                        return sym("not-taken")
                    case "ne":
                        return sym("taken")
                    case _:
                        return None
            elif (numberp(k) and al_truthy(xa_be_x64_i32_fits(k)) and al_truthy(xa_be_x64_i32_fits(imm))):
                match cc:
                    case "e":
                        if al_equal(k, imm):
                            return sym("taken")
                        else:
                            return sym("not-taken")
                    case "ne":
                        if al_equal(k, imm):
                            return sym("not-taken")
                        else:
                            return sym("taken")
                    case "l":
                        if (k < imm):
                            return sym("taken")
                        else:
                            return sym("not-taken")
                    case "le":
                        if (k <= imm):
                            return sym("taken")
                        else:
                            return sym("not-taken")
                    case "g":
                        if (k > imm):
                            return sym("taken")
                        else:
                            return sym("not-taken")
                    case "ge":
                        if (k >= imm):
                            return sym("taken")
                        else:
                            return sym("not-taken")
                    case _:
                        return None
            else:
                return None
        else:
            return None

# Refine `const-m` along the taken and fallthrough edges of `(5 cc tgt)` using `last-flags` (`cmp-ri`, `test-rr`,
# `logic`, and `setcc+movzx` boolean flags); returns `(cons taken-const-m fall-const-m)`.
def xa_be_x64_peep_branch_consts(cc, last_flags, const_m):
    if (last_flags is None):
        return cons(const_m, const_m)
    else:
        is_sc = al_eq(head(last_flags), sym("setcc"))
        base_lf = (nth(1, last_flags) if al_truthy(is_sc) else last_flags)
        inv = xa_be_x64_invert_cc(cc)
        tk0 = (
            (
                lambda sr, scc:
                    (xa_be_x64_peep_const_set(sr, 1, const_m) if al_equal(cc, scc) else (xa_be_x64_peep_const_set(sr, 0, const_m) if al_equal(inv, scc) else const_m))
            )(nth(2, last_flags), nth(3, last_flags))
            if al_truthy(is_sc)
            else const_m
        )
        fl0 = (
            (
                lambda sr, scc:
                    (xa_be_x64_peep_const_set(sr, 0, const_m) if al_equal(cc, scc) else (xa_be_x64_peep_const_set(sr, 1, const_m) if al_equal(inv, scc) else const_m))
            )(nth(2, last_flags), nth(3, last_flags))
            if al_truthy(is_sc)
            else const_m
        )
        if (base_lf is None):
            return cons(tk0, fl0)
        else:
            tag = head(base_lf)
            if al_eq(tag, sym("cmp-ri")):
                r = nth(1, base_lf)
                imm = nth(2, base_lf)
                if al_equal(cc, "e"):
                    return cons(
                        xa_be_x64_peep_const_set(r, imm, tk0),
                        (xa_be_x64_peep_const_set(r, sym("nz"), fl0) if al_equal(imm, 0) else fl0)
                    )
                elif al_equal(cc, "ne"):
                    return cons(
                        (xa_be_x64_peep_const_set(r, sym("nz"), tk0) if al_equal(imm, 0) else tk0),
                        xa_be_x64_peep_const_set(r, imm, fl0)
                    )
                else:
                    return cons(tk0, fl0)
            elif ((al_eq(tag, sym("test-rr")) and al_num_eq(nth(1, base_lf), nth(2, base_lf))) or
                al_eq(tag, sym("logic"))):
                r = (tail(base_lf) if al_eq(tag, sym("logic")) else nth(1, base_lf))
                if al_equal(cc, "e"):
                    return cons(xa_be_x64_peep_const_set(r, 0, tk0), xa_be_x64_peep_const_set(r, sym("nz"), fl0))
                elif al_equal(cc, "ne"):
                    return cons(xa_be_x64_peep_const_set(r, sym("nz"), tk0), xa_be_x64_peep_const_set(r, 0, fl0))
                else:
                    return cons(tk0, fl0)
            else:
                return cons(tk0, fl0)

# Drop a dead `cmp`/`test` immediately at the head of reversed `acc` after folding a statically not-taken `jcc`,
# provided RFLAGS is dead in `r1`.
def xa_be_x64_peep_trim_dead_cmp(acc, r1, flag_m):
    if (pairp(acc) and
        al_truthy((
            lambda op0:
                (
                    al_bool(al_num_eq(op0, 10)) or
                    (al_bool(al_num_eq(op0, 13)) or (al_bool(al_num_eq(op0, 22)) or al_bool(al_num_eq(op0, 28))))
                )
        )(head(head(acc)))) and
        al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, flag_m, 12))):
        return tail(acc)
    else:
        return acc

# Skip unreachable straight-line non-label instructions immediately following a statically folded unconditional jump.
def xa_be_x64_peep_skip_dead_to_lbl(xs):
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 0):
        return xs
    else:
        return xa_be_x64_peep_skip_dead_to_lbl(tail(xs))

# Recognize complete arithmetic flag overwrites and AIR ABI calls/returns/indirect tailcalls, which pass no flags.
# Return true if `op` overwrites RFLAGS without reading it (O(1) jump-table dispatch).
def xa_be_x64_peep_flag_sink_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 163):
        return True
    else:
        return None

# Allow straight-line copies and address calculations between a zero and its flag overwrite.
def xa_be_x64_peep_flag_transp_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 145) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 151) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226):
        return True
    else:
        return None

# Look through a bounded run of transparent instructions or to a separately proven jump target or non-local tailcall.
def xa_be_x64_peep_flags_dead_next_p(rest, flag_m, fuel):
    if ((rest is None) or (fuel <= 0)):
        return None
    else:
        ins = head(rest)
        op = head(ins)
        if al_truthy(xa_be_x64_peep_flag_sink_p(op)):
            return al_bool((not al_truthy(xa_peep_nop_p(ins))))
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            tgt = nth(1, ins)
            return (
                al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt)))) or
                (al_bool((not (flag_m is None))) and al_bool((tgt in flag_m)))
            )
        elif al_truthy(xa_be_x64_peep_flag_transp_p(op)):
            return xa_be_x64_peep_flags_dead_next_p(tail(rest), flag_m, al_wrap((fuel - 1)))
        else:
            return None

# Check whether target-lbl appears among consecutive leading labels or align16 NOPs of xs.
def xa_be_x64_peep_leading_lbl_p(xs, target_lbl):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            if al_equal(nth(1, ins), target_lbl):
                return True
            else:
                return xa_be_x64_peep_leading_lbl_p(tail(xs), target_lbl)
        elif (al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_peep_leading_lbl_p(tail(xs), target_lbl)
        else:
            return None

# Strictly check whether ins1 unconditionally overwrites GPR d without reading d.
def xa_be_x64_peep_overwrites_gpr_p(ins1, d):
    op1 = head(ins1)
    if al_num_eq(op1, 1):
        return (al_bool(al_num_eq(nth(1, ins1), d)) and al_bool((not al_num_eq(nth(2, ins1), d))))
    elif al_num_eq(op1, 4):
        return al_bool(al_num_eq(nth(1, ins1), d))
    elif al_num_eq(op1, 2):
        return (al_bool(al_num_eq(nth(1, ins1), d)) and al_bool((not al_num_eq(nth(2, ins1), d))))
    elif al_num_eq(op1, 14):
        return (al_bool(al_num_eq(nth(1, ins1), d)) and al_bool((not al_num_eq(nth(2, ins1), d))))
    elif (al_num_eq(op1, 27) or al_num_eq(op1, 163)):
        return (al_bool(al_num_eq(nth(1, ins1), d)) and al_bool(al_num_eq(nth(2, ins1), d)))
    else:
        return None

# Clean up fallthrough jmp/jcc or jcc-over-jmp at the tail of acc immediately before label lbl.
def xa_be_x64_peep_trim_acc_lbl(acc, lbl):
    if (acc is None):
        return acc
    else:
        p0 = head(acc)
        op0 = head(p0)
        if (al_num_eq(op0, 7) and al_equal(nth(1, p0), lbl)):
            return xa_be_x64_peep_trim_acc_lbl(tail(acc), lbl)
        elif (al_num_eq(op0, 5) and al_equal(nth(2, p0), lbl)):
            return xa_be_x64_peep_trim_acc_lbl(tail(acc), lbl)
        elif (al_num_eq(op0, 7) and
            pairp(tail(acc)) and
            al_num_eq(head(head(tail(acc))), 5) and
            al_equal(nth(2, head(tail(acc))), lbl) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, p0)))):
            return cons([5, xa_be_x64_invert_cc(nth(1, head(tail(acc)))), nth(1, p0)], tail(tail(acc)))
        else:
            return acc

# Return true if `op` defines a single destination GPR in operand slot 1 (O(1) jump-table dispatch).
def xa_be_x64_peep_single_gpr_def_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 261):
        return True
    else:
        return None

# Return true if an x86-64 IR opcode is a bitwise logic op (`and`/`or`/`xor` reg or imm) that sets ZF/SF on its result.
def xa_be_x64_peep_logic_op_p(op):
    return (
        al_bool(al_num_eq(op, 25)) or
        (
            al_bool(al_num_eq(op, 26)) or
            (
                al_bool(al_num_eq(op, 27)) or
                (al_bool(al_num_eq(op, 31)) or (al_bool(al_num_eq(op, 32)) or al_bool(al_num_eq(op, 33))))
            )
        )
    )

# Return true if an x86-64 IR opcode is an `add`/`sub` reg or imm op that sets flags on its result.
def xa_be_x64_peep_addsub_op_p(op):
    return (
        al_bool(al_num_eq(op, 11)) or
        (al_bool(al_num_eq(op, 12)) or (al_bool(al_num_eq(op, 23)) or al_bool(al_num_eq(op, 24))))
    )

# Fold `(14 r base disp)` + load OR scale-0 `lea-sib` consuming `r` and overwriting `r`.
def xa_be_x64_peep_fold_lea_load(ins, ins1):
    r = nth(1, ins)
    base = nth(2, ins)
    disp = nth(3, ins)
    op1 = head(ins1)
    if ((al_num_eq(op1, 40) or
            al_num_eq(op1, 42) or
            al_num_eq(op1, 44) or
            al_num_eq(op1, 187) or
            al_num_eq(op1, 120) or
            al_num_eq(op1, 246) or
            al_num_eq(op1, 247)) and
        al_num_eq(nth(1, ins1), r) and
        al_num_eq(nth(2, ins1), r) and
        (not al_num_eq(nth(3, ins1), r)) and
        al_truthy(xa_be_x64_sib_regs_ok_p(base, nth(3, ins1)))):
        t4 = tail(tail(tail(tail(ins1))))
        disp2 = (head(t4) if pairp(t4) else 0)
        sum_2 = (disp + disp2)
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and (not (al_num_eq(base, 5) and (sum_2 < 0)))):
            if al_num_eq(sum_2, 0):
                return [op1, r, base, nth(3, ins1)]
            else:
                return [op1, r, base, nth(3, ins1), sum_2]
        else:
            return None
    elif ((al_num_eq(op1, 2) or
            al_num_eq(op1, 38) or
            al_num_eq(op1, 135) or
            al_num_eq(op1, 143) or
            al_num_eq(op1, 245) or
            al_num_eq(op1, 261)) and
        al_num_eq(nth(1, ins1), r) and
        al_num_eq(nth(2, ins1), r)):
        sum_2 = (disp + nth(3, ins1))
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and (not (al_num_eq(base, 5) and (sum_2 < 0)))):
            return [op1, r, base, sum_2]
        else:
            return None
    elif (al_num_eq(op1, 148) and al_num_eq(nth(1, ins1), r) and al_num_eq(nth(4, ins1), 0)):
        b2 = nth(2, ins1)
        i2 = nth(3, ins1)
        sum_2 = (disp + nth(5, ins1))
        if (not al_truthy(xa_be_x64_i32_fits(sum_2))):
            return None
        elif (al_num_eq(i2, r) and
            (not al_num_eq(b2, r)) and
            (not al_num_eq((base & 7), 4)) and
            (not ((al_num_eq(b2, 5) or al_num_eq(base, 5)) and (sum_2 < 0)))):
            return [148, r, b2, base, 0, sum_2]
        elif (al_num_eq(b2, r) and
            (not al_num_eq(i2, r)) and
            (not al_num_eq((i2 & 7), 4)) and
            (not ((al_num_eq(base, 5) or al_num_eq(i2, 5)) and (sum_2 < 0)))):
            return [148, r, base, i2, 0, sum_2]
        else:
            return None
    else:
        return None

# Retarget an address calculation copied back to its base when the next instruction kills the temporary.
def xa_be_x64_peep_fold_lea_copy(ins, rest):
    mv = head(rest)
    tmp = nth(1, ins)
    base = nth(2, ins)
    if (al_num_eq(head(mv), 1) and
        al_num_eq(nth(1, mv), base) and
        al_num_eq(nth(2, mv), tmp) and
        (not al_num_eq(base, tmp)) and
        (not (al_num_eq(base, 4) or al_num_eq(base, 5) or al_num_eq(tmp, 4) or al_num_eq(tmp, 5))) and
        pairp(tail(rest))):
        kill = head(tail(rest))
        k_op = head(kill)
        if ((al_num_eq(k_op, 1) or al_num_eq(k_op, 4) or al_num_eq(k_op, 14)) and
            al_num_eq(nth(1, kill), tmp) and
            (al_num_eq(k_op, 4) or (not al_num_eq(nth(2, kill), tmp)))):
            return [14, base, base, nth(3, ins)]
        else:
            return None
    else:
        return None

# Intersect two alists keyed by integer, keeping only exact `(k . v)` pairs equal in both (`copy-m`/`slot-m`/`const-m`).
def xa_be_x64_peep_al_isect(a1, a2, acc):
    if ((a1 is None) or (a2 is None)):
        return acc
    else:
        p = head(a1)
        hit = xa_be_x64_peep_al_get(head(p), a2)
        if ((not (hit is None)) and al_equal(hit, tail(p))):
            return xa_be_x64_peep_al_isect(tail(a1), a2, cons(p, acc))
        else:
            return xa_be_x64_peep_al_isect(tail(a1), a2, acc)

# Intersect two `copy-m` alists, keeping only exact `(dst . src)` register equalities present in both.
def xa_be_x64_peep_copy_isect(cm1, cm2, acc):
    return xa_be_x64_peep_al_isect(cm1, cm2, acc)

# Extract the back-edge map from a bare map/nil or the peephole configuration vector.
def xa_be_x64_peep_cfg_bm(cfg):
    if vecp(cfg):
        return cfg[0]
    else:
        return cfg

# Record `(list copy-m slot-m const-m)` along a forward local edge to `tgt` into `edge-cm` (intersecting on join).
def xa_be_x64_peep_record_edge_ex(tgt, copy_m, slot_m, const_m, back_m, edge_cm):
    bm = xa_be_x64_peep_cfg_bm(back_m)
    if ((bm is None) or (not al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) or (tgt in bm)):
        return edge_cm
    else:
        prev = edge_cm.get(tgt)
        if (prev is None):
            return map_put(edge_cm, tgt, [copy_m, slot_m, const_m])
        elif ((head(prev) is None) and (head(tail(prev)) is None) and (nth(2, prev) is None)):
            return edge_cm
        else:
            return map_put(edge_cm, tgt, [
                xa_be_x64_peep_al_isect(head(prev), copy_m, None),
                xa_be_x64_peep_al_isect(head(tail(prev)), slot_m, None),
                xa_be_x64_peep_al_isect(nth(2, prev), const_m, None)
            ])

# Backwards-compatible forward-edge recorder carrying `copy-m` only.
def xa_be_x64_peep_record_edge(tgt, copy_m, back_m, edge_cm):
    return xa_be_x64_peep_record_edge_ex(tgt, copy_m, None, None, back_m, edge_cm)

# Return true if key `r` is bound in constant-reg alist `al`.
def xa_be_x64_peep_al_has_const_p(r, al):
    if (al is None):
        return None
    elif al_num_eq(head(head(al)), r):
        return True
    else:
        return xa_be_x64_peep_al_has_const_p(r, tail(al))

# Tail-recursively filter constant-reg binding `r` from `const-m`.
def xa_be_x64_peep_al_del_const_loop(r, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        return xa_be_x64_peep_al_del_const_loop(r, tail(al), (acc if al_num_eq(head(p), r) else cons(p, acc)))

# Return a GPR in `const-m` (excluding `rsp`/`rbp`/`forbid`) already holding `imm`, or -1.
# local
def xa_be_x64_peep_find_const_reg(imm, const_m, forbid):
    if (const_m is None):
        return -1
    elif al_truthy((
        lambda r:
            (
                al_bool((r >= 0)) and
                (
                    al_bool((not al_num_eq(r, 4))) and
                    (
                        al_bool((not al_num_eq(r, 5))) and
                        (al_bool((not al_num_eq(r, forbid))) and al_equal(tail(head(const_m)), imm))
                    )
                )
            )
    )(head(head(const_m)))):
        return head(head(const_m))
    else:
        return xa_be_x64_peep_find_const_reg(imm, tail(const_m), forbid)

# Swap condition code `cc` for reversed operand order (`cmp b, a` -> `cmp a, b`), or nil if unswappable.
# local
def xa_be_x64_peep_swap_cc(cc):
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

# Rewrite swapped `(22 a b)` when `last-flags` is `('cmp-rr b a)` and next op is `setcc`/`jcc` with dead post-flags; else nil.
# local
def xa_be_x64_peep_try_swap_cmp(a, b, r1, ref_m, last_flags):
    if (not ((not (last_flags is None)) and
        al_eq(head(last_flags), sym("cmp-rr")) and
        al_num_eq(nth(1, last_flags), b) and
        al_num_eq(nth(2, last_flags), a) and
        pairp(r1))):
        return None
    else:
        nx = head(r1)
        nop = head(nx)
        scc = (
            xa_be_x64_peep_swap_cc(nth(1, nx))
            if (al_num_eq(nop, 140) or al_num_eq(nop, 5) or al_num_eq(nop, 6))
            else None
        )
        if (scc is None):
            return None
        elif (al_num_eq(nop, 140) and al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8))):
            return cons([140, scc, nth(2, nx)], tail(r1))
        elif ((al_num_eq(nop, 5) or al_num_eq(nop, 6)) and
            al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)) and
            (nth(2, nx) in tail(ref_m))):
            return cons([nop, scc, nth(2, nx)], tail(r1))
        else:
            return None

# Remove any constant-reg binding for `r` from `const-m` (zero-alloc when absent).
def xa_be_x64_peep_al_del_const(r, al, acc):
    if ((acc is None) and (not al_truthy(xa_be_x64_peep_al_has_const_p(r, al)))):
        return al
    else:
        return xa_be_x64_peep_al_del_const_loop(r, al, acc)

# Return true for single-value AIR runtime helpers guaranteed to return with `gs:[224] == 0`.
def xa_be_x64_peep_rt_sv_p(lbl):
    return (
        (
            (
                (
                    (
                        (lambda __xar_k: ((al_equal(lbl, "rt_add2") or al_equal(lbl, "rt_add2_fold")) if al_equal(__xar_k, 97) else ((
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
                                                                    al_equal(lbl, "rt_b_map_get_id_sub") or
                                                                    (
                                                                        al_equal(lbl, "rt_b_map_get_sym_raw") or
                                                                        (
                                                                            al_equal(lbl, "rt_b_map_has_sym_raw") or
                                                                            (
                                                                                al_equal(lbl, "rt_b_map_get_str_sub") or
                                                                                (al_equal(lbl, "rt_b_reverse") or al_equal(lbl, "rt_b_substring"))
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
                        ) if al_equal(__xar_k, 98) else (al_equal(lbl, "rt_cmp") if al_equal(__xar_k, 99) else (al_equal(lbl, "rt_div2") if al_equal(__xar_k, 100) else (al_equal(lbl, "rt_equal_bool") if al_equal(__xar_k, 101) else (al_equal(lbl, "rt_fbip_reverse") if al_equal(__xar_k, 102) else ((al_equal(lbl, "rt_mul2") or (al_equal(lbl, "rt_mod2") or al_equal(lbl, "rt_mul2_fold"))) if al_equal(__xar_k, 109) else (al_equal(lbl, "rt_neg") if al_equal(__xar_k, 110) else ((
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

# Fold `(148 r base idx sc disp)` (`lea-sib`) + following load `(2/38/135 r r disp2)` into one direct SIB load.
def xa_be_x64_peep_fold_leasib_load(ins, ins1):
    r = nth(1, ins)
    base = nth(2, ins)
    idx = nth(3, ins)
    sc = nth(4, ins)
    op1 = head(ins1)
    sop = (44 if (al_num_eq(op1, 2) and al_num_eq(sc, 3)) else (187 if (al_num_eq(op1, 2) and al_num_eq(sc, 0)) else (42 if (al_num_eq(op1, 135) and al_num_eq(sc, 2)) else (247 if (al_num_eq(op1, 135) and al_num_eq(sc, 0)) else (120 if (al_num_eq(op1, 261) and al_num_eq(sc, 2)) else (246 if (al_num_eq(op1, 245) and al_num_eq(sc, 0)) else (40 if (al_num_eq(op1, 38) and al_num_eq(sc, 0)) else 0)))))))
    if ((not al_num_eq(sop, 0)) and
        al_num_eq(nth(1, ins1), r) and
        al_num_eq(nth(2, ins1), r) and
        al_truthy(xa_be_x64_sib_regs_ok_p(base, idx))):
        sum_2 = (nth(5, ins) + nth(3, ins1))
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and
            (not ((al_num_eq(base, 5) or al_num_eq(idx, 5)) and (sum_2 < 0)))):
            if al_num_eq(sum_2, 0):
                return [sop, r, base, idx]
            else:
                return [sop, r, base, idx, sum_2]
        else:
            return None
    else:
        return None

# Return true when `(1 d s)` immediately precedes `(7 tgt)`, `(8 tgt)`, or `(0 tgt)` (past markers) whose
# precomputed `pred-m` entry relies on that copy edge (including post-`subst-ins` `copy-root` sources), so
# rewriting `(1 d s)` to `(4 d sc)` would break R1 copy tracking.
# local
def xa_be_x64_peep_pred_copy_p(d: int, s: int, xs, copy_m, back_m):
    if ((xs is None) or (not vecp(back_m)) or (al_len(back_m) <= 1)):
        return None
    elif al_truthy((lambda op: (al_bool(al_num_eq(op, 51)) or al_bool(al_num_eq(op, 191))))(head(head(xs)))):
        return xa_be_x64_peep_pred_copy_p(d, s, tail(xs), copy_m, back_m)
    else:
        ins = head(xs)
        op = head(ins)
        pm = back_m[1]
        return (
            (
                (
                    lambda fact:
                        (
                            (
                                (
                                    lambda fd, fs:
                                        (
                                            (
                                                al_bool(al_num_eq(fd, d)) and
                                                (al_bool(al_num_eq(fs, s)) or al_bool(al_num_eq(xa_be_x64_peep_copy_root(fs, copy_m, 4), s)))
                                            ) or
                                            (
                                                al_bool(al_num_eq(op, 0)) and
                                                (
                                                    al_bool(al_num_eq(fs, d)) and
                                                    (al_bool(al_num_eq(fd, s)) or al_bool(al_num_eq(xa_be_x64_peep_copy_root(fd, copy_m, 4), s)))
                                                )
                                            )
                                        )
                                )(head(tail(fact)), tail(tail(fact)))
                                if al_eq(head(fact), sym("copy"))
                                else None
                            )
                            if pairp(fact)
                            else None
                        )
                )(pm.get(head(tail(ins))))
                if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 0))
                else None
            )
            if (not (pm is None))
            else None
        )

# Return true when register `d` feeds a nearby fixnum tag guard (`or`/`test`/`and` with 7) before being
# overwritten or crossing control flow, so `(1 d s)` keeps its copy link for R1 verification.
# local
def xa_be_x64_peep_feeds_fx_guard_p(d: int, xs, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 25) and (al_num_eq(nth(1, ins), d) or al_num_eq(nth(2, ins), d))):
            return True
        elif ((al_num_eq(op, 13) or al_num_eq(op, 31)) and
            al_num_eq(nth(1, ins), d) and
            al_equal(nth(2, ins), 7)):
            return True
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 75) or
            al_num_eq(op, 186)):
            return None
        elif al_truthy(xa_be_x64_peep_overwrites_gpr_p(ins, d)):
            return None
        else:
            return xa_be_x64_peep_feeds_fx_guard_p(d, tail(xs), al_wrap((fuel - 1)))

# Forward streaming x86-64 peephole with constant-reg propagation (`const-m`), copy propagation (including
# exact intersection across forward-only local CFG edges via `back-m`/`edge-cm`), redundant cmp/test/mov/reload/store
# elimination, 3-op mov+add/lea+add -> lea/lea-sib, lea-sib+load -> SIB load, lea-rip+mov-rm -> mov-rrip, and branch cleanup.
# True when `r11` was just loaded from a positive caller-stack slot `[rbp + >=16]` within the last `steps` emitted ops
# AND the private spill slot `[rbp + off]` has >= 2 loads in `rem` (so the store stays alive and `r11` must stay dead
# after the store for Wave 4A-3 spilled-home verification, while single-use slots still promote cleanly to `r11`).
# local
def xa_be_x64_peep_slot_multi_load_p(xs, off, cnt):
    if (cnt >= 2):
        return True
    elif (xs is None):
        return None
    else:
        x = head(xs)
        op = head(x)
        if (al_num_eq(op, 2) and al_equal(nth(2, x), 5) and al_equal(nth(3, x), off)):
            return xa_be_x64_peep_slot_multi_load_p(tail(xs), off, al_wrap((cnt + 1)))
        else:
            return xa_be_x64_peep_slot_multi_load_p(tail(xs), off, cnt)

# local
def xa_be_x64_peep_stk_r11_p(xs, steps, rem, off):
    if ((xs is None) or (steps <= 0)):
        return None
    else:
        x = head(xs)
        op = head(x)
        if al_num_eq(op, 50):
            return xa_be_x64_peep_stk_r11_p(tail(xs), steps, rem, off)
        elif ((al_num_eq(op, 2) or al_num_eq(op, 38) or al_num_eq(op, 135)) and
            al_equal(nth(1, x), 11) and
            al_equal(nth(2, x), 5) and
            numberp(nth(3, x)) and
            (nth(3, x) >= 16)):
            return xa_be_x64_peep_slot_multi_load_p(rem, off, 0)
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8)):
            return None
        else:
            return xa_be_x64_peep_stk_r11_p(tail(xs), al_wrap((steps - 1)), rem, off)

def xa_be_x64_peep_run_ex(xs, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins0 = head(xs)
        ins = xa_be_x64_peep_subst_ins(ins0, copy_m)
        r1 = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            return xa_be_x64_peep_arm_0(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
        elif al_equal(__xar_case_k, 1):
            return xa_be_x64_peep_arm_1(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif al_equal(__xar_case_k, 2):
            return xa_be_x64_peep_arm_2(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            return xa_be_x64_peep_run_ex_tail(ins, op, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)

# Dispatch remaining (less-common) opcode arms of `xa-be-x64-peep-run-ex` to keep the main dispatcher under 150 LOC.
def xa_be_x64_peep_run_ex_tail(ins, op, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    __xar_case_k = op
    if al_equal(__xar_case_k, 3):
        base = head(tail(ins))
        off = nth(2, ins)
        r = nth(3, ins)
        if (not al_num_eq(base, 5)):
            rc = (None if (const_m is None) else xa_be_x64_peep_al_get(r, const_m))
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(-1, const_m, None))
            if (numberp(rc) and al_truthy(xa_be_x64_i32_fits(rc))):
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons([142, base, off, rc], acc))
            else:
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
        elif ((off < 0) and (off >= safe_slot_min)):
            cached = (None if (slot_m is None) else xa_be_x64_peep_al_get(off, slot_m))
            if ((not (cached is None)) and al_num_eq(cached, r)):
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            else:
                sm0 = (None if (slot_m is None) else xa_be_x64_peep_al_del_slot_overlap(off, 8, slot_m, None))
                sm1 = (
                    sm0
                    if (al_num_eq(r, 5) or (al_num_eq(r, 11) and al_truthy(xa_be_x64_peep_stk_r11_p(acc, 6, r1, off))))
                    else cons(cons(off, r), sm0)
                )
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, sm1, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 4):
        r = head(tail(ins))
        imm = nth(2, ins)
        cur_k = (None if (const_m is None) else xa_be_x64_peep_al_get(r, const_m))
        cmov_k = (
            (
                lambda kr:
                    (
                        kr
                        if ((kr >= 0) and
                            (not al_num_eq(kr, nth(2, head(r1)))) and
                            al_truthy(xa_be_x64_peep_dead_after_p(11, tail(r1), 8)))
                        else -1
                    )
            )(xa_be_x64_peep_find_const_reg(imm, const_m, 11))
            if (al_num_eq(r, 11) and
                pairp(r1) and
                al_num_eq(head(head(r1)), 76) and
                al_num_eq(nth(3, head(r1)), 11) and
                (not (const_m is None)))
            else -1
        )
        if ((not (cur_k is None)) and al_equal(cur_k, imm)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif (cmov_k >= 0):
            cins = head(r1)
            return xa_be_x64_peep_run_ex(cons([76, nth(1, cins), nth(2, cins), cmov_k], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(r, copy_m, None))
            am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(r, and_m, None))
            sm1 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m)
            km0 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(r, const_m, None))
            km1 = (km0 if (al_num_eq(r, 4) or al_num_eq(r, 5)) else cons(cons(r, imm), km0))
            if (al_equal(imm, 0) and al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, tail(ref_m), 8))):
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, cons(sym("logic"), r), back_m, edge_cm, cons([163, r, r], acc))
            else:
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, xa_be_x64_peep_flags_on_def(last_flags, r), back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 5):
        return xa_be_x64_peep_arm_5(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif al_equal(__xar_case_k, 6):
        ecm1 = xa_be_x64_peep_record_edge_ex(nth(2, ins), copy_m, slot_m, const_m, back_m, edge_cm)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, ecm1, cons(ins, acc))
    elif al_equal(__xar_case_k, 7):
        if al_truthy(xa_be_x64_peep_leading_lbl_p(r1, head(tail(ins)))):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif (pairp(acc) and
            al_num_eq(head(head(acc)), 5) and
            al_truthy(xa_be_x64_peep_local_lbl_p(head(tail(ins)))) and
            al_truthy(xa_be_x64_peep_leading_lbl_p(r1, nth(2, head(acc))))):
            inv = [5, xa_be_x64_invert_cc(nth(1, head(acc))), head(tail(ins))]
            ecm1 = xa_be_x64_peep_record_edge_ex(head(tail(ins)), copy_m, slot_m, const_m, back_m, edge_cm)
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons(inv, tail(acc)))
        else:
            ecm1 = xa_be_x64_peep_record_edge_ex(head(tail(ins)), copy_m, slot_m, const_m, back_m, edge_cm)
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons(ins, acc))
    elif al_equal(__xar_case_k, 8):
        ecm1 = xa_be_x64_peep_record_edge_ex(head(tail(ins)), copy_m, slot_m, const_m, back_m, edge_cm)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons(ins, acc))
    elif al_equal(__xar_case_k, 10):
        r = head(tail(ins))
        imm = nth(2, ins)
        if ((not (last_flags is None)) and
            al_eq(head(last_flags), sym("cmp-ri")) and
            al_num_eq(nth(1, last_flags), r) and
            al_equal(nth(2, last_flags), imm)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, [sym("cmp-ri"), r, imm], back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 13):
        r = head(tail(ins))
        imm = nth(2, ins)
        if ((not (last_flags is None)) and
            al_eq(head(last_flags), sym("test-ri")) and
            al_num_eq(nth(1, last_flags), r) and
            al_equal(nth(2, last_flags), imm)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, [sym("test-ri"), r, imm], back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 22):
        a = head(tail(ins))
        b = nth(2, ins)
        bc = (None if (const_m is None) else xa_be_x64_peep_al_get(b, const_m))
        sw = (
            None
            if (numberp(bc) and al_truthy(xa_be_x64_i32_fits(bc)))
            else xa_be_x64_peep_try_swap_cmp(a, b, r1, ref_m, last_flags)
        )
        if (numberp(bc) and al_truthy(xa_be_x64_i32_fits(bc))):
            return xa_be_x64_peep_run_ex(cons([10, a, bc], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif ((not (last_flags is None)) and
            al_eq(head(last_flags), sym("cmp-rr")) and
            al_num_eq(nth(1, last_flags), a) and
            al_num_eq(nth(2, last_flags), b)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif (not (sw is None)):
            return xa_be_x64_peep_run_ex(cons(head(sw), tail(sw)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, [sym("cmp-rr"), a, b], back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 28):
        a = head(tail(ins))
        b = nth(2, ins)
        if ((not (last_flags is None)) and
            al_num_eq(a, b) and
            al_eq(head(last_flags), sym("logic")) and
            al_num_eq(tail(last_flags), a)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif ((not (last_flags is None)) and
            al_eq(head(last_flags), sym("test-rr")) and
            ((al_num_eq(nth(1, last_flags), a) and al_num_eq(nth(2, last_flags), b)) or
                (al_num_eq(nth(1, last_flags), b) and al_num_eq(nth(2, last_flags), a)))):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, [sym("test-rr"), a, b], back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 15):
        r = head(tail(ins))
        lbl = nth(2, ins)
        fold = (
            pairp(r1) and
            (
                al_bool(al_num_eq(head(head(r1)), 2)) and
                (
                    al_bool(al_num_eq(nth(1, head(r1)), r)) and
                    (al_bool(al_num_eq(nth(2, head(r1)), r)) and al_bool(al_num_eq(nth(3, head(r1)), 0)))
                )
            )
        )
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(r, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(r, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(r, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, r)
        return xa_be_x64_peep_run_ex((tail(r1) if al_truthy(fold) else r1), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(([16, r, lbl] if al_truthy(fold) else ins), acc))
    elif al_equal(__xar_case_k, 14):
        return xa_be_x64_peep_arm_14(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif al_equal(__xar_case_k, 148):
        fls = (xa_be_x64_peep_fold_leasib_load(ins, head(r1)) if pairp(r1) else None)
        d = (head(tail(ins)) if (fls is None) else nth(1, fls))
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = (
            None
            if ((fls is None) and (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)))
            else xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        )
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
        return xa_be_x64_peep_run_ex((r1 if (fls is None) else tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons((ins if (fls is None) else fls), acc))
    elif al_equal(__xar_case_k, 145):
        return xa_be_x64_peep_arm_145(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    else:
        return xa_be_x64_peep_run_ex_tail_b(ins, op, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)

# Sign-extend an integer immediate `v` to sub-64-bit AIR width `wty` ("i8"/"i16"/"i32"), matching `movsx`
# (normalizes negative `mod` remainders so negative fixnums and BigInts match 2's-complement bit truncation).
def xa_be_x64_fold_trunc_imm(v, wty):
    if al_equal(wty, "i8"):
        b = (v % 256)
        u = ((b + 256) if (b < 0) else b)
        if (u >= 128):
            return (u - 256)
        else:
            return u
    elif al_equal(wty, "i16"):
        b = (v % 65536)
        u = ((b + 65536) if (b < 0) else b)
        if (u >= 32768):
            return (u - 65536)
        else:
            return u
    elif al_equal(wty, "i32"):
        b = (v % 4294967296)
        u = ((b + 4294967296) if (b < 0) else b)
        if (u >= 2147483648):
            return (u - 4294967296)
        else:
            return u
    else:
        return v

# True when `op` is a narrow memory store whose width (8/16/32) is at most `w`, so it only reads the low bits.
# local
def xa_be_x64_peep_narrow_store_p(op, w):
    return (
        (al_bool(al_num_eq(op, 39)) and al_bool((w >= 8))) or
        (
            (al_bool(al_num_eq(op, 144)) and al_bool((w >= 16))) or
            (al_bool(al_num_eq(op, 136)) and al_bool((w >= 32)))
        )
    )

# True when GPR `d` is neither a multi-value return register (rax/rcx/rdx/r8) nor callee-saved/frame/stack reg.
# local
def xa_be_x64_peep_dead_at_ret_p(d):
    return (
        al_bool((not al_num_eq(d, 0))) and
        (
            al_bool((not al_num_eq(d, 1))) and
            (
                al_bool((not al_num_eq(d, 2))) and
                (
                    al_bool((not al_num_eq(d, 8))) and
                    (
                        al_bool((not al_num_eq(d, 3))) and
                        (
                            al_bool((not al_num_eq(d, 4))) and
                            (
                                al_bool((not al_num_eq(d, 5))) and
                                (
                                    al_bool((not al_num_eq(d, 12))) and
                                    (
                                        al_bool((not al_num_eq(d, 13))) and
                                        (al_bool((not al_num_eq(d, 14))) and al_bool((not al_num_eq(d, 15))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when GPR `d` is immediately dead (overwritten without being read, or function returns with d dead) in `xs`.
# local
def xa_be_x64_peep_dead_after_p(d, xs, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 21):
            return xa_be_x64_peep_dead_at_ret_p(d)
        elif al_num_eq(op, 4):
            if al_num_eq(head(tail(ins)), d):
                return True
            else:
                return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 27) or al_num_eq(op, 163)) and al_num_eq(head(tail(ins)), nth(2, ins))):
            if al_num_eq(head(tail(ins)), d):
                return True
            else:
                return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 1) or
            al_num_eq(op, 2) or
            al_num_eq(op, 14) or
            al_num_eq(op, 38) or
            al_num_eq(op, 135) or
            al_num_eq(op, 143) or
            al_num_eq(op, 245) or
            al_num_eq(op, 261)):
            if (al_num_eq(head(tail(ins)), d) and (not al_num_eq(nth(2, ins), d))):
                return True
            elif al_num_eq(nth(2, ins), d):
                return None
            else:
                return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 40) or
            al_num_eq(op, 42) or
            al_num_eq(op, 44) or
            al_num_eq(op, 148) or
            al_num_eq(op, 187) or
            al_num_eq(op, 246) or
            al_num_eq(op, 247)):
            if (al_num_eq(head(tail(ins)), d) and
                (not al_num_eq(nth(2, ins), d)) and
                (not al_num_eq(nth(3, ins), d))):
                return True
            elif (al_num_eq(nth(2, ins), d) or al_num_eq(nth(3, ins), d)):
                return None
            else:
                return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 10) or
            al_num_eq(op, 11) or
            al_num_eq(op, 12) or
            al_num_eq(op, 13) or
            al_num_eq(op, 31) or
            al_num_eq(op, 32) or
            al_num_eq(op, 33) or
            al_num_eq(op, 34) or
            al_num_eq(op, 35) or
            al_num_eq(op, 36)):
            if (al_num_eq(head(tail(ins)), d) or (not numberp(nth(2, ins)))):
                return None
            else:
                return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 39) or al_num_eq(op, 136) or al_num_eq(op, 144) or al_num_eq(op, 3)):
            if (al_num_eq(head(tail(ins)), d) or al_num_eq(nth(3, ins), d)):
                return None
            else:
                return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        elif al_num_eq(op, 150):
            return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        elif al_num_eq(op, 142):
            if al_num_eq(head(tail(ins)), d):
                return None
            else:
                return xa_be_x64_peep_dead_after_p(d, tail(xs), al_wrap((fuel - 1)))
        else:
            return None

# Try to eliminate `(189 d s)` + `(1 r d)` (e.g. `tzcnt rsi, rcx; mov rcx, rsi`) by targeting `r` directly and
# substituting straight-line uses of `d` -> `r` until `d` dies (ret/overwrite) before `r` is modified.
# Returns the rewritten tail `(cons (list 189 r s) rest')` or nil.
# local
def xa_be_x64_peep_tzcnt_coal(d, s, r, rest, fuel: int, acc):
    if ((rest is None) or (fuel <= 0)):
        return None
    else:
        ins = head(rest)
        op = head(ins)
        if (al_num_eq(op, 21) and al_truthy(xa_be_x64_peep_dead_at_ret_p(d))):
            return xa_rev_prepend(cons(ins, acc), tail(rest))
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return None
        elif (al_num_eq(op, 4) and (not al_num_eq(head(tail(ins)), r))):
            if al_num_eq(head(tail(ins)), d):
                return xa_rev_prepend(acc, rest)
            else:
                return xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(ins, acc))
        elif ((al_num_eq(op, 57) or al_num_eq(op, 58) or al_num_eq(op, 67)) and
            (not al_num_eq(d, 1)) and
            (not al_num_eq(r, 1)) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            return xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(ins, acc))
        elif ((al_num_eq(op, 34) or
                al_num_eq(op, 35) or
                al_num_eq(op, 36) or
                al_num_eq(op, 11) or
                al_num_eq(op, 12)) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            return xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(ins, acc))
        elif (al_num_eq(op, 1) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            s2 = (r if al_num_eq(nth(2, ins), d) else nth(2, ins))
            return xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons([1, head(tail(ins)), s2], acc))
        elif ((al_num_eq(op, 23) or
                al_num_eq(op, 24) or
                al_num_eq(op, 25) or
                al_num_eq(op, 26) or
                al_num_eq(op, 27)) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            s2 = (r if al_num_eq(nth(2, ins), d) else nth(2, ins))
            return xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons([op, head(tail(ins)), s2], acc))
        elif ((al_num_eq(op, 188) or al_num_eq(op, 45)) and
            (not al_num_eq(nth(1, ins), d)) and
            (not al_num_eq(nth(2, ins), d))):
            sv = (r if al_num_eq(nth(3, ins), d) else nth(3, ins))
            nins = (
                [op, nth(1, ins), nth(2, ins), sv, nth(4, ins)]
                if pairp(tail(tail(tail(tail(ins)))))
                else [op, nth(1, ins), nth(2, ins), sv]
            )
            return xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons(nins, acc))
        elif (al_num_eq(op, 148) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            b = (r if al_num_eq(nth(2, ins), d) else nth(2, ins))
            ix = (r if al_num_eq(nth(3, ins), d) else nth(3, ins))
            if al_num_eq(ix, 4):
                return None
            else:
                return xa_be_x64_peep_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), cons([148, head(tail(ins)), b, ix, nth(4, ins), nth(5, ins)], acc))
        else:
            return None

# `(145 w d s)` arm: drop redundant movsx before narrow stores (or 8-bit `and 255`) by forwarding `s` directly.
def xa_be_x64_peep_arm_145(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    w = head(tail(ins))
    d = nth(2, ins)
    s = nth(3, ins)
    sk = xa_be_x64_peep_145_skip(w, d, s, r1, acc, ref_m)
    if (not (sk is None)):
        return xa_be_x64_peep_run_ex((tail(r1) if al_eq(sk, sym("drop2")) else r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif (pairp(r1) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(s, 5)) and
        al_truthy(xa_be_x64_peep_narrow_store_p(head(head(r1)), w)) and
        al_num_eq(nth(3, head(r1)), d) and
        (not al_num_eq(nth(1, head(r1)), d))):
        st_ins = head(r1)
        nst = [head(st_ins), nth(1, st_ins), nth(2, st_ins), s]
        if al_truthy(xa_be_x64_peep_dead_after_p(d, tail(r1), 4)):
            return xa_be_x64_peep_run_ex(cons(nst, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
            am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
            sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
            lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
            return xa_be_x64_peep_run_ex(cons(nst, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    else:
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))

# `(189 d s)` arm: coalesce `(189 d s)` + `(1 r d)` into `(189 r s)` when `d` dies before `r` changes.
def xa_be_x64_peep_arm_189(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    d = head(tail(ins))
    s = nth(2, ins)
    coal = (
        xa_be_x64_peep_tzcnt_coal(d, s, head(tail(head(r1))), tail(r1), 12, None)
        if (pairp(r1) and
            al_num_eq(head(head(r1)), 1) and
            al_num_eq(nth(2, head(r1)), d) and
            al_truthy((
                lambda r:
                    (
                        al_bool((not al_num_eq(r, d))) and
                        (al_bool((not al_num_eq(r, 4))) and al_bool((not al_num_eq(r, 5))))
                    )
            )(head(tail(head(r1))))))
        else None
    )
    if (not (coal is None)):
        r = head(tail(head(r1)))
        acc0 = (
            tail(acc)
            if ((not al_num_eq(d, s)) and
                pairp(acc) and
                al_num_eq(head(head(acc)), 163) and
                al_num_eq(head(tail(head(acc))), d) and
                al_num_eq(nth(2, head(acc)), d))
            else acc
        )
        acc1 = (acc0 if al_num_eq(r, s) else cons([163, r, r], acc0))
        cm1 = (
            None
            if (copy_m is None)
            else xa_be_x64_peep_al_del_copy(r, xa_be_x64_peep_al_del_copy(d, copy_m, None), None)
        )
        am1 = (
            None
            if (and_m is None)
            else xa_be_x64_peep_al_del_and(r, xa_be_x64_peep_al_del_and(d, and_m, None), None)
        )
        sm1 = (
            None
            if (slot_m is None)
            else xa_be_x64_peep_al_del_slot_reg(r, xa_be_x64_peep_al_del_slot_reg(d, slot_m, None), None)
        )
        km1 = (
            None
            if (const_m is None)
            else xa_be_x64_peep_al_del_const(r, xa_be_x64_peep_al_del_const(d, const_m, None), None)
        )
        return xa_be_x64_peep_run_ex(coal, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons([189, r, s], acc1))
    else:
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = (None if (slot_m is None) else xa_be_x64_peep_al_del_slot_reg(d, slot_m, None))
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))

# Fold `(34 d k)` (`shl d, k`, k in 1..3) + optional `(11 d imm)` / `(14 t d imm)` + optional independent
# stack reload `(2 tmp 5 off)` + `(148 dst b idx 0 disp2)` into one scaled `lea-sib` `(148 dst b d k disp)`
# when `d` (and `t`) and flags are dead after the `lea-sib`. Returns `(cons emitted-list rest)` or nil.
# local
def xa_be_x64_peep_fold_shl_leasib(ins, r1, ref_m):
    d = head(tail(ins))
    k = nth(2, ins)
    if ((r1 is None) or (not numberp(k)) or (k < 1) or (k > 3) or al_num_eq(d, 4) or al_num_eq(d, 5)):
        return None
    else:
        ins1 = head(r1)
        op1 = head(ins1)
        if (al_num_eq(op1, 148) and al_num_eq(nth(4, ins1), 0)):
            dst = nth(1, ins1)
            b = nth(2, ins1)
            i = nth(3, ins1)
            disp = nth(5, ins1)
            other = (b if (al_num_eq(i, d) and (not al_num_eq(b, d))) else (i if (al_num_eq(b, d) and (not al_num_eq(i, d))) else -1))
            r2 = tail(r1)
            if ((other >= 0) and
                (not (al_num_eq(other, 5) and (disp < 0))) and
                (al_num_eq(dst, d) or al_truthy(xa_be_x64_peep_dead_after_p(d, r2, 8))) and
                al_truthy(xa_be_x64_peep_flags_dead_next_p(r2, tail(ref_m), 16))):
                return cons([[148, dst, other, d, k, disp]], r2)
            else:
                return None
        elif (pairp(tail(r1)) and
            ((al_num_eq(op1, 11) and al_num_eq(head(tail(ins1)), d)) or
                (al_num_eq(op1, 14) and
                    al_num_eq(nth(2, ins1), d) and
                    (not al_num_eq(head(tail(ins1)), 4)) and
                    (not al_num_eq(head(tail(ins1)), 5))))):
            treg = head(tail(ins1))
            imm = (nth(2, ins1) if al_num_eq(op1, 11) else nth(3, ins1))
            m1 = head(tail(r1))
            skip_ld = (
                al_bool(al_num_eq(head(m1), 2)) and
                (
                    al_bool(al_num_eq(nth(2, m1), 5)) and
                    (
                        al_bool((not al_num_eq(head(tail(m1)), d))) and
                        (
                            al_bool((not al_num_eq(head(tail(m1)), treg))) and
                            (pairp(tail(tail(r1))) and al_bool(al_num_eq(head(head(tail(tail(r1)))), 148)))
                        )
                    )
                )
            )
            ins2 = (head(tail(tail(r1))) if al_truthy(skip_ld) else m1)
            r3 = (tail(tail(tail(r1))) if al_truthy(skip_ld) else tail(tail(r1)))
            if (not (al_num_eq(head(ins2), 148) and al_num_eq(nth(4, ins2), 0))):
                return None
            else:
                dst = nth(1, ins2)
                b = nth(2, ins2)
                i = nth(3, ins2)
                sum_2 = (imm + nth(5, ins2))
                other = (b if (al_num_eq(i, treg) and (not al_num_eq(b, treg)) and (not al_num_eq(b, d))) else (i if (al_num_eq(b, treg) and (not al_num_eq(i, treg)) and (not al_num_eq(i, d))) else -1))
                if ((other >= 0) and
                    al_truthy(xa_be_x64_i32_fits(sum_2)) and
                    (not (al_num_eq(other, 5) and (sum_2 < 0))) and
                    ((not al_truthy(skip_ld)) or
                        ((not al_num_eq(head(tail(m1)), other)) and (not al_num_eq(head(tail(m1)), dst)))) and
                    (al_num_eq(dst, d) or al_truthy(xa_be_x64_peep_dead_after_p(d, r3, 8))) and
                    (al_num_eq(treg, d) or
                        al_num_eq(dst, treg) or
                        al_truthy(xa_be_x64_peep_dead_after_p(treg, r3, 8))) and
                    al_truthy(xa_be_x64_peep_flags_dead_next_p(r3, tail(ref_m), 16))):
                    return cons(
                        (
                            [m1, [148, dst, other, d, k, sum_2]]
                            if al_truthy(skip_ld)
                            else [[148, dst, other, d, k, sum_2]]
                        ),
                        r3
                    )
                else:
                    return None
        else:
            return None

# True when `(31 d 65535)` immediately after `(143 d base disp)` is dead because `d` only feeds a 16-bit/8-bit
# store `(144/39 sb sd d)` (with `sb != d`) across up to 2 pure address instructions, then `d` and flags are dead.
# local
def xa_be_x64_peep_u16_store_dead_mask_p(d, xs, ref_m, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 144) or al_num_eq(op, 39)) and
            al_num_eq(nth(3, ins), d) and
            (not al_num_eq(nth(1, ins), d))):
            return (
                xa_be_x64_peep_flags_dead_next_p(tail(xs), tail(ref_m), 32)
                if al_truthy(xa_be_x64_peep_dead_after_p(d, tail(xs), 10))
                else None
            )
        elif ((al_num_eq(op, 14) or al_num_eq(op, 148)) and
            (not al_num_eq(nth(1, ins), d)) and
            (not al_num_eq(nth(2, ins), d)) and
            (al_num_eq(op, 14) or (not al_num_eq(nth(3, ins), d)))):
            return xa_be_x64_peep_u16_store_dead_mask_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        else:
            return None

# `(24 d s)` sub-rr arm: record `('cmp-rr a s)` flags when `d` was copied from an unmodified peer `a != d`.
# local
def xa_be_x64_peep_arm_24(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, back_m, edge_cm, acc):
    d = head(tail(ins))
    s = nth(2, ins)
    a = (
        d
        if ((copy_m is None) or al_num_eq(d, 4) or al_num_eq(d, 5))
        else xa_be_x64_peep_copy_root(d, copy_m, 4)
    )
    lf1 = (
        [sym("cmp-rr"), a, s]
        if ((not al_num_eq(a, d)) and
            (not al_num_eq(a, 4)) and
            (not al_num_eq(a, 5)) and
            (not al_num_eq(s, d)))
        else None
    )
    cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
    am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
    sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
    km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
    return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))

# `(143 d base disp)` arm: drop dead `(31 d 65535)` mask when `d` only feeds a 16-bit/8-bit store.
# local
def xa_be_x64_peep_arm_143(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    d = head(tail(ins))
    drop_mask = (
        (
            (
                (
                    (
                        (
                            xa_be_x64_peep_u16_store_dead_mask_p(d, tail(r1), ref_m, 3)
                            if al_equal(nth(2, head(r1)), 65535)
                            else None
                        )
                        if al_num_eq(head(tail(head(r1))), d)
                        else None
                    )
                    if al_num_eq(head(head(r1)), 31)
                    else None
                )
                if pairp(r1)
                else None
            )
            if (not al_num_eq(d, 5))
            else None
        )
        if (not al_num_eq(d, 4))
        else None
    )
    cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
    am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
    sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
    km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
    lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
    return xa_be_x64_peep_run_ex((tail(r1) if al_truthy(drop_mask) else r1), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))

# `(34 d k)` arm: fold shift + optional add/lea + optional stack reload + scale-0 `lea-sib` into one scaled `lea-sib`.
# local
def xa_be_x64_peep_arm_34(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    fl = xa_be_x64_peep_fold_shl_leasib(ins, r1, ref_m)
    if (not (fl is None)):
        return xa_be_x64_peep_run_ex(xa_append_fast(head(fl), tail(fl)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    else:
        d = head(tail(ins))
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))

# Continuation of `xa-be-x64-peep-run-ex-tail`: remaining opcode arms.
def xa_be_x64_peep_run_ex_tail_b(ins, op, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    __xar_case_k = op
    if al_equal(__xar_case_k, 76):
        d = nth(2, ins)
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 140):
        d = nth(2, ins)
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        lf0 = xa_be_x64_peep_flags_on_def(last_flags, d)
        if (pairp(r1) and
            al_num_eq(head(head(r1)), 141) and
            al_num_eq(nth(1, head(r1)), d) and
            (not al_num_eq(d, 4)) and
            (not al_num_eq(d, 5))):
            return xa_be_x64_peep_run_ex(tail(r1), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, [sym("setcc"), lf0, d, head(tail(ins))], back_m, edge_cm, cons(head(r1), cons(ins, acc)))
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf0, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 150):
        off = head(tail(ins))
        imm = nth(2, ins)
        if (al_num_eq(off, 224) and al_equal(imm, 0)):
            if (not (xa_be_x64_peep_al_get(-1, const_m) is None)):
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
            else:
                return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, cons(cons(-1, True), const_m), last_flags, back_m, edge_cm, cons(ins, acc))
        elif ((off >= 217) and (off <= 231)):
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(-1, const_m, None))
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 71):
        off = head(tail(ins))
        r = nth(2, ins)
        if (al_num_eq(off, 216) and
            al_num_eq(r, 11) and
            (not (const_m is None)) and
            (not (pairp(acc) and al_num_eq(head(head(acc)), 4) and al_equal(head(tail(head(acc))), 11))) and
            al_truthy((
                lambda kv:
                    (numberp(kv) and (al_bool((not f64p(kv))) and (al_bool((kv >= 2)) and al_bool((kv <= 8)))))
            )(xa_be_x64_peep_al_get(11, const_m)))):
            kv = xa_be_x64_peep_al_get(11, const_m)
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons([150, 216, kv], acc))
        elif (al_num_eq(off, 224) and
            (not (const_m is None)) and
            al_equal(xa_be_x64_peep_al_get(r, const_m), 0)):
            km1 = (
                const_m
                if (not (xa_be_x64_peep_al_get(-1, const_m) is None))
                else cons(cons(-1, True), const_m)
            )
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
        elif ((off >= 217) and (off <= 231)):
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(-1, const_m, None))
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 17):
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(11, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(11, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(11, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(11, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, 11)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210):
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(-1, const_m, None))
        if (al_num_eq(head(tail(ins)), 5) or al_num_eq(nth(2, ins), 5)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, km1, last_flags, back_m, edge_cm, cons(ins, acc))
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 142):
        base = head(tail(ins))
        off = nth(2, ins)
        if (not al_num_eq(base, 5)):
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(-1, const_m, None))
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
        elif ((off < 0) and (off >= safe_slot_min)):
            sm1 = (None if (slot_m is None) else xa_be_x64_peep_al_del_slot_overlap(off, 8, slot_m, None))
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, sm1, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 115):
        if (not al_num_eq(head(tail(ins)), 5)):
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(-1, const_m, None))
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, km1, last_flags, back_m, edge_cm, cons(ins, acc))
        else:
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, None, const_m, last_flags, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
        d = head(tail(ins))
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        zself = (al_bool(al_num_eq(op, 27)) and al_bool(al_num_eq(d, nth(2, ins))))
        km0 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        km1 = (
            cons(cons(d, 0), km0)
            if (al_truthy(zself) and (not al_num_eq(d, 4)) and (not al_num_eq(d, 5)))
            else km0
        )
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, (None if al_truthy(xa_peep_nop_p(ins)) else cons(sym("logic"), d)), back_m, edge_cm, cons(([163, d, d] if al_truthy(zself) else ins), acc))
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12):
        return xa_be_x64_peep_arm_11_12(
            ins,
            op,
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            copy_m,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
        )
    elif al_equal(__xar_case_k, 143):
        return xa_be_x64_peep_arm_143(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 261):
        d = head(tail(ins))
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 77):
        d = head(tail(ins))
        s = nth(2, ins)
        imm = nth(3, ins)
        sc = (
            xa_be_x64_mul_lea_sc(imm)
            if ((not al_num_eq(d, 4)) and
                (not al_num_eq(d, 5)) and
                (not al_num_eq(s, 4)) and
                (not al_num_eq(s, 5)) and
                (not al_num_eq((s & 7), 4)) and
                al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, tail(ref_m), 8)))
            else 0
        )
        if (sc > 0):
            return xa_be_x64_peep_run_ex(cons([148, d, s, s, sc, 0], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
            am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
            sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 189):
        return xa_be_x64_peep_arm_189(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif al_equal(__xar_case_k, 34):
        return xa_be_x64_peep_arm_34(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif al_equal(__xar_case_k, 24):
        return xa_be_x64_peep_arm_24(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, back_m, edge_cm, acc)
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 163):
        d = head(tail(ins))
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km0 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        km1 = (
            cons(cons(d, 0), km0)
            if (al_num_eq(op, 163) and
                al_num_eq(d, nth(2, ins)) and
                (not al_num_eq(d, 4)) and
                (not al_num_eq(d, 5)))
            else km0
        )
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, None, back_m, edge_cm, cons(ins, acc))
    elif al_equal(__xar_case_k, 9):
        tgt = head(tail(ins))
        sv_hit = al_or(
            xa_be_x64_peep_rt_sv_p(tgt),
            lambda: (
                (
                    (lambda svm: (al_bool((not (svm is None))) and al_bool((tgt in svm))))(back_m[3])
                    if (al_len(back_m) > 3)
                    else None
                )
                if vecp(back_m)
                else None
            )
        )
        km1 = ([cons(-1, True)] if al_truthy(sv_hit) else None)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, km1, None, back_m, edge_cm, cons(ins, acc))
    else:
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, edge_cm, cons(ins, acc))

# `(0 lbl)` arm: drop unreferenced local labels and refresh alias/const/slot state at join points from edge records.
def xa_be_x64_peep_arm_0(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    lbl = head(tail(ins))
    fall_p = (
        (
            lambda pop:
                al_bool((not (al_num_eq(pop, 7) or al_num_eq(pop, 8) or al_num_eq(pop, 21) or al_num_eq(pop, 60))))
        )(head(head(acc)))
        if pairp(acc)
        else None
    )
    acc1 = xa_be_x64_peep_trim_acc_lbl(acc, lbl)
    bm = xa_be_x64_peep_cfg_bm(back_m)
    if ((not al_truthy(has_jtbl_p)) and
        al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) and
        (not (lbl in head(ref_m)))):
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, cons(ins, acc1))
    elif ((not (bm is None)) and
        (not (lbl in bm)) and
        al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) and
        (lbl in edge_cm)):
        ec = edge_cm.get(lbl)
        ec_cm = nth(0, ec)
        ec_sm = nth(1, ec)
        ec_km = nth(2, ec)
        cm_in = (xa_be_x64_peep_al_isect(copy_m, ec_cm, None) if al_truthy(fall_p) else ec_cm)
        sm_in = (xa_be_x64_peep_al_isect(slot_m, ec_sm, None) if al_truthy(fall_p) else ec_sm)
        km_in = (xa_be_x64_peep_al_isect(const_m, ec_km, None) if al_truthy(fall_p) else ec_km)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm_in, None, sm_in, km_in, None, back_m, edge_cm, cons(ins, acc1))
    elif (vecp(back_m) and al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) and (not (lbl in back_m[2]))):
        fact = back_m[1].get(lbl)
        if (al_truthy(fall_p) and pairp(fact) and al_eq(head(fact), sym("cold-clob"))):
            k = xa_be_x64_peep_kill_mask(tail(fact), copy_m, slot_m)
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, head(k), None, tail(k), None, None, back_m, edge_cm, cons(ins, acc1))
        else:
            ps = (tail(fact) if (pairp(fact) and al_eq(head(fact), sym("slot"))) else None)
            sm_in = (
                [ps]
                if (pairp(ps) and
                    (head(ps) >= safe_slot_min) and
                    ((not al_truthy(fall_p)) or
                        al_truthy((
                            lambda h:
                                (al_bool((not (h is None))) and al_bool(al_num_eq(h, tail(ps))))
                        )(xa_be_x64_peep_al_get(head(ps), slot_m)))))
                else None
            )
            pc = (tail(fact) if (pairp(fact) and al_eq(head(fact), sym("copy"))) else None)
            cm_in = (
                [pc]
                if (pairp(pc) and
                    ((not al_truthy(fall_p)) or
                        al_truthy((
                            lambda h1, h2:
                                (
                                    (al_bool((not (h1 is None))) and al_bool(al_num_eq(h1, tail(pc)))) or
                                    (al_bool((not (h2 is None))) and al_bool(al_num_eq(h2, head(pc))))
                                )
                        )(xa_be_x64_peep_al_get(head(pc), copy_m), xa_be_x64_peep_al_get(tail(pc), copy_m)))))
                else None
            )
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm_in, None, sm_in, None, None, back_m, edge_cm, cons(ins, acc1))
    else:
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, edge_cm, cons(ins, acc1))

# `(1 d s)` mov-rr arm: see earlier commit for full behavior comment.
def xa_be_x64_peep_arm_1(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    d = head(tail(ins))
    s = nth(2, ins)
    sc = (None if (const_m is None) else xa_be_x64_peep_al_get(s, const_m))
    fcl = (
        xa_be_x64_peep_fold_lea_load([14, d, s, 0], head(r1))
        if (pairp(r1) and (not al_num_eq(d, 4)) and (not al_num_eq(d, 5)) and (not al_num_eq(d, s)))
        else None
    )
    cs = (xa_be_x64_peep_try_comm_swap(d, s, r1, ref_m) if (fcl is None) else None)
    if al_num_eq(d, s):
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif (not (fcl is None)):
        return xa_be_x64_peep_run_ex(cons(fcl, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif (not (cs is None)):
        return xa_be_x64_peep_run_ex(cons(cs, tail(tail(r1))), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif ((not al_num_eq(d, 4)) and
        (not al_num_eq(d, 5)) and
        (not al_num_eq(d, 11)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(s, 5)) and
        (not al_num_eq(s, 11)) and
        (not al_num_eq(d, s)) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 2) and
        al_num_eq(head(tail(head(r1))), 11) and
        al_num_eq(nth(2, head(r1)), 5) and
        numberp(nth(3, head(r1))) and
        (nth(3, head(r1)) < 0) and
        pairp(tail(r1)) and
        al_truthy((
            lambda i2:
                (
                    (
                        (xa_be_x64_peep_dead_after_p(11, tail(tail(r1)), 10) if al_num_eq(nth(2, i2), 11) else None)
                        if al_num_eq(head(tail(i2)), d)
                        else None
                    )
                    if (al_num_eq(head(i2), 23) or
                        al_num_eq(head(i2), 25) or
                        al_num_eq(head(i2), 26) or
                        al_num_eq(head(i2), 27) or
                        al_num_eq(head(i2), 37))
                    else None
                )
        )(head(tail(r1))))):
        ld = head(r1)
        alu = head(tail(r1))
        r3 = tail(tail(r1))
        return xa_be_x64_peep_run_ex(cons([2, d, 5, nth(3, ld)], cons([head(alu), d, s], r3)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif (al_num_eq(s, 11) and
        (not al_num_eq(d, 4)) and
        (not al_num_eq(d, 5)) and
        (not al_num_eq(d, 11)) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 33) and
        al_num_eq(nth(1, head(r1)), d) and
        pairp(tail(r1)) and
        al_num_eq(head(head(tail(r1))), 190) and
        al_truthy((
            lambda rmw:
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_be_x64_peep_dead_after_p(11, tail(tail(r1)), 6)
                                        if al_truthy(xa_be_x64_peep_dead_after_p(d, tail(tail(r1)), 6))
                                        else None
                                    )
                                    if (not al_num_eq(nth(2, rmw), 11))
                                    else None
                                )
                                if (not al_num_eq(nth(1, rmw), 11))
                                else None
                            )
                            if (not al_num_eq(nth(2, rmw), d))
                            else None
                        )
                        if (not al_num_eq(nth(1, rmw), d))
                        else None
                    )
                    if al_num_eq(nth(3, rmw), d)
                    else None
                )
        )(head(tail(r1))))):
        xor_i = head(r1)
        rmw = head(tail(r1))
        nxor = [33, 11, nth(2, xor_i)]
        nrmw = [190, nth(1, rmw), nth(2, rmw), 11, nth(4, rmw), nth(5, rmw)]
        return xa_be_x64_peep_run_ex(cons(nxor, cons(nrmw, tail(tail(r1)))), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif ((not al_num_eq(d, 4)) and
        (not al_num_eq(d, 5)) and
        pairp(r1) and
        al_truthy(xa_be_x64_peep_overwrites_gpr_p(head(r1), d))):
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif (pairp(r1) and al_num_eq(head(head(r1)), 31) and al_num_eq(nth(1, head(r1)), d)):
        ins1 = head(r1)
        imm = nth(2, ins1)
        r2 = tail(r1)
        cur_and = (None if (and_m is None) else xa_be_x64_peep_al_get(d, and_m))
        next_cmp_p = (
            (
                (
                    (
                        (
                            lambda op2:
                                (
                                    (al_bool(al_num_eq(op2, 10)) and al_bool(al_num_eq(nth(1, head(r2)), d))) or
                                    (
                                        al_bool(al_num_eq(op2, 22)) and
                                        (al_bool(al_num_eq(nth(1, head(r2)), d)) or al_bool(al_num_eq(nth(2, head(r2)), d)))
                                    )
                                )
                        )(head(head(r2)))
                        if pairp(r2)
                        else None
                    )
                    if al_num_eq(tail(cur_and), imm)
                    else None
                )
                if al_num_eq(head(cur_and), s)
                else None
            )
            if (not (cur_and is None))
            else None
        )
        if al_truthy(next_cmp_p):
            return xa_be_x64_peep_run_ex(r2, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
        else:
            cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
            am1 = cons(
                cons(d, cons(s, imm)),
                (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
            )
            sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
            km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
            return xa_be_x64_peep_run_ex(r2, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, cons(sym("logic"), d), back_m, edge_cm, cons(ins1, cons(ins, acc)))
    elif ((not (copy_m is None)) and
        al_truthy((
            lambda c1, c2:
                (
                    (al_bool((not (c1 is None))) and al_bool(al_num_eq(c1, s))) or
                    (al_bool((not (c2 is None))) and al_bool(al_num_eq(c2, d)))
                )
        )(xa_be_x64_peep_al_get(d, copy_m), xa_be_x64_peep_al_get(s, copy_m)))):
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif ((not al_num_eq(d, 4)) and
        (not al_num_eq(d, 5)) and
        numberp(sc) and
        al_truthy(xa_be_x64_i32_fits(sc)) and
        (not al_truthy(xa_be_x64_peep_feeds_fx_guard_p(d, r1, 4))) and
        (not al_truthy(xa_be_x64_peep_pred_copy_p(d, s, r1, copy_m, back_m)))):
        return xa_be_x64_peep_run_ex(cons([4, d, sc], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif ((not al_num_eq(d, 4)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(d, 5)) and
        (not al_num_eq(s, 5)) and
        pairp(r1) and
        (al_num_eq(head(head(r1)), 11) or al_num_eq(head(head(r1)), 12)) and
        al_num_eq(nth(1, head(r1)), d) and
        al_truthy((
            lambda disp:
                (
                    xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 16)
                    if al_truthy(xa_be_x64_i32_fits(disp))
                    else None
                )
        )((nth(2, head(r1)) if al_num_eq(head(head(r1)), 11) else al_wrap((0 - nth(2, head(r1)))))))):
        disp = (nth(2, head(r1)) if al_num_eq(head(head(r1)), 11) else al_wrap((0 - nth(2, head(r1)))))
        if al_num_eq(disp, 0):
            return xa_be_x64_peep_run_ex(cons(ins, tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            cm_post = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
            return xa_be_x64_peep_run_ex(cons([14, d, s, disp], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_post, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif ((not al_num_eq(d, 4)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(d, 5)) and
        (not al_num_eq(s, 5)) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 23) and
        al_num_eq(nth(1, head(r1)), d) and
        al_truthy((
            lambda raw_r2:
                (
                    lambda cm_d:
                        (
                            lambda r2:
                                (
                                    (
                                        (
                                            (
                                                (
                                                    xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)
                                                    if ((not al_num_eq((r2 & 7), 4)) or (not al_num_eq((s & 7), 4)))
                                                    else None
                                                )
                                                if (not al_num_eq(r2, 5))
                                                else None
                                            )
                                            if (not al_num_eq(r2, 4))
                                            else None
                                        )
                                        if (not al_num_eq(r2, d))
                                        else None
                                    )
                                    if (not al_num_eq(raw_r2, d))
                                    else None
                                )
                        )(xa_be_x64_peep_copy_root(raw_r2, cm_d, 4))
                )((None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None)))
        )(nth(2, head(r1))))):
        cm_d = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        r2 = xa_be_x64_peep_copy_root(nth(2, head(r1)), cm_d, 4)
        swp = al_bool(al_num_eq((r2 & 7), 4))
        lb = (r2 if al_truthy(swp) else s)
        li = (s if al_truthy(swp) else r2)
        return xa_be_x64_peep_run_ex(cons([148, d, lb, li, 0, 0], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif ((not al_num_eq(d, 4)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(d, 5)) and
        (not al_num_eq(s, 5)) and
        (not al_num_eq((s & 7), 4)) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 34) and
        al_num_eq(nth(1, head(r1)), d) and
        al_num_eq(nth(2, head(r1)), 1) and
        al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8))):
        return xa_be_x64_peep_run_ex(cons([148, d, s, s, 0, 0], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    else:
        cm0 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        cm1 = (
            cm0
            if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(s, 4) or al_num_eq(s, 5))
            else cons(cons(d, s), cm0)
        )
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))

# `(2 r base off)` load arm.
def xa_be_x64_peep_arm_2(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    r = head(tail(ins))
    base = nth(2, ins)
    off = nth(3, ins)
    sp_p = (al_bool(al_num_eq(base, 5)) and (al_bool((off < 0)) and al_bool((off >= safe_slot_min))))
    cached = (xa_be_x64_peep_al_get(off, slot_m) if (al_truthy(sp_p) and (not (slot_m is None))) else None)
    if ((not (cached is None)) and al_num_eq(cached, r)):
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    elif (not (cached is None)):
        return xa_be_x64_peep_run_ex(cons([1, r, cached], r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
    else:
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(r, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(r, and_m, None))
        sm0 = xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, (
            xa_be_x64_peep_al_del_slot_off(off, slot_m, None)
            if (al_truthy(sp_p) and (not (slot_m is None)))
            else slot_m
        ))
        sm1 = (cons(cons(off, r), sm0) if (al_truthy(sp_p) and (not al_num_eq(r, 5))) else sm0)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(r, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, r)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))

# `(5 cc tgt)` jcc arm.
def xa_be_x64_peep_arm_5(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    cc = head(tail(ins))
    tgt = nth(2, ins)
    jtbl_fn_p = (
        has_jtbl_p
        if al_truthy(has_jtbl_p)
        else al_or(
            (
                (
                    (lambda r0: (al_bool((not (r0 is None))) and al_bool((al_len(r0) > 0))))(back_m[2])
                    if (al_len(back_m) > 2)
                    else None
                )
                if vecp(back_m)
                else None
            ),
            lambda: (vecp(back_m) and (al_bool((al_len(back_m) > 4)) and al_bool((not (back_m[4] is None)))))
        )
    )
    st_jcc = (
        xa_be_x64_peep_static_jcc(cc, last_flags, const_m)
        if ((not al_truthy(jtbl_fn_p)) and al_truthy(xa_be_x64_peep_local_lbl_p(tgt)))
        else None
    )
    if al_eq(st_jcc, sym("not-taken")):
        acc1 = xa_be_x64_peep_trim_dead_cmp(acc, r1, tail(ref_m))
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, (last_flags if al_eq(acc1, acc) else None), back_m, edge_cm, acc1)
    elif al_eq(st_jcc, sym("taken")):
        if al_truthy(xa_be_x64_peep_leading_lbl_p(r1, tgt)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        else:
            ecm1 = xa_be_x64_peep_record_edge_ex(tgt, copy_m, slot_m, const_m, back_m, edge_cm)
            return xa_be_x64_peep_run_ex(xa_be_x64_peep_skip_dead_to_lbl(r1), ref_m, safe_slot_min, has_jtbl_p, None, None, None, None, None, back_m, ecm1, cons([7, tgt], acc))
    else:
        r1s = (r1 if al_truthy(has_jtbl_p) else xa_be_x64_peep_skip_unref_lbls(r1, ref_m))
        if al_truthy(xa_be_x64_peep_leading_lbl_p(r1, tgt)):
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc)
        elif (pairp(r1s) and
            al_num_eq(head(head(r1s)), 7) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(r1s)))) and
            al_truthy(xa_be_x64_peep_leading_lbl_p(tail(r1s), tgt))):
            bc = xa_be_x64_peep_branch_consts(cc, last_flags, const_m)
            tk_km = head(bc)
            fl_km = tail(bc)
            tgt2 = nth(1, head(r1s))
            inv = [5, xa_be_x64_invert_cc(cc), tgt2]
            drop_inv = xa_be_x64_peep_leading_lbl_p(tail(r1s), tgt2)
            ecm1 = (
                edge_cm
                if al_truthy(drop_inv)
                else xa_be_x64_peep_record_edge_ex(tgt2, copy_m, slot_m, fl_km, back_m, edge_cm)
            )
            return xa_be_x64_peep_run_ex(tail(r1s), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, (const_m if al_truthy(drop_inv) else tk_km), last_flags, back_m, ecm1, (acc if al_truthy(drop_inv) else cons(inv, acc)))
        else:
            bc = xa_be_x64_peep_branch_consts(cc, last_flags, const_m)
            tk_km = head(bc)
            fl_km = tail(bc)
            ecm1 = xa_be_x64_peep_record_edge_ex(tgt, copy_m, slot_m, tk_km, back_m, edge_cm)
            return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, fl_km, last_flags, back_m, ecm1, cons(ins, acc))

# `(14 d base disp)` lea-disp arm.
def xa_be_x64_peep_arm_14(ins, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    folded = (
        al_or(
            xa_be_x64_peep_fold_lea_copy(ins, r1),
            lambda: xa_be_x64_peep_fold_lea_load(ins, head(r1))
        )
        if pairp(r1)
        else None
    )
    if (not (folded is None)):
        r = nth(1, folded)
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(r, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(r, and_m, None))
        fp_esc = (
            al_bool(al_num_eq(head(folded), 148)) and
            (al_bool(al_num_eq(nth(2, folded), 5)) or al_bool(al_num_eq(nth(3, folded), 5)))
        )
        sm1 = (None if al_truthy(fp_esc) else xa_be_x64_peep_al_xfer_slot_reg(r, copy_m, slot_m))
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(r, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, r)
        return xa_be_x64_peep_run_ex(tail(r1), ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(folded, acc))
    elif (pairp(r1) and
        al_truthy((
            lambda d, base, ins1:
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            lambda sum_2:
                                                (
                                                    xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)
                                                    if al_truthy(xa_be_x64_i32_fits(sum_2))
                                                    else None
                                                )
                                        )((nth(3, ins) + (nth(2, ins1) if al_num_eq(head(ins1), 11) else al_wrap((0 - nth(2, ins1))))))
                                        if al_num_eq(nth(1, ins1), d)
                                        else None
                                    )
                                    if (al_num_eq(head(ins1), 11) or al_num_eq(head(ins1), 12))
                                    else None
                                )
                                if (not al_num_eq(base, 5))
                                else None
                            )
                            if (not al_num_eq(base, 4))
                            else None
                        )
                        if (not al_num_eq(d, 5))
                        else None
                    )
                    if (not al_num_eq(d, 4))
                    else None
                )
        )(head(tail(ins)), nth(2, ins), head(r1)))):
        d = head(tail(ins))
        base = nth(2, ins)
        ins1 = head(r1)
        sum_2 = (nth(3, ins) + (nth(2, ins1) if al_num_eq(head(ins1), 11) else al_wrap((0 - nth(2, ins1)))))
        if (al_num_eq(sum_2, 0) and al_num_eq(d, base)):
            return xa_be_x64_peep_run_ex(tail(r1), ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
        elif al_num_eq(sum_2, 0):
            cm_post = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
            return xa_be_x64_peep_run_ex(cons([1, d, base], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_post, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
        else:
            cm_post = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
            return xa_be_x64_peep_run_ex(cons([14, d, base, sum_2], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_post, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
    elif (pairp(r1) and
        al_num_eq(head(head(r1)), 23) and
        al_num_eq(nth(1, head(r1)), head(tail(ins))) and
        al_truthy((
            lambda d:
                (
                    lambda base:
                        (
                            lambda raw_r2:
                                (
                                    lambda cm_d:
                                        (
                                            lambda r2:
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8)
                                                                                    if ((not al_num_eq((r2 & 7), 4)) or (not al_num_eq((base & 7), 4)))
                                                                                    else None
                                                                                )
                                                                                if (not al_num_eq(r2, 5))
                                                                                else None
                                                                            )
                                                                            if (not al_num_eq(r2, 4))
                                                                            else None
                                                                        )
                                                                        if (not al_num_eq(r2, d))
                                                                        else None
                                                                    )
                                                                    if (not al_num_eq(raw_r2, d))
                                                                    else None
                                                                )
                                                                if (not al_num_eq(base, 5))
                                                                else None
                                                            )
                                                            if (not al_num_eq(base, 4))
                                                            else None
                                                        )
                                                        if (not al_num_eq(d, 5))
                                                        else None
                                                    )
                                                    if (not al_num_eq(d, 4))
                                                    else None
                                                )
                                        )(xa_be_x64_peep_copy_root(raw_r2, cm_d, 4))
                                )((None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None)))
                        )(nth(2, head(r1)))
                )(nth(2, ins))
        )(head(tail(ins))))):
        d = head(tail(ins))
        base = nth(2, ins)
        cm_d = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        r2 = xa_be_x64_peep_copy_root(nth(2, head(r1)), cm_d, 4)
        swp = al_bool(al_num_eq((r2 & 7), 4))
        lb = (r2 if al_truthy(swp) else base)
        li = (base if al_truthy(swp) else r2)
        return xa_be_x64_peep_run_ex(cons([148, d, lb, li, 0, nth(3, ins)], tail(r1)), ref_m, safe_slot_min, has_jtbl_p, cm_d, and_m, slot_m, const_m, None, back_m, edge_cm, acc)
    else:
        d = head(tail(ins))
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = (
            None
            if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) < 0))
            else xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        )
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        lf1 = xa_be_x64_peep_flags_on_def(last_flags, d)
        return xa_be_x64_peep_run_ex(r1, ref_m, safe_slot_min, has_jtbl_p, cm1, am1, sm1, km1, lf1, back_m, edge_cm, cons(ins, acc))

# R2/R3 post-liveness micro-peepholes (relocated from xa_be_x64_opts_b.aln to keep < 3000 LOC).
# True when `tgt` appears at the head of `xs` separated only by labels/alignment/NOP metadata.
# local
def xa_be_x64_pp_lead_lbl_p(xs, tgt):
    if (xs is None):
        return None
    elif (al_num_eq(head(head(xs)), 0) and al_equal(nth(1, head(xs)), tgt)):
        return True
    elif (al_num_eq(head(head(xs)), 0) or
        al_num_eq(head(head(xs)), 50) or
        al_num_eq(head(head(xs)), 51) or
        al_num_eq(head(head(xs)), 191)):
        return xa_be_x64_pp_lead_lbl_p(tail(xs), tgt)
    else:
        return None

# Collect referenced label keys across `ir` so `pp-try-r2` can safely skip unreferenced `(0 lbl)` labels between `jcc` and `jmp`.
# local
def xa_be_x64_pp_ref_lbls(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        m1 = (map_put(m, nth(2, ins), True) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (map_put(m, nth(1, ins), True) if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9) or al_num_eq(op, 47)) else (map_put(m, nth(2, ins), True) if (al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 180)) else (map_put(m, nth(1, ins), True) if al_num_eq(op, 17) else m))))
        return xa_be_x64_pp_ref_lbls(tail(xs), m1)

# Bail out of unref-label skipping whenever `ir` contains any jump table (47), RIP-relative/address-taken label
# reference (15/16/17/180), or debug location anchor (50).
# local
def xa_be_x64_pp_has_indirect_lbl_p(xs):
    if (xs is None):
        return None
    elif al_truthy((
        lambda op:
            (
                al_bool(al_num_eq(op, 47)) or
                (
                    al_bool(al_num_eq(op, 15)) or
                    (
                        al_bool(al_num_eq(op, 16)) or
                        (al_bool(al_num_eq(op, 17)) or (al_bool(al_num_eq(op, 180)) or al_bool(al_num_eq(op, 50))))
                    )
                )
            )
    )(head(head(xs)))):
        return True
    else:
        return xa_be_x64_pp_has_indirect_lbl_p(tail(xs))

# local
def xa_be_x64_pp_skip_unref(xs, ref_m):
    if ((xs is None) or (ref_m is None)):
        return xs
    elif (al_num_eq(head(head(xs)), 0) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))) and
        (not (nth(1, head(xs)) in ref_m))):
        return xa_be_x64_pp_skip_unref(tail(xs), ref_m)
    else:
        return xs

# R2 post-liveness micro-peepholes: returns `(cons rev-emitted rest)` or nil.
# Rules (15)-(16) strictly require full 128-bit `op 97` (`movupd-xm` load) and `op 152` (`movapd` move) for EVERY matched
# copy, preserving exact IEEE-754 operand order and 128-bit exit states.
# Rule (14) is restricted strictly to scalar `op 94` (`movsd`, never `152` `movapd`) so upper 64-bit lanes are never disturbed.
# `no-mv-ret-p` ONLY marks `rcx/r8` dead at `ret` inside `xa-be-x64-pp-r2-dead-wl` (`rax` and `rdx` stay live at `ret`);
# legacy helpers (`dead-at-lbl-p` / `overwrites-soon-sr-p`) always receive `nil`.
# Collect local label positions `lbl -> idx` and set of loop-header labels targeted by any backward jump
# so Rule 26 inverts `(5|6 cc L_out) (7|8 L_back)` whenever `L_back` is a backward loop edge (`pos(L_back) < cur`)
# and `L_out` is either forward (`pos(L_out) > cur`), an outer loop (`pos(L_out) < pos(L_back)`), or NOT a loop header!
# local
def xa_be_x64_pp_lbl_pos(xs, i: int, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_be_x64_pp_lbl_pos(tail(xs), al_wrap((i + 1)), (
            map_put(m, nth(1, ins), i)
            if (al_num_eq(head(ins), 0) and
                al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
                (not (nth(1, ins) in m)))
            else m
        ))

# local
def xa_be_x64_pp_bk_hdrs(xs, i: int, lpos_m, bm):
    if (xs is None):
        return bm
    else:
        ins = head(xs)
        op = head(ins)
        tgt = (nth(2, ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (nth(1, ins) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else None))
        p = (None if (tgt is None) else lpos_m.get(tgt))
        return xa_be_x64_pp_bk_hdrs(tail(xs), al_wrap((i + 1)), lpos_m, (map_put(bm, tgt, True) if (numberp(p) and (p < i)) else bm))

# R17-4: Pure Leaf Sub-CFG Shrink-Wrap Parser (called from `xa-be-x64-sw-collect-exits` in `xa_be_x64_opts_b.aln`).
# Validates a self-contained frameless leaf sub-CFG (0 calls, 0 traps, 0 rsp/rbp/callee-saved touches, only caller-saved
# pure ops, non-frame heap stores, internal local branches, and clean `(21)` epilogues) up to 48 blocks / 360 insns.
# local
def xa_be_x64_sw_leaf_reg_ok_p(r: int, forbid_m: int) -> bool:
    return (
        al_bool((r >= 0)) and
        (al_bool((r <= 15)) and al_bool(al_num_eq((al_wrap((1 << (r & 63))) & forbid_m), 0)))
    )

# Return the GPR read|write mask of a pure leaf-CFG op (GPR-only, zero SIMD/calls/traps/forbid-m), or -1.
# local
def xa_be_x64_sw_leaf_ins_rw(ins, forbid_m: int) -> int:
    op = head(ins)
    if (al_num_eq(op, 3) or al_num_eq(op, 39) or al_num_eq(op, 136) or al_num_eq(op, 144)):
        r1 = nth(1, ins)
        r3 = nth(3, ins)
        if (al_truthy(xa_be_x64_sw_leaf_reg_ok_p(r1, forbid_m)) and
            al_truthy(xa_be_x64_sw_leaf_reg_ok_p(r3, forbid_m))):
            return (al_wrap((1 << (r1 & 63))) | al_wrap((1 << (r3 & 63))))
        else:
            return -1
    elif (al_num_eq(op, 41) or
        al_num_eq(op, 43) or
        al_num_eq(op, 45) or
        al_num_eq(op, 188) or
        al_num_eq(op, 248)):
        r1 = nth(1, ins)
        r2 = nth(2, ins)
        r3 = nth(3, ins)
        if (al_truthy(xa_be_x64_sw_leaf_reg_ok_p(r1, forbid_m)) and
            al_truthy(xa_be_x64_sw_leaf_reg_ok_p(r2, forbid_m)) and
            al_truthy(xa_be_x64_sw_leaf_reg_ok_p(r3, forbid_m))):
            return (al_wrap((1 << (r1 & 63))) | (al_wrap((1 << (r2 & 63))) | al_wrap((1 << (r3 & 63)))))
        else:
            return -1
    else:
        pi = xa_be_x64_sw_pure_info(ins, True)
        if ((not (pi is None)) and
            al_num_eq((head(pi) & forbid_m), 0) and
            al_num_eq((tail(pi) & forbid_m), 0)):
            return (head(pi) | tail(pi))
        else:
            return -1

# local
def xa_be_x64_sw_leaf_blk(xs, rem: int, forbid_m: int, rwm: int, acc, succs):
    epi = xa_be_x64_sw_parse_epi(xs, 0)
    if ((not (epi is None)) and al_num_eq(head(epi), 21)):
        return [reverse(cons([21], acc)), succs, rem, rwm]
    elif ((xs is None) or (rem <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            if al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))):
                return [reverse(cons([7, nth(1, ins)], acc)), cons(nth(1, ins), succs), rem, rwm]
            else:
                return None
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            if al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))):
                return [reverse(cons([7, nth(1, ins)], acc)), cons(nth(1, ins), succs), al_wrap((rem - 1)), rwm]
            else:
                return None
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            if al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins))):
                return xa_be_x64_sw_leaf_blk(tail(xs), al_wrap((rem - 1)), forbid_m, rwm, cons([5, nth(1, ins), nth(2, ins)], acc), cons(nth(2, ins), succs))
            else:
                return None
        elif (al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_sw_leaf_blk(tail(xs), al_wrap((rem - 1)), forbid_m, rwm, acc, succs)
        else:
            irw = xa_be_x64_sw_leaf_ins_rw(ins, forbid_m)
            if (irw >= 0):
                return xa_be_x64_sw_leaf_blk(tail(xs), al_wrap((rem - 1)), forbid_m, (rwm | irw), cons(ins, acc), succs)
            else:
                return None

# local
def xa_be_x64_sw_leaf_wl(wl, tails, brem: int, irem: int, forbid_m: int, rwm: int, ord, bm):
    if (wl is None):
        return [sym("leaf-cfg"), reverse(ord), bm, rwm]
    elif (head(wl) in bm):
        return xa_be_x64_sw_leaf_wl(tail(wl), tails, brem, irem, forbid_m, rwm, ord, bm)
    elif (brem <= 0):
        return None
    else:
        lbl = head(wl)
        tl = tails.get(lbl)
        if (tl is None):
            return None
        else:
            br = xa_be_x64_sw_leaf_blk(tl, irem, forbid_m, rwm, None, None)
            if (br is None):
                return None
            else:
                return xa_be_x64_sw_leaf_wl(xa_rev_prepend(nth(1, br), tail(wl)), tails, al_wrap((brem - 1)), nth(2, br), forbid_m, nth(3, br), cons(lbl, ord), map_put(bm, lbl, nth(0, br)))

# Parse a SysV-only pure leaf sub-CFG (disabled on Win64 where rsi/rdi/xmm6..15 are callee-saved; GPR-only).
def xa_be_x64_sw_parse_leaf_cfg(root_lbl, tails, forbid_m: int, win64_p):
    if (al_truthy(win64_p) or (tails is None) or (not (root_lbl in tails))):
        return None
    else:
        return xa_be_x64_sw_leaf_wl([root_lbl], tails, 48, 360, (61496 | forbid_m), 0, None, {})

# Convenience entry point indexing `ir` via `xa-be-x64-sw-local-tails` before `xa-be-x64-sw-parse-leaf-cfg`.
def xa_be_x64_sw_parse_leaf_cfg_ir(root_lbl, ir, forbid_m: int, win64_p):
    return xa_be_x64_sw_parse_leaf_cfg(root_lbl, xa_be_x64_sw_local_tails(ir, {}), forbid_m, win64_p)

# local
def xa_be_x64_sw_leaf_rmap(ord, cmod, m):
    if (ord is None):
        return cons(m, cmod)
    else:
        lp = xa_cmod_label(".Lsw_", cmod)
        return xa_be_x64_sw_leaf_rmap(tail(ord), tail(lp), map_put(m, head(ord), head(lp)))

# local
def xa_be_x64_sw_leaf_rw_blk(xs, rm, acc):
    if (xs is None):
        return acc
    else:
        ins = head(xs)
        op = head(ins)
        ni = ([5, nth(1, ins), rm.get(nth(2, ins))] if (al_num_eq(op, 5) and (nth(2, ins) in rm)) else ([7, rm.get(nth(1, ins))] if (al_num_eq(op, 7) and (nth(1, ins) in rm)) else ins))
        return xa_be_x64_sw_leaf_rw_blk(tail(xs), rm, cons(ni, acc))

# local
def xa_be_x64_sw_leaf_emit_loop(ord, bm, rm, acc):
    if (ord is None):
        return acc
    else:
        lbl = head(ord)
        nlbl = rm.get(lbl)
        return xa_be_x64_sw_leaf_emit_loop(tail(ord), bm, rm, xa_be_x64_sw_leaf_rw_blk(bm.get(lbl), rm, cons([0, nlbl], acc)))

def xa_be_x64_sw_emit_leaf_cfg(spec, slbl, cmod, stubs_acc):
    ord = nth(1, spec)
    bm = nth(2, spec)
    rr = xa_be_x64_sw_leaf_rmap(tail(ord), cmod, map_put({}, head(ord), slbl))
    return cons(xa_be_x64_sw_leaf_emit_loop(ord, bm, head(rr), stubs_acc), tail(rr))

# Collect 32-bit store displacements `(136 base disp val)` and `(43 base idx val [disp])` so Rule 24 skips
# `movsxd-rm32` (`op 261`) on fields written in the same function (preventing Zen 4 STLF replay stalls on
# sign-extending loads forwarding from 32-bit stores while preserving `op 261` on read-only fields).
# local
def xa_be_x64_pp_st32_disps(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        return xa_be_x64_pp_st32_disps(tail(xs), (map_put(m, nth(2, ins), True) if al_num_eq(op, 136) else (map_put(m, xa_idx_disp(ins), True) if al_num_eq(op, 43) else m)))

# Rule 24 helper: fuse `(135 t base disp)` + `(145 32 d t)` -> `(261 d base disp)` (`movsxd r64, dword [base+disp]`)
# when `disp` is not written by a 32-bit store in the function (avoids store-to-load forwarding replay stalls) and
# `base != 5` (`%rbp`), preserving Wave 4A-3 C-stack `raw-i32` `(135 t 5 disp) + (145 32 d t)` load pairs.
# local
def xa_be_x64_pp_try_movsxd_rm32(ins, r1, lt_m, st32_m, no_mv_ret_p):
    if ((not pairp(r1)) or
        al_num_eq(nth(2, ins), 5) or
        ((not (st32_m is None)) and (nth(3, ins) in st32_m))):
        return None
    else:
        nx = head(r1)
        t0 = nth(1, ins)
        if (al_num_eq(head(nx), 145) and
            al_num_eq(nth(1, nx), 32) and
            al_num_eq(nth(3, nx), t0) and
            (not al_num_eq(t0, 4)) and
            (not al_num_eq(t0, 5)) and
            (not al_num_eq(nth(2, nx), 4)) and
            (not al_num_eq(nth(2, nx), 5)) and
            (al_num_eq(nth(2, nx), t0) or
                al_truthy(xa_be_x64_pp_r2_dead_sr_p(t0, tail(r1), lt_m, no_mv_ret_p, 96)))):
            return cons([[261, nth(2, nx), nth(2, ins), nth(3, ins)]], tail(r1))
        else:
            return None

# Compute `(M+1)`-bit membership mask for `{v in 0..M : (v ^ k) < c}` (`M in {7, 15}`).
# local
def xa_be_x64_pp_bt_lowmask(v: int, m: int, k: int, c: int, acc: int) -> int:
    if (v > m):
        return acc
    else:
        return xa_be_x64_pp_bt_lowmask(al_wrap((v + 1)), m, k, c, ((acc | al_wrap((1 << (v & 63)))) if ((v ^ k) < c) else acc))

# Rule (28) helper: collapse small-modulus bitset membership test
#   `(1 t s); (31 t M); [(33 t K)]; (10 t C); (5|6 "b"|"ae" L)` (`M in {7, 15}`, `t != s`, `t` dead on both edges,
#   flags dead on both edges!) -> `(4 t mask64); (263 t s); (5 cc' L)` (`bt r64, r64` wraps mod 64, so replicating
#   the `(M+1)`-bit mask across all 64 bits is bit-exact for ALL 2^64 signed/unsigned values of `s`, eliminates
#   the 3-cycle serial `mov -> and -> xor -> cmp` chain, and never modifies `s`!).
# local
def xa_be_x64_pp_try_bt_mask(ins, r1, lt_m, no_mv_ret_p):
    t0 = nth(1, ins)
    s0 = nth(2, ins)
    if (al_num_eq(t0, s0) or
        al_num_eq(t0, 4) or
        al_num_eq(t0, 5) or
        al_num_eq(s0, 4) or
        al_num_eq(s0, 5) or
        (not pairp(r1))):
        return None
    else:
        i1 = head(r1)
        r2 = tail(r1)
        if (not (al_num_eq(head(i1), 31) and
            al_num_eq(nth(1, i1), t0) and
            (al_equal(nth(2, i1), 7) or al_equal(nth(2, i1), 15)) and
            pairp(r2))):
            return None
        else:
            m = nth(2, i1)
            has_x = (
                al_bool(al_num_eq(head(head(r2)), 33)) and
                (
                    al_bool(al_num_eq(nth(1, head(r2)), t0)) and
                    (
                        numberp(nth(2, head(r2))) and
                        (al_bool((nth(2, head(r2)) >= 0)) and al_bool((nth(2, head(r2)) <= m)))
                    )
                )
            )
            k = (nth(2, head(r2)) if al_truthy(has_x) else 0)
            r3 = (tail(r2) if al_truthy(has_x) else r2)
            if (not (pairp(r3) and pairp(tail(r3)))):
                return None
            else:
                ci = head(r3)
                ji = head(tail(r3))
                rest = tail(tail(r3))
                if (not (al_num_eq(head(ci), 10) and
                    al_num_eq(nth(1, ci), t0) and
                    numberp(nth(2, ci)) and
                    (nth(2, ci) >= 1) and
                    (nth(2, ci) <= m) and
                    (al_num_eq(head(ji), 5) or al_num_eq(head(ji), 6)) and
                    (al_equal(nth(1, ji), "b") or al_equal(nth(1, ji), "ae")) and
                    al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ji))))):
                    return None
                else:
                    tgt = nth(2, ji)
                    tl = lt_m.get(tgt)
                    cc = nth(1, ji)
                    ml = xa_be_x64_pp_bt_lowmask(0, m, k, nth(2, ci), 0)
                    full = (255 if al_num_eq(m, 7) else 65535)
                    lim = (16 if al_num_eq(m, 7) else 4096)
                    mul = (72340172838076673 if al_num_eq(m, 7) else 281479271743489)
                    inv = (ml ^ full)
                    use_inv = (al_bool((ml >= lim)) and al_bool((inv < lim)))
                    fits = (True if (ml < lim) else use_inv)
                    if (al_truthy(fits) and
                        (not (tl is None)) and
                        al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, 16)) and
                        al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)) and
                        al_truthy(xa_be_x64_pp_r2_dead_sr_p(t0, rest, lt_m, no_mv_ret_p, 64)) and
                        al_truthy(xa_be_x64_pp_r2_dead_sr_p(t0, tl, lt_m, no_mv_ret_p, 64))):
                        mask64 = al_wrap(((inv if al_truthy(use_inv) else ml) * mul))
                        ncc = (xa_be_x64_invert_cc(cc) if al_truthy(use_inv) else cc)
                        return cons([[5, ncc, tgt], [263, t0, s0], [4, t0, mask64]], rest)
                    else:
                        return None

# Rule (29) helper: fold `(1 r s); [optional store reading s, not touching r]; (10|22|28 cmp using r)` when `r` is dead
# after `cmp` -> drop `(1 r s)` and substitute `s` into `cmp` (kills `mov %r13,%r14; cmp %r9,%r14` and `mov; store; cmp`!).
# local
def xa_be_x64_pp_try_mov_st_cmp(ins, r1, lt_m, no_mv_ret_p):
    r = nth(1, ins)
    s = nth(2, ins)
    if (al_num_eq(r, s) or
        al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        al_num_eq(s, 4) or
        al_num_eq(s, 5) or
        (not pairp(r1))):
        return None
    else:
        i1 = head(r1)
        op1 = head(i1)
        if (((al_num_eq(op1, 10) and al_num_eq(nth(1, i1), r)) or
                ((al_num_eq(op1, 22) or al_num_eq(op1, 28)) and
                    (al_num_eq(nth(1, i1), r) or al_num_eq(nth(2, i1), r)))) and
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, tail(r1), lt_m, no_mv_ret_p, 64))):
            nci = (
                [10, s, nth(2, i1)]
                if al_num_eq(op1, 10)
                else [
                    op1,
                    (s if al_num_eq(nth(1, i1), r) else nth(1, i1)),
                    (s if al_num_eq(nth(2, i1), r) else nth(2, i1))
                ]
            )
            return cons([nci], tail(r1))
        elif (not pairp(tail(r1))):
            return None
        else:
            st = i1
            sop = op1
            ci = head(tail(r1))
            cop = head(ci)
            rest = tail(tail(r1))
            if (((al_num_eq(sop, 43) and
                        (not al_num_eq(nth(1, st), r)) and
                        (not al_num_eq(nth(2, st), r)) and
                        (not al_num_eq(nth(3, st), r))) or
                    (al_num_eq(sop, 136) and (not al_num_eq(nth(1, st), r)) and (not al_num_eq(nth(3, st), r)))) and
                ((al_num_eq(cop, 10) and al_num_eq(nth(1, ci), r)) or
                    ((al_num_eq(cop, 22) or al_num_eq(cop, 28)) and
                        (al_num_eq(nth(1, ci), r) or al_num_eq(nth(2, ci), r)))) and
                al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, rest, lt_m, no_mv_ret_p, 64))):
                nci = (
                    [10, s, nth(2, ci)]
                    if al_num_eq(cop, 10)
                    else [
                        cop,
                        (s if al_num_eq(nth(1, ci), r) else nth(1, ci)),
                        (s if al_num_eq(nth(2, ci), r) else nth(2, ci))
                    ]
                )
                return cons([nci, st], rest)
            else:
                return None

# Rule (30) helper: same-address 32-bit store-to-load forwarding `(43 b i s [d]); (42|120 dst b i [d])` ->
# `(43 b i s [d]); (56 dst s) | (145 32 dst s)` (and constant-offset `(136 b d s); (135|261 dst b d)`),
# eliminating 5-cycle Zen 4 STLF stalls (including post-`dup-back-edges` header reloads) with bit-exact 32-bit ext!
# local
def xa_be_x64_pp_try_st32_fwd(ins, op: int, r1, lt_m, no_mv_ret_p):
    if (not pairp(r1)):
        return None
    else:
        nx = head(r1)
        nop = head(nx)
        if (al_num_eq(op, 43) and
            (al_num_eq(nop, 42) or al_num_eq(nop, 120)) and
            al_num_eq(nth(2, nx), nth(1, ins)) and
            al_num_eq(nth(3, nx), nth(2, ins)) and
            al_equal(xa_idx_disp(nx), xa_idx_disp(ins)) and
            (not al_num_eq(nth(1, nx), 4)) and
            (not al_num_eq(nth(1, nx), 5))):
            fwd = (
                [56, nth(1, nx), nth(3, ins)]
                if (al_num_eq(nop, 42) or
                    al_truthy(xa_be_x64_pp_hi32_dead_wl(nth(1, nx), tail(r1), None, {}, lt_m, no_mv_ret_p, 128)))
                else [145, 32, nth(1, nx), nth(3, ins)]
            )
            return cons([fwd, ins], tail(r1))
        elif (al_num_eq(op, 136) and
            (al_num_eq(nop, 135) or al_num_eq(nop, 261)) and
            al_num_eq(nth(2, nx), nth(1, ins)) and
            al_equal(nth(3, nx), nth(2, ins)) and
            (not al_num_eq(nth(1, nx), 4)) and
            (not al_num_eq(nth(1, nx), 5))):
            fwd = (
                [56, nth(1, nx), nth(3, ins)]
                if (al_num_eq(nop, 135) or
                    al_truthy(xa_be_x64_pp_hi32_dead_wl(nth(1, nx), tail(r1), None, {}, lt_m, no_mv_ret_p, 128)))
                else [145, 32, nth(1, nx), nth(3, ins)]
            )
            return cons([fwd, ins], tail(r1))
        else:
            return None

# Rules (25), (26), (27), (28), (29), & (30) helper:
#   (25) Fold self-compare dead branch `(22 r r) (5|6 cc L)`.
#   (26) Invert loop-backedge branch `(5|6 cc L_out) (7|8 L_back)` to favor inner backward loop edge.
#   (27) Fold `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` where `{k1,k2}=={0,1}`, `cmp` does not touch `d`,
#        and `t` & flags are dead after `cmovcc` -> `cmp; (140 cc' d); (141 d)` (`setcc` + `movzx`, freeing `t`!).
#   (30) Same-address 32-bit store-to-load forwarding across `(43)->(42|120)` and `(136)->(135|261)`.
# local
def xa_be_x64_pp_try_r25_26(ins, op: int, r1, lt_m, lpos_m, cur_i: int, no_mv_ret_p):
    if (al_num_eq(op, 43) or al_num_eq(op, 136)):
        return xa_be_x64_pp_try_st32_fwd(ins, op, r1, lt_m, no_mv_ret_p)
    elif (al_num_eq(op, 1) and pairp(r1) and al_num_eq(head(head(r1)), 31)):
        return xa_be_x64_pp_try_bt_mask(ins, r1, lt_m, no_mv_ret_p)
    elif (al_num_eq(op, 1) and
        pairp(r1) and
        al_truthy((
            lambda o1:
                (
                    al_bool(al_num_eq(o1, 10)) or
                    (
                        al_bool(al_num_eq(o1, 22)) or
                        (al_bool(al_num_eq(o1, 28)) or (al_bool(al_num_eq(o1, 43)) or al_bool(al_num_eq(o1, 136))))
                    )
                )
        )(head(head(r1))))):
        return xa_be_x64_pp_try_mov_st_cmp(ins, r1, lt_m, no_mv_ret_p)
    elif (al_num_eq(op, 4) and
        (al_equal(nth(2, ins), 0) or al_equal(nth(2, ins), 1)) and
        (not al_num_eq(nth(1, ins), 4)) and
        (not al_num_eq(nth(1, ins), 5)) and
        pairp(r1) and
        pairp(tail(r1)) and
        pairp(tail(tail(r1))) and
        al_truthy((
            lambda d:
                (
                    lambda k1:
                        (
                            lambda ci:
                                (
                                    lambda cop:
                                        (
                                            lambda ti:
                                                (
                                                    lambda mi:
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
                                                                                                            xa_be_x64_pp_r2_dead_sr_p(nth(1, ti), tail(tail(tail(r1))), lt_m, no_mv_ret_p, 64)
                                                                                                            if al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(tail(tail(r1))), 16))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(xa_be_x64_invertible_cc_p(nth(1, mi)))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_num_eq(nth(3, mi), nth(1, ti))
                                                                                                    else None
                                                                                                )
                                                                                                if al_num_eq(nth(2, mi), d)
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(head(mi), 76)
                                                                                            else None
                                                                                        )
                                                                                        if al_equal(nth(2, ti), (1 if al_num_eq(k1, 0) else 0))
                                                                                        else None
                                                                                    )
                                                                                    if (not al_num_eq(nth(1, ti), 5))
                                                                                    else None
                                                                                )
                                                                                if (not al_num_eq(nth(1, ti), 4))
                                                                                else None
                                                                            )
                                                                            if (not al_num_eq(nth(1, ti), d))
                                                                            else None
                                                                        )
                                                                        if al_num_eq(head(ti), 4)
                                                                        else None
                                                                    )
                                                                    if (al_num_eq(cop, 10) or (not al_num_eq(nth(2, ci), d)))
                                                                    else None
                                                                )
                                                                if (not al_num_eq(nth(1, ci), d))
                                                                else None
                                                            )
                                                            if (al_num_eq(cop, 10) or al_num_eq(cop, 22) or al_num_eq(cop, 28))
                                                            else None
                                                        )
                                                )(nth(2, r1))
                                        )(nth(1, r1))
                                )(head(ci))
                        )(nth(0, r1))
                )(nth(2, ins))
        )(nth(1, ins)))):
        d = nth(1, ins)
        k1 = nth(2, ins)
        ci = nth(0, r1)
        cc = nth(1, nth(2, r1))
        ncc = (cc if al_num_eq(k1, 0) else xa_be_x64_invert_cc(cc))
        return cons([[141, d], [140, ncc, d], ci], tail(tail(tail(r1))))
    elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
        pairp(r1) and
        al_equal(head(r1), [51]) and
        pairp(tail(r1)) and
        al_num_eq(head(head(tail(r1))), 0)):
        return cons([ins], tail(r1))
    elif (al_num_eq(op, 22) and
        al_num_eq(nth(1, ins), nth(2, ins)) and
        pairp(r1) and
        al_truthy((
            lambda nx:
                (
                    (
                        (
                            (
                                lambda tl:
                                    (xa_be_x64_pp_r2_flags_dead_p(tl, 16) if (not (tl is None)) else None)
                            )(lt_m.get(nth(2, nx)))
                            if al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(r1), 16))
                            else None
                        )
                        if al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, nx)))
                        else None
                    )
                    if (al_num_eq(head(nx), 5) or al_num_eq(head(nx), 6))
                    else None
                )
        )(head(r1)))):
        cc = nth(1, head(r1))
        tgt = nth(2, head(r1))
        if (al_equal(cc, "ne") or
            al_equal(cc, "l") or
            al_equal(cc, "g") or
            al_equal(cc, "b") or
            al_equal(cc, "a")):
            return cons(None, tail(r1))
        elif (al_equal(cc, "e") or
            al_equal(cc, "le") or
            al_equal(cc, "ge") or
            al_equal(cc, "be") or
            al_equal(cc, "ae")):
            return cons([[7, tgt]], tail(r1))
        else:
            return None
    elif ((not (lpos_m is None)) and
        (al_num_eq(op, 5) or al_num_eq(op, 6)) and
        al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins))) and
        pairp(r1) and
        (al_num_eq(head(head(r1)), 7) or al_num_eq(head(head(r1)), 8)) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins))) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(r1)))) and
        al_truthy((
            lambda pm:
                (
                    lambda bm:
                        (
                            lambda p_out:
                                (
                                    lambda p_bk:
                                        (
                                            (
                                                (
                                                    (
                                                        True
                                                        if (p_out > cur_i)
                                                        else (
                                                            True
                                                            if (p_out < p_bk)
                                                            else (
                                                                True
                                                                if (not (nth(2, ins) in bm))
                                                                else (
                                                                    (
                                                                        lambda ot:
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (lambda po2: (numberp(po2) and al_bool((po2 < p_bk))))(pm.get(nth(1, head(tail(ot)))))
                                                                                        if (al_num_eq(head(head(tail(ot))), 7) or al_num_eq(head(head(tail(ot))), 8))
                                                                                        else None
                                                                                    )
                                                                                    if pairp(tail(ot))
                                                                                    else None
                                                                                )
                                                                                if pairp(ot)
                                                                                else None
                                                                            )
                                                                    )(lt_m.get(nth(2, ins)))
                                                                    if (p_bk < p_out)
                                                                    else None
                                                                )
                                                            )
                                                        )
                                                    )
                                                    if (p_bk < cur_i)
                                                    else None
                                                )
                                                if numberp(p_bk)
                                                else None
                                            )
                                            if numberp(p_out)
                                            else None
                                        )
                                )(pm.get(nth(1, head(r1))))
                        )(pm.get(nth(2, ins)))
                )(tail(lpos_m))
        )(head(lpos_m)))):
        return cons([[7, nth(2, ins)], [5, xa_be_x64_invert_cc(nth(1, ins)), nth(1, head(r1))]], tail(r1))
    else:
        return None

def xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, st32_m, lpos_m, cur_i: int, no_mv_ret_p):
    op = head(ins)
    m25 = xa_be_x64_pp_try_r25_26(ins, op, r1, lt_m, lpos_m, cur_i, no_mv_ret_p)
    if (not (m25 is None)):
        return m25
    elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
        al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins))) and
        al_truthy((
            lambda r1s:
                (
                    (
                        (
                            xa_be_x64_pp_lead_lbl_p(tail(r1s), nth(2, ins))
                            if al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(r1s))))
                            else None
                        )
                        if (al_num_eq(head(head(r1s)), 7) or al_num_eq(head(head(r1s)), 8))
                        else None
                    )
                    if pairp(r1s)
                    else None
                )
        )(xa_be_x64_pp_skip_unref(r1, ref_m)))):
        r1s = xa_be_x64_pp_skip_unref(r1, ref_m)
        return cons([[5, xa_be_x64_invert_cc(nth(1, ins)), nth(1, head(r1s))]], tail(r1s))
    elif (al_num_eq(op, 94) and
        pairp(r1) and
        (al_num_eq(head(head(r1)), 90) or al_num_eq(head(head(r1)), 262)) and
        al_num_eq(nth(1, head(r1)), nth(1, ins)) and
        al_num_eq(nth(2, head(r1)), nth(1, ins))):
        return cons(
            [
                (
                    [262, nth(1, ins), nth(2, ins), nth(3, head(r1))]
                    if al_num_eq(head(head(r1)), 262)
                    else [90, nth(1, ins), nth(2, ins)]
                )
            ],
            tail(r1)
        )
    elif (al_num_eq(op, 152) and
        (not al_num_eq(nth(1, ins), nth(2, ins))) and
        pairp(r1) and
        (al_num_eq(head(head(r1)), 90) or al_num_eq(head(head(r1)), 262)) and
        al_num_eq(nth(1, head(r1)), nth(1, ins)) and
        al_num_eq(nth(2, head(r1)), nth(1, ins)) and
        al_truthy(xa_be_x64_pp_xmm_hi_dead_m(al_wrap((1 << (nth(1, ins) & 63))), tail(r1), 32))):
        return cons(
            [
                (
                    [262, nth(1, ins), nth(2, ins), nth(3, head(r1))]
                    if al_num_eq(head(head(r1)), 262)
                    else [90, nth(1, ins), nth(2, ins)]
                )
            ],
            tail(r1)
        )
    elif ((al_num_eq(op, 97) or al_num_eq(op, 95)) and
        (not al_num_eq(nth(1, ins), 15)) and
        (not (al_num_eq(nth(2, ins), 5) and numberp(nth(3, ins)) and (nth(3, ins) >= 16))) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 152) and
        al_num_eq(nth(1, head(r1)), 15) and
        al_num_eq(nth(2, head(r1)), nth(1, ins)) and
        pairp(tail(r1)) and
        al_num_eq(head(head(tail(r1))), 152) and
        al_num_eq(nth(1, head(tail(r1))), nth(1, ins)) and
        (not al_num_eq(nth(2, head(tail(r1))), 15)) and
        (not al_num_eq(nth(2, head(tail(r1))), nth(1, ins))) and
        pairp(tail(tail(r1))) and
        al_num_eq(nth(1, head(tail(tail(r1)))), nth(1, ins)) and
        al_num_eq(nth(2, head(tail(tail(r1)))), 15) and
        al_truthy((
            lambda xo:
                (
                    (
                        al_bool(al_num_eq(xo, 86)) or
                        (
                            al_bool(al_num_eq(xo, 87)) or
                            (
                                al_bool(al_num_eq(xo, 88)) or
                                (
                                    al_bool(al_num_eq(xo, 89)) or
                                    (
                                        al_bool(al_num_eq(xo, 99)) or
                                        (al_bool(al_num_eq(xo, 100)) or (al_bool(al_num_eq(xo, 194)) or al_bool(al_num_eq(xo, 208))))
                                    )
                                )
                            )
                        )
                    )
                    if al_num_eq(op, 97)
                    else (
                        al_bool(al_num_eq(xo, 86)) or
                        (al_bool(al_num_eq(xo, 87)) or (al_bool(al_num_eq(xo, 88)) or al_bool(al_num_eq(xo, 89))))
                    )
                )
        )(head(head(tail(tail(r1))))))):
        return cons([[op, 15, nth(2, ins), nth(3, ins)]], tail(r1))
    elif (al_num_eq(op, 152) and
        al_num_eq(nth(1, ins), 15) and
        (not al_num_eq(nth(2, ins), 15)) and
        pairp(r1) and
        al_equal(head(r1), [101, 15, 15]) and
        (not (xa_be_x64_pp_drop_dup_x15(nth(2, ins), tail(r1), 6, None) is None))):
        m = xa_be_x64_pp_drop_dup_x15(nth(2, ins), tail(r1), 6, None)
        return cons(xa_append_fast(head(m), [[101, 15, 15], ins]), tail(m))
    elif (al_num_eq(op, 152) and
        (not al_num_eq(nth(1, ins), 15)) and
        (not al_num_eq(nth(2, ins), 15)) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 101) and
        al_num_eq(nth(1, head(r1)), nth(1, ins)) and
        al_num_eq(nth(2, head(r1)), nth(1, ins)) and
        pairp(tail(r1)) and
        al_num_eq(head(head(tail(r1))), 152) and
        al_num_eq(nth(1, head(tail(r1))), 15) and
        al_num_eq(nth(2, head(tail(r1))), nth(1, ins)) and
        pairp(tail(tail(r1))) and
        al_num_eq(head(head(tail(tail(r1)))), 152) and
        al_num_eq(nth(1, head(tail(tail(r1)))), nth(1, ins)) and
        (not al_num_eq(nth(2, head(tail(tail(r1)))), 15)) and
        (not al_num_eq(nth(2, head(tail(tail(r1)))), nth(1, ins))) and
        pairp(tail(tail(tail(r1)))) and
        al_num_eq(head(head(tail(tail(tail(r1))))), 100) and
        al_num_eq(nth(1, head(tail(tail(tail(r1))))), nth(1, ins)) and
        al_num_eq(nth(2, head(tail(tail(tail(r1))))), 15)):
        return cons([[101, 15, 15], [152, 15, nth(2, ins)]], tail(tail(r1)))
    elif (al_num_eq(op, 145) and
        al_num_eq(nth(1, ins), 32) and
        pairp(r1) and
        al_equal(head(r1), [145, 32, nth(2, ins), nth(2, ins)])):
        return cons([ins], tail(r1))
    elif ((al_num_eq(op, 120) or (al_num_eq(op, 145) and al_num_eq(nth(1, ins), 32))) and
        pairp(r1) and
        al_truthy((
            lambda d:
                (
                    (
                        al_bool(al_num_eq(head(head(r1)), 145)) and
                        (al_bool(al_num_eq(nth(1, head(r1)), 32)) and al_bool(al_num_eq(nth(3, head(r1)), d)))
                    ) or
                    (
                        (al_bool(al_num_eq(head(head(r1)), 3)) or al_bool(al_num_eq(head(head(r1)), 136))) and
                        (
                            pairp(tail(r1)) and
                            (
                                al_bool(al_num_eq(head(head(tail(r1))), 145)) and
                                (
                                    al_bool(al_num_eq(nth(1, head(tail(r1))), 32)) and
                                    al_bool(al_num_eq(nth(3, head(tail(r1))), d))
                                )
                            )
                        )
                    )
                )
        )((nth(1, ins) if al_num_eq(op, 120) else nth(2, ins))))):
        d = (nth(1, ins) if al_num_eq(op, 120) else nth(2, ins))
        if al_num_eq(head(head(r1)), 145):
            return xa_be_x64_pp_try_fold_sext32_after(ins, head(r1), tail(r1), lt_m, no_mv_ret_p)
        else:
            st = head(r1)
            nx = head(tail(r1))
            d2 = nth(2, nx)
            r3 = tail(tail(r1))
            if al_num_eq(d2, d):
                return cons([st, ins], r3)
            else:
                return cons([[1, d2, d], st, ins], r3)
    elif (al_num_eq(op, 135) and
        (not (al_num_eq(nth(2, ins), 5) and (nth(3, ins) >= 16))) and
        pairp(r1) and
        al_equal(head(r1), [145, 32, nth(1, ins), nth(1, ins)]) and
        pairp(tail(r1))):
        return al_or(
            xa_be_x64_pp_try_drop_sext32(ins, tail(r1), lt_m, no_mv_ret_p),
            lambda: xa_be_x64_pp_try_movsxd_rm32(ins, r1, lt_m, st32_m, no_mv_ret_p)
        )
    elif (al_num_eq(op, 1) and
        (not al_num_eq(nth(1, ins), nth(2, ins))) and
        pairp(r1) and
        al_equal(head(r1), [61, nth(1, ins)]) and
        pairp(tail(r1)) and
        al_equal(head(tail(r1)), [28, nth(2, ins), nth(2, ins)]) and
        pairp(tail(tail(r1))) and
        al_num_eq(head(head(tail(tail(r1)))), 140) and
        (al_equal(nth(1, head(tail(tail(r1)))), "s") or al_equal(nth(1, head(tail(tail(r1)))), "l")) and
        al_truthy((
            lambda neg:
                (
                    lambda x:
                        (
                            lambda c:
                                (
                                    lambda r4:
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
                                                                                lambda dst:
                                                                                    (
                                                                                        lambda r7:
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        xa_be_x64_pp_r2_dead_p(neg, tail(r7), lt_m, 40)
                                                                                                                        if al_truthy(xa_be_x64_pp_r2_dead_p(c, tail(r7), lt_m, 40))
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(r7), 16))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_equal(head(r7), [76, "ne", dst, neg])
                                                                                                                else None
                                                                                                            )
                                                                                                            if pairp(r7)
                                                                                                            else None
                                                                                                        )
                                                                                                        if (not al_num_eq(dst, c))
                                                                                                        else None
                                                                                                    )
                                                                                                    if (not al_num_eq(dst, neg))
                                                                                                    else None
                                                                                                )
                                                                                                if (not al_num_eq(dst, x))
                                                                                                else None
                                                                                            )
                                                                                    )(tail(tail(tail(r4))))
                                                                            )(nth(1, head(tail(tail(r4)))))
                                                                            if al_num_eq(nth(2, head(tail(tail(r4)))), x)
                                                                            else None
                                                                        )
                                                                        if al_num_eq(head(head(tail(tail(r4)))), 1)
                                                                        else None
                                                                    )
                                                                    if pairp(tail(tail(r4)))
                                                                    else None
                                                                )
                                                                if al_equal(head(tail(r4)), [28, c, c])
                                                                else None
                                                            )
                                                            if pairp(tail(r4))
                                                            else None
                                                        )
                                                        if al_equal(head(r4), [141, c])
                                                        else None
                                                    )
                                                    if pairp(r4)
                                                    else None
                                                )
                                                if (not al_num_eq(c, neg))
                                                else None
                                            )
                                            if (not al_num_eq(c, x))
                                            else None
                                        )
                                )(tail(tail(tail(r1))))
                        )(nth(2, head(tail(tail(r1)))))
                )(nth(2, ins))
        )(nth(1, ins)))):
        x = nth(2, ins)
        r4 = tail(tail(tail(r1)))
        dst = nth(1, head(tail(tail(r4))))
        r8 = tail(tail(tail(tail(r4))))
        return cons([[76, "s", dst, x], [61, dst], [1, dst, x]], r8)
    elif (al_num_eq(op, 14) and
        (not al_num_eq(nth(1, ins), nth(2, ins))) and
        (not al_num_eq(nth(2, ins), 4)) and
        (nth(3, ins) >= -268435456) and
        (nth(3, ins) <= 268435455)):
        return xa_be_x64_pp_try_lea_sib(ins, r1)
    elif (al_num_eq(op, 1) and
        (not al_num_eq(nth(1, ins), nth(2, ins))) and
        pairp(r1) and
        al_truthy((
            lambda nx, nop, d:
                (
                    xa_be_x64_pp_r2_dead_sr_p(d, tail(r1), lt_m, no_mv_ret_p, 96)
                    if ((al_num_eq(nop, 22) and (al_num_eq(nth(1, nx), d) or al_num_eq(nth(2, nx), d))) or
                        (al_num_eq(nop, 10) and al_num_eq(nth(1, nx), d)))
                    else None
                )
        )(head(r1), head(head(r1)), nth(1, ins)))):
        d = nth(1, ins)
        s = nth(2, ins)
        nx = head(r1)
        nop = head(nx)
        if al_num_eq(nop, 10):
            return cons([[10, s, nth(2, nx)]], tail(r1))
        else:
            return cons(
                [
                    [
                        22,
                        (s if al_num_eq(nth(1, nx), d) else nth(1, nx)),
                        (s if al_num_eq(nth(2, nx), d) else nth(2, nx))
                    ]
                ],
                tail(r1)
            )
    elif (al_num_eq(op, 120) and
        al_truthy(xa_be_x64_pp_hi32_dead_wl(nth(1, ins), r1, None, {}, lt_m, no_mv_ret_p, 128))):
        return cons([[42, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins)]], r1)
    elif (al_num_eq(op, 145) and
        al_num_eq(nth(1, ins), 32) and
        pairp(r1) and
        al_truthy((
            lambda d:
                (
                    lambda s:
                        (
                            lambda st:
                                (
                                    lambda sop:
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            xa_be_x64_pp_r2_dead_sr_p(d, tail(r1), lt_m, no_mv_ret_p, 96)
                                                            if ((al_num_eq(sop, 43) and
                                                                    al_num_eq(nth(3, st), d) and
                                                                    (not al_num_eq(nth(1, st), d)) and
                                                                    (not al_num_eq(nth(2, st), d))) or
                                                                (al_num_eq(sop, 136) and al_num_eq(nth(3, st), d) and (not al_num_eq(nth(1, st), d))))
                                                            else None
                                                        )
                                                        if (not al_num_eq(s, 5))
                                                        else None
                                                    )
                                                    if (not al_num_eq(s, 4))
                                                    else None
                                                )
                                                if (not al_num_eq(d, 5))
                                                else None
                                            )
                                            if (not al_num_eq(d, 4))
                                            else None
                                        )
                                )(head(st))
                        )(head(r1))
                )(nth(3, ins))
        )(nth(2, ins)))):
        s = nth(3, ins)
        st = head(r1)
        sop = head(st)
        return cons(
            [
                (
                    [43, nth(1, st), nth(2, st), s, xa_idx_disp(st)]
                    if al_num_eq(sop, 43)
                    else [136, nth(1, st), nth(2, st), s]
                )
            ],
            tail(r1)
        )
    elif (al_num_eq(op, 135) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 145) and
        al_num_eq(nth(1, head(r1)), 32)):
        return xa_be_x64_pp_try_movsxd_rm32(ins, r1, lt_m, st32_m, no_mv_ret_p)
    elif (al_num_eq(op, 1) and (not (xa_be_x64_pp_try_mul2k1(ins, r1, lt_m, no_mv_ret_p) is None))):
        return xa_be_x64_pp_try_mul2k1(ins, r1, lt_m, no_mv_ret_p)
    elif (al_num_eq(op, 140) and
        al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins))) and
        pairp(r1) and
        al_equal(head(r1), [141, nth(2, ins)]) and
        pairp(tail(r1)) and
        al_equal(head(tail(r1)), [28, nth(2, ins), nth(2, ins)])):
        return xa_be_x64_pp_try_setcc_cmov(nth(1, ins), nth(2, ins), tail(tail(r1)), lt_m, no_mv_ret_p)
    else:
        return None

def xa_be_x64_pp_try_r2_ex2(ins, r1, lt_m, ref_m, st32_m, no_mv_ret_p):
    return xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, st32_m, None, 0, no_mv_ret_p)

def xa_be_x64_pp_try_r2_ex(ins, r1, lt_m, ref_m, no_mv_ret_p):
    return xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, None, None, 0, no_mv_ret_p)

def xa_be_x64_pp_try_r2(ins, r1, lt_m, no_mv_ret_p):
    return xa_be_x64_pp_try_r2_ex(ins, r1, lt_m, None, no_mv_ret_p)

# Flags-dead check extending `xa-be-x64-pp-flags-dead-p` with flag-clobbering `9=call, 21=ret, 61=neg` and verified
# flag-preserving moves/loads/stores/lea/pops (`0=lbl, 1=mov-rr, 2=mov-rm, 3=mov-mr, 4=mov-ri, 14=lea-disp, 19=pop,
# 51=align, 120=movsxd-rx32, 135=mov-rm32, 136=mov-mr32, 141=movzx-rb, 145=movsx-rr, 148=lea-idx, 191=align32`).
def xa_be_x64_pp_r2_flags_dead_lt_p(xs, lt_m, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    elif al_truthy((
        lambda op:
            (
                al_bool(al_num_eq(op, 61)) or
                (
                    al_bool(al_num_eq(op, 21)) or
                    (
                        al_bool(al_num_eq(op, 9)) or
                        (
                            (al_bool(al_num_eq(op, 34)) or (al_bool(al_num_eq(op, 35)) or al_bool(al_num_eq(op, 36)))) and
                            (
                                numberp(nth(2, head(xs))) and
                                (al_bool((nth(2, head(xs)) >= 1)) and al_bool((nth(2, head(xs)) <= 63)))
                            )
                        )
                    )
                )
            )
    )(head(head(xs)))):
        return True
    elif al_truthy((lambda op: (al_bool(al_num_eq(op, 7)) or al_bool(al_num_eq(op, 8))))(head(head(xs)))):
        tl = (None if (lt_m is None) else lt_m.get(nth(1, head(xs))))
        if (tl is None):
            return None
        else:
            return xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, al_wrap((fuel - 1)))
    elif al_truthy((
        lambda op:
            (
                al_bool(al_num_eq(op, 0)) or
                (
                    al_bool(al_num_eq(op, 1)) or
                    (
                        al_bool(al_num_eq(op, 2)) or
                        (
                            al_bool(al_num_eq(op, 3)) or
                            (
                                al_bool(al_num_eq(op, 4)) or
                                (
                                    al_bool(al_num_eq(op, 14)) or
                                    (
                                        al_bool(al_num_eq(op, 19)) or
                                        (
                                            al_bool(al_num_eq(op, 34)) or
                                            (
                                                al_bool(al_num_eq(op, 35)) or
                                                (
                                                    al_bool(al_num_eq(op, 36)) or
                                                    (
                                                        al_bool(al_num_eq(op, 40)) or
                                                        (
                                                            al_bool(al_num_eq(op, 41)) or
                                                            (
                                                                al_bool(al_num_eq(op, 42)) or
                                                                (
                                                                    al_bool(al_num_eq(op, 43)) or
                                                                    (
                                                                        al_bool(al_num_eq(op, 44)) or
                                                                        (
                                                                            al_bool(al_num_eq(op, 45)) or
                                                                            (
                                                                                al_bool(al_num_eq(op, 51)) or
                                                                                (
                                                                                    al_bool(al_num_eq(op, 120)) or
                                                                                    (
                                                                                        al_bool(al_num_eq(op, 135)) or
                                                                                        (
                                                                                            al_bool(al_num_eq(op, 136)) or
                                                                                            (
                                                                                                al_bool(al_num_eq(op, 141)) or
                                                                                                (
                                                                                                    al_bool(al_num_eq(op, 143)) or
                                                                                                    (
                                                                                                        al_bool(al_num_eq(op, 145)) or
                                                                                                        (
                                                                                                            al_bool(al_num_eq(op, 148)) or
                                                                                                            (
                                                                                                                al_bool(al_num_eq(op, 187)) or
                                                                                                                (
                                                                                                                    al_bool(al_num_eq(op, 188)) or
                                                                                                                    (
                                                                                                                        al_bool(al_num_eq(op, 191)) or
                                                                                                                        (
                                                                                                                            al_bool(al_num_eq(op, 245)) or
                                                                                                                            (
                                                                                                                                al_bool(al_num_eq(op, 246)) or
                                                                                                                                (al_bool(al_num_eq(op, 247)) or (al_bool(al_num_eq(op, 248)) or al_bool(al_num_eq(op, 261))))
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
    )(head(head(xs)))):
        return xa_be_x64_pp_r2_flags_dead_lt_p(tail(xs), lt_m, al_wrap((fuel - 1)))
    else:
        return xa_be_x64_pp_flags_dead_p(xs, fuel)

# local
def xa_be_x64_pp_r2_flags_dead_p(xs, fuel: int):
    return xa_be_x64_pp_r2_flags_dead_lt_p(xs, None, fuel)

# Strictly 0-argument `() -> ()` / `() -> (val)` `(attrs noguard noreturn)` runtime trap routines
# (verified in `src/xa_air_rt_core.aln` and `src/xa_air_rt_w1_data.aln`; excludes 1-arg `rt_fatal_str`,
# `rt_err_vsz`, `rt_err_i64_val`, `rt_b_error`, `rt_w1d_err_len_type_val`). Never read any SysV GPR arg!
# local
def xa_be_x64_noreturn_rt0_p(nm):
    return (
        stringp(nm) and
        (
            al_equal(nm, "rt_err_i32_rng") or
            (
                al_equal(nm, "rt_err_u8_rng") or
                (
                    al_equal(nm, "rt_prim_oob") or
                    (
                        al_equal(nm, "rt_prim_oob_val") or
                        (
                            al_equal(nm, "rt_div_zero") or
                            (
                                al_equal(nm, "rt_sb_stack_err") or
                                (
                                    al_equal(nm, "rt_gc_oom") or
                                    (
                                        al_equal(nm, "rt_err_i64raw_ovf") or
                                        (
                                            al_equal(nm, "rt_err_type") or
                                            (
                                                al_equal(nm, "rt_err_type_val") or
                                                (
                                                    al_equal(nm, "rt_err_not_num") or
                                                    (
                                                        al_equal(nm, "rt_err_not_num_val") or
                                                        (
                                                            al_equal(nm, "rt_err_pair") or
                                                            (
                                                                al_equal(nm, "rt_err_pair_val") or
                                                                (
                                                                    al_equal(nm, "rt_err_not_str") or
                                                                    (
                                                                        al_equal(nm, "rt_err_not_str_val") or
                                                                        (
                                                                            al_equal(nm, "rt_err_not_vec") or
                                                                            (
                                                                                al_equal(nm, "rt_err_arity") or
                                                                                (
                                                                                    al_equal(nm, "rt_err_notfn") or
                                                                                    (
                                                                                        al_equal(nm, "rt_err_str_big") or
                                                                                        (
                                                                                            al_equal(nm, "rt_err_str_big_val") or
                                                                                            (al_equal(nm, "rt_sb_cap_err") or al_equal(nm, "rt_sandbox_fuel_err"))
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

# Strictly tail-recursive worklist dead-GPR check (handles callee-saved GPRs + CFG cycles via `seen` label map).
# local
def xa_be_x64_pp_r2_dead_wl(r: int, xs, wl, seen, lt_m, single_ret_p, fuel: int):
    if (fuel <= 0):
        return None
    elif (xs is None):
        if (wl is None):
            return True
        else:
            return xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, fuel)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 2) and al_num_eq(nth(1, ins), r) and (not al_num_eq(nth(2, ins), r))) or
            (al_num_eq(op, 4) and al_num_eq(nth(1, ins), r)) or
            (al_num_eq(op, 1) and al_num_eq(nth(1, ins), r) and (not al_num_eq(nth(2, ins), r))) or
            (al_num_eq(op, 14) and al_num_eq(nth(1, ins), r) and (not al_num_eq(nth(2, ins), r))) or
            ((al_num_eq(op, 135) or al_num_eq(op, 261)) and
                al_num_eq(nth(1, ins), r) and
                (not al_num_eq(nth(2, ins), r))) or
            ((al_num_eq(op, 40) or
                    al_num_eq(op, 42) or
                    al_num_eq(op, 44) or
                    al_num_eq(op, 120) or
                    al_num_eq(op, 148)) and
                al_num_eq(nth(1, ins), r) and
                (not al_num_eq(nth(2, ins), r)) and
                (not al_num_eq(nth(3, ins), r))) or
            (al_num_eq(op, 19) and al_num_eq(nth(1, ins), r) and (not al_num_eq(r, 4))) or
            ((al_num_eq(op, 27) or al_num_eq(op, 163)) and
                al_num_eq(nth(1, ins), r) and
                al_num_eq(nth(2, ins), r)) or
            (al_num_eq(op, 140) and
                al_num_eq(nth(2, ins), r) and
                pairp(tail(xs)) and
                al_equal(head(tail(xs)), [141, r]))):
            if (wl is None):
                return True
            else:
                return xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 19) and (not al_num_eq(nth(1, ins), r)) and (not al_num_eq(r, 4))):
            return xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 9)) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
            if (al_num_eq(r, 4) or al_num_eq(r, 5)):
                return None
            elif ((not al_truthy(xa_be_x64_noreturn_rt0_p(nth(1, ins)))) and
                (al_num_eq(r, 1) or
                    al_num_eq(r, 2) or
                    al_num_eq(r, 6) or
                    al_num_eq(r, 7) or
                    al_num_eq(r, 8) or
                    al_num_eq(r, 9))):
                return None
            elif (wl is None):
                return True
            else:
                return xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            lbl = nth(1, ins)
            if (lbl in seen):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                t1 = lt_m.get(lbl)
                if (t1 is None):
                    return None
                else:
                    return xa_be_x64_pp_r2_dead_wl(r, t1, wl, map_put(seen, lbl, True), lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif al_num_eq(op, 0):
            lbl = nth(1, ins)
            if (lbl in seen):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                return xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, map_put(seen, lbl, True), lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 50) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif al_num_eq(op, 21):
            if (al_num_eq(r, 6) or
                al_num_eq(r, 7) or
                al_num_eq(r, 9) or
                al_num_eq(r, 10) or
                al_num_eq(r, 11) or
                (al_truthy(single_ret_p) and
                    (al_num_eq(r, 1) or al_num_eq(r, 8) or (al_eq(single_ret_p, sym("sr1")) and al_num_eq(r, 2))))):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_pp_r2_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                return None
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (xa_list_len(wl) < 24)):
            lbl = nth(2, ins)
            if (lbl in seen):
                return xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                t1 = lt_m.get(lbl)
                if (t1 is None):
                    return None
                else:
                    return xa_be_x64_pp_r2_dead_wl(r, tail(xs), cons(t1, wl), map_put(seen, lbl, True), lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 9)):
            return None
        else:
            m = xa_be_x64_ccw_ins_gpr_mask(ins)
            if ((m >= 0) and al_num_eq((m & al_wrap((1 << (r & 63)))), 0)):
                return xa_be_x64_pp_r2_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                return None

# local
def xa_be_x64_pp_r2_dead_p(r: int, xs, lt_m, fuel: int):
    return xa_be_x64_pp_r2_dead_wl(r, xs, None, {}, lt_m, None, al_wrap((fuel * 3)))

def xa_be_x64_pp_r2_dead_sr_p(r: int, xs, lt_m, single_ret_p, fuel: int):
    return xa_be_x64_pp_r2_dead_wl(r, xs, None, {}, lt_m, single_ret_p, al_wrap((fuel * 3)))

# Scan up to `fuel` non-clobbering XMM ops after `(152 15 s) (101 15 15)` for a redundant `(152 15 s)` with `xmm15` hi-dead.
# local
def xa_be_x64_pp_drop_dup_x15(s: int, xs, fuel: int, mid):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 152) and
            al_num_eq(nth(1, ins), 15) and
            al_num_eq(nth(2, ins), s) and
            al_truthy(xa_be_x64_pp_xmm_hi_dead_m(32768, tail(xs), 16))):
            return cons(mid, tail(xs))
        elif ((al_num_eq(op, 95) or al_num_eq(op, 97)) and
            (not al_num_eq(nth(1, ins), 15)) and
            (not al_num_eq(nth(1, ins), s))):
            return xa_be_x64_pp_drop_dup_x15(s, tail(xs), al_wrap((fuel - 1)), cons(ins, mid))
        elif ((al_num_eq(op, 86) or
                al_num_eq(op, 87) or
                al_num_eq(op, 88) or
                al_num_eq(op, 89) or
                al_num_eq(op, 90) or
                al_num_eq(op, 94) or
                al_num_eq(op, 99) or
                al_num_eq(op, 100) or
                al_num_eq(op, 101) or
                al_num_eq(op, 102) or
                al_num_eq(op, 152) or
                al_num_eq(op, 194) or
                al_num_eq(op, 208) or
                al_num_eq(op, 209) or
                al_num_eq(op, 262)) and
            (not al_num_eq(nth(1, ins), 15)) and
            (not al_num_eq(nth(1, ins), s))):
            return xa_be_x64_pp_drop_dup_x15(s, tail(xs), al_wrap((fuel - 1)), cons(ins, mid))
        elif (al_num_eq(op, 96) or al_num_eq(op, 98)):
            return xa_be_x64_pp_drop_dup_x15(s, tail(xs), al_wrap((fuel - 1)), cons(ins, mid))
        else:
            return None

# Exact 16-bit bitmask straight-line XMM upper-lane dead check (tracks every `(152 d s)` copy into bitmask `mk`;
# succeeds ONLY when every bit in `mk` is fully overwritten before any packed/upper-lane read!).
# local
def xa_be_x64_pp_xmm_hi_dead_m(mk: int, xs, fuel: int):
    if al_num_eq(mk, 0):
        return True
    elif ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 95) or al_num_eq(op, 97)):
            return xa_be_x64_pp_xmm_hi_dead_m((mk & (65535 ^ al_wrap((1 << (nth(1, ins) & 63))))), tail(xs), al_wrap((fuel - 1)))
        elif al_num_eq(op, 152):
            d = nth(1, ins)
            s = nth(2, ins)
            db = al_wrap((1 << (d & 63)))
            sb = al_wrap((1 << (s & 63)))
            mk1 = ((mk | db) if (not al_num_eq((mk & sb), 0)) else (mk & (65535 ^ db)))
            return xa_be_x64_pp_xmm_hi_dead_m(mk1, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 86) or
            al_num_eq(op, 87) or
            al_num_eq(op, 88) or
            al_num_eq(op, 89) or
            al_num_eq(op, 90) or
            al_num_eq(op, 94) or
            al_num_eq(op, 96) or
            al_num_eq(op, 262)):
            return xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
        elif al_num_eq(op, 101):
            db = al_wrap((1 << (nth(1, ins) & 63)))
            return xa_be_x64_pp_xmm_hi_dead_m((mk & (65535 ^ db)), tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 99) or
            al_num_eq(op, 100) or
            al_num_eq(op, 102) or
            al_num_eq(op, 194) or
            al_num_eq(op, 208) or
            al_num_eq(op, 209)):
            if (not al_num_eq((mk & (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), 0)):
                return None
            else:
                return xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
        elif al_num_eq(op, 98):
            if (not al_num_eq((mk & al_wrap((1 << (nth(3, ins) & 63)))), 0)):
                return None
            else:
                return xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 0) or al_num_eq(op, 50) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_pp_xmm_hi_dead_m(mk, tail(xs), al_wrap((fuel - 1)))
        else:
            return None

# Standalone R2 post-liveness micro-peephole loop; tracks `chg` so `xa-be-x64-pp-r2-pass` preserves pointer identity when unchanged.
def xa_be_x64_pp_r2_loop_ex3(xs, lt_m, ref_m, st32_m, lpos_m, cur_i: int, single_ret_p, acc, chg):
    if (xs is None):
        return cons((reverse(acc) if al_truthy(chg) else None), chg)
    else:
        ins = head(xs)
        r1 = tail(xs)
        dead_sc = (
            (
                (
                    (
                        xa_be_x64_pp_r2_dead_sr_p(nth(2, ins), tail(r1), lt_m, single_ret_p, 40)
                        if al_num_eq(nth(2, ins), nth(1, head(r1)))
                        else None
                    )
                    if al_num_eq(head(head(r1)), 141)
                    else None
                )
                if pairp(r1)
                else None
            )
            if al_num_eq(head(ins), 140)
            else None
        )
        if al_truthy(dead_sc):
            return xa_be_x64_pp_r2_loop_ex3(tail(r1), lt_m, ref_m, st32_m, lpos_m, al_wrap((cur_i + 2)), single_ret_p, acc, True)
        else:
            m = xa_be_x64_pp_try_r2_ex3(ins, r1, lt_m, ref_m, st32_m, lpos_m, cur_i, single_ret_p)
            if (not (m is None)):
                return xa_be_x64_pp_r2_loop_ex3(tail(m), lt_m, ref_m, st32_m, lpos_m, al_wrap((cur_i + xa_be_x64_pp_r2_adv_cnt(xs, tail(m), 0))), single_ret_p, append(head(m), acc), True)
            else:
                return xa_be_x64_pp_r2_loop_ex3(r1, lt_m, ref_m, st32_m, lpos_m, al_wrap((cur_i + 1)), single_ret_p, cons(ins, acc), chg)

# local
def xa_be_x64_pp_r2_adv_cnt(xs, tail_2, k: int) -> int:
    if ((xs is None) or al_eq(xs, tail_2)):
        return k
    else:
        return xa_be_x64_pp_r2_adv_cnt(tail(xs), tail_2, al_wrap((k + 1)))

def xa_be_x64_pp_r2_loop_ex2(xs, lt_m, ref_m, st32_m, single_ret_p, acc, chg):
    return xa_be_x64_pp_r2_loop_ex3(xs, lt_m, ref_m, st32_m, None, 0, single_ret_p, acc, chg)

def xa_be_x64_pp_r2_loop_ex(xs, lt_m, ref_m, single_ret_p, acc, chg):
    return xa_be_x64_pp_r2_loop_ex2(xs, lt_m, ref_m, None, single_ret_p, acc, chg)

def xa_be_x64_pp_r2_loop(xs, lt_m, acc, chg):
    return xa_be_x64_pp_r2_loop_ex(xs, lt_m, None, None, acc, chg)

# local
def xa_be_x64_hb_pure_op_p(op: int):
    return (
        al_bool(al_num_eq(op, 1)) or
        (
            al_bool(al_num_eq(op, 2)) or
            (
                al_bool(al_num_eq(op, 4)) or
                (
                    al_bool(al_num_eq(op, 10)) or
                    (
                        al_bool(al_num_eq(op, 11)) or
                        (
                            al_bool(al_num_eq(op, 12)) or
                            (
                                al_bool(al_num_eq(op, 13)) or
                                (
                                    al_bool(al_num_eq(op, 14)) or
                                    (
                                        al_bool(al_num_eq(op, 22)) or
                                        (
                                            al_bool(al_num_eq(op, 23)) or
                                            (
                                                al_bool(al_num_eq(op, 24)) or
                                                (
                                                    al_bool(al_num_eq(op, 25)) or
                                                    (
                                                        al_bool(al_num_eq(op, 26)) or
                                                        (
                                                            al_bool(al_num_eq(op, 27)) or
                                                            (
                                                                al_bool(al_num_eq(op, 28)) or
                                                                (
                                                                    al_bool(al_num_eq(op, 263)) or
                                                                    (
                                                                        al_bool(al_num_eq(op, 34)) or
                                                                        (
                                                                            al_bool(al_num_eq(op, 35)) or
                                                                            (
                                                                                al_bool(al_num_eq(op, 36)) or
                                                                                (
                                                                                    al_bool(al_num_eq(op, 38)) or
                                                                                    (
                                                                                        al_bool(al_num_eq(op, 40)) or
                                                                                        (
                                                                                            al_bool(al_num_eq(op, 42)) or
                                                                                            (
                                                                                                al_bool(al_num_eq(op, 44)) or
                                                                                                (
                                                                                                    al_bool(al_num_eq(op, 61)) or
                                                                                                    (
                                                                                                        al_bool(al_num_eq(op, 62)) or
                                                                                                        (
                                                                                                            al_bool(al_num_eq(op, 120)) or
                                                                                                            (
                                                                                                                al_bool(al_num_eq(op, 135)) or
                                                                                                                (
                                                                                                                    al_bool(al_num_eq(op, 140)) or
                                                                                                                    (
                                                                                                                        al_bool(al_num_eq(op, 141)) or
                                                                                                                        (
                                                                                                                            al_bool(al_num_eq(op, 143)) or
                                                                                                                            (al_bool(al_num_eq(op, 261)) or (al_bool(al_num_eq(op, 145)) or al_bool(al_num_eq(op, 148))))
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

# Collect labels referenced indirectly (`15/16/17/47/180`) so `R15-C` never crosses them.
# local
def xa_be_x64_hb_ind_lbls(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        m1 = (map_put(m, nth(1, ins), True) if (al_num_eq(op, 47) or al_num_eq(op, 17)) else (map_put(m, nth(2, ins), True) if (al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 180)) else m))
        return xa_be_x64_hb_ind_lbls(tail(xs), m1)

# Scan up to `rem` ops after `(0 L)` for `(1 d s)` preceded by pure ops / side-exit branches / unref local labels `P`.
# Returns `(list d s rev-P post-copy)` or nil.
# local
def xa_be_x64_hb_match_hdr(lbl, xs, rem: int, rev_p, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p):
    if ((xs is None) or (rem < 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 1) and
            (not al_num_eq(nth(1, ins), nth(2, ins))) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5)) and
            (not al_num_eq(nth(2, ins), 4)) and
            (not al_num_eq(nth(2, ins), 5)) and
            al_truthy(xa_be_x64_hb_p_ok(rev_p, nth(1, ins), nth(2, ins), lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)) and
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(nth(2, ins), tail(xs), lt_m, no_mv_ret_p, 96))):
            return [nth(1, ins), nth(2, ins), rev_p, tail(xs)]
        elif ((rem > 0) and
            (al_truthy(xa_be_x64_hb_pure_op_p(op)) or
                al_num_eq(op, 5) or
                al_num_eq(op, 6) or
                al_num_eq(op, 51) or
                al_num_eq(op, 191) or
                (al_truthy(unref_ok_p) and
                    al_num_eq(op, 0) and
                    al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
                    (not (nth(1, ins) in ref_m)) and
                    (not (nth(1, ins) in ind_m))))):
            return xa_be_x64_hb_match_hdr(lbl, tail(xs), al_wrap((rem - 1)), cons(ins, rev_p), lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
        else:
            return None

# local
def xa_be_x64_hb_p_ok(rev_p, d: int, s: int, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p):
    if (rev_p is None):
        return True
    else:
        ins = head(rev_p)
        op = head(ins)
        dsm = (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))
        if (al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
        elif (al_truthy(unref_ok_p) and
            al_num_eq(op, 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in ref_m)) and
            (not (nth(1, ins) in ind_m))):
            return xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            t0 = nth(2, ins)
            txs = lt_m.get(t0)
            if ((not al_equal(t0, lbl)) and
                (not (txs is None)) and
                al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, txs, lt_m, no_mv_ret_p, 64))):
                return xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
            else:
                return None
        elif al_truthy(xa_be_x64_hb_pure_op_p(op)):
            m = xa_be_x64_ccw_ins_gpr_mask(ins)
            if ((m >= 0) and al_num_eq((m & dsm), 0)):
                return xa_be_x64_hb_p_ok(tail(rev_p), d, s, lbl, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
            else:
                return None
        else:
            return None

# Match `0..2` pure ops not touching `d`/`s` followed by `(5|6 cc lbl)` or `(7|8 lbl)`; returns `(list rev-Q j-ins rest)` or nil.
# local
def xa_be_x64_hb_match_bounce(xs, d: int, s: int, lbl, rem: int, rev_q):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and al_equal(nth(2, ins), lbl)):
            return [rev_q, ins, tail(xs)]
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_equal(nth(1, ins), lbl)):
            return [rev_q, ins, tail(xs)]
        elif ((rem > 0) and
            al_truthy(xa_be_x64_hb_pure_op_p(op)) and
            al_truthy((
                lambda m:
                    (
                        al_bool((m >= 0)) and
                        al_bool(al_num_eq((m & (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))), 0))
                    )
            )(xa_be_x64_ccw_ins_gpr_mask(ins)))):
            return xa_be_x64_hb_match_bounce(tail(xs), d, s, lbl, al_wrap((rem - 1)), cons(ins, rev_q))
        else:
            return None

# True when `ir` contains at least one `(1 s d); Q; (jcc|jmp lbl)` bounce site.
# local
def xa_be_x64_hb_has_bounce_p(xs, d: int, s: int, lbl):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 1) and
            al_num_eq(nth(1, ins), s) and
            al_num_eq(nth(2, ins), d) and
            (not (xa_be_x64_hb_match_bounce(tail(xs), d, s, lbl, 2, None) is None))):
            return True
        else:
            return xa_be_x64_hb_has_bounce_p(tail(xs), d, s, lbl)

# Find first non-entry local label `(0 lbl)` with matching header `(1 d s)` and >= 1 bounce site.
# local
def xa_be_x64_hb_find(xs, full_ir, seen_any: int, lt_m, ref_m, ind_m, done_m, no_mv_ret_p, unref_ok_p):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 0) and
            (seen_any > 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in ind_m)) and
            (not (nth(1, ins) in done_m))):
            lbl = nth(1, ins)
            hm = xa_be_x64_hb_match_hdr(lbl, tail(xs), 5, None, lt_m, ref_m, ind_m, no_mv_ret_p, unref_ok_p)
            if ((not (hm is None)) and
                al_truthy(xa_be_x64_hb_has_bounce_p(full_ir, nth(0, hm), nth(1, hm), lbl))):
                return cons(lbl, hm)
            else:
                return xa_be_x64_hb_find(tail(xs), full_ir, 1, lt_m, ref_m, ind_m, done_m, no_mv_ret_p, unref_ok_p)
        else:
            return xa_be_x64_hb_find(tail(xs), full_ir, 1, lt_m, ref_m, ind_m, done_m, no_mv_ret_p, unref_ok_p)

# Rewrite side-exit branches in `P` (forward order) where `s` is live at `T`, accumulating cold stubs `(0 T_fix) (1 s d) (7 T)`.
# Always emit near rel32 `jcc` (`op 5`) for appended stubs so `op 6` (`jcc-s`) never overflows `rel8`.
# local
def xa_be_x64_hb_rw_p(ps, d: int, s: int, lbl, k: int, lt_m, no_mv_ret_p, p_acc, stubs_acc):
    if (ps is None):
        return cons(reverse(p_acc), reverse(stubs_acc))
    else:
        ins = head(ps)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            (not al_truthy(xa_be_x64_pp_r2_dead_sr_p(s, lt_m.get(nth(2, ins)), lt_m, no_mv_ret_p, 64)))):
            flbl = (".L" + str(lbl) + "_r15hbf" + str(k))
            if (flbl in lt_m):
                return None
            else:
                nins = [5, nth(1, ins), flbl]
                st = [[7, nth(2, ins)], [1, s, d], [0, flbl]]
                return xa_be_x64_hb_rw_p(tail(ps), d, s, lbl, al_wrap((k + 1)), lt_m, no_mv_ret_p, cons(nins, p_acc), xa_append_fast(st, stubs_acc))
        else:
            return xa_be_x64_hb_rw_p(tail(ps), d, s, lbl, k, lt_m, no_mv_ret_p, cons(ins, p_acc), stubs_acc)

# Pass 1: hoist `(1 d s)` between `(0 lbl)` and 16B-aligned `(0 lbl_in)`, emitting rewritten `P'`.
# local
def xa_be_x64_hb_rw_hdr(xs, lbl, lbl_in, d: int, s: int, plen: int, new_p, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 0) and al_equal(nth(1, ins), lbl)):
            after = xa_be_x64_hb_drop_n(tail(xs), al_wrap((plen + 1)))
            hdr = xa_append_fast([ins, [1, d, s], [51], [0, lbl_in]], new_p)
            return xa_append_fast(reverse(acc), xa_append_fast(hdr, after))
        else:
            return xa_be_x64_hb_rw_hdr(tail(xs), lbl, lbl_in, d, s, plen, new_p, cons(ins, acc))

# local
def xa_be_x64_hb_drop_n(xs, n: int):
    if ((n <= 0) or (xs is None)):
        return xs
    else:
        return xa_be_x64_hb_drop_n(tail(xs), al_wrap((n - 1)))

# Widen short `rel8` branches (`6 -> 5`, `8 -> 7`) so inserted header/alignment/sunk bytes never overflow `rel8`.
# local
def xa_be_x64_hb_widen_ins(ins):
    op = head(ins)
    if al_num_eq(op, 6):
        return [5, nth(1, ins), nth(2, ins)]
    elif al_num_eq(op, 8):
        return [7, nth(1, ins)]
    else:
        return ins

# Pass 2: rewrite all `(1 s d); Q; (5|6|7|8 ... lbl)` bounce sites to `Q; (5|7 ... lbl_in) [sunk (1 s d)]` and widen short branches.
# local
def xa_be_x64_hb_rw_bounces(xs, d: int, s: int, lbl, lbl_in, lt_m, no_mv_ret_p, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 1) and al_num_eq(nth(1, ins), s) and al_num_eq(nth(2, ins), d)):
            bm = xa_be_x64_hb_match_bounce(tail(xs), d, s, lbl, 2, None)
            if (bm is None):
                return xa_be_x64_hb_rw_bounces(tail(xs), d, s, lbl, lbl_in, lt_m, no_mv_ret_p, cons(ins, acc))
            else:
                rev_q = nth(0, bm)
                jins = nth(1, bm)
                rest = nth(2, bm)
                jop = head(jins)
                nj = ([5, nth(1, jins), lbl_in] if (al_num_eq(jop, 5) or al_num_eq(jop, 6)) else [7, lbl_in])
                need_sink = (
                    (al_bool(al_num_eq(jop, 5)) or al_bool(al_num_eq(jop, 6))) and
                    al_bool((not al_truthy(xa_be_x64_pp_r2_dead_sr_p(s, rest, lt_m, no_mv_ret_p, 64))))
                )
                a1 = xa_append_fast(rev_q, acc)
                a2 = cons(nj, a1)
                a3 = (cons([1, s, d], a2) if al_truthy(need_sink) else a2)
                return xa_be_x64_hb_rw_bounces(rest, d, s, lbl, lbl_in, lt_m, no_mv_ret_p, a3)
        else:
            return xa_be_x64_hb_rw_bounces(tail(xs), d, s, lbl, lbl_in, lt_m, no_mv_ret_p, cons(xa_be_x64_hb_widen_ins(ins), acc))

# True when `ir` ends in an unconditional terminator (`ret`/`jmp`/`noreturn call`) with no trailing label so appended cold stubs cannot be fallen into.
# local
def xa_be_x64_hb_ends_term_p(xs, last_op, last_arg):
    if (xs is None):
        return (
            True
            if al_num_eq(last_op, 21)
            else (
                True
                if al_num_eq(last_op, 7)
                else (
                    True
                    if al_num_eq(last_op, 8)
                    else (xa_be_x64_noreturn_rt_p(last_arg) if al_num_eq(last_op, 9) else None)
                )
            )
        )
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 50) or
            al_num_eq(op, 51) or
            al_num_eq(op, 191) or
            (al_num_eq(op, 75) and al_num_eq(last_op, 9) and al_truthy(xa_be_x64_noreturn_rt_p(last_arg)))):
            return xa_be_x64_hb_ends_term_p(tail(xs), last_op, last_arg)
        else:
            return xa_be_x64_hb_ends_term_p(tail(xs), op, (nth(1, ins) if pairp(tail(ins)) else None))

# local
def xa_be_x64_pp_r2_hdr_bounce_loop(ir, no_mv_ret_p, unref_ok_p, done_m, rem: int):
    if ((rem <= 0) or (ir is None)):
        return ir
    else:
        lt_m = xa_be_x64_pp_lbl_tails(ir, {})
        ref_m = xa_be_x64_pp_ref_lbls(ir, {})
        ind_m = xa_be_x64_hb_ind_lbls(ir, {})
        hit = xa_be_x64_hb_find(ir, ir, 0, lt_m, ref_m, ind_m, done_m, no_mv_ret_p, unref_ok_p)
        if (hit is None):
            return ir
        else:
            lbl = nth(0, hit)
            d = nth(1, hit)
            s = nth(2, hit)
            rev_p = nth(3, hit)
            lbl_in = (".L" + str(lbl) + "_r15hb")
            if (lbl_in in lt_m):
                return xa_be_x64_pp_r2_hdr_bounce_loop(ir, no_mv_ret_p, unref_ok_p, map_put(done_m, lbl, True), al_wrap((rem - 1)))
            else:
                pr = xa_be_x64_hb_rw_p(reverse(rev_p), d, s, lbl, 0, lt_m, no_mv_ret_p, None, None)
                if ((pr is None) or (pairp(tail(pr)) and (not al_truthy(xa_be_x64_hb_ends_term_p(ir, -1, None))))):
                    return xa_be_x64_pp_r2_hdr_bounce_loop(ir, no_mv_ret_p, unref_ok_p, map_put(done_m, lbl, True), al_wrap((rem - 1)))
                else:
                    ir1 = xa_be_x64_hb_rw_hdr(ir, lbl, lbl_in, d, s, xa_list_len(rev_p), head(pr), None)
                    ir1b = (ir1 if (tail(pr) is None) else xa_append_fast(ir1, tail(pr)))
                    lt1 = xa_be_x64_pp_lbl_tails(ir1b, {})
                    ir2 = xa_be_x64_hb_rw_bounces(ir1b, d, s, lbl, lbl_in, lt1, no_mv_ret_p, None)
                    return xa_be_x64_pp_r2_hdr_bounce_loop(ir2, no_mv_ret_p, unref_ok_p, map_put(map_put(done_m, lbl, True), lbl_in, True), al_wrap((rem - 1)))

# Fold `(1 tmp x) (34 tmp k) (23 x tmp)` (`k in 4..16`) into 1-insn `(77 x x (2^k+1))` when `tmp` and post-add flags are dead.
# local
def xa_be_x64_pp_try_mul2k1(ins, r1, lt_m, no_mv_ret_p):
    if ((not al_num_eq(nth(1, ins), nth(2, ins))) and
        (not al_num_eq(nth(1, ins), 4)) and
        (not al_num_eq(nth(1, ins), 5)) and
        pairp(r1) and
        al_num_eq(head(head(r1)), 34) and
        al_num_eq(nth(1, head(r1)), nth(1, ins)) and
        numberp(nth(2, head(r1))) and
        (nth(2, head(r1)) >= 4) and
        (nth(2, head(r1)) <= 16) and
        pairp(tail(r1)) and
        al_num_eq(head(head(tail(r1))), 23) and
        al_num_eq(nth(1, head(tail(r1))), nth(2, ins)) and
        al_num_eq(nth(2, head(tail(r1))), nth(1, ins)) and
        al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(tail(r1)), 16)) and
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(nth(1, ins), tail(tail(r1)), lt_m, no_mv_ret_p, 40))):
        return cons(
            [[77, nth(2, ins), nth(2, ins), al_wrap((al_wrap((1 << (nth(2, head(r1)) & 63))) + 1))]],
            tail(tail(r1))
        )
    else:
        return None

# Scan a single-block straight-line MIR body for `(used-mask . kcount-map)` of repeated `(4 11 K); (76 cc d 11)` pairs.
# local
def xa_be_x64_pp_cmov_scan(xs, um, cm, no_mv_ret_p):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        if (al_num_eq(op, 21) and (rest is None)):
            return cons(um, cm)
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 18) or
            al_num_eq(op, 19) or
            al_num_eq(op, 21)):
            return None
        else:
            m = xa_be_x64_ccw_ins_gpr_mask(ins)
            if (m < 0):
                return None
            else:
                um1 = (um | m)
                cm1 = (
                    (lambda k: map_put(cm, k, al_wrap(((cm.get(k) if (k in cm) else 0) + 1))))(nth(2, ins))
                    if (al_num_eq(op, 4) and
                        al_num_eq(nth(1, ins), 11) and
                        numberp(nth(2, ins)) and
                        al_truthy(xa_be_x64_i32_fits(nth(2, ins))) and
                        pairp(rest) and
                        al_num_eq(head(head(rest)), 76) and
                        al_num_eq(nth(3, head(rest)), 11) and
                        (not al_num_eq(nth(2, head(rest)), 11)) and
                        al_truthy(xa_be_x64_pp_r2_dead_sr_p(11, tail(rest), {}, no_mv_ret_p, 48)))
                    else cm
                )
                return xa_be_x64_pp_cmov_scan(rest, um1, cm1, no_mv_ret_p)

# Assign unused scratch GPRs from `cands` to constants with count >= 2 in `cm`; returns `(cons kreg-map init-rev)`.
# local
def xa_be_x64_pp_cmov_assign(ks, cm, um, cands, fd_p, krm, inits):
    if ((ks is None) or (cands is None)):
        return cons(krm, inits)
    else:
        k = head(ks)
        if (cm.get(k) < 2):
            return xa_be_x64_pp_cmov_assign(tail(ks), cm, um, cands, fd_p, krm, inits)
        else:
            u = head(cands)
            if (not al_num_eq((um & al_wrap((1 << (u & 63)))), 0)):
                return xa_be_x64_pp_cmov_assign(ks, cm, um, tail(cands), fd_p, krm, inits)
            else:
                init_i = ([163, u, u] if (al_equal(k, 0) and al_truthy(fd_p)) else [4, u, k])
                return xa_be_x64_pp_cmov_assign(tail(ks), cm, um, tail(cands), fd_p, map_put(krm, k, u), cons(init_i, inits))

# Rewrite `(4 11 K); (76 cc d 11)` to `(76 cc d kreg)` across a single-block body using `krm`.
# local
def xa_be_x64_pp_cmov_rw(xs, krm, no_mv_ret_p, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        if (al_num_eq(op, 4) and
            al_num_eq(nth(1, ins), 11) and
            (nth(2, ins) in krm) and
            pairp(rest) and
            al_num_eq(head(head(rest)), 76) and
            al_num_eq(nth(3, head(rest)), 11) and
            (not al_num_eq(nth(2, head(rest)), 11)) and
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(11, tail(rest), {}, no_mv_ret_p, 48))):
            ci = head(rest)
            u = krm.get(nth(2, ins))
            return xa_be_x64_pp_cmov_rw(tail(rest), krm, no_mv_ret_p, cons([76, nth(1, ci), nth(2, ci), u], acc))
        else:
            return xa_be_x64_pp_cmov_rw(rest, krm, no_mv_ret_p, cons(ins, acc))

# Hoist repeated `cmovcc` immediate loads (`>= 2` uses of `mov $K, %r11; cmovcc %r11, dst`) into free volatile GPRs.
# local
def xa_be_x64_pp_hoist_cmov_consts(ir, no_mv_ret_p):
    if ((ir is None) or (not al_num_eq(head(head(ir)), 0)) or (tail(ir) is None)):
        return ir
    else:
        hdr = head(ir)
        body = tail(ir)
        sc = xa_be_x64_pp_cmov_scan(body, 0, {}, no_mv_ret_p)
        if ((sc is None) or al_num_eq(al_len(tail(sc)), 0)):
            return ir
        else:
            cands = ([9, 8, 10] if al_truthy(no_mv_ret_p) else [9, 10])
            fd_p = xa_be_x64_pp_r2_flags_dead_p(body, 16)
            asg = xa_be_x64_pp_cmov_assign(map_keys(tail(sc)), tail(sc), head(sc), cands, fd_p, {}, None)
            if al_num_eq(al_len(head(asg)), 0):
                return ir
            else:
                return cons(hdr, xa_rev_prepend(tail(asg), xa_be_x64_pp_cmov_rw(body, head(asg), no_mv_ret_p, None)))

# R17-6: Exact-liveness `select(cmp, 0|1, 1|0) -> cmp; setcc d; movzx d` (called from `xa-be-x64-lv-rw-extra` in `opts_a2`).
# Matches `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` with `{k1,k2}=={0,1}`, `cmp` not touching `d`,
# flag-preserving `op 4` (`mov-ri`, NEVER flag-clobbering `op 163`!), and both `t` and RFLAGS provably dead in `l_mi`.
def xa_be_x64_lv_fold_cmov_bool(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    d = nth(1, ins)
    k1 = nth(2, ins)
    if (al_num_eq(d, 4) or
        al_num_eq(d, 5) or
        (not (al_equal(k1, 0) or al_equal(k1, 1))) or
        (out is None) or
        (tail(out) is None) or
        (tail(tail(out)) is None)):
        return None
    else:
        ci = nth(0, out)
        cop = head(ci)
        ti = nth(1, out)
        top = head(ti)
        mi = nth(2, out)
        lmi = nth(2, out_lives)
        treg = (nth(1, ti) if al_num_eq(top, 4) else -1)
        k2 = (nth(2, ti) if al_num_eq(top, 4) else -1)
        if ((al_num_eq(cop, 10) or al_num_eq(cop, 22) or al_num_eq(cop, 28)) and
            (not al_num_eq(nth(1, ci), d)) and
            (al_num_eq(cop, 10) or (not al_num_eq(nth(2, ci), d))) and
            (treg >= 0) and
            (not al_num_eq(treg, d)) and
            (not al_num_eq(treg, 4)) and
            (not al_num_eq(treg, 5)) and
            al_equal(k2, (1 if al_num_eq(k1, 0) else 0)) and
            al_num_eq(head(mi), 76) and
            al_num_eq(nth(2, mi), d) and
            al_num_eq(nth(3, mi), treg) and
            al_truthy(xa_be_x64_invertible_cc_p(nth(1, mi))) and
            al_num_eq((lmi & 65536), 0) and
            al_num_eq((lmi & al_wrap((1 << (treg & 63)))), 0)):
            cc = nth(1, mi)
            ncc = (cc if al_num_eq(k1, 0) else xa_be_x64_invert_cc(cc))
            tail_o0 = tail(tail(tail(out)))
            tail_l0 = tail(tail(tail(out_lives)))
            drop_sx = (pairp(tail_o0) and al_equal(head(tail_o0), [145, 32, d, d]))
            tail_o = (tail(tail_o0) if al_truthy(drop_sx) else tail_o0)
            tail_l = (tail(tail_l0) if al_truthy(drop_sx) else tail_l0)
            l_end = (head(tail_l0) if al_truthy(drop_sx) else lmi)
            i3 = [141, d]
            l3 = xa_be_x64_lv_step(i3, l_end, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            i2 = [140, ncc, d]
            l2 = xa_be_x64_lv_step(i2, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            l1 = xa_be_x64_lv_step(ci, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, l1, cons(ci, cons(i2, cons(i3, tail_o))), cons(l2, cons(l3, cons(l_end, tail_l)))]
        else:
            return None

# R18-2: Exact-liveness `(1 t s)` folds (called from `xa-be-x64-lv-rw-extra`):
#   (A) Dead-copy cmp fold: `(1 t s); (10|22|28 cmp using t)` with `t` dead in `out-lives[0]` -> substitute `s`!
#   (B) Rule 28 (`bt-rr`, op 263) bitset membership collapse: `(1 t s); (31 t M); [(33 t K);] (10 t lim); (5 cc tgt)`.
def xa_be_x64_lv_fold_bt_mask(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    treg = nth(1, ins)
    sreg = nth(2, ins)
    if (al_num_eq(treg, sreg) or
        al_num_eq(treg, 4) or
        al_num_eq(treg, 5) or
        al_num_eq(sreg, 4) or
        al_num_eq(sreg, 5) or
        (out is None)):
        return None
    else:
        i0 = nth(0, out)
        o0 = head(i0)
        l0 = nth(0, out_lives)
        if (((al_num_eq(o0, 10) and al_num_eq(nth(1, i0), treg)) or
                ((al_num_eq(o0, 22) or al_num_eq(o0, 28)) and
                    (al_num_eq(nth(1, i0), treg) or al_num_eq(nth(2, i0), treg)))) and
            al_num_eq((l0 & al_wrap((1 << (treg & 63)))), 0)):
            nci = (
                [10, sreg, nth(2, i0)]
                if al_num_eq(o0, 10)
                else [
                    o0,
                    (sreg if al_num_eq(nth(1, i0), treg) else nth(1, i0)),
                    (sreg if al_num_eq(nth(2, i0), treg) else nth(2, i0))
                ]
            )
            nl = xa_be_x64_lv_step(nci, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nl, cons(nci, tail(out)), out_lives]
        elif ((tail(out) is None) or (tail(tail(out)) is None)):
            return None
        else:
            i1 = i0
            has_xor = (
                al_bool(al_num_eq(head(nth(1, out)), 33)) and
                (
                    al_bool(al_num_eq(nth(1, nth(1, out)), treg)) and
                    (numberp(nth(2, nth(1, out))) and pairp(tail(tail(tail(out)))))
                )
            )
            kval = (nth(2, nth(1, out)) if al_truthy(has_xor) else 0)
            i_cmp = (nth(2, out) if al_truthy(has_xor) else nth(1, out))
            i_jcc = (nth(3, out) if al_truthy(has_xor) else nth(2, out))
            l_jcc = (nth(3, out_lives) if al_truthy(has_xor) else nth(2, out_lives))
            mval = (
                nth(2, i1)
                if (al_num_eq(head(i1), 31) and al_num_eq(nth(1, i1), treg) and numberp(nth(2, i1)))
                else -1
            )
            cval = (
                nth(2, i_cmp)
                if (al_num_eq(head(i_cmp), 10) and al_num_eq(nth(1, i_cmp), treg) and numberp(nth(2, i_cmp)))
                else -1
            )
            cc = (nth(1, i_jcc) if al_num_eq(head(i_jcc), 5) else "")
            l_tgt = (xa_be_x64_lv_tgt_in(nth(2, i_jcc), lbl_to_bid, live_in_m) if al_num_eq(head(i_jcc), 5) else -1)
            l_both = ((l_jcc | l_tgt) if (l_tgt >= 0) else -1)
            if (not ((al_num_eq(mval, 7) or al_num_eq(mval, 15)) and
                (kval >= 0) and
                (kval <= mval) and
                (cval >= 1) and
                (cval <= mval) and
                (al_equal(cc, "b") or al_equal(cc, "ae")) and
                (l_both >= 0) and
                al_num_eq((l_both & 65536), 0) and
                al_num_eq((l_both & al_wrap((1 << (treg & 63)))), 0))):
                return None
            else:
                ml = xa_be_x64_pp_bt_lowmask(0, mval, kval, cval, 0)
                full = (255 if al_num_eq(mval, 7) else 65535)
                lim = (16 if al_num_eq(mval, 7) else 4096)
                mul = (72340172838076673 if al_num_eq(mval, 7) else 281479271743489)
                inv = (ml ^ full)
                use_inv = (al_bool((ml >= lim)) and al_bool((inv < lim)))
                fits = (True if (ml < lim) else use_inv)
                if (not al_truthy(fits)):
                    return None
                else:
                    mask = al_wrap(((inv if al_truthy(use_inv) else ml) * mul))
                    ncc = (xa_be_x64_invert_cc(cc) if al_truthy(use_inv) else cc)
                    tail_o = (tail(tail(tail(tail(out)))) if al_truthy(has_xor) else tail(tail(tail(out))))
                    tail_l = (tail(tail(tail(tail(out_lives)))) if al_truthy(has_xor) else tail(tail(tail(out_lives))))
                    jnew = [5, ncc, nth(2, i_jcc)]
                    lj = xa_be_x64_lv_step(jnew, l_jcc, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                    ibt = [263, treg, sreg]
                    lbt = xa_be_x64_lv_step(ibt, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                    imv = [4, treg, mask]
                    lmv = xa_be_x64_lv_step(imv, lbt, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                    return [rem, lmv, cons(imv, cons(ibt, cons(jnew, tail_o))), cons(lbt, cons(lj, cons(l_jcc, tail_l)))]

def xa_be_x64_pp_r2_pass_ex4(ir, no_mv_ret_p, unref_ok_p, hb_lbl_ok_p):
    if (ir is None):
        return ir
    else:
        lt1 = xa_be_x64_pp_lbl_tails(ir, {})
        rf1 = (
            None
            if ((not al_truthy(unref_ok_p)) or al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir)))
            else xa_be_x64_pp_ref_lbls(ir, {})
        )
        st1 = xa_be_x64_pp_st32_disps(ir, {})
        pm1 = xa_be_x64_pp_lbl_pos(ir, 0, {})
        lp1 = cons(pm1, xa_be_x64_pp_bk_hdrs(ir, 0, pm1, {}))
        r1 = xa_be_x64_pp_r2_loop_ex3(ir, lt1, rf1, st1, lp1, 0, no_mv_ret_p, None, None)
        ir_mid = (
            ir
            if (not al_truthy(tail(r1)))
            else (
                lambda ir1:
                    (
                        lambda rf2:
                            (
                                lambda st2:
                                    (
                                        lambda pm2:
                                            (
                                                lambda lp2:
                                                    (
                                                        lambda r2:
                                                            (head(r2) if al_truthy(tail(r2)) else ir1)
                                                    )(xa_be_x64_pp_r2_loop_ex3(ir1, xa_be_x64_pp_lbl_tails(ir1, {}), rf2, st2, lp2, 0, no_mv_ret_p, None, None))
                                            )(cons(pm2, xa_be_x64_pp_bk_hdrs(ir1, 0, pm2, {})))
                                    )(xa_be_x64_pp_lbl_pos(ir1, 0, {}))
                            )(xa_be_x64_pp_st32_disps(ir1, {}))
                    )((
                            None
                            if ((not al_truthy(unref_ok_p)) or al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir1)))
                            else xa_be_x64_pp_ref_lbls(ir1, {})
                        ))
            )(head(r1))
        )
        ir_hb = xa_be_x64_pp_r2_hdr_bounce_loop(ir_mid, no_mv_ret_p, hb_lbl_ok_p, {}, 4)
        ir_hc = xa_be_x64_pp_hoist_cmov_consts(ir_hb, no_mv_ret_p)
        return xa_be_x64_pp_hoist_bt_mask(ir_hc, no_mv_ret_p)

def xa_be_x64_pp_r2_pass_ex3(ir, no_mv_ret_p, unref_ok_p):
    return xa_be_x64_pp_r2_pass_ex4(ir, no_mv_ret_p, unref_ok_p, unref_ok_p)

# Legacy wrappers default `unref-ok-p` to `nil` (fail-closed when EH/debug side-tables are unknown to caller).
def xa_be_x64_pp_r2_pass_ex(ir, no_mv_ret_p):
    return xa_be_x64_pp_r2_pass_ex3(ir, no_mv_ret_p, None)

def xa_be_x64_pp_r2_pass(ir):
    return xa_be_x64_pp_r2_pass_ex3(ir, None, None)

# Match `[0..2 non-flag mov-rr/mov-ri] + (76 "ne"|"e" dst src)` after `(140 cc c) (141 c) (28 c c)` when post-cmov
# flags are dead; returns `(cons rev-emitted rest)` or nil.
# local
def xa_be_x64_pp_try_setcc_cmov(cc, c: int, xs, lt_m, no_mv_ret_p):
    return xa_be_x64_pp_scm_loop(cc, c, xs, 0, None, lt_m, no_mv_ret_p)

# Inner scanner for `xa-be-x64-pp-try-setcc-cmov` (excludes `(4 r 0)` in case zero-imm mov lowers to `xor` clobbering RFLAGS).
# local
def xa_be_x64_pp_scm_loop(cc, c: int, xs, k: int, mid, lt_m, no_mv_ret_p):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 76) and
            (al_equal(nth(1, ins), "ne") or al_equal(nth(1, ins), "e")) and
            (not al_num_eq(nth(2, ins), c)) and
            (not al_num_eq(nth(3, ins), c)) and
            al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(xs), 16))):
            ecc = (cc if al_equal(nth(1, ins), "ne") else xa_be_x64_invert_cc(cc))
            c_dead = al_or(
                xa_be_x64_pp_overwrites_soon_sr_p(c, tail(xs), lt_m, 28, None),
                lambda: xa_be_x64_pp_r2_dead_sr_p(c, tail(xs), lt_m, no_mv_ret_p, 40)
            )
            if al_truthy(c_dead):
                return cons(cons([76, ecc, nth(2, ins), nth(3, ins)], mid), tail(xs))
            else:
                return cons(
                    cons([76, ecc, nth(2, ins), nth(3, ins)], xa_append_fast(mid, [[141, c], [140, cc, c]])),
                    tail(xs)
                )
        elif ((k < 2) and
            ((al_num_eq(op, 1) and (not al_num_eq(nth(1, ins), c)) and (not al_num_eq(nth(2, ins), c))) or
                (al_num_eq(op, 4) and (not al_num_eq(nth(1, ins), c))))):
            return xa_be_x64_pp_scm_loop(cc, c, tail(xs), al_wrap((k + 1)), cons(ins, mid), lt_m, no_mv_ret_p)
        else:
            return None

# Drop redundant `(145 32 r r)` (`movslq r32, r64`) after zero-extending `(135 r base off)` (`movl mem, r32`) when
# the following instruction(s) produce bit-identical results & flags:
#   (a) `(31 r mask)` (`and-ri`) with `0 <= mask <= 2^31-1` (bits 63..31 of mask are 0 -> identical 64-bit result & flags),
#   (b) `(28 r r)` + `(5|6 "e"|"ne" tgt)` (R2 Rule 18) or `(28 r r)` + `(140 "e"|"ne" r)` + `(141 r)` with flags dead after,
#   (c) `(10 r imm)` (`0 <= imm <= 2^31-1`) + `(5|6 "e"|"ne" tgt)` with `r` & flags dead on both taken and fallthrough edges.
# local
def xa_be_x64_pp_try_drop_sext32(ins, r2, lt_m, no_mv_ret_p):
    r = nth(1, ins)
    nx = head(r2)
    nop = head(nx)
    r3 = tail(r2)
    if (al_num_eq(nop, 31) and
        al_num_eq(nth(1, nx), r) and
        (nth(2, nx) >= 0) and
        (nth(2, nx) <= 2147483647)):
        return cons([ins], r2)
    elif (al_equal(nx, [28, r, r]) and pairp(r3)):
        b = head(r3)
        bop = head(head(r3))
        if ((al_num_eq(bop, 5) or al_num_eq(bop, 6)) and
            al_truthy((
                lambda cc, tgt, tl:
                    al_or(
                        (
                            (
                                (
                                    (
                                        al_or(
                                            xa_be_x64_pp_dead_at_lbl_p(r, tgt, lt_m, None),
                                            lambda: al_or(
                                                xa_be_x64_pp_lbl_overwrites_p(r, tgt, lt_m),
                                                lambda: xa_be_x64_pp_r2_dead_sr_p(r, tl, lt_m, no_mv_ret_p, 120)
                                            )
                                        )
                                        if al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(r3), 16))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_pp_r2_flags_dead_p(tl, 16))
                                    else None
                                )
                                if (not (tl is None))
                                else None
                            )
                            if al_equal(cc, "ne")
                            else None
                        ),
                        lambda: (
                            (
                                (
                                    (
                                        xa_be_x64_pp_overwrites_soon_sr_p(r, tail(r3), lt_m, 8, None)
                                        if al_truthy(xa_be_x64_pp_flags_dead_p(tail(r3), 16))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_pp_r2_flags_dead_p(tl, 16))
                                    else None
                                )
                                if (not (tl is None))
                                else None
                            )
                            if al_equal(cc, "e")
                            else None
                        )
                    )
            )(nth(1, b), nth(2, b), lt_m.get(nth(2, b))))):
            return cons([ins], r2)
        elif (al_num_eq(bop, 140) and
            (al_equal(nth(1, b), "e") or al_equal(nth(1, b), "ne")) and
            al_num_eq(nth(2, b), r) and
            pairp(tail(r3)) and
            al_equal(head(tail(r3)), [141, r]) and
            al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(tail(r3)), 16))):
            return cons([ins], r2)
        else:
            return None
    elif (al_num_eq(nop, 10) and
        al_num_eq(nth(1, nx), r) and
        (nth(2, nx) >= 0) and
        (nth(2, nx) <= 2147483647) and
        pairp(r3) and
        (al_num_eq(head(head(r3)), 5) or al_num_eq(head(head(r3)), 6)) and
        (al_equal(nth(1, head(r3)), "e") or al_equal(nth(1, head(r3)), "ne"))):
        tgt = nth(2, head(r3))
        tl = lt_m.get(tgt)
        if ((not (tl is None)) and
            al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, r3, lt_m, no_mv_ret_p, 40)) and
            al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(r3), 16)) and
            al_truthy(xa_be_x64_pp_r2_flags_dead_p(tl, 16))):
            return cons([ins], r2)
        else:
            return None
    else:
        return None

# Rule (18c) helper: eliminate/fold/downgrade redundant `(145 32 d2 d)` after `(120 d base idx disp)` or `(145 32 d s)`.
# local
def xa_be_x64_pp_try_fold_sext32_after(ins, nx, r2, lt_m, no_mv_ret_p):
    op = head(ins)
    d = (nth(1, ins) if al_num_eq(op, 120) else nth(2, ins))
    d2 = nth(2, nx)
    if al_num_eq(d2, d):
        return cons([ins], r2)
    elif al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, 40)):
        if al_num_eq(op, 120):
            dp = xa_idx_disp(ins)
            return cons(
                [
                    (
                        [120, d2, nth(2, ins), nth(3, ins)]
                        if al_num_eq(dp, 0)
                        else [120, d2, nth(2, ins), nth(3, ins), dp]
                    )
                ],
                r2
            )
        else:
            return cons([[145, 32, d2, nth(3, ins)]], r2)
    elif (pairp(r2) and
        al_num_eq(head(head(r2)), 10) and
        al_num_eq(nth(1, head(r2)), d2) and
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(d2, tail(r2), lt_m, no_mv_ret_p, 40))):
        return cons([[10, d, nth(2, head(r2))], ins], tail(r2))
    elif (pairp(r2) and
        al_num_eq(head(head(r2)), 22) and
        (al_num_eq(nth(1, head(r2)), d2) or al_num_eq(nth(2, head(r2)), d2)) and
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(d2, tail(r2), lt_m, no_mv_ret_p, 96))):
        c1 = (d if al_num_eq(nth(1, head(r2)), d2) else nth(1, head(r2)))
        c2 = (d if al_num_eq(nth(2, head(r2)), d2) else nth(2, head(r2)))
        return cons([[22, c1, c2], ins], tail(r2))
    else:
        return cons([[1, d2, d], ins], r2)

# Rule (20) helper: rewrite SIB load/store `m` replacing index `idx` with `base` and displacement `disp + K*S` when
# `disp2` fits in signed 32-bit `[-2147483648, 2147483647]`. Returns rewritten instruction or `nil`.
# local
def xa_be_x64_pp_lea_sib_rw(idx: int, base: int, k: int, m):
    op = head(m)
    if ((al_num_eq(op, 40) or al_num_eq(op, 42) or al_num_eq(op, 44) or al_num_eq(op, 120)) and
        al_num_eq(nth(3, m), idx)):
        sc = (1 if al_num_eq(op, 40) else (8 if al_num_eq(op, 44) else 4))
        d2 = al_wrap((xa_idx_disp(m) + al_wrap((k * sc))))
        if ((d2 >= -2147483648) and (d2 <= 2147483647)):
            return [op, nth(1, m), nth(2, m), base, d2]
        else:
            return None
    elif ((al_num_eq(op, 41) or al_num_eq(op, 43) or al_num_eq(op, 45)) and al_num_eq(nth(2, m), idx)):
        sc = (1 if al_num_eq(op, 41) else (8 if al_num_eq(op, 45) else 4))
        d2 = al_wrap((xa_idx_disp(m) + al_wrap((k * sc))))
        if ((d2 >= -2147483648) and (d2 <= 2147483647)):
            return [op, nth(1, m), base, nth(3, m), d2]
        else:
            return None
    else:
        return None

# local
def xa_be_x64_pp_try_lea_sib(ins, r1):
    if (r1 is None):
        return None
    else:
        idx = nth(1, ins)
        base = nth(2, ins)
        k = nth(3, ins)
        rw0 = xa_be_x64_pp_lea_sib_rw(idx, base, k, head(r1))
        if (not (rw0 is None)):
            return cons([rw0, ins], tail(r1))
        elif (al_truthy((
                lambda c0:
                    (
                        al_bool(al_num_eq(c0, 10)) or
                        (al_bool(al_num_eq(c0, 22)) or (al_bool(al_num_eq(c0, 13)) or al_bool(al_num_eq(c0, 28))))
                    )
            )(head(head(r1)))) and
            pairp(tail(r1)) and
            al_truthy((lambda b0: (al_bool(al_num_eq(b0, 5)) or al_bool(al_num_eq(b0, 6))))(head(head(tail(r1))))) and
            pairp(tail(tail(r1)))):
            rw2 = xa_be_x64_pp_lea_sib_rw(idx, base, k, head(tail(tail(r1))))
            if (not (rw2 is None)):
                return cons([rw2, head(tail(r1)), head(r1), ins], tail(tail(tail(r1))))
            else:
                return None
        else:
            return None

# Rule (22) worklist proof: returns `t` iff register `r` has ZERO reachable uses sensitive to bits 63..32
# (i.e. `zext32(v)` is 100% observationally indistinguishable from `sext32(v)` on every reachable path).
# local
def xa_be_x64_pp_hi32_dead_wl(r: int, xs, wl, seen, lt_m, single_ret_p, fuel: int):
    if (fuel <= 0):
        return None
    elif (xs is None):
        if (wl is None):
            return True
        else:
            return xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, fuel)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 2) and al_num_eq(nth(1, ins), r) and (not al_num_eq(nth(2, ins), r))) or
            (al_num_eq(op, 4) and al_num_eq(nth(1, ins), r)) or
            (al_num_eq(op, 1) and al_num_eq(nth(1, ins), r) and (not al_num_eq(nth(2, ins), r))) or
            (al_num_eq(op, 14) and al_num_eq(nth(1, ins), r) and (not al_num_eq(nth(2, ins), r))) or
            ((al_num_eq(op, 135) or al_num_eq(op, 261)) and
                al_num_eq(nth(1, ins), r) and
                (not al_num_eq(nth(2, ins), r))) or
            ((al_num_eq(op, 40) or
                    al_num_eq(op, 42) or
                    al_num_eq(op, 44) or
                    al_num_eq(op, 120) or
                    al_num_eq(op, 148)) and
                al_num_eq(nth(1, ins), r) and
                (not al_num_eq(nth(2, ins), r)) and
                (not al_num_eq(nth(3, ins), r))) or
            (al_num_eq(op, 19) and al_num_eq(nth(1, ins), r) and (not al_num_eq(r, 4))) or
            ((al_num_eq(op, 27) or al_num_eq(op, 163)) and
                al_num_eq(nth(1, ins), r) and
                al_num_eq(nth(2, ins), r))):
            if (wl is None):
                return True
            else:
                return xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 19) and (not al_num_eq(nth(1, ins), r))):
            return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 31) and
            al_num_eq(nth(1, ins), r) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 2147483647)):
            if (wl is None):
                return True
            else:
                return xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 1) and
            al_num_eq(nth(2, ins), r) and
            (not al_num_eq(nth(1, ins), r)) and
            pairp(tail(xs)) and
            al_truthy((
                lambda nx:
                    (
                        al_bool(al_num_eq(head(nx), 31)) and
                        (
                            al_bool(al_num_eq(nth(1, nx), nth(1, ins))) and
                            (al_bool((nth(2, nx) >= 0)) and al_bool((nth(2, nx) <= 2147483647)))
                        )
                    )
            )(head(tail(xs))))):
            return xa_be_x64_pp_hi32_dead_wl(r, tail(tail(xs)), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 32) or al_num_eq(op, 33)) and
            al_num_eq(nth(1, ins), r) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 2147483647) and
            al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(xs), 16))):
            return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 263) and al_num_eq(nth(2, ins), r) and (not al_num_eq(nth(1, ins), r))):
            return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 43) and
                al_num_eq(nth(3, ins), r) and
                (not al_num_eq(nth(1, ins), r)) and
                (not al_num_eq(nth(2, ins), r))) or
            (al_num_eq(op, 136) and al_num_eq(nth(3, ins), r) and (not al_num_eq(nth(1, ins), r)))):
            return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (((al_num_eq(op, 10) and
                    al_num_eq(nth(1, ins), r) and
                    (nth(2, ins) >= 0) and
                    (nth(2, ins) <= 2147483647)) or
                al_equal(ins, [28, r, r])) and
            pairp(tail(xs)) and
            al_truthy((
                lambda jc:
                    (
                        (
                            (
                                (
                                    lambda tl:
                                        (
                                            (
                                                xa_be_x64_pp_r2_flags_dead_p(tl, 16)
                                                if al_truthy(xa_be_x64_pp_r2_flags_dead_p(tail(tail(xs)), 16))
                                                else None
                                            )
                                            if (not (tl is None))
                                            else None
                                        )
                                )(lt_m.get(nth(2, jc)))
                                if (xa_list_len(wl) < 10)
                                else None
                            )
                            if (al_equal(nth(1, jc), "e") or al_equal(nth(1, jc), "ne"))
                            else None
                        )
                        if (al_num_eq(head(jc), 5) or al_num_eq(head(jc), 6))
                        else None
                    )
            )(head(tail(xs))))):
            lbl = nth(2, head(tail(xs)))
            t1 = lt_m.get(lbl)
            if (lbl in seen):
                return xa_be_x64_pp_hi32_dead_wl(r, tail(tail(xs)), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                return xa_be_x64_pp_hi32_dead_wl(r, tail(tail(xs)), cons(t1, wl), map_put(seen, lbl, True), lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 9)) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
            if (al_num_eq(r, 4) or al_num_eq(r, 5)):
                return None
            elif ((not al_truthy(xa_be_x64_noreturn_rt0_p(nth(1, ins)))) and
                (al_num_eq(r, 1) or
                    al_num_eq(r, 2) or
                    al_num_eq(r, 6) or
                    al_num_eq(r, 7) or
                    al_num_eq(r, 8) or
                    al_num_eq(r, 9))):
                return None
            elif (wl is None):
                return True
            else:
                return xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            lbl = nth(1, ins)
            if (lbl in seen):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                t1 = lt_m.get(lbl)
                if (t1 is None):
                    return None
                else:
                    return xa_be_x64_pp_hi32_dead_wl(r, t1, wl, map_put(seen, lbl, True), lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif al_num_eq(op, 0):
            lbl = nth(1, ins)
            if (lbl in seen):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, map_put(seen, lbl, True), lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 50) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif al_num_eq(op, 21):
            if (al_num_eq(r, 6) or
                al_num_eq(r, 7) or
                al_num_eq(r, 9) or
                al_num_eq(r, 10) or
                al_num_eq(r, 11) or
                (al_truthy(single_ret_p) and
                    (al_num_eq(r, 1) or al_num_eq(r, 8) or (al_eq(single_ret_p, sym("sr1")) and al_num_eq(r, 2))))):
                if (wl is None):
                    return True
                else:
                    return xa_be_x64_pp_hi32_dead_wl(r, head(wl), tail(wl), seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                return None
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (xa_list_len(wl) < 10)):
            lbl = nth(2, ins)
            if (lbl in seen):
                return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                t1 = lt_m.get(lbl)
                if (t1 is None):
                    return None
                else:
                    return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), cons(t1, wl), map_put(seen, lbl, True), lt_m, single_ret_p, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 9)):
            return None
        else:
            m = xa_be_x64_ccw_ins_gpr_mask(ins)
            if ((m >= 0) and al_num_eq((m & al_wrap((1 << (r & 63)))), 0)):
                return xa_be_x64_pp_hi32_dead_wl(r, tail(xs), wl, seen, lt_m, single_ret_p, al_wrap((fuel - 1)))
            else:
                return None

