# [Alien pure view (python) | 115 fns, 0 structs | 0 effectful]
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

# Test whether static data label `lbl` names an immutable startup-initialized `.data` constant safe to read speculatively.
# local
def xa_be_a64_peep_const_data_lbl_p(lbl):
    return (
        (
            True
            if al_equal(lbl, "rt_val_t")
            else (
                True
                if al_equal(lbl, "rt_val_empty_str")
                else al_or(
                    (
                        (
                            lambda p5:
                                (al_equal(p5, "xsym_") or (al_equal(p5, "xstr_") or al_equal(p5, "xbig_")))
                        )(al_sub(lbl, 0, 5))
                        if (al_len(lbl) >= 5)
                        else None
                    ),
                    lambda: (al_bool((al_len(lbl) >= 3)) and al_equal(al_sub(lbl, 0, 3), "xq_"))
                )
            )
        )
        if stringp(lbl)
        else None
    )

# Return the destination GPR `d` (`0..28`, `d != 16`) if `ins` is a pure non-faulting non-flag-setting op reading no `x16`, else `-1`.
# local
def xa_be_a64_peep_csel_op_dst(ins):
    op = head(ins)
    d = nth(1, ins)
    if (not (numberp(d) and (d >= 0) and (d <= 28) and (not al_num_eq(d, 16)))):
        return -1
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")):
            return d
        elif al_equal(__xar_case_k, sym("adr-ldr-x")):
            if al_truthy(xa_be_a64_peep_const_data_lbl_p(nth(2, ins))):
                return d
            else:
                return -1
        elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
            s = nth(2, ins)
            if ((s >= 0) and (s < 31) and (not al_num_eq(s, 16))):
                return d
            else:
                return -1
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")):
            a = nth(2, ins)
            b = nth(3, ins)
            if ((a >= 0) and
                (a < 31) and
                (not al_num_eq(a, 16)) and
                (b >= 0) and
                (b < 31) and
                (not al_num_eq(b, 16))):
                return d
            else:
                return -1
        else:
            return -1

# Classify a pure `csel` diamond arm as `'zero`, `'one`, `'neg1`, `(cons 'reg s)`, or `'op`.
# local
def xa_be_a64_peep_csel_kind(ins):
    op = head(ins)
    if (al_eq(op, sym("movz")) and al_num_eq(nth(3, ins), 0) and al_num_eq(nth(2, ins), 0)):
        return sym("zero")
    elif (al_eq(op, sym("movz")) and al_num_eq(nth(3, ins), 0) and al_num_eq(nth(2, ins), 1)):
        return sym("one")
    elif (al_eq(op, sym("movn")) and al_num_eq(nth(3, ins), 0) and al_num_eq(nth(2, ins), 0)):
        return sym("neg1")
    elif al_eq(op, sym("mov-rr")):
        return cons(sym("reg"), nth(2, ins))
    else:
        return sym("op")

# Rewrite the destination GPR of a `csel-op-dst`-verified instruction to `nd` (`16`).
# local
def xa_be_a64_peep_csel_retgt(ins, nd):
    return cons(head(ins), cons(nd, tail(tail(ins))))

# Decode signed 16-bit immediate from `(movz/movn _ imm 0)`, or nil.
# local
def xa_be_a64_peep_movw0_val(ins):
    op = head(ins)
    if (al_eq(op, sym("movz")) and al_num_eq(nth(3, ins), 0)):
        return nth(2, ins)
    elif (al_eq(op, sym("movn")) and al_num_eq(nth(3, ins), 0)):
        return al_wrap((-1 - nth(2, ins)))
    else:
        return None

# Build a branchless `csel`/`csinc`/`csinv`/`csneg`/`cset` sequence computing `ins-t` when `cc` holds else `ins-f` into `d`, or nil.
# local
def xa_be_a64_peep_csel_pair(d, ins_t, ins_f, cc, x16_dead):
    kt = xa_be_a64_peep_csel_kind(ins_t)
    kf = xa_be_a64_peep_csel_kind(ins_f)
    inv = xa_be_a64_invert_cc(cc)
    if (inv is None):
        return None
    elif al_equal(ins_t, ins_f):
        return [ins_t]
    elif (al_eq(kt, sym("one")) and al_eq(kf, sym("zero"))):
        return [[sym("cset"), d, cc]]
    elif (al_eq(kt, sym("zero")) and al_eq(kf, sym("one"))):
        return [[sym("cset"), d, inv]]
    elif (al_eq(kt, sym("neg1")) and al_eq(kf, sym("zero"))):
        return [[sym("csinv"), d, 31, 31, inv]]
    elif (al_eq(kt, sym("zero")) and al_eq(kf, sym("neg1"))):
        return [[sym("csinv"), d, 31, 31, cc]]
    elif (pairp(kt) and pairp(kf)):
        return [[sym("csel"), d, tail(kt), tail(kf), cc]]
    elif (pairp(kt) and al_eq(kf, sym("zero"))):
        return [[sym("csel"), d, tail(kt), 31, cc]]
    elif (al_eq(kt, sym("zero")) and pairp(kf)):
        return [[sym("csel"), d, 31, tail(kf), cc]]
    elif (pairp(kt) and al_eq(kf, sym("one"))):
        return [[sym("csinc"), d, tail(kt), 31, cc]]
    elif (al_eq(kt, sym("one")) and pairp(kf)):
        return [[sym("csinc"), d, tail(kf), 31, inv]]
    elif (pairp(kt) and al_eq(kf, sym("neg1"))):
        return [[sym("csinv"), d, tail(kt), 31, cc]]
    elif (al_eq(kt, sym("neg1")) and pairp(kf)):
        return [[sym("csinv"), d, tail(kf), 31, inv]]
    elif al_eq(kf, sym("zero")):
        return [ins_t, [sym("csel"), d, d, 31, cc]]
    elif al_eq(kt, sym("zero")):
        return [ins_f, [sym("csel"), d, 31, d, cc]]
    elif al_eq(kf, sym("one")):
        return [ins_t, [sym("csinc"), d, d, 31, cc]]
    elif al_eq(kt, sym("one")):
        return [ins_f, [sym("csinc"), d, d, 31, inv]]
    elif al_eq(kf, sym("neg1")):
        return [ins_t, [sym("csinv"), d, d, 31, cc]]
    elif al_eq(kt, sym("neg1")):
        return [ins_f, [sym("csinv"), d, d, 31, inv]]
    elif al_truthy((
        lambda vt, vf:
            (
                al_bool((not (vt is None))) and
                (
                    al_bool((not (vf is None))) and
                    (
                        al_bool(al_num_eq(vf, al_wrap((vt + 1)))) or
                        (
                            al_bool(al_num_eq(vt, al_wrap((vf + 1)))) or
                            (al_bool(al_num_eq(vf, al_wrap((0 - vt)))) or al_bool(al_num_eq(vf, al_wrap((-1 - vt)))))
                        )
                    )
                )
            )
    )(xa_be_a64_peep_movw0_val(ins_t), xa_be_a64_peep_movw0_val(ins_f))):
        vt = xa_be_a64_peep_movw0_val(ins_t)
        vf = xa_be_a64_peep_movw0_val(ins_f)
        if al_num_eq(vf, al_wrap((vt + 1))):
            return [ins_t, [sym("csinc"), d, d, d, cc]]
        elif al_num_eq(vt, al_wrap((vf + 1))):
            return [ins_f, [sym("csinc"), d, d, d, inv]]
        elif al_num_eq(vf, al_wrap((0 - vt))):
            return [ins_t, [sym("csneg"), d, d, d, cc]]
        else:
            return [ins_t, [sym("csinv"), d, d, d, cc]]
    elif pairp(kf):
        if (not al_num_eq(tail(kf), d)):
            return [ins_t, [sym("csel"), d, d, tail(kf), cc]]
        elif al_truthy(x16_dead):
            return [xa_be_a64_peep_csel_retgt(ins_t, 16), [sym("csel"), d, 16, tail(kf), cc]]
        else:
            return None
    elif pairp(kt):
        if (not al_num_eq(tail(kt), d)):
            return [ins_f, [sym("csel"), d, tail(kt), d, cc]]
        elif al_truthy(x16_dead):
            return [xa_be_a64_peep_csel_retgt(ins_f, 16), [sym("csel"), d, tail(kt), 16, cc]]
        else:
            return None
    elif al_truthy(x16_dead):
        return [xa_be_a64_peep_csel_retgt(ins_t, 16), ins_f, [sym("csel"), d, 16, d, cc]]
    else:
        return None

# Fold zero-scratch skip-1 conditional updates and full 4/5-instruction non-faulting diamonds (`bcond`, `cbz`/`cbnz`,
# `tbz`/`tbnz`) into branchless `csel`/`csinc`/`csinv`/`cset` sequences while strictly preserving NZCV, `x16` hygiene, and refcounts.
def xa_be_a64_peep_fold_select_ex(br, r1, tgt, ref_m, back_m, flag_m, x16_ok_p):
    op = head(br)
    if (r1 is None):
        return None
    elif (al_eq(op, sym("bcond")) and al_truthy(xa_be_a64_peep_leading_lbl_p(tail(r1), tgt))):
        sel0 = xa_be_a64_peep_branch_select(br, r1, tgt)
        if (sel0 is None):
            return None
        else:
            return cons([sel0], tail(r1))
    elif (al_truthy(xa_be_a64_peep_local_lbl_p(tgt)) and
        al_equal(ref_m.get(tgt), 1) and
        (not (tgt in back_m)) and
        pairp(tail(r1)) and
        al_eq(head(head(tail(r1))), sym("b")) and
        pairp(tail(tail(r1))) and
        al_eq(head(head(tail(tail(r1)))), sym("lbl")) and
        al_equal(nth(1, head(tail(tail(r1)))), tgt) and
        pairp(tail(tail(tail(r1))))):
        ins_f = head(r1)
        lj = nth(1, head(tail(r1)))
        r3 = tail(tail(tail(r1)))
        ins_t = head(r3)
        tail_2 = tail(r3)
        if (al_equal(tgt, lj) or (not al_truthy(xa_be_a64_peep_leading_lbl_p(tail_2, lj)))):
            return None
        else:
            d = xa_be_a64_peep_csel_op_dst(ins_f)
            tpost = xa_be_a64_peep_skip_lbls(tail_2)
            skip_cmpbr = (
                (
                    (
                        (
                            lambda ti:
                                (
                                    (
                                        al_eq(head(ti), sym("cmp-i")) and
                                        (
                                            al_equal(nth(1, ti), d) and
                                            (pairp(tail(tpost)) and al_eq(head(head(tail(tpost))), sym("bcond")))
                                        )
                                    ) or
                                    ((al_eq(head(ti), sym("cbz")) or al_eq(head(ti), sym("cbnz"))) and al_equal(nth(1, ti), d))
                                )
                        )(head(tpost))
                        if (al_eq(head(ins_f), sym("movz")) or
                            al_eq(head(ins_f), sym("adr-ldr-x")) or
                            al_eq(head(ins_t), sym("movz")) or
                            al_eq(head(ins_t), sym("adr-ldr-x")))
                        else None
                    )
                    if pairp(tpost)
                    else None
                )
                if (d >= 0)
                else None
            )
            if ((d < 0) or al_truthy(skip_cmpbr) or (not al_num_eq(xa_be_a64_peep_csel_op_dst(ins_t), d))):
                return None
            else:
                cond_ok = ((cons(None, nth(1, br)) if (xa_be_a64_cc_code(nth(1, br)) < 14) else None) if al_eq(op, sym("bcond")) else ((
                    lambda r:
                        (
                            cons([sym("cmp-i"), r, 0], ("eq" if al_eq(op, sym("cbz")) else "ne"))
                            if ((r >= 0) and
                                (r <= 28) and
                                (not al_num_eq(r, 16)) and
                                al_truthy(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 16)))
                            else None
                        )
                )(nth(1, br)) if (al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) else ((
                    lambda r, bit:
                        (
                            cons([sym("tst-bm"), r, (al_wrap((64 - bit)) & 63), 0], ("eq" if al_eq(op, sym("tbz")) else "ne"))
                            if ((r >= 0) and
                                (r <= 28) and
                                (not al_num_eq(r, 16)) and
                                (bit >= 0) and
                                (bit <= 63) and
                                al_truthy(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 16)))
                            else None
                        )
                )(nth(1, br), nth(2, br)) if (al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) else None)))
                if (cond_ok is None):
                    return None
                else:
                    pre_cmp = head(cond_ok)
                    cc = tail(cond_ok)
                    x16_dead = xa_be_a64_peep_x16_dead_tail_p(tail_2, x16_ok_p, 12)
                    seq = xa_be_a64_peep_csel_pair(d, ins_t, ins_f, cc, x16_dead)
                    if (seq is None):
                        return None
                    else:
                        return cons((seq if (pre_cmp is None) else cons(pre_cmp, seq)), tail_2)
    else:
        return None

# Replace a branch over one register-only assignment with the corresponding conditional select.
# The fallthrough assignment is not an independent entry point; the join label and NZCV stay intact.
def xa_be_a64_peep_branch_select(br, rest, tgt):
    if (al_eq(head(br), sym("bcond")) and
        pairp(rest) and
        al_truthy(xa_be_a64_peep_leading_lbl_p(tail(rest), tgt)) and
        (xa_be_a64_cc_code(nth(1, br)) < 14)):
        ins = head(rest)
        op = head(ins)
        d = nth(1, ins)
        s = nth(2, ins)
        cc = nth(1, br)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("add-i")):
            if ((d < 31) and (s < 31) and ((not al_eq(op, sym("add-i"))) or al_equal(nth(3, ins), 1))):
                return [
                    (lambda __xar_k: (sym("csel") if al_equal(__xar_k, sym("mov-rr")) else (sym("csneg") if al_equal(__xar_k, sym("neg-r")) else (sym("csinv") if al_equal(__xar_k, sym("mvn-r")) else sym("csinc")))))(op),
                    d,
                    d,
                    s,
                    cc
                ]
            else:
                return None
        elif al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movz")):
            if ((d < 31) and
                al_num_eq(nth(3, ins), 0) and
                (al_num_eq(s, 0) or (al_eq(op, sym("movz")) and al_num_eq(s, 1)))):
                return [
                    (sym("csinv") if al_eq(op, sym("movn")) else (sym("csinc") if al_num_eq(s, 1) else sym("csel"))),
                    d,
                    d,
                    31,
                    cc
                ]
            else:
                return None
        else:
            return None
    else:
        return None

# Exact key-value intersection of two association lists `a1` and `a2`.
def xa_be_a64_peep_al_isect(a1, a2, acc):
    if ((a1 is None) or (a2 is None)):
        return acc
    else:
        p = head(a1)
        hit = xa_be_a64_peep_al_get(head(p), a2)
        if ((not (hit is None)) and al_equal(hit, tail(p))):
            return xa_be_a64_peep_al_isect(tail(a1), a2, cons(p, acc))
        else:
            return xa_be_a64_peep_al_isect(tail(a1), a2, acc)

# Intersect two constant-fact alists `(reg . int|'nz)`, preserving exact constants and joining distinct non-zero facts to `'nz`.
def xa_be_a64_peep_const_isect(c1, c2, acc):
    if ((c1 is None) or (c2 is None)):
        return acc
    else:
        p = head(c1)
        k = head(p)
        v1 = tail(p)
        v2 = xa_be_a64_peep_al_get(k, c2)
        if (v2 is None):
            return xa_be_a64_peep_const_isect(tail(c1), c2, acc)
        elif al_equal(v1, v2):
            return xa_be_a64_peep_const_isect(tail(c1), c2, cons(p, acc))
        elif ((al_eq(v1, sym("nz")) or (numberp(v1) and (not al_num_eq(v1, 0)))) and
            (al_eq(v2, sym("nz")) or (numberp(v2) and (not al_num_eq(v2, 0))))):
            return xa_be_a64_peep_const_isect(tail(c1), c2, cons(cons(k, sym("nz")), acc))
        else:
            return xa_be_a64_peep_const_isect(tail(c1), c2, acc)

# Read-only key presence check for single-key alists (`const-m`, `tag-m`).
def xa_be_a64_peep_al_has_key_p(k, al):
    if (al is None):
        return None
    elif al_num_eq(head(head(al)), k):
        return True
    else:
        return xa_be_a64_peep_al_has_key_p(k, tail(al))

# Tail-recursive single-key filter for `const-m`/`tag-m`.
def xa_be_a64_peep_al_del_key_loop(k, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        if al_num_eq(head(p), k):
            return xa_be_a64_peep_al_del_key_loop(k, tail(al), acc)
        else:
            return xa_be_a64_peep_al_del_key_loop(k, tail(al), cons(p, acc))

# Remove key `k` from a single-key alist without allocating when `k` is absent.
def xa_be_a64_peep_al_del_key(k, al):
    if ((al is None) or (not al_truthy(xa_be_a64_peep_al_has_key_p(k, al)))):
        return al
    else:
        return xa_be_a64_peep_al_del_key_loop(k, al, None)

# Kill GPR `d` from `(const-m . tag-m)` pair `kt`.
def xa_be_a64_peep_kt_kill(d, kt):
    if ((d >= 31) or ((head(kt) is None) and (tail(kt) is None))):
        return kt
    else:
        return cons(xa_be_a64_peep_al_del_key(d, head(kt)), xa_be_a64_peep_al_del_key(d, tail(kt)))

# Kill `d` and optionally bind `(d . cval)` in `const-m` and `(d . tval)` in `tag-m`.
def xa_be_a64_peep_kt_set(d, cval, tval, kt):
    if (d >= 31):
        return kt
    else:
        c0 = xa_be_a64_peep_al_del_key(d, head(kt))
        t0 = xa_be_a64_peep_al_del_key(d, tail(kt))
        c1 = (c0 if (cval is None) else cons(cons(d, cval), c0))
        t1 = (t0 if (tval is None) else cons(cons(d, tval), t0))
        return cons(c1, t1)

# Filter `tag-m` across a call (`bl`): callee-saved `x19..x25` preserve their low 3 tag bits even across copying GC.
def xa_be_a64_peep_tag_keep_cs(tm, acc):
    if (tm is None):
        return acc
    else:
        p = head(tm)
        r = head(p)
        if ((r >= 19) and (r <= 25)):
            return xa_be_a64_peep_tag_keep_cs(tail(tm), cons(p, acc))
        else:
            return xa_be_a64_peep_tag_keep_cs(tail(tm), acc)

# Update `(const-m . tag-m)` across a `bl` call (clearing `const-m` and caller-saved `tag-m`, preserving callee-saved `tag-m`).
def xa_be_a64_peep_kt_bl(kt):
    if (tail(kt) is None):
        return cons(None, None)
    else:
        return cons(None, xa_be_a64_peep_tag_keep_cs(tail(kt), None))

# Single-pass check returning bitmask of whether `x16` (bit 0) and/or `x17` (bit 1) are upward-exposed after any label in `xs`.
def xa_be_a64_peep_regs1617_ue_loop(xs, in16, in17, ue):
    if ((xs is None) or al_num_eq(ue, 3)):
        return ue
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return xa_be_a64_peep_regs1617_ue_loop(tail(xs), al_bool(al_num_eq((ue & 1), 0)), al_bool(al_num_eq((ue & 2), 0)), ue)
        elif ((not al_truthy(in16)) and (not al_truthy(in17))):
            return xa_be_a64_peep_regs1617_ue_loop(tail(xs), None, None, ue)
        elif (al_eq(op, sym("bl")) or al_eq(op, sym("ret")) or al_eq(op, sym("brk"))):
            return xa_be_a64_peep_regs1617_ue_loop(tail(xs), None, None, ue)
        elif (al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("stp-pre")) or
            al_eq(op, sym("ldp-post")) or
            al_eq(op, sym("nop"))):
            return xa_be_a64_peep_regs1617_ue_loop(tail(xs), in16, in17, ue)
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))):
            r = head(tail(ins))
            u16 = (al_equal(r, 16) if al_truthy(in16) else None)
            u17 = (al_equal(r, 17) if al_truthy(in17) else None)
            ue1 = (ue | ((1 if al_truthy(u16) else 0) | (2 if al_truthy(u17) else 0)))
            return xa_be_a64_peep_regs1617_ue_loop(tail(xs), (al_bool((not al_truthy(u16))) if al_truthy(in16) else None), (al_bool((not al_truthy(u17))) if al_truthy(in17) else None), ue1)
        else:
            n16 = (None if (not al_truthy(in16)) else (None if al_truthy(xa_be_a64_peep_kills_gpr_p(ins, 16)) else (True if al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, 16)) else sym("ue"))))
            n17 = (None if (not al_truthy(in17)) else (None if al_truthy(xa_be_a64_peep_kills_gpr_p(ins, 17)) else (True if al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, 17)) else sym("ue"))))
            ue1 = (ue | ((1 if al_eq(n16, sym("ue")) else 0) | (2 if al_eq(n17, sym("ue")) else 0)))
            return xa_be_a64_peep_regs1617_ue_loop(tail(xs), al_eq(n16, True), al_eq(n17, True), ue1)

# Check whether GPR `reg` (`16` or `17`) is ever upward-exposed (read before written) after any label in `xs`.
def xa_be_a64_peep_reg_ue_p(xs, reg, in_blk):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return xa_be_a64_peep_reg_ue_p(tail(xs), reg, True)
        elif (not al_truthy(in_blk)):
            return xa_be_a64_peep_reg_ue_p(tail(xs), reg, None)
        elif (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, reg)) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("brk"))):
            return xa_be_a64_peep_reg_ue_p(tail(xs), reg, None)
        elif (al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("stp-pre")) or
            al_eq(op, sym("ldp-post")) or
            al_eq(op, sym("nop"))):
            return xa_be_a64_peep_reg_ue_p(tail(xs), reg, in_blk)
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))):
            if al_equal(nth(1, ins), reg):
                return True
            else:
                return xa_be_a64_peep_reg_ue_p(tail(xs), reg, in_blk)
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, reg)):
            return xa_be_a64_peep_reg_ue_p(tail(xs), reg, in_blk)
        else:
            return True

# Check whether `x16` is ever upward-exposed (read before written) after any label in `xs`.
def xa_be_a64_peep_x16_ue_p(xs, in_blk):
    return xa_be_a64_peep_reg_ue_p(xs, 16, in_blk)

# Prove `x16` is dead in straight-line `tail` (assuming `x16-ok-p` proves `x16` is never upward-exposed at any label).
def xa_be_a64_peep_x16_dead_tail_p(xs, x16_ok_p, fuel):
    if (not al_truthy(x16_ok_p)):
        return None
    elif ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, 16)) or
            al_eq(op, sym("lbl")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("brk"))):
            return True
        elif (al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("stp-pre")) or
            al_eq(op, sym("ldp-post")) or
            al_eq(op, sym("nop"))):
            return xa_be_a64_peep_x16_dead_tail_p(tail(xs), x16_ok_p, al_wrap((fuel - 1)))
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))):
            if al_equal(nth(1, ins), 16):
                return None
            else:
                return xa_be_a64_peep_x16_dead_tail_p(tail(xs), x16_ok_p, al_wrap((fuel - 1)))
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, 16)):
            return xa_be_a64_peep_x16_dead_tail_p(tail(xs), x16_ok_p, al_wrap((fuel - 1)))
        else:
            return None

