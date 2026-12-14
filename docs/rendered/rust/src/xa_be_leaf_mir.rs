// [Alien pure view (rust) | 97 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// May x86-64 MIR instruction ins write OR leave undefined any EFLAGS bit? An explicit allowlist of non-writers
/// answers nil; every other opcode (every shift and rotate with any count form, ALU, compare, test, multiply,
/// divide, bit scan, ucomisd, call, syscall, and any unknown or future opcode) answers t. Labels are not classified.
pub fn xa_be_x64_leaf_flags_may_write_p(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    (!(numberp(op) &&
        al_truthy(&(xa_be_x64_leaf_in_p(
            op,
            vec![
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
}

/// May AArch64 MIR instruction ins write OR leave undefined any NZCV bit? Explicit non-writer allowlist (literal
/// opcode names, never a suffix match); `adds-*`, `subs-*`, `cmp-*`, `cmn-*`, `tst-*` (including `tst-bm` and
/// `tst-bm0`), `ccmp-i`, `fcmp-d`, every multiply / divide, every call and every unknown op answer t.
pub fn xa_be_a64_leaf_nzcv_may_write_p(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    (!(symbolp(op) &&
        al_truthy(&(xa_be_x64_leaf_in_p(
            op,
            vec![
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
}

/// Index every label of the code vector: label -> instruction index.
pub fn xa_be_leaf_mir_labels(code: Val, i: Val, lbl_op: Val, m: Val) -> Val {
    if (i >= code.len()) {
        m
    } else {
        let ins = al_vec_ref(code, i);
        xa_be_leaf_mir_labels(code, al_wrap((i + 1)), lbl_op, (if (pairp(ins) && (head(ins) == lbl_op)) { map_put(m, nth(1, ins), i) } else { m }))
    }
}

/// Map every label to the list of indices of the branches naming it (tpos-fn gives a branch's label position).
pub fn xa_be_leaf_mir_preds(code: Val, i: Val, isa: Val, m: Val) -> Val {
    if (i >= code.len()) {
        m
    } else {
        let ins = al_vec_ref(code, i);
        let l = xa_be_leaf_mir_br_lbl(ins, isa);
        xa_be_leaf_mir_preds(code, al_wrap((i + 1)), isa, if l.is_none() {
            m
        } else {
            map_put(m, l, cons(i, (if m.contains_key(l) { m.get(l) } else { None })))
        })
    }
}

/// The label a direct branch names, or nil (x86-64 `jcc`/`jmp`; AArch64 `b`, `bcond`, `cbz`/`cbnz`, `tbz`/`tbnz`).
pub fn xa_be_leaf_mir_br_lbl(ins: Val, isa: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else if (isa == "x86-64") {
        if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![5, 6]))) {
            nth(2, ins)
        } else if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![7, 8]))) {
            nth(1, ins)
        } else {
            None
        }
    } else if al_eq(head(ins), sym("b")) {
        nth(1, ins)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![sym("bcond"), sym("cbz"), sym("cbnz")]))) {
        nth(2, ins)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![sym("tbz"), sym("tbnz")]))) {
        nth(3, ins)
    } else {
        None
    }
}

/// True when instruction ins ends straight-line flow (no fallthrough): x86-64 `ret`/`jmp`, AArch64 `ret`/`b`.
pub fn xa_be_leaf_mir_term_p(ins: Val, isa: Val) -> Val {
    if pairp(ins) {
        if (isa == "x86-64") {
            xa_be_x64_leaf_in_p(head(ins), vec![21, 7, 8])
        } else {
            xa_be_x64_leaf_in_p(head(ins), vec![sym("ret"), sym("b")])
        }
    } else {
        None
    }
}

/// True when ins is alignment padding (x86-64 `align16` forms).
pub fn xa_be_leaf_mir_pad_p(ins: Val) -> Val {
    (if pairp(ins) { xa_be_x64_leaf_in_p(head(ins), vec![51, 191]) } else { None })
}

/// Index of the instruction before i that can fall through into i (skipping padding), or -1 when none does.
pub fn xa_be_leaf_mir_fall_pred(code: Val, i: Val, isa: Val) -> Val {
    if (i < 1) {
        -1
    } else if al_truthy(&(xa_be_leaf_mir_pad_p(al_vec_ref(code, al_wrap((i - 1)))))) {
        xa_be_leaf_mir_fall_pred(code, al_wrap((i - 1)), isa)
    } else if al_truthy(&(xa_be_leaf_mir_term_p(al_vec_ref(code, al_wrap((i - 1))), isa))) {
        -1
    } else {
        al_wrap((i - 1))
    }
}

/// True when offset off is an 8-byte aligned private frame slot strictly inside [frame-lo, frame-hi) (negative).
pub fn xa_be_leaf_priv_slot_p(off: Val, frame_lo: Val, frame_hi: Val) -> Val {
    (
        numberp(off) &&
        ((off < 0) && (((off & 7) == 0) && ((off >= frame_lo) && (al_wrap((off + 8)) <= frame_hi))))
    )
}

/// True when x86-64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
/// move / flag / shift, bswap, bsf/bsr, mul/imul, cqo, labels, padding, control flow, and private negative-rbp GPR
/// spills/reloads strictly inside [frame-lo, frame-hi). Positive [rbp + >=0] is NEVER admitted here (handled solely
/// by the Wave 4A-3 caller-stack load verifier). Any FPR/SIMD use, foreign memory access, division, feature-gated
/// `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
pub fn xa_be_x64_leaf_pre_ins_ex_p(ins: Val, frame_lo: Val, frame_hi: Val) -> Val {
    if pairp(ins) {
        al_or(
            xa_be_x64_leaf_in_p(
                head(ins),
                vec![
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
            || al_or(
                if (head(ins) == 2) {
                    if (nth(2, ins) == 5) {
                        xa_be_leaf_priv_slot_p(nth(3, ins), frame_lo, frame_hi)
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![3, 142]))) {
                    if (nth(1, ins) == 5) {
                        xa_be_leaf_priv_slot_p(nth(2, ins), frame_lo, frame_hi)
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        )
    } else {
        None
    }
}

/// Legacy 1-arg wrapper for synthetic tests without explicit frame bounds.
pub fn xa_be_x64_leaf_pre_ins_p(ins: Val) -> Val {
    xa_be_x64_leaf_pre_ins_ex_p(ins, -4096, 0)
}

/// True when AArch64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
/// move / flag ops, rbit, clz, rev, smulh / umulh, mul / madd / msub, labels, control flow, and private negative-x29
/// GPR spills/reloads (`ldur-x`/`stur-x`). Positive [x29 + >=0] is handled solely by the caller-stack verifier.
pub fn xa_be_a64_leaf_pre_ins_ex_p(ins: Val, frame_lo: Val, frame_hi: Val) -> Val {
    if pairp(ins) {
        al_or(
            xa_be_x64_leaf_in_p(
                head(ins),
                vec![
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
            || if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![sym("ldur-x"), sym("stur-x")]))) {
                if (nth(2, ins) == 29) {
                    xa_be_leaf_priv_slot_p(nth(3, ins), frame_lo, frame_hi)
                } else {
                    None
                }
            } else {
                None
            }
        )
    } else {
        None
    }
}

/// Legacy 1-arg wrapper for synthetic tests.
pub fn xa_be_a64_leaf_pre_ins_p(ins: Val) -> Val {
    xa_be_a64_leaf_pre_ins_ex_p(ins, -256, 0)
}

/// Expected byte width of a representation tag on the caller stack (0 for an unknown tag).
pub fn xa_be_leaf_tag_stk_sz(tag: Val) -> Val {
    if (tag == "raw-bool") {
        1
    } else if ((tag == "raw-i32") || (tag == "raw-u32")) {
        4
    } else if al_truthy(&(member(
        tag,
        vec!["raw-f64", "raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr"]
    ))) {
        8
    } else {
        0
    }
}

/// Lookup a caller-stack descriptor entry `(disp tag sz home)` by exact displacement disp, or nil.
pub fn xa_be_leaf_stk_entry(stk_desc: Val, disp: Val) -> Val {
    if stk_desc.is_none() {
        None
    } else if (nth(0, head(stk_desc)) == disp) {
        head(stk_desc)
    } else {
        xa_be_leaf_stk_entry(tail(stk_desc), disp)
    }
}

/// True when GPR r is an allowed non-frame leaf GPR for isa (`0..15` != 4,5 on x86-64; `0..27` != 18 on AArch64).
pub fn xa_be_leaf_stk_gpr_ok_p(r: Val, isa: Val) -> Val {
    if numberp(r) {
        if (isa == "x86-64") {
            ((r >= 0) && ((r <= 15) && ((!(r == 4)) && (!(r == 5)))))
        } else {
            ((r >= 0) && ((r <= 27) && (!(r == 18))))
        }
    } else {
        None
    }
}

/// True when FPR f is an allowed leaf FPR for isa / win64-p (`xmm0..5` Win64, `xmm0..15` SysV, `d0..7`/`d16..31` AArch64).
pub fn xa_be_leaf_stk_fpr_ok_p(f: Val, isa: Val, win64_p: Val) -> Val {
    if numberp(f) {
        if (isa == "x86-64") {
            xa_be_x64_leaf_xmm_ok_p(f, win64_p)
        } else {
            (((f >= 0) && (f <= 7)) || ((f >= 16) && (f <= 31)))
        }
    } else {
        None
    }
}

/// True when byte interval `[disp, disp + sz)` overlaps any `(d . s)` in `ranges`.
pub fn xa_be_leaf_stk_overlap_p(disp: Val, sz: Val, ranges: Val) -> Val {
    if ranges.is_none() {
        None
    } else if ((disp < al_wrap((head(head(ranges)) + tail(head(ranges))))) &&
        (head(head(ranges)) < al_wrap((disp + sz)))) {
        true
    } else {
        xa_be_leaf_stk_overlap_p(disp, sz, tail(ranges))
    }
}

/// True when every non-dead entry of `stk-desc` appears in `loaded`.
pub fn xa_be_leaf_stk_all_loaded_p(stk_desc: Val, loaded: Val) -> Val {
    if stk_desc.is_none() {
        true
    } else if al_eq(nth(3, head(stk_desc)), sym("dead")) {
        xa_be_leaf_stk_all_loaded_p(tail(stk_desc), loaded)
    } else if loaded.contains_key(nth(0, head(stk_desc))) {
        xa_be_leaf_stk_all_loaded_p(tail(stk_desc), loaded)
    } else {
        None
    }
}

/// True when any instruction in `code` branches directly to label `lbl`.
pub fn xa_be_leaf_mir_has_br_to_p(code: Val, i: Val, isa: Val, lbl: Val) -> Val {
    if (i >= code.len()) {
        None
    } else if (xa_be_leaf_mir_br_lbl(al_vec_ref(code, i), isa) == lbl) {
        true
    } else {
        xa_be_leaf_mir_has_br_to_p(code, al_wrap((i + 1)), isa, lbl)
    }
}

/// Validate caller-stack descriptor `stk-desc`: distinct non-overlapping displacements >= 16 within ISA encoding
/// limits (signed 32-bit on x86-64, scaled imm12 on AArch64), exact tag/width/alignment, and pairwise-disjoint exact
/// typed homes (`'dead`, `(gpr . r)`, `(fpr . f)`, or `(mem . off)` inside `[frame-lo, frame-hi)`; no `'reg` or
/// duplicate register/slot homes).
pub fn xa_be_leaf_stk_desc_ok_p(stk_desc: Val, isa: Val, frame_lo: Val, frame_hi: Val, win64_p: Val) -> Val {
    xa_be_leaf_stk_desc_loop(stk_desc, isa, frame_lo, frame_hi, win64_p, HashMap::new(), None, HashMap::new(), HashMap::new(), HashMap::new())
}

pub fn xa_be_leaf_stk_desc_loop(xs: Val, isa: Val, flo: Val, fhi: Val, win64_p: Val, disps: Val, ranges: Val, mems: Val, gprs: Val, fprs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let e = head(xs);
        let disp = nth(0, e);
        let tag = nth(1, e);
        let sz = nth(2, e);
        let home = nth(3, e);
        let esz = xa_be_leaf_tag_stk_sz(tag);
        let disp_ok = if (isa == "x86-64") {
            if al_truthy(&(xa_be_x64_leaf_i32_p(disp))) {
                ((disp >= 16) && ((disp & 7) == 0))
            } else {
                None
            }
        } else {
            (if (disp >= 16) { xa_be_a64_leaf_scaled_ok_p(disp, sz) } else { None })
        };
        let gpr_p = (pairp(home) && al_eq(head(home), sym("gpr")));
        let fpr_p = (pairp(home) && al_eq(head(home), sym("fpr")));
        let mem_p = (pairp(home) && al_eq(head(home), sym("mem")));
        let home_ok = (if al_eq(home, sym("dead")) { true } else { (if al_truthy(&(gpr_p)) { if (!(tag == "raw-f64")) {
            if al_truthy(&(xa_be_leaf_stk_gpr_ok_p(tail(home), isa))) {
                (!gprs.contains_key(tail(home)))
            } else {
                None
            }
        } else {
            None
        } } else { (if al_truthy(&(fpr_p)) { if (tag == "raw-f64") {
            if al_truthy(&(xa_be_leaf_stk_fpr_ok_p(tail(home), isa, win64_p))) {
                (!fprs.contains_key(tail(home)))
            } else {
                None
            }
        } else {
            None
        } } else { (if al_truthy(&(mem_p)) { if al_truthy(&(xa_be_leaf_priv_slot_p(tail(home), flo, fhi))) {
            (!mems.contains_key(tail(home)))
        } else {
            None
        } } else { None }) }) }) });
        if pairp(e) {
            if (xa_list_len(e) == 4) {
                if numberp(disp) {
                    if (esz > 0) {
                        if (sz == esz) {
                            if al_truthy(&(disp_ok)) {
                                if (!disps.contains_key(disp)) {
                                    if (!(al_truthy(&(xa_be_leaf_stk_overlap_p(disp, sz, ranges))))) {
                                        if al_truthy(&(home_ok)) {
                                            xa_be_leaf_stk_desc_loop(tail(xs), isa, flo, fhi, win64_p, map_put(disps, disp, true), cons(cons(disp, sz), ranges), (if al_truthy(&(mem_p)) { map_put(mems, tail(home), true) } else { mems }), (if al_truthy(&(gpr_p)) { map_put(gprs, tail(home), true) } else { gprs }), (if al_truthy(&(fpr_p)) { map_put(fprs, tail(home), true) } else { fprs }))
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when x86-64 GPR id r is rsp (4) or rbp (5).
pub fn xa_be_leaf_x64_fp_sp_p(r: Val) -> Val {
    ((r == 4) || (r == 5))
}

/// Fail-closed check: true when x86-64 MIR instruction `ins` implicitly modifies rsp (`call` 9, `push` 18, `pop` 19,
/// `push-i` 20, `call-r` 59, Win64 stack probe 182), names rsp (4) or rbp (5) in any register operand position, or
/// names 4/5 anywhere in `(cdr ins)` for any opcode outside the known leaf MIR catalogue (including RMW atomics
/// `72`/`73`/`74`, SIMD stores `151`, VSIB `210`/`211`).
pub fn xa_be_leaf_x64_touches_fp_sp_p(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![9, 18, 19, 20, 59, 182]))) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            0,
            5,
            6,
            7,
            8,
            21,
            51,
            52,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            94,
            116,
            117,
            152,
            168,
            184,
            185,
            191,
            195
        ]
    ))) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        xa_be_leaf_x64_fp_sp_p(nth(1, ins))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![79, 92, 95, 114, 140]))) {
        xa_be_leaf_x64_fp_sp_p(nth(2, ins))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        al_or(xa_be_leaf_x64_fp_sp_p(nth(1, ins)), || xa_be_leaf_x64_fp_sp_p(nth(2, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![3, 39, 136, 144]))) {
        al_or(xa_be_leaf_x64_fp_sp_p(nth(1, ins)), || xa_be_leaf_x64_fp_sp_p(nth(3, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![76, 145, 196, 197]))) {
        al_or(xa_be_leaf_x64_fp_sp_p(nth(2, ins)), || xa_be_leaf_x64_fp_sp_p(nth(3, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![40, 41, 42, 43, 44, 45, 120, 148, 187, 188, 246, 247, 248]))) {
        al_or(
            xa_be_leaf_x64_fp_sp_p(nth(1, ins)),
            || al_or(xa_be_leaf_x64_fp_sp_p(nth(2, ins)), || xa_be_leaf_x64_fp_sp_p(nth(3, ins)))
        )
    } else {
        al_or(xa_be_x64_leaf_in_p(4, tail(ins)), || xa_be_x64_leaf_in_p(5, tail(ins)))
    }
}

/// True when AArch64 GPR id r is x29 (29) or x30 (30), resp. also sp/xzr (31).
pub fn xa_be_leaf_a64_fp_p(r: Val) -> Val {
    ((r == 29) || (r == 30))
}

pub fn xa_be_leaf_a64_fp_sp_p(r: Val) -> Val {
    ((r == 29) || ((r == 30) || (r == 31)))
}

/// Fail-closed check: true when AArch64 MIR instruction `ins` implicitly writes x30 (`bl`/`blr`), names x29/x30 (or
/// sp=31 outside valid XZR positions), or names 29/30/31 anywhere in `(cdr ins)` for any opcode outside the known
/// leaf MIR catalogue (including writeback `stp-pre`/`str-pre`/`ldp-post`/`str-post` and atomics).
pub fn xa_be_leaf_a64_touches_fp_sp_p(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!symbolp(op)) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("bl"), sym("blr")]))) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        xa_be_leaf_a64_fp_sp_p(nth(1, ins))
    } else if al_eq(op, sym("ccmp-i")) {
        xa_be_leaf_a64_fp_p(nth(1, ins))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("fmov-dx"), sym("scvtf-dx")]))) {
        xa_be_leaf_a64_fp_p(nth(2, ins))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        al_or(xa_be_leaf_a64_fp_sp_p(nth(1, ins)), || xa_be_leaf_a64_fp_sp_p(nth(2, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![sym("and-bm"), sym("orr-bm"), sym("eor-bm"), sym("and-bm0"), sym("orr-bm0"), sym("eor-bm0")]
    ))) {
        al_or(xa_be_leaf_a64_fp_sp_p(nth(1, ins)), || xa_be_leaf_a64_fp_p(nth(2, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        al_or(xa_be_leaf_a64_fp_p(nth(1, ins)), || xa_be_leaf_a64_fp_p(nth(2, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            || al_or(xa_be_leaf_a64_fp_p(nth(2, ins)), || xa_be_leaf_a64_fp_p(nth(3, ins)))
        )
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("madd"), sym("msub")]))) {
        al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            || al_or(
                xa_be_leaf_a64_fp_p(nth(2, ins)),
                || al_or(xa_be_leaf_a64_fp_p(nth(3, ins)), || xa_be_leaf_a64_fp_p(nth(4, ins)))
            )
        )
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        al_or(xa_be_leaf_a64_fp_sp_p(nth(1, ins)), || xa_be_leaf_a64_fp_sp_p(nth(2, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("str-x"),
            sym("str-w"),
            sym("str-h"),
            sym("str-b"),
            sym("stur-x"),
            sym("stur-w"),
            sym("stur-h"),
            sym("stur-b")
        ]
    ))) {
        al_or(xa_be_leaf_a64_fp_p(nth(1, ins)), || xa_be_leaf_a64_fp_sp_p(nth(2, ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("ldr-d"),
            sym("ldr-s"),
            sym("ldur-d"),
            sym("ldur-s"),
            sym("str-d"),
            sym("str-s"),
            sym("stur-d"),
            sym("stur-s")
        ]
    ))) {
        xa_be_leaf_a64_fp_sp_p(nth(2, ins))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("ldr-rx"),
            sym("ldr-rw"),
            sym("ldr-rh"),
            sym("ldr-rb"),
            sym("ldrsw-rx"),
            sym("ldrsh-rx"),
            sym("ldrsb-rx")
        ]
    ))) {
        al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            || al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), || xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")]))) {
        al_or(
            xa_be_leaf_a64_fp_p(nth(1, ins)),
            || al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), || xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldr-rd"), sym("ldr-rs"), sym("str-rd"), sym("str-rs")]))) {
        al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), || xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
    } else if al_eq(op, sym("ldp-off")) {
        al_or(
            xa_be_leaf_a64_fp_sp_p(nth(1, ins)),
            || al_or(xa_be_leaf_a64_fp_sp_p(nth(2, ins)), || xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    } else if al_eq(op, sym("stp-off")) {
        al_or(
            xa_be_leaf_a64_fp_p(nth(1, ins)),
            || al_or(xa_be_leaf_a64_fp_p(nth(2, ins)), || xa_be_leaf_a64_fp_sp_p(nth(3, ins)))
        )
    } else {
        al_or(
            xa_be_x64_leaf_in_p(29, tail(ins)),
            || al_or(xa_be_x64_leaf_in_p(30, tail(ins)), || xa_be_x64_leaf_in_p(31, tail(ins)))
        )
    }
}

/// Classify an x86-64 instruction touching rbp (5) as a memory base or index: `('load . disp)`, `('store . disp)`,
/// `('bad . 0)` (indexed/lea rbp), or nil when it does not address via rbp.
pub fn xa_be_leaf_x64_rbp_mem(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        None
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![2, 38, 95, 114, 135, 143, 245]))) &&
        (nth(2, ins) == 5)) {
        cons(sym("load"), nth(3, ins))
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![3, 39, 96, 115, 136, 142, 144]))) &&
        (nth(1, ins) == 5)) {
        cons(sym("store"), nth(2, ins))
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![14, 40, 42, 44, 120, 148, 187, 196, 197, 246, 247]))) &&
        ((nth(2, ins) == 5) || ((xa_list_len(ins) > 3) && (!(op == 14)) && (nth(3, ins) == 5)))) {
        cons(sym("bad"), 0)
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![41, 43, 45, 188, 248]))) &&
        ((nth(1, ins) == 5) || (nth(2, ins) == 5))) {
        cons(sym("bad"), 0)
    } else {
        None
    }
}

