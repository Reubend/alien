// [Alien pure view (rust) | 49 fns, 0 structs | 0 effectful]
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

/// True when x86-64 MIR ins is legal in a prefix range: GPR ALU / move / flag / shift, bswap, bsf/bsr, mul/imul,
/// cqo, labels, padding, control flow, and the whitelisted GPR spill / reload of a private rbp slot (the clone body
/// reaches rbp only through descriptor spill slots). Any FPR/SIMD use, other memory access (rt_val_t too), division,
/// feature-gated `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
pub fn xa_be_x64_leaf_pre_ins_p(ins: Val) -> Val {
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
                    207
                ]
            ),
            || (((head(ins) == 2) && (nth(2, ins) == 5)) || ((head(ins) == 3) && (nth(1, ins) == 5)))
        )
    } else {
        None
    }
}

/// True when AArch64 MIR ins is legal in a prefix range: GPR ALU / move / flag ops, rbit, clz, rev, smulh / umulh,
/// mul / madd / msub, labels and control flow. FP, memory, division and every unknown op are NON_PRE.
pub fn xa_be_a64_leaf_pre_ins_p(ins: Val) -> Val {
    if pairp(ins) {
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
        )
    } else {
        None
    }
}

/// Forward OR fixpoint of `touched` (a NON_PRE instruction executed) over the clone CFG from the entry (index 0,
/// synthetic incoming `false`). Fails ('fail) when a branch to the bailout label is reachable with touched = t, so
/// no NON_PRE instruction is ever hoisted across a cut; returns t otherwise.
pub fn xa_be_leaf_prefix_ok_p(code: Val, isa: Val, bail: Val) -> Val {
    let lbls = xa_be_leaf_mir_labels(code, 0, (if (isa == "x86-64") { 0 } else { sym("lbl") }), HashMap::new());
    xa_be_leaf_prefix_wl(code, isa, bail, lbls, vec![cons(0, None)], HashMap::new())
}

/// Worklist over (index . touched) entry states; st maps a block-start index to the joined touched state seen.
pub fn xa_be_leaf_prefix_wl(code: Val, isa: Val, bail: Val, lbls: Val, wl: Val, st: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let i = head(head(wl));
        let tin = tail(head(wl));
        let old = (if st.contains_key(i) { st.get(i) } else { sym("none") });
        if ((old == true) || ((old == None) && tin.is_none())) {
            xa_be_leaf_prefix_wl(code, isa, bail, lbls, tail(wl), st)
        } else {
            let r = xa_be_leaf_prefix_blk(code, isa, bail, lbls, al_wrap((i + 1)), (if al_truthy(&(tin)) { tin } else { (old == true) }), tail(wl));
            if al_eq(r, sym("fail")) {
                None
            } else {
                xa_be_leaf_prefix_wl(code, isa, bail, lbls, r, map_put(st, i, (if al_truthy(&(tin)) { tin } else { (old == true) })))
            }
        }
    }
}

