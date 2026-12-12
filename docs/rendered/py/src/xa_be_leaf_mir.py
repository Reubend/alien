# [Alien pure view (python) | 49 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# May x86-64 MIR instruction ins write OR leave undefined any EFLAGS bit? An explicit allowlist of non-writers
# answers nil; every other opcode (every shift and rotate with any count form, ALU, compare, test, multiply,
# divide, bit scan, ucomisd, call, syscall, and any unknown or future opcode) answers t. Labels are not classified.
def xa_be_x64_leaf_flags_may_write_p(ins):
    op = (head(ins) if pairp(ins) else None)
    return al_bool((not (numberp(op) and
        al_truthy(xa_be_x64_leaf_in_p(
            op,
            [
                1,
                2,
                3,
                4,
                14,
                16,
                38,
                39,
                40,
                41,
                42,
                43,
                44,
                45,
                51,
                52,
                56,
                62,
                76,
                79,
                80,
                94,
                95,
                96,
                114,
                115,
                120,
                135,
                136,
                138,
                140,
                141,
                142,
                143,
                144,
                145,
                148,
                187,
                188,
                196,
                197,
                207,
                245,
                246,
                247,
                248
            ]
        )))))

# May AArch64 MIR instruction ins write OR leave undefined any NZCV bit? Explicit non-writer allowlist (literal
# opcode names, never a suffix match); `adds-*`, `subs-*`, `cmp-*`, `cmn-*`, `tst-*` (including `tst-bm` and
# `tst-bm0`), `ccmp-i`, `fcmp-d`, every multiply / divide, every call and every unknown op answer t.
def xa_be_a64_leaf_nzcv_may_write_p(ins):
    op = (head(ins) if pairp(ins) else None)
    return al_bool((not (symbolp(op) and
        al_truthy(xa_be_x64_leaf_in_p(
            op,
            [
                sym("nop"),
                sym("movz"),
                sym("movn"),
                sym("movk"),
                sym("mov-rr"),
                sym("neg-r"),
                sym("mvn-r"),
                sym("clz"),
                sym("rbit"),
                sym("rev"),
                sym("rev32"),
                sym("add-i"),
                sym("sub-i"),
                sym("add-i12"),
                sym("sub-i12"),
                sym("ror-i32"),
                sym("ubfm"),
                sym("sbfm"),
                sym("and-bm"),
                sym("orr-bm"),
                sym("eor-bm"),
                sym("and-bm0"),
                sym("orr-bm0"),
                sym("eor-bm0"),
                sym("add-r"),
                sym("sub-r"),
                sym("and-r"),
                sym("bic-r"),
                sym("orr-r"),
                sym("orn-r"),
                sym("eor-r"),
                sym("add-r-lsl"),
                sym("add-r-lsr"),
                sym("add-r-asr"),
                sym("sub-r-lsl"),
                sym("sub-r-lsr"),
                sym("sub-r-asr"),
                sym("and-r-lsl"),
                sym("and-r-lsr"),
                sym("and-r-asr"),
                sym("orr-r-lsl"),
                sym("orr-r-lsr"),
                sym("orr-r-asr"),
                sym("eor-r-lsl"),
                sym("eor-r-lsr"),
                sym("eor-r-asr"),
                sym("lslv"),
                sym("lsrv"),
                sym("asrv"),
                sym("rorv"),
                sym("rorv32"),
                sym("csel"),
                sym("csinc"),
                sym("csinv"),
                sym("csneg"),
                sym("cset"),
                sym("ldr-x"),
                sym("str-x"),
                sym("ldr-w"),
                sym("str-w"),
                sym("ldrsw-x"),
                sym("ldr-h"),
                sym("str-h"),
                sym("ldrsh-x"),
                sym("ldr-b"),
                sym("str-b"),
                sym("ldrsb-x"),
                sym("ldr-d"),
                sym("str-d"),
                sym("ldr-s"),
                sym("str-s"),
                sym("ldur-x"),
                sym("stur-x"),
                sym("ldur-w"),
                sym("stur-w"),
                sym("ldursw-x"),
                sym("ldur-h"),
                sym("stur-h"),
                sym("ldursh-x"),
                sym("ldur-b"),
                sym("stur-b"),
                sym("ldursb-x"),
                sym("ldur-d"),
                sym("stur-d"),
                sym("ldur-s"),
                sym("stur-s"),
                sym("ldr-rx"),
                sym("str-rx"),
                sym("ldr-rw"),
                sym("str-rw"),
                sym("ldr-rh"),
                sym("str-rh"),
                sym("ldr-rb"),
                sym("str-rb"),
                sym("ldrsw-rx"),
                sym("ldrsh-rx"),
                sym("ldrsb-rx"),
                sym("ldr-rd"),
                sym("str-rd"),
                sym("ldr-rs"),
                sym("str-rs"),
                sym("ldp-off"),
                sym("stp-off"),
                sym("fcvt-ds"),
                sym("fcvt-sd")
            ]
        )))))

# Index every label of the code vector: label -> instruction index.
def xa_be_leaf_mir_labels(code, i, lbl_op, m):
    if (i >= al_len(code)):
        return m
    else:
        ins = al_vec_ref(code, i)
        return xa_be_leaf_mir_labels(code, al_wrap((i + 1)), lbl_op, (map_put(m, nth(1, ins), i) if (pairp(ins) and al_equal(head(ins), lbl_op)) else m))

# Map every label to the list of indices of the branches naming it (tpos-fn gives a branch's label position).
def xa_be_leaf_mir_preds(code, i, isa, m):
    if (i >= al_len(code)):
        return m
    else:
        ins = al_vec_ref(code, i)
        l = xa_be_leaf_mir_br_lbl(ins, isa)
        return xa_be_leaf_mir_preds(code, al_wrap((i + 1)), isa, (m if (l is None) else map_put(m, l, cons(i, (m.get(l) if (l in m) else None)))))

# The label a direct branch names, or nil (x86-64 `jcc`/`jmp`; AArch64 `b`, `bcond`, `cbz`/`cbnz`, `tbz`/`tbnz`).
def xa_be_leaf_mir_br_lbl(ins, isa):
    if (not pairp(ins)):
        return None
    elif al_equal(isa, "x86-64"):
        if al_truthy(xa_be_x64_leaf_in_p(head(ins), [5, 6])):
            return nth(2, ins)
        elif al_truthy(xa_be_x64_leaf_in_p(head(ins), [7, 8])):
            return nth(1, ins)
        else:
            return None
    elif al_eq(head(ins), sym("b")):
        return nth(1, ins)
    elif al_truthy(xa_be_x64_leaf_in_p(head(ins), [sym("bcond"), sym("cbz"), sym("cbnz")])):
        return nth(2, ins)
    elif al_truthy(xa_be_x64_leaf_in_p(head(ins), [sym("tbz"), sym("tbnz")])):
        return nth(3, ins)
    else:
        return None

