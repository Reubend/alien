# [Alien pure view (python) | 97 fns, 0 structs | 0 effectful]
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

# True when offset off is an 8-byte aligned private frame slot strictly inside [frame-lo, frame-hi) (negative).
def xa_be_leaf_priv_slot_p(off, frame_lo, frame_hi):
    return (
        numberp(off) and
        (
            al_bool((off < 0)) and
            (
                al_bool(al_num_eq((off & 7), 0)) and
                (al_bool((off >= frame_lo)) and al_bool((al_wrap((off + 8)) <= frame_hi)))
            )
        )
    )

# True when x86-64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
# move / flag / shift, bswap, bsf/bsr, mul/imul, cqo, labels, padding, control flow, and private negative-rbp GPR
# spills/reloads strictly inside [frame-lo, frame-hi). Positive [rbp + >=0] is NEVER admitted here (handled solely
# by the Wave 4A-3 caller-stack load verifier). Any FPR/SIMD use, foreign memory access, division, feature-gated
# `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
def xa_be_x64_leaf_pre_ins_ex_p(ins, frame_lo, frame_hi):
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
                    207,
                    263
                ]
            ),
            lambda: al_or(
                (
                    (xa_be_leaf_priv_slot_p(nth(3, ins), frame_lo, frame_hi) if al_equal(nth(2, ins), 5) else None)
                    if al_equal(head(ins), 2)
                    else None
                ),
                lambda: (
                    (xa_be_leaf_priv_slot_p(nth(2, ins), frame_lo, frame_hi) if al_equal(nth(1, ins), 5) else None)
                    if al_truthy(xa_be_x64_leaf_in_p(head(ins), [3, 142]))
                    else None
                )
            )
        )
        if pairp(ins)
        else None
    )

# Legacy 1-arg wrapper for synthetic tests without explicit frame bounds.
def xa_be_x64_leaf_pre_ins_p(ins):
    return xa_be_x64_leaf_pre_ins_ex_p(ins, -4096, 0)

# True when AArch64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
# move / flag ops, rbit, clz, rev, smulh / umulh, mul / madd / msub, labels, control flow, and private negative-x29
# GPR spills/reloads (`ldur-x`/`stur-x`). Positive [x29 + >=0] is handled solely by the caller-stack verifier.
def xa_be_a64_leaf_pre_ins_ex_p(ins, frame_lo, frame_hi):
    return (
        al_or(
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
            ),
            lambda: (
                (xa_be_leaf_priv_slot_p(nth(3, ins), frame_lo, frame_hi) if al_equal(nth(2, ins), 29) else None)
                if al_truthy(xa_be_x64_leaf_in_p(head(ins), [sym("ldur-x"), sym("stur-x")]))
                else None
            )
        )
        if pairp(ins)
        else None
    )

# Legacy 1-arg wrapper for synthetic tests.
def xa_be_a64_leaf_pre_ins_p(ins):
    return xa_be_a64_leaf_pre_ins_ex_p(ins, -256, 0)

# Expected byte width of a representation tag on the caller stack (0 for an unknown tag).
def xa_be_leaf_tag_stk_sz(tag):
    if al_equal(tag, "raw-bool"):
        return 1
    elif (al_equal(tag, "raw-i32") or al_equal(tag, "raw-u32")):
        return 4
    elif al_truthy(member(tag, ["raw-f64", "raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr"])):
        return 8
    else:
        return 0

# Lookup a caller-stack descriptor entry `(disp tag sz home)` by exact displacement disp, or nil.
def xa_be_leaf_stk_entry(stk_desc, disp):
    if (stk_desc is None):
        return None
    elif al_equal(nth(0, head(stk_desc)), disp):
        return head(stk_desc)
    else:
        return xa_be_leaf_stk_entry(tail(stk_desc), disp)

# True when GPR r is an allowed non-frame leaf GPR for isa (`0..15` != 4,5 on x86-64; `0..27` != 18 on AArch64).
def xa_be_leaf_stk_gpr_ok_p(r, isa):
    return (
        (
            (
                al_bool((r >= 0)) and
                (al_bool((r <= 15)) and (al_bool((not al_num_eq(r, 4))) and al_bool((not al_num_eq(r, 5)))))
            )
            if al_equal(isa, "x86-64")
            else (al_bool((r >= 0)) and (al_bool((r <= 27)) and al_bool((not al_num_eq(r, 18)))))
        )
        if numberp(r)
        else None
    )

# True when FPR f is an allowed leaf FPR for isa / win64-p (`xmm0..5` Win64, `xmm0..15` SysV, `d0..7`/`d16..31` AArch64).
def xa_be_leaf_stk_fpr_ok_p(f, isa, win64_p):
    return (
        (
            xa_be_x64_leaf_xmm_ok_p(f, win64_p)
            if al_equal(isa, "x86-64")
            else ((al_bool((f >= 0)) and al_bool((f <= 7))) or (al_bool((f >= 16)) and al_bool((f <= 31))))
        )
        if numberp(f)
        else None
    )

# True when byte interval `[disp, disp + sz)` overlaps any `(d . s)` in `ranges`.
def xa_be_leaf_stk_overlap_p(disp, sz, ranges):
    if (ranges is None):
        return None
    elif ((disp < al_wrap((head(head(ranges)) + tail(head(ranges))))) and
        (head(head(ranges)) < al_wrap((disp + sz)))):
        return True
    else:
        return xa_be_leaf_stk_overlap_p(disp, sz, tail(ranges))

# True when every non-dead entry of `stk-desc` appears in `loaded`.
def xa_be_leaf_stk_all_loaded_p(stk_desc, loaded):
    if (stk_desc is None):
        return True
    elif al_eq(nth(3, head(stk_desc)), sym("dead")):
        return xa_be_leaf_stk_all_loaded_p(tail(stk_desc), loaded)
    elif (nth(0, head(stk_desc)) in loaded):
        return xa_be_leaf_stk_all_loaded_p(tail(stk_desc), loaded)
    else:
        return None

# True when any instruction in `code` branches directly to label `lbl`.
def xa_be_leaf_mir_has_br_to_p(code, i, isa, lbl):
    if (i >= al_len(code)):
        return None
    elif al_equal(xa_be_leaf_mir_br_lbl(al_vec_ref(code, i), isa), lbl):
        return True
    else:
        return xa_be_leaf_mir_has_br_to_p(code, al_wrap((i + 1)), isa, lbl)

# Validate caller-stack descriptor `stk-desc`: distinct non-overlapping displacements >= 16 within ISA encoding
# limits (signed 32-bit on x86-64, scaled imm12 on AArch64), exact tag/width/alignment, and pairwise-disjoint exact
# typed homes (`'dead`, `(gpr . r)`, `(fpr . f)`, or `(mem . off)` inside `[frame-lo, frame-hi)`; no `'reg` or
# duplicate register/slot homes).
def xa_be_leaf_stk_desc_ok_p(stk_desc, isa, frame_lo, frame_hi, win64_p):
    return xa_be_leaf_stk_desc_loop(stk_desc, isa, frame_lo, frame_hi, win64_p, {}, None, {}, {}, {})

def xa_be_leaf_stk_desc_loop(xs, isa, flo, fhi, win64_p, disps, ranges, mems, gprs, fprs):
    if (xs is None):
        return True
    else:
        e = head(xs)
        disp = nth(0, e)
        tag = nth(1, e)
        sz = nth(2, e)
        home = nth(3, e)
        esz = xa_be_leaf_tag_stk_sz(tag)
        disp_ok = (
            (
                (al_bool((disp >= 16)) and al_bool(al_num_eq((disp & 7), 0)))
                if al_truthy(xa_be_x64_leaf_i32_p(disp))
                else None
            )
            if al_equal(isa, "x86-64")
            else (xa_be_a64_leaf_scaled_ok_p(disp, sz) if (disp >= 16) else None)
        )
        gpr_p = (pairp(home) and al_eq(head(home), sym("gpr")))
        fpr_p = (pairp(home) and al_eq(head(home), sym("fpr")))
        mem_p = (pairp(home) and al_eq(head(home), sym("mem")))
        home_ok = (True if al_eq(home, sym("dead")) else ((
            (
                al_bool((not (tail(home) in gprs)))
                if al_truthy(xa_be_leaf_stk_gpr_ok_p(tail(home), isa))
                else None
            )
            if (not al_equal(tag, "raw-f64"))
            else None
        ) if al_truthy(gpr_p) else ((
            (
                al_bool((not (tail(home) in fprs)))
                if al_truthy(xa_be_leaf_stk_fpr_ok_p(tail(home), isa, win64_p))
                else None
            )
            if al_equal(tag, "raw-f64")
            else None
        ) if al_truthy(fpr_p) else ((
            al_bool((not (tail(home) in mems)))
            if al_truthy(xa_be_leaf_priv_slot_p(tail(home), flo, fhi))
            else None
        ) if al_truthy(mem_p) else None))))
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_be_leaf_stk_desc_loop(tail(xs), isa, flo, fhi, win64_p, map_put(disps, disp, True), cons(cons(disp, sz), ranges), (map_put(mems, tail(home), True) if al_truthy(mem_p) else mems), (map_put(gprs, tail(home), True) if al_truthy(gpr_p) else gprs), (map_put(fprs, tail(home), True) if al_truthy(fpr_p) else fprs))
                                            if al_truthy(home_ok)
                                            else None
                                        )
                                        if (not al_truthy(xa_be_leaf_stk_overlap_p(disp, sz, ranges)))
                                        else None
                                    )
                                    if (not (disp in disps))
                                    else None
                                )
                                if al_truthy(disp_ok)
                                else None
                            )
                            if al_num_eq(sz, esz)
                            else None
                        )
                        if (esz > 0)
                        else None
                    )
                    if numberp(disp)
                    else None
                )
                if al_num_eq(xa_list_len(e), 4)
                else None
            )
            if pairp(e)
            else None
        )