# Statically evaluate `cmp c, imm` (`0 <= imm <= 4095`, signed fixnum `c`) under ARMv8 condition `cc`; returns `'t`, `'f`, or `'unk`.
def xa_be_a64_peep_eval_cmp_cc(cc, c, imm):
    if (al_equal(cc, "eq") or al_equal(cc, "e")):
        if al_num_eq(c, imm):
            return True
        else:
            return sym("f")
    elif al_equal(cc, "ne"):
        if (not al_num_eq(c, imm)):
            return True
        else:
            return sym("f")
    elif (al_equal(cc, "lt") or al_equal(cc, "l")):
        if (c < imm):
            return True
        else:
            return sym("f")
    elif al_equal(cc, "ge"):
        if (c >= imm):
            return True
        else:
            return sym("f")
    elif al_equal(cc, "le"):
        if (c <= imm):
            return True
        else:
            return sym("f")
    elif (al_equal(cc, "gt") or al_equal(cc, "g")):
        if (c > imm):
            return True
        else:
            return sym("f")
    elif (al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")):
        if ((c >= 0) and (c < imm)):
            return True
        else:
            return sym("f")
    elif (al_equal(cc, "cs") or al_equal(cc, "hs") or al_equal(cc, "ae")):
        if ((c < 0) or (c >= imm)):
            return True
        else:
            return sym("f")
    elif (al_equal(cc, "ls") or al_equal(cc, "be")):
        if ((c >= 0) and (c <= imm)):
            return True
        else:
            return sym("f")
    elif (al_equal(cc, "hi") or al_equal(cc, "a")):
        if ((c < 0) or (c > imm)):
            return True
        else:
            return sym("f")
    else:
        return sym("unk")

# Skip an optional `(b L_out)` before leading `(lbl L_out)` so un-inverted `b.le L_in; b L_out; L_out:` matches range fusion.
def xa_be_a64_peep_range_skip_b(tail_2, l_out):
    if (pairp(tail_2) and
        al_eq(head(head(tail_2)), sym("b")) and
        al_equal(nth(1, head(tail_2)), l_out) and
        al_truthy(xa_be_a64_peep_leading_lbl_p(tail(tail_2), l_out))):
        return tail(tail_2)
    else:
        return tail_2

# Emit folded range-check sequence `(sub-i 16 r lo1)?; cmp-i; bcond u-cc tgt` onto `tail`, omitting `sub-i` when `lo1 == 0`.
# local
def xa_be_a64_peep_emit_range(r, lo1, hi, u_cc, tgt, tail_2):
    if al_num_eq(lo1, 0):
        return cons([sym("cmp-i"), r, hi], cons([sym("bcond"), u_cc, tgt], tail_2))
    else:
        return cons(
            [sym("sub-i"), 16, r, lo1],
            cons([sym("cmp-i"), 16, al_wrap((hi - lo1))], cons([sym("bcond"), u_cc, tgt], tail_2))
        )

# Try signed range-check fusion on `(cmp-i r lo)` + `r1` with active `copy-m` substitution on the second compare
# (handling `b.lt`/`b.le` and un-inverted `b.ge`/`b.gt`, closed `[lo1, hi]`, and half-open `[lo1, hi)`):
# 1) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.le L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.ls L_in`
# 2) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.gt L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.hi L_out`
# 3) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.lt L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cc L_in`
# 4) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.ge L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cs L_out`
# Valid for all 64-bit signed `r` when `0 <= lo1 <= hi <= 4095` (`lo1 < hi` for half-open), NZCV flags (and `x16` if `lo1 > 0`) are dead.
def xa_be_a64_peep_fold_range_cm(r, lo, r1, ref_m, flag_m, x16_ok_p, copy_m):
    if ((r < 0) or
        (r > 28) or
        (lo < 0) or
        (lo > 4095) or
        (not (pairp(r1) and pairp(tail(r1)) and pairp(tail(tail(r1)))))):
        return None
    else:
        b1 = head(r1)
        s1 = ([lo, nth(2, b1), tail(r1)] if (al_eq(head(b1), sym("bcond")) and (al_equal(nth(1, b1), "lt") or al_equal(nth(1, b1), "l"))) else ([al_wrap((lo + 1)), nth(2, b1), tail(r1)] if (al_eq(head(b1), sym("bcond")) and al_equal(nth(1, b1), "le") and (lo < 4095)) else ([
            (lo if al_equal(nth(1, b1), "ge") else al_wrap((lo + 1))),
            nth(1, nth(1, r1)),
            tail(tail(tail(r1)))
        ] if (al_eq(head(b1), sym("bcond")) and
            (al_equal(nth(1, b1), "ge") or al_equal(nth(1, b1), "gt") or al_equal(nth(1, b1), "g")) and
            al_eq(head(nth(1, r1)), sym("b")) and
            al_eq(head(nth(2, r1)), sym("lbl")) and
            al_equal(nth(1, nth(2, r1)), nth(2, b1)) and
            (not (ref_m is None)) and
            al_equal(ref_m.get(nth(2, b1)), 1) and
            (al_equal(nth(1, b1), "ge") or (lo < 4095))) else None)))
        if ((s1 is None) or (not (pairp(nth(2, s1)) and pairp(tail(nth(2, s1)))))):
            return None
        else:
            lo1 = nth(0, s1)
            l_out = nth(1, s1)
            after1 = nth(2, s1)
            c2 = head(after1)
            b2 = nth(1, after1)
            tail0 = tail(tail(after1))
            if ((al_num_eq(lo1, 0) or (al_truthy(x16_ok_p) and (not al_num_eq(r, 16)))) and
                al_eq(head(c2), sym("cmp-i")) and
                al_num_eq(xa_be_a64_peep_cp_reg(nth(1, c2), copy_m), r) and
                al_truthy((lambda hi: (al_bool((hi >= lo1)) and al_bool((hi <= 4095))))(nth(2, c2))) and
                al_eq(head(b2), sym("bcond"))):
                hi = nth(2, c2)
                cc2 = nth(1, b2)
                l_tgt = nth(2, b2)
                tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out)
                if (al_equal(cc2, "le") and
                    al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)) and
                    (al_num_eq(lo1, 0) or al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, 12)))):
                    return xa_be_a64_peep_emit_range(r, lo1, hi, "ls", l_tgt, tail1)
                elif ((al_equal(cc2, "gt") or al_equal(cc2, "g")) and
                    al_equal(l_tgt, l_out) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)) and
                    (al_num_eq(lo1, 0) or al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12)))):
                    return xa_be_a64_peep_emit_range(r, lo1, hi, "hi", l_out, tail0)
                elif ((hi > lo1) and
                    (al_equal(cc2, "lt") or al_equal(cc2, "l")) and
                    al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)) and
                    (al_num_eq(lo1, 0) or al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, 12)))):
                    return xa_be_a64_peep_emit_range(r, lo1, hi, "cc", l_tgt, tail1)
                elif ((hi > lo1) and
                    al_equal(cc2, "ge") and
                    al_equal(l_tgt, l_out) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)) and
                    (al_num_eq(lo1, 0) or al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12)))):
                    return xa_be_a64_peep_emit_range(r, lo1, hi, "cs", l_out, tail0)
                else:
                    return None
            else:
                return None

# Fuse sign-bit check `tbnz r, #63, L_out` (or un-inverted `tbz r, #63, L_mid; b L_out; L_mid:`) followed by
# `cmp r, #hi; b.gt/ge/le/lt` (`0 <= hi < 2^63`) into one unsigned `cmp r, #hi; b.hi/cs/ls/cc` without clobbering `x16`.
def xa_be_a64_peep_fold_tbnz63_range(ins, r1, ref_m, flag_m, copy_m):
    op = head(ins)
    if (not ((al_eq(op, sym("tbnz")) or al_eq(op, sym("tbz"))) and
        al_num_eq(nth(2, ins), 63) and
        (nth(1, ins) < 31) and
        pairp(r1) and
        pairp(tail(r1)))):
        return None
    else:
        r = nth(1, ins)
        s1 = (cons(nth(3, ins), r1) if al_eq(op, sym("tbnz")) else (cons(nth(1, head(r1)), tail(tail(r1))) if (pairp(tail(tail(r1))) and
            al_eq(head(head(r1)), sym("b")) and
            al_eq(head(nth(1, r1)), sym("lbl")) and
            al_equal(nth(1, nth(1, r1)), nth(3, ins)) and
            (not (ref_m is None)) and
            al_equal(ref_m.get(nth(3, ins)), 1)) else None))
        if ((s1 is None) or (not (pairp(tail(s1)) and pairp(tail(tail(s1)))))):
            return None
        else:
            l_out = head(s1)
            after1 = tail(s1)
            c2 = head(after1)
            b2 = nth(1, after1)
            tail0 = tail(tail(after1))
            c2_ok = (
                (al_eq(head(c2), sym("cmp-i")) or al_eq(head(c2), sym("cmp-i12"))) and
                (
                    al_bool(al_num_eq(xa_be_a64_peep_cp_reg(nth(1, c2), copy_m), r)) and
                    (
                        al_bool((nth(2, c2) >= 0)) and
                        (al_bool((nth(2, c2) <= 4095)) and al_eq(head(b2), sym("bcond")))
                    )
                )
            )
            if (not al_truthy(c2_ok)):
                return None
            else:
                c2_out = [head(c2), r, nth(2, c2)]
                cc2 = nth(1, b2)
                l_tgt = nth(2, b2)
                tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out)
                if ((al_equal(cc2, "gt") or al_equal(cc2, "g")) and
                    al_equal(l_tgt, l_out) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m))):
                    return cons(c2_out, cons([sym("bcond"), "hi", l_out], tail0))
                elif (al_equal(cc2, "ge") and
                    al_equal(l_tgt, l_out) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m))):
                    return cons(c2_out, cons([sym("bcond"), "cs", l_out], tail0))
                elif (al_equal(cc2, "le") and
                    al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m))):
                    return cons(c2_out, cons([sym("bcond"), "ls", l_tgt], tail1))
                elif ((al_equal(cc2, "lt") or al_equal(cc2, "l")) and
                    al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m))):
                    return cons(c2_out, cons([sym("bcond"), "cc", l_tgt], tail1))
                else:
                    return None

# Skip leading `(lbl ...)` entries in `xs` to locate the first real instruction of a label block.
# local
def xa_be_a64_peep_skip_lbls(xs):
    if (pairp(xs) and al_eq(head(head(xs)), sym("lbl"))):
        return xa_be_a64_peep_skip_lbls(tail(xs))
    else:
        return xs

# Optional fallthrough target immediately after a conditional branch (either a leading local label or an unconditional `b`).
# local
def xa_be_a64_peep_br_fall_tgt(xs):
    if (not pairp(xs)):
        return None
    elif (al_eq(head(head(xs)), sym("lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, head(xs))))):
        return nth(1, head(xs))
    elif al_eq(head(head(xs)), sym("b")):
        return nth(1, head(xs))
    else:
        return None

# Build forward-only `cmpbr-m` mapping non-backedge local labels whose body begins with `cmp-i; bcond` or `cbz`/`cbnz`
# to `(kind reg imm cc taken-tgt fall-tgt)` for static jump threading.
# local
def xa_be_a64_peep_build_cmpbr(xs, back_m, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        r1 = tail(xs)
        if (al_eq(head(ins), sym("lbl")) and
            al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in back_m))):
            lbl = nth(1, ins)
            body = xa_be_a64_peep_skip_lbls(r1)
            i1 = (head(body) if pairp(body) else None)
            r2 = (tail(body) if pairp(body) else None)
            if (pairp(i1) and
                al_eq(head(i1), sym("cmp-i")) and
                (nth(1, i1) < 31) and
                pairp(r2) and
                al_eq(head(head(r2)), sym("bcond"))):
                b1 = head(r2)
                return xa_be_a64_peep_build_cmpbr(r1, back_m, map_put(m, lbl, [sym("cmp"), nth(1, i1), nth(2, i1), nth(1, b1), nth(2, b1), xa_be_a64_peep_br_fall_tgt(tail(r2))]))
            elif (pairp(i1) and
                (al_eq(head(i1), sym("cbz")) or al_eq(head(i1), sym("cbnz"))) and
                (nth(1, i1) < 31)):
                return xa_be_a64_peep_build_cmpbr(r1, back_m, map_put(m, lbl, [head(i1), nth(1, i1), 0, "", nth(2, i1), xa_be_a64_peep_br_fall_tgt(r2)]))
            else:
                return xa_be_a64_peep_build_cmpbr(r1, back_m, m)
        else:
            return xa_be_a64_peep_build_cmpbr(r1, back_m, m)

# Upgrade a 6-element `cfg` vector to an 8-element vector carrying `cmpbr-m` and `user-fn-p` (`xfn_*` entry) once at `peep-run-r6` entry.
# Only `xfn_*` functions run strictly after `_start` and `xa_init_program` finish initializing `rt_val_t`/`rt_val_empty_str`/`xsym_*`/`xbig_*`.
# local
def xa_be_a64_peep_cfg_upgrade(xs, cfg):
    user_fn_p = (
        (
            (xa_be_a64_str_pfx_p(head(tail(head(xs))), "xfn_") if stringp(head(tail(head(xs)))) else None)
            if al_eq(head(head(xs)), sym("lbl"))
            else None
        )
        if pairp(xs)
        else None
    )
    return [
        cfg[0],
        cfg[1],
        cfg[2],
        cfg[3],
        cfg[4],
        cfg[5],
        xa_be_a64_peep_build_cmpbr(xs, cfg[3], {}),
        user_fn_p
    ]

# Try statically threading an unconditional `(b tgt)` through a forward `cmp-i; bcond` or `cbz`/`cbnz` label using `kt`.
# local
def xa_be_a64_peep_thread_cmpbr(tgt, kt, cmpbr_m, flag_m):
    if ((cmpbr_m is None) or (not (tgt in cmpbr_m)) or ((head(kt) is None) and (tail(kt) is None))):
        return None
    else:
        ent = cmpbr_m.get(tgt)
        kind = nth(0, ent)
        r = nth(1, ent)
        imm = nth(2, ent)
        cc = nth(3, ent)
        btgt = nth(4, ent)
        fl = nth(5, ent)
        cv = (None if (head(kt) is None) else xa_be_a64_peep_al_get(r, head(kt)))
        tv = (None if (tail(kt) is None) else xa_be_a64_peep_al_get(r, tail(kt)))
        stat = ((xa_be_a64_peep_eval_cmp_cc(cc, cv, imm) if numberp(cv) else (sym("f") if (al_eq(cv, sym("nz")) and al_num_eq(imm, 0) and (al_equal(cc, "eq") or al_equal(cc, "e"))) else (True if (al_eq(cv, sym("nz")) and al_num_eq(imm, 0) and al_equal(cc, "ne")) else (sym("f") if ((not (tv is None)) and
            (not al_num_eq((imm & 7), tv)) and
            (al_equal(cc, "eq") or al_equal(cc, "e"))) else (True if ((not (tv is None)) and (not al_num_eq((imm & 7), tv)) and al_equal(cc, "ne")) else sym("unk")))))) if al_eq(kind, sym("cmp")) else ((True if al_eq(kind, sym("cbz")) else sym("f")) if al_equal(cv, 0) else ((sym("f") if al_eq(kind, sym("cbz")) else True) if ((not (cv is None)) or ((not (tv is None)) and (not al_num_eq(tv, 0)))) else sym("unk"))))
        if (al_eq(stat, True) and
            (not al_equal(btgt, tgt)) and
            ((not al_eq(kind, sym("cmp"))) or
                (not al_truthy(xa_be_a64_peep_local_lbl_p(btgt))) or
                (btgt in flag_m))):
            return btgt
        elif (al_eq(stat, sym("f")) and
            (not (fl is None)) and
            (not al_equal(fl, tgt)) and
            ((not al_eq(kind, sym("cmp"))) or
                (not al_truthy(xa_be_a64_peep_local_lbl_p(fl))) or
                (fl in flag_m))):
            return fl
        else:
            return None

# Update `ref-m` (saturated at 2) in 8-element `cfg` when `(b old-tgt)` threads to `(b new-tgt)`.
# Only an exact single-ref count (`1`) drops to 0; saturated counts (`>= 2`) stay saturated so live refs are never orphaned.
# local
def xa_be_a64_peep_cfg_retarget(cfg, old_tgt, new_tgt):
    rm0 = cfg[0]
    rc = rm0.get(old_tgt)
    rm1 = (map_del(rm0, old_tgt) if al_equal(rc, 1) else rm0)
    rm2 = (
        map_put(rm1, new_tgt, (2 if (new_tgt in rm1) else 1))
        if al_truthy(xa_be_a64_peep_local_lbl_p(new_tgt))
        else rm1
    )
    return [rm2, cfg[1], cfg[2], cfg[3], cfg[4], cfg[5], cfg[6], cfg[7]]

# Look up known low-3-bit tag `0..7` for GPR `r` (treating `xzr=31` as 0), or nil if unknown.
# local
def xa_be_a64_peep_reg_tag(r, kt):
    if al_num_eq(r, 31):
        return 0
    elif (tail(kt) is None):
        return None
    else:
        return xa_be_a64_peep_al_get(r, tail(kt))

# Static tag `(0..7)` for startup-initialized immutable global value slots loaded by `adr-ldr-x`, or nil.
# local
def xa_be_a64_peep_const_lbl_tag(lbl):
    if (not stringp(lbl)):
        return None
    elif (al_equal(lbl, "rt_val_t") or al_truthy(xa_be_a64_str_pfx_p(lbl, "xsym_"))):
        return 3
    elif al_equal(lbl, "rt_val_empty_str"):
        return 2
    elif al_truthy(xa_be_a64_str_pfx_p(lbl, "xbig_")):
        return 6
    else:
        return None

# Compute updated `kt` `(const-m . tag-m)` after a single-GPR-def op in `peep-run-r6`, propagating tag-0 and user-fn const-data tags.
# local
def xa_be_a64_peep_kt_for_op(op, ins, d, kt, user_fn_p):
    if (not (d < 31)):
        return kt
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("adr-ldr-x")):
            tv = (xa_be_a64_peep_const_lbl_tag(nth(2, ins)) if al_truthy(user_fn_p) else None)
            if (tv is None):
                return xa_be_a64_peep_kt_kill(d, kt)
            else:
                return xa_be_a64_peep_kt_set(d, sym("nz"), tv, kt)
        elif al_equal(__xar_case_k, sym("adr-lbl-add")):
            lbl = nth(2, ins)
            off = nth(3, ins)
            if (al_truthy(xa_be_a64_peep_aligned8_lbl_p(lbl)) and (off >= 0) and (off <= 7)):
                return xa_be_a64_peep_kt_set(d, sym("nz"), off, kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")):
            rn = nth(2, ins)
            ta = (xa_be_a64_peep_al_get(rn, tail(kt)) if ((rn < 31) and (not (tail(kt) is None))) else None)
            if (ta is None):
                return xa_be_a64_peep_kt_kill(d, kt)
            else:
                return xa_be_a64_peep_kt_set(d, None, ((al_wrap((ta - nth(3, ins))) if al_eq(op, sym("sub-i")) else al_wrap((ta + nth(3, ins)))) & 7), kt)
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt)
            if ((not (ta is None)) and (not (tb is None))):
                return xa_be_a64_peep_kt_set(d, None, ((al_wrap((ta - tb)) if al_eq(op, sym("sub-r")) else al_wrap((ta + tb))) & 7), kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsl")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt)
            sh = nth(4, ins)
            if ((not (ta is None)) and (sh >= 3)):
                return xa_be_a64_peep_kt_set(d, None, ta, kt)
            elif ((not (ta is None)) and (not (tb is None)) and (sh >= 0) and (sh < 3)):
                return xa_be_a64_peep_kt_set(d, None, ((
                    al_wrap((ta - al_wrap((tb << (sh & 63)))))
                    if al_eq(op, sym("sub-r-lsl"))
                    else al_wrap((ta + al_wrap((tb << (sh & 63)))))
                ) & 7), kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("mul")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt)
            if (al_equal(ta, 0) or al_equal(tb, 0)):
                return xa_be_a64_peep_kt_set(d, None, 0, kt)
            elif ((not (ta is None)) and (not (tb is None))):
                return xa_be_a64_peep_kt_set(d, None, (al_wrap((ta * tb)) & 7), kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt)
            tc = xa_be_a64_peep_reg_tag(nth(4, ins), kt)
            pt = (0 if (al_equal(ta, 0) or al_equal(tb, 0)) else ((al_wrap((ta * tb)) & 7) if ((not (ta is None)) and (not (tb is None))) else None))
            if ((not (pt is None)) and (not (tc is None))):
                return xa_be_a64_peep_kt_set(d, None, ((al_wrap((tc - pt)) if al_eq(op, sym("msub")) else al_wrap((tc + pt))) & 7), kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("and-r")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt)
            if (al_equal(ta, 0) or al_equal(tb, 0)):
                return xa_be_a64_peep_kt_set(d, None, 0, kt)
            elif ((not (ta is None)) and (not (tb is None))):
                return xa_be_a64_peep_kt_set(d, None, (ta & tb), kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt)
            if ((not (ta is None)) and (not (tb is None))):
                return xa_be_a64_peep_kt_set(d, None, ((ta | tb) if al_eq(op, sym("orr-r")) else (ta ^ tb)), kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("neg-r")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            if (not (ta is None)):
                return xa_be_a64_peep_kt_set(d, None, (al_wrap((0 - ta)) & 7), kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        elif al_equal(__xar_case_k, sym("csel")):
            ta = xa_be_a64_peep_reg_tag(nth(2, ins), kt)
            tb = xa_be_a64_peep_reg_tag(nth(3, ins), kt)
            if ((not (ta is None)) and (not (tb is None)) and al_num_eq(ta, tb)):
                return xa_be_a64_peep_kt_set(d, None, ta, kt)
            else:
                return xa_be_a64_peep_kt_kill(d, kt)
        else:
            return xa_be_a64_peep_kt_kill(d, kt)

# Derive `ext-m` sign/zero-extension fact produced by a general-group op in `peep-run-r6-g7`, or nil.
# local
def xa_be_a64_peep_ext_for_op(op, ins, ext_m):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("csel")):
        return xa_be_a64_peep_join_ext(
            xa_be_a64_peep_reg_ext(nth(2, ins), ext_m),
            xa_be_a64_peep_reg_ext(nth(3, ins), ext_m)
        )
    elif al_equal(__xar_case_k, sym("csinc")):
        if al_num_eq(nth(3, ins), 31):
            return xa_be_a64_peep_join_ext(xa_be_a64_peep_reg_ext(nth(2, ins), ext_m), cons(sym("zext"), 0))
        else:
            return None
    elif al_equal(__xar_case_k, sym("csinv")):
        if al_num_eq(nth(3, ins), 31):
            return xa_be_a64_peep_join_ext(xa_be_a64_peep_reg_ext(nth(2, ins), ext_m), cons(sym("sext"), 0))
        else:
            return None
    elif al_equal(__xar_case_k, sym("and-r")):
        ea = xa_be_a64_peep_reg_ext(nth(2, ins), ext_m)
        eb = xa_be_a64_peep_reg_ext(nth(3, ins), ext_m)
        if (pairp(ea) and al_eq(head(ea), sym("zext")) and pairp(eb) and al_eq(head(eb), sym("zext"))):
            return cons(sym("zext"), (tail(ea) if (tail(ea) <= tail(eb)) else tail(eb)))
        elif (pairp(ea) and al_eq(head(ea), sym("zext"))):
            return ea
        elif (pairp(eb) and al_eq(head(eb), sym("zext"))):
            return eb
        else:
            return None
    elif al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")):
        ea = xa_be_a64_peep_reg_ext(nth(2, ins), ext_m)
        eb = xa_be_a64_peep_reg_ext(nth(3, ins), ext_m)
        if (pairp(ea) and al_eq(head(ea), sym("zext")) and pairp(eb) and al_eq(head(eb), sym("zext"))):
            return cons(sym("zext"), (tail(ea) if (tail(ea) >= tail(eb)) else tail(eb)))
        else:
            return None
    elif al_equal(__xar_case_k, sym("eor-bm")):
        if (al_num_eq(nth(3, ins), 0) and
            al_num_eq(nth(4, ins), 0) and
            al_equal(xa_be_a64_peep_reg_ext(nth(2, ins), ext_m), cons(sym("zext"), 0))):
            return cons(sym("zext"), 0)
        else:
            return None
    else:
        return xa_be_a64_peep_op_ext(op)

# Decode `-2^w` (`1 <= w <= 62`) materialized into `x16` by `orr-bm` or `movn`; return `w` or `-1`.
# local
def xa_be_a64_peep_neg_pow2_w(ins):
    op = head(ins)
    if (al_eq(op, sym("orr-bm")) and
        al_equal(nth(1, ins), 16) and
        al_equal(nth(2, ins), 31) and
        al_truthy((
            lambda immr, imms:
                (
                    al_bool((immr >= 2)) and
                    (al_bool((immr <= 63)) and al_bool(al_num_eq(imms, al_wrap((immr - 1)))))
                )
        )(nth(3, ins), nth(4, ins)))):
        return al_wrap((64 - nth(3, ins)))
    elif (al_eq(op, sym("movn")) and al_equal(nth(1, ins), 16) and al_equal(nth(3, ins), 0)):
        return xa_be_a64_imm_pow2_k(al_wrap((nth(2, ins) + 1)))
    else:
        return -1

# True when `ins` loads `+(2^w - 1)` into `x16` (`orr-bm` or `movz`).
# local
def xa_be_a64_peep_pos_mask_w_p(ins, w):
    op = head(ins)
    if (al_eq(op, sym("orr-bm")) and
        al_equal(nth(1, ins), 16) and
        al_equal(nth(2, ins), 31) and
        al_equal(nth(3, ins), 0) and
        al_equal(nth(4, ins), al_wrap((w - 1)))):
        return True
    elif (al_eq(op, sym("movz")) and al_equal(nth(1, ins), 16) and al_equal(nth(3, ins), 0)):
        return al_bool(al_num_eq(xa_be_a64_imm_pow2_k(al_wrap((nth(2, ins) + 1))), w))
    else:
        return None

# Fuse signed bit-width range check `r < -2^w || r > 2^w - 1` (`1 <= w <= 62`, e.g. `i32` `w=31`, fixnum `w=60`)
# from 6 insns / 2 branches into 3 insns / 1 branch: `(sbfm 16 r 0 w); (cmp-r r 16); (bcond "ne"|"eq" tgt)`.
def xa_be_a64_peep_fold_swidth_range(ins, r1, flag_m, x16_ok_p, copy_m):
    w = (xa_be_a64_peep_neg_pow2_w(ins) if al_truthy(x16_ok_p) else -1)
    if ((w < 1) or
        (not (pairp(r1) and pairp(tail(r1)) and pairp(tail(tail(r1))) and pairp(tail(tail(tail(r1))))))):
        return None
    else:
        cm1 = (None if (copy_m is None) else xa_be_a64_peep_al_del_copy(16, copy_m, None))
        c1 = nth(0, r1)
        b1 = nth(1, r1)
        r0 = (
            xa_be_a64_peep_cp_reg(nth(1, c1), cm1)
            if (al_eq(head(c1), sym("cmp-r")) and
                al_equal(nth(2, c1), 16) and
                (nth(1, c1) < 29) and
                (not al_num_eq(nth(1, c1), 16)))
            else -1
        )
        r = (r0 if ((r0 >= 0) and (r0 < 29) and (not al_num_eq(r0, 16))) else -1)
        if ((r < 0) or
            (not al_eq(head(b1), sym("bcond"))) or
            (not (al_equal(nth(1, b1), "lt") or al_equal(nth(1, b1), "l")))):
            return None
        else:
            l_out = nth(2, b1)
            after1 = tail(tail(r1))
            i3 = head(after1)
            hi_pair = (cons(head(tail(tail(after1))), tail(tail(tail(after1)))) if (pairp(tail(after1)) and
                pairp(tail(tail(after1))) and
                al_truthy(xa_be_a64_peep_pos_mask_w_p(i3, w)) and
                al_eq(head(head(tail(after1))), sym("cmp-r")) and
                al_equal(nth(2, head(tail(after1))), 16) and
                al_num_eq(xa_be_a64_peep_cp_reg(nth(1, head(tail(after1))), cm1), r) and
                al_eq(head(head(tail(tail(after1)))), sym("bcond"))) else (cons(head(tail(after1)), tail(tail(after1))) if ((w <= 12) and
                pairp(tail(after1)) and
                al_eq(head(i3), sym("cmp-i")) and
                al_num_eq(xa_be_a64_peep_cp_reg(nth(1, i3), cm1), r) and
                al_num_eq(nth(2, i3), al_wrap((al_wrap((1 << (w & 63))) - 1))) and
                al_eq(head(head(tail(after1))), sym("bcond"))) else None))
            if (hi_pair is None):
                return None
            else:
                b2 = head(hi_pair)
                tail0 = tail(hi_pair)
                cc2 = nth(1, b2)
                l_tgt = nth(2, b2)
                tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out)
                if ((al_equal(cc2, "gt") or al_equal(cc2, "g")) and
                    al_equal(l_tgt, l_out) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)) and
                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12))):
                    return cons(
                        [sym("sbfm"), 16, r, 0, w],
                        cons([sym("cmp-r"), r, 16], cons([sym("bcond"), "ne", l_out], tail0))
                    )
                elif (al_equal(cc2, "le") and
                    al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)) and
                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, 12))):
                    return cons(
                        [sym("sbfm"), 16, r, 0, w],
                        cons([sym("cmp-r"), r, 16], cons([sym("bcond"), "eq", l_tgt], tail1))
                    )
                elif (al_equal(cc2, "le") and
                    pairp(tail0) and
                    al_eq(head(head(tail0)), sym("b")) and
                    al_equal(head(tail(head(tail0))), l_out) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_tgt, flag_m)) and
                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, 12))):
                    return cons(
                        [sym("sbfm"), 16, r, 0, w],
                        cons([sym("cmp-r"), r, 16], cons([sym("bcond"), "eq", l_tgt], tail0))
                    )
                else:
                    return None