/// Classify an AArch64 instruction touching x29 (29) as a memory base: `('load . disp)`, `('store . disp)`,
/// `('bad . 0)` (pair/register-offset x29), or nil when it does not address via x29.
pub fn xa_be_leaf_a64_fp_mem(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!symbolp(op)) {
        None
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(
            op,
            vec![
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
        ))) &&
        (nth(2, ins) == 29)) {
        cons(sym("load"), nth(3, ins))
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(
            op,
            vec![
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
        ))) &&
        (nth(2, ins) == 29)) {
        cons(sym("store"), nth(3, ins))
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldp-off"), sym("stp-off"), sym("ldp-d-off"), sym("stp-d-off")]))) &&
        (nth(3, ins) == 29)) {
        cons(sym("bad"), 0)
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(
            op,
            vec![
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
        ))) &&
        ((nth(2, ins) == 29) || (nth(3, ins) == 29))) {
        cons(sym("bad"), 0)
    } else {
        None
    }
}

/// Slice elements [i, vec-len(v)) of vector v as a list.
pub fn xa_be_leaf_vec_slice(v: Val, i: Val) -> Val {
    xa_be_leaf_vec_slice_acc(v, i, None)
}

pub fn xa_be_leaf_vec_slice_acc(v: Val, i: Val, acc: Val) -> Val {
    if (i >= v.len()) {
        reverse(acc)
    } else {
        xa_be_leaf_vec_slice_acc(v, al_wrap((i + 1)), cons(al_vec_ref(v, i), acc))
    }
}