# True when x86-64 GPR id r is rsp (4) or rbp (5).
def xa_be_leaf_x64_fp_sp_p(r):
    return (al_equal(r, 4) or al_equal(r, 5))

# Fail-closed check: true when x86-64 MIR instruction `ins` implicitly modifies rsp (`call` 9, `push` 18, `pop` 19,
# `push-i` 20, `call-r` 59, Win64 stack probe 182), names rsp (4) or rbp (5) in any register operand position, or
# names 4/5 anywhere in `(cdr ins)` for any opcode outside the known leaf MIR catalogue (including RMW atomics
# `72`/`73`/`74`, SIMD stores `151`, VSIB `210`/`211`).
def xa_be_leaf_x64_touches_fp_sp_p(ins):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(op, [9, 18, 19, 20, 59, 182])):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [0, 5, 6, 7, 8, 21, 51, 52, 83, 86, 87, 88, 89, 90, 91, 94, 116, 117, 152, 168, 184, 185, 191, 195]
    )):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            4,
            10,
            11,
            12,
            13,
            16,
            31,
            32,
            33,
            34,
            35,
            36,
            57,
            58,
            61,
            62,
            63,
            64,
            65,
            66,
            67,
            80,
            96,
            115,
            137,
            138,
            141,
            142,
            183,
            207
        ]
    )):
        return xa_be_leaf_x64_fp_sp_p(nth(1, ins))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [79, 92, 95, 114, 140])):
        return xa_be_leaf_x64_fp_sp_p(nth(2, ins))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            1,
            2,
            14,
            22,
            23,
            24,
            25,
            26,
            27,
            28,
            29,
            30,
            37,
            38,
            56,
            69,
            77,
            78,
            135,
            139,
            143,
            163,
            189,
            245,
            261,
            263
        ]
    )):
        return al_or(xa_be_leaf_x64_fp_sp_p(nth(1, ins)), lambda: xa_be_leaf_x64_fp_sp_p(nth(2, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [3, 39, 136, 144])):
        return al_or(xa_be_leaf_x64_fp_sp_p(nth(1, ins)), lambda: xa_be_leaf_x64_fp_sp_p(nth(3, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [76, 145, 196, 197])):
        return al_or(xa_be_leaf_x64_fp_sp_p(nth(2, ins)), lambda: xa_be_leaf_x64_fp_sp_p(nth(3, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [40, 41, 42, 43, 44, 45, 120, 148, 187, 188, 246, 247, 248])):
        return al_or(
            xa_be_leaf_x64_fp_sp_p(nth(1, ins)),
            lambda: al_or(xa_be_leaf_x64_fp_sp_p(nth(2, ins)), lambda: xa_be_leaf_x64_fp_sp_p(nth(3, ins)))
        )
    else:
        return al_or(xa_be_x64_leaf_in_p(4, tail(ins)), lambda: xa_be_x64_leaf_in_p(5, tail(ins)))

# True when AArch64 GPR id r is x29 (29) or x30 (30), resp. also sp/xzr (31).
def xa_be_leaf_a64_fp_p(r):
    return (al_equal(r, 29) or al_equal(r, 30))

def xa_be_leaf_a64_fp_sp_p(r):
    return (al_equal(r, 29) or (al_equal(r, 30) or al_equal(r, 31)))

# Fail-closed check: true when AArch64 MIR instruction `ins` implicitly writes x30 (`bl`/`blr`), names x29/x30 (or
# sp=31 outside valid XZR positions), or names 29/30/31 anywhere in `(cdr ins)` for any opcode outside the known
# leaf MIR catalogue (including writeback `stp-pre`/`str-pre`/`ldp-post`/`str-post` and atomics).
def xa_be_leaf_a64_touches_fp_sp_p(ins):
    op = (head(ins) if pairp(ins) else None)
    if (not symbolp(op)):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("bl"), sym("blr")])):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("lbl"),
            sym("nop"),
            sym("ret"),
            sym("b"),
            sym("bcond"),
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fsqrt-d"),
            sym("frintm-d"),
            sym("frintp-d"),
            sym("frintz-d"),
            sym("fmov-dd"),
            sym("fcvt-ds"),
            sym("fcvt-sd"),
            sym("fmadd-d"),
            sym("fmsub-d"),
            sym("fcmp-d"),
            sym("fcsel-d")
        ]
    )):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("cbz"),
            sym("cbnz"),
            sym("tbz"),
            sym("tbnz"),
            sym("cmp-i"),
            sym("cmn-i"),
            sym("cmp-i12"),
            sym("cmn-i12"),
            sym("tst-bm"),
            sym("tst-bm0"),
            sym("movz"),
            sym("movn"),
            sym("movk"),
            sym("cset"),
            sym("adr-ldr-x"),
            sym("fmov-xd")
        ]
    )):
        return xa_be_leaf_a64_fp_sp_p(nth(1, ins))
    elif al_eq(op, sym("ccmp-i")):
        return xa_be_leaf_a64_fp_p(nth(1, ins))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("fmov-dx"), sym("scvtf-dx")])):
        return xa_be_leaf_a64_fp_p(nth(2, ins))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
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
            sym("adds-i"),
            sym("subs-i"),
            sym("adds-i12"),
            sym("subs-i12")
        ]
    )):
        return al_or(xa_be_leaf_a64_fp_sp_p(nth(1, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(2, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [sym("and-bm"), sym("orr-bm"), sym("eor-bm"), sym("and-bm0"), sym("orr-bm0"), sym("eor-bm0")]
    )):
        return al_or(xa_be_leaf_a64_fp_sp_p(nth(1, ins)), lambda: xa_be_leaf_a64_fp_p(nth(2, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("cmp-r"),
            sym("cmp-r-asr63"),
            sym("tst-r"),
            sym("cmp-r-lsl"),
            sym("cmp-r-lsr"),
            sym("cmp-r-asr"),
            sym("tst-r-lsl"),
            sym("tst-r-lsr"),
            sym("tst-r-asr")
        ]
    )):
        return al_or(xa_be_leaf_a64_fp_p(nth(1, ins)), lambda: xa_be_leaf_a64_fp_p(nth(2, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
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
            sym("sdiv"),
            sym("udiv"),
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
            sym("csel"),
            sym("csinc"),
            sym("csinv"),
            sym("csneg")
        ]
    )):
        return al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            lambda: al_or(xa_be_leaf_a64_fp_p(nth(2, ins)), lambda: xa_be_leaf_a64_fp_p(nth(3, ins)))
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("madd"), sym("msub")])):
        return al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            lambda: al_or(
                xa_be_leaf_a64_fp_p(nth(2, ins)),
                lambda: al_or(xa_be_leaf_a64_fp_p(nth(3, ins)), lambda: xa_be_leaf_a64_fp_p(nth(4, ins)))
            )
        )
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("ldr-x"),
            sym("ldr-w"),
            sym("ldrsw-x"),
            sym("ldr-h"),
            sym("ldrsh-x"),
            sym("ldr-b"),
            sym("ldrsb-x"),
            sym("ldur-x"),
            sym("ldur-w"),
            sym("ldursw-x"),
            sym("ldur-h"),
            sym("ldursh-x"),
            sym("ldur-b"),
            sym("ldursb-x")
        ]
    )):
        return al_or(xa_be_leaf_a64_fp_sp_p(nth(1, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(2, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("str-x"),
            sym("str-w"),
            sym("str-h"),
            sym("str-b"),
            sym("stur-x"),
            sym("stur-w"),
            sym("stur-h"),
            sym("stur-b")
        ]
    )):
        return al_or(xa_be_leaf_a64_fp_p(nth(1, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(2, ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("ldr-d"),
            sym("ldr-s"),
            sym("ldur-d"),
            sym("ldur-s"),
            sym("str-d"),
            sym("str-s"),
            sym("stur-d"),
            sym("stur-s")
        ]
    )):
        return xa_be_leaf_a64_fp_sp_p(nth(2, ins))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("ldr-rx"),
            sym("ldr-rw"),
            sym("ldr-rh"),
            sym("ldr-rb"),
            sym("ldrsw-rx"),
            sym("ldrsh-rx"),
            sym("ldrsb-rx")
        ]
    )):
        return al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            lambda: al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")])):
        return al_or(
            xa_be_leaf_a64_fp_p(nth(1, ins)),
            lambda: al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldr-rd"), sym("ldr-rs"), sym("str-rd"), sym("str-rs")])):
        return al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
    elif al_eq(op, sym("ldp-off")):
        return al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            lambda: al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    elif al_eq(op, sym("stp-off")):
        return al_or(
            xa_be_leaf_a64_fp_p(nth(1, ins)),
            lambda: al_or(xa_be_leaf_a64_fp_p(nth(2, ins)), lambda: xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    else:
        return al_or(
            xa_be_x64_leaf_in_p(29, tail(ins)),
            lambda: al_or(xa_be_x64_leaf_in_p(30, tail(ins)), lambda: xa_be_x64_leaf_in_p(31, tail(ins)))
        )

# Classify an x86-64 instruction touching rbp (5) as a memory base or index: `('load . disp)`, `('store . disp)`,
# `('bad . 0)` (indexed/lea rbp), or nil when it does not address via rbp.
def xa_be_leaf_x64_rbp_mem(ins):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return None
    elif (al_truthy(xa_be_x64_leaf_in_p(op, [2, 38, 95, 114, 135, 143, 245])) and
        al_equal(nth(2, ins), 5)):
        return cons(sym("load"), nth(3, ins))
    elif (al_truthy(xa_be_x64_leaf_in_p(op, [3, 39, 96, 115, 136, 142, 144])) and
        al_equal(nth(1, ins), 5)):
        return cons(sym("store"), nth(2, ins))
    elif (al_truthy(xa_be_x64_leaf_in_p(op, [14, 40, 42, 44, 120, 148, 187, 196, 197, 246, 247])) and
        (al_equal(nth(2, ins), 5) or
            ((xa_list_len(ins) > 3) and (not al_num_eq(op, 14)) and al_equal(nth(3, ins), 5)))):
        return cons(sym("bad"), 0)
    elif (al_truthy(xa_be_x64_leaf_in_p(op, [41, 43, 45, 188, 248])) and
        (al_equal(nth(1, ins), 5) or al_equal(nth(2, ins), 5))):
        return cons(sym("bad"), 0)
    else:
        return None

# Classify an AArch64 instruction touching x29 (29) as a memory base: `('load . disp)`, `('store . disp)`,
# `('bad . 0)` (pair/register-offset x29), or nil when it does not address via x29.
def xa_be_leaf_a64_fp_mem(ins):
    op = (head(ins) if pairp(ins) else None)
    if (not symbolp(op)):
        return None
    elif (al_truthy(xa_be_x64_leaf_in_p(
            op,
            [
                sym("ldr-x"),
                sym("ldr-w"),
                sym("ldrsw-x"),
                sym("ldr-h"),
                sym("ldrsh-x"),
                sym("ldr-b"),
                sym("ldrsb-x"),
                sym("ldr-d"),
                sym("ldr-s"),
                sym("ldur-x"),
                sym("ldur-w"),
                sym("ldursw-x"),
                sym("ldur-h"),
                sym("ldursh-x"),
                sym("ldur-b"),
                sym("ldursb-x"),
                sym("ldur-d"),
                sym("ldur-s")
            ]
        )) and
        al_equal(nth(2, ins), 29)):
        return cons(sym("load"), nth(3, ins))
    elif (al_truthy(xa_be_x64_leaf_in_p(
            op,
            [
                sym("str-x"),
                sym("str-w"),
                sym("str-h"),
                sym("str-b"),
                sym("str-d"),
                sym("str-s"),
                sym("stur-x"),
                sym("stur-w"),
                sym("stur-h"),
                sym("stur-b"),
                sym("stur-d"),
                sym("stur-s")
            ]
        )) and
        al_equal(nth(2, ins), 29)):
        return cons(sym("store"), nth(3, ins))
    elif (al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldp-off"), sym("stp-off"), sym("ldp-d-off"), sym("stp-d-off")])) and
        al_equal(nth(3, ins), 29)):
        return cons(sym("bad"), 0)
    elif (al_truthy(xa_be_x64_leaf_in_p(
            op,
            [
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
                sym("str-rs")
            ]
        )) and
        (al_equal(nth(2, ins), 29) or al_equal(nth(3, ins), 29))):
        return cons(sym("bad"), 0)
    else:
        return None

# Slice elements [i, vec-len(v)) of vector v as a list.
def xa_be_leaf_vec_slice(v, i):
    return xa_be_leaf_vec_slice_acc(v, i, None)

def xa_be_leaf_vec_slice_acc(v, i, acc):
    if (i >= al_len(v)):
        return reverse(acc)
    else:
        return xa_be_leaf_vec_slice_acc(v, al_wrap((i + 1)), cons(al_vec_ref(v, i), acc))

# Fail-closed AArch64 GPR read classifier for scratch-liveness verification (`ret` implicitly reads x0..x7 and
# x19..x30; `cbz`/`cbnz`/`tbz`/`tbnz` read pos 1; unknown opcodes answer t).
def xa_be_a64_leaf_reads_gpr_p(ins, r):
    op = (head(ins) if pairp(ins) else None)
    if (not symbolp(op)):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("lbl"),
            sym("nop"),
            sym("b"),
            sym("bcond"),
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fsqrt-d"),
            sym("frintm-d"),
            sym("frintp-d"),
            sym("frintz-d"),
            sym("fmov-dd"),
            sym("fcvt-ds"),
            sym("fcvt-sd"),
            sym("fmadd-d"),
            sym("fmsub-d"),
            sym("fcmp-d"),
            sym("fcsel-d"),
            sym("movz"),
            sym("movn"),
            sym("cset"),
            sym("adr-ldr-x"),
            sym("fmov-xd")
        ]
    )):
        return None
    elif al_eq(op, sym("ret")):
        return ((al_bool((r >= 0)) and al_bool((r <= 7))) or (al_bool((r >= 19)) and al_bool((r <= 30))))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("movk"),
            sym("cbz"),
            sym("cbnz"),
            sym("tbz"),
            sym("tbnz"),
            sym("cmp-i"),
            sym("cmn-i"),
            sym("cmp-i12"),
            sym("cmn-i12"),
            sym("tst-bm"),
            sym("tst-bm0"),
            sym("ccmp-i")
        ]
    )):
        return al_equal(nth(1, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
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
            sym("adds-i"),
            sym("subs-i"),
            sym("adds-i12"),
            sym("subs-i12"),
            sym("fmov-dx"),
            sym("scvtf-dx"),
            sym("ldr-x"),
            sym("ldr-w"),
            sym("ldrsw-x"),
            sym("ldr-h"),
            sym("ldrsh-x"),
            sym("ldr-b"),
            sym("ldrsb-x"),
            sym("ldur-x"),
            sym("ldur-w"),
            sym("ldursw-x"),
            sym("ldur-h"),
            sym("ldursh-x"),
            sym("ldur-b"),
            sym("ldursb-x"),
            sym("ldr-d"),
            sym("ldr-s"),
            sym("ldur-d"),
            sym("ldur-s"),
            sym("str-d"),
            sym("str-s"),
            sym("stur-d"),
            sym("stur-s")
        ]
    )):
        return al_equal(nth(2, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("cmp-r"),
            sym("cmp-r-asr63"),
            sym("tst-r"),
            sym("cmp-r-lsl"),
            sym("cmp-r-lsr"),
            sym("cmp-r-asr"),
            sym("tst-r-lsl"),
            sym("tst-r-lsr"),
            sym("tst-r-asr"),
            sym("str-x"),
            sym("str-w"),
            sym("str-h"),
            sym("str-b"),
            sym("stur-x"),
            sym("stur-w"),
            sym("stur-h"),
            sym("stur-b")
        ]
    )):
        return (al_equal(nth(1, ins), r) or al_equal(nth(2, ins), r))
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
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
            sym("sdiv"),
            sym("udiv"),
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
            sym("csel"),
            sym("csinc"),
            sym("csinv"),
            sym("csneg"),
            sym("ldr-rx"),
            sym("ldr-rw"),
            sym("ldr-rh"),
            sym("ldr-rb"),
            sym("ldrsw-rx"),
            sym("ldrsh-rx"),
            sym("ldrsb-rx"),
            sym("ldr-rd"),
            sym("ldr-rs"),
            sym("str-rd"),
            sym("str-rs")
        ]
    )):
        return (al_equal(nth(2, ins), r) or al_equal(nth(3, ins), r))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")])):
        return (al_equal(nth(1, ins), r) or (al_equal(nth(2, ins), r) or al_equal(nth(3, ins), r)))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("madd"), sym("msub")])):
        return (al_equal(nth(2, ins), r) or (al_equal(nth(3, ins), r) or al_equal(nth(4, ins), r)))
    elif al_eq(op, sym("ldp-off")):
        return al_equal(nth(3, ins), r)
    elif al_eq(op, sym("stp-off")):
        return (al_equal(nth(1, ins), r) or (al_equal(nth(2, ins), r) or al_equal(nth(3, ins), r)))
    else:
        return True