# True when instruction ins ends straight-line flow (no fallthrough): x86-64 `ret`/`jmp`, AArch64 `ret`/`b`.
def xa_be_leaf_mir_term_p(ins, isa):
    return (
        (
            xa_be_x64_leaf_in_p(head(ins), [21, 7, 8])
            if al_equal(isa, "x86-64")
            else xa_be_x64_leaf_in_p(head(ins), [sym("ret"), sym("b")])
        )
        if pairp(ins)
        else None
    )

# True when ins is alignment padding (x86-64 `align16` forms).
def xa_be_leaf_mir_pad_p(ins):
    return (xa_be_x64_leaf_in_p(head(ins), [51, 191]) if pairp(ins) else None)

# Index of the instruction before i that can fall through into i (skipping padding), or -1 when none does.
def xa_be_leaf_mir_fall_pred(code, i, isa):
    if (i < 1):
        return -1
    elif al_truthy(xa_be_leaf_mir_pad_p(al_vec_ref(code, al_wrap((i - 1))))):
        return xa_be_leaf_mir_fall_pred(code, al_wrap((i - 1)), isa)
    elif al_truthy(xa_be_leaf_mir_term_p(al_vec_ref(code, al_wrap((i - 1))), isa)):
        return -1
    else:
        return al_wrap((i - 1))

# True when x86-64 MIR ins is legal in a prefix range: GPR ALU / move / flag / shift, bswap, bsf/bsr, mul/imul,
# cqo, labels, padding, control flow, and the whitelisted GPR spill / reload of a private rbp slot (the clone body
# reaches rbp only through descriptor spill slots). Any FPR/SIMD use, other memory access (rt_val_t too), division,
# feature-gated `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
def xa_be_x64_leaf_pre_ins_p(ins):
    return (
        al_or(
            xa_be_x64_leaf_in_p(
                head(ins),
                [
                    0,
                    1,
                    4,
                    5,
                    6,
                    7,
                    8,
                    10,
                    11,
                    12,
                    13,
                    14,
                    21,
                    22,
                    23,
                    24,
                    25,
                    26,
                    27,
                    28,
                    29,
                    30,
                    31,
                    32,
                    33,
                    34,
                    35,
                    36,
                    37,
                    51,
                    52,
                    56,
                    57,
                    58,
                    61,
                    62,
                    63,
                    64,
                    67,
                    76,
                    77,
                    78,
                    137,
                    138,
                    139,
                    140,
                    141,
                    145,
                    148,
                    163,
                    183,
                    191,
                    207
                ]
            ),
            lambda: (
                (al_equal(head(ins), 2) and al_equal(nth(2, ins), 5)) or
                (al_equal(head(ins), 3) and al_equal(nth(1, ins), 5))
            )
        )
        if pairp(ins)
        else None
    )

# True when AArch64 MIR ins is legal in a prefix range: GPR ALU / move / flag ops, rbit, clz, rev, smulh / umulh,
# mul / madd / msub, labels and control flow. FP, memory, division and every unknown op are NON_PRE.
def xa_be_a64_leaf_pre_ins_p(ins):
    return (
        xa_be_x64_leaf_in_p(
            head(ins),
            [
                sym("lbl"),
                sym("nop"),
                sym("ret"),
                sym("b"),
                sym("bcond"),
                sym("cbz"),
                sym("cbnz"),
                sym("tbz"),
                sym("tbnz"),
                sym("movz"),
                sym("movn"),
                sym("movk"),
                sym("mov-rr"),
                sym("neg-r"),
                sym("mvn-r"),
                sym("clz"),
                sym("rbit"),
                sym("rev"),
                sym("rev32"),
                sym("add-i"),
                sym("sub-i"),
                sym("add-i12"),
                sym("sub-i12"),
                sym("ror-i32"),
                sym("ror-i64"),
                sym("ubfm"),
                sym("sbfm"),
                sym("and-bm"),
                sym("orr-bm"),
                sym("eor-bm"),
                sym("and-bm0"),
                sym("orr-bm0"),
                sym("eor-bm0"),
                sym("add-r"),
                sym("sub-r"),
                sym("and-r"),
                sym("bic-r"),
                sym("orr-r"),
                sym("orn-r"),
                sym("eor-r"),
                sym("mul"),
                sym("smulh"),
                sym("umulh"),
                sym("lslv"),
                sym("lsrv"),
                sym("asrv"),
                sym("rorv"),
                sym("rorv32"),
                sym("madd"),
                sym("msub"),
                sym("add-r-lsl"),
                sym("add-r-lsr"),
                sym("add-r-asr"),
                sym("sub-r-lsl"),
                sym("sub-r-lsr"),
                sym("sub-r-asr"),
                sym("and-r-lsl"),
                sym("and-r-lsr"),
                sym("and-r-asr"),
                sym("orr-r-lsl"),
                sym("orr-r-lsr"),
                sym("orr-r-asr"),
                sym("eor-r-lsl"),
                sym("eor-r-lsr"),
                sym("eor-r-asr"),
                sym("adds-r"),
                sym("subs-r"),
                sym("adds-i"),
                sym("subs-i"),
                sym("adds-i12"),
                sym("subs-i12"),
                sym("cmp-i"),
                sym("cmn-i"),
                sym("cmp-i12"),
                sym("cmn-i12"),
                sym("tst-bm"),
                sym("tst-bm0"),
                sym("cmp-r"),
                sym("cmp-r-asr63"),
                sym("tst-r"),
                sym("cmp-r-lsl"),
                sym("cmp-r-lsr"),
                sym("cmp-r-asr"),
                sym("tst-r-lsl"),
                sym("tst-r-lsr"),
                sym("tst-r-asr"),
                sym("ccmp-i"),
                sym("csel"),
                sym("csinc"),
                sym("csinv"),
                sym("csneg"),
                sym("cset")
            ]
        )
        if pairp(ins)
        else None
    )

# Forward OR fixpoint of `touched` (a NON_PRE instruction executed) over the clone CFG from the entry (index 0,
# synthetic incoming `false`). Fails ('fail) when a branch to the bailout label is reachable with touched = t, so
# no NON_PRE instruction is ever hoisted across a cut; returns t otherwise.
def xa_be_leaf_prefix_ok_p(code, isa, bail):
    lbls = xa_be_leaf_mir_labels(code, 0, (0 if al_equal(isa, "x86-64") else sym("lbl")), {})
    return xa_be_leaf_prefix_wl(code, isa, bail, lbls, [cons(0, None)], {})