/// Fail-closed AArch64 GPR read classifier for scratch-liveness verification (`ret` implicitly reads x0..x7 and
/// x19..x30; `cbz`/`cbnz`/`tbz`/`tbnz` read pos 1; unknown opcodes answer t).
pub fn xa_be_a64_leaf_reads_gpr_p(ins: Val, r: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!symbolp(op)) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        None
    } else if al_eq(op, sym("ret")) {
        (((r >= 0) && (r <= 7)) || ((r >= 19) && (r <= 30)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        (nth(1, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        (nth(2, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        ((nth(1, ins) == r) || (nth(2, ins) == r))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        ((nth(2, ins) == r) || (nth(3, ins) == r))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")]))) {
        ((nth(1, ins) == r) || ((nth(2, ins) == r) || (nth(3, ins) == r)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("madd"), sym("msub")]))) {
        ((nth(2, ins) == r) || ((nth(3, ins) == r) || (nth(4, ins) == r)))
    } else if al_eq(op, sym("ldp-off")) {
        (nth(3, ins) == r)
    } else if al_eq(op, sym("stp-off")) {
        ((nth(1, ins) == r) || ((nth(2, ins) == r) || (nth(3, ins) == r)))
    } else {
        true
    }
}

/// True when AArch64 MIR instruction `ins` unconditionally overwrites all of GPR `r` without reading `r`.
pub fn xa_be_a64_leaf_pure_def_gpr_p(ins: Val, r: Val) -> Val {
    if pairp(ins) {
        if (!(al_truthy(&(xa_be_a64_leaf_reads_gpr_p(ins, r))))) {
            {
                let op = head(ins);
                if (al_eq(op, sym("ldp-off")) && ((nth(1, ins) == r) || (nth(2, ins) == r))) {
                    true
                } else {
                    if al_truthy(&(xa_be_x64_leaf_in_p(
                            op,
                            vec![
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
                        ))) {
                        (nth(1, ins) == r)
                    } else {
                        None
                    }
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Prove AArch64 GPR `r` (specifically `x16` after a spilled `raw-f64` copy pair) is never read before being
/// defined on any reachable path from index `start` (catches `ret`, branch, ALU, move, store, and unknown-op reads).
pub fn xa_be_a64_leaf_reg_dead_p(code: Val, start: Val, r: Val, lbls: Val, bail: Val) -> Val {
    xa_be_a64_leaf_reg_dead_wl(code, vec![start], r, lbls, bail, HashMap::new())
}

pub fn xa_be_a64_leaf_reg_dead_wl(code: Val, wl: Val, r: Val, lbls: Val, bail: Val, seen: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let i = head(wl);
        let rest = tail(wl);
        if seen.contains_key(i) {
            xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, seen)
        } else if ((i < 0) || (i >= code.len())) {
            None
        } else {
            let ins = al_vec_ref(code, i);
            let op = (if pairp(ins) { head(ins) } else { None });
            let s1 = map_put(seen, i, true);
            let l = xa_be_leaf_mir_br_lbl(ins, "aarch64");
            let bail_p = ((!bail.is_none()) && (l == bail));
            if (!symbolp(op)) {
                None
            } else if al_eq(op, sym("lbl")) {
                xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), rest), r, lbls, bail, s1)
            } else if al_truthy(&(xa_be_a64_leaf_reads_gpr_p(ins, r))) {
                None
            } else if al_eq(op, sym("ret")) {
                xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, s1)
            } else if al_eq(op, sym("b")) {
                if al_truthy(&(bail_p)) {
                    if (r == 16) {
                        xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, s1)
                    } else {
                        None
                    }
                } else if lbls.contains_key(l) {
                    xa_be_a64_leaf_reg_dead_wl(code, cons(lbls.get(l), rest), r, lbls, bail, s1)
                } else {
                    None
                }
            } else if (!l.is_none()) {
                if al_truthy(&(bail_p)) {
                    if (r == 16) {
                        xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), rest), r, lbls, bail, s1)
                    } else {
                        None
                    }
                } else if lbls.contains_key(l) {
                    xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), cons(lbls.get(l), rest)), r, lbls, bail, s1)
                } else {
                    None
                }
            } else if al_truthy(&(xa_be_a64_leaf_pure_def_gpr_p(ins, r))) {
                xa_be_a64_leaf_reg_dead_wl(code, rest, r, lbls, bail, s1)
            } else {
                xa_be_a64_leaf_reg_dead_wl(code, cons(al_wrap((i + 1)), rest), r, lbls, bail, s1)
            }
        }
    }
}

/// True when GPR dst satisfies the exact descriptor home for an integer/bool/ptr stack load (`scratch` for spilled homes;
/// `'reg` wildcard is never admitted).
pub fn xa_be_leaf_stk_gpr_home_ok_p(dst: Val, home: Val, isa: Val, scratch: Val) -> Val {
    if al_truthy(&(xa_be_leaf_stk_gpr_ok_p(dst, isa))) {
        (if (pairp(home) && al_eq(head(home), sym("gpr"))) { (dst == tail(home)) } else { (if (pairp(home) && al_eq(head(home), sym("mem"))) { (dst == scratch) } else { None }) })
    } else {
        None
    }
}

/// True when x86-64 MIR instruction `ins` is one straight-line in-place `r11` tag-conversion op.
pub fn xa_be_leaf_x64_r11_conv_p(ins: Val) -> Val {
    (
        (ins == vec![34, 11, 3]) ||
        (
            (ins == vec![28, 11, 11]) ||
            (
                (ins == vec![10, 11, 0]) ||
                ((ins == vec![140, "ne", 11]) || ((ins == vec![141, 11]) || (ins == vec![56, 11, 11])))
            )
        )
    )
}

/// Index immediately after `(3 5 off 11)` following 0..fuel straight-line r11 tag-conversion ops, or -1 on mismatch.
pub fn xa_be_leaf_x64_mem_store_end(code: Val, j: Val, off: Val, fuel: Val) -> Val {
    if ((j >= code.len()) || (fuel < 0)) {
        -1
    } else if (al_vec_ref(code, j) == vec![3, 5, off, 11]) {
        al_wrap((j + 1))
    } else if al_truthy(&(xa_be_leaf_x64_r11_conv_p(al_vec_ref(code, j)))) {
        xa_be_leaf_x64_mem_store_end(code, al_wrap((j + 1)), off, al_wrap((fuel - 1)))
    } else {
        -1
    }
}

/// Legacy boolean wrapper for spilled non-f64 x86-64 store verification.
pub fn xa_be_leaf_x64_mem_store_ok_p(code: Val, j: Val, off: Val, fuel: Val) -> Val {
    (xa_be_leaf_x64_mem_store_end(code, j, off, fuel) > 0)
}

/// Verify a spilled non-f64 x86-64 caller-stack unit from conversion start j0: exact store `(3 5 off 11)` after 0..4
/// straight-line r11 conversions AND `r11` provably dead on every path after that store; returns end index or -1.
pub fn xa_be_leaf_x64_mem_unit_end(code: Val, j0: Val, off: Val, tails: Val) -> Val {
    let end = xa_be_leaf_x64_mem_store_end(code, j0, off, 4);
    if ((end > 0) &&
        al_truthy(&(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, end), 11, tails, HashMap::new())))) {
        end
    } else {
        -1
    }
}

/// True when AArch64 MIR instruction `ins` is one straight-line in-place `x16` tag-conversion op.
pub fn xa_be_leaf_a64_x16_conv_p(ins: Val) -> Val {
    al_or(
        if pairp(ins) {
            if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![sym("ubfm"), sym("sbfm")]))) {
                ((nth(1, ins) == 16) && (nth(2, ins) == 16))
            } else {
                None
            }
        } else {
            None
        },
        || (
            (ins == vec![sym("tst-bm"), 16, 0, 7]) ||
            ((ins == vec![sym("cmp-i"), 16, 0]) || (ins == vec![sym("cset"), 16, "ne"]))
        )
    )
}

/// Index immediately after `(stur-x 16 29 off)` following 0..fuel straight-line x16 tag-conversion ops, or -1.
pub fn xa_be_leaf_a64_mem_store_end(code: Val, j: Val, off: Val, fuel: Val) -> Val {
    if ((j >= code.len()) || (fuel < 0)) {
        -1
    } else if (al_vec_ref(code, j) == vec![sym("stur-x"), 16, 29, off]) {
        al_wrap((j + 1))
    } else if al_truthy(&(xa_be_leaf_a64_x16_conv_p(al_vec_ref(code, j)))) {
        xa_be_leaf_a64_mem_store_end(code, al_wrap((j + 1)), off, al_wrap((fuel - 1)))
    } else {
        -1
    }
}

/// Legacy boolean wrapper for spilled non-f64 AArch64 store verification.
pub fn xa_be_leaf_a64_mem_store_ok_p(code: Val, j: Val, off: Val, fuel: Val) -> Val {
    (xa_be_leaf_a64_mem_store_end(code, j, off, fuel) > 0)
}

/// Verify a spilled non-f64 AArch64 caller-stack unit from conversion start j0: exact store `(stur-x 16 29 off)`
/// after 0..3 straight-line x16 conversions AND `x16` provably dead on every path after that store; returns end or -1.
pub fn xa_be_leaf_a64_mem_unit_end(code: Val, j0: Val, off: Val, lbls: Val, bail: Val) -> Val {
    let end = xa_be_leaf_a64_mem_store_end(code, j0, off, 3);
    if ((end > 0) && al_truthy(&(xa_be_a64_leaf_reg_dead_p(code, end, 16, lbls, bail)))) {
        end
    } else {
        -1
    }
}

/// True when any register id in list `rs` is already present in map `m`.
pub fn xa_be_leaf_any_in_map_p(rs: Val, m: Val) -> Val {
    if rs.is_none() {
        None
    } else if m.contains_key(head(rs)) {
        true
    } else {
        xa_be_leaf_any_in_map_p(tail(rs), m)
    }
}

/// Verify an x86-64 caller-stack access at index i (Section 3.5): returns 0 when code[i] does not touch [rbp + >=0]
/// (and does not illegally touch rsp/rbp), `(list unit-len disp written-gprs home-gpr)` when it is a verified read-only
/// caller-stack load unit (`raw-i32` mov-rm32+movsx-rr pair, spilled `raw-f64` r11 pair, spilled non-f64 unit with
/// scratch-dead walk after its store, or exact-width load into its exact descriptor home), or 'bad on any violation.
pub fn xa_be_leaf_x64_stk_at(code: Val, i: Val, stk_desc: Val, flo: Val, fhi: Val, win64_p: Val, tails: Val) -> Val {
    let ins = al_vec_ref(code, i);
    let rm = xa_be_leaf_x64_rbp_mem(ins);
    if rm.is_none() {
        if al_truthy(&(xa_be_leaf_x64_touches_fp_sp_p(ins))) {
            sym("bad")
        } else {
            0
        }
    } else if al_eq(head(rm), sym("bad")) {
        sym("bad")
    } else if ((!numberp(tail(rm))) || (tail(rm) < 0)) {
        let op = head(ins);
        if (numberp(tail(rm)) &&
            al_truthy(&(xa_be_leaf_priv_slot_p(tail(rm), flo, fhi))) &&
            (((op == 2) && (!(al_truthy(&(xa_be_leaf_x64_fp_sp_p(nth(1, ins))))))) ||
                ((op == 3) && (!(al_truthy(&(xa_be_leaf_x64_fp_sp_p(nth(3, ins))))))) ||
                (op == 95) ||
                (op == 96) ||
                (op == 142))) {
            0
        } else {
            sym("bad")
        }
    } else if al_eq(head(rm), sym("store")) {
        sym("bad")
    } else {
        let op = head(ins);
        let disp = tail(rm);
        let e = xa_be_leaf_stk_entry(stk_desc, disp);
        if (e.is_none() || al_eq(nth(3, e), sym("dead"))) {
            sym("bad")
        } else {
            let tag = nth(1, e);
            let home = nth(3, e);
            let nx = (if (al_wrap((i + 1)) < code.len()) { al_vec_ref(code, al_wrap((i + 1))) } else { None });
            if (tag == "raw-i32") {
                if ((op == 135) &&
                    al_truthy(&(xa_be_leaf_stk_gpr_ok_p(nth(1, ins), "x86-64"))) &&
                    pairp(nx) &&
                    (head(nx) == 145) &&
                    (nth(1, nx) == 32) &&
                    (nth(3, nx) == nth(1, ins)) &&
                    al_truthy(&(xa_be_leaf_stk_gpr_home_ok_p(nth(2, nx), home, "x86-64", 11)))) {
                    let treg = nth(1, ins);
                    let dreg = nth(2, nx);
                    if (pairp(home) && al_eq(head(home), sym("mem"))) {
                        let end = xa_be_leaf_x64_mem_unit_end(code, al_wrap((i + 2)), tail(home), tails);
                        if ((end > 0) &&
                            ((treg == 11) ||
                                al_truthy(&(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, al_wrap((i + 2))), treg, tails, HashMap::new()))))) {
                            vec![al_wrap((end - i)), disp, (if (treg == 11) { vec![11] } else { vec![treg, 11] }), None]
                        } else {
                            sym("bad")
                        }
                    } else if ((treg == dreg) ||
                        al_truthy(&(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, al_wrap((i + 2))), treg, tails, HashMap::new())))) {
                        vec![2, disp, (if (treg == dreg) { vec![dreg] } else { vec![treg, dreg] }), dreg]
                    } else {
                        sym("bad")
                    }
                } else {
                    sym("bad")
                }
            } else if (tag == "raw-f64") {
                if (pairp(home) && al_eq(head(home), sym("mem"))) {
                    if ((ins == vec![2, 11, 5, disp]) &&
                        (nx == vec![3, 5, tail(home), 11]) &&
                        al_truthy(&(xa_be_leaf_priv_slot_p(tail(home), flo, fhi))) &&
                        al_truthy(&(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(code, al_wrap((i + 2))), 11, tails, HashMap::new())))) {
                        vec![2, disp, vec![11], None]
                    } else {
                        sym("bad")
                    }
                } else if ((op == 95) &&
                    al_truthy(&(xa_be_x64_leaf_xmm_ok_p(nth(1, ins), win64_p))) &&
                    (home == cons(sym("fpr"), nth(1, ins)))) {
                    vec![1, disp, None, None]
                } else {
                    sym("bad")
                }
            } else if (((tag == "raw-u32") && (op == 135)) ||
                ((tag == "raw-bool") && (op == 38)) ||
                ((!(tag == "raw-u32")) && (!(tag == "raw-bool")) && (op == 2))) {
                if al_truthy(&(xa_be_leaf_stk_gpr_home_ok_p(nth(1, ins), home, "x86-64", 11))) {
                    if (pairp(home) && al_eq(head(home), sym("mem"))) {
                        let end = xa_be_leaf_x64_mem_unit_end(code, al_wrap((i + 1)), tail(home), tails);
                        if (end > 0) {
                            vec![al_wrap((end - i)), disp, vec![11], None]
                        } else {
                            sym("bad")
                        }
                    } else {
                        vec![1, disp, vec![nth(1, ins)], nth(1, ins)]
                    }
                } else {
                    sym("bad")
                }
            } else {
                sym("bad")
            }
        }
    }
}