# True when AArch64 MIR instruction `ins` unconditionally overwrites all of GPR `r` without reading `r`.
def xa_be_a64_leaf_pure_def_gpr_p(ins, r):
    return (
        (
            (
                lambda op:
                    (
                        True
                        if (al_eq(op, sym("ldp-off")) and (al_equal(nth(1, ins), r) or al_equal(nth(2, ins), r)))
                        else (
                            al_equal(nth(1, ins), r)
                            if al_truthy(xa_be_x64_leaf_in_p(
                                op,
                                [
                                    sym("movz"),
                                    sym("movn"),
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
                                    sym("sdiv"),
                                    sym("udiv"),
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
                                    sym("csel"),
                                    sym("csinc"),
                                    sym("csinv"),
                                    sym("csneg"),
                                    sym("cset"),
                                    sym("adr-ldr-x"),
                                    sym("fmov-xd"),
                                    sym("ldr-x"),
                                    sym("ldr-w"),
                                    sym("ldrsw-x"),
                                    sym("ldr-h"),
                                    sym("ldrsh-x"),
                                    sym("ldr-b"),
                                    sym("ldrsb-x"),
                                    sym("ldur-x"),
                                    sym("ldur-w"),
                                    sym("ldursw-x"),
                                    sym("ldur-h"),
                                    sym("ldursh-x"),
                                    sym("ldur-b"),
                                    sym("ldursb-x"),
                                    sym("ldr-rx"),
                                    sym("ldr-rw"),
                                    sym("ldr-rh"),
                                    sym("ldr-rb"),
                                    sym("ldrsw-rx"),
                                    sym("ldrsh-rx"),
                                    sym("ldrsb-rx")
                                ]
                            ))
                            else None
                        )
                    )
            )(head(ins))
            if (not al_truthy(xa_be_a64_leaf_reads_gpr_p(ins, r)))
            else None
        )
        if pairp(ins)
        else None
    )