# Worklist over (index . touched) entry states; st maps a block-start index to the joined touched state seen.
def xa_be_leaf_prefix_wl(code, isa, bail, lbls, wl, st):
    if (wl is None):
        return True
    else:
        i = head(head(wl))
        tin = tail(head(wl))
        old = (st.get(i) if (i in st) else sym("none"))
        if (al_equal(old, True) or (al_equal(old, None) and (tin is None))):
            return xa_be_leaf_prefix_wl(code, isa, bail, lbls, tail(wl), st)
        else:
            r = xa_be_leaf_prefix_blk(code, isa, bail, lbls, al_wrap((i + 1)), (tin if al_truthy(tin) else al_equal(old, True)), tail(wl))
            if al_eq(r, sym("fail")):
                return None
            else:
                return xa_be_leaf_prefix_wl(code, isa, bail, lbls, r, map_put(st, i, (tin if al_truthy(tin) else al_equal(old, True))))

# Walk straight-line code from i with touched state tin, pushing successor states; 'fail at a touched bailout.
def xa_be_leaf_prefix_blk(code, isa, bail, lbls, i, tin, wl):
    if (i >= al_len(code)):
        return wl
    else:
        ins = al_vec_ref(code, i)
        l = xa_be_leaf_mir_br_lbl(ins, isa)
        lbl_p = (pairp(ins) and al_equal(head(ins), (0 if al_equal(isa, "x86-64") else sym("lbl"))))
        t1 = (
            tin
            if al_truthy(tin)
            else al_bool((not al_truthy((xa_be_x64_leaf_pre_ins_p(ins) if al_equal(isa, "x86-64") else xa_be_a64_leaf_pre_ins_p(ins)))))
        )
        if (al_truthy(lbl_p) and (i > 0)):
            return cons(cons(i, tin), wl)
        elif (al_equal(l, bail) and al_truthy(tin)):
            return sym("fail")
        elif al_truthy(xa_be_leaf_mir_term_p(ins, isa)):
            if ((l is None) or al_equal(l, bail)):
                return wl
            elif (l in lbls):
                return cons(cons(lbls.get(l), tin), wl)
            else:
                return sym("fail")
        elif ((not (l is None)) and (not al_equal(l, bail))):
            if (l in lbls):
                return xa_be_leaf_prefix_blk(code, isa, bail, lbls, al_wrap((i + 1)), t1, cons(cons(lbls.get(l), tin), wl))
            else:
                return sym("fail")
        else:
            return xa_be_leaf_prefix_blk(code, isa, bail, lbls, al_wrap((i + 1)), t1, wl)

# True when x86-64 MIR ins may write GPR r (unknown opcodes write every register).
def xa_be_x64_leaf_writes_p(ins, r):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            0,
            5,
            6,
            7,
            8,
            21,
            51,
            191,
            10,
            13,
            22,
            28,
            91,
            3,
            39,
            136,
            144,
            142,
            41,
            43,
            45,
            188,
            248,
            96,
            115
        ]
    )):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(op, [63, 64, 65, 66])):
        return (al_bool(al_num_eq(r, 0)) or al_bool(al_num_eq(r, 2)))
    elif al_num_eq(op, 52):
        return al_bool(al_num_eq(r, 2))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [76, 140, 145])):
        return al_equal(nth(2, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [83, 86, 87, 88, 89, 90, 94, 95, 114, 116, 117, 152, 168, 184, 185, 195, 196, 197, 79, 92]
    )):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            1,
            2,
            4,
            11,
            12,
            14,
            16,
            23,
            24,
            25,
            26,
            27,
            29,
            30,
            31,
            32,
            33,
            34,
            35,
            36,
            37,
            38,
            40,
            42,
            44,
            56,
            57,
            58,
            61,
            62,
            67,
            69,
            77,
            78,
            80,
            120,
            135,
            137,
            138,
            139,
            141,
            143,
            148,
            163,
            183,
            187,
            189,
            207,
            245,
            246,
            247
        ]
    )):
        return al_equal(nth(1, ins), r)
    else:
        return True

# True when x86-64 ins tests 64-bit register r for zero and leaves ZF = (r == 0): `test r, r`, `cmp r, 0`, or a
# ZF producer P writing r (64-bit add/sub/and/or/xor/neg register forms, the immediate forms with a nonzero
# immediate, or an immediate shl/shr/sar whose count is nonzero mod 64), so ZF tests the value left in r.
def xa_be_x64_leaf_zero_test_p(ins, r):
    op = (head(ins) if pairp(ins) else None)
    if (not (numberp(op) and al_equal(nth(1, ins), r))):
        return None
    elif al_num_eq(op, 28):
        return al_equal(nth(2, ins), r)
    elif al_num_eq(op, 10):
        return al_equal(nth(2, ins), 0)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [23, 24, 25, 26])):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(op, [11, 12, 31, 32, 33])):
        return (numberp(nth(2, ins)) and al_bool((not al_num_eq(nth(2, ins), 0))))
    elif al_num_eq(op, 61):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(op, [34, 35, 36])):
        return (numberp(nth(2, ins)) and al_bool((not al_num_eq((nth(2, ins) & 63), 0))))
    else:
        return None

# The witness `(kind . val)` of AIR division name in the validator's per-division table wits (records
# `(name kind . val)`), or nil. Only a W1 record `('w1 . u)` with a nonzero normalized word u or a W2 record
# `('w2 . sar-p)` authorizes a MIR division; `('none . nil)`, a missing name and any other shape authorize nothing.
def xa_be_leaf_wit_of(wits, name):
    if ((wits is None) or (name is None)):
        return None
    elif (pairp(head(wits)) and al_equal(head(head(wits)), name) and pairp(tail(head(wits)))):
        w = tail(head(wits))
        if ((al_eq(head(w), sym("w1")) and numberp(tail(w)) and (not al_num_eq(tail(w), 0))) or
            al_eq(head(w), sym("w2"))):
            return w
        else:
            return None
    else:
        return xa_be_leaf_wit_of(tail(wits), name)

# True when witness w is a W2 record (only a surviving zero test proves its division), resp. a W2 record naming the
# one `sar 3` link of the copy chain.
def xa_be_leaf_w2_p(w):
    return (pairp(w) and al_eq(head(w), sym("w2")))