/// Verify an AArch64 caller-stack access at index i (Section 3.5): returns 0, `(list unit-len disp written-gprs home-gpr)`, or 'bad.
pub fn xa_be_leaf_a64_stk_at(code: Val, i: Val, stk_desc: Val, flo: Val, fhi: Val, lbls: Val, bail: Val) -> Val {
    let ins = al_vec_ref(code, i);
    let rm = xa_be_leaf_a64_fp_mem(ins);
    if rm.is_none() {
        if al_truthy(&(xa_be_leaf_a64_touches_fp_sp_p(ins))) {
            sym("bad")
        } else {
            0
        }
    } else if al_eq(head(rm), sym("bad")) {
        sym("bad")
    } else if ((!numberp(tail(rm))) || (tail(rm) < 0)) {
        let op = head(ins);
        if (numberp(tail(rm)) &&
            al_truthy(&(xa_be_leaf_priv_slot_p(tail(rm), flo, fhi))) &&
            ((al_eq(op, sym("ldur-x")) && (!(al_truthy(&(xa_be_leaf_a64_fp_sp_p(nth(1, ins))))))) ||
                (al_eq(op, sym("stur-x")) && (!(al_truthy(&(xa_be_leaf_a64_fp_p(nth(1, ins))))))) ||
                al_eq(op, sym("ldur-d")) ||
                al_eq(op, sym("stur-d")))) {
            0
        } else {
            sym("bad")
        }
    } else if al_eq(head(rm), sym("store")) {
        sym("bad")
    } else {
        let op = head(ins);
        let disp = tail(rm);
        let e = xa_be_leaf_stk_entry(stk_desc, disp);
        if (e.is_none() || al_eq(nth(3, e), sym("dead"))) {
            sym("bad")
        } else {
            let tag = nth(1, e);
            let home = nth(3, e);
            let nx = (if (al_wrap((i + 1)) < code.len()) { al_vec_ref(code, al_wrap((i + 1))) } else { None });
            if (tag == "raw-f64") {
                if (pairp(home) && al_eq(head(home), sym("mem"))) {
                    if ((ins == vec![sym("ldr-x"), 16, 29, disp]) &&
                        (nx == vec![sym("stur-x"), 16, 29, tail(home)]) &&
                        al_truthy(&(xa_be_leaf_priv_slot_p(tail(home), flo, fhi))) &&
                        al_truthy(&(xa_be_a64_leaf_reg_dead_p(code, al_wrap((i + 2)), 16, lbls, bail)))) {
                        vec![2, disp, vec![16], None]
                    } else {
                        sym("bad")
                    }
                } else if (al_eq(op, sym("ldr-d")) &&
                    al_truthy(&(xa_be_leaf_stk_fpr_ok_p(nth(1, ins), "aarch64", None))) &&
                    (home == cons(sym("fpr"), nth(1, ins)))) {
                    vec![1, disp, None, None]
                } else {
                    sym("bad")
                }
            } else if (((tag == "raw-i32") && al_eq(op, sym("ldrsw-x"))) ||
                ((tag == "raw-u32") && al_eq(op, sym("ldr-w"))) ||
                ((tag == "raw-bool") && al_eq(op, sym("ldr-b"))) ||
                ((!(tag == "raw-i32")) &&
                    (!(tag == "raw-u32")) &&
                    (!(tag == "raw-bool")) &&
                    al_eq(op, sym("ldr-x")))) {
                if al_truthy(&(xa_be_leaf_stk_gpr_home_ok_p(nth(1, ins), home, "aarch64", 16))) {
                    if (pairp(home) && al_eq(head(home), sym("mem"))) {
                        let end = xa_be_leaf_a64_mem_unit_end(code, al_wrap((i + 1)), tail(home), lbls, bail);
                        if (end > 0) {
                            vec![al_wrap((end - i)), disp, vec![16], None]
                        } else {
                            sym("bad")
                        }
                    } else {
                        vec![1, disp, vec![nth(1, ins)], nth(1, ins)]
                    }
                } else {
                    sym("bad")
                }
            } else {
                sym("bad")
            }
        }
    }
}

/// Forward OR fixpoint of `touched` (a NON_PRE instruction executed) AND caller-stack load verification (Section 3.5)
/// over the clone CFG from entry (index 0, synthetic incoming `false`). When `div-pre-ok-p` is `t` (passed ONLY after
/// `xa-be-x64-leaf-div-ok-p` / `xa-be-a64-leaf-div-ok-p` proved every division in `code` non-trapping and witness-bound),
/// verified non-trapping `div`/`idiv`/`sdiv`/`udiv` stay replayable in `PRE` (zero memory, zero FP, zero `#DE`).
pub fn xa_be_leaf_prefix_ok_ex2_p(code: Val, isa: Val, bail: Val, stk_desc: Val, flo: Val, fhi: Val, win64_p: Val, div_pre_ok_p: Val) -> Val {
    if (!(al_truthy(&(xa_be_leaf_stk_desc_ok_p(stk_desc, isa, flo, fhi, win64_p))))) {
        None
    } else {
        let x64_p = (isa == "x86-64");
        let lbl_op = (if al_truthy(&(x64_p)) { 0 } else { sym("lbl") });
        let lbls = xa_be_leaf_mir_labels(code, 0, lbl_op, HashMap::new());
        let tails0 = if al_truthy(&(x64_p)) {
            xa_be_x64_leaf_label_tails(xa_be_leaf_vec_slice(code, 0), HashMap::new())
        } else {
            None
        };
        let tails = if (al_truthy(&(x64_p)) && (!bail.is_none())) {
            map_put(tails0, bail, vec![vec![21]])
        } else {
            tails0
        };
        let ctx = vec![code, isa, bail, lbls, stk_desc, flo, fhi, win64_p, tails, div_pre_ok_p];
        let lbl0_p = ((code.len() > 0) && (pairp(code[0]) && (head(code[0]) == lbl_op)));
        let loop0_p = if al_truthy(&(lbl0_p)) {
            (if pairp(stk_desc) { xa_be_leaf_mir_has_br_to_p(code, 0, isa, nth(1, code[0])) } else { None })
        } else {
            None
        };
        let r0 = if al_truthy(&(loop0_p)) {
            sym("fail")
        } else {
            xa_be_leaf_prefix_blk_ex(ctx, (if al_truthy(&(lbl0_p)) { 1 } else { 0 }), None, true, HashMap::new(), HashMap::new(), None)
        };
        if al_eq(r0, sym("fail")) {
            None
        } else {
            xa_be_leaf_prefix_wl_ex(ctx, r0, map_put(HashMap::new(), 0, None))
        }
    }
}

/// Legacy 7-arg entry (unwitnessed divisions remain NON_PRE).
pub fn xa_be_leaf_prefix_ok_ex_p(code: Val, isa: Val, bail: Val, stk_desc: Val, flo: Val, fhi: Val, win64_p: Val) -> Val {
    xa_be_leaf_prefix_ok_ex2_p(code, isa, bail, stk_desc, flo, fhi, win64_p, None)
}

/// Legacy 3-arg entry for existing callers/selftests (zero caller-stack slots allowed, divisions NON_PRE).
pub fn xa_be_leaf_prefix_ok_p(code: Val, isa: Val, bail: Val) -> Val {
    xa_be_leaf_prefix_ok_ex2_p(code, isa, bail, None, -4096, 0, None, None)
}

/// Worklist over `(index . touched)` block-start states (every queued block after index 0 runs with in-entry-p = nil).
pub fn xa_be_leaf_prefix_wl_ex(ctx: Val, wl: Val, st: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let i = head(head(wl));
        let tin = tail(head(wl));
        let old = (if st.contains_key(i) { st.get(i) } else { sym("none") });
        if ((old == true) || ((old == None) && tin.is_none())) {
            xa_be_leaf_prefix_wl_ex(ctx, tail(wl), st)
        } else {
            let nt = (if al_truthy(&(tin)) { tin } else { (old == true) });
            let r = xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + 1)), nt, None, None, None, tail(wl));
            if al_eq(r, sym("fail")) {
                None
            } else {
                xa_be_leaf_prefix_wl_ex(ctx, r, map_put(st, i, nt))
            }
        }
    }
}