# Return an NZCV 4-bit immediate (`N=8, Z=4, C=2, V=1`) that forces condition `cc` to evaluate TRUE, or nil if unsupported.
# local
def xa_be_a64_peep_cc_nzcv_true(cc):
    if (al_equal(cc, "eq") or
        al_equal(cc, "e") or
        al_equal(cc, "le") or
        al_equal(cc, "ls") or
        al_equal(cc, "be")):
        return 4
    elif (al_equal(cc, "ne") or
        al_equal(cc, "ge") or
        al_equal(cc, "gt") or
        al_equal(cc, "g") or
        al_equal(cc, "cc") or
        al_equal(cc, "lo") or
        al_equal(cc, "b") or
        al_equal(cc, "pl")):
        return 0
    elif (al_equal(cc, "lt") or al_equal(cc, "l") or al_equal(cc, "mi")):
        return 8
    elif (al_equal(cc, "cs") or
        al_equal(cc, "hs") or
        al_equal(cc, "ae") or
        al_equal(cc, "hi") or
        al_equal(cc, "a")):
        return 2
    else:
        return None

# Fuse two same-target branches `(bcond cc1 tgt) (cmp-i r2 imm5) (bcond cc2 tgt)` (`0 <= imm5 <= 31`) or
# `(bcond cc1 tgt) (cbz/cbnz r2 tgt)` into one branchless `(ccmp-i r2 imm5 nzcv (inv cc1)) (bcond cc2 tgt)`.
def xa_be_a64_peep_fold_ccmp(ins, r1, flag_m, copy_m):
    if ((not al_eq(head(ins), sym("bcond"))) or (flag_m is None) or (not pairp(r1))):
        return None
    else:
        cc1 = nth(1, ins)
        tgt = nth(2, ins)
        inv1 = (xa_be_a64_invert_cc(cc1) if (xa_be_a64_cc_code(cc1) < 14) else None)
        i1 = head(r1)
        op1 = head(i1)
        if (inv1 is None):
            return None
        elif (al_eq(op1, sym("cmp-i")) and
            (nth(1, i1) < 31) and
            (nth(2, i1) >= 0) and
            (nth(2, i1) <= 31) and
            pairp(tail(r1)) and
            al_eq(head(head(tail(r1))), sym("bcond")) and
            al_equal(nth(2, head(tail(r1))), tgt)):
            b2 = head(tail(r1))
            cc2 = nth(1, b2)
            nzcv = xa_be_a64_peep_cc_nzcv_true(cc2)
            tail_2 = tail(tail(r1))
            r2 = xa_be_a64_peep_cp_reg(nth(1, i1), copy_m)
            if ((not (nzcv is None)) and
                (r2 < 31) and
                al_truthy(xa_be_a64_peep_flags_dead_both_p(tail_2, tgt, flag_m))):
                return cons([sym("ccmp-i"), r2, nth(2, i1), nzcv, inv1], cons(b2, tail_2))
            else:
                return None
        elif ((al_eq(op1, sym("cbz")) or al_eq(op1, sym("cbnz"))) and
            (nth(1, i1) < 31) and
            al_equal(nth(2, i1), tgt)):
            tail_2 = tail(r1)
            r2 = xa_be_a64_peep_cp_reg(nth(1, i1), copy_m)
            is_z = al_eq(op1, sym("cbz"))
            if ((r2 < 31) and al_truthy(xa_be_a64_peep_flags_dead_both_p(tail_2, tgt, flag_m))):
                return cons(
                    [sym("ccmp-i"), r2, 0, (4 if al_truthy(is_z) else 0), inv1],
                    cons([sym("bcond"), ("eq" if al_truthy(is_z) else "ne"), tgt], tail_2)
                )
            else:
                return None
        else:
            return None

# Collect labels referenced by non-branch forms (`adr-lbl`/`u64-lbl`/`addr`/etc.) that must not be deduplicated.
# local
def xa_be_a64_peep_trap_nonbr_refs(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            return xa_be_a64_peep_trap_nonbr_refs(tail(xs), map_put(m, nth(1, ins), True))
        elif al_equal(__xar_case_k, sym("bl")):
            return xa_be_a64_peep_trap_nonbr_refs(tail(xs), (map_put(m, nth(1, ins), True) if al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins))) else m))
        elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-ldr-w")) or al_equal(__xar_case_k, sym("adr-ldr-h")) or al_equal(__xar_case_k, sym("adr-ldr-b")) or al_equal(__xar_case_k, sym("adrp-lbl")) or al_equal(__xar_case_k, sym("adrp-add-lbl")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")):
            return xa_be_a64_peep_trap_nonbr_refs(tail(xs), map_put(m, nth(2, ins), True))
        elif al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("adr-str-w")) or al_equal(__xar_case_k, sym("adr-str-h")) or al_equal(__xar_case_k, sym("adr-str-b")) or al_equal(__xar_case_k, sym("adrp-str-lbl")):
            return xa_be_a64_peep_trap_nonbr_refs(tail(xs), map_put(m, nth(3, ins), True))
        else:
            return xa_be_a64_peep_trap_nonbr_refs(tail(xs), m)

# True when `lbl` is a verified noreturn trap target safe inside a deduplicated cold `(brk ...)` stub.
# local
def xa_be_a64_peep_trap_bl_ok_p(lbl):
    return (
        (
            al_or(
                xa_be_a64_peep_noreturn_trap_p(lbl),
                lambda: al_or(
                    xa_be_a64_str_pfx_p(lbl, "rt_err_"),
                    lambda: (
                        al_equal(lbl, "rt_b_error") or
                        (
                            al_equal(lbl, "rt_fatal_str") or
                            (
                                al_equal(lbl, "rt_fx_ovf") or
                                (
                                    al_equal(lbl, "rt_type_err") or
                                    (
                                        al_equal(lbl, "rt_bad_ret") or
                                        (al_equal(lbl, "rt_error") or al_equal(lbl, "rt_unwind_return"))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if (not al_equal(lbl, "rt_err_i64_msg"))
            else None
        )
        if stringp(lbl)
        else None
    )

# Extract a short (`1..6` insns) branch-free noreturn trap body ending in `(brk ...)` starting at `xs`; returns `(body . after)` or nil.
# local
def xa_be_a64_peep_trap_take(xs, acc, n):
    if ((xs is None) or (n >= 6)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("brk")):
            return cons(reverse(cons(ins, acc)), tail(xs))
        elif (al_eq(op, sym("lbl")) or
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
            al_eq(op, sym("ret")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("blr")) or
            (al_eq(op, sym("bl")) and (not al_truthy(xa_be_a64_peep_trap_bl_ok_p(nth(1, ins)))))):
            return None
        else:
            return xa_be_a64_peep_trap_take(tail(xs), cons(ins, acc), al_wrap((n + 1)))

# Scan `xs` for identical unreachable-by-fallthrough local-labeled `(brk ...)` cold stubs, building `dup-m` (`L_dup -> L_first`).
# local
def xa_be_a64_peep_trap_scan(xs, dead_ft, nonbr_m, seen_m, dup_m):
    if (xs is None):
        return dup_m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_truthy(dead_ft) and
            al_eq(op, sym("lbl")) and
            al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in nonbr_m))):
            tk = xa_be_a64_peep_trap_take(r1, None, 0)
            if (tk is None):
                return xa_be_a64_peep_trap_scan(r1, None, nonbr_m, seen_m, dup_m)
            else:
                l = nth(1, ins)
                body = head(tk)
                first = seen_m.get(body)
                if (first is None):
                    return xa_be_a64_peep_trap_scan(tail(tk), True, nonbr_m, map_put(seen_m, body, l), dup_m)
                else:
                    return xa_be_a64_peep_trap_scan(tail(tk), True, nonbr_m, seen_m, map_put(dup_m, l, first))
        else:
            dft1 = (
                al_eq(op, sym("b")) or
                (al_eq(op, sym("b-far")) or (al_eq(op, sym("ret")) or al_eq(op, sym("brk"))))
            )
            return xa_be_a64_peep_trap_scan(r1, dft1, nonbr_m, seen_m, dup_m)

# Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (brk ...)` stubs.
# local
def xa_be_a64_peep_trap_rw(xs, dup_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_eq(op, sym("lbl")) and (nth(1, ins) in dup_m)):
            tk = xa_be_a64_peep_trap_take(r1, None, 0)
            if (tk is None):
                return xa_be_a64_peep_trap_rw(r1, dup_m, cons(ins, acc))
            else:
                return xa_be_a64_peep_trap_rw(tail(tk), dup_m, acc)
        elif (al_eq(op, sym("b")) or al_eq(op, sym("b-far"))):
            hit = dup_m.get(nth(1, ins))
            return xa_be_a64_peep_trap_rw(r1, dup_m, cons((ins if (hit is None) else [op, hit]), acc))
        elif (al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbnz-far"))):
            hit = dup_m.get(nth(2, ins))
            return xa_be_a64_peep_trap_rw(r1, dup_m, cons((ins if (hit is None) else [op, nth(1, ins), hit]), acc))
        elif (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbnz-far"))):
            hit = dup_m.get(nth(3, ins))
            return xa_be_a64_peep_trap_rw(r1, dup_m, cons((ins if (hit is None) else [op, nth(1, ins), nth(2, ins), hit]), acc))
        else:
            return xa_be_a64_peep_trap_rw(r1, dup_m, cons(ins, acc))

# True when store `ins` writes any byte of the TC catch-record top `[x28 + 208, x28 + 216)`.
# local
def xa_be_a64_peep_ctop_store_p(ins):
    op = head(ins)
    w = (lambda __xar_k: (8 if al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) else (4 if al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) else (2 if al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) else (1 if al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) else (16 if al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("stp-d-off")) else (32 if al_equal(__xar_k, sym("stp-q-off")) else 0)))))))(op)
    pp = (al_eq(op, sym("stp-off")) or (al_eq(op, sym("stp-d-off")) or al_eq(op, sym("stp-q-off"))))
    o = (0 if al_num_eq(w, 0) else (nth(3, ins) if (not al_truthy(pp)) else (al_wrap((nth(4, ins) * 16)) if al_eq(op, sym("stp-q-off")) else al_wrap((nth(4, ins) * 8)))))
    return (
        al_bool((w > 0)) and
        (
            al_equal((nth(3, ins) if al_truthy(pp) else nth(2, ins)), 28) and
            (al_bool((o < 216)) and al_bool((al_wrap((o + w)) > 208)))
        )
    )

# True when `xs` writes the TC catch-record top `[x28 + 208]`, disabling trap deduplication across handler depths.
# local
def xa_be_a64_peep_has_catch_top_p(xs):
    if (xs is None):
        return None
    elif al_truthy(xa_be_a64_peep_ctop_store_p(head(xs))):
        return True
    else:
        return xa_be_a64_peep_has_catch_top_p(tail(xs))

# Deduplicate identical local-labeled cold `(brk ...)` trap stubs inside a function (zero-alloc when <2 `brk`s or no dups).
def xa_be_a64_peep_dedup_traps(xs):
    if ((xa_be_a64_ir_count_op_loop(xs, sym("brk"), 0) < 2) or
        al_truthy(xa_be_a64_peep_has_catch_top_p(xs))):
        return xs
    else:
        nonbr_m = xa_be_a64_peep_trap_nonbr_refs(xs, {})
        dup_m = xa_be_a64_peep_trap_scan(xs, None, nonbr_m, {}, {})
        if al_num_eq(al_len(dup_m), 0):
            return xs
        else:
            return xa_be_a64_peep_trap_rw(xs, dup_m, None)

# Public wrapper for signed range-check fusion with empty `copy-m`.
def xa_be_a64_peep_fold_range(r, lo, r1, ref_m, flag_m, x16_ok_p):
    return xa_be_a64_peep_fold_range_cm(r, lo, r1, ref_m, flag_m, x16_ok_p, None)

# Record/intersect forward-only incoming edge state `(copy and slot ext const tag csig mvclr)` at local label `tgt`.
# Strip `x16`/`x17` from every register-tracked map to preserve strict intra-block scratch register discipline.
def xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, kt, cmp_sig, mvclr_p, back_m, edge_m):
    if ((not al_truthy(xa_be_a64_peep_local_lbl_p(tgt))) or (tgt in back_m)):
        return edge_m
    else:
        cm0 = (
            None
            if (copy_m is None)
            else xa_be_a64_peep_al_del_copy(17, xa_be_a64_peep_al_del_copy(16, copy_m, None), None)
        )
        am0 = (
            None
            if (and_m is None)
            else xa_be_a64_peep_al_del_and(17, xa_be_a64_peep_al_del_and(16, and_m, None), None)
        )
        sm0 = (
            None
            if (slot_m is None)
            else xa_be_a64_peep_al_del_slot_reg(17, xa_be_a64_peep_al_del_slot_reg(16, slot_m, None), None)
        )
        em0 = (
            None
            if (ext_m is None)
            else xa_be_a64_peep_al_del_ext(17, xa_be_a64_peep_al_del_ext(16, ext_m, None), None)
        )
        kc0 = xa_be_a64_peep_al_del_key(17, xa_be_a64_peep_al_del_key(16, head(kt)))
        kt0 = xa_be_a64_peep_al_del_key(17, xa_be_a64_peep_al_del_key(16, tail(kt)))
        cs0 = xa_be_a64_peep_csig_kill(17, xa_be_a64_peep_csig_kill(16, cmp_sig))
        if (not (tgt in edge_m)):
            return map_put(edge_m, tgt, [cm0, am0, sm0, em0, kc0, kt0, cs0, mvclr_p])
        else:
            prev = edge_m.get(tgt)
            return map_put(edge_m, tgt, [
                xa_be_a64_peep_al_isect(nth(0, prev), cm0, None),
                xa_be_a64_peep_al_isect(nth(1, prev), am0, None),
                xa_be_a64_peep_al_isect(nth(2, prev), sm0, None),
                xa_be_a64_peep_al_isect(nth(3, prev), em0, None),
                xa_be_a64_peep_const_isect(nth(4, prev), kc0, None),
                xa_be_a64_peep_al_isect(nth(5, prev), kt0, None),
                (cs0 if al_equal(nth(6, prev), cs0) else None),
                (mvclr_p if al_truthy(nth(7, prev)) else None)
            ])

# Derive branch-sensitive `(taken-kt . fall-kt)` for `(bcond cc tgt)` using `cmp-sig` and `and-m`.
def xa_be_a64_peep_refine_bcond(cc, cmp_sig, and_m, kt):
    if (cmp_sig is None):
        return cons(kt, kt)
    else:
        ci = nth(0, cmp_sig)
        cop = head(ci)
        if (al_eq(cop, sym("cmp-i")) and (nth(1, ci) < 31)):
            r = nth(1, ci)
            imm = nth(2, ci)
            am_hit = (
                xa_be_a64_peep_al_get(r, and_m)
                if ((imm >= 0) and (imm <= 7) and (not (and_m is None)))
                else None
            )
            tag_base = (
                nth(0, am_hit)
                if (pairp(am_hit) and
                    al_eq(nth(1, am_hit), sym("and-bm")) and
                    al_equal(nth(2, am_hit), 0) and
                    al_equal(nth(3, am_hit), 2))
                else -1
            )
            eq_kt0 = xa_be_a64_peep_kt_set(r, imm, (imm & 7), kt)
            eq_kt = (
                xa_be_a64_peep_kt_set(tag_base, xa_be_a64_peep_al_get(tag_base, head(eq_kt0)), imm, eq_kt0)
                if (tag_base >= 0)
                else eq_kt0
            )
            ne_kt = (
                xa_be_a64_peep_kt_set(r, sym("nz"), xa_be_a64_peep_al_get(r, tail(kt)), kt)
                if (al_num_eq(imm, 0) and (xa_be_a64_peep_al_get(r, head(kt)) is None))
                else kt
            )
            if (al_equal(cc, "eq") or al_equal(cc, "e")):
                return cons(eq_kt, ne_kt)
            elif al_equal(cc, "ne"):
                return cons(ne_kt, eq_kt)
            else:
                return cons(kt, kt)
        elif (al_eq(cop, sym("tst-bm")) and
            (nth(1, ci) < 31) and
            al_equal(nth(2, ci), 0) and
            al_equal(nth(3, ci), 2)):
            r = nth(1, ci)
            z_kt0 = xa_be_a64_peep_kt_set(r, xa_be_a64_peep_al_get(r, head(kt)), 0, kt)
            ohit = (None if (and_m is None) else xa_be_a64_peep_al_get(r, and_m))
            z_kt = (
                (
                    lambda ra:
                        (
                            lambda rb:
                                (
                                    lambda kt1:
                                        xa_be_a64_peep_kt_set(rb, xa_be_a64_peep_al_get(rb, head(kt1)), 0, kt1)
                                )(xa_be_a64_peep_kt_set(ra, xa_be_a64_peep_al_get(ra, head(z_kt0)), 0, z_kt0))
                        )(nth(2, ohit))
                )(nth(0, ohit))
                if (pairp(ohit) and al_eq(nth(1, ohit), sym("orr-r")))
                else z_kt0
            )
            if (al_equal(cc, "eq") or al_equal(cc, "e")):
                return cons(z_kt, kt)
            elif al_equal(cc, "ne"):
                return cons(kt, z_kt)
            else:
                return cons(kt, kt)
        else:
            return cons(kt, kt)

# Update `kt` after an `and-bm`/`and-bm0` instruction (propagating tag-extract constants, cleared low-3-bit tag0, or preserved low tags).
# local
def xa_be_a64_peep_kt_and_bm(op, d, rn, immr, imms, kt):
    rt = (xa_be_a64_peep_al_get(rn, tail(kt)) if ((rn < 31) and (not (tail(kt) is None))) else None)
    if (al_eq(op, sym("and-bm")) and al_num_eq(immr, 0) and al_num_eq(imms, 2) and (not (rt is None))):
        return xa_be_a64_peep_kt_set(d, rt, rt, kt)
    elif (al_eq(op, sym("and-bm")) and
        (immr >= 1) and
        (immr <= 61) and
        al_num_eq(imms, al_wrap((immr - 1)))):
        return xa_be_a64_peep_kt_set(d, None, 0, kt)
    elif (al_eq(op, sym("and-bm")) and al_num_eq(immr, 0) and (imms >= 2) and (not (rt is None))):
        return xa_be_a64_peep_kt_set(d, None, rt, kt)
    else:
        return xa_be_a64_peep_kt_kill(d, kt)