def xa_be_leaf_sar_ok_p(w):
    return (al_bool((not (tail(w) is None))) if al_truthy(xa_be_leaf_w2_p(w)) else None)

# True when the normalized 64-bit word u0 of a MIR constant divisor is the nonzero AIR word of W1 witness w (a W2 or
# missing witness never accepts a constant).
def xa_be_leaf_w1_word_ok_p(u0, w):
    return (
        pairp(w) and
        (
            al_eq(head(w), sym("w1")) and
            (
                numberp(u0) and
                (numberp(tail(w)) and (al_bool((not al_num_eq(u0, 0))) and al_bool(al_num_eq(u0, tail(w)))))
            )
        )
    )

# W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
# starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
# other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
# test never satisfies W1 (Sol R2-H1). W2: only a zero test of the chain register whose nonzero edge leads to the
# division with zero intervening writes (the not-taken edge of an adjacent `test/cmp; je`, or the taken edge of an
# adjacent `test/cmp; jne`), never a constant. Copy links are `mov cur, src` and, ONLY under `('w2 . t)`, at most one
# `sar cur, 3` whose input carries a MIR low3-zero proof on every path (`xa-be-x64-leaf-zwalk` from the tagged entry
# registers zin): `test r, r; je bail; sar r, 3; div r` divides by zero for an unconstrained r = 1..7 (Neon R1 HIGH-1,
# Sol R2-H1). A path reaching the clone entry, the synthetic C-call edge, fails; seen guards revisited labels.
def xa_be_x64_leaf_wwalk(code, lbls, preds, p, cur, sar_p, w, zin, seen, fuel):
    if ((p < 0) or (fuel <= 0)):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 0):
            l = nth(1, ins)
            if ((l in seen) or
                al_num_eq(p, 0) or
                ((not (l in preds)) and (xa_be_leaf_mir_fall_pred(code, p, "x86-64") < 0))):
                return None
            else:
                return xa_be_x64_leaf_wpreds(code, lbls, preds, (preds.get(l) if (l in preds) else None), xa_be_leaf_mir_fall_pred(code, p, "x86-64"), cur, sar_p, w, zin, map_put(seen, l, True), al_wrap((fuel - 1)))
        elif al_truthy(xa_be_x64_leaf_in_p(op, [5, 6])):
            if (al_truthy(xa_be_leaf_w2_p(w)) and
                al_equal(nth(1, ins), "e") and
                (p > 0) and
                al_truthy(xa_be_x64_leaf_zero_test_p(al_vec_ref(code, al_wrap((p - 1))), cur))):
                return True
            else:
                return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (not al_truthy(xa_be_x64_leaf_writes_p(ins, cur))):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_equal(op, 1) and numberp(nth(2, ins))):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(2, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_equal(op, 36) and
            al_equal(nth(2, ins), 3) and
            (not al_truthy(sar_p)) and
            al_truthy(xa_be_leaf_sar_ok_p(w)) and
            al_truthy(xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), cur, zin, {}, 256))):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, True, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_equal(op, 4) and (not al_truthy(sar_p))):
            return (
                xa_be_leaf_w1_word_ok_p(tail(xa_be_leaf_iv_word(nth(2, ins))), w)
                if numberp(nth(2, ins))
                else None
            )
        else:
            return None

# Every predecessor of a label (branches js, plus the fallthrough index fp when >= 0) must reach a witness: under W2 the
# taken edge of an adjacent zero test of cur and `jne` is one; a `je` edge into the label is rejected; every other edge
# (and, under W1, every zero-test edge) continues the walk.
def xa_be_x64_leaf_wpreds(code, lbls, preds, js, fp, cur, sar_p, w, zin, seen, fuel):
    if (js is None):
        if (fp >= 0):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, fp, cur, sar_p, w, zin, seen, fuel)
        else:
            return True
    else:
        j = head(js)
        b = al_vec_ref(code, j)
        return (
            xa_be_x64_leaf_wpreds(code, lbls, preds, tail(js), fp, cur, sar_p, w, zin, seen, fuel)
            if al_truthy((
                True
                if (al_truthy(xa_be_leaf_w2_p(w)) and
                    al_truthy(xa_be_x64_leaf_in_p(head(b), [5, 6])) and
                    al_equal(nth(1, b), "ne") and
                    (j > 0) and
                    al_truthy(xa_be_x64_leaf_zero_test_p(al_vec_ref(code, al_wrap((j - 1))), cur)))
                else (
                    xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((j - 1)), cur, sar_p, w, zin, seen, fuel)
                    if (not (al_truthy(xa_be_x64_leaf_in_p(head(b), [5, 6])) and al_equal(nth(1, b), "e")))
                    else None
                )
            ))
            else None
        )

# MIR low3-zero proof for the `sar 3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero just
# after index p on EVERY path, independently of the selector. Seeds: the clone entry (index 0, never a branch target)
# holds a tagged word in exactly the entry registers zin (each `tagged-*` representation tag of the validator enters
# packed by `shl 3`), `shl r, k` with k mod 64 >= 3, a constant word divisible by 8, and `xor r, r`. Transfers: copies,
# `shl` by a smaller count, `neg`, `and` with a Z operand or an immediate divisible by 8, `add`/`sub`/`or`/`xor` and
# `lea r, [b + d]` of Z operands, `imul` with a Z factor. Anything else, a label revisited on one path, the clone entry
# outside zin, or exhausted fuel fails closed (a decline, never an admission).
def xa_be_x64_leaf_zwalk(code, preds, p, r, zin, seen, fuel):
    if ((p < 0) or (fuel <= 0) or (not numberp(r))):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 0):
            l = nth(1, ins)
            fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64")
            if (l in seen):
                return None
            elif al_num_eq(p, 0):
                return (xa_be_x64_leaf_in_p(r, zin) if (not (l in preds)) else None)
            elif ((not (l in preds)) and (fp < 0)):
                return None
            else:
                return xa_be_x64_leaf_zpreds(code, preds, (preds.get(l) if (l in preds) else None), fp, r, zin, map_put(seen, l, True), al_wrap((fuel - 1)))
        elif (not al_truthy(xa_be_x64_leaf_writes_p(ins, r))):
            return xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
        elif (not al_equal(nth(1, ins), r)):
            return None
        else:
            return xa_be_x64_leaf_zdef(code, preds, al_wrap((p - 1)), ins, op, r, zin, seen, al_wrap((fuel - 1)), (fuel >> 1))