/// True when ins is a pure bit-exact entry-parcopy FPR register move (`movsd-xx` / `movdqa` on x86-64, `fmov-dd` on
/// AArch64) touching only allowed volatile FPRs (changes zero MXCSR/FPSR flags and zero memory; Section 3.5 entry
/// parallel copies, admitted strictly while in the entry unpacking prefix `ie-p` before any NON_PRE op).
pub fn xa_be_leaf_entry_fpr_copy_p(ins: Val, isa: Val, win64_p: Val) -> Val {
    if pairp(ins) {
        if (isa == "x86-64") {
            if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![94, 152]))) {
                if al_truthy(&(xa_be_leaf_stk_fpr_ok_p(nth(1, ins), isa, win64_p))) {
                    xa_be_leaf_stk_fpr_ok_p(nth(2, ins), isa, win64_p)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            if al_eq(head(ins), sym("fmov-dd")) {
                if al_truthy(&(xa_be_leaf_stk_fpr_ok_p(nth(1, ins), isa, None))) {
                    xa_be_leaf_stk_fpr_ok_p(nth(2, ins), isa, None)
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Walk straight-line code from i with touched state tin, entry-prefix flag ie-p, loaded-displacement map loaded,
/// and loaded-GPR-home map lgprs; returns updated worklist or 'fail on any violation.
pub fn xa_be_leaf_prefix_blk_ex(ctx: Val, i: Val, tin: Val, ie_p: Val, loaded: Val, lgprs: Val, wl: Val) -> Val {
    let code = ctx[0];
    let isa = ctx[1];
    let bail = ctx[2];
    let lbls = ctx[3];
    let stk_desc = ctx[4];
    let flo = ctx[5];
    let fhi = ctx[6];
    let win64_p = ctx[7];
    let tails = ctx[8];
    let div_pre_p = ctx[9];
    if (i >= code.len()) {
        if (al_truthy(&(ie_p)) && (!(al_truthy(&(xa_be_leaf_stk_all_loaded_p(stk_desc, loaded)))))) {
            sym("fail")
        } else {
            wl
        }
    } else {
        let ins = al_vec_ref(code, i);
        let x64_p = (isa == "x86-64");
        let lbl_p = (pairp(ins) && (head(ins) == (if al_truthy(&(x64_p)) { 0 } else { sym("lbl") })));
        let l = xa_be_leaf_mir_br_lbl(ins, isa);
        let bail_p = ((!bail.is_none()) && (l == bail));
        if (al_truthy(&(lbl_p)) && (i > 0)) {
            if (al_truthy(&(ie_p)) && (!(al_truthy(&(xa_be_leaf_stk_all_loaded_p(stk_desc, loaded)))))) {
                sym("fail")
            } else {
                cons(cons(i, tin), wl)
            }
        } else if (al_truthy(&(bail_p)) && al_truthy(&(tin))) {
            sym("fail")
        } else {
            let stk = if al_truthy(&(x64_p)) {
                xa_be_leaf_x64_stk_at(code, i, stk_desc, flo, fhi, win64_p, tails)
            } else {
                xa_be_leaf_a64_stk_at(code, i, stk_desc, flo, fhi, lbls, bail)
            };
            if al_eq(stk, sym("bad")) {
                sym("fail")
            } else if pairp(stk) {
                let ulen = nth(0, stk);
                let disp = nth(1, stk);
                let wgprs = nth(2, stk);
                let hgpr = nth(3, stk);
                if (al_truthy(&(tin)) ||
                    (!al_truthy(&(ie_p))) ||
                    loaded.contains_key(disp) ||
                    al_truthy(&(xa_be_leaf_any_in_map_p(wgprs, lgprs)))) {
                    sym("fail")
                } else {
                    xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + ulen)), None, ie_p, map_put(loaded, disp, true), (if hgpr.is_none() { lgprs } else { map_put(lgprs, hgpr, true) }), wl)
                }
            } else {
                let pre_ok = al_or(
                    if al_truthy(&(x64_p)) {
                        xa_be_x64_leaf_pre_ins_ex_p(ins, flo, fhi)
                    } else {
                        xa_be_a64_leaf_pre_ins_ex_p(ins, flo, fhi)
                    },
                    || al_or(
                        if al_truthy(&(div_pre_p)) {
                            if pairp(ins) {
                                if al_truthy(&(x64_p)) {
                                    xa_be_x64_leaf_in_p(head(ins), vec![65, 66])
                                } else {
                                    xa_be_x64_leaf_in_p(head(ins), vec![sym("sdiv"), sym("udiv")])
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        },
                        || if al_truthy(&(ie_p)) {
                            (if (!al_truthy(&(tin))) { xa_be_leaf_entry_fpr_copy_p(ins, isa, win64_p) } else { None })
                        } else {
                            None
                        }
                    )
                );
                let t1 = (if al_truthy(&(tin)) { tin } else { (!al_truthy(&(pre_ok))) });
                let ie1 = if al_truthy(&(ie_p)) {
                    (l.is_none() && ((!al_truthy(&(lbl_p))) && (!al_truthy(&(t1)))))
                } else {
                    None
                };
                let exiting_ie = if al_truthy(&(ie_p)) {
                    (if (!al_truthy(&(ie1))) { true } else { xa_be_leaf_mir_term_p(ins, isa) })
                } else {
                    None
                };
                if (al_truthy(&(exiting_ie)) && (!(al_truthy(&(xa_be_leaf_stk_all_loaded_p(stk_desc, loaded)))))) {
                    sym("fail")
                } else if al_truthy(&(xa_be_leaf_mir_term_p(ins, isa))) {
                    if (l.is_none() || al_truthy(&(bail_p))) {
                        wl
                    } else if lbls.contains_key(l) {
                        cons(cons(lbls.get(l), tin), wl)
                    } else {
                        sym("fail")
                    }
                } else if ((!l.is_none()) && (!al_truthy(&(bail_p)))) {
                    if lbls.contains_key(l) {
                        xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + 1)), t1, None, None, None, cons(cons(lbls.get(l), tin), wl))
                    } else {
                        sym("fail")
                    }
                } else {
                    xa_be_leaf_prefix_blk_ex(ctx, al_wrap((i + 1)), t1, ie1, (if al_truthy(&(ie1)) { loaded } else { None }), (if al_truthy(&(ie1)) { lgprs } else { None }), wl)
                }
            }
        }
    }
}

/// True when x86-64 MIR ins may write GPR r (unknown opcodes write every register).
pub fn xa_be_x64_leaf_writes_p(ins: Val, r: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![63, 64, 65, 66]))) {
        ((r == 0) || (r == 2))
    } else if (op == 52) {
        (r == 2)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![76, 140, 145]))) {
        (nth(2, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![83, 86, 87, 88, 89, 90, 94, 95, 114, 116, 117, 152, 168, 184, 185, 195, 196, 197, 79, 92]
    ))) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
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
    ))) {
        (nth(1, ins) == r)
    } else {
        true
    }
}

/// True when x86-64 ins tests 64-bit register r for zero and leaves ZF = (r == 0): `test r, r`, `cmp r, 0`, or a
/// ZF producer P writing r (64-bit add/sub/and/or/xor/neg register forms, the immediate forms with a nonzero
/// immediate, or an immediate shl/shr/sar whose count is nonzero mod 64), so ZF tests the value left in r.
pub fn xa_be_x64_leaf_zero_test_p(ins: Val, r: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!(numberp(op) && (nth(1, ins) == r))) {
        None
    } else if (op == 28) {
        (nth(2, ins) == r)
    } else if (op == 10) {
        (nth(2, ins) == 0)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![23, 24, 25, 26]))) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![11, 12, 31, 32, 33]))) {
        (numberp(nth(2, ins)) && (!(nth(2, ins) == 0)))
    } else if (op == 61) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![34, 35, 36]))) {
        (numberp(nth(2, ins)) && (!((nth(2, ins) & 63) == 0)))
    } else {
        None
    }
}

/// The witness `(kind . val)` of AIR division name in the validator's per-division table wits (records
/// `(name kind . val)`), or nil. Only a W1 record `('w1 . u)` with a nonzero normalized word u or a W2 record
/// `('w2 . sar-p)` authorizes a MIR division; `('none . nil)`, a missing name and any other shape authorize nothing.
pub fn xa_be_leaf_wit_of(wits: Val, name: Val) -> Val {
    if (wits.is_none() || name.is_none()) {
        None
    } else if (pairp(head(wits)) && (head(head(wits)) == name) && pairp(tail(head(wits)))) {
        let w = tail(head(wits));
        if ((al_eq(head(w), sym("w1")) && numberp(tail(w)) && (!(tail(w) == 0))) ||
            al_eq(head(w), sym("w2"))) {
            w
        } else {
            None
        }
    } else {
        xa_be_leaf_wit_of(tail(wits), name)
    }
}

/// True when witness w is a W2 record (only a surviving zero test proves its division), resp. a W2 record naming the
/// one `sar 3` link of the copy chain.
pub fn xa_be_leaf_w2_p(w: Val) -> Val {
    (pairp(w) && al_eq(head(w), sym("w2")))
}

pub fn xa_be_leaf_sar_ok_p(w: Val) -> Val {
    (if al_truthy(&(xa_be_leaf_w2_p(w))) { (!tail(w).is_none()) } else { None })
}

/// True when the normalized 64-bit word u0 of a MIR constant divisor is the nonzero AIR word of W1 witness w (a W2 or
/// missing witness never accepts a constant).
pub fn xa_be_leaf_w1_word_ok_p(u0: Val, w: Val) -> Val {
    (
        pairp(w) &&
        (
            al_eq(head(w), sym("w1")) &&
            (numberp(u0) && (numberp(tail(w)) && ((!(u0 == 0)) && (u0 == tail(w)))))
        )
    )
}

/// Inverse x86-64 condition code ("" for unknown).
pub fn xa_be_x64_leaf_inv_cc(cc: Val) -> Val {
    if (cc == "e") {
        "ne"
    } else if (cc == "ne") {
        "e"
    } else if (cc == "g") {
        "le"
    } else if (cc == "le") {
        "g"
    } else if (cc == "ge") {
        "l"
    } else if (cc == "l") {
        "ge"
    } else if (cc == "a") {
        "be"
    } else if (cc == "be") {
        "a"
    } else if (cc == "ae") {
        "b"
    } else if (cc == "b") {
        "ae"
    } else if (cc == "s") {
        "ns"
    } else if (cc == "ns") {
        "s"
    } else {
        ""
    }
}

/// Reaching straight-line flag-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
/// branches, or flag-writers (Section 3.4 (d)), or nil.
pub fn xa_be_x64_leaf_reach_flag_any(code: Val, p: Val) -> Val {
    xa_be_x64_leaf_rfa_loop(code, al_wrap((p - 1)))
}

pub fn xa_be_x64_leaf_rfa_loop(code: Val, q: Val) -> Val {
    if (q < 0) {
        None
    } else {
        let ins = al_vec_ref(code, q);
        let op = (if pairp(ins) { head(ins) } else { None });
        if ((!numberp(op)) || (op == 0) || al_truthy(&(xa_be_x64_leaf_in_p(op, vec![5, 6, 7, 8, 21])))) {
            None
        } else if al_truthy(&(xa_be_x64_leaf_flags_may_write_p(ins))) {
            cons(q, ins)
        } else {
            xa_be_x64_leaf_rfa_loop(code, al_wrap((q - 1)))
        }
    }
}

/// True when no instruction in index range [lo, hi) writes GPR r.
pub fn xa_be_x64_leaf_no_write_in(code: Val, lo: Val, hi: Val, r: Val) -> Val {
    if (lo >= hi) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_writes_p(al_vec_ref(code, lo), r))) {
        None
    } else {
        xa_be_x64_leaf_no_write_in(code, al_wrap((lo + 1)), hi, r)
    }
}