# Single-pass O(n) forward AArch64 peephole optimizer with forward-edge state intersection (`edge-m`),
# branch-sensitive `const-m`/`tag-m` propagation, static branch folding, compare-branch jump threading,
# signed range-check fusion, `[x28+224]` clear tracking, and `fpd-env` x29-derived alias tracking.
# `cfg` is `(vec ref-m flag-m ret1-m back-m sv-m x16-ok-p [cmpbr-m])`.
def xa_be_a64_peep_run_r6(xs, cfg, safe_slot_min, fpd_env, fpd, copy_m, and_m, slot_m0, qslot_m0, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc):
    if (xs is None):
        return reverse(acc)
    elif ((acc is None) and al_num_eq(al_len(cfg), 6)):
        return xa_be_a64_peep_run_r6(xs, xa_be_a64_peep_cfg_upgrade(xs, cfg), safe_slot_min, fpd_env, fpd, copy_m, and_m, slot_m0, qslot_m0, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
    else:
        ins0 = head(xs)
        ins = (ins0 if (copy_m is None) else xa_be_a64_peep_copy_prop_fpd(ins0, copy_m, fpd))
        r1 = tail(xs)
        op = head(ins)
        fpd_hit = (xa_be_a64_peep_fpd_store_hit_p(ins, fpd) if (not al_num_eq(fpd, 0)) else None)
        slot_m = (None if al_truthy(fpd_hit) else slot_m0)
        qslot_m = (None if al_truthy(fpd_hit) else qslot_m0)
        fpd1 = (0 if (fpd_env is None) else xa_be_a64_peep_fpd_step(ins, fpd, fpd_env, safe_slot_min))
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            lbl = head(tail(ins))
            ref_m = cfg[0]
            back_m = cfg[3]
            fall_p = (
                al_bool((acc is None)) or
                al_bool((not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) or al_equal(__xar_k, sym("br")) else None))(head(head(acc))))))
            )
            acc1 = xa_be_a64_peep_trim_acc_lbl(acc, lbl)
            if (al_truthy(xa_be_a64_peep_local_lbl_p(lbl)) and (not (lbl in ref_m))):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc1)
            elif (al_truthy(xa_be_a64_peep_local_lbl_p(lbl)) and (not (lbl in back_m)) and (lbl in edge_m)):
                ec = edge_m.get(lbl)
                cm_in = (xa_be_a64_peep_al_isect(copy_m, nth(0, ec), None) if al_truthy(fall_p) else nth(0, ec))
                am_in = (xa_be_a64_peep_al_isect(and_m, nth(1, ec), None) if al_truthy(fall_p) else nth(1, ec))
                sm_in = (xa_be_a64_peep_al_isect(slot_m, nth(2, ec), None) if al_truthy(fall_p) else nth(2, ec))
                em_in = (xa_be_a64_peep_al_isect(ext_m, nth(3, ec), None) if al_truthy(fall_p) else nth(3, ec))
                kc_in = (xa_be_a64_peep_const_isect(head(kt), nth(4, ec), None) if al_truthy(fall_p) else nth(4, ec))
                kt_in = (xa_be_a64_peep_al_isect(tail(kt), nth(5, ec), None) if al_truthy(fall_p) else nth(5, ec))
                cs_in = ((cmp_sig if al_equal(cmp_sig, nth(6, ec)) else None) if al_truthy(fall_p) else nth(6, ec))
                mv_in = ((nth(7, ec) if al_truthy(mvclr_p) else None) if al_truthy(fall_p) else nth(7, ec))
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm_in, am_in, sm_in, None, em_in, cons(kc_in, kt_in), cs_in, mv_in, edge_m, cons(ins, acc1))
            else:
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, edge_m, cons(ins, acc1))
        elif al_equal(__xar_case_k, sym("mov-rr")):
            d = head(tail(ins))
            s = nth(2, ins)
            fmo = (
                (
                    lambda f0:
                        (f0 if (not (f0 is None)) else xa_be_a64_peep_fold_mov_mem(d, s, head(r1), tail(r1)))
                )(xa_be_a64_peep_fold_mov_op(d, s, head(r1)))
                if ((d < 31) and (s < 31) and (not al_num_eq(d, 29)) and (not al_num_eq(d, s)) and pairp(r1))
                else None
            )
            fmc = (
                xa_be_a64_peep_fold_mov_cmp_br(d, s, r1, cfg[2])
                if ((fmo is None) and (d < 31) and (s < 31) and (not al_num_eq(d, 29)) and (not al_num_eq(d, s)))
                else None
            )
            if al_equal(d, s):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif (not (fmo is None)):
                return xa_be_a64_peep_run_r6(cons(fmo, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif (not (fmc is None)):
                return xa_be_a64_peep_run_r6(fmc, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif ((d < 31) and
                (not al_num_eq(d, 29)) and
                pairp(r1) and
                al_truthy(xa_be_a64_peep_kills_gpr_p(head(r1), d))):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif ((d < 31) and
                (s < 31) and
                (not (copy_m is None)) and
                al_truthy((
                    lambda c1, c2:
                        (
                            (al_bool((not (c1 is None))) and al_bool(al_num_eq(c1, s))) or
                            (al_bool((not (c2 is None))) and al_bool(al_num_eq(c2, d)))
                        )
                )(xa_be_a64_peep_al_get(d, copy_m), xa_be_a64_peep_al_get(s, copy_m)))):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif ((d < 31) and (s < 31)):
                cm1 = cons(cons(d, s), (None if (copy_m is None) else xa_be_a64_peep_al_del_copy(d, copy_m, None)))
                am1 = (None if (and_m is None) else xa_be_a64_peep_al_del_and(d, and_m, None))
                fp_ref = al_bool(al_num_eq(s, 29))
                sm1 = (None if al_truthy(fp_ref) else (None if (slot_m is None) else xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)))
                qsm1 = (None if al_truthy(fp_ref) else qslot_m)
                sext = (None if (ext_m is None) else xa_be_a64_peep_al_get(s, ext_m))
                em0 = (None if (ext_m is None) else xa_be_a64_peep_al_del_ext(d, ext_m, None))
                em1 = (em0 if (sext is None) else cons(cons(d, sext), em0))
                sc = (None if (head(kt) is None) else xa_be_a64_peep_al_get(s, head(kt)))
                st = (None if (tail(kt) is None) else xa_be_a64_peep_al_get(s, tail(kt)))
                kt1 = xa_be_a64_peep_kt_set(d, sc, st, kt)
                cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
            else:
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, edge_m, cons(ins, acc))
        elif al_equal(__xar_case_k, sym("b")):
            tgt = head(tail(ins))
            back_m = cfg[3]
            th = xa_be_a64_peep_thread_cmpbr(tgt, kt, cfg[6], cfg[1])
            if (not (th is None)):
                return xa_be_a64_peep_run_r6(cons([sym("b"), th], r1), xa_be_a64_peep_cfg_retarget(cfg, tgt, th), safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif al_truthy(xa_be_a64_peep_leading_lbl_p(r1, tgt)):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif (pairp(acc) and
                al_truthy((
                    lambda op0:
                        (
                            xa_be_a64_peep_leading_lbl_p(r1, xa_be_a64_peep_br_tgt(head(acc)))
                            if (al_eq(op0, sym("bcond")) or
                                al_eq(op0, sym("cbz")) or
                                al_eq(op0, sym("cbnz")) or
                                al_eq(op0, sym("tbz")) or
                                al_eq(op0, sym("tbnz")))
                            else None
                        )
                )(head(head(acc))))):
                inv = xa_be_a64_peep_invert_br(head(acc), tgt)
                em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, kt, cmp_sig, mvclr_p, back_m, edge_m)
                if (not (inv is None)):
                    return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, em1, cons(inv, tail(acc)))
                else:
                    return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, em1, cons(ins, acc))
            else:
                em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, kt, cmp_sig, mvclr_p, back_m, edge_m)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, em1, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6_g2(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)