# Every predecessor of a label (branches js, then the fallthrough index fp when >= 0) proves r low3-zero.
def xa_be_x64_leaf_zpreds(code, preds, js, fp, r, zin, seen, fuel):
    if (js is None):
        return (True if (fp < 0) else xa_be_x64_leaf_zwalk(code, preds, fp, r, zin, seen, fuel))
    else:
        return (
            xa_be_x64_leaf_zpreds(code, preds, tail(js), fp, r, zin, seen, fuel)
            if al_truthy(xa_be_x64_leaf_zwalk(code, preds, head(js), r, zin, seen, fuel))
            else None
        )

# Low3-zero transfer of the instruction ins writing r (its destination), with q its predecessor index; a binary
# operation splits the fuel h between its two operand walks.
def xa_be_x64_leaf_zdef(code, preds, q, ins, op, r, zin, seen, f1, h):
    a = nth(2, ins)
    if al_num_eq(op, 1):
        return xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    elif al_num_eq(op, 4):
        return (numberp(a) and al_bool(al_num_eq((tail(xa_be_leaf_iv_word(a)) % 8), 0)))
    elif (al_truthy(xa_be_x64_leaf_in_p(op, [27, 163])) and al_equal(a, r)):
        return True
    elif al_num_eq(op, 34):
        return (
            (True if ((a & 63) >= 3) else xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1))
            if numberp(a)
            else None
        )
    elif al_num_eq(op, 61):
        return xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1)
    elif al_num_eq(op, 31):
        return (
            (True if al_num_eq((a % 8), 0) else xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1))
            if numberp(a)
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [11, 12, 32, 33])):
        return (
            (xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1) if al_num_eq((a % 8), 0) else None)
            if numberp(a)
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [26, 37])):
        return al_or(
            xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, h),
            lambda: xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, h)
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [23, 24, 25, 27])):
        return (
            xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, h)
            if al_truthy(xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, h))
            else None
        )
    elif al_num_eq(op, 14):
        return (
            (
                xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
                if al_num_eq((nth(3, ins) % 8), 0)
                else None
            )
            if numberp(nth(3, ins))
            else None
        )
    else:
        return None

# Operand binding (Section 3.4 (b)/(c); Sol R2-H1, Sol R3-H1, Neon R4-H1): true when register r holds, just after index
# p on EVERY path, the value of the AIR operand location loc the selector recorded in the division's identity tag.
# `(imm . u)`: a materialization of the normalized word u reached through copy links (`xor r, r` for u = 0). `(gpr . g)` or
# `(mem . off)`: a copy chain (register moves, private-slot spills and reloads) that reads loc, or copies its value into
# loc, at a point after which loc is never rewritten on the way to the division. The one exemption is for loc = rdx and
# names exact instruction indices: ex lists THIS division's own rdx clobbers `(s . e)` as its sequence proof found them
# (the reaching `xor edx, edx` / `mov rdx, 0` of an unsigned `div`; the adjacent `cqo` of an `idiv` and the
# `mov rdx, INT64_MIN` of its proved INT64_MIN / -1 guard), e giving the shadow where rdx may hold that clobber's
# output: the label-free, branch-free straight-line range [s, e] for the `xor` and the `cqo`, and for the guard's
# INT64_MIN the map of every index its value may reach in the clone CFG (`xa-be-x64-leaf-min-reach`, Neon R4-H1). A
# binding of rdx inside a shadow is refused, so rdx is never bound where it may still hold a clobber's output; any other
# rdx write, whatever its shape, a revisited label, or the clone entry fails closed.
def xa_be_x64_leaf_bind_p(code, preds, p, r, loc, ex):
    return (
        (
            (
                (
                    xa_be_x64_leaf_bwalk(code, preds, p, cons(sym("gpr"), r), loc, ex, None, {}, 512)
                    if numberp(r)
                    else None
                )
                if numberp(tail(loc))
                else None
            )
            if al_truthy(xa_be_x64_leaf_in_p(head(loc), [sym("imm"), sym("gpr"), sym("mem")]))
            else None
        )
        if pairp(loc)
        else None
    )

def xa_be_x64_leaf_bwalk(code, preds, p, cur, loc, ex, dirty, seen, fuel):
    if (al_equal(cur, loc) and
        (not al_truthy(dirty)) and
        (not al_truthy(xa_be_x64_leaf_rdx_shadow_p(p, loc, ex)))):
        return True
    elif ((p < 0) or (fuel <= 0)):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 0):
            l = nth(1, ins)
            fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64")
            if ((l in seen) or al_num_eq(p, 0) or ((not (l in preds)) and (fp < 0))):
                return None
            else:
                return xa_be_x64_leaf_bpreds(code, preds, (preds.get(l) if (l in preds) else None), fp, cur, loc, ex, dirty, map_put(seen, l, True), al_wrap((fuel - 1)))
        else:
            c1 = xa_be_x64_leaf_chain_src(ins, cur, loc)
            if ((not al_truthy(dirty)) and
                (not al_truthy(xa_be_x64_leaf_rdx_shadow_p(p, loc, ex))) and
                al_truthy(xa_be_x64_leaf_copy_into_loc_p(ins, cur, loc))):
                return True
            elif al_eq(c1, sym("done")):
                return True
            elif al_eq(c1, sym("fail")):
                return None
            else:
                return xa_be_x64_leaf_bwalk(code, preds, al_wrap((p - 1)), c1, loc, ex, (
                    dirty
                    if al_truthy(dirty)
                    else (
                        (
                            al_bool((not al_truthy(xa_be_x64_leaf_div_clobber_p(p, loc, ex))))
                            if al_truthy(xa_be_x64_leaf_loc_written_p(ins, loc))
                            else None
                        )
                        if (not al_eq(head(loc), sym("imm")))
                        else None
                    )
                ), seen, al_wrap((fuel - 1)))

def xa_be_x64_leaf_bpreds(code, preds, js, fp, cur, loc, ex, dirty, seen, fuel):
    if (js is None):
        return (True if (fp < 0) else xa_be_x64_leaf_bwalk(code, preds, fp, cur, loc, ex, dirty, seen, fuel))
    else:
        return (
            xa_be_x64_leaf_bpreds(code, preds, tail(js), fp, cur, loc, ex, dirty, seen, fuel)
            if al_truthy(xa_be_x64_leaf_bwalk(code, preds, head(js), cur, loc, ex, dirty, seen, fuel))
            else None
        )