/// True when branch at index p with condition cc (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`
/// via its reaching flag-defining instruction `(q . ti)`: `ti` tests register `tr`, `tr` is untouched in `(q, p)`,
/// `ti` + `cc` prove `tr != 0`, AND `same-val-p` proves `tr == cur` at `p - 1` (handling peephole copy-propagation
/// of `mov cur, tr; test tr, tr; jcc` with zero intervening labels or writes to `cur`/`tr`).
pub fn xa_be_x64_leaf_nz_at_p(code: Val, p: Val, cc: Val, taken_p: Val, cur: Val) -> Val {
    let rf = xa_be_x64_leaf_reach_flag_any(code, p);
    let q = (if al_truthy(&(rf)) { head(rf) } else { -1 });
    let ti = (if al_truthy(&(rf)) { tail(rf) } else { None });
    let tr = (if (al_truthy(&(ti)) && pairp(tail(ti)) && numberp(nth(1, ti))) { nth(1, ti) } else { None });
    if al_truthy(&(tr)) {
        if al_truthy(&(xa_be_x64_leaf_no_write_in(code, al_wrap((q + 1)), p, tr))) {
            if al_truthy(&(xa_be_x64_leaf_nz_branch_p(ti, cc, taken_p, tr))) {
                xa_be_x64_leaf_same_val_p(code, al_wrap((p - 1)), tr, cur)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `test-ins` immediately feeding branch condition `cc` (taken when `taken-p`, else fallthrough) proves
/// full-width 64-bit `cur != 0`: ZF-producing zero tests for `ne`, `test r, r` / `cmp r, 0` for `s`, and `test r, r` /
/// `cmp r, i32` for ordered nonzero bounds (`g` with c>=0, `ge` with c>=1, `l` with c<=0, `le` with c<=-1, `a`, `ae` with c!=0).
pub fn xa_be_x64_leaf_nz_branch_p(test_ins: Val, cc: Val, taken_p: Val, cur: Val) -> Val {
    if test_ins.is_none() {
        None
    } else {
        let ecc = (if al_truthy(&(taken_p)) { cc } else { xa_be_x64_leaf_inv_cc(cc) });
        if (ecc == "ne") {
            xa_be_x64_leaf_zero_test_p(test_ins, cur)
        } else if (ecc == "s") {
            ((test_ins == vec![28, cur, cur]) || (test_ins == vec![10, cur, 0]))
        } else if al_truthy(&(xa_be_x64_leaf_in_p(ecc, vec!["g", "ge", "l", "le", "a", "ae"]))) {
            let c = (if (test_ins == vec![28, cur, cur]) { 0 } else { (if (pairp(test_ins) &&
                (head(test_ins) == 10) &&
                (nth(1, test_ins) == cur) &&
                al_truthy(&(xa_be_x64_leaf_i32_p(nth(2, test_ins))))) { nth(2, test_ins) } else { None }) });
            if c.is_none() {
                None
            } else if (ecc == "g") {
                (c >= 0)
            } else if (ecc == "ge") {
                (c >= 1)
            } else if (ecc == "l") {
                (c <= 0)
            } else if (ecc == "le") {
                (c <= -1)
            } else if (ecc == "a") {
                true
            } else if (ecc == "ae") {
                (!(c == 0))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
/// starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
/// other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
/// test never satisfies W1 (Sol R2-H1). W2: only a zero or ordered nonzero test of the chain register (or a straight-line
/// copy alias proved equal by `same-val-p`) whose nonzero edge leads to the division, never a constant. Copy links are
/// `mov cur, src` and, ONLY under `('w2 . t)`, at most one `sar cur, 3` whose input carries a MIR low3-zero proof.
pub fn xa_be_x64_leaf_wwalk(code: Val, lbls: Val, preds: Val, p: Val, cur: Val, sar_p: Val, w: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if ((p < 0) || (fuel <= 0)) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 0) {
            let l = nth(1, ins);
            let prev = (if seen.contains_key(l) { seen.get(l) } else { None });
            let st = cons(cur, sar_p);
            if al_truthy(&(member(st, prev))) {
                true
            } else if ((p == 0) || ((!preds.contains_key(l)) && (xa_be_leaf_mir_fall_pred(code, p, "x86-64") < 0))) {
                None
            } else {
                xa_be_x64_leaf_wpreds(code, lbls, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), xa_be_leaf_mir_fall_pred(code, p, "x86-64"), cur, sar_p, w, zin, map_put(seen, l, cons(st, prev)), al_wrap((fuel - 1)))
            }
        } else if (cur < 0) {
            if ((op == 3) &&
                (nth(1, ins) == 5) &&
                (nth(2, ins) == cur) &&
                numberp(nth(3, ins)) &&
                (nth(3, ins) >= 0)) {
                xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(3, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
            } else if al_truthy(&(xa_be_x64_leaf_slot_written_p(ins, cur))) {
                None
            } else {
                xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
            }
        } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![5, 6]))) {
            if (al_truthy(&(xa_be_leaf_w2_p(w))) &&
                al_truthy(&(xa_be_x64_leaf_nz_at_p(code, p, nth(1, ins), None, cur)))) {
                true
            } else {
                xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
            }
        } else if (!(al_truthy(&(xa_be_x64_leaf_writes_p(ins, cur))))) {
            xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        } else if ((op == 1) && numberp(nth(2, ins))) {
            xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(2, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        } else if ((op == 2) && (nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) < 0)) {
            xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(3, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        } else if ((op == 36) &&
            (nth(2, ins) == 3) &&
            (!al_truthy(&(sar_p))) &&
            al_truthy(&(xa_be_leaf_sar_ok_p(w))) &&
            al_truthy(&(xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), cur, zin, HashMap::new(), 256)))) {
            xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, true, w, zin, seen, al_wrap((fuel - 1)))
        } else if ((op == 4) && (!al_truthy(&(sar_p)))) {
            if numberp(nth(2, ins)) {
                xa_be_leaf_w1_word_ok_p(tail(xa_be_leaf_iv_word(nth(2, ins))), w)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Every predecessor of a label (branches js, plus the fallthrough index fp when >= 0) must reach a witness: under W2 the
/// taken edge of a reaching nonzero test of cur (or straight-line copy alias) is one; a `je` edge testing `cur == 0` is
/// rejected; every other edge (and, under W1, every zero-test edge) continues the walk.
pub fn xa_be_x64_leaf_wpreds(code: Val, lbls: Val, preds: Val, js: Val, fp: Val, cur: Val, sar_p: Val, w: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if js.is_none() {
        if (fp >= 0) {
            xa_be_x64_leaf_wwalk(code, lbls, preds, fp, cur, sar_p, w, zin, seen, fuel)
        } else {
            true
        }
    } else {
        let j = head(js);
        let b = al_vec_ref(code, j);
        let rf = if ((cur >= 0) && al_truthy(&(xa_be_x64_leaf_in_p(head(b), vec![5, 6])))) {
            xa_be_x64_leaf_reach_flag_any(code, j)
        } else {
            None
        };
        let ti = (if al_truthy(&(rf)) { tail(rf) } else { None });
        if al_truthy(&(if ((cur >= 0) &&
                    al_truthy(&(xa_be_leaf_w2_p(w))) &&
                    al_truthy(&(xa_be_x64_leaf_in_p(head(b), vec![5, 6]))) &&
                    al_truthy(&(xa_be_x64_leaf_nz_at_p(code, j, nth(1, b), true, cur)))) {
                true
            } else {
                if (!((cur >= 0) &&
                        al_truthy(&(xa_be_x64_leaf_in_p(head(b), vec![5, 6]))) &&
                        (nth(1, b) == "e") &&
                        (ti.is_none() || al_truthy(&(xa_be_x64_leaf_zero_test_p(ti, cur)))))) {
                    xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((j - 1)), cur, sar_p, w, zin, seen, fuel)
                } else {
                    None
                }
            })) {
            xa_be_x64_leaf_wpreds(code, lbls, preds, tail(js), fp, cur, sar_p, w, zin, seen, fuel)
        } else {
            None
        }
    }
}

/// MIR low3-zero proof for the `sar 3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero just
/// after index p on EVERY path, independently of the selector. Seeds: the clone entry (index 0, never a branch target)
/// holds a tagged word in exactly the entry registers zin (each `tagged-*` representation tag of the validator enters
/// packed by `shl 3`), `shl r, k` with k mod 64 >= 3, a constant word divisible by 8, and `xor r, r`. Transfers: copies,
/// `shl` by a smaller count, `neg`, `and` with a Z operand or an immediate divisible by 8, `add`/`sub`/`or`/`xor` and
/// `lea r, [b + d]` of Z operands, `imul` with a Z factor. Anything else, a label revisited on one path, the clone entry
/// outside zin, or exhausted fuel fails closed (a decline, never an admission).
pub fn xa_be_x64_leaf_zwalk(code: Val, preds: Val, p: Val, r: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if ((p < 0) || (fuel <= 0) || (!numberp(r))) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 0) {
            let l = nth(1, ins);
            let prev = (if seen.contains_key(l) { seen.get(l) } else { None });
            let fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64");
            if al_truthy(&(member(r, prev))) {
                true
            } else if (p == 0) {
                (if (!preds.contains_key(l)) { xa_be_x64_leaf_in_p(r, zin) } else { None })
            } else if ((!preds.contains_key(l)) && (fp < 0)) {
                None
            } else {
                xa_be_x64_leaf_zpreds(code, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), fp, r, zin, map_put(seen, l, cons(r, prev)), al_wrap((fuel - 1)))
            }
        } else if (r < 0) {
            if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == r) && numberp(nth(3, ins))) {
                xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), nth(3, ins), zin, seen, al_wrap((fuel - 1)))
            } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) == r) && numberp(nth(3, ins))) {
                (al_mod(tail(xa_be_leaf_iv_word(nth(3, ins))), 8) == 0)
            } else if al_truthy(&(xa_be_x64_leaf_slot_written_p(ins, r))) {
                None
            } else {
                xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
            }
        } else if (!(al_truthy(&(xa_be_x64_leaf_writes_p(ins, r))))) {
            xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
        } else if ((op == 76) && (nth(2, ins) == r)) {
            xa_be_x64_leaf_zdef(code, preds, al_wrap((p - 1)), ins, op, r, zin, seen, al_wrap((fuel - 1)), (fuel >> 1))
        } else if (!(nth(1, ins) == r)) {
            None
        } else {
            xa_be_x64_leaf_zdef(code, preds, al_wrap((p - 1)), ins, op, r, zin, seen, al_wrap((fuel - 1)), (fuel >> 1))
        }
    }
}

/// Every predecessor of a label (branches js, then the fallthrough index fp when >= 0) proves r low3-zero.
pub fn xa_be_x64_leaf_zpreds(code: Val, preds: Val, js: Val, fp: Val, r: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if js.is_none() {
        (if (fp < 0) { true } else { xa_be_x64_leaf_zwalk(code, preds, fp, r, zin, seen, fuel) })
    } else {
        if al_truthy(&(xa_be_x64_leaf_zwalk(code, preds, head(js), r, zin, seen, fuel))) {
            xa_be_x64_leaf_zpreds(code, preds, tail(js), fp, r, zin, seen, fuel)
        } else {
            None
        }
    }
}