# Prove AArch64 GPR `r` (specifically `x16` after a spilled `raw-f64` copy pair) is never read before being
# defined on any reachable path from index `start` (catches `ret`, branch, ALU, move, store, and unknown-op reads).
def xa_be_a64_leaf_reg_dead_p(code, start, r, lbls, bail):
    return xa_be_a64_leaf_reg_dead_wl(code, [start], r, lbls, bail, {})

def xa_be_a64_leaf_reg_dead_wl(code, wl, r, lbls, bail, seen):
    if (wl is None):
        return True
    else:
        i = head(wl)
        rest = tail(wl)
        if (i in seen):
            return xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, seen)
        elif ((i < 0) or (i >= al_len(code))):
            return None
        else:
            ins = al_vec_ref(code, i)
            op = (head(ins) if pairp(ins) else None)
            s1 = map_put(seen, i, True)
            l = xa_be_leaf_mir_br_lbl(ins, "aarch64")
            bail_p = (al_bool((not (bail is None))) and al_equal(l, bail))
            if (not symbolp(op)):
                return None
            elif al_eq(op, sym("lbl")):
                return xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), rest), r, lbls, bail, s1)
            elif al_truthy(xa_be_a64_leaf_reads_gpr_p(ins, r)):
                return None
            elif al_eq(op, sym("ret")):
                return xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, s1)
            elif al_eq(op, sym("b")):
                if al_truthy(bail_p):
                    if al_equal(r, 16):
                        return xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, s1)
                    else:
                        return None
                elif (l in lbls):
                    return xa_be_a64_leaf_reg_dead_wl(code, cons(lbls.get(l), rest), r, lbls, bail, s1)
                else:
                    return None
            elif (not (l is None)):
                if al_truthy(bail_p):
                    if al_equal(r, 16):
                        return xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), rest), r, lbls, bail, s1)
                    else:
                        return None
                elif (l in lbls):
                    return xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), cons(lbls.get(l), rest)), r, lbls, bail, s1)
                else:
                    return None
            elif al_truthy(xa_be_a64_leaf_pure_def_gpr_p(ins, r)):
                return xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, s1)
            else:
                return xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), rest), r, lbls, bail, s1)

# True when GPR dst satisfies the exact descriptor home for an integer/bool/ptr stack load (`scratch` for spilled homes;
# `'reg` wildcard is never admitted).
def xa_be_leaf_stk_gpr_home_ok_p(dst, home, isa, scratch):
    return (
        (al_equal(dst, tail(home)) if (pairp(home) and al_eq(head(home), sym("gpr"))) else (al_equal(dst, scratch) if (pairp(home) and al_eq(head(home), sym("mem"))) else None))
        if al_truthy(xa_be_leaf_stk_gpr_ok_p(dst, isa))
        else None
    )

# True when x86-64 MIR instruction `ins` is one straight-line in-place `r11` tag-conversion op.
def xa_be_leaf_x64_r11_conv_p(ins):
    return (
        al_equal(ins, [34, 11, 3]) or
        (
            al_equal(ins, [28, 11, 11]) or
            (
                al_equal(ins, [10, 11, 0]) or
                (al_equal(ins, [140, "ne", 11]) or (al_equal(ins, [141, 11]) or al_equal(ins, [56, 11, 11])))
            )
        )
    )

# Index immediately after `(3 5 off 11)` following 0..fuel straight-line r11 tag-conversion ops, or -1 on mismatch.
def xa_be_leaf_x64_mem_store_end(code, j, off, fuel):
    if ((j >= al_len(code)) or (fuel < 0)):
        return -1
    elif al_equal(al_vec_ref(code, j), [3, 5, off, 11]):
        return al_wrap((j + 1))
    elif al_truthy(xa_be_leaf_x64_r11_conv_p(al_vec_ref(code, j))):
        return xa_be_leaf_x64_mem_store_end(code, al_wrap((j + 1)), off, al_wrap((fuel - 1)))
    else:
        return -1

# Legacy boolean wrapper for spilled non-f64 x86-64 store verification.
def xa_be_leaf_x64_mem_store_ok_p(code, j, off, fuel):
    return al_bool((xa_be_leaf_x64_mem_store_end(code, j, off, fuel) > 0))

# Verify a spilled non-f64 x86-64 caller-stack unit from conversion start j0: exact store `(3 5 off 11)` after 0..4
# straight-line r11 conversions AND `r11` provably dead on every path after that store; returns end index or -1.
def xa_be_leaf_x64_mem_unit_end(code, j0, off, tails):
    end = xa_be_leaf_x64_mem_store_end(code, j0, off, 4)
    if ((end > 0) and
        al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, end), 11, tails, {}))):
        return end
    else:
        return -1

# True when AArch64 MIR instruction `ins` is one straight-line in-place `x16` tag-conversion op.
def xa_be_leaf_a64_x16_conv_p(ins):
    return al_or(
        (
            (
                (al_equal(nth(1, ins), 16) and al_equal(nth(2, ins), 16))
                if al_truthy(xa_be_x64_leaf_in_p(head(ins), [sym("ubfm"), sym("sbfm")]))
                else None
            )
            if pairp(ins)
            else None
        ),
        lambda: (
            al_equal(ins, [sym("tst-bm"), 16, 0, 7]) or
            (al_equal(ins, [sym("cmp-i"), 16, 0]) or al_equal(ins, [sym("cset"), 16, "ne"]))
        )
    )

# Index immediately after `(stur-x 16 29 off)` following 0..fuel straight-line x16 tag-conversion ops, or -1.
def xa_be_leaf_a64_mem_store_end(code, j, off, fuel):
    if ((j >= al_len(code)) or (fuel < 0)):
        return -1
    elif al_equal(al_vec_ref(code, j), [sym("stur-x"), 16, 29, off]):
        return al_wrap((j + 1))
    elif al_truthy(xa_be_leaf_a64_x16_conv_p(al_vec_ref(code, j))):
        return xa_be_leaf_a64_mem_store_end(code, al_wrap((j + 1)), off, al_wrap((fuel - 1)))
    else:
        return -1

# Legacy boolean wrapper for spilled non-f64 AArch64 store verification.
def xa_be_leaf_a64_mem_store_ok_p(code, j, off, fuel):
    return al_bool((xa_be_leaf_a64_mem_store_end(code, j, off, fuel) > 0))

# Verify a spilled non-f64 AArch64 caller-stack unit from conversion start j0: exact store `(stur-x 16 29 off)`
# after 0..3 straight-line x16 conversions AND `x16` provably dead on every path after that store; returns end or -1.
def xa_be_leaf_a64_mem_unit_end(code, j0, off, lbls, bail):
    end = xa_be_leaf_a64_mem_store_end(code, j0, off, 3)
    if ((end > 0) and al_truthy(xa_be_a64_leaf_reg_dead_p(code, end, 16, lbls, bail))):
        return end
    else:
        return -1