# Dispatch group 2 of `xa-be-a64-peep-run-r6` covering the `bcond cbz cbnz tbz tbnz` arm, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g3`.
# local
def xa_be_a64_peep_run_r6_g2(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        tgt = xa_be_a64_peep_br_tgt(ins)
        ref_m = cfg[0]
        flag_m = cfg[1]
        r1s = xa_be_a64_peep_skip_unref_lbls(r1, ref_m)
        back_m = cfg[3]
        select_ex = xa_be_a64_peep_fold_select_ex(ins, r1, tgt, ref_m, back_m, flag_m, cfg[5])
        tbr = (
            xa_be_a64_peep_fold_tbnz63_range(ins, r1, ref_m, flag_m, copy_m)
            if (select_ex is None)
            else None
        )
        ccmp = (
            xa_be_a64_peep_fold_ccmp(ins, r1, flag_m, copy_m)
            if ((select_ex is None) and (tbr is None) and al_eq(op, sym("bcond")))
            else None
        )
        td = (
            xa_be_a64_peep_fold_tail_diamond(ins, r1, tgt, ref_m, back_m)
            if ((select_ex is None) and (tbr is None) and (ccmp is None))
            else None
        )
        stat = ((
            lambda cv:
                (sym("unk") if (cv is None) else ((True if al_eq(op, sym("cbz")) else sym("f")) if al_equal(cv, 0) else (sym("f") if al_eq(op, sym("cbz")) else True)))
        )((None if (head(kt) is None) else xa_be_a64_peep_al_get(nth(1, ins), head(kt)))) if (al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) else ((
            lambda r:
                (
                    lambda bit:
                        (
                            lambda cv:
                                (
                                    lambda tv:
                                        ((
                                            lambda set_p:
                                                ((True if al_truthy(set_p) else sym("f")) if al_eq(op, sym("tbnz")) else (sym("f") if al_truthy(set_p) else True))
                                        )((
                                                al_bool((cv < 0))
                                                if al_num_eq(bit, 63)
                                                else al_bool((not al_num_eq((cv & al_wrap((1 << (bit & 63)))), 0)))
                                            )) if (numberp(cv) and ((bit <= 59) or al_num_eq(bit, 63))) else ((
                                            lambda set_p:
                                                ((True if al_truthy(set_p) else sym("f")) if al_eq(op, sym("tbnz")) else (sym("f") if al_truthy(set_p) else True))
                                        )(al_bool((not al_num_eq((tv & al_wrap((1 << (bit & 63)))), 0)))) if (not (tv is None)) else sym("unk")))
                                )((xa_be_a64_peep_al_get(r, tail(kt)) if ((bit <= 2) and (not (tail(kt) is None))) else None))
                        )((None if (head(kt) is None) else xa_be_a64_peep_al_get(r, head(kt))))
                )(nth(2, ins))
        )(nth(1, ins)) if (al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) else ((
            lambda ci:
                (
                    lambda r:
                        (
                            lambda imm:
                                (
                                    lambda cc:
                                        (
                                            lambda cv:
                                                (
                                                    lambda tv:
                                                        (xa_be_a64_peep_eval_cmp_cc(cc, cv, imm) if numberp(cv) else (sym("f") if (al_eq(cv, sym("nz")) and al_num_eq(imm, 0) and (al_equal(cc, "eq") or al_equal(cc, "e"))) else (True if (al_eq(cv, sym("nz")) and al_num_eq(imm, 0) and al_equal(cc, "ne")) else (sym("f") if ((not (tv is None)) and
                                                            (not al_num_eq((imm & 7), tv)) and
                                                            (al_equal(cc, "eq") or al_equal(cc, "e"))) else (True if ((not (tv is None)) and (not al_num_eq((imm & 7), tv)) and al_equal(cc, "ne")) else sym("unk"))))))
                                                )((None if (tail(kt) is None) else xa_be_a64_peep_al_get(r, tail(kt))))
                                        )((None if (head(kt) is None) else xa_be_a64_peep_al_get(r, head(kt))))
                                )(nth(1, ins))
                        )(nth(2, ci))
                )(nth(1, ci))
        )(nth(0, cmp_sig)) if (al_eq(op, sym("bcond")) and
            (not (cmp_sig is None)) and
            al_eq(head(nth(0, cmp_sig)), sym("cmp-i"))) else sym("unk"))))
        if al_eq(stat, sym("f")):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif al_eq(stat, True):
            return xa_be_a64_peep_run_r6(cons([sym("b"), tgt], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (select_ex is None)):
            return xa_be_a64_peep_run_r6(xa_append_fast(head(select_ex), tail(select_ex)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (tbr is None)):
            return xa_be_a64_peep_run_r6(tbr, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (ccmp is None)):
            return xa_be_a64_peep_run_r6(ccmp, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, None, mvclr_p, edge_m, acc)
        elif (not (td is None)):
            return xa_be_a64_peep_run_r6(td, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif al_truthy(xa_be_a64_peep_leading_lbl_p(r1, tgt)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (pairp(r1s) and
            al_eq(head(head(r1s)), sym("b")) and
            al_truthy(xa_be_a64_peep_leading_lbl_p(tail(r1s), tgt))):
            tgt2 = nth(1, head(r1s))
            inv = xa_be_a64_peep_invert_br(ins, tgt2)
            if (not (inv is None)):
                if al_truthy(xa_be_a64_peep_leading_lbl_p(tail(r1s), tgt2)):
                    return xa_be_a64_peep_run_r6(tail(r1s), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                else:
                    return xa_be_a64_peep_run_r6(cons(inv, tail(r1s)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, kt, cmp_sig, mvclr_p, back_m, edge_m)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, em1, cons(ins, acc))
        else:
            ref_pr = ((
                lambda r:
                    cons(
                        xa_be_a64_peep_kt_set(r, 0, 0, kt),
                        (
                            xa_be_a64_peep_kt_set(r, sym("nz"), xa_be_a64_peep_al_get(r, tail(kt)), kt)
                            if (xa_be_a64_peep_al_get(r, head(kt)) is None)
                            else kt
                        )
                    )
            )(nth(1, ins)) if al_eq(op, sym("cbz")) else ((
                lambda r:
                    cons(
                        (
                            xa_be_a64_peep_kt_set(r, sym("nz"), xa_be_a64_peep_al_get(r, tail(kt)), kt)
                            if (xa_be_a64_peep_al_get(r, head(kt)) is None)
                            else kt
                        ),
                        xa_be_a64_peep_kt_set(r, 0, 0, kt)
                    )
            )(nth(1, ins)) if al_eq(op, sym("cbnz")) else (xa_be_a64_peep_refine_bcond(nth(1, ins), cmp_sig, and_m, kt) if al_eq(op, sym("bcond")) else cons(kt, kt))))
            em1 = xa_be_a64_peep_record_edge(tgt, copy_m, and_m, slot_m, ext_m, head(ref_pr), cmp_sig, mvclr_p, back_m, edge_m)
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, tail(ref_pr), cmp_sig, mvclr_p, em1, cons(ins, acc))
    else:
        return xa_be_a64_peep_run_r6_g3(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)

# Dispatch group 3 of `xa-be-a64-peep-run-r6` covering the `cmp-i` through `cmp-r tst-r cmp-r-lsl cmp-r-lsr cmp-r...` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g4`.
# local
def xa_be_a64_peep_run_r6_g3(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("cmp-i")):
        r = head(tail(ins))
        imm = nth(2, ins)
        flag_m = cfg[1]
        next_bcond = (pairp(r1) and al_eq(head(head(r1)), sym("bcond")))
        st_br = (
            (
                lambda cv, tv:
                    (
                        (
                            lambda cc1:
                                (
                                    lambda raw:
                                        (sym("f") if (al_eq(raw, sym("f")) and al_truthy(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16))) else (True if (al_eq(raw, True) and
                                            al_truthy((
                                                lambda btgt:
                                                    (al_bool((not al_truthy(xa_be_a64_peep_local_lbl_p(btgt)))) or al_bool((btgt in flag_m)))
                                            )(nth(2, head(r1))))) else sym("unk")))
                                )((xa_be_a64_peep_eval_cmp_cc(cc1, cv, imm) if numberp(cv) else (sym("f") if (al_eq(cv, sym("nz")) and al_num_eq(imm, 0) and (al_equal(cc1, "eq") or al_equal(cc1, "e"))) else (True if (al_eq(cv, sym("nz")) and al_num_eq(imm, 0) and al_equal(cc1, "ne")) else (sym("f") if ((not (tv is None)) and
                                        (not al_num_eq((imm & 7), tv)) and
                                        (al_equal(cc1, "eq") or al_equal(cc1, "e"))) else (True if ((not (tv is None)) and (not al_num_eq((imm & 7), tv)) and al_equal(cc1, "ne")) else sym("unk")))))))
                        )(nth(1, head(r1)))
                        if ((not (cv is None)) or (not (tv is None)))
                        else sym("unk")
                    )
            )((None if (head(kt) is None) else xa_be_a64_peep_al_get(r, head(kt))), (None if (tail(kt) is None) else xa_be_a64_peep_al_get(r, tail(kt))))
            if (al_truthy(next_bcond) and (r < 31) and ((not (head(kt) is None)) or (not (tail(kt) is None))))
            else sym("unk")
        )
        rng = (
            xa_be_a64_peep_fold_range_cm(r, imm, r1, cfg[0], flag_m, cfg[5], copy_m)
            if (al_truthy(next_bcond) and al_eq(st_br, sym("unk")))
            else None
        )
        c1b = (
            xa_be_a64_peep_fold_cmp_1bit(r, imm, r1, flag_m, cfg[5], copy_m)
            if (al_truthy(next_bcond) and al_eq(st_br, sym("unk")) and (rng is None))
            else None
        )
        if al_eq(st_br, sym("f")):
            return xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif al_eq(st_br, True):
            return xa_be_a64_peep_run_r6(cons([sym("b"), nth(2, head(r1))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (rng is None)):
            return xa_be_a64_peep_run_r6(rng, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (c1b is None)):
            return xa_be_a64_peep_run_r6(c1b, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_equal(imm, 0) and
            (r < 29) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("cset")) and
            (nth(1, head(r1)) < 29) and
            (al_equal(nth(2, head(r1)), "ne") or
                al_equal(nth(2, head(r1)), "eq") or
                al_equal(nth(2, head(r1)), "e")) and
            al_equal(xa_be_a64_peep_reg_ext(r, ext_m), cons(sym("zext"), 0)) and
            al_truthy(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16))):
            cd = nth(1, head(r1))
            ccc = nth(2, head(r1))
            rw = (
                (tail(r1) if al_num_eq(cd, r) else cons([sym("mov-rr"), cd, r], tail(r1)))
                if al_equal(ccc, "ne")
                else cons([sym("eor-bm"), cd, r, 0, 0], tail(r1))
            )
            return xa_be_a64_peep_run_r6(rw, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_equal(imm, 0) and
            (r < 31) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("bcond")) and
            al_truthy((
                lambda cc1:
                    (
                        al_equal(cc1, "eq") or
                        (
                            al_equal(cc1, "e") or
                            (
                                al_equal(cc1, "ne") or
                                (
                                    al_equal(cc1, "lt") or
                                    (
                                        al_equal(cc1, "l") or
                                        (
                                            al_equal(cc1, "ge") or
                                            (
                                                al_equal(cc1, "ls") or
                                                (
                                                    al_equal(cc1, "be") or
                                                    (
                                                        al_equal(cc1, "hi") or
                                                        (
                                                            al_equal(cc1, "a") or
                                                            (
                                                                al_equal(cc1, "cc") or
                                                                (
                                                                    al_equal(cc1, "lo") or
                                                                    (al_equal(cc1, "b") or (al_equal(cc1, "cs") or (al_equal(cc1, "hs") or al_equal(cc1, "ae"))))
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
            )(nth(1, head(r1))))):
            cc1 = nth(1, head(r1))
            tgt1 = nth(2, head(r1))
            if (al_equal(cc1, "cc") or al_equal(cc1, "lo") or al_equal(cc1, "b")):
                if al_truthy(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16)):
                    return xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                else:
                    return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, [ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
            elif (al_equal(cc1, "cs") or al_equal(cc1, "hs") or al_equal(cc1, "ae")):
                if ((not al_truthy(xa_be_a64_peep_local_lbl_p(tgt1))) or (tgt1 in flag_m)):
                    return xa_be_a64_peep_run_r6(cons([sym("b"), tgt1], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                else:
                    return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, [ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
            elif al_truthy(xa_be_a64_peep_flags_dead_both_p(tail(r1), tgt1, flag_m)):
                br1 = ([sym("cbz"), r, tgt1] if (al_equal(cc1, "eq") or al_equal(cc1, "e") or al_equal(cc1, "ls") or al_equal(cc1, "be")) else ([sym("cbnz"), r, tgt1] if (al_equal(cc1, "ne") or al_equal(cc1, "hi") or al_equal(cc1, "a")) else ([sym("tbnz"), r, 63, tgt1] if (al_equal(cc1, "lt") or al_equal(cc1, "l")) else [sym("tbz"), r, 63, tgt1])))
                return xa_be_a64_peep_run_r6(cons(br1, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, [ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
        elif ((not (cmp_sig is None)) and al_equal(nth(0, cmp_sig), ins)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, [ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("tst-bm")):
        r = head(tail(ins))
        flag_m = cfg[1]
        tag_st = (
            (
                lambda tv:
                    (
                        sym("unk")
                        if (tv is None)
                        else (
                            lambda taken:
                                (
                                    lambda btgt:
                                        (True if (al_truthy(taken) and ((not al_truthy(xa_be_a64_peep_local_lbl_p(btgt))) or (btgt in flag_m))) else (sym("f") if ((not al_truthy(taken)) and al_truthy(xa_be_a64_peep_flags_dead_next_p(tail(r1), flag_m, 16))) else sym("unk")))
                                )(nth(2, head(r1)))
                        )((
                                al_bool((not al_num_eq(tv, 0)))
                                if al_equal(nth(1, head(r1)), "ne")
                                else al_bool(al_num_eq(tv, 0))
                            ))
                    )
            )(xa_be_a64_peep_al_get(r, tail(kt)))
            if (al_equal(nth(2, ins), 0) and
                al_equal(nth(3, ins), 2) and
                (r < 31) and
                (not (tail(kt) is None)) and
                pairp(r1) and
                al_eq(head(head(r1)), sym("bcond")) and
                (al_equal(nth(1, head(r1)), "eq") or
                    al_equal(nth(1, head(r1)), "e") or
                    al_equal(nth(1, head(r1)), "ne")))
            else sym("unk")
        )
        if al_eq(tag_st, sym("f")):
            return xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif al_eq(tag_st, True):
            return xa_be_a64_peep_run_r6(cons([sym("b"), nth(2, head(r1))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_equal(nth(3, ins), 0) and
            (r < 31) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("bcond")) and
            (al_equal(nth(1, head(r1)), "eq") or al_equal(nth(1, head(r1)), "ne")) and
            al_truthy(xa_be_a64_peep_flags_dead_both_p(tail(r1), nth(2, head(r1)), flag_m))):
            tb = [
                (sym("tbz") if al_equal(nth(1, head(r1)), "eq") else sym("tbnz")),
                r,
                (al_wrap((64 - nth(2, ins))) & 63),
                nth(2, head(r1))
            ]
            return xa_be_a64_peep_run_r6(cons(tb, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif ((not (cmp_sig is None)) and al_equal(nth(0, cmp_sig), ins)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, [ins, r, -1], mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("tst-bm0")):
        if ((not (cmp_sig is None)) and al_equal(nth(0, cmp_sig), ins)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, [ins, nth(1, ins), -1], mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        if ((not (cmp_sig is None)) and al_equal(nth(0, cmp_sig), ins)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, [ins, nth(1, ins), nth(2, ins)], mvclr_p, edge_m, cons(ins, acc))
    else:
        return xa_be_a64_peep_run_r6_g4(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)

# Dispatch group 4 of `xa-be-a64-peep-run-r6` covering the `add-i sub-i` through `ubfm sbfm` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g5`.
# local
def xa_be_a64_peep_run_r6_g4(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")):
        retgt = xa_be_a64_peep_try_retarget(ins, r1)
        if (al_equal(nth(1, ins), nth(2, ins)) and al_equal(nth(3, ins), 0)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            aa = (xa_be_a64_peep_fold_add_add(ins, head(r1)) if pairp(r1) else None)
            if al_eq(aa, sym("nop")):
                return xa_be_a64_peep_run_r6(tail(r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif (not (aa is None)):
                return xa_be_a64_peep_run_r6(cons(aa, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                folded = (xa_be_a64_peep_fold_add_load(ins, head(r1)) if pairp(r1) else None)
                if (not (folded is None)):
                    return xa_be_a64_peep_run_r6(cons(folded, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                else:
                    d = nth(1, ins)
                    rn = nth(2, ins)
                    imm = nth(3, ins)
                    sig = (
                        [rn, op, imm]
                        if ((d < 31) and (rn < 31) and (not al_num_eq(d, rn)) and (not al_num_eq(rn, 29)))
                        else None
                    )
                    cur = (None if ((sig is None) or (and_m is None)) else xa_be_a64_peep_al_get(d, and_m))
                    if ((not (sig is None)) and al_equal(cur, sig)):
                        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                    else:
                        cm1 = (
                            xa_be_a64_peep_al_del_copy(d, copy_m, None)
                            if ((d < 31) and (not (copy_m is None)))
                            else copy_m
                        )
                        am0 = (xa_be_a64_peep_al_del_and(d, and_m, None) if ((d < 31) and (not (and_m is None))) else and_m)
                        am1 = (am0 if (sig is None) else cons(cons(d, sig), am0))
                        em1 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
                        fp_ref = al_equal(rn, 29)
                        sm1 = (None if al_truthy(fp_ref) else (xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) if ((d < 31) and (not (slot_m is None))) else slot_m))
                        qsm1 = (None if al_truthy(fp_ref) else qslot_m)
                        kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7])
                        cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
                        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        d = nth(1, ins)
        rn = nth(2, ins)
        immr = nth(3, ins)
        imms = nth(4, ins)
        is_lsl = (
            al_eq(op, sym("ubfm")) and
            (al_bool((immr >= 1)) and al_bool(al_num_eq(imms, al_wrap((immr - 1)))))
        )
        lsl_k = (al_wrap((64 - immr)) if al_truthy(is_lsl) else 0)
        retgt = xa_be_a64_peep_try_retarget(ins, r1)
        sh_alu = (
            xa_be_a64_peep_fold_shift_alu_ex(ins, head(r1), tail(r1))
            if ((retgt is None) and pairp(r1))
            else None
        )
        if (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_num_eq(immr, 0) and
            (d < 31) and
            (rn < 31) and
            (not (ext_m is None)) and
            al_truthy(xa_be_a64_peep_ext_redundant_p(xa_be_a64_peep_al_get(rn, ext_m), al_eq(op, sym("sbfm")), imms))):
            if al_num_eq(d, rn):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                return xa_be_a64_peep_run_r6(cons([sym("mov-rr"), d, rn], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_truthy(is_lsl) and
            (d < 31) and
            (rn < 31) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("and-bm")) and
            (nth(1, head(r1)) < 31) and
            al_equal(nth(2, head(r1)), d) and
            (nth(3, head(r1)) >= 1) and
            al_num_eq(nth(4, head(r1)), al_wrap((nth(3, head(r1)) - 1))) and
            (al_wrap((64 - nth(3, head(r1)))) <= lsl_k)):
            d2 = nth(1, head(r1))
            return xa_be_a64_peep_run_r6((cons(ins, tail(r1)) if al_equal(d2, d) else cons(ins, cons([sym("mov-rr"), d2, d], tail(r1)))), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_truthy(is_lsl) and
            (d < 31) and
            (rn < 31) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("and-bm")) and
            al_equal(nth(1, head(r1)), d) and
            al_equal(nth(2, head(r1)), d) and
            al_truthy((
                lambda ir1:
                    (
                        lambda lo:
                            (lambda hi: (al_bool((lo <= lsl_k)) and al_bool((hi < 63))))(al_wrap((lo + nth(4, head(r1)))))
                    )((0 if al_num_eq(ir1, 0) else al_wrap((64 - ir1))))
            )(nth(3, head(r1))))):
            ir1 = nth(3, head(r1))
            lo = (0 if al_num_eq(ir1, 0) else al_wrap((64 - ir1)))
            hi = al_wrap((lo + nth(4, head(r1))))
            repl = ([sym("movz"), d, 0, 0] if (hi < lsl_k) else [sym("ubfm"), d, rn, immr, al_wrap((hi - lsl_k))])
            return xa_be_a64_peep_run_r6(cons(repl, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_truthy(is_lsl) and
            (d < 31) and
            (rn < 31) and
            pairp(r1) and
            (al_eq(head(head(r1)), sym("sbfm")) or al_eq(head(head(r1)), sym("ubfm"))) and
            al_equal(nth(1, head(r1)), d) and
            al_equal(nth(2, head(r1)), d) and
            (nth(3, head(r1)) >= lsl_k) and
            al_equal(nth(4, head(r1)), 63)):
            return xa_be_a64_peep_run_r6(cons([head(head(r1)), d, rn, al_wrap((nth(3, head(r1)) - lsl_k)), al_wrap((63 - lsl_k))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_eq(op, sym("sbfm")) and
            al_num_eq(imms, 63) and
            (d < 31) and
            (rn < 31) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("sbfm")) and
            al_equal(nth(1, head(r1)), d) and
            al_equal(nth(2, head(r1)), d) and
            al_equal(nth(3, head(r1)), 0) and
            (al_wrap((immr + nth(4, head(r1)))) <= 63)):
            return xa_be_a64_peep_run_r6(cons([sym("sbfm"), d, rn, immr, al_wrap((immr + nth(4, head(r1))))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif ((al_eq(op, sym("ubfm")) or al_eq(op, sym("sbfm"))) and
            al_num_eq(imms, 63) and
            (d < 31) and
            (rn < 31) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("and-bm")) and
            al_equal(nth(1, head(r1)), d) and
            al_equal(nth(2, head(r1)), d) and
            al_equal(nth(3, head(r1)), 0) and
            (al_wrap((immr + nth(4, head(r1)))) <= 63)):
            return xa_be_a64_peep_run_r6(cons([sym("ubfm"), d, rn, immr, al_wrap((immr + nth(4, head(r1))))], tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (sh_alu is None)):
            return xa_be_a64_peep_run_r6(cons(sh_alu, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            cm1 = (
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
                if ((d < 31) and (not (copy_m is None)))
                else copy_m
            )
            am1 = (xa_be_a64_peep_al_del_and(d, and_m, None) if ((d < 31) and (not (and_m is None))) else and_m)
            sm1 = (
                xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
                if ((d < 31) and (not (slot_m is None)))
                else slot_m
            )
            em0 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
            em1 = (
                cons(
                    cons(d, cons((sym("sext") if al_eq(op, sym("sbfm")) else sym("zext")), al_wrap((imms - immr)))),
                    em0
                )
                if ((d < 31) and (imms >= immr))
                else em0
            )
            kt1 = (
                xa_be_a64_peep_kt_set(d, None, 0, kt)
                if (al_truthy(is_lsl) and (lsl_k >= 3))
                else xa_be_a64_peep_kt_kill(d, kt)
            )
            cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    else:
        return xa_be_a64_peep_run_r6_g5(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)

# Dispatch group 5 of `xa-be-a64-peep-run-r6` covering the `and-bm and-bm0` through `cmp-sp cmp-r-asr63 ccmp-i fcmp-d fcmp-s` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g6`.
# local
def xa_be_a64_peep_run_r6_g5(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")):
        d = nth(1, ins)
        rn = nth(2, ins)
        immr = nth(3, ins)
        imms = nth(4, ins)
        retgt = xa_be_a64_peep_try_retarget(ins, r1)
        if (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_eq(op, sym("and-bm")) and
            al_num_eq(immr, 0) and
            (d < 31) and
            (rn < 31) and
            (not (ext_m is None)) and
            al_truthy(xa_be_a64_peep_ext_redundant_p(xa_be_a64_peep_al_get(rn, ext_m), None, imms))):
            if al_num_eq(d, rn):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                return xa_be_a64_peep_run_r6(cons([sym("mov-rr"), d, rn], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (al_eq(op, sym("and-bm")) and
            al_num_eq(immr, 61) and
            al_num_eq(imms, 60) and
            (d < 31) and
            (rn < 31) and
            al_equal(xa_be_a64_peep_reg_tag(rn, kt), 0)):
            if al_num_eq(d, rn):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                return xa_be_a64_peep_run_r6(cons([sym("mov-rr"), d, rn], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif ((d < 31) and (rn < 31)):
            sig = [rn, op, immr, imms]
            cur = (None if (and_m is None) else xa_be_a64_peep_al_get(d, and_m))
            if al_equal(cur, sig):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                cm1 = (None if (copy_m is None) else xa_be_a64_peep_al_del_copy(d, copy_m, None))
                am0 = (None if (and_m is None) else xa_be_a64_peep_al_del_and(d, and_m, None))
                am1 = (am0 if al_num_eq(d, rn) else cons(cons(d, sig), am0))
                sm1 = (None if (slot_m is None) else xa_be_a64_peep_al_del_slot_reg(d, slot_m, None))
                em0 = (None if (ext_m is None) else xa_be_a64_peep_al_del_ext(d, ext_m, None))
                em1 = (
                    cons(cons(d, cons(sym("zext"), imms)), em0)
                    if (al_eq(op, sym("and-bm")) and al_num_eq(immr, 0))
                    else em0
                )
                kt1 = xa_be_a64_peep_kt_and_bm(op, d, rn, immr, imms, kt)
                cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
        elif (d < 31):
            cm1 = (None if (copy_m is None) else xa_be_a64_peep_al_del_copy(d, copy_m, None))
            am1 = (None if (and_m is None) else xa_be_a64_peep_al_del_and(d, and_m, None))
            sm1 = (None if (slot_m is None) else xa_be_a64_peep_al_del_slot_reg(d, slot_m, None))
            em0 = (None if (ext_m is None) else xa_be_a64_peep_al_del_ext(d, ext_m, None))
            em1 = (
                cons(cons(d, cons(sym("zext"), imms)), em0)
                if (al_eq(op, sym("and-bm")) and al_num_eq(immr, 0))
                else em0
            )
            kt1 = xa_be_a64_peep_kt_and_bm(op, d, rn, immr, imms, kt)
            cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("mul")):
        retgt = xa_be_a64_peep_try_retarget(ins, r1)
        ma = (
            xa_be_a64_peep_fold_mul_add_ex(ins, head(r1), tail(r1))
            if ((retgt is None) and pairp(r1))
            else None
        )
        if (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (ma is None)):
            return xa_be_a64_peep_run_r6(cons(ma, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            d = nth(1, ins)
            cm1 = (
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
                if ((d < 31) and (not (copy_m is None)))
                else copy_m
            )
            am1 = (xa_be_a64_peep_al_del_and(d, and_m, None) if ((d < 31) and (not (and_m is None))) else and_m)
            sm1 = (
                xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
                if ((d < 31) and (not (slot_m is None)))
                else slot_m
            )
            em1 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
            kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7])
            cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("ldur-x")):
        retgt = xa_be_a64_peep_try_retarget(ins, r1)
        if (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            rt = nth(1, ins)
            rn = nth(2, ins)
            off = nth(3, ins)
            if (al_equal(rn, 29) and (rt < 31) and (off < 0) and (off >= safe_slot_min)):
                cached = (None if (slot_m is None) else xa_be_a64_peep_al_get(off, slot_m))
                if ((not (cached is None)) and al_num_eq(cached, rt)):
                    return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                elif (not (cached is None)):
                    return xa_be_a64_peep_run_r6(cons([sym("mov-rr"), rt, cached], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
                else:
                    cm1 = (None if (copy_m is None) else xa_be_a64_peep_al_del_copy(rt, copy_m, None))
                    am1 = (None if (and_m is None) else xa_be_a64_peep_al_del_and(rt, and_m, None))
                    sm0 = (
                        None
                        if (slot_m is None)
                        else xa_be_a64_peep_al_del_slot_reg(rt, xa_be_a64_peep_al_del_slot_off(off, slot_m, None), None)
                    )
                    sm1 = (sm0 if al_num_eq(rt, 29) else cons(cons(off, rt), sm0))
                    em1 = (None if (ext_m is None) else xa_be_a64_peep_al_del_ext(rt, ext_m, None))
                    kt1 = xa_be_a64_peep_kt_kill(rt, kt)
                    cs1 = xa_be_a64_peep_csig_kill(rt, cmp_sig)
                    return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
            else:
                cm1 = (
                    xa_be_a64_peep_al_del_copy(rt, copy_m, None)
                    if ((rt < 31) and (not (copy_m is None)))
                    else copy_m
                )
                am1 = (xa_be_a64_peep_al_del_and(rt, and_m, None) if ((rt < 31) and (not (and_m is None))) else and_m)
                sm1 = (
                    xa_be_a64_peep_al_del_slot_reg(rt, slot_m, None)
                    if ((rt < 31) and (not (slot_m is None)))
                    else slot_m
                )
                em1 = (xa_be_a64_peep_al_del_ext(rt, ext_m, None) if ((rt < 31) and (not (ext_m is None))) else ext_m)
                kt1 = xa_be_a64_peep_kt_kill(rt, kt)
                cs1 = xa_be_a64_peep_csig_kill(rt, cmp_sig)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("stur-x")):
        rt = nth(1, ins)
        rn = nth(2, ins)
        off = nth(3, ins)
        if (not al_equal(rn, 29)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        elif ((off < 0) and (off >= safe_slot_min)):
            cached = (None if (slot_m is None) else xa_be_a64_peep_al_get(off, slot_m))
            if ((rt < 31) and (not (cached is None)) and al_num_eq(cached, rt)):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                sm0 = (None if (slot_m is None) else xa_be_a64_peep_al_del_slot_overlap(off, 8, slot_m, None))
                sm1 = (cons(cons(off, rt), sm0) if ((rt < 31) and (not al_num_eq(rt, 29))) else sm0)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, sm1, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("ldur-q")):
        rt = nth(1, ins)
        rn = nth(2, ins)
        off = nth(3, ins)
        if (al_equal(rn, 29) and (off < 0) and (off >= safe_slot_min)):
            cached = (None if (qslot_m is None) else xa_be_a64_peep_al_get(off, qslot_m))
            if ((not (cached is None)) and al_num_eq(cached, rt)):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            elif (not (cached is None)):
                qsm1 = xa_be_a64_peep_al_del_slot_reg(rt, qslot_m, None)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons([sym("v-mov"), rt, cached], acc))
            else:
                qsm0 = (
                    None
                    if (qslot_m is None)
                    else xa_be_a64_peep_al_del_slot_reg(rt, xa_be_a64_peep_al_del_slot_off(off, qslot_m, None), None)
                )
                qsm1 = cons(cons(off, rt), qsm0)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        else:
            qsm1 = (None if (qslot_m is None) else xa_be_a64_peep_al_del_slot_reg(rt, qslot_m, None))
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("stur-q")):
        rt = nth(1, ins)
        rn = nth(2, ins)
        off = nth(3, ins)
        if (not al_equal(rn, 29)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        elif ((off < 0) and (off >= safe_slot_min)):
            cached = (None if (qslot_m is None) else xa_be_a64_peep_al_get(off, qslot_m))
            if ((not (cached is None)) and al_num_eq(cached, rt)):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                qsm0 = (None if (qslot_m is None) else xa_be_a64_peep_al_del_slot_overlap(off, 16, qslot_m, None))
                qsm1 = cons(cons(off, rt), qsm0)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")):
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, None, mvclr_p, edge_m, cons(ins, acc))
    else:
        return xa_be_a64_peep_run_r6_g6(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)

# True when `(bl "rt_alloc_clo")` follows within `k` straight-line setup instructions (before any label, branch, or other call).
# local
def xa_be_a64_peep_near_alloc_clo_p(xs, k):
    if ((xs is None) or (k <= 0)):
        return None
    elif al_equal(head(xs), [sym("bl"), "rt_alloc_clo"]):
        return True
    elif al_truthy(member(
        head(head(xs)),
        [
            sym("lbl"),
            sym("b"),
            sym("bcond"),
            sym("cbz"),
            sym("cbnz"),
            sym("tbz"),
            sym("tbnz"),
            sym("bl"),
            sym("blr"),
            sym("br"),
            sym("ret"),
            sym("brk")
        ]
    )):
        return None
    else:
        return xa_be_a64_peep_near_alloc_clo_p(tail(xs), al_wrap((k - 1)))

# Dispatch group 6 of `xa-be-a64-peep-run-r6` covering the `bcond-far cbz-far cbnz-far tbz-far tb...` through `add-r add-r-lsl` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g7`.
# local
def xa_be_a64_peep_run_r6_g6(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")):
        qsm1 = (None if (qslot_m is None) else xa_be_a64_peep_al_del_slot_reg(nth(1, ins), qslot_m, None))
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-dup-elt")):
        vd = (nth(1, ins) if (al_eq(op, sym("v-eor")) and numberp(nth(1, ins))) else nth(2, ins))
        qsm1 = (None if (qslot_m is None) else xa_be_a64_peep_al_del_slot_reg(vd, qslot_m, None))
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        qsm0 = (None if (qslot_m is None) else xa_be_a64_peep_al_del_slot_reg(nth(1, ins), qslot_m, None))
        qsm1 = (None if (qsm0 is None) else xa_be_a64_peep_al_del_slot_reg(nth(2, ins), qsm0, None))
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qsm1, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("ldp-off")):
        r0 = nth(1, ins)
        r2 = nth(2, ins)
        cm0 = (
            xa_be_a64_peep_al_del_copy(r0, copy_m, None)
            if ((r0 < 31) and (not (copy_m is None)))
            else copy_m
        )
        cm1 = (xa_be_a64_peep_al_del_copy(r2, cm0, None) if ((r2 < 31) and (not (cm0 is None))) else cm0)
        am0 = (xa_be_a64_peep_al_del_and(r0, and_m, None) if ((r0 < 31) and (not (and_m is None))) else and_m)
        am1 = (xa_be_a64_peep_al_del_and(r2, am0, None) if ((r2 < 31) and (not (am0 is None))) else am0)
        sm0 = (
            xa_be_a64_peep_al_del_slot_reg(r0, slot_m, None)
            if ((r0 < 31) and (not (slot_m is None)))
            else slot_m
        )
        sm1 = (xa_be_a64_peep_al_del_slot_reg(r2, sm0, None) if ((r2 < 31) and (not (sm0 is None))) else sm0)
        em0 = (xa_be_a64_peep_al_del_ext(r0, ext_m, None) if ((r0 < 31) and (not (ext_m is None))) else ext_m)
        em1 = (xa_be_a64_peep_al_del_ext(r2, em0, None) if ((r2 < 31) and (not (em0 is None))) else em0)
        kt1 = xa_be_a64_peep_kt_kill(r2, xa_be_a64_peep_kt_kill(r0, kt))
        cs1 = xa_be_a64_peep_csig_kill(r2, xa_be_a64_peep_csig_kill(r0, cmp_sig))
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("adr-str-x")):
        d = nth(2, ins)
        cm1 = (
            xa_be_a64_peep_al_del_copy(d, copy_m, None)
            if ((d < 31) and (not (copy_m is None)))
            else copy_m
        )
        sm1 = (
            xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
            if ((d < 31) and (not (slot_m is None)))
            else slot_m
        )
        em1 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
        kt1 = xa_be_a64_peep_kt_kill(d, kt)
        cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, None, sm1, qslot_m, em1, kt1, cs1, None, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("str-x")):
        rt = nth(1, ins)
        rn = nth(2, ins)
        off = nth(3, ins)
        if (al_equal(rt, 31) and al_equal(rn, 28) and al_equal(off, 224)):
            if al_truthy(mvclr_p):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, True, edge_m, acc)
            else:
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, True, edge_m, cons(ins, acc))
        elif al_equal(rn, 29):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")):
        if (not al_equal(nth(2, ins), 29)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        if (al_equal(nth(2, ins), 29) or al_equal(nth(3, ins), 29)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
        if (not al_equal(nth(3, ins), 29)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, None, edge_m, cons(ins, acc))
        else:
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, None, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")):
        swr = (
            xa_be_a64_peep_fold_swidth_range(ins, r1, cfg[1], cfg[5], copy_m)
            if al_eq(op, sym("movn"))
            else None
        )
        retgt = (xa_be_a64_peep_try_retarget(ins, r1) if (swr is None) else None)
        if (not (swr is None)):
            return xa_be_a64_peep_run_r6(swr, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            d = nth(1, ins)
            imm = nth(2, ins)
            hw = nth(3, ins)
            cval = ((imm if al_eq(op, sym("movz")) else al_wrap((-1 - imm))) if al_num_eq(hw, 0) else None)
            has_movk = (pairp(r1) and (al_eq(head(head(r1)), sym("movk")) and al_equal(nth(1, head(r1)), d)))
            cur_c = (
                xa_be_a64_peep_al_get(d, head(kt))
                if ((not al_truthy(has_movk)) and (not (cval is None)) and (d < 31) and (not (head(kt) is None)))
                else None
            )
            sig = ([-1, op, imm, hw] if ((d < 31) and (not al_num_eq(d, 29))) else None)
            cur = (None if ((sig is None) or (and_m is None)) else xa_be_a64_peep_al_get(d, and_m))
            if ((not (al_eq(op, sym("movz")) and
                    al_num_eq(d, 0) and
                    pairp(r1) and
                    al_equal(head(r1), [sym("bl"), "rt_alloc"]))) and
                (not (al_eq(op, sym("movz")) and
                    (al_num_eq(d, 1) or al_num_eq(d, 2)) and
                    al_truthy(xa_be_a64_peep_near_alloc_clo_p(r1, 4)))) and
                (((not (sig is None)) and al_equal(cur, sig)) or
                    ((not al_truthy(has_movk)) and
                        (not (cval is None)) and
                        numberp(cur_c) and
                        al_num_eq(cur_c, cval)))):
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                cm1 = (
                    xa_be_a64_peep_al_del_copy(d, copy_m, None)
                    if ((d < 31) and (not (copy_m is None)))
                    else copy_m
                )
                am0 = (xa_be_a64_peep_al_del_and(d, and_m, None) if ((d < 31) and (not (and_m is None))) else and_m)
                am1 = (am0 if (sig is None) else cons(cons(d, sig), am0))
                sm1 = (
                    xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
                    if ((d < 31) and (not (slot_m is None)))
                    else slot_m
                )
                em0 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
                mext = (
                    (
                        xa_be_a64_peep_movz_ext(imm, hw)
                        if al_eq(op, sym("movz"))
                        else xa_be_a64_peep_movn_ext(imm, hw)
                    )
                    if (d < 31)
                    else None
                )
                em1 = (em0 if (mext is None) else cons(cons(d, mext), em0))
                kt1 = (
                    xa_be_a64_peep_kt_set(d, cval, (cval & 7), kt)
                    if ((not al_truthy(has_movk)) and (not (cval is None)))
                    else xa_be_a64_peep_kt_kill(d, kt)
                )
                cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("add-r-lsl")):
        rx = (xa_be_a64_peep_fold_addr_rx(ins, head(r1), tail(r1)) if pairp(r1) else None)
        if (not (rx is None)):
            return xa_be_a64_peep_run_r6(cons(rx, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            retgt = xa_be_a64_peep_try_retarget(ins, r1)
            if (not (retgt is None)):
                return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                d = nth(1, ins)
                cm1 = (
                    xa_be_a64_peep_al_del_copy(d, copy_m, None)
                    if ((d < 31) and (not (copy_m is None)))
                    else copy_m
                )
                am1 = (xa_be_a64_peep_al_del_and(d, and_m, None) if ((d < 31) and (not (and_m is None))) else and_m)
                fp_ref = (al_equal(nth(2, ins), 29) or al_equal(nth(3, ins), 29))
                sm1 = (None if al_truthy(fp_ref) else (xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) if ((d < 31) and (not (slot_m is None))) else slot_m))
                qsm1 = (None if al_truthy(fp_ref) else qslot_m)
                em1 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
                kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7])
                cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    else:
        return xa_be_a64_peep_run_r6_g7(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1)

# Dispatch group 7 of `xa-be-a64-peep-run-r6` covering the `movk add-i12 sub-i12 adds-i subs-i ad...` through `bl` arms, split out to
# respect the function size cap; it also holds the original fallback.
# Find a GPR in `and-m` currently holding exact CSE signature `sig`, or -1.
# local
def xa_be_a64_peep_al_find_sig(sig, al):
    if (al is None):
        return -1
    elif al_equal(tail(head(al)), sig):
        return head(head(al))
    else:
        return xa_be_a64_peep_al_find_sig(sig, tail(al))

# Dispatch group 7 of `xa-be-a64-peep-run-r6` covering `adr-ldr-x` CSE and the single-GPR-def catch-all arm.
# local
def xa_be_a64_peep_run_r6_g7(cfg, safe_slot_min, fpd_env, copy_m, and_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc, ins, r1, op, slot_m, qslot_m, fpd1):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("adr-ldr-x")):
        d = nth(1, ins)
        lbl = nth(2, ins)
        ro_p = (
            (
                (xa_be_a64_peep_const_data_lbl_p(lbl) if (not al_num_eq(d, 29)) else None)
                if (d < 31)
                else None
            )
            if al_truthy(cfg[7])
            else None
        )
        sig = ([-1, sym("adr-ldr-x"), lbl] if al_truthy(ro_p) else None)
        prev_r = (xa_be_a64_peep_al_find_sig(sig, and_m) if (al_truthy(ro_p) and (not (and_m is None))) else -1)
        retgt = (None if (prev_r >= 0) else xa_be_a64_peep_try_retarget(ins, r1))
        if ((prev_r >= 0) and al_num_eq(prev_r, d)):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (prev_r >= 0):
            return xa_be_a64_peep_run_r6(cons([sym("mov-rr"), d, prev_r], r1), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            cm1 = (
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
                if ((d < 31) and (not (copy_m is None)))
                else copy_m
            )
            am0 = (xa_be_a64_peep_al_del_and(d, and_m, None) if ((d < 31) and (not (and_m is None))) else and_m)
            am1 = (cons(cons(d, sig), am0) if al_truthy(ro_p) else am0)
            sm1 = (
                xa_be_a64_peep_al_del_slot_reg(d, slot_m, None)
                if ((d < 31) and (not (slot_m is None)))
                else slot_m
            )
            em1 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
            kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7])
            cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig)
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qslot_m, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        swr = (
            xa_be_a64_peep_fold_swidth_range(ins, r1, cfg[1], cfg[5], copy_m)
            if al_eq(op, sym("orr-bm"))
            else None
        )
        csb = (
            xa_be_a64_peep_fold_cset_bitop(ins, head(r1), tail(r1), ext_m)
            if ((swr is None) and al_eq(op, sym("cset")) and pairp(r1))
            else None
        )
        cs_same = (
            al_bool((swr is None)) and
            (
                al_bool((csb is None)) and
                (
                    al_eq(op, sym("csel")) and
                    (al_equal(nth(2, ins), nth(3, ins)) and al_bool((nth(1, ins) < 29)))
                )
            )
        )
        id_bin = (
            al_bool((swr is None)) and
            (
                al_bool((csb is None)) and
                (
                    al_bool((not al_truthy(cs_same))) and
                    (
                        (
                            al_eq(op, sym("orr-r")) or
                            (al_eq(op, sym("and-r")) or (al_eq(op, sym("eor-r")) or al_eq(op, sym("sub-r"))))
                        ) and
                        (
                            al_equal(nth(2, ins), nth(3, ins)) and
                            (al_bool((nth(1, ins) < 29)) and al_bool((nth(2, ins) < 31)))
                        )
                    )
                )
            )
        )
        retgt = (
            None
            if ((not (swr is None)) or
                (not (csb is None)) or
                al_truthy(cs_same) or
                al_truthy(id_bin) or
                al_eq(op, sym("movk")))
            else xa_be_a64_peep_try_retarget(ins, r1)
        )
        if (not (swr is None)):
            return xa_be_a64_peep_run_r6(swr, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (csb is None)):
            return xa_be_a64_peep_run_r6(cons(csb, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif al_truthy(cs_same):
            d = nth(1, ins)
            s = nth(2, ins)
            return xa_be_a64_peep_run_r6((cons([sym("movz"), d, 0, 0], r1) if al_num_eq(s, 31) else (r1 if al_num_eq(d, s) else cons([sym("mov-rr"), d, s], r1))), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif al_truthy(id_bin):
            d = nth(1, ins)
            s = nth(2, ins)
            return xa_be_a64_peep_run_r6((cons([sym("movz"), d, 0, 0], r1) if (al_eq(op, sym("eor-r")) or al_eq(op, sym("sub-r"))) else (r1 if al_num_eq(d, s) else cons([sym("mov-rr"), d, s], r1))), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        elif (not (retgt is None)):
            return xa_be_a64_peep_run_r6(cons(retgt, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, qslot_m, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            d = nth(1, ins)
            cm1 = (
                xa_be_a64_peep_al_del_copy(d, copy_m, None)
                if ((d < 31) and (not (copy_m is None)))
                else copy_m
            )
            am0 = (xa_be_a64_peep_al_del_and(d, and_m, None) if ((d < 31) and (not (and_m is None))) else and_m)
            am1 = (
                cons(cons(d, [nth(2, ins), sym("orr-r"), nth(3, ins)]), am0)
                if (al_eq(op, sym("orr-r")) and
                    (d < 31) and
                    (not al_num_eq(d, 29)) and
                    (nth(2, ins) < 31) and
                    (nth(3, ins) < 31) and
                    (not al_num_eq(nth(2, ins), d)) and
                    (not al_num_eq(nth(3, ins), d)))
                else am0
            )
            fp_ref = al_or(
                (
                    al_equal(nth(2, ins), 29)
                    if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("adds-i")) or al_equal(__xar_k, sym("subs-i")) or al_equal(__xar_k, sym("adds-i12")) or al_equal(__xar_k, sym("subs-i12")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("adds-r")) or al_equal(__xar_k, sym("subs-r")) or al_equal(__xar_k, sym("add-r-lsr")) or al_equal(__xar_k, sym("add-r-asr")) or al_equal(__xar_k, sym("sub-r-lsl")) or al_equal(__xar_k, sym("sub-r-lsr")) or al_equal(__xar_k, sym("sub-r-asr")) else None))(op))
                    else None
                ),
                lambda: (
                    al_equal(nth(3, ins), 29)
                    if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("adds-r")) or al_equal(__xar_k, sym("subs-r")) or al_equal(__xar_k, sym("add-r-lsr")) or al_equal(__xar_k, sym("add-r-asr")) or al_equal(__xar_k, sym("sub-r-lsl")) or al_equal(__xar_k, sym("sub-r-lsr")) or al_equal(__xar_k, sym("sub-r-asr")) else None))(op))
                    else None
                )
            )
            sm1 = (None if al_truthy(fp_ref) else (xa_be_a64_peep_al_del_slot_reg(d, slot_m, None) if ((d < 31) and (not (slot_m is None))) else slot_m))
            qsm1 = (None if al_truthy(fp_ref) else qslot_m)
            em0 = (xa_be_a64_peep_al_del_ext(d, ext_m, None) if ((d < 31) and (not (ext_m is None))) else ext_m)
            oext = (xa_be_a64_peep_ext_for_op(op, ins, ext_m) if (d < 31) else None)
            em1 = (em0 if (oext is None) else cons(cons(d, oext), em0))
            kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, cfg[7])
            cs1 = (None if al_truthy(xa_be_a64_peep_flag_sink_p(op)) else xa_be_a64_peep_csig_kill(d, cmp_sig))
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclr_p, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("bl")):
        tgt = head(tail(ins))
        sv_m = cfg[4]
        mv1 = al_or(
            xa_be_a64_peep_rt_sv_p(tgt),
            lambda: (
                al_bool((not (sv_m is None))) and
                (al_bool((not al_eq(sv_m, True))) and al_bool((tgt in sv_m)))
            )
        )
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, xa_be_a64_peep_kt_bl(kt), None, mv1, edge_m, cons(ins, acc))
    elif al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")):
        if (al_eq(op, sym("fmov-dd")) and al_equal(nth(1, ins), nth(2, ins))):
            return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
        else:
            fret = xa_be_a64_peep_try_fp_retarget(ins, r1)
            if (not (fret is None)):
                return xa_be_a64_peep_run_r6(cons(fret, tail(r1)), cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, acc)
            else:
                return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, copy_m, and_m, slot_m, None, ext_m, kt, cmp_sig, mvclr_p, edge_m, cons(ins, acc))
    else:
        return xa_be_a64_peep_run_r6(r1, cfg, safe_slot_min, fpd_env, fpd1, None, None, None, None, None, cons(None, None), None, None, edge_m, cons(ins, acc))

# Single-pass O(n) local peephole optimizer core wrapper delegating to `xa-be-a64-peep-run-r6`.
def xa_be_a64_peep_run_loop(xs, ref_m, flag_m, ret1_m, safe_slot_min, has_jtbl_p, fpd_env, fpd, copy_m, and_m, slot_m0, qslot_m0, ext_m, cmp_sig, mvclr_p, acc):
    return xa_be_a64_peep_run_r6(xs, [
        ref_m,
        flag_m,
        ret1_m,
        {},
        (None if al_eq(has_jtbl_p, True) else has_jtbl_p),
        al_bool((not al_truthy(xa_be_a64_peep_x16_ue_p(xs, None))))
    ], safe_slot_min, fpd_env, fpd, copy_m, and_m, slot_m0, qslot_m0, ext_m, cons(None, None), cmp_sig, mvclr_p, {}, acc)

# Single-pass O(n) local peephole optimizer over lowered AArch64 IR tracking copies, CSE, frame slots, Q-slots, extensions, and NZCV cmp-sig.
# With slot forwarding on (`safe-slot-min < 0`) a pre-scan fixes which registers may hold x29-derived addresses at each label.
def xa_be_a64_peep_run(xs, info, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, qslot_m, ext_m, cmp_sig, acc):
    return xa_be_a64_peep_run_r6(xs, [
        nth(0, info),
        nth(1, info),
        nth(2, info),
        {},
        None,
        al_bool((not al_truthy(xa_be_a64_peep_x16_ue_p(xs, None))))
    ], safe_slot_min, xa_be_a64_peep_fpd_env(xs, safe_slot_min), 0, copy_m, and_m, slot_m, qslot_m, ext_m, cons(None, None), cmp_sig, None, {}, acc)

# Convert GPR index `0..28` to its 29-bit fixnum liveness bitmask (returns 0 for `x29`/`x30`/`x31`).
def xa_be_a64_peep_gbit(r: int) -> int:
    if ((r >= 0) and (r <= 28)):
        return al_wrap((1 << (r & 63)))
    else:
        return 0

# Check whether string `s` begins with ASCII prefix `pfx` without allocating substrings.
def xa_be_a64_str_pfx_loop(s, pfx, i, n):
    if (i >= n):
        return True
    elif al_num_eq(al_at(s, i), al_at(pfx, i)):
        return xa_be_a64_str_pfx_loop(s, pfx, al_wrap((i + 1)), n)
    else:
        return None

# Fast zero-alloc string prefix check used to identify 8-byte-aligned static data symbols.
def xa_be_a64_str_pfx_p(s, pfx):
    np = al_len(pfx)
    return (xa_be_a64_str_pfx_loop(s, pfx, 0, np) if (al_len(s) >= np) else None)

# Identify static `.data` labels guaranteed 8-byte aligned so `adr-lbl + ldr/str/add` can fuse safely.
# Uses exact names for `rt_*` globals (never prefix-matching code labels like `rt_gc_run` or `rt_cli_file_arg`).
def xa_be_a64_peep_aligned8_lbl_p(lbl):
    if (not stringp(lbl)):
        return None
    else:
        n = al_len(lbl)
        if (n < 3):
            return None
        else:
            __xar_case_k = al_at(lbl, 0)
            if al_equal(__xar_case_k, 120):
                __xar_case_k_2 = al_at(lbl, 1)
                if al_equal(__xar_case_k_2, 115):
                    return al_or(xa_be_a64_str_pfx_p(lbl, "xsym_"), lambda: xa_be_a64_str_pfx_p(lbl, "xstr_"))
                elif al_equal(__xar_case_k_2, 98):
                    return al_or(xa_be_a64_str_pfx_p(lbl, "xbig_"), lambda: xa_be_a64_str_pfx_p(lbl, "xba_d"))
                elif al_equal(__xar_case_k_2, 113):
                    return xa_be_a64_str_pfx_p(lbl, "xq_")
                elif al_equal(__xar_case_k_2, 112):
                    return xa_be_a64_str_pfx_p(lbl, "xpc_")
                elif al_equal(__xar_case_k_2, 99):
                    return xa_be_a64_str_pfx_p(lbl, "xclo_")
                elif al_equal(__xar_case_k_2, 97):
                    return (
                        al_equal(lbl, "xa_bss_base") or
                        (al_equal(lbl, "xa_exports_table") or al_equal(lbl, "xa_prof_table"))
                    )
                else:
                    return None
            elif al_equal(__xar_case_k, 114):
                if ((n < 8) or (not al_num_eq(al_at(lbl, 1), 116)) or (not al_num_eq(al_at(lbl, 2), 95))):
                    return None
                else:
                    __xar_case_k_2 = al_at(lbl, 3)
                    if al_equal(__xar_case_k_2, 97):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 13):
                            return al_equal(lbl, "rt_actor_lock")
                        elif al_equal(__xar_case_k_3, 16):
                            return al_equal(lbl, "rt_actor_buckets")
                        elif al_equal(__xar_case_k_3, 18):
                            return al_equal(lbl, "rt_arena_epoch_gen")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 99):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 11):
                            return (al_equal(lbl, "rt_cli_argc") or (al_equal(lbl, "rt_cli_argv") or al_equal(lbl, "rt_cli_envp")))
                        elif al_equal(__xar_case_k_3, 12):
                            return al_equal(lbl, "rt_conn_pend")
                        elif al_equal(__xar_case_k_3, 13):
                            return al_equal(lbl, "rt_cpend_next")
                        elif al_equal(__xar_case_k_3, 15):
                            return al_equal(lbl, "rt_const_frozen")
                        elif al_equal(__xar_case_k_3, 16):
                            return al_equal(lbl, "rt_cli_call_args")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 100):
                        return (
                            al_bool(al_num_eq(n, 16)) and
                            (al_equal(lbl, "rt_dead_thr_head") or al_equal(lbl, "rt_dead_thr_lock"))
                        )
                    elif al_equal(__xar_case_k_2, 101):
                        return (
                            (al_bool(al_num_eq(n, 18)) and al_equal(lbl, "rt_ext_bytes_state")) or
                            (
                                (al_bool(al_num_eq(n, 20)) and al_equal(lbl, "rt_ext_bytes_reg_ptr")) or
                                (al_bool(al_num_eq(n, 24)) and al_equal(lbl, "rt_ext_bytes_default_reg"))
                            )
                        )
                    elif al_equal(__xar_case_k_2, 102):
                        return (
                            (al_bool(al_num_eq(n, 17)) and al_equal(lbl, "rt_ffi_state_root")) or
                            (al_bool(al_num_eq(n, 22)) and al_equal(lbl, "rt_ffi_handle_next_gen"))
                        )
                    elif al_equal(__xar_case_k_2, 104):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 10):
                            return al_equal(lbl, "rt_hs_next")
                        elif al_equal(__xar_case_k_3, 11):
                            return al_equal(lbl, "rt_hs_slots")
                        elif al_equal(__xar_case_k_3, 12):
                            return (al_equal(lbl, "rt_hash_seed") or al_equal(lbl, "rt_has_sse42"))
                        elif al_equal(__xar_case_k_3, 13):
                            return al_equal(lbl, "rt_has_sha_ni")
                        elif al_equal(__xar_case_k_3, 15):
                            return al_equal(lbl, "rt_has_avx2_fma")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 106):
                        return (al_bool(al_num_eq(n, 13)) and al_equal(lbl, "rt_jit_symtab"))
                    elif al_equal(__xar_case_k_2, 108):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 12):
                            return al_equal(lbl, "rt_listen_fd")
                        elif al_equal(__xar_case_k_3, 14):
                            return al_equal(lbl, "rt_listen_port")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 109):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 11):
                            return al_equal(lbl, "rt_mmap_tab")
                        elif al_equal(__xar_case_k_3, 14):
                            return al_equal(lbl, "rt_mon_fl_lock")
                        elif al_equal(__xar_case_k_3, 15):
                            return (al_equal(lbl, "rt_mon_freelist") or al_equal(lbl, "rt_msg_slab_cnt"))
                        elif al_equal(__xar_case_k_3, 16):
                            return (
                                al_equal(lbl, "rt_msg_slab_head") or
                                (al_equal(lbl, "rt_msg_slab_lock") or al_equal(lbl, "rt_mut_bytes_gen"))
                            )
                        elif al_equal(__xar_case_k_3, 17):
                            return (al_equal(lbl, "rt_main_stk_limit") or al_equal(lbl, "rt_media_hw_flags"))
                        elif al_equal(__xar_case_k_3, 19):
                            return al_equal(lbl, "rt_multicore_active")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 110):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 10):
                            return al_equal(lbl, "rt_node_id")
                        elif al_equal(__xar_case_k_3, 14):
                            return al_equal(lbl, "rt_nur_rsv_end")
                        elif al_equal(__xar_case_k_3, 15):
                            return al_equal(lbl, "rt_nur_rsv_base")
                        elif al_equal(__xar_case_k_3, 16):
                            return al_equal(lbl, "rt_next_local_id")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 111):
                        return (al_bool(al_num_eq(n, 15)) and al_equal(lbl, "rt_opt_sbworker"))
                    elif al_equal(__xar_case_k_2, 112):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 11):
                            return (al_equal(lbl, "rt_perm_end") or (al_equal(lbl, "rt_perm_ptr") or al_equal(lbl, "rt_proc_tab")))
                        elif al_equal(__xar_case_k_3, 12):
                            return (
                                al_equal(lbl, "rt_peer_lock") or
                                (
                                    al_equal(lbl, "rt_perm_lock") or
                                    (al_equal(lbl, "rt_pool_lock") or al_equal(lbl, "rt_proc_lock"))
                                )
                            )
                        elif al_equal(__xar_case_k_3, 14):
                            return (
                                al_equal(lbl, "rt_pool_inited") or
                                (
                                    al_equal(lbl, "rt_pool_l0_gen") or
                                    (al_equal(lbl, "rt_pool_l0_job") or al_equal(lbl, "rt_pool_l1_job"))
                                )
                            )
                        elif al_equal(__xar_case_k_3, 15):
                            return (
                                al_equal(lbl, "rt_peer_buckets") or
                                (
                                    al_equal(lbl, "rt_pool_l0_done") or
                                    (
                                        al_equal(lbl, "rt_pool_l0_lock") or
                                        (al_equal(lbl, "rt_pool_l1_done") or al_equal(lbl, "rt_pool_l1_lock"))
                                    )
                                )
                            )
                        elif al_equal(__xar_case_k_3, 16):
                            return (
                                al_equal(lbl, "rt_pool_fut_head") or
                                (
                                    al_equal(lbl, "rt_pool_fut_lock") or
                                    (
                                        al_equal(lbl, "rt_pool_fut_ring") or
                                        (
                                            al_equal(lbl, "rt_pool_fut_tail") or
                                            (al_equal(lbl, "rt_pool_nworkers") or al_equal(lbl, "rt_pool_wake_seq"))
                                        )
                                    )
                                )
                            )
                        elif al_equal(__xar_case_k_3, 18):
                            return (
                                al_equal(lbl, "rt_pool_l0_scratch") or
                                (al_equal(lbl, "rt_pool_l1_helpers") or al_equal(lbl, "rt_proc_generation"))
                            )
                        elif al_equal(__xar_case_k_3, 21):
                            return (al_equal(lbl, "rt_pool_l0_inline_job") or al_equal(lbl, "rt_pool_l1_inline_job"))
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 114):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 14):
                            return al_equal(lbl, "rt_remote_pend")
                        elif al_equal(__xar_case_k_3, 18):
                            return al_equal(lbl, "rt_rl_stdin_poison")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 115):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 10):
                            return al_equal(lbl, "rt_shm_tab")
                        elif al_equal(__xar_case_k_3, 11):
                            return al_equal(lbl, "rt_sym_lock")
                        elif al_equal(__xar_case_k_3, 12):
                            return (
                                al_equal(lbl, "rt_semi_size") or
                                (al_equal(lbl, "rt_slab_pool") or al_equal(lbl, "rt_str_empty"))
                            )
                        elif al_equal(__xar_case_k_3, 14):
                            return al_equal(lbl, "rt_sym_buckets")
                        elif al_equal(__xar_case_k_3, 17):
                            return al_equal(lbl, "rt_shm_generation")
                        elif al_equal(__xar_case_k_3, 19):
                            return al_equal(lbl, "rt_static_roots_end")
                        elif al_equal(__xar_case_k_3, 21):
                            return al_equal(lbl, "rt_static_roots_start")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 116):
                        return (al_bool(al_num_eq(n, 15)) and al_equal(lbl, "rt_tcp_conn_cnt"))
                    elif al_equal(__xar_case_k_2, 117):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 12):
                            return al_equal(lbl, "rt_uring_tab")
                        elif al_equal(__xar_case_k_3, 13):
                            return al_equal(lbl, "rt_ux_fd_lock")
                        elif al_equal(__xar_case_k_3, 14):
                            return al_equal(lbl, "rt_unix_fd_tab")
                        elif al_equal(__xar_case_k_3, 16):
                            return al_equal(lbl, "rt_user_cli_list")
                        elif al_equal(__xar_case_k_3, 19):
                            return al_equal(lbl, "rt_ux_fd_generation")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 118):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 8):
                            return al_equal(lbl, "rt_val_t")
                        elif al_equal(__xar_case_k_3, 16):
                            return al_equal(lbl, "rt_val_empty_str")
                        else:
                            return None
                    elif al_equal(__xar_case_k_2, 119):
                        return (al_bool(al_num_eq(n, 13)) and al_equal(lbl, "rt_weak_swept"))
                    elif al_equal(__xar_case_k_2, 120):
                        __xar_case_k_3 = n
                        if al_equal(__xar_case_k_3, 13):
                            return al_equal(lbl, "rt_xf_blk_cnt")
                        elif al_equal(__xar_case_k_3, 14):
                            return (al_equal(lbl, "rt_xf_blk_head") or al_equal(lbl, "rt_xf_blk_lock"))
                        else:
                            return None
                    else:
                        return None
            else:
                return None

# Identify known noreturn runtime error labels (reads at most `x0`, never returns to caller).
def xa_be_a64_peep_noreturn_trap_p(lbl):
    return (
        stringp(lbl) and
        (
            al_bool((al_len(lbl) >= 9)) and
            (
                al_bool(al_num_eq(al_at(lbl, 0), 114)) and
                (
                    al_bool(al_num_eq(al_at(lbl, 1), 116)) and
                    (
                        al_equal(lbl, "rt_sb_stack_err") or
                        (
                            al_equal(lbl, "rt_sandbox_fuel_err") or
                            (
                                al_equal(lbl, "rt_err_type") or
                                (
                                    al_equal(lbl, "rt_err_pair") or
                                    (
                                        al_equal(lbl, "rt_err_not_num") or
                                        (
                                            al_equal(lbl, "rt_err_i64_val") or
                                            (
                                                al_equal(lbl, "rt_prim_oob") or
                                                (
                                                    al_equal(lbl, "rt_div_zero") or
                                                    (
                                                        al_equal(lbl, "rt_err_arity") or
                                                        (
                                                            al_equal(lbl, "rt_err_i64raw_ovf") or
                                                            (
                                                                al_equal(lbl, "rt_sb_cap_err") or
                                                                (al_equal(lbl, "rt_gc_oom") or al_equal(lbl, "rt_err_catch_depth"))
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

# Return exact GPR argument bitmask (`0`, `1`, `3`, or `7`) for fixed-arity runtime helpers, or `-1` if unknown.
# local
def xa_be_a64_peep_rt_arity_mask(lbl):
    if (not (stringp(lbl) and
        (al_len(lbl) >= 7) and
        al_num_eq(al_at(lbl, 0), 114) and
        al_num_eq(al_at(lbl, 1), 116) and
        al_num_eq(al_at(lbl, 2), 95))):
        return -1
    elif al_equal(lbl, "rt_f64_box"):
        return 0
    elif (al_equal(lbl, "rt_alloc") or
        al_equal(lbl, "rt_w1d_vec_writable") or
        al_equal(lbl, "rt_w1d_in_nursery") or
        al_equal(lbl, "rt_f64_unbox") or
        al_equal(lbl, "rt_f64_from_i64_u") or
        al_equal(lbl, "rt_b_string_length") or
        al_equal(lbl, "rt_b_vec_len") or
        al_equal(lbl, "rt_b_i64_vec_len") or
        al_equal(lbl, "rt_b_f64_vec_len") or
        al_equal(lbl, "rt_b_f32_vec_len") or
        al_equal(lbl, "rt_b_i32_vec_len") or
        al_equal(lbl, "rt_b_u8_vec_len")):
        return 1
    elif (al_equal(lbl, "rt_rem_slot") or
        al_equal(lbl, "rt_add2") or
        al_equal(lbl, "rt_sub2") or
        al_equal(lbl, "rt_mul2") or
        al_equal(lbl, "rt_div2") or
        al_equal(lbl, "rt_mod2") or
        al_equal(lbl, "rt_equal_bool") or
        al_equal(lbl, "rt_b_char_code_at") or
        al_equal(lbl, "rt_str_append2") or
        al_equal(lbl, "rt_b_string_ref") or
        al_equal(lbl, "rt_b_vec_ref") or
        al_equal(lbl, "rt_b_i64_vec_ref") or
        al_equal(lbl, "rt_b_f64_vec_ref") or
        al_equal(lbl, "rt_b_f32_vec_ref") or
        al_equal(lbl, "rt_b_i32_vec_ref") or
        al_equal(lbl, "rt_b_u8_vec_ref")):
        return 3
    elif (al_equal(lbl, "rt_b_vec_set") or
        al_equal(lbl, "rt_b_i64_vec_set") or
        al_equal(lbl, "rt_fbip_i64_vec_set") or
        al_equal(lbl, "rt_b_f64_vec_set") or
        al_equal(lbl, "rt_fbip_f64_vec_set") or
        al_equal(lbl, "rt_b_f32_vec_set") or
        al_equal(lbl, "rt_fbip_f32_vec_set") or
        al_equal(lbl, "rt_b_i32_vec_set") or
        al_equal(lbl, "rt_fbip_i32_vec_set") or
        al_equal(lbl, "rt_b_u8_vec_set") or
        al_equal(lbl, "rt_fbip_u8_vec_set")):
        return 7
    else:
        return -1

# Compute the 29-bit GPR use mask of `(bl lbl)`, honoring noreturn traps, `rt_tail_guard_chk` (`x0, x11`), exact
# per-callee argument masks in `call-use-m`, and fixed-arity runtime helpers while always preserving GC roots.
def xa_be_a64_peep_bl_use(lbl, bl_use, trap_live, call_use_m):
    if al_truthy(xa_be_a64_peep_noreturn_trap_p(lbl)):
        return trap_live
    elif ((not (call_use_m is None)) and (lbl in call_use_m)):
        v = call_use_m.get(lbl)
        return ((bl_use & 536346624) | (head(v) if pairp(v) else v))
    elif al_equal(lbl, "rt_tail_guard_chk"):
        return (trap_live | 2048)
    else:
        rm = xa_be_a64_peep_rt_arity_mask(lbl)
        if (rm >= 0):
            return ((bl_use & 536346624) | rm)
        else:
            return bl_use

# Return packed 58-bit fixnum `(use-mask | (def-mask << 29))` for one AArch64 IR instruction (zero allocation).
def xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-elt")):
        return 0
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29))
    elif al_equal(__xar_case_k, sym("movk")):
        return xa_be_a64_peep_gbit(head(tail(ins)))
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")):
        return (xa_be_a64_peep_gbit(nth(2, ins)) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
        return ((xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    elif al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")):
        return ((xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    elif al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return ((xa_be_a64_peep_gbit(head(tail(ins))) | xa_be_a64_peep_gbit(nth(3, ins))) | al_wrap((xa_be_a64_peep_gbit(nth(2, ins)) << 29)))
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return ((xa_be_a64_peep_gbit(nth(2, ins)) | (xa_be_a64_peep_gbit(nth(3, ins)) | xa_be_a64_peep_gbit(nth(4, ins)))) | al_wrap((xa_be_a64_peep_gbit(head(tail(ins))) << 29)))
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("dc-cvau")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("msr-tpidr")) or al_equal(__xar_case_k, sym("msr-sysreg")) or al_equal(__xar_case_k, sym("br")):
        return xa_be_a64_peep_gbit(head(tail(ins)))
    elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")):
        return (xa_be_a64_peep_gbit(head(tail(ins))) | xa_be_a64_peep_gbit(nth(2, ins)))
    elif al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
        return xa_be_a64_peep_gbit(nth(2, ins))
    elif al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        return (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))
    elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
        return (xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))))
    elif al_equal(__xar_case_k, sym("adr-str-x")):
        return (xa_be_a64_peep_gbit(head(tail(ins))) | al_wrap((xa_be_a64_peep_gbit(nth(2, ins)) << 29)))
    elif al_equal(__xar_case_k, sym("ldp-off")):
        return (xa_be_a64_peep_gbit(nth(3, ins)) | al_wrap(((xa_be_a64_peep_gbit(head(tail(ins))) | xa_be_a64_peep_gbit(nth(2, ins))) << 29)))
    elif al_equal(__xar_case_k, sym("ldp-post")):
        return (xa_be_a64_peep_gbit(nth(3, ins)) | al_wrap(((xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))) << 29)))
    elif al_equal(__xar_case_k, sym("stp-off")):
        return (xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))))
    elif al_equal(__xar_case_k, sym("stp-pre")):
        return ((xa_be_a64_peep_gbit(head(tail(ins))) | (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins)))) | al_wrap((xa_be_a64_peep_gbit(nth(3, ins)) << 29)))
    elif al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("v-dup-gpr")):
        return xa_be_a64_peep_gbit(nth(3, ins))
    elif al_equal(__xar_case_k, sym("bl")):
        lbl = head(tail(ins))
        v = (call_use_m.get(lbl) if ((not (call_use_m is None)) and (lbl in call_use_m)) else None)
        dmask = (al_wrap((tail(v) << 29)) if pairp(v) else 140736951484416)
        return (xa_be_a64_peep_bl_use(lbl, bl_use, trap_live, call_use_m) | dmask)
    elif al_equal(__xar_case_k, sym("blr")):
        return ((bl_use | xa_be_a64_peep_gbit(head(tail(ins)))) | 140736951484416)
    elif al_equal(__xar_case_k, sym("svc")):
        return 536871231
    else:
        return 536870911

# Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination `0..25` is dead.
def xa_be_a64_peep_pure_dce_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        d = nth(1, ins)
        return (al_bool((d >= 0)) and al_bool((d <= 25)))
    else:
        return None

# Check whether `ins` can be retargeted to a new destination GPR `0..25` by replacing `(nth 1 ins)` (never `x26..x28`).
def xa_be_a64_peep_retargetable_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        d = nth(1, ins)
        return (
            al_bool((d >= 0)) and
            (
                al_bool((d <= 25)) and
                al_bool((not (al_truthy(xa_be_a64_in_list_p(op, [sym("ldr-x"), sym("ldr-w"), sym("ldrsw-x"), sym("ldr-b")])) and
                    al_equal(nth(2, ins), 29) and
                    numberp(nth(3, ins)) and
                    (nth(3, ins) >= 16))))
            )
        )
    else:
        return None

# Partition `ir` into basic blocks `(bid rev-insns buse bdef succ-lbls exit-live fallthrough-p)`,
# computing `buse`/`bdef` incrementally in one pass and tracking local `adr-lbl` (catch handlers) without a pre-scan.
# When `raw-mv-p` is true, `(ret)` always preserves `x0..x7` (`536346879`) even if `(str-x 31 28 224)` ran earlier.
def xa_be_a64_peep_split_blks_ex(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, acc):
    if (xs is None):
        acc1 = (acc if (cur_rev is None) else cons([bid, cur_rev, buse, bdef, None, 536870911, None], acc))
        return [acc1, lbl_m, has_ladr]
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            l = nth(1, ins)
            if al_truthy(cur_nonlbl):
                nbid = al_wrap((bid + 1))
                return xa_be_a64_peep_split_blks_ex(r1, nbid, [ins], None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, map_put(lbl_m, l, nbid), cons([bid, cur_rev, buse, bdef, None, 0, True], acc))
            else:
                return xa_be_a64_peep_split_blks_ex(r1, bid, cons(ins, cur_rev), None, seen_clr, buse, bdef, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, map_put(lbl_m, l, bid), acc)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            return xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons([bid, cons(ins, cur_rev), buse, bdef, [nth(1, ins)], 0, None], acc))
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m)
            buse1 = (buse | ((ud & 536870911) & (536870911 ^ bdef)))
            tgt = (
                nth(3, ins)
                if (al_eq(op, sym("tbz")) or
                    al_eq(op, sym("tbz-far")) or
                    al_eq(op, sym("tbnz")) or
                    al_eq(op, sym("tbnz-far")))
                else nth(2, ins)
            )
            return xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons([bid, cons(ins, cur_rev), buse1, bdef, [tgt], 0, True], acc))
        elif al_equal(__xar_case_k, sym("ret")):
            ex = (536346625 if (al_truthy(seen_clr) and (not al_truthy(raw_mv_p))) else 536346879)
            return xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons([bid, cons(ins, cur_rev), buse, bdef, None, ex, None], acc))
        elif al_equal(__xar_case_k, sym("brk")):
            return xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons([bid, cons(ins, cur_rev), buse, bdef, None, 0, None], acc))
        elif al_equal(__xar_case_k, sym("br")):
            u = xa_be_a64_peep_gbit(nth(1, ins))
            buse1 = (buse | (u & (536870911 ^ bdef)))
            return xa_be_a64_peep_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, bl_use, trap_live, call_use_m, raw_mv_p, has_ladr, lbl_m, cons([bid, cons(ins, cur_rev), buse1, bdef, None, 536870911, None], acc))
        else:
            ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m)
            u = (ud & 536870911)
            d = (ud >> 29)
            buse1 = (buse | (u & (536870911 ^ bdef)))
            bdef1 = (bdef | d)
            ladr1 = (
                has_ladr
                if al_truthy(has_ladr)
                else al_or(
                    (xa_be_a64_peep_local_lbl_p(nth(2, ins)) if al_eq(op, sym("adr-lbl")) else None),
                    lambda: (
                        xa_be_a64_peep_local_lbl_p(head(tail(ins)))
                        if (al_eq(op, sym("bl")) or al_eq(op, sym("u64-lbl")) or al_eq(op, sym("addr")))
                        else None
                    )
                )
            )
            sc1 = (al_equal(nth(1, ins), 31) if ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and
                al_equal(nth(2, ins), 28) and
                al_equal(nth(3, ins), 224)) else (None if (al_eq(op, sym("stp-off")) and
                al_equal(nth(3, ins), 28) and
                (al_equal(nth(4, ins), 27) or al_equal(nth(4, ins), 28))) else (None if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))) else seen_clr)))
            return xa_be_a64_peep_split_blks_ex(r1, bid, cons(ins, cur_rev), True, sc1, buse1, bdef1, bl_use, trap_live, call_use_m, raw_mv_p, ladr1, lbl_m, acc)

# Legacy single-ABI wrapper for `xa-be-a64-peep-split-blks-ex` (`raw-mv-p = nil`).
def xa_be_a64_peep_split_blks(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, bl_use, trap_live, call_use_m, has_ladr, lbl_m, acc):
    return xa_be_a64_peep_split_blks_ex(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, bl_use, trap_live, call_use_m, None, has_ladr, lbl_m, acc)

# True when `op` is a narrow load (`i8`/`i16`/`i32`, zero- or sign-extending) whose value fits in `[-2^31, 2^32 - 1]`,
# so `(val << 3)` never overflows signed 64-bit arithmetic and preserves all NZCV/sign-bit outcomes under `>> 3`.
def xa_be_a64_post_narrow_ld_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsw-rx")):
        return True
    else:
        return None

# Look up 29-bit live-in mask for branch target `tgt` (treating noreturn traps with `trap-live` and unknown labels conservatively).
# local
def xa_be_a64_post_tgt_lin(tgt, lbl_m, lin, trap_live):
    tbid = lbl_m.get(tgt)
    if (not (tbid is None)):
        if mapp(lin):
            v = lin.get(tbid)
            if (v is None):
                return 0
            else:
                return v
        elif ((tbid >= 0) and (tbid < al_len(lin))):
            v = al_vec_ref(lin, tbid)
            if (v < 0):
                return 0
            else:
                return v
        else:
            return 0
    elif al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt)):
        return trap_live
    else:
        return 536870911