/// Low3-zero transfer of the instruction ins writing r (its destination), with q its predecessor index; a binary
/// operation splits the fuel h between its two operand walks.
pub fn xa_be_x64_leaf_zdef(code: Val, preds: Val, q: Val, ins: Val, op: Val, r: Val, zin: Val, seen: Val, f1: Val, h: Val) -> Val {
    let a = nth(2, ins);
    if (op == 1) {
        xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    } else if ((op == 2) && (a == 5) && numberp(nth(3, ins)) && (nth(3, ins) < 0)) {
        xa_be_x64_leaf_zwalk(code, preds, q, nth(3, ins), zin, seen, f1)
    } else if (op == 4) {
        (numberp(a) && (al_mod(tail(xa_be_leaf_iv_word(a)), 8) == 0))
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![27, 163]))) && (a == r)) {
        true
    } else if (op == 34) {
        if numberp(a) {
            (if ((a & 63) >= 3) { true } else { xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1) })
        } else {
            None
        }
    } else if (op == 61) {
        xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1)
    } else if (op == 31) {
        if numberp(a) {
            if (al_mod(a, 8) == 0) {
                true
            } else {
                xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1)
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![11, 12, 32, 33]))) {
        if numberp(a) {
            if (al_mod(a, 8) == 0) {
                xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1)
            } else {
                None
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![26, 37]))) {
        al_or(
            xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, h),
            || xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, h)
        )
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![23, 24, 25, 27]))) {
        if al_truthy(&(xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, h))) {
            xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, h)
        } else {
            None
        }
    } else if (op == 76) {
        if al_truthy(&(xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, h))) {
            xa_be_x64_leaf_zwalk(code, preds, q, nth(3, ins), zin, seen, h)
        } else {
            None
        }
    } else if (op == 14) {
        if numberp(nth(3, ins)) {
            if (al_mod(nth(3, ins), 8) == 0) {
                xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Operand binding (Section 3.4 (b)/(c); Sol R2-H1, Sol R3-H1, Neon R4-H1): true when register r holds, just after index
/// p on EVERY path, the value of the AIR operand location loc the selector recorded in the division's identity tag.
/// `(imm . u)`: a materialization of the normalized word u reached through copy links (`xor r, r` for u = 0). `(gpr . g)` or
/// `(mem . off)`: a copy chain (register moves, private-slot spills and reloads) that reads loc, or copies its value into
/// loc, at a point after which loc is never rewritten on the way to the division. The one exemption is for loc = rdx and
/// names exact instruction indices: ex lists THIS division's own rdx clobbers `(s . e)` as its sequence proof found them
/// (the reaching `xor edx, edx` / `mov rdx, 0` of an unsigned `div`; the adjacent `cqo` of an `idiv` and the
/// `mov rdx, INT64_MIN` of its proved INT64_MIN / -1 guard), e giving the shadow where rdx may hold that clobber's
/// output: the label-free, branch-free straight-line range [s, e] for the `xor` and the `cqo`, and for the guard's
/// INT64_MIN the map of every index its value may reach in the clone CFG (`xa-be-x64-leaf-min-reach`, Neon R4-H1). A
/// binding of rdx inside a shadow is refused, so rdx is never bound where it may still hold a clobber's output; any other
/// rdx write, whatever its shape, a revisited label, or the clone entry fails closed.
pub fn xa_be_x64_leaf_bind_p(code: Val, preds: Val, p: Val, r: Val, loc: Val, ex: Val) -> Val {
    if pairp(loc) {
        if al_truthy(&(xa_be_x64_leaf_in_p(head(loc), vec![sym("imm"), sym("gpr"), sym("mem")]))) {
            if numberp(tail(loc)) {
                if numberp(r) {
                    xa_be_x64_leaf_bwalk(code, preds, p, cons(sym("gpr"), r), loc, ex, None, HashMap::new(), 512)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

pub fn xa_be_x64_leaf_bwalk(code: Val, preds: Val, p: Val, cur: Val, loc: Val, ex: Val, dirty: Val, seen: Val, fuel: Val) -> Val {
    if ((cur == loc) &&
        (!al_truthy(&(dirty))) &&
        (!(al_truthy(&(xa_be_x64_leaf_rdx_shadow_p(p, loc, ex)))))) {
        true
    } else if ((p < 0) || (fuel <= 0)) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 0) {
            let l = nth(1, ins);
            let fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64");
            if (seen.contains_key(l) || (p == 0) || ((!preds.contains_key(l)) && (fp < 0))) {
                None
            } else {
                xa_be_x64_leaf_bpreds(code, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), fp, cur, loc, ex, dirty, map_put(seen, l, true), al_wrap((fuel - 1)))
            }
        } else {
            let c1 = xa_be_x64_leaf_chain_src(ins, cur, loc);
            if ((!al_truthy(&(dirty))) &&
                (!(al_truthy(&(xa_be_x64_leaf_rdx_shadow_p(p, loc, ex))))) &&
                al_truthy(&(xa_be_x64_leaf_copy_into_loc_p(ins, cur, loc)))) {
                true
            } else if al_eq(c1, sym("done")) {
                true
            } else if al_eq(c1, sym("fail")) {
                None
            } else {
                xa_be_x64_leaf_bwalk(code, preds, al_wrap((p - 1)), c1, loc, ex, if al_truthy(&(dirty)) {
                    dirty
                } else {
                    if (!(al_eq(head(loc), sym("imm")))) {
                        if al_truthy(&(xa_be_x64_leaf_loc_written_p(ins, loc))) {
                            (!(al_truthy(&(xa_be_x64_leaf_div_clobber_p(p, loc, ex)))))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }, seen, al_wrap((fuel - 1)))
            }
        }
    }
}

pub fn xa_be_x64_leaf_bpreds(code: Val, preds: Val, js: Val, fp: Val, cur: Val, loc: Val, ex: Val, dirty: Val, seen: Val, fuel: Val) -> Val {
    if js.is_none() {
        if (fp < 0) {
            true
        } else {
            xa_be_x64_leaf_bwalk(code, preds, fp, cur, loc, ex, dirty, seen, fuel)
        }
    } else {
        if al_truthy(&(xa_be_x64_leaf_bwalk(code, preds, head(js), cur, loc, ex, dirty, seen, fuel))) {
            xa_be_x64_leaf_bpreds(code, preds, tail(js), fp, cur, loc, ex, dirty, seen, fuel)
        } else {
            None
        }
    }
}

/// The chain location just before x86-64 ins for chain location cur (`(gpr . r)` or `(mem . off)`): cur when ins writes
/// neither it nor anything it names, the source of a copy into cur (`mov r, s`, a private-slot reload `mov r, [rbp+off]`,
/// a spill `mov [rbp+off], s`), 'done for the materialization of the bound immediate `(imm . u)`, else 'fail.
pub fn xa_be_x64_leaf_chain_src(ins: Val, cur: Val, loc: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    let a = (if pairp(ins) { nth(2, ins) } else { None });
    if al_eq(head(cur), sym("gpr")) {
        let r = tail(cur);
        if (!(al_truthy(&(xa_be_x64_leaf_writes_p(ins, r))))) {
            cur
        } else if (!(nth(1, ins) == r)) {
            sym("fail")
        } else if ((op == 1) && numberp(a)) {
            cons(sym("gpr"), a)
        } else if ((op == 2) && (a == 5) && numberp(nth(3, ins))) {
            cons(sym("mem"), nth(3, ins))
        } else if (al_eq(head(loc), sym("imm")) && (op == 4) && numberp(a)) {
            if (tail(xa_be_leaf_iv_word(a)) == tail(loc)) {
                sym("done")
            } else {
                sym("fail")
            }
        } else if (al_eq(head(loc), sym("imm")) &&
            al_truthy(&(xa_be_x64_leaf_in_p(op, vec![27, 163]))) &&
            (a == r)) {
            if (tail(loc) == 0) {
                sym("done")
            } else {
                sym("fail")
            }
        } else {
            sym("fail")
        }
    } else if ((op == 3) && (nth(1, ins) == 5) && (a == tail(cur)) && numberp(nth(3, ins))) {
        cons(sym("gpr"), nth(3, ins))
    } else if al_truthy(&(xa_be_x64_leaf_slot_written_p(ins, tail(cur)))) {
        sym("fail")
    } else {
        cur
    }
}

/// True when ins copies the chain location cur into the bound location loc (`mov g, c`, a spill `mov [rbp+off], c`, or a
/// reload `mov g, [rbp+off]` of the chain's slot): with loc never rewritten afterwards, both hold the chain value.
pub fn xa_be_x64_leaf_copy_into_loc_p(ins: Val, cur: Val, loc: Val) -> Val {
    if pairp(ins) {
        (if (al_eq(head(loc), sym("gpr")) && al_eq(head(cur), sym("gpr"))) { (ins == vec![1, tail(loc), tail(cur)]) } else { (if (al_eq(head(loc), sym("mem")) && al_eq(head(cur), sym("gpr"))) { (ins == vec![3, 5, tail(loc), tail(cur)]) } else { (if (al_eq(head(loc), sym("gpr")) && al_eq(head(cur), sym("mem"))) { (ins == vec![2, tail(loc), 5, tail(cur)]) } else { None }) }) })
    } else {
        None
    }
}

/// True when ins may write the 8-byte private slot [rbp + off] (any rbp-based store overlapping it).
pub fn xa_be_x64_leaf_slot_written_p(ins: Val, off: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        true
    } else {
        if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![3, 39, 96, 115, 136, 142, 144]))) {
            (
                (nth(1, ins) == 5) &&
                (
                    (!(numberp(nth(2, ins)))) ||
                    ((nth(2, ins) < al_wrap((off + 8))) && (al_wrap((nth(2, ins) + 8)) > off))
                )
            )
        } else {
            None
        }
    }
}

/// True when ins may write the bound location loc.
pub fn xa_be_x64_leaf_loc_written_p(ins: Val, loc: Val) -> Val {
    if al_eq(head(loc), sym("gpr")) {
        xa_be_x64_leaf_writes_p(ins, tail(loc))
    } else {
        xa_be_x64_leaf_slot_written_p(ins, tail(loc))
    }
}

/// True when loc is rdx (or rax for a `'rax` entry) and index p is one of THIS division's own clobbers ex:
/// `(s . e)` exempts rdx; `('rax s . e)` exempts ONLY this division's straight-line rax dividend load during divisor binding.
pub fn xa_be_x64_leaf_div_clobber_p(p: Val, loc: Val, ex: Val) -> Val {
    if (loc == cons(sym("gpr"), 2)) {
        xa_be_x64_leaf_ex_at_p(ex, p, None)
    } else if (loc == cons(sym("gpr"), 0)) {
        xa_be_x64_leaf_ex_at_p(ex, p, true)
    } else {
        None
    }
}

pub fn xa_be_x64_leaf_ex_at_p(ex: Val, p: Val, rax_p: Val) -> Val {
    if ex.is_none() {
        None
    } else {
        let it = head(ex);
        if al_truthy(&(if al_truthy(&(rax_p)) {
            (al_eq(head(it), sym("rax")) && (head(tail(it)) == p))
        } else {
            (numberp(head(it)) && (head(it) == p))
        })) {
            true
        } else {
            xa_be_x64_leaf_ex_at_p(tail(ex), p, rax_p)
        }
    }
}

/// True when loc is rdx (or rax for a `'rax` entry) and the point just after index p lies in the shadow of one of the
/// division's own clobbers ex, where that register may hold the clobber's output rather than the AIR operand.
pub fn xa_be_x64_leaf_rdx_shadow_p(p: Val, loc: Val, ex: Val) -> Val {
    if (loc == cons(sym("gpr"), 2)) {
        xa_be_x64_leaf_in_shadow_p(ex, p, None)
    } else if (loc == cons(sym("gpr"), 0)) {
        xa_be_x64_leaf_in_shadow_p(ex, p, true)
    } else {
        None
    }
}

pub fn xa_be_x64_leaf_in_shadow_p(ex: Val, p: Val, rax_p: Val) -> Val {
    if ex.is_none() {
        None
    } else {
        let it = head(ex);
        let hit = (if al_truthy(&(rax_p)) { (al_eq(head(it), sym("rax")) && ((p >= head(tail(it))) && (p <= tail(tail(it))))) } else { (if (!numberp(head(it))) { None } else { (if numberp(tail(it)) { ((p >= head(it)) && (p <= tail(it))) } else { tail(it).contains_key(p) }) }) });
        if al_truthy(&(hit)) {
            true
        } else {
            xa_be_x64_leaf_in_shadow_p(tail(ex), p, rax_p)
        }
    }
}

/// Index of the nearest straight-line instruction before p loading rax (dividend setup immediately before `div`/`idiv`)
/// with zero intervening labels, branches, or other writes to rax, or -1.
pub fn xa_be_x64_leaf_rax_load(code: Val, p: Val) -> Val {
    if (p < 0) {
        -1
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(al_vec_ref(code, p)), vec![0, 5, 6, 7, 8]))) {
        -1
    } else if al_truthy(&(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), 0))) {
        let ins = al_vec_ref(code, p);
        if ((head(ins) == 4) ||
            (head(ins) == 1) ||
            (head(ins) == 2) ||
            al_truthy(&(member(ins, vec![vec![163, 0, 0], vec![27, 0, 0]])))) {
            p
        } else {
            -1
        }
    } else {
        xa_be_x64_leaf_rax_load(code, al_wrap((p - 1)))
    }
}

/// True when no branch lies in the index range [lo, hi).
pub fn xa_be_x64_leaf_no_branch_in(code: Val, lo: Val, hi: Val) -> Val {
    if (lo >= hi) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(al_vec_ref(code, lo)), vec![5, 6, 7, 8]))) {
        None
    } else {
        xa_be_x64_leaf_no_branch_in(code, al_wrap((lo + 1)), hi)
    }
}

/// Index of the nearest straight-line instruction before p zeroing rdx (`xor edx, edx`, `xor rdx, rdx`, `mov rdx, 0`)
/// with zero intervening labels, branches or writes to rdx, or -1: the unsigned `div`'s own high-half initialization,
/// whose shadow up to the division is therefore label-free and branch-free.
pub fn xa_be_x64_leaf_rdx_zero(code: Val, p: Val) -> Val {
    if (p < 0) {
        -1
    } else if al_truthy(&(member(al_vec_ref(code, p), vec![vec![163, 2, 2], vec![27, 2, 2], vec![4, 2, 0]]))) {
        p
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(al_vec_ref(code, p)), vec![0, 5, 6, 7, 8]))) {
        -1
    } else if al_truthy(&(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), 2))) {
        -1
    } else {
        xa_be_x64_leaf_rdx_zero(code, al_wrap((p - 1)))
    }
}

/// True when registers a and b hold the same value just after index p: equal, or a straight-line `mov a, b` /
/// `mov b, a` reached with zero intervening writes to either.
pub fn xa_be_x64_leaf_same_val_p(code: Val, p: Val, a: Val, b: Val) -> Val {
    if (a == b) {
        true
    } else if (p < 0) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        if (head(ins) == 0) {
            None
        } else if ((ins == vec![1, a, b]) || (ins == vec![1, b, a])) {
            true
        } else if (al_truthy(&(xa_be_x64_leaf_writes_p(ins, a))) || al_truthy(&(xa_be_x64_leaf_writes_p(ins, b)))) {
            None
        } else {
            xa_be_x64_leaf_same_val_p(code, al_wrap((p - 1)), a, b)
        }
    }
}

/// Index of the reaching straight-line definition of r before p (no other write in between), or -1.
pub fn xa_be_x64_leaf_reach_def(code: Val, p: Val, r: Val) -> Val {
    if (p < 0) {
        -1
    } else if (head(al_vec_ref(code, p)) == 0) {
        -1
    } else if al_truthy(&(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), r))) {
        p
    } else {
        xa_be_x64_leaf_reach_def(code, al_wrap((p - 1)), r)
    }
}