/// Walk straight-line code from i with touched state tin, pushing successor states; 'fail at a touched bailout.
pub fn xa_be_leaf_prefix_blk(code: Val, isa: Val, bail: Val, lbls: Val, i: Val, tin: Val, wl: Val) -> Val {
    if (i >= code.len()) {
        wl
    } else {
        let ins = al_vec_ref(code, i);
        let l = xa_be_leaf_mir_br_lbl(ins, isa);
        let lbl_p = (pairp(ins) && (head(ins) == (if (isa == "x86-64") { 0 } else { sym("lbl") })));
        let t1 = if al_truthy(&(tin)) {
            tin
        } else {
            (!(al_truthy(&((if (isa == "x86-64") { xa_be_x64_leaf_pre_ins_p(ins) } else { xa_be_a64_leaf_pre_ins_p(ins) })))))
        };
        if (al_truthy(&(lbl_p)) && (i > 0)) {
            cons(cons(i, tin), wl)
        } else if ((l == bail) && al_truthy(&(tin))) {
            sym("fail")
        } else if al_truthy(&(xa_be_leaf_mir_term_p(ins, isa))) {
            if (l.is_none() || (l == bail)) {
                wl
            } else if lbls.contains_key(l) {
                cons(cons(lbls.get(l), tin), wl)
            } else {
                sym("fail")
            }
        } else if ((!l.is_none()) && (!(l == bail))) {
            if lbls.contains_key(l) {
                xa_be_leaf_prefix_blk(code, isa, bail, lbls, al_wrap((i + 1)), t1, cons(cons(lbls.get(l), tin), wl))
            } else {
                sym("fail")
            }
        } else {
            xa_be_leaf_prefix_blk(code, isa, bail, lbls, al_wrap((i + 1)), t1, wl)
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

/// W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
/// starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
/// other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
/// test never satisfies W1 (Sol R2-H1). W2: only a zero test of the chain register whose nonzero edge leads to the
/// division with zero intervening writes (the not-taken edge of an adjacent `test/cmp; je`, or the taken edge of an
/// adjacent `test/cmp; jne`), never a constant. Copy links are `mov cur, src` and, ONLY under `('w2 . t)`, at most one
/// `sar cur, 3` whose input carries a MIR low3-zero proof on every path (`xa-be-x64-leaf-zwalk` from the tagged entry
/// registers zin): `test r, r; je bail; sar r, 3; div r` divides by zero for an unconstrained r = 1..7 (Neon R1 HIGH-1,
/// Sol R2-H1). A path reaching the clone entry, the synthetic C-call edge, fails; seen guards revisited labels.
pub fn xa_be_x64_leaf_wwalk(code: Val, lbls: Val, preds: Val, p: Val, cur: Val, sar_p: Val, w: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if ((p < 0) || (fuel <= 0)) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 0) {
            let l = nth(1, ins);
            if (seen.contains_key(l) ||
                (p == 0) ||
                ((!preds.contains_key(l)) && (xa_be_leaf_mir_fall_pred(code, p, "x86-64") < 0))) {
                None
            } else {
                xa_be_x64_leaf_wpreds(code, lbls, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), xa_be_leaf_mir_fall_pred(code, p, "x86-64"), cur, sar_p, w, zin, map_put(seen, l, true), al_wrap((fuel - 1)))
            }
        } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![5, 6]))) {
            if (al_truthy(&(xa_be_leaf_w2_p(w))) &&
                (nth(1, ins) == "e") &&
                (p > 0) &&
                al_truthy(&(xa_be_x64_leaf_zero_test_p(al_vec_ref(code, al_wrap((p - 1))), cur)))) {
                true
            } else {
                xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
            }
        } else if (!(al_truthy(&(xa_be_x64_leaf_writes_p(ins, cur))))) {
            xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        } else if ((op == 1) && numberp(nth(2, ins))) {
            xa_be_x64_leaf_wwalk(code, lbls, preds, al_wrap((p - 1)), nth(2, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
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
/// taken edge of an adjacent zero test of cur and `jne` is one; a `je` edge into the label is rejected; every other edge
/// (and, under W1, every zero-test edge) continues the walk.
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
        if al_truthy(&(if (al_truthy(&(xa_be_leaf_w2_p(w))) &&
                    al_truthy(&(xa_be_x64_leaf_in_p(head(b), vec![5, 6]))) &&
                    (nth(1, b) == "ne") &&
                    (j > 0) &&
                    al_truthy(&(xa_be_x64_leaf_zero_test_p(al_vec_ref(code, al_wrap((j - 1))), cur)))) {
                true
            } else {
                if (!(al_truthy(&(xa_be_x64_leaf_in_p(head(b), vec![5, 6]))) && (nth(1, b) == "e"))) {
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
            let fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64");
            if seen.contains_key(l) {
                None
            } else if (p == 0) {
                (if (!preds.contains_key(l)) { xa_be_x64_leaf_in_p(r, zin) } else { None })
            } else if ((!preds.contains_key(l)) && (fp < 0)) {
                None
            } else {
                xa_be_x64_leaf_zpreds(code, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), fp, r, zin, map_put(seen, l, true), al_wrap((fuel - 1)))
            }
        } else if (!(al_truthy(&(xa_be_x64_leaf_writes_p(ins, r))))) {
            xa_be_x64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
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

/// True when loc is rdx and index p is one of THIS division's own rdx clobbers ex (`(s . e)` records): a write with the
/// same shape at any other index (another division's, or an unrelated `mov rdx, INT64_MIN`) is never exempt.
pub fn xa_be_x64_leaf_div_clobber_p(p: Val, loc: Val, ex: Val) -> Val {
    (if (loc == cons(sym("gpr"), 2)) { xa_be_x64_leaf_ex_at_p(ex, p) } else { None })
}

pub fn xa_be_x64_leaf_ex_at_p(ex: Val, p: Val) -> Val {
    if ex.is_none() {
        None
    } else if (head(head(ex)) == p) {
        true
    } else {
        xa_be_x64_leaf_ex_at_p(tail(ex), p)
    }
}

/// True when loc is rdx and the point just after index p lies in the shadow of one of the division's own rdx clobbers ex
/// (the range [s, e], or the index map e), where rdx may hold the clobber's output rather than the AIR operand.
pub fn xa_be_x64_leaf_rdx_shadow_p(p: Val, loc: Val, ex: Val) -> Val {
    (if (loc == cons(sym("gpr"), 2)) { xa_be_x64_leaf_in_shadow_p(ex, p) } else { None })
}

pub fn xa_be_x64_leaf_in_shadow_p(ex: Val, p: Val) -> Val {
    let e = (if ex.is_none() { None } else { tail(head(ex)) });
    if ex.is_none() {
        None
    } else if al_truthy(&((if numberp(e) { ((p >= head(head(ex))) && (p <= e)) } else { e.contains_key(p) }))) {
        true
    } else {
        xa_be_x64_leaf_in_shadow_p(tail(ex), p)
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
        let g = if ((xa_list_len(js) == 2) && (xa_be_leaf_mir_fall_pred(code, k, "x86-64") < 0)) {
            xa_be_x64_leaf_guard_pair(code, head(js), nth(1, js), rd)
        } else {
            None
        };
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

/// The adjacent pair `cmp r_num, r_min; jne ok` at j - 1, j where r_num holds rax and r_min's reaching definition
/// is `mov r_min, INT64_MIN` at d with zero intervening writes (and so no label): d when r_min is rdx and no branch lies
/// between d and the `cmp`, t for another r_min, nil otherwise.
pub fn xa_be_x64_leaf_guard_min(code: Val, j: Val) -> Val {
    let b = al_vec_ref(code, j);
    let c = (if (j > 0) { al_vec_ref(code, al_wrap((j - 1))) } else { None });
    if ((head(b) == 5) &&
        (nth(1, b) == "ne") &&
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
            if pairp(ex) {
                if al_truthy(&(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), 0, nth(2, tag), ex))) {
                    if al_truthy(&(xa_be_x64_leaf_bind_p(code, preds, al_wrap((i - 1)), rd, nth(3, tag), ex))) {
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