# The chain location just before x86-64 ins for chain location cur (`(gpr . r)` or `(mem . off)`): cur when ins writes
# neither it nor anything it names, the source of a copy into cur (`mov r, s`, a private-slot reload `mov r, [rbp+off]`,
# a spill `mov [rbp+off], s`), 'done for the materialization of the bound immediate `(imm . u)`, else 'fail.
def xa_be_x64_leaf_chain_src(ins, cur, loc):
    op = (head(ins) if pairp(ins) else None)
    a = (nth(2, ins) if pairp(ins) else None)
    if al_eq(head(cur), sym("gpr")):
        r = tail(cur)
        if (not al_truthy(xa_be_x64_leaf_writes_p(ins, r))):
            return cur
        elif (not al_equal(nth(1, ins), r)):
            return sym("fail")
        elif (al_equal(op, 1) and numberp(a)):
            return cons(sym("gpr"), a)
        elif (al_equal(op, 2) and al_equal(a, 5) and numberp(nth(3, ins))):
            return cons(sym("mem"), nth(3, ins))
        elif (al_eq(head(loc), sym("imm")) and al_equal(op, 4) and numberp(a)):
            if al_num_eq(tail(xa_be_leaf_iv_word(a)), tail(loc)):
                return sym("done")
            else:
                return sym("fail")
        elif (al_eq(head(loc), sym("imm")) and
            al_truthy(xa_be_x64_leaf_in_p(op, [27, 163])) and
            al_equal(a, r)):
            if al_num_eq(tail(loc), 0):
                return sym("done")
            else:
                return sym("fail")
        else:
            return sym("fail")
    elif (al_equal(op, 3) and
        al_equal(nth(1, ins), 5) and
        al_equal(a, tail(cur)) and
        numberp(nth(3, ins))):
        return cons(sym("gpr"), nth(3, ins))
    elif al_truthy(xa_be_x64_leaf_slot_written_p(ins, tail(cur))):
        return sym("fail")
    else:
        return cur

# True when ins copies the chain location cur into the bound location loc (`mov g, c`, a spill `mov [rbp+off], c`, or a
# reload `mov g, [rbp+off]` of the chain's slot): with loc never rewritten afterwards, both hold the chain value.
def xa_be_x64_leaf_copy_into_loc_p(ins, cur, loc):
    return (
        (al_equal(ins, [1, tail(loc), tail(cur)]) if (al_eq(head(loc), sym("gpr")) and al_eq(head(cur), sym("gpr"))) else (al_equal(ins, [3, 5, tail(loc), tail(cur)]) if (al_eq(head(loc), sym("mem")) and al_eq(head(cur), sym("gpr"))) else (al_equal(ins, [2, tail(loc), 5, tail(cur)]) if (al_eq(head(loc), sym("gpr")) and al_eq(head(cur), sym("mem"))) else None)))
        if pairp(ins)
        else None
    )

# True when ins may write the 8-byte private slot [rbp + off] (any rbp-based store overlapping it).
def xa_be_x64_leaf_slot_written_p(ins, off):
    op = (head(ins) if pairp(ins) else None)
    return (
        True
        if (not numberp(op))
        else (
            (
                al_equal(nth(1, ins), 5) and
                (
                    al_bool((not numberp(nth(2, ins)))) or
                    (al_bool((nth(2, ins) < al_wrap((off + 8)))) and al_bool((al_wrap((nth(2, ins) + 8)) > off)))
                )
            )
            if al_truthy(xa_be_x64_leaf_in_p(op, [3, 39, 96, 115, 136, 142, 144]))
            else None
        )
    )

# True when ins may write the bound location loc.
def xa_be_x64_leaf_loc_written_p(ins, loc):
    if al_eq(head(loc), sym("gpr")):
        return xa_be_x64_leaf_writes_p(ins, tail(loc))
    else:
        return xa_be_x64_leaf_slot_written_p(ins, tail(loc))

# True when loc is rdx and index p is one of THIS division's own rdx clobbers ex (`(s . e)` records): a write with the
# same shape at any other index (another division's, or an unrelated `mov rdx, INT64_MIN`) is never exempt.
def xa_be_x64_leaf_div_clobber_p(p, loc, ex):
    return (xa_be_x64_leaf_ex_at_p(ex, p) if al_equal(loc, cons(sym("gpr"), 2)) else None)

def xa_be_x64_leaf_ex_at_p(ex, p):
    if (ex is None):
        return None
    elif al_num_eq(head(head(ex)), p):
        return True
    else:
        return xa_be_x64_leaf_ex_at_p(tail(ex), p)

# True when loc is rdx and the point just after index p lies in the shadow of one of the division's own rdx clobbers ex
# (the range [s, e], or the index map e), where rdx may hold the clobber's output rather than the AIR operand.
def xa_be_x64_leaf_rdx_shadow_p(p, loc, ex):
    return (xa_be_x64_leaf_in_shadow_p(ex, p) if al_equal(loc, cons(sym("gpr"), 2)) else None)

def xa_be_x64_leaf_in_shadow_p(ex, p):
    e = (None if (ex is None) else tail(head(ex)))
    if (ex is None):
        return None
    elif al_truthy(((al_bool((p >= head(head(ex)))) and al_bool((p <= e))) if numberp(e) else al_bool((p in e)))):
        return True
    else:
        return xa_be_x64_leaf_in_shadow_p(tail(ex), p)

# True when no branch lies in the index range [lo, hi).
def xa_be_x64_leaf_no_branch_in(code, lo, hi):
    if (lo >= hi):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(head(al_vec_ref(code, lo)), [5, 6, 7, 8])):
        return None
    else:
        return xa_be_x64_leaf_no_branch_in(code, al_wrap((lo + 1)), hi)

# Index of the nearest straight-line instruction before p zeroing rdx (`xor edx, edx`, `xor rdx, rdx`, `mov rdx, 0`)
# with zero intervening labels, branches or writes to rdx, or -1: the unsigned `div`'s own high-half initialization,
# whose shadow up to the division is therefore label-free and branch-free.
def xa_be_x64_leaf_rdx_zero(code, p):
    if (p < 0):
        return -1
    elif al_truthy(member(al_vec_ref(code, p), [[163, 2, 2], [27, 2, 2], [4, 2, 0]])):
        return p
    elif al_truthy(xa_be_x64_leaf_in_p(head(al_vec_ref(code, p)), [0, 5, 6, 7, 8])):
        return -1
    elif al_truthy(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), 2)):
        return -1
    else:
        return xa_be_x64_leaf_rdx_zero(code, al_wrap((p - 1)))