# True when any register id in list `rs` is already present in map `m`.
def xa_be_leaf_any_in_map_p(rs, m):
    if (rs is None):
        return None
    elif (head(rs) in m):
        return True
    else:
        return xa_be_leaf_any_in_map_p(tail(rs), m)

# Verify an x86-64 caller-stack access at index i (Section 3.5): returns 0 when code[i] does not touch [rbp + >=0]
# (and does not illegally touch rsp/rbp), `(list unit-len disp written-gprs home-gpr)` when it is a verified read-only
# caller-stack load unit (`raw-i32` mov-rm32+movsx-rr pair, spilled `raw-f64` r11 pair, spilled non-f64 unit with
# scratch-dead walk after its store, or exact-width load into its exact descriptor home), or 'bad on any violation.
def xa_be_leaf_x64_stk_at(code, i, stk_desc, flo, fhi, win64_p, tails):
    ins = al_vec_ref(code, i)
    rm = xa_be_leaf_x64_rbp_mem(ins)
    if (rm is None):
        if al_truthy(xa_be_leaf_x64_touches_fp_sp_p(ins)):
            return sym("bad")
        else:
            return 0
    elif al_eq(head(rm), sym("bad")):
        return sym("bad")
    elif ((not numberp(tail(rm))) or (tail(rm) < 0)):
        op = head(ins)
        if (numberp(tail(rm)) and
            al_truthy(xa_be_leaf_priv_slot_p(tail(rm), flo, fhi)) and
            ((al_num_eq(op, 2) and (not al_truthy(xa_be_leaf_x64_fp_sp_p(nth(1, ins))))) or
                (al_num_eq(op, 3) and (not al_truthy(xa_be_leaf_x64_fp_sp_p(nth(3, ins))))) or
                al_num_eq(op, 95) or
                al_num_eq(op, 96) or
                al_num_eq(op, 142))):
            return 0
        else:
            return sym("bad")
    elif al_eq(head(rm), sym("store")):
        return sym("bad")
    else:
        op = head(ins)
        disp = tail(rm)
        e = xa_be_leaf_stk_entry(stk_desc, disp)
        if ((e is None) or al_eq(nth(3, e), sym("dead"))):
            return sym("bad")
        else:
            tag = nth(1, e)
            home = nth(3, e)
            nx = (al_vec_ref(code, al_wrap((i + 1))) if (al_wrap((i + 1)) < al_len(code)) else None)
            if al_equal(tag, "raw-i32"):
                if (al_num_eq(op, 135) and
                    al_truthy(xa_be_leaf_stk_gpr_ok_p(nth(1, ins), "x86-64")) and
                    pairp(nx) and
                    al_equal(head(nx), 145) and
                    al_equal(nth(1, nx), 32) and
                    al_equal(nth(3, nx), nth(1, ins)) and
                    al_truthy(xa_be_leaf_stk_gpr_home_ok_p(nth(2, nx), home, "x86-64", 11))):
                    treg = nth(1, ins)
                    dreg = nth(2, nx)
                    if (pairp(home) and al_eq(head(home), sym("mem"))):
                        end = xa_be_leaf_x64_mem_unit_end(code, al_wrap((i + 2)), tail(home), tails)
                        if ((end > 0) and
                            (al_equal(treg, 11) or
                                al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, al_wrap((i + 2))), treg, tails, {})))):
                            return [al_wrap((end - i)), disp, ([11] if al_equal(treg, 11) else [treg, 11]), None]
                        else:
                            return sym("bad")
                    elif (al_equal(treg, dreg) or
                        al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, al_wrap((i + 2))), treg, tails, {}))):
                        return [2, disp, ([dreg] if al_equal(treg, dreg) else [treg, dreg]), dreg]
                    else:
                        return sym("bad")
                else:
                    return sym("bad")
            elif al_equal(tag, "raw-f64"):
                if (pairp(home) and al_eq(head(home), sym("mem"))):
                    if (al_equal(ins, [2, 11, 5, disp]) and
                        al_equal(nx, [3, 5, tail(home), 11]) and
                        al_truthy(xa_be_leaf_priv_slot_p(tail(home), flo, fhi)) and
                        al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, al_wrap((i + 2))), 11, tails, {}))):
                        return [2, disp, [11], None]
                    else:
                        return sym("bad")
                elif (al_num_eq(op, 95) and
                    al_truthy(xa_be_x64_leaf_xmm_ok_p(nth(1, ins), win64_p)) and
                    al_equal(home, cons(sym("fpr"), nth(1, ins)))):
                    return [1, disp, None, None]
                else:
                    return sym("bad")
            elif ((al_equal(tag, "raw-u32") and al_num_eq(op, 135)) or
                (al_equal(tag, "raw-bool") and al_num_eq(op, 38)) or
                ((not al_equal(tag, "raw-u32")) and (not al_equal(tag, "raw-bool")) and al_num_eq(op, 2))):
                if al_truthy(xa_be_leaf_stk_gpr_home_ok_p(nth(1, ins), home, "x86-64", 11)):
                    if (pairp(home) and al_eq(head(home), sym("mem"))):
                        end = xa_be_leaf_x64_mem_unit_end(code, al_wrap((i + 1)), tail(home), tails)
                        if (end > 0):
                            return [al_wrap((end - i)), disp, [11], None]
                        else:
                            return sym("bad")
                    else:
                        return [1, disp, [nth(1, ins)], nth(1, ins)]
                else:
                    return sym("bad")
            else:
                return sym("bad")

# Verify an AArch64 caller-stack access at index i (Section 3.5): returns 0, `(list unit-len disp written-gprs home-gpr)`, or 'bad.
def xa_be_leaf_a64_stk_at(code, i, stk_desc, flo, fhi, lbls, bail):
    ins = al_vec_ref(code, i)
    rm = xa_be_leaf_a64_fp_mem(ins)
    if (rm is None):
        if al_truthy(xa_be_leaf_a64_touches_fp_sp_p(ins)):
            return sym("bad")
        else:
            return 0
    elif al_eq(head(rm), sym("bad")):
        return sym("bad")
    elif ((not numberp(tail(rm))) or (tail(rm) < 0)):
        op = head(ins)
        if (numberp(tail(rm)) and
            al_truthy(xa_be_leaf_priv_slot_p(tail(rm), flo, fhi)) and
            ((al_eq(op, sym("ldur-x")) and (not al_truthy(xa_be_leaf_a64_fp_sp_p(nth(1, ins))))) or
                (al_eq(op, sym("stur-x")) and (not al_truthy(xa_be_leaf_a64_fp_p(nth(1, ins))))) or
                al_eq(op, sym("ldur-d")) or
                al_eq(op, sym("stur-d")))):
            return 0
        else:
            return sym("bad")
    elif al_eq(head(rm), sym("store")):
        return sym("bad")
    else:
        op = head(ins)
        disp = tail(rm)
        e = xa_be_leaf_stk_entry(stk_desc, disp)
        if ((e is None) or al_eq(nth(3, e), sym("dead"))):
            return sym("bad")
        else:
            tag = nth(1, e)
            home = nth(3, e)
            nx = (al_vec_ref(code, al_wrap((i + 1))) if (al_wrap((i + 1)) < al_len(code)) else None)
            if al_equal(tag, "raw-f64"):
                if (pairp(home) and al_eq(head(home), sym("mem"))):
                    if (al_equal(ins, [sym("ldr-x"), 16, 29, disp]) and
                        al_equal(nx, [sym("stur-x"), 16, 29, tail(home)]) and
                        al_truthy(xa_be_leaf_priv_slot_p(tail(home), flo, fhi)) and
                        al_truthy(xa_be_a64_leaf_reg_dead_p(code, al_wrap((i + 2)), 16, lbls, bail))):
                        return [2, disp, [16], None]
                    else:
                        return sym("bad")
                elif (al_eq(op, sym("ldr-d")) and
                    al_truthy(xa_be_leaf_stk_fpr_ok_p(nth(1, ins), "aarch64", None)) and
                    al_equal(home, cons(sym("fpr"), nth(1, ins)))):
                    return [1, disp, None, None]
                else:
                    return sym("bad")
            elif ((al_equal(tag, "raw-i32") and al_eq(op, sym("ldrsw-x"))) or
                (al_equal(tag, "raw-u32") and al_eq(op, sym("ldr-w"))) or
                (al_equal(tag, "raw-bool") and al_eq(op, sym("ldr-b"))) or
                ((not al_equal(tag, "raw-i32")) and
                    (not al_equal(tag, "raw-u32")) and
                    (not al_equal(tag, "raw-bool")) and
                    al_eq(op, sym("ldr-x")))):
                if al_truthy(xa_be_leaf_stk_gpr_home_ok_p(nth(1, ins), home, "aarch64", 16)):
                    if (pairp(home) and al_eq(head(home), sym("mem"))):
                        end = xa_be_leaf_a64_mem_unit_end(code, al_wrap((i + 1)), tail(home), lbls, bail)
                        if (end > 0):
                            return [al_wrap((end - i)), disp, [16], None]
                        else:
                            return sym("bad")
                    else:
                        return [1, disp, [nth(1, ins)], nth(1, ins)]
                else:
                    return sym("bad")
            else:
                return sym("bad")