# Rewrite one basic block's trailing `cset; cbz/cbnz` or `and-bm(1-bit); cbz/cbnz` when the temp reg is dead in `lout`.
# local
def xa_be_a64_post_rw_blk_tail(rev_ins, lout):
    if (not (pairp(rev_ins) and pairp(tail(rev_ins)))):
        return cons(None, rev_ins)
    else:
        br = head(rev_ins)
        bop = head(br)
        prev = head(tail(rev_ins))
        pop = head(prev)
        if (not (al_eq(bop, sym("cbz")) or al_eq(bop, sym("cbnz")))):
            return cons(None, rev_ins)
        else:
            r = nth(1, br)
            tgt = nth(2, br)
            dead_p = (
                al_bool((r >= 0)) and
                (al_bool((r <= 28)) and al_bool(al_num_eq((lout & xa_be_a64_peep_gbit(r)), 0)))
            )
            if (al_truthy(dead_p) and
                al_eq(pop, sym("cset")) and
                al_equal(nth(1, prev), r) and
                (xa_be_a64_cc_code(nth(2, prev)) < 14)):
                cc = (xa_be_a64_invert_cc(nth(2, prev)) if al_eq(bop, sym("cbz")) else nth(2, prev))
                return cons(True, cons([sym("bcond"), cc, tgt], tail(tail(rev_ins))))
            elif (al_truthy(dead_p) and
                al_eq(pop, sym("and-bm")) and
                al_equal(nth(1, prev), r) and
                al_equal(nth(4, prev), 0) and
                (nth(2, prev) < 31)):
                bit = (al_wrap((64 - nth(3, prev))) & 63)
                return cons(
                    True,
                    cons(
                        [(sym("tbz") if al_eq(bop, sym("cbz")) else sym("tbnz")), nth(2, prev), bit, tgt],
                        tail(tail(rev_ins))
                    )
                )
            else:
                return cons(None, rev_ins)