/// Signed overflow proof for the `idiv` at index i (`cqo` at i - 1): the selector's guard
/// `cmp r_div, -1; jne ok; mov r_min, INT64_MIN; cmp r_num, r_min; jne ok; ...; ok: cqo; idiv r_div` with `ok`
/// entered ONLY through the two adjacent `jne` edges (no fallthrough, no other branch), r_div holding the divisor
/// and r_num the dividend `rax`; or a dividend whose reaching definition is `mov rax, s` (s != INT64_MIN) or
/// `xor eax, eax` / `xor rax, rax`. Returns the division's own rdx clobbers for the operand bindings, the `cqo` with
/// shadow [i - 1, i - 1] and, when the proved guard materializes INT64_MIN in rdx at d, that instruction (Sol R3-H1)
/// with its exact CFG shadow (Neon R4-H1: a `jne ok` falls through with rdx still INT64_MIN); nil when the proof fails.
pub fn xa_be_x64_leaf_sdiv_ex(code: Val, lbls: Val, preds: Val, i: Val, rd: Val) -> Val {
    let k = al_wrap((i - 2));
    let lab = (if (k >= 0) { al_vec_ref(code, k) } else { None });
    let cq = cons(al_wrap((i - 1)), al_wrap((i - 1)));
    if (pairp(lab) && (head(lab) == 0)) {
        let js = (if preds.contains_key(nth(1, lab)) { preds.get(nth(1, lab)) } else { None });
        let fp = xa_be_leaf_mir_fall_pred(code, k, "x86-64");
        let g = (if ((xa_list_len(js) == 2) && (fp < 0)) { xa_be_x64_leaf_guard_pair(code, head(js), nth(1, js), rd) } else { (if ((xa_list_len(js) == 1) &&
            (fp == al_wrap((k - 1))) &&
            al_truthy(&(xa_be_x64_leaf_guard_div_p(code, head(js), rd)))) { xa_be_x64_leaf_guard_min_cc(code, fp, "e") } else { None }) });
        if g.is_none() {
            None
        } else if numberp(g) {
            vec![cq, cons(g, xa_be_x64_leaf_min_reach(code, lbls, g, i))]
        } else {
            vec![cq]
        }
    } else {
        let d = xa_be_x64_leaf_reach_def(code, al_wrap((i - 2)), 0);
        if ((d >= 0) &&
            al_truthy(&({
                let ins = al_vec_ref(code, d);
                (
                    (ins == vec![163, 0, 0]) ||
                    (
                        (ins == vec![27, 0, 0]) ||
                        (
                            (head(ins) == 4) &&
                            (
                                (nth(1, ins) == 0) &&
                                (numberp(nth(2, ins)) && (!(xa_air_opt_kb_wrap(nth(2, ins)) == -9223372036854775808)))
                            )
                        )
                    )
                )
            }))) {
            vec![cq]
        } else {
            None
        }
    }
}

/// One `jne` must be the `cmp r_div, -1` edge and the other the `cmp r_num, r_min` edge (either order in code): the
/// guard's result of `xa-be-x64-leaf-guard-min`, or nil.
pub fn xa_be_x64_leaf_guard_pair(code: Val, j1: Val, j2: Val, rd: Val) -> Val {
    let a = if al_truthy(&(xa_be_x64_leaf_guard_div_p(code, j1, rd))) {
        xa_be_x64_leaf_guard_min(code, j2)
    } else {
        None
    };
    if (!a.is_none()) {
        a
    } else if al_truthy(&(xa_be_x64_leaf_guard_div_p(code, j2, rd))) {
        xa_be_x64_leaf_guard_min(code, j1)
    } else {
        None
    }
}

/// The adjacent pair `cmp r, -1; jne ok` at j - 1, j where r holds the divisor rd.
pub fn xa_be_x64_leaf_guard_div_p(code: Val, j: Val, rd: Val) -> Val {
    let b = al_vec_ref(code, j);
    let c = (if (j > 0) { al_vec_ref(code, al_wrap((j - 1))) } else { None });
    if (head(b) == 5) {
        if (nth(1, b) == "ne") {
            if pairp(c) {
                if (head(c) == 10) {
                    if (nth(2, c) == -1) {
                        xa_be_x64_leaf_same_val_p(code, al_wrap((j - 2)), nth(1, c), rd)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// The adjacent pair `cmp r_num, r_min; jcc` at j - 1, j (`cc` = `"ne"` for taken edge into `ok`, `"e"` for fallthrough
/// into `ok`) where r_num holds rax and r_min's reaching definition is `mov r_min, INT64_MIN` at d with zero intervening
/// writes (and so no label): d when r_min is rdx and no branch lies between d and the `cmp`, t for another r_min, nil else.
pub fn xa_be_x64_leaf_guard_min(code: Val, j: Val) -> Val {
    xa_be_x64_leaf_guard_min_cc(code, j, "ne")
}

pub fn xa_be_x64_leaf_guard_min_cc(code: Val, j: Val, cc: Val) -> Val {
    let b = al_vec_ref(code, j);
    let c = (if (j > 0) { al_vec_ref(code, al_wrap((j - 1))) } else { None });
    if ((head(b) == 5) &&
        (nth(1, b) == cc) &&
        pairp(c) &&
        (head(c) == 22) &&
        al_truthy(&(xa_be_x64_leaf_same_val_p(code, al_wrap((j - 2)), nth(1, c), 0)))) {
        let d = xa_be_x64_leaf_reach_def(code, al_wrap((j - 2)), nth(2, c));
        if (!((d >= 0) && (al_vec_ref(code, d) == vec![4, nth(2, c), -9223372036854775808]))) {
            None
        } else if (!(nth(2, c) == 2)) {
            true
        } else if al_truthy(&(xa_be_x64_leaf_no_branch_in(code, al_wrap((d + 1)), al_wrap((j - 1))))) {
            d
        } else {
            None
        }
    } else {
        None
    }
}

/// Exact shadow of the guard's `mov rdx, INT64_MIN` at index d (Neon R4-H1): d and every index the value may reach in the
/// clone CFG, following every successor of every instruction (both edges of each conditional branch, so the fallthrough
/// of the guard's own `jne ok`, where rdx still holds INT64_MIN), up to the division at i or an instruction that
/// overwrites all of rdx without reading it (the `cqo` at i - 1 is one); a map index -> t.
pub fn xa_be_x64_leaf_min_reach(code: Val, lbls: Val, d: Val, i: Val) -> Val {
    xa_be_x64_leaf_reach_wl(code, lbls, i, xa_be_x64_leaf_succs(code, lbls, d), map_put(HashMap::new(), d, true))
}

pub fn xa_be_x64_leaf_reach_wl(code: Val, lbls: Val, i: Val, wl: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else if (seen.contains_key(head(wl)) ||
        (head(wl) == i) ||
        al_truthy(&(xa_be_x64_leaf_rdx_kill_p(al_vec_ref(code, head(wl)))))) {
        xa_be_x64_leaf_reach_wl(code, lbls, i, tail(wl), seen)
    } else {
        xa_be_x64_leaf_reach_wl(code, lbls, i, xa_rev_prepend(xa_be_x64_leaf_succs(code, lbls, head(wl)), tail(wl)), map_put(seen, head(wl), true))
    }
}

/// Successor indices of index q in the clone CFG: the next index unless ins ends straight-line flow (`ret`, `jmp`), plus
/// the label a branch names when it is a clone label (a branch to the bailout label leaves the clone).
pub fn xa_be_x64_leaf_succs(code: Val, lbls: Val, q: Val) -> Val {
    let ins = al_vec_ref(code, q);
    let l = xa_be_leaf_mir_br_lbl(ins, "x86-64");
    let ft = if (al_truthy(&(xa_be_leaf_mir_term_p(ins, "x86-64"))) || (al_wrap((q + 1)) >= code.len())) {
        None
    } else {
        vec![al_wrap((q + 1))]
    };
    if ((!l.is_none()) && lbls.contains_key(l)) {
        cons(lbls.get(l), ft)
    } else {
        ft
    }
}

/// True when x86-64 MIR ins overwrites all of rdx without reading it, so no earlier rdx value survives it: `mov rdx, imm`,
/// a full-width copy, load, `lea`, `movq`, `popcnt`, `imul r, s, imm` or sign / zero extension into rdx from other
/// registers, the zero idioms `xor edx, edx` / `xor rdx, rdx` / `sub rdx, rdx`, `cqo`, and `mul` / `imul` of another
/// register. A read-modify-write, conditional or partial write of rdx (`bsf` / `bsr` and `tzcnt`, which a CPU without
/// BMI1 runs as `bsf`, keep it for a zero source), and every other opcode, is no kill.
pub fn xa_be_x64_leaf_rdx_kill_p(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![4, 16, 80]))) {
        (nth(1, ins) == 2)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![24, 27, 163]))) {
        ((nth(1, ins) == 2) && (nth(2, ins) == 2))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![1, 2, 14, 38, 56, 69, 77, 135, 143, 245]))) {
        ((nth(1, ins) == 2) && (!(nth(2, ins) == 2)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![40, 42, 44, 120, 148, 187, 246, 247]))) {
        ((nth(1, ins) == 2) && ((!(nth(2, ins) == 2)) && (!(nth(3, ins) == 2))))
    } else if (op == 145) {
        ((nth(2, ins) == 2) && (!(nth(3, ins) == 2)))
    } else if (op == 52) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![63, 64]))) {
        (!(nth(1, ins) == 2))
    } else {
        None
    }
}

/// Check every `div`/`idiv` of the swept x86-64 clone (Section 3.4 (a)-(d); Sol R2-H1) against the validator's
/// per-division witness table wits (`(name kind . val)` records), with zin the tagged entry registers. Every MIR division
/// must carry the identity tag `(xa-div name aloc bloc)` the selector attaches in a clone context and name a distinct AIR
/// division (an untagged, unknown or repeated name fails) whose own record is W1 or W2 (never `'none`); rax and the
/// divisor register must be bound to that division's AIR dividend and divisor locations; and the divisor must satisfy
/// exactly that witness. `div r32` (238) never passes.
pub fn xa_be_x64_leaf_div_ok_p(body: Val, wits: Val, zin: Val) -> Val {
    let code = xa_air_list_to_vec(body);
    xa_be_x64_leaf_div_scan(code, xa_be_leaf_mir_labels(code, 0, 0, HashMap::new()), xa_be_leaf_mir_preds(code, 0, "x86-64", HashMap::new()), 0, wits, zin, HashMap::new())
}

/// Scan for divisions from index i (done: the AIR division names already matched): an unsigned `div` needs the reaching
/// `xor edx, edx` (zero high half of the dividend), a signed `idiv` the adjacent `cqo` and the INT64_MIN / -1 guard bound to
/// the dividend `rax` and the divisor. Those proofs yield ex, the indices of exactly this division's own rdx clobbers and
/// their shadows (Sol R3-H1, Neon R4-H1), the only rdx writes either operand binding exempts; then the divisor proof runs
/// under the division's own witness.
pub fn xa_be_x64_leaf_div_scan(code: Val, lbls: Val, preds: Val, i: Val, wits: Val, zin: Val, done: Val) -> Val {
    if (i >= code.len()) {
        true
    } else {
        let ins = al_vec_ref(code, i);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 238) {
            None
        } else if (!(al_truthy(&(xa_be_x64_leaf_in_p(op, vec![65, 66]))))) {
            xa_be_x64_leaf_div_scan(code, lbls, preds, al_wrap((i + 1)), wits, zin, done)
        } else {
            let tag = (if (xa_list_len(ins) == 3) { nth(2, ins) } else { None });
            let nm = (if al_truthy(&(xa_be_leaf_div_tag_p(tag))) { nth(1, tag) } else { None });
            let w = if (al_truthy(&(nm)) && (!done.contains_key(nm))) {
                xa_be_leaf_wit_of(wits, nm)
            } else {
                None
            };
            let rd = nth(1, ins);
            let ex = (if (w.is_none() || (!numberp(rd)) || (rd == 0) || (rd == 2)) { None } else { (if (op == 65) { {
                let z = xa_be_x64_leaf_rdx_zero(code, al_wrap((i - 1)));
                if (z >= 0) {
                    vec![cons(z, al_wrap((i - 1)))]
                } else {
                    None
                }
            } } else { (if ((i > 0) && (al_vec_ref(code, al_wrap((i - 1))) == vec![52])) { xa_be_x64_leaf_sdiv_ex(code, lbls, preds, i, rd) } else { None }) }) });
            let rk = if (pairp(ex) && (nth(3, tag) == cons(sym("gpr"), 0))) {
                xa_be_x64_leaf_rax_load(code, al_wrap((i - 1)))
            } else {
                -1
            };
            let ex1 = (if (rk >= 0) { cons(cons(sym("rax"), cons(rk, al_wrap((i - 1)))), ex) } else { ex });
            if pairp(ex) {
                if al_truthy(&(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), 0, nth(2, tag), ex))) {
                    if al_truthy(&(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), rd, nth(3, tag), ex1))) {
                        if al_truthy(&(xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((i - 1)), rd, None, w, zin, HashMap::new(), 512))) {
                            xa_be_x64_leaf_div_scan(code, lbls, preds, al_wrap((i + 1)), wits, zin, map_put(done, nm, true))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