# Forward OR fixpoint of `touched` (a NON_PRE instruction executed) AND caller-stack load verification (Section 3.5)
# over the clone CFG from entry (index 0, synthetic incoming `false`). When `div-pre-ok-p` is `t` (passed ONLY after
# `xa-be-x64-leaf-div-ok-p` / `xa-be-a64-leaf-div-ok-p` proved every division in `code` non-trapping and witness-bound),
# verified non-trapping `div`/`idiv`/`sdiv`/`udiv` stay replayable in `PRE` (zero memory, zero FP, zero `#DE`).
def xa_be_leaf_prefix_ok_ex2_p(code, isa, bail, stk_desc, flo, fhi, win64_p, div_pre_ok_p):
    if (not al_truthy(xa_be_leaf_stk_desc_ok_p(stk_desc, isa, flo, fhi, win64_p))):
        return None
    else:
        x64_p = al_equal(isa, "x86-64")
        lbl_op = (0 if al_truthy(x64_p) else sym("lbl"))
        lbls = xa_be_leaf_mir_labels(code, 0, lbl_op, {})
        tails0 = (xa_be_x64_leaf_label_tails(xa_be_leaf_vec_slice(code, 0), {}) if al_truthy(x64_p) else None)
        tails = (map_put(tails0, bail, [[21]]) if (al_truthy(x64_p) and (not (bail is None))) else tails0)
        ctx = [code, isa, bail, lbls, stk_desc, flo, fhi, win64_p, tails, div_pre_ok_p]
        lbl0_p = (al_bool((al_len(code) > 0)) and (pairp(code[0]) and al_equal(head(code[0]), lbl_op)))
        loop0_p = (
            (xa_be_leaf_mir_has_br_to_p(code, 0, isa, nth(1, code[0])) if pairp(stk_desc) else None)
            if al_truthy(lbl0_p)
            else None
        )
        r0 = (
            sym("fail")
            if al_truthy(loop0_p)
            else xa_be_leaf_prefix_blk_ex(ctx, (1 if al_truthy(lbl0_p) else 0), None, True, {}, {}, None)
        )
        if al_eq(r0, sym("fail")):
            return None
        else:
            return xa_be_leaf_prefix_wl_ex(ctx, r0, map_put({}, 0, None))

# Legacy 7-arg entry (unwitnessed divisions remain NON_PRE).
def xa_be_leaf_prefix_ok_ex_p(code, isa, bail, stk_desc, flo, fhi, win64_p):
    return xa_be_leaf_prefix_ok_ex2_p(code, isa, bail, stk_desc, flo, fhi, win64_p, None)

# Legacy 3-arg entry for existing callers/selftests (zero caller-stack slots allowed, divisions NON_PRE).
def xa_be_leaf_prefix_ok_p(code, isa, bail):
    return xa_be_leaf_prefix_ok_ex2_p(code, isa, bail, None, -4096, 0, None, None)

# Worklist over `(index . touched)` block-start states (every queued block after index 0 runs with in-entry-p = nil).
def xa_be_leaf_prefix_wl_ex(ctx, wl, st):
    if (wl is None):
        return True
    else:
        i = head(head(wl))
        tin = tail(head(wl))
        old = (st.get(i) if (i in st) else sym("none"))
        if (al_equal(old, True) or (al_equal(old, None) and (tin is None))):
            return xa_be_leaf_prefix_wl_ex(ctx, tail(wl), st)
        else:
            nt = (tin if al_truthy(tin) else al_equal(old, True))
            r = xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + 1)), nt, None, None, None, tail(wl))
            if al_eq(r, sym("fail")):
                return None
            else:
                return xa_be_leaf_prefix_wl_ex(ctx, r, map_put(st, i, nt))

# True when ins is a pure bit-exact entry-parcopy FPR register move (`movsd-xx` / `movdqa` on x86-64, `fmov-dd` on
# AArch64) touching only allowed volatile FPRs (changes zero MXCSR/FPSR flags and zero memory; Section 3.5 entry
# parallel copies, admitted strictly while in the entry unpacking prefix `ie-p` before any NON_PRE op).
def xa_be_leaf_entry_fpr_copy_p(ins, isa, win64_p):
    return (
        (
            (
                (
                    xa_be_leaf_stk_fpr_ok_p(nth(2, ins), isa, win64_p)
                    if al_truthy(xa_be_leaf_stk_fpr_ok_p(nth(1, ins), isa, win64_p))
                    else None
                )
                if al_truthy(xa_be_x64_leaf_in_p(head(ins), [94, 152]))
                else None
            )
            if al_equal(isa, "x86-64")
            else (
                (
                    xa_be_leaf_stk_fpr_ok_p(nth(2, ins), isa, None)
                    if al_truthy(xa_be_leaf_stk_fpr_ok_p(nth(1, ins), isa, None))
                    else None
                )
                if al_eq(head(ins), sym("fmov-dd"))
                else None
            )
        )
        if pairp(ins)
        else None
    )

# Walk straight-line code from i with touched state tin, entry-prefix flag ie-p, loaded-displacement map loaded,
# and loaded-GPR-home map lgprs; returns updated worklist or 'fail on any violation.
def xa_be_leaf_prefix_blk_ex(ctx, i, tin, ie_p, loaded, lgprs, wl):
    code = ctx[0]
    isa = ctx[1]
    bail = ctx[2]
    lbls = ctx[3]
    stk_desc = ctx[4]
    flo = ctx[5]
    fhi = ctx[6]
    win64_p = ctx[7]
    tails = ctx[8]
    div_pre_p = ctx[9]
    if (i >= al_len(code)):
        if (al_truthy(ie_p) and (not al_truthy(xa_be_leaf_stk_all_loaded_p(stk_desc, loaded)))):
            return sym("fail")
        else:
            return wl
    else:
        ins = al_vec_ref(code, i)
        x64_p = al_equal(isa, "x86-64")
        lbl_p = (pairp(ins) and al_equal(head(ins), (0 if al_truthy(x64_p) else sym("lbl"))))
        l = xa_be_leaf_mir_br_lbl(ins, isa)
        bail_p = (al_bool((not (bail is None))) and al_equal(l, bail))
        if (al_truthy(lbl_p) and (i > 0)):
            if (al_truthy(ie_p) and (not al_truthy(xa_be_leaf_stk_all_loaded_p(stk_desc, loaded)))):
                return sym("fail")
            else:
                return cons(cons(i, tin), wl)
        elif (al_truthy(bail_p) and al_truthy(tin)):
            return sym("fail")
        else:
            stk = (
                xa_be_leaf_x64_stk_at(code, i, stk_desc, flo, fhi, win64_p, tails)
                if al_truthy(x64_p)
                else xa_be_leaf_a64_stk_at(code, i, stk_desc, flo, fhi, lbls, bail)
            )
            if al_eq(stk, sym("bad")):
                return sym("fail")
            elif pairp(stk):
                ulen = nth(0, stk)
                disp = nth(1, stk)
                wgprs = nth(2, stk)
                hgpr = nth(3, stk)
                if (al_truthy(tin) or
                    (not al_truthy(ie_p)) or
                    (disp in loaded) or
                    al_truthy(xa_be_leaf_any_in_map_p(wgprs, lgprs))):
                    return sym("fail")
                else:
                    return xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + ulen)), None, ie_p, map_put(loaded, disp, True), (lgprs if (hgpr is None) else map_put(lgprs, hgpr, True)), wl)
            else:
                pre_ok = al_or(
                    (
                        xa_be_x64_leaf_pre_ins_ex_p(ins, flo, fhi)
                        if al_truthy(x64_p)
                        else xa_be_a64_leaf_pre_ins_ex_p(ins, flo, fhi)
                    ),
                    lambda: al_or(
                        (
                            (
                                (
                                    xa_be_x64_leaf_in_p(head(ins), [65, 66])
                                    if al_truthy(x64_p)
                                    else xa_be_x64_leaf_in_p(head(ins), [sym("sdiv"), sym("udiv")])
                                )
                                if pairp(ins)
                                else None
                            )
                            if al_truthy(div_pre_p)
                            else None
                        ),
                        lambda: (
                            (xa_be_leaf_entry_fpr_copy_p(ins, isa, win64_p) if (not al_truthy(tin)) else None)
                            if al_truthy(ie_p)
                            else None
                        )
                    )
                )
                t1 = (tin if al_truthy(tin) else al_bool((not al_truthy(pre_ok))))
                ie1 = (
                    (al_bool((l is None)) and (al_bool((not al_truthy(lbl_p))) and al_bool((not al_truthy(t1)))))
                    if al_truthy(ie_p)
                    else None
                )
                exiting_ie = (
                    (True if (not al_truthy(ie1)) else xa_be_leaf_mir_term_p(ins, isa))
                    if al_truthy(ie_p)
                    else None
                )
                if (al_truthy(exiting_ie) and (not al_truthy(xa_be_leaf_stk_all_loaded_p(stk_desc, loaded)))):
                    return sym("fail")
                elif al_truthy(xa_be_leaf_mir_term_p(ins, isa)):
                    if ((l is None) or al_truthy(bail_p)):
                        return wl
                    elif (l in lbls):
                        return cons(cons(lbls.get(l), tin), wl)
                    else:
                        return sym("fail")
                elif ((not (l is None)) and (not al_truthy(bail_p))):
                    if (l in lbls):
                        return xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + 1)), t1, None, None, None, cons(cons(lbls.get(l), tin), wl))
                    else:
                        return sym("fail")
                else:
                    return xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + 1)), t1, ie1, (loaded if al_truthy(ie1) else None), (lgprs if al_truthy(ie1) else None), wl)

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