# Validate and unscale one block's forward instruction list for `r` (replacing `8*k` compares/cmn/masks/bit-tests with `k`).
# Returns `(status . new-fwd)` where `status` is `'done` (r killed/dead), `'cont` (need fallthrough), or `'fail`.
# local
def xa_be_a64_post_unscale_insns(xs, r, rbit, lout, lbl_m, lin, trap_live, acc):
    if (xs is None):
        return cons((sym("done") if al_num_eq((lout & rbit), 0) else sym("cont")), reverse(acc))
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        if ((al_eq(op, sym("cmp-i")) or al_eq(op, sym("cmn-i"))) and
            al_equal(nth(1, ins), r) and
            al_num_eq((nth(2, ins) & 7), 0)):
            return xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons([op, r, (nth(2, ins) >> 3)], acc))
        elif (al_eq(op, sym("and-bm")) and
            al_equal(nth(1, ins), r) and
            al_equal(nth(2, ins), r) and
            (nth(3, ins) >= 2) and
            (nth(3, ins) <= 61) and
            (nth(4, ins) < al_wrap((nth(3, ins) - 1)))):
            nr = (0 if al_num_eq(nth(3, ins), 61) else al_wrap((nth(3, ins) + 3)))
            return xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons([sym("and-bm"), r, r, nr, nth(4, ins)], acc))
        elif (al_eq(op, sym("tst-bm")) and
            al_equal(nth(1, ins), r) and
            (nth(2, ins) >= 2) and
            (nth(2, ins) <= 61) and
            (nth(3, ins) < al_wrap((nth(2, ins) - 1)))):
            nr = (0 if al_num_eq(nth(2, ins), 61) else al_wrap((nth(2, ins) + 3)))
            return xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons([sym("tst-bm"), r, nr, nth(3, ins)], acc))
        elif (al_eq(op, sym("sub-i")) and
            al_equal(nth(1, ins), 16) and
            al_equal(nth(2, ins), r) and
            (not al_num_eq(r, 16)) and
            al_num_eq((nth(3, ins) & 7), 0) and
            pairp(rest) and
            al_eq(head(head(rest)), sym("cmp-i")) and
            al_equal(nth(1, head(rest)), 16) and
            al_num_eq((nth(2, head(rest)) & 7), 0) and
            pairp(tail(rest)) and
            al_eq(head(head(tail(rest))), sym("bcond")) and
            (tail(tail(rest)) is None) and
            al_num_eq((lout & 65536), 0) and
            al_num_eq((xa_be_a64_post_tgt_lin(nth(2, head(tail(rest))), lbl_m, lin, trap_live) & rbit), 0)):
            c2 = head(rest)
            b2 = head(tail(rest))
            return xa_be_a64_post_unscale_insns(None, r, rbit, lout, lbl_m, lin, trap_live, cons(
                b2,
                cons([sym("cmp-i"), 16, (nth(2, c2) >> 3)], cons([sym("sub-i"), 16, r, (nth(3, ins) >> 3)], acc))
            ))
        elif (al_eq(op, sym("orr-bm")) and
            al_equal(nth(1, ins), 16) and
            al_equal(nth(2, ins), r) and
            (not al_num_eq(r, 16)) and
            (nth(3, ins) >= 2) and
            (nth(3, ins) <= 61) and
            (nth(4, ins) < al_wrap((nth(3, ins) - 1))) and
            pairp(rest) and
            al_eq(head(head(rest)), sym("cmp-i")) and
            al_equal(nth(1, head(rest)), 16) and
            al_num_eq((nth(2, head(rest)) & 7), 0) and
            pairp(tail(rest)) and
            al_eq(head(head(tail(rest))), sym("bcond")) and
            (tail(tail(rest)) is None) and
            al_num_eq((lout & 65536), 0) and
            al_num_eq((xa_be_a64_post_tgt_lin(nth(2, head(tail(rest))), lbl_m, lin, trap_live) & rbit), 0)):
            nr = (0 if al_num_eq(nth(3, ins), 61) else al_wrap((nth(3, ins) + 3)))
            c2 = head(rest)
            b2 = head(tail(rest))
            return xa_be_a64_post_unscale_insns(None, r, rbit, lout, lbl_m, lin, trap_live, cons(
                b2,
                cons([sym("cmp-i"), 16, (nth(2, c2) >> 3)], cons([sym("orr-bm"), 16, r, nr, nth(4, ins)], acc))
            ))
        elif ((al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) and al_equal(nth(1, ins), r)):
            if al_num_eq((xa_be_a64_post_tgt_lin(nth(2, ins), lbl_m, lin, trap_live) & rbit), 0):
                return xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(ins, acc))
            else:
                return cons(sym("fail"), None)
        elif ((al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) and
            al_equal(nth(1, ins), r) and
            (nth(2, ins) >= 3)):
            if al_num_eq((xa_be_a64_post_tgt_lin(nth(3, ins), lbl_m, lin, trap_live) & rbit), 0):
                return xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons([op, r, al_wrap((nth(2, ins) - 3)), nth(3, ins)], acc))
            else:
                return cons(sym("fail"), None)
        elif al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r)):
            return cons(sym("done"), xa_append_fast(reverse(acc), xs))
        elif ((al_eq(op, sym("bcond")) or
                al_eq(op, sym("cbz")) or
                al_eq(op, sym("cbnz")) or
                al_eq(op, sym("tbz")) or
                al_eq(op, sym("tbnz"))) and
            al_truthy((
                lambda tgt:
                    (
                        al_bool(al_num_eq((xa_be_a64_post_tgt_lin(tgt, lbl_m, lin, trap_live) & rbit), 0)) and
                        (al_eq(op, sym("bcond")) or al_bool((not al_equal(nth(1, ins), r))))
                    )
            )(xa_be_a64_peep_br_tgt(ins)))):
            return xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(ins, acc))
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r)):
            return xa_be_a64_post_unscale_insns(rest, r, rbit, lout, lbl_m, lin, trap_live, cons(ins, acc))
        else:
            return cons(sym("fail"), None)

# True when block `fwd` has no referenced or non-local label at entry (pure fallthrough from predecessor).
# local
def xa_be_a64_post_pure_ft_p(fwd, ref_m):
    if (fwd is None):
        return True
    elif al_eq(head(head(fwd)), sym("lbl")):
        l = nth(1, head(fwd))
        return (
            (xa_be_a64_post_pure_ft_p(tail(fwd), ref_m) if (not (l in ref_m)) else None)
            if al_truthy(xa_be_a64_peep_local_lbl_p(l))
            else None
        )
    else:
        return True

# Extend unscaled narrow-load compare validation across up to `fuel` pure-fallthrough successor blocks.
# local
def xa_be_a64_post_unscale_chain(rem, r, rbit, lbl_m, lin, ref_m, trap_live, fuel, out_blks):
    if ((rem is None) or (fuel <= 0)):
        return None
    else:
        blk = head(rem)
        bid = nth(0, blk)
        fwd = reverse(nth(1, blk))
        lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((bid + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        )
        if (not al_truthy(xa_be_a64_post_pure_ft_p(fwd, ref_m))):
            return None
        else:
            res = xa_be_a64_post_unscale_insns(fwd, r, rbit, lout, lbl_m, lin, trap_live, None)
            if al_eq(head(res), sym("done")):
                return cons(reverse(cons(tail(res), out_blks)), tail(rem))
            elif (al_eq(head(res), sym("cont")) and al_truthy(nth(6, blk))):
                return xa_be_a64_post_unscale_chain(tail(rem), r, rbit, lbl_m, lin, ref_m, trap_live, al_wrap((fuel - 1)), cons(tail(res), out_blks))
            else:
                return None

# Find `(narrow-load r ...); (ubfm r r 61 60)` inside `fwd`, returning `(pref-rev r . tail)` or nil.
# local
def xa_be_a64_post_find_zld_lsl3(fwd, pref_rev):
    if ((fwd is None) or (tail(fwd) is None)):
        return None
    else:
        i0 = head(fwd)
        i1 = head(tail(fwd))
        if (al_truthy(xa_be_a64_post_narrow_ld_p(head(i0))) and
            al_eq(head(i1), sym("ubfm")) and
            al_truthy((
                lambda r:
                    (
                        al_bool((r >= 0)) and
                        (
                            al_bool((r <= 28)) and
                            (
                                al_equal(nth(1, i1), r) and
                                (al_equal(nth(2, i1), r) and (al_equal(nth(3, i1), 61) and al_equal(nth(4, i1), 60)))
                            )
                        )
                    )
            )(nth(1, i0)))):
            return cons(cons(i0, pref_rev), cons(nth(1, i0), tail(tail(fwd))))
        else:
            return xa_be_a64_post_find_zld_lsl3(tail(fwd), cons(i0, pref_rev))

# Flatten a list of forward instruction lists onto `acc` (reversed).
# local
def xa_be_a64_post_flat_blks(lists, acc):
    if (lists is None):
        return acc
    else:
        return xa_be_a64_post_flat_blks(tail(lists), xa_rev_prepend(head(lists), acc))

# Walk forward basic blocks, applying exact-liveness `cset + and-r/orr-r`, `cset/and-bit + cbz`,
# `cset + tst-r + bcond -> ccmp-i`, and narrow-load `lsl #3` compare/mask unscaling.
# local
def xa_be_a64_post_live_walk(blks, lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, acc, chg):
    if (blks is None):
        return cons(chg, reverse(acc))
    else:
        blk = head(blks)
        bid = nth(0, blk)
        lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((bid + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        )
        b1_in = (0 if (b1_m is None) else (lambda v: (0 if (v is None) else v))(b1_m.get(bid)))
        next_fwd = (reverse(nth(1, head(tail(blks)))) if (al_truthy(nth(6, blk)) and pairp(tail(blks))) else None)
        tr = xa_be_a64_post_rw_blk_tail_ex(nth(1, blk), lout, b1_in, next_fwd, flag_m, tc_m)
        chg1 = (chg if al_truthy(chg) else head(tr))
        fwd = reverse(tail(tr))
        zf = xa_be_a64_post_find_zld_lsl3(fwd, None)
        if (zf is None):
            return xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(fwd, acc), chg1)
        else:
            pref_rev = head(zf)
            r = head(tail(zf))
            tail_2 = tail(tail(zf))
            rbit = xa_be_a64_peep_gbit(r)
            r0 = xa_be_a64_post_unscale_insns(tail_2, r, rbit, lout, lbl_m, lin, trap_live, None)
            if al_eq(head(r0), sym("done")):
                nfwd = xa_append_fast(reverse(pref_rev), tail(r0))
                return xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(nfwd, acc), True)
            elif (al_eq(head(r0), sym("cont")) and al_truthy(nth(6, blk))):
                ch = xa_be_a64_post_unscale_chain(tail(blks), r, rbit, lbl_m, lin, ref_m, trap_live, 16, None)
                if (ch is None):
                    return xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(fwd, acc), chg1)
                else:
                    nfwd0 = xa_append_fast(reverse(pref_rev), tail(r0))
                    acc1 = xa_be_a64_post_flat_blks(head(ch), xa_rev_prepend(nfwd0, acc))
                    return xa_be_a64_post_live_walk(tail(ch), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, acc1, True)
            else:
                return xa_be_a64_post_live_walk(tail(blks), lbl_m, lin, ref_m, flag_m, b1_m, tc_m, trap_live, xa_rev_prepend(fwd, acc), chg1)

# True when `op` is a reg-indexed load/store whose base register is operand 2 (`(op rt base idx ...)`).
# local
def xa_be_a64_post_idx_mem_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        return True
    else:
        return None

# True when `(add-i 16 base disp)` + `i1` is an atomic `x16` base-displacement indexed load/store pair.
# local
def xa_be_a64_post_add16_pair_p(i0, i1):
    return (
        (
            (
                (
                    (
                        al_equal(nth(2, i1), 16) and
                        (
                            al_bool((not al_equal(nth(3, i1), 16))) and
                            (
                                al_bool((not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("str-rb")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("str-rx")) else None))(head(i1))))) or
                                al_bool((not al_equal(nth(1, i1), 16)))
                            )
                        )
                    )
                    if al_truthy(xa_be_a64_post_idx_mem_p(head(i1)))
                    else None
                )
                if al_truthy((
                    lambda b, disp:
                        (
                            al_bool((b >= 0)) and
                            (
                                al_bool((b <= 28)) and
                                (al_bool((not al_num_eq(b, 16))) and (al_bool((disp >= 1)) and al_bool((disp <= 4095))))
                            )
                        )
                )(nth(2, i0), nth(3, i0)))
                else None
            )
            if al_equal(nth(1, i0), 16)
            else None
        )
        if al_eq(head(i0), sym("add-i"))
        else None
    )

# Return the first local label at the start of a block's forward instructions `fwd`, or nil.
# local
def xa_be_a64_post_blk_entry_lbl(fwd):
    if (pairp(fwd) and
        al_eq(head(head(fwd)), sym("lbl")) and
        al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, head(fwd))))):
        return nth(1, head(fwd))
    else:
        return None

# Find the largest block id `>= bid-h` in `bvec[i..n)` that branches to `lh`, or -1.
# local
def xa_be_a64_post_find_max_back(bvec, i, n, lh, best):
    if (i >= n):
        return best
    else:
        succs = nth(4, al_vec_ref(bvec, i))
        nb = (i if (pairp(succs) and al_equal(head(succs), lh)) else best)
        return xa_be_a64_post_find_max_back(bvec, al_wrap((i + 1)), n, lh, nb)

# True when no block outside `[lo .. hi]` has a branch targeting block `target-bid`.
# local
def xa_be_a64_post_only_in_range_p(bvec, i, n, lo, hi, target_bid, lbl_m):
    if (i >= n):
        return True
    elif ((i >= lo) and (i <= hi)):
        return xa_be_a64_post_only_in_range_p(bvec, al_wrap((i + 1)), n, lo, hi, target_bid, lbl_m)
    else:
        succs = nth(4, al_vec_ref(bvec, i))
        sl = (head(succs) if pairp(succs) else None)
        tb = (None if (sl is None) else lbl_m.get(sl))
        if ((not (tb is None)) and al_num_eq(tb, target_bid)):
            return None
        else:
            return xa_be_a64_post_only_in_range_p(bvec, al_wrap((i + 1)), n, lo, hi, target_bid, lbl_m)