# True when registers a and b hold the same value just after index p: equal, or a straight-line `mov a, b` /
# `mov b, a` reached with zero intervening writes to either.
def xa_be_x64_leaf_same_val_p(code, p, a, b):
    if al_equal(a, b):
        return True
    elif (p < 0):
        return None
    else:
        ins = al_vec_ref(code, p)
        if al_equal(head(ins), 0):
            return None
        elif (al_equal(ins, [1, a, b]) or al_equal(ins, [1, b, a])):
            return True
        elif (al_truthy(xa_be_x64_leaf_writes_p(ins, a)) or al_truthy(xa_be_x64_leaf_writes_p(ins, b))):
            return None
        else:
            return xa_be_x64_leaf_same_val_p(code, al_wrap((p - 1)), a, b)

# Index of the reaching straight-line definition of r before p (no other write in between), or -1.
def xa_be_x64_leaf_reach_def(code, p, r):
    if (p < 0):
        return -1
    elif al_equal(head(al_vec_ref(code, p)), 0):
        return -1
    elif al_truthy(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), r)):
        return p
    else:
        return xa_be_x64_leaf_reach_def(code, al_wrap((p - 1)), r)

# Signed overflow proof for the `idiv` at index i (`cqo` at i - 1): the selector's guard
# `cmp r_div, -1; jne ok; mov r_min, INT64_MIN; cmp r_num, r_min; jne ok; ...; ok: cqo; idiv r_div` with `ok`
# entered ONLY through the two adjacent `jne` edges (no fallthrough, no other branch), r_div holding the divisor
# and r_num the dividend `rax`; or a dividend whose reaching definition is `mov rax, s` (s != INT64_MIN) or
# `xor eax, eax` / `xor rax, rax`. Returns the division's own rdx clobbers for the operand bindings, the `cqo` with
# shadow [i - 1, i - 1] and, when the proved guard materializes INT64_MIN in rdx at d, that instruction (Sol R3-H1)
# with its exact CFG shadow (Neon R4-H1: a `jne ok` falls through with rdx still INT64_MIN); nil when the proof fails.
def xa_be_x64_leaf_sdiv_ex(code, lbls, preds, i, rd):
    k = al_wrap((i - 2))
    lab = (al_vec_ref(code, k) if (k >= 0) else None)
    cq = cons(al_wrap((i - 1)), al_wrap((i - 1)))
    if (pairp(lab) and al_equal(head(lab), 0)):
        js = (preds.get(nth(1, lab)) if (nth(1, lab) in preds) else None)
        g = (
            xa_be_x64_leaf_guard_pair(code, head(js), nth(1, js), rd)
            if (al_num_eq(xa_list_len(js), 2) and (xa_be_leaf_mir_fall_pred(code, k, "x86-64") < 0))
            else None
        )
        if (g is None):
            return None
        elif numberp(g):
            return [cq, cons(g, xa_be_x64_leaf_min_reach(code, lbls, g, i))]
        else:
            return [cq]
    else:
        d = xa_be_x64_leaf_reach_def(code, al_wrap((i - 2)), 0)
        if ((d >= 0) and
            al_truthy((
                lambda ins:
                    (
                        al_equal(ins, [163, 0, 0]) or
                        (
                            al_equal(ins, [27, 0, 0]) or
                            (
                                al_equal(head(ins), 4) and
                                (
                                    al_equal(nth(1, ins), 0) and
                                    (
                                        numberp(nth(2, ins)) and
                                        al_bool((not al_num_eq(xa_air_opt_kb_wrap(nth(2, ins)), -9223372036854775808)))
                                    )
                                )
                            )
                        )
                    )
            )(al_vec_ref(code, d)))):
            return [cq]
        else:
            return None

# One `jne` must be the `cmp r_div, -1` edge and the other the `cmp r_num, r_min` edge (either order in code): the
# guard's result of `xa-be-x64-leaf-guard-min`, or nil.
def xa_be_x64_leaf_guard_pair(code, j1, j2, rd):
    a = (
        xa_be_x64_leaf_guard_min(code, j2)
        if al_truthy(xa_be_x64_leaf_guard_div_p(code, j1, rd))
        else None
    )
    if (not (a is None)):
        return a
    elif al_truthy(xa_be_x64_leaf_guard_div_p(code, j2, rd)):
        return xa_be_x64_leaf_guard_min(code, j1)
    else:
        return None

# The adjacent pair `cmp r, -1; jne ok` at j - 1, j where r holds the divisor rd.
def xa_be_x64_leaf_guard_div_p(code, j, rd):
    b = al_vec_ref(code, j)
    c = (al_vec_ref(code, al_wrap((j - 1))) if (j > 0) else None)
    return (
        (
            (
                (
                    (
                        xa_be_x64_leaf_same_val_p(code, al_wrap((j - 2)), nth(1, c), rd)
                        if al_equal(nth(2, c), -1)
                        else None
                    )
                    if al_equal(head(c), 10)
                    else None
                )
                if pairp(c)
                else None
            )
            if al_equal(nth(1, b), "ne")
            else None
        )
        if al_equal(head(b), 5)
        else None
    )

# The adjacent pair `cmp r_num, r_min; jne ok` at j - 1, j where r_num holds rax and r_min's reaching definition
# is `mov r_min, INT64_MIN` at d with zero intervening writes (and so no label): d when r_min is rdx and no branch lies
# between d and the `cmp`, t for another r_min, nil otherwise.
def xa_be_x64_leaf_guard_min(code, j):
    b = al_vec_ref(code, j)
    c = (al_vec_ref(code, al_wrap((j - 1))) if (j > 0) else None)
    if (al_equal(head(b), 5) and
        al_equal(nth(1, b), "ne") and
        pairp(c) and
        al_equal(head(c), 22) and
        al_truthy(xa_be_x64_leaf_same_val_p(code, al_wrap((j - 2)), nth(1, c), 0))):
        d = xa_be_x64_leaf_reach_def(code, al_wrap((j - 2)), nth(2, c))
        if (not ((d >= 0) and al_equal(al_vec_ref(code, d), [4, nth(2, c), -9223372036854775808]))):
            return None
        elif (not al_equal(nth(2, c), 2)):
            return True
        elif al_truthy(xa_be_x64_leaf_no_branch_in(code, al_wrap((d + 1)), al_wrap((j - 1)))):
            return d
        else:
            return None
    else:
        return None

# Exact shadow of the guard's `mov rdx, INT64_MIN` at index d (Neon R4-H1): d and every index the value may reach in the
# clone CFG, following every successor of every instruction (both edges of each conditional branch, so the fallthrough
# of the guard's own `jne ok`, where rdx still holds INT64_MIN), up to the division at i or an instruction that
# overwrites all of rdx without reading it (the `cqo` at i - 1 is one); a map index -> t.
def xa_be_x64_leaf_min_reach(code, lbls, d, i):
    return xa_be_x64_leaf_reach_wl(code, lbls, i, xa_be_x64_leaf_succs(code, lbls, d), map_put({}, d, True))