# Inverse x86-64 condition code ("" for unknown).
def xa_be_x64_leaf_inv_cc(cc):
    if al_equal(cc, "e"):
        return "ne"
    elif al_equal(cc, "ne"):
        return "e"
    elif al_equal(cc, "g"):
        return "le"
    elif al_equal(cc, "le"):
        return "g"
    elif al_equal(cc, "ge"):
        return "l"
    elif al_equal(cc, "l"):
        return "ge"
    elif al_equal(cc, "a"):
        return "be"
    elif al_equal(cc, "be"):
        return "a"
    elif al_equal(cc, "ae"):
        return "b"
    elif al_equal(cc, "b"):
        return "ae"
    elif al_equal(cc, "s"):
        return "ns"
    elif al_equal(cc, "ns"):
        return "s"
    else:
        return ""

# Reaching straight-line flag-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
# branches, or flag-writers (Section 3.4 (d)), or nil.
def xa_be_x64_leaf_reach_flag_any(code, p):
    return xa_be_x64_leaf_rfa_loop(code, al_wrap((p - 1)))

def xa_be_x64_leaf_rfa_loop(code, q):
    if (q < 0):
        return None
    else:
        ins = al_vec_ref(code, q)
        op = (head(ins) if pairp(ins) else None)
        if ((not numberp(op)) or al_equal(op, 0) or al_truthy(xa_be_x64_leaf_in_p(op, [5, 6, 7, 8, 21]))):
            return None
        elif al_truthy(xa_be_x64_leaf_flags_may_write_p(ins)):
            return cons(q, ins)
        else:
            return xa_be_x64_leaf_rfa_loop(code, al_wrap((q - 1)))

# True when no instruction in index range [lo, hi) writes GPR r.
def xa_be_x64_leaf_no_write_in(code, lo, hi, r):
    if (lo >= hi):
        return True
    elif al_truthy(xa_be_x64_leaf_writes_p(al_vec_ref(code, lo), r)):
        return None
    else:
        return xa_be_x64_leaf_no_write_in(code, al_wrap((lo + 1)), hi, r)

# True when branch at index p with condition cc (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`
# via its reaching flag-defining instruction `(q . ti)`: `ti` tests register `tr`, `tr` is untouched in `(q, p)`,
# `ti` + `cc` prove `tr != 0`, AND `same-val-p` proves `tr == cur` at `p - 1` (handling peephole copy-propagation
# of `mov cur, tr; test tr, tr; jcc` with zero intervening labels or writes to `cur`/`tr`).
def xa_be_x64_leaf_nz_at_p(code, p, cc, taken_p, cur):
    rf = xa_be_x64_leaf_reach_flag_any(code, p)
    q = (head(rf) if al_truthy(rf) else -1)
    ti = (tail(rf) if al_truthy(rf) else None)
    tr = (nth(1, ti) if (al_truthy(ti) and pairp(tail(ti)) and numberp(nth(1, ti))) else None)
    return (
        (
            (
                xa_be_x64_leaf_same_val_p(code, al_wrap((p - 1)), tr, cur)
                if al_truthy(xa_be_x64_leaf_nz_branch_p(ti, cc, taken_p, tr))
                else None
            )
            if al_truthy(xa_be_x64_leaf_no_write_in(code, al_wrap((q + 1)), p, tr))
            else None
        )
        if al_truthy(tr)
        else None
    )

# True when `test-ins` immediately feeding branch condition `cc` (taken when `taken-p`, else fallthrough) proves
# full-width 64-bit `cur != 0`: ZF-producing zero tests for `ne`, `test r, r` / `cmp r, 0` for `s`, and `test r, r` /
# `cmp r, i32` for ordered nonzero bounds (`g` with c>=0, `ge` with c>=1, `l` with c<=0, `le` with c<=-1, `a`, `ae` with c!=0).
def xa_be_x64_leaf_nz_branch_p(test_ins, cc, taken_p, cur):
    if (test_ins is None):
        return None
    else:
        ecc = (cc if al_truthy(taken_p) else xa_be_x64_leaf_inv_cc(cc))
        if al_equal(ecc, "ne"):
            return xa_be_x64_leaf_zero_test_p(test_ins, cur)
        elif al_equal(ecc, "s"):
            return (al_equal(test_ins, [28, cur, cur]) or al_equal(test_ins, [10, cur, 0]))
        elif al_truthy(xa_be_x64_leaf_in_p(ecc, ["g", "ge", "l", "le", "a", "ae"])):
            c = (0 if al_equal(test_ins, [28, cur, cur]) else (nth(2, test_ins) if (pairp(test_ins) and
                al_equal(head(test_ins), 10) and
                al_equal(nth(1, test_ins), cur) and
                al_truthy(xa_be_x64_leaf_i32_p(nth(2, test_ins)))) else None))
            if (c is None):
                return None
            elif al_equal(ecc, "g"):
                return al_bool((c >= 0))
            elif al_equal(ecc, "ge"):
                return al_bool((c >= 1))
            elif al_equal(ecc, "l"):
                return al_bool((c <= 0))
            elif al_equal(ecc, "le"):
                return al_bool((c <= -1))
            elif al_equal(ecc, "a"):
                return True
            elif al_equal(ecc, "ae"):
                return al_bool((not al_num_eq(c, 0)))
            else:
                return None
        else:
            return None