# Collect out-of-line cold loop-wrap blocks `k > hi` (no fallthrough entry, only entered from `[lo .. hi]`, e.g. negative-index
# checks) jumping back into `[lo .. hi]`; returns `(ok . cold-bids)` or `(nil . nil)` if any true external entry exists.
# local
def xa_be_a64_post_check_ext_entries(bvec, i, n, lo, hi, lbl_m, cold_acc):
    if (i >= n):
        return cons(True, cold_acc)
    elif ((i >= lo) and (i <= hi)):
        return xa_be_a64_post_check_ext_entries(bvec, al_wrap((i + 1)), n, lo, hi, lbl_m, cold_acc)
    else:
        succs = nth(4, al_vec_ref(bvec, i))
        sl = (head(succs) if pairp(succs) else None)
        tb = (None if (sl is None) else lbl_m.get(sl))
        if ((not (tb is None)) and (tb >= lo) and (tb <= hi)):
            if ((i > hi) and
                (not al_truthy(nth(6, al_vec_ref(bvec, al_wrap((i - 1)))))) and
                al_truthy(xa_be_a64_post_only_in_range_p(bvec, 0, n, lo, hi, i, lbl_m))):
                return xa_be_a64_post_check_ext_entries(bvec, al_wrap((i + 1)), n, lo, hi, lbl_m, cons(i, cold_acc))
            else:
                return cons(None, None)
        else:
            return xa_be_a64_post_check_ext_entries(bvec, al_wrap((i + 1)), n, lo, hi, lbl_m, cold_acc)

# Merge call-freedom and touch/write/exit-live masks of out-of-line cold wrap blocks `cold-bids` into loop summary `sum`.
# local
def xa_be_a64_post_merge_cold_wrap(bvec, cold_bids, lo, hi, lbl_m, lin, trap_live, touch, write, ex_live):
    if (cold_bids is None):
        return [True, touch, write, ex_live]
    else:
        bid = head(cold_bids)
        blk = al_vec_ref(bvec, bid)
        im = xa_be_a64_post_loop_ins_masks(nth(1, blk), touch, write)
        if (not al_truthy(nth(0, im))):
            return [None, 0, 0, 0]
        else:
            el1 = (
                (ex_live | (
                    lambda nb:
                        ((lambda v: (0 if (v is None) else v))(lin.get(nb)) if mapp(lin) else ((lambda v: (0 if (v < 0) else v))(al_vec_ref(lin, nb)) if ((nb >= 0) and (nb < al_len(lin))) else 0))
                )(al_wrap((bid + 1))))
                if al_truthy(nth(6, blk))
                else ex_live
            )
            return xa_be_a64_post_merge_cold_wrap(bvec, tail(cold_bids), lo, hi, lbl_m, lin, trap_live, nth(1, im), nth(2, im), (el1 | nth(5, blk)))

# Scan instructions of one loop block for call-freedom and accumulate `(ok touch write)` masks.
# local
def xa_be_a64_post_loop_ins_masks(insns, touch, write):
    if (insns is None):
        return [True, touch, write]
    else:
        ins = head(insns)
        op = head(ins)
        if (al_eq(op, sym("bl")) or
            al_eq(op, sym("blr")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("svc")) or
            al_eq(op, sym("b-far"))):
            return [None, 0, 0]
        else:
            ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, None)
            u = (ud & 536870911)
            d = ((ud >> 29) & 536870911)
            return xa_be_a64_post_loop_ins_masks(tail(insns), (touch | (u | d)), (write | d))

# Scan loop blocks `[i .. hi]` for call-freedom, reg touch/write masks, and exit live-in mask.
# local
def xa_be_a64_post_loop_summary(bvec, i, hi, lo, lbl_m, lin, trap_live, touch, write, ex_live):
    if (i > hi):
        return [True, touch, write, ex_live]
    else:
        blk = al_vec_ref(bvec, i)
        im = xa_be_a64_post_loop_ins_masks(nth(1, blk), touch, write)
        if (not al_truthy(nth(0, im))):
            return [None, 0, 0, 0]
        else:
            succs = nth(4, blk)
            sl = (head(succs) if pairp(succs) else None)
            tb = (None if (sl is None) else lbl_m.get(sl))
            el1 = (ex_live if (sl is None) else (ex_live if ((not (tb is None)) and (tb >= lo) and (tb <= hi)) else (ex_live | xa_be_a64_post_tgt_lin(sl, lbl_m, lin, trap_live))))
            el2 = (
                (el1 | (
                    lambda nb:
                        ((lambda v: (0 if (v is None) else v))(lin.get(nb)) if mapp(lin) else ((lambda v: (0 if (v < 0) else v))(al_vec_ref(lin, nb)) if ((nb >= 0) and (nb < al_len(lin))) else 0))
                )(al_wrap((hi + 1))))
                if (al_num_eq(i, hi) and al_truthy(nth(6, blk)))
                else (el1 | nth(5, blk))
            )
            return xa_be_a64_post_loop_summary(bvec, al_wrap((i + 1)), hi, lo, lbl_m, lin, trap_live, nth(1, im), nth(2, im), el2)

# Build list of free caller-saved scratch registers in `{15..8}` absent from `busy`.
# local
def xa_be_a64_post_free_regs(r, busy, acc):
    if (r > 15):
        return acc
    else:
        return xa_be_a64_post_free_regs(al_wrap((r + 1)), busy, (cons(r, acc) if al_num_eq((busy & al_wrap((1 << (r & 63)))), 0) else acc))

# Prove `x16` is dead across the remainder of a basic block `tail` given exact block live-out `lout`.
def xa_be_a64_post_x16_dead_blk_p(tail_2, lout):
    if (tail_2 is None):
        return al_bool(al_num_eq((lout & 65536), 0))
    else:
        ins = head(tail_2)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_kills_gpr_p(ins, 16)):
            return True
        elif (al_eq(op, sym("b")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("brk"))):
            return xa_be_a64_post_x16_dead_blk_p(tail(tail_2), lout)
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz"))):
            if al_equal(nth(1, ins), 16):
                return None
            else:
                return xa_be_a64_post_x16_dead_blk_p(tail(tail_2), lout)
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, 16)):
            return xa_be_a64_post_x16_dead_blk_p(tail(tail_2), lout)
        else:
            return None

# Collect loop-invariant `(base . disp)` pairs inside `fwd` eligible for hoisting into `free-rs`.
# local
def xa_be_a64_post_collect_a16(fwd, lout, lwrite, free_rs, pm, hoists):
    if ((fwd is None) or (tail(fwd) is None) or (free_rs is None)):
        return [pm, hoists, free_rs]
    else:
        i0 = head(fwd)
        i1 = head(tail(fwd))
        tail_2 = tail(tail(fwd))
        if (al_truthy(xa_be_a64_post_add16_pair_p(i0, i1)) and
            al_truthy((lambda b: al_bool(al_num_eq((lwrite & al_wrap((1 << (b & 63)))), 0)))(nth(2, i0))) and
            al_truthy(xa_be_a64_post_x16_dead_blk_p(tail_2, lout))):
            key = cons(nth(2, i0), nth(3, i0))
            if (key in pm):
                return xa_be_a64_post_collect_a16(tail_2, lout, lwrite, free_rs, pm, hoists)
            else:
                rf = head(free_rs)
                return xa_be_a64_post_collect_a16(tail_2, lout, lwrite, tail(free_rs), map_put(pm, key, rf), cons([sym("add-i"), rf, nth(2, i0), nth(3, i0)], hoists))
        else:
            return xa_be_a64_post_collect_a16(tail(fwd), lout, lwrite, free_rs, pm, hoists)

# Collect hoistable `(base . disp)` pairs across loop blocks `[i .. hi]`.
# local
def xa_be_a64_post_collect_loop_a16(bvec, i, hi, lbl_m, lin, trap_live, lwrite, free_rs, pm, hoists):
    if ((i > hi) or (free_rs is None)):
        return cons(pm, reverse(hoists))
    else:
        blk = al_vec_ref(bvec, i)
        lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((i + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        )
        r = xa_be_a64_post_collect_a16(reverse(nth(1, blk)), lout, lwrite, free_rs, pm, hoists)
        return xa_be_a64_post_collect_loop_a16(bvec, al_wrap((i + 1)), hi, lbl_m, lin, trap_live, lwrite, nth(2, r), nth(0, r), nth(1, r))

# Rewrite hoisted `(add-i 16 base disp); (op rt 16 idx ...)` pairs in `fwd` to `(op rt rf idx ...)`,
# verifying `x16` is dead after each individual rewritten site so live `x16` consumers are never broken.
# local
def xa_be_a64_post_rw_a16(fwd, lout, pm, acc):
    if (fwd is None):
        return reverse(acc)
    elif (tail(fwd) is None):
        return reverse(cons(head(fwd), acc))
    else:
        i0 = head(fwd)
        i1 = head(tail(fwd))
        tail_2 = tail(tail(fwd))
        if (al_truthy(xa_be_a64_post_add16_pair_p(i0, i1)) and
            al_truthy(xa_be_a64_post_x16_dead_blk_p(tail_2, lout))):
            rf = pm.get(cons(nth(2, i0), nth(3, i0)))
            if (rf is None):
                return xa_be_a64_post_rw_a16(tail(fwd), lout, pm, cons(i0, acc))
            else:
                ni1 = cons(head(i1), cons(nth(1, i1), cons(rf, tail(tail(tail(i1))))))
                return xa_be_a64_post_rw_a16(tail_2, lout, pm, cons(ni1, acc))
        else:
            return xa_be_a64_post_rw_a16(tail(fwd), lout, pm, cons(i0, acc))

# Emit rewritten loop blocks `[i .. hi]` onto reversed `acc`, passing each block's exact `lout` for per-site `x16` safety.
# local
def xa_be_a64_post_emit_hoisted_loop(bvec, i, hi, lbl_m, lin, trap_live, pm, acc):
    if (i > hi):
        return acc
    else:
        blk = al_vec_ref(bvec, i)
        lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((i + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        )
        nfwd = xa_be_a64_post_rw_a16(reverse(nth(1, blk)), lout, pm, None)
        return xa_be_a64_post_emit_hoisted_loop(bvec, al_wrap((i + 1)), hi, lbl_m, lin, trap_live, pm, xa_rev_prepend(nfwd, acc))

# Walk block vector `bvec[i..n)`, hoisting loop-invariant `(add-i 16 base disp)` out of call-free single-entry loops
# into dead caller-saved registers `x8..x15` right before the loop header label (0 privileged AIR ops, 100% GC-safe).
# local
def xa_be_a64_post_hoist_loop_walk(bvec, i, n, lbl_m, lin, trap_live, acc, chg):
    if (i >= n):
        return cons(chg, reverse(acc))
    else:
        blk = al_vec_ref(bvec, i)
        fwd = reverse(nth(1, blk))
        lh = (
            xa_be_a64_post_blk_entry_lbl(fwd)
            if ((i > 0) and al_truthy(nth(6, al_vec_ref(bvec, al_wrap((i - 1))))))
            else None
        )
        hi = (-1 if (lh is None) else xa_be_a64_post_find_max_back(bvec, i, n, lh, -1))
        ext = (
            cons(None, None)
            if (hi < i)
            else xa_be_a64_post_check_ext_entries(bvec, 0, n, i, hi, lbl_m, None)
        )
        if (not al_truthy(head(ext))):
            return xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(fwd, acc), chg)
        else:
            sum0 = xa_be_a64_post_loop_summary(bvec, i, hi, i, lbl_m, lin, trap_live, 0, 0, 0)
            sum_2 = (
                xa_be_a64_post_merge_cold_wrap(bvec, tail(ext), i, hi, lbl_m, lin, trap_live, nth(1, sum0), nth(2, sum0), nth(3, sum0))
                if al_truthy(nth(0, sum0))
                else sum0
            )
            free_rs = (
                xa_be_a64_post_free_regs(8, (nth(1, sum_2) | nth(3, sum_2)), None)
                if al_truthy(nth(0, sum_2))
                else None
            )
            if (free_rs is None):
                return xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(fwd, acc), chg)
            else:
                hc = xa_be_a64_post_collect_loop_a16(bvec, i, hi, lbl_m, lin, trap_live, nth(2, sum_2), free_rs, {}, None)
                pm = head(hc)
                hoists = tail(hc)
                if (hoists is None):
                    return xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(fwd, acc), chg)
                else:
                    acc1 = xa_be_a64_post_emit_hoisted_loop(bvec, i, hi, lbl_m, lin, trap_live, pm, xa_rev_prepend(hoists, acc))
                    return xa_be_a64_post_hoist_loop_walk(bvec, al_wrap((hi + 1)), n, lbl_m, lin, trap_live, acc1, True)

# True when `xs` contains an indirect branch (`br`) or any non-local label after function entry (e.g. jump-table targets `xjtb_*`).
# local
def xa_be_a64_post_unsafe_cfg_p(xs, first_p):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("br")):
            return True
        elif (al_eq(op, sym("lbl")) and
            (not al_truthy(first_p)) and
            (not al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins))))):
            return True
        else:
            return xa_be_a64_post_unsafe_cfg_p(tail(xs), None)

# True when `xs` holds a `cbz`/`cbnz` on `r` within `fuel` steps of a preceding `cset r` or 1-bit `and-bm r`.
# local
def xa_be_a64_post_near_cbz_p(xs, r, fuel):
    if ((xs is None) or (fuel <= 0)):
        return None
    elif al_truthy((
        lambda op:
            ((al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) and al_equal(nth(1, head(xs)), r))
    )(head(head(xs)))):
        return True
    elif al_eq(head(head(xs)), sym("lbl")):
        return None
    else:
        return xa_be_a64_post_near_cbz_p(tail(xs), r, al_wrap((fuel - 1)))

# Zero-alloc prescan for liveness-dependent post-RA rewrites (`cset`/`and-bm(1-bit)` before `cbz`/`cbnz`/`tst-r`/`and-r`/`orr-r`,
# narrow-ld + `lsl #3`, or `add-i 16` + indexed mem).
def xa_be_a64_peep_has_post_live_p(xs):
    if ((xs is None) or (tail(xs) is None)):
        return None
    elif al_truthy((
        lambda i0, i1:
            al_or(
                (
                    (
                        True
                        if (al_eq(head(i0), sym("cset")) and
                            (al_eq(head(i1), sym("tst-r")) or
                                al_eq(head(i1), sym("and-r")) or
                                al_eq(head(i1), sym("orr-r"))))
                        else xa_be_a64_post_near_cbz_p(tail(xs), nth(1, i0), 5)
                    )
                    if (al_eq(head(i0), sym("cset")) or (al_eq(head(i0), sym("and-bm")) and al_equal(nth(4, i0), 0)))
                    else None
                ),
                lambda: al_or(
                    (
                        (
                            al_eq(head(i1), sym("ubfm")) and
                            (
                                al_equal(nth(1, i0), nth(1, i1)) and
                                (al_equal(nth(1, i1), nth(2, i1)) and (al_equal(nth(3, i1), 61) and al_equal(nth(4, i1), 60)))
                            )
                        )
                        if al_truthy(xa_be_a64_post_narrow_ld_p(head(i0)))
                        else None
                    ),
                    lambda: al_or(
                        (
                            (lambda __xar_k: (True if al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("and-r")) or al_equal(__xar_k, sym("orr-r")) or al_equal(__xar_k, sym("eor-r")) or al_equal(__xar_k, sym("cmp-r")) or al_equal(__xar_k, sym("tst-r")) else None))(head(i1))
                            if (al_eq(head(i0), sym("ubfm")) or al_eq(head(i0), sym("sbfm")))
                            else None
                        ),
                        lambda: xa_be_a64_post_add16_pair_p(i0, i1)
                    )
                )
            )
    )(head(xs), head(tail(xs)))):
        return True
    else:
        return xa_be_a64_peep_has_post_live_p(tail(xs))

# True when `xs` contains at least one `(cset ...)` followed by `and-r`, `orr-r`, or `tst-r` (gate for cross-block `b1` solve).
# local
def xa_be_a64_post_has_cset_b1_p(xs):
    if ((xs is None) or (tail(xs) is None)):
        return None
    elif (al_eq(head(head(xs)), sym("cset")) and
        al_truthy((
            lambda op1:
                (al_eq(op1, sym("and-r")) or (al_eq(op1, sym("orr-r")) or al_eq(op1, sym("tst-r"))))
        )(head(head(tail(xs)))))):
        return True
    else:
        return xa_be_a64_post_has_cset_b1_p(tail(xs))

# Walk block vector `bvec[i..n)`, sharing `(add-i 16 idx 11)` across multi-array indexed vector ops per block.
# local
def xa_be_a64_post_share_idx11_walk(bvec, i, n, lbl_m, lin, trap_live, acc, chg):
    if (i >= n):
        return cons(chg, reverse(acc))
    else:
        blk = al_vec_ref(bvec, i)
        lout = xa_be_a64_peep_blk_live_out(
            nth(4, blk),
            nth(5, blk),
            nth(6, blk),
            al_wrap((i + 1)),
            lbl_m,
            lin,
            trap_live,
            None
        )
        r = xa_be_a64_post_share_idx11_blk(reverse(nth(1, blk)), lout, None, None)
        return xa_be_a64_post_share_idx11_walk(bvec, al_wrap((i + 1)), n, lbl_m, lin, trap_live, xa_rev_prepend(tail(r), acc), (chg if al_truthy(chg) else head(r)))

# True when `xs` holds at least one `(add-i 16 _ 11)` instruction (fast zero-alloc gate for multi-array idx11 sharing).
# local
def xa_be_a64_post_has_add11_p(xs):
    if (xs is None):
        return None
    elif (al_eq(head(head(xs)), sym("add-i")) and
        al_equal(nth(1, head(xs)), 16) and
        al_equal(nth(3, head(xs)), 11)):
        return True
    else:
        return xa_be_a64_post_has_add11_p(tail(xs))

# Collect external `xfn_*` tail-call targets in `xs` into a conservative `call-use-m` (`x0..x11` live; `x12..x15` never AArch64 ABI args).
# local
def xa_be_a64_post_tc_use_map(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        if (al_eq(op, sym("b")) and
            stringp(nth(1, ins)) and
            al_truthy(xa_be_a64_str_pfx_p(nth(1, ins), "xfn_"))):
            return xa_be_a64_post_tc_use_map(tail(xs), map_put(m, nth(1, ins), 4095))
        else:
            return xa_be_a64_post_tc_use_map(tail(xs), m)

# Run GC-root-safe backward-liveness post-RA pass (skips functions with local `adr-lbl`, `br`, or non-entry non-local labels such as `xjtb_*`):
# applies `cset`/`and-bit` fusion, `cset + tst-r -> ccmp-i`, narrow-load `lsl #3` unscaling, call-free loop `(add-i 16 base disp)` hoisting,
# and multi-array `(add-i 16 idx 11)` intra-block sharing.
def xa_be_a64_peep_post_live_ex(ir, ref_m, flag_m):
    if al_truthy(xa_be_a64_post_unsafe_cfg_p(ir, True)):
        return ir
    else:
        tc_m0 = xa_be_a64_post_tc_use_map(ir, {})
        tc_m = (tc_m0 if (al_len(tc_m0) > 0) else None)
        sp = xa_be_a64_peep_split_blks_ex(ir, 0, None, None, None, 0, 0, 477630463, 477626369, tc_m, True, None, {}, None)
        rev_blks = nth(0, sp)
        lbl_m = nth(1, sp)
        has_ladr = nth(2, sp)
        if al_truthy(has_ladr):
            return ir
        else:
            lin = xa_be_a64_peep_live_solve(rev_blks, lbl_m, {}, 477626369, tc_m, 32)
            fwd_blks = reverse(rev_blks)
            bv0 = xa_air_list_to_vec(fwd_blks)
            b1_m = (
                xa_be_a64_post_b1_solve(bv0, lbl_m, map_put({}, 0, 0), 32)
                if al_truthy(xa_be_a64_post_has_cset_b1_p(ir))
                else None
            )
            res = xa_be_a64_post_live_walk(fwd_blks, lbl_m, lin, ref_m, flag_m, b1_m, tc_m, 477626369, None, None)
            ir1 = (tail(res) if al_truthy(head(res)) else ir)
            bvec = (
                (
                    lambda sp2:
                        (
                            None
                            if al_truthy(nth(2, sp2))
                            else [
                                xa_air_list_to_vec(reverse(nth(0, sp2))),
                                nth(1, sp2),
                                xa_be_a64_peep_live_solve(nth(0, sp2), nth(1, sp2), {}, 477626369, tc_m, 32)
                            ]
                        )
                )(xa_be_a64_peep_split_blks_ex(ir1, 0, None, None, None, 0, 0, 477630463, 477626369, tc_m, True, None, {}, None))
                if al_truthy(head(res))
                else [bv0, lbl_m, lin]
            )
            if (bvec is None):
                return ir1
            else:
                hr = xa_be_a64_post_hoist_loop_walk(nth(0, bvec), 0, al_len(nth(0, bvec)), nth(1, bvec), nth(2, bvec), 477626369, None, None)
                ir2 = (tail(hr) if al_truthy(head(hr)) else ir1)
                if (not al_truthy(xa_be_a64_post_has_add11_p(ir2))):
                    return ir2
                else:
                    bv2 = (
                        (
                            lambda sp3:
                                (
                                    None
                                    if al_truthy(nth(2, sp3))
                                    else [
                                        xa_air_list_to_vec(reverse(nth(0, sp3))),
                                        nth(1, sp3),
                                        xa_be_a64_peep_live_solve(nth(0, sp3), nth(1, sp3), {}, 477626369, tc_m, 32)
                                    ]
                                )
                        )(xa_be_a64_peep_split_blks_ex(ir2, 0, None, None, None, 0, 0, 477630463, 477626369, tc_m, True, None, {}, None))
                        if al_truthy(head(hr))
                        else bvec
                    )
                    if (bv2 is None):
                        return ir2
                    else:
                        sr = xa_be_a64_post_share_idx11_walk(nth(0, bv2), 0, al_len(nth(0, bv2)), nth(1, bv2), nth(2, bv2), 477626369, None, None)
                        if al_truthy(head(sr)):
                            return tail(sr)
                        else:
                            return ir2

# Backward-compatible wrapper around `xa-be-a64-peep-post-live-ex` with empty `flag-m`.
def xa_be_a64_peep_post_live(ir, ref_m):
    return xa_be_a64_peep_post_live_ex(ir, ref_m, None)

# Save the 15 reentrant TC slots into `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_save` helper.
# local
def xa_be_a64_tramp_save_tc_x9(specs, acc):
    if (specs is None):
        return cons([sym("ret")], acc)
    else:
        sp = head(specs)
        tc_off = nth(0, sp)
        rel = al_wrap((nth(1, sp) - 288))
        reset_val = nth(2, sp)
        a1 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, tc_off, 17, acc)
        a2 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 9, rel, 17, a1)
        a3 = (
            a2
            if (reset_val is None)
            else xa_be_a64_emit_store_off_onto(
                sym("x"),
                16,
                28,
                tc_off,
                17,
                xa_be_a64_emit_imm64_onto(16, reset_val, a2)
            )
        )
        return xa_be_a64_tramp_save_tc_x9(tail(specs), a3)

# Restore the 15 reentrant TC slots from `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_rest` helper.
# local
def xa_be_a64_tramp_rest_tc_x9(specs, acc):
    if (specs is None):
        return cons([sym("ret")], acc)
    else:
        sp = head(specs)
        tc_off = nth(0, sp)
        rel = al_wrap((nth(1, sp) - 288))
        __th_1 = acc
        __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 9, rel, 17, __th_1)
        __th_3 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, tc_off, 17, __th_2)
        return xa_be_a64_tramp_rest_tc_x9(tail(specs), __th_3)

# Emit once-per-object shared AArch64 export-c TC save/restore helpers (`x9 = sp + base + 288`).
def xa_be_a64_tramp_shared_helpers():
    specs = xa_be_a64_tramp_tc_specs()
    __th_1 = xa_be_a64_tramp_save_tc_x9(specs, [[sym("lbl"), "__xa_a64_tramp_tc_save"]])
    __th_2 = cons([sym("lbl"), "__xa_a64_tramp_tc_rest"], __th_1)
    __th_3 = xa_be_a64_tramp_rest_tc_x9(specs, __th_2)
    return reverse(__th_3)

# Emit inline or outlined AArch64 15-slot TC save onto `acc`.
def xa_be_a64_tramp_save_tc_opt(tc_specs, base, out_p, acc):
    if al_truthy(out_p):
        return cons(
            [sym("bl"), "__xa_a64_tramp_tc_save"],
            xa_be_a64_emit_add_off_onto(9, 31, al_wrap((base + 288)), 17, acc)
        )
    else:
        return xa_be_a64_tramp_save_tc_loop(tc_specs, base, acc)

# Emit inline or outlined AArch64 15-slot TC restore onto `acc`.
def xa_be_a64_tramp_rest_tc_opt(tc_specs, base, out_p, acc):
    if al_truthy(out_p):
        return cons(
            [sym("bl"), "__xa_a64_tramp_tc_rest"],
            xa_be_a64_emit_add_off_onto(9, 31, al_wrap((base + 288)), 17, acc)
        )
    else:
        return xa_be_a64_tramp_restore_tc_loop(tc_specs, base, acc)