def xa_be_x64_leaf_reach_wl(code, lbls, i, wl, seen):
    if (wl is None):
        return seen
    elif ((head(wl) in seen) or
        al_num_eq(head(wl), i) or
        al_truthy(xa_be_x64_leaf_rdx_kill_p(al_vec_ref(code, head(wl))))):
        return xa_be_x64_leaf_reach_wl(code, lbls, i, tail(wl), seen)
    else:
        return xa_be_x64_leaf_reach_wl(code, lbls, i, xa_rev_prepend(xa_be_x64_leaf_succs(code, lbls, head(wl)), tail(wl)), map_put(seen, head(wl), True))

# Successor indices of index q in the clone CFG: the next index unless ins ends straight-line flow (`ret`, `jmp`), plus
# the label a branch names when it is a clone label (a branch to the bailout label leaves the clone).
def xa_be_x64_leaf_succs(code, lbls, q):
    ins = al_vec_ref(code, q)
    l = xa_be_leaf_mir_br_lbl(ins, "x86-64")
    ft = (
        None
        if (al_truthy(xa_be_leaf_mir_term_p(ins, "x86-64")) or (al_wrap((q + 1)) >= al_len(code)))
        else [al_wrap((q + 1))]
    )
    if ((not (l is None)) and (l in lbls)):
        return cons(lbls.get(l), ft)
    else:
        return ft

# True when x86-64 MIR ins overwrites all of rdx without reading it, so no earlier rdx value survives it: `mov rdx, imm`,
# a full-width copy, load, `lea`, `movq`, `popcnt`, `imul r, s, imm` or sign / zero extension into rdx from other
# registers, the zero idioms `xor edx, edx` / `xor rdx, rdx` / `sub rdx, rdx`, `cqo`, and `mul` / `imul` of another
# register. A read-modify-write, conditional or partial write of rdx (`bsf` / `bsr` and `tzcnt`, which a CPU without
# BMI1 runs as `bsf`, keep it for a zero source), and every other opcode, is no kill.
def xa_be_x64_leaf_rdx_kill_p(ins):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(op, [4, 16, 80])):
        return al_equal(nth(1, ins), 2)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [24, 27, 163])):
        return (al_equal(nth(1, ins), 2) and al_equal(nth(2, ins), 2))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [1, 2, 14, 38, 56, 69, 77, 135, 143, 245])):
        return (al_equal(nth(1, ins), 2) and al_bool((not al_equal(nth(2, ins), 2))))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [40, 42, 44, 120, 148, 187, 246, 247])):
        return (
            al_equal(nth(1, ins), 2) and
            (al_bool((not al_equal(nth(2, ins), 2))) and al_bool((not al_equal(nth(3, ins), 2))))
        )
    elif al_num_eq(op, 145):
        return (al_equal(nth(2, ins), 2) and al_bool((not al_equal(nth(3, ins), 2))))
    elif al_num_eq(op, 52):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(op, [63, 64])):
        return al_bool((not al_equal(nth(1, ins), 2)))
    else:
        return None

# Check every `div`/`idiv` of the swept x86-64 clone (Section 3.4 (a)-(d); Sol R2-H1) against the validator's
# per-division witness table wits (`(name kind . val)` records), with zin the tagged entry registers. Every MIR division
# must carry the identity tag `(xa-div name aloc bloc)` the selector attaches in a clone context and name a distinct AIR
# division (an untagged, unknown or repeated name fails) whose own record is W1 or W2 (never `'none`); rax and the
# divisor register must be bound to that division's AIR dividend and divisor locations; and the divisor must satisfy
# exactly that witness. `div r32` (238) never passes.
def xa_be_x64_leaf_div_ok_p(body, wits, zin):
    code = xa_air_list_to_vec(body)
    return xa_be_x64_leaf_div_scan(code, xa_be_leaf_mir_labels(code, 0, 0, {}), xa_be_leaf_mir_preds(code, 0, "x86-64", {}), 0, wits, zin, {})

# Scan for divisions from index i (done: the AIR division names already matched): an unsigned `div` needs the reaching
# `xor edx, edx` (zero high half of the dividend), a signed `idiv` the adjacent `cqo` and the INT64_MIN / -1 guard bound to
# the dividend `rax` and the divisor. Those proofs yield ex, the indices of exactly this division's own rdx clobbers and
# their shadows (Sol R3-H1, Neon R4-H1), the only rdx writes either operand binding exempts; then the divisor proof runs
# under the division's own witness.
def xa_be_x64_leaf_div_scan(code, lbls, preds, i, wits, zin, done):
    if (i >= al_len(code)):
        return True
    else:
        ins = al_vec_ref(code, i)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 238):
            return None
        elif (not al_truthy(xa_be_x64_leaf_in_p(op, [65, 66]))):
            return xa_be_x64_leaf_div_scan(code, lbls, preds, al_wrap((i + 1)), wits, zin, done)
        else:
            tag = (nth(2, ins) if al_num_eq(xa_list_len(ins), 3) else None)
            nm = (nth(1, tag) if al_truthy(xa_be_leaf_div_tag_p(tag)) else None)
            w = (xa_be_leaf_wit_of(wits, nm) if (al_truthy(nm) and (not (nm in done))) else None)
            rd = nth(1, ins)
            ex = (None if ((w is None) or (not numberp(rd)) or al_num_eq(rd, 0) or al_num_eq(rd, 2)) else ((
                lambda z:
                    ([cons(z, al_wrap((i - 1)))] if (z >= 0) else None)
            )(xa_be_x64_leaf_rdx_zero(code, al_wrap((i - 1)))) if al_equal(op, 65) else (xa_be_x64_leaf_sdiv_ex(code, lbls, preds, i, rd) if ((i > 0) and al_equal(al_vec_ref(code, al_wrap((i - 1))), [52])) else None)))
            return (
                (
                    (
                        (
                            xa_be_x64_leaf_div_scan(code, lbls, preds, al_wrap((i + 1)), wits, zin, map_put(done, nm, True))
                            if al_truthy(xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((i - 1)), rd, None, w, zin, {}, 512))
                            else None
                        )
                        if al_truthy(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), rd, nth(3, tag), ex))
                        else None
                    )
                    if al_truthy(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), 0, nth(2, tag), ex))
                    else None
                )
                if pairp(ex)
                else None
            )