# W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
# starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
# other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
# test never satisfies W1 (Sol R2-H1). W2: only a zero or ordered nonzero test of the chain register (or a straight-line
# copy alias proved equal by `same-val-p`) whose nonzero edge leads to the division, never a constant. Copy links are
# `mov cur, src` and, ONLY under `('w2 . t)`, at most one `sar cur, 3` whose input carries a MIR low3-zero proof.
def xa_be_x64_leaf_wwalk(code, lbls, preds, p, cur, sar_p, w, zin, seen, fuel):
    if ((p < 0) or (fuel <= 0)):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 0):
            l = nth(1, ins)
            prev = (seen.get(l) if (l in seen) else None)
            st = cons(cur, sar_p)
            if al_truthy(member(st, prev)):
                return True
            elif (al_num_eq(p, 0) or ((not (l in preds)) and (xa_be_leaf_mir_fall_pred(code, p, "x86-64") < 0))):
                return None
            else:
                return xa_be_x64_leaf_wpreds(code, lbls, preds, (preds.get(l) if (l in preds) else None), xa_be_leaf_mir_fall_pred(code, p, "x86-64"), cur, sar_p, w, zin, map_put(seen, l, cons(st, prev)), al_wrap((fuel - 1)))
        elif (cur < 0):
            if (al_equal(op, 3) and
                al_equal(nth(1, ins), 5) and
                al_equal(nth(2, ins), cur) and
                numberp(nth(3, ins)) and
                (nth(3, ins) >= 0)):
                return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(3, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
            elif al_truthy(xa_be_x64_leaf_slot_written_p(ins, cur)):
                return None
            else:
                return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif al_truthy(xa_be_x64_leaf_in_p(op, [5, 6])):
            if (al_truthy(xa_be_leaf_w2_p(w)) and
                al_truthy(xa_be_x64_leaf_nz_at_p(code, p, nth(1, ins), None, cur))):
                return True
            else:
                return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (not al_truthy(xa_be_x64_leaf_writes_p(ins, cur))):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_equal(op, 1) and numberp(nth(2, ins))):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(2, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_equal(op, 2) and al_equal(nth(2, ins), 5) and numberp(nth(3, ins)) and (nth(3, ins) < 0)):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(3, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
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
# taken edge of a reaching nonzero test of cur (or straight-line copy alias) is one; a `je` edge testing `cur == 0` is
# rejected; every other edge (and, under W1, every zero-test edge) continues the walk.
def xa_be_x64_leaf_wpreds(code, lbls, preds, js, fp, cur, sar_p, w, zin, seen, fuel):
    if (js is None):
        if (fp >= 0):
            return xa_be_x64_leaf_wwalk(code, lbls, preds, fp, cur, sar_p, w, zin, seen, fuel)
        else:
            return True
    else:
        j = head(js)
        b = al_vec_ref(code, j)
        rf = (
            xa_be_x64_leaf_reach_flag_any(code, j)
            if ((cur >= 0) and al_truthy(xa_be_x64_leaf_in_p(head(b), [5, 6])))
            else None
        )
        ti = (tail(rf) if al_truthy(rf) else None)
        return (
            xa_be_x64_leaf_wpreds(code, lbls, preds, tail(js), fp, cur, sar_p, w, zin, seen, fuel)
            if al_truthy((
                True
                if ((cur >= 0) and
                    al_truthy(xa_be_leaf_w2_p(w)) and
                    al_truthy(xa_be_x64_leaf_in_p(head(b), [5, 6])) and
                    al_truthy(xa_be_x64_leaf_nz_at_p(code, j, nth(1, b), True, cur)))
                else (
                    xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((j - 1)), cur, sar_p, w, zin, seen, fuel)
                    if (not ((cur >= 0) and
                        al_truthy(xa_be_x64_leaf_in_p(head(b), [5, 6])) and
                        al_equal(nth(1, b), "e") and
                        ((ti is None) or al_truthy(xa_be_x64_leaf_zero_test_p(ti, cur)))))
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
            prev = (seen.get(l) if (l in seen) else None)
            fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64")
            if al_truthy(member(r, prev)):
                return True
            elif al_num_eq(p, 0):
                return (xa_be_x64_leaf_in_p(r, zin) if (not (l in preds)) else None)
            elif ((not (l in preds)) and (fp < 0)):
                return None
            else:
                return xa_be_x64_leaf_zpreds(code, preds, (preds.get(l) if (l in preds) else None), fp, r, zin, map_put(seen, l, cons(r, prev)), al_wrap((fuel - 1)))
        elif (r < 0):
            if (al_equal(op, 3) and
                al_equal(nth(1, ins), 5) and
                al_equal(nth(2, ins), r) and
                numberp(nth(3, ins))):
                return xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), nth(3, ins), zin, seen, al_wrap((fuel - 1)))
            elif (al_equal(op, 142) and
                al_equal(nth(1, ins), 5) and
                al_equal(nth(2, ins), r) and
                numberp(nth(3, ins))):
                return al_bool(al_num_eq((tail(xa_be_leaf_iv_word(nth(3, ins))) % 8), 0))
            elif al_truthy(xa_be_x64_leaf_slot_written_p(ins, r)):
                return None
            else:
                return xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
        elif (not al_truthy(xa_be_x64_leaf_writes_p(ins, r))):
            return xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 76) and al_equal(nth(2, ins), r)):
            return xa_be_x64_leaf_zdef(code, preds, al_wrap((p - 1)), ins, op, r, zin, seen, al_wrap((fuel - 1)), (fuel >> 1))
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
    elif (al_num_eq(op, 2) and al_equal(a, 5) and numberp(nth(3, ins)) and (nth(3, ins) < 0)):
        return xa_be_x64_leaf_zwalk(code, preds, q, nth(3, ins), zin, seen, f1)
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
    elif al_num_eq(op, 76):
        return (
            xa_be_x64_leaf_zwalk(code, preds, q, nth(3, ins), zin, seen, h)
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

# True when loc is rdx (or rax for a `'rax` entry) and index p is one of THIS division's own clobbers ex:
# `(s . e)` exempts rdx; `('rax s . e)` exempts ONLY this division's straight-line rax dividend load during divisor binding.
def xa_be_x64_leaf_div_clobber_p(p, loc, ex):
    if al_equal(loc, cons(sym("gpr"), 2)):
        return xa_be_x64_leaf_ex_at_p(ex, p, None)
    elif al_equal(loc, cons(sym("gpr"), 0)):
        return xa_be_x64_leaf_ex_at_p(ex, p, True)
    else:
        return None

def xa_be_x64_leaf_ex_at_p(ex, p, rax_p):
    if (ex is None):
        return None
    else:
        it = head(ex)
        if al_truthy((
            (al_eq(head(it), sym("rax")) and al_bool(al_num_eq(head(tail(it)), p)))
            if al_truthy(rax_p)
            else (numberp(head(it)) and al_bool(al_num_eq(head(it), p)))
        )):
            return True
        else:
            return xa_be_x64_leaf_ex_at_p(tail(ex), p, rax_p)

# True when loc is rdx (or rax for a `'rax` entry) and the point just after index p lies in the shadow of one of the
# division's own clobbers ex, where that register may hold the clobber's output rather than the AIR operand.
def xa_be_x64_leaf_rdx_shadow_p(p, loc, ex):
    if al_equal(loc, cons(sym("gpr"), 2)):
        return xa_be_x64_leaf_in_shadow_p(ex, p, None)
    elif al_equal(loc, cons(sym("gpr"), 0)):
        return xa_be_x64_leaf_in_shadow_p(ex, p, True)
    else:
        return None

def xa_be_x64_leaf_in_shadow_p(ex, p, rax_p):
    if (ex is None):
        return None
    else:
        it = head(ex)
        hit = ((
            al_eq(head(it), sym("rax")) and
            (al_bool((p >= head(tail(it)))) and al_bool((p <= tail(tail(it)))))
        ) if al_truthy(rax_p) else (None if (not numberp(head(it))) else ((al_bool((p >= head(it))) and al_bool((p <= tail(it)))) if numberp(tail(it)) else al_bool((p in tail(it))))))
        if al_truthy(hit):
            return True
        else:
            return xa_be_x64_leaf_in_shadow_p(tail(ex), p, rax_p)

# Index of the nearest straight-line instruction before p loading rax (dividend setup immediately before `div`/`idiv`)
# with zero intervening labels, branches, or other writes to rax, or -1.
def xa_be_x64_leaf_rax_load(code, p):
    if (p < 0):
        return -1
    elif al_truthy(xa_be_x64_leaf_in_p(head(al_vec_ref(code, p)), [0, 5, 6, 7, 8])):
        return -1
    elif al_truthy(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), 0)):
        ins = al_vec_ref(code, p)
        if (al_equal(head(ins), 4) or
            al_equal(head(ins), 1) or
            al_equal(head(ins), 2) or
            al_truthy(member(ins, [[163, 0, 0], [27, 0, 0]]))):
            return p
        else:
            return -1
    else:
        return xa_be_x64_leaf_rax_load(code, al_wrap((p - 1)))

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
        fp = xa_be_leaf_mir_fall_pred(code, k, "x86-64")
        g = (xa_be_x64_leaf_guard_pair(code, head(js), nth(1, js), rd) if (al_num_eq(xa_list_len(js), 2) and (fp < 0)) else (xa_be_x64_leaf_guard_min_cc(code, fp, "e") if (al_num_eq(xa_list_len(js), 1) and
            al_num_eq(fp, al_wrap((k - 1))) and
            al_truthy(xa_be_x64_leaf_guard_div_p(code, head(js), rd))) else None))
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

# The adjacent pair `cmp r_num, r_min; jcc` at j - 1, j (`cc` = `"ne"` for taken edge into `ok`, `"e"` for fallthrough
# into `ok`) where r_num holds rax and r_min's reaching definition is `mov r_min, INT64_MIN` at d with zero intervening
# writes (and so no label): d when r_min is rdx and no branch lies between d and the `cmp`, t for another r_min, nil else.
def xa_be_x64_leaf_guard_min(code, j):
    return xa_be_x64_leaf_guard_min_cc(code, j, "ne")

def xa_be_x64_leaf_guard_min_cc(code, j, cc):
    b = al_vec_ref(code, j)
    c = (al_vec_ref(code, al_wrap((j - 1))) if (j > 0) else None)
    if (al_equal(head(b), 5) and
        al_equal(nth(1, b), cc) and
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
            rk = (
                xa_be_x64_leaf_rax_load(code, al_wrap((i - 1)))
                if (pairp(ex) and al_equal(nth(3, tag), cons(sym("gpr"), 0)))
                else -1
            )
            ex1 = (cons(cons(sym("rax"), cons(rk, al_wrap((i - 1)))), ex) if (rk >= 0) else ex)
            return (
                (
                    (
                        (
                            xa_be_x64_leaf_div_scan(code, lbls, preds, al_wrap((i + 1)), wits, zin, map_put(done, nm, True))
                            if al_truthy(xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((i - 1)), rd, None, w, zin, {}, 512))
                            else None
                        )
                        if al_truthy(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), rd, nth(3, tag), ex1))
                        else None
                    )
                    if al_truthy(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), 0, nth(2, tag), ex))
                    else None
                )
                if pairp(ex)
                else None
            )

