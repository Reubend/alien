// [Alien pure view (rust) | 133 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of AArch64 register names, labels, or symbol strings.
pub type XaBeA64StrList = Vec<String>;

/// List of 64-bit integer register IDs, offsets, or immediates for AArch64 codegen.
pub type XaBeA64I64List = Vec<i64>;

/// Pair of 64-bit integers representing AArch64 offsets, bounds, or register pairs.
pub type XaBeA64I64Pair = (i64, i64);

/// Map from integer vreg or slot indices to 64-bit stack frame offsets.
pub type XaBeA64SlotMap = HashMap<i64, i64>;

/// Association list pairing physical register names with saved stack offsets.
pub type XaBeA64RegOffList = Vec<(String, i64)>;

/// List of integer register-ID pairs used for AArch64 `stp`/`ldp` pair grouping.
pub type XaBeA64RegPairList = Vec<(i64, i64)>;

/// Generic association list mapping keys of type `k` to values of type `v`.
pub type XaBeA64Alist<K, V> = Vec<(K, V)>;

/// Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
/// ([-2^60, 2^60 - 1]) so immediate constants avoid heap bigint boxing.
pub fn xa_be_a64_fixnum_fits(n: Val) -> Val {
    ((n >= -1152921504606846976) && (n <= 1152921504606846975))
}

/// Check whether a signed integer fits in signed 32-bit range ([-2^31, 2^31 - 1]).
pub fn xa_be_a64_i32_fits(n: Val) -> Val {
    ((n >= -2147483648) && (n <= 2147483647))
}

/// Round a non-negative integer up to the next multiple of `align` (used for
/// 16B stack frames, 64KiB ELF segments, and static data object alignment).
pub fn xa_be_a64_align_up(n: i64, align: i64) -> i64 {
    if ((align <= 1) || (n <= 0)) {
        if (n < 0) {
            0
        } else {
            n
        }
    } else {
        let rem = al_mod(n, align);
        if (rem == 0) {
            n
        } else {
            (n + (align - rem))
        }
    }
}

/// Return the larger of two fixnums; used to compute peak frame staging slots.
pub fn xa_be_a64_max2(a: i64, b: i64) -> i64 {
    if (a >= b) {
        a
    } else {
        b
    }
}

/// Fast O(1) AIR opcode symbol extractor avoiding string allocation when already a symbol.
pub fn xa_be_a64_op_sym(op: Val) -> Val {
    if symbolp(op) {
        op
    } else if stringp(op) {
        string_to_symbol(op)
    } else {
        string_to_symbol(op.to_string())
    }
}

/// Fast AIR opcode string extractor using zero-alloc `symbol-to-string` when already a symbol.
pub fn xa_be_a64_op_str(op: Val) -> Val {
    if stringp(op) {
        op
    } else if symbolp(op) {
        symbol_to_string(op)
    } else {
        op.to_string()
    }
}

/// Structural list membership predicate used for forbidden-register filtering and selftests.
pub fn xa_be_a64_in_list_p<A>(x: A, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_be_a64_in_list_p(x, tail(xs))
    }
}

/// Tail-recursive helper concatenating diagnostic entries with "; " separators.
pub fn xa_be_a64_join_errs_loop(errs: Val, acc: Val) -> Val {
    if errs.is_none() {
        acc
    } else if pairp(errs) {
        let s = (if stringp(head(errs)) { head(errs) } else { format_sexp(head(errs)) });
        xa_be_a64_join_errs_loop(tail(errs), (if (acc == "") { s } else { xa_cat3(acc, "; ", s) }))
    } else {
        if stringp(errs) {
            errs
        } else {
            format_sexp(errs)
        }
    }
}

/// Format a list of verifier or IR-checker error values into a single message string.
pub fn xa_be_a64_join_errs(errs: Val) -> Val {
    xa_be_a64_join_errs_loop(errs, "")
}

/// Decode an ASCII hex character ('0'-'9', 'a'-'f', 'A'-'F') to 0..15, or -1.
pub fn xa_be_a64_hex_digit(cc: i64) -> i64 {
    if ((cc >= 48) && (cc <= 57)) {
        al_wrap((cc - 48))
    } else if ((cc >= 97) && (cc <= 102)) {
        al_wrap((10 + al_wrap((cc - 97))))
    } else if ((cc >= 65) && (cc <= 70)) {
        al_wrap((10 + al_wrap((cc - 65))))
    } else {
        -1
    }
}

/// Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
pub fn xa_be_a64_parse_hex_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let d = xa_be_a64_hex_digit(al_at(s, i));
        if (d < 0) {
            acc
        } else {
            xa_be_a64_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))
        }
    }
}

/// Reinterpret an unsigned 64-bit value above INT64_MAX as a signed two's-complement i64.
pub fn xa_be_a64_u64_to_i64(u: Val) -> Val {
    if (u > 9223372036854775807) {
        (u - 18446744073709551616i128)
    } else {
        u
    }
}

/// Parse a "0x..." float bit-pattern literal into a signed 64-bit integer.
pub fn xa_be_a64_parse_hex_i64(s: Val) -> Val {
    xa_be_a64_u64_to_i64(xa_be_a64_parse_hex_loop(s, 2, s.len(), 0))
}

/// Map symbolic IEEE-754 special literals (+inf, -inf, nan) to their signed 64-bit encodings.
pub fn xa_be_a64_float_special_bits(s: Val) -> Val {
    let low = string_downcase(s);
    if ((low == "inf") || (low == "+inf")) {
        9218868437227405312
    } else if (low == "-inf") {
        -4503599627370496
    } else if (low == "nan") {
        9221120237041090560
    } else {
        None
    }
}

/// Push vector elements in reverse index order onto the quote-normalizer work stack.
pub fn xa_be_a64_norm_qval_push_vec(v: Val, i: Val, n: Val, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xa_be_a64_norm_qval_push_vec(v, al_wrap((i - 1)), n, cons(vec![sym("eval"), al_vec_ref(v, i)], stk))
    }
}

/// Convert a compile-time map literal into an association list for quote initialization.
pub fn xa_be_a64_norm_qval_map_alist<Tk, Tv>(ks: Vec<Tk>, m: HashMap<Tk, Tv>, acc: XaBeA64Alist<Tk, Tv>) -> XaBeA64Alist<Tk, Tv> {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xa_be_a64_norm_qval_map_alist(tail(ks), m, cons(cons(k, m.get(k)), acc))
    }
}

/// Iterative stack machine rewriting nested vectors and maps in quoted AIR data
/// into tagged __xa_vec_lit / __xa_map_lit lists for module quote interning.
pub fn xa_be_a64_norm_qval_loop(stk: Val, valstk: Val) -> Val {
    if stk.is_none() {
        if pairp(valstk) {
            head(valstk)
        } else {
            None
        }
    } else {
        let cmd = head(stk);
        let rem = tail(stk);
        let tag = head(cmd);
        if al_eq(tag, sym("eval")) {
            let x = nth(1, cmd);
            if mapp(x) {
                let alist = xa_be_a64_norm_qval_map_alist(map_keys(x), x, None);
                xa_be_a64_norm_qval_loop(cons(vec![sym("eval"), alist], cons(vec![sym("mkmap")], rem)), valstk)
            } else if vecp(x) {
                let n = x.len();
                xa_be_a64_norm_qval_loop(xa_be_a64_norm_qval_push_vec(x, al_wrap((n - 1)), n, cons(vec![sym("mkvec"), n], rem)), valstk)
            } else if pairp(x) {
                xa_be_a64_norm_qval_loop(cons(vec![sym("eval"), head(x)], cons(vec![sym("eval"), tail(x)], cons(vec![sym("mkcons")], rem))), valstk)
            } else {
                xa_be_a64_norm_qval_loop(rem, cons(x, valstk))
            }
        } else if al_eq(tag, sym("mkcons")) {
            let d = head(valstk);
            let a = head(tail(valstk));
            xa_be_a64_norm_qval_loop(rem, cons(cons(a, d), tail(tail(valstk))))
        } else if al_eq(tag, sym("mkmap")) {
            xa_be_a64_norm_qval_loop(rem, cons(cons(sym("__xa_map_lit"), head(valstk)), tail(valstk)))
        } else if al_eq(tag, sym("mkvec")) {
            xa_be_a64_norm_qval_take(nth(1, cmd), rem, valstk, None)
        } else {
            xa_be_a64_norm_qval_loop(rem, valstk)
        }
    }
}

/// Pop k normalized elements from the value stack and wrap them in a __xa_vec_lit list.
pub fn xa_be_a64_norm_qval_take(k: Val, rem: Val, valstk: Val, acc: Val) -> Val {
    if (k <= 0) {
        xa_be_a64_norm_qval_loop(rem, cons(cons(sym("__xa_vec_lit"), acc), valstk))
    } else {
        xa_be_a64_norm_qval_take(al_wrap((k - 1)), rem, tail(valstk), cons(head(valstk), acc))
    }
}

/// Normalize a quoted constant datum so xa-cmod-add-quote and init-qval can serialize it.
pub fn xa_be_a64_norm_qval(x: Val) -> Val {
    xa_be_a64_norm_qval_loop(vec![vec![sym("eval"), x]], None)
}

/// Resolve an AIR function name to its AArch64 code label, defaulting to "xfn_<name>".
pub fn xa_be_a64_fn_lbl(fname: Val, fn_lbl_map: Val) -> Val {
    let h = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
    if h.is_none() {
        concat("xfn_", fname)
    } else {
        nth(0, h)
    }
}

/// Resolve a function or __xa_b_ builtin name to its static closure label, keeping
/// builtin closures protected from user function-map overrides.
pub fn xa_be_a64_clo_lbl(fname: Val, fn_lbl_map: Val) -> Val {
    if ((fname.len() >= 7) &&
        ((&fname[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")) {
        let bi = xa_builtin_info((&fname[7..fname.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if (!bi.is_none()) {
            nth(2, bi)
        } else {
            None
        }
    } else {
        let h = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
        if (!h.is_none()) {
            nth(1, h)
        } else {
            let bi = xa_builtin_info(fname);
            if (!bi.is_none()) {
                nth(2, bi)
            } else {
                concat("xclo_", fname)
            }
        }
    }
}

/// Look up a compiled function's declared fixed arity in the label map, or -1.
pub fn xa_be_a64_fn_arity(fname: Val, fn_lbl_map: Val) -> Val {
    let h = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
    if h.is_none() {
        -1
    } else {
        nth(2, h)
    }
}

/// Tail-recursively copy elements of a vector into a list.
pub fn xa_be_a64_vec_to_list_loop<A>(v: Vec<A>, i: i64, n: i64, acc: Vec<A>) -> Vec<A> {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_be_a64_vec_to_list_loop(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Convert a vector datum into a list (passing lists through unchanged) for data emission.
pub fn xa_be_a64_vec_to_list(v: Val) -> Val {
    if vecp(v) {
        xa_be_a64_vec_to_list_loop(v, 0, v.len(), None)
    } else {
        v
    }
}

/// Map AArch64 (and x86-alias) condition code strings or 4-bit integers to ARMv8 cond nibble 0..15.
pub fn xa_be_a64_cc_code(cc: Val) -> Val {
    if ((cc == "eq") || (cc == "e")) {
        0
    } else if (cc == "ne") {
        1
    } else if ((cc == "cs") || (cc == "hs") || (cc == "ae")) {
        2
    } else if ((cc == "cc") || (cc == "lo") || (cc == "b")) {
        3
    } else if ((cc == "mi") || (cc == "s")) {
        4
    } else if ((cc == "pl") || (cc == "ns")) {
        5
    } else if ((cc == "vs") || (cc == "o")) {
        6
    } else if ((cc == "vc") || (cc == "no")) {
        7
    } else if ((cc == "hi") || (cc == "a")) {
        8
    } else if ((cc == "ls") || (cc == "be")) {
        9
    } else if (cc == "ge") {
        10
    } else if ((cc == "lt") || (cc == "l")) {
        11
    } else if ((cc == "gt") || (cc == "g")) {
        12
    } else if (cc == "le") {
        13
    } else if (cc == "al") {
        14
    } else if (cc == "nv") {
        15
    } else if numberp(cc) {
        (cc & 15)
    } else {
        panic!("{}", concat("Unknown AArch64 cond: ", cc.to_string()));
    }
}

/// Return the inverted ARMv8 condition mnemonic (used for fallthrough branches and far-branch widening).
pub fn xa_be_a64_invert_cc(cc: Val) -> Val {
    match xa_be_a64_cc_code(cc) {
        0 => {
            "ne"
        }
        1 => {
            "eq"
        }
        2 => {
            "cc"
        }
        3 => {
            "cs"
        }
        4 => {
            "pl"
        }
        5 => {
            "mi"
        }
        6 => {
            "vc"
        }
        7 => {
            "vs"
        }
        8 => {
            "ls"
        }
        9 => {
            "hi"
        }
        10 => {
            "lt"
        }
        11 => {
            "ge"
        }
        12 => {
            "le"
        }
        13 => {
            "gt"
        }
        14 => {
            "nv"
        }
        15 => {
            "al"
        }
        _ => {
            "ne"
        }
    }
}

/// Raise a formatted AArch64 encoder bounds error out-of-line so hot `chk-*` validators stay small enough to inline.
// local
fn xa_be_a64_chk_err(pfx: Val, what: Val, v: Val) -> Val {
    panic!("{}", concat(pfx, concat(what, concat(": ", v.to_string()))));
}

/// Validate that a hardware register index is an integer in 0..31 before bit-packing.
pub fn xa_be_a64_chk_reg31(r: Val, what: Val) -> Val {
    if (numberp(r) && (!f64p(r)) && (r >= 0) && (r <= 31)) {
        r
    } else {
        xa_be_a64_chk_err("Invalid AArch64 register for ", what, r)
    }
}

/// Bounds-check an unsigned immediate field against [0, max] during instruction encoding.
pub fn xa_be_a64_chk_u(v: Val, max_2: Val, what: Val) -> Val {
    if (numberp(v) && (v >= 0) && (v <= max_2)) {
        v
    } else {
        xa_be_a64_chk_err("Invalid AArch64 ", what, v)
    }
}

/// Bounds-check a signed immediate field against [lo, hi] during instruction encoding.
pub fn xa_be_a64_chk_s(v: Val, lo: Val, hi: Val, what: Val) -> Val {
    if (numberp(v) && (v >= lo) && (v <= hi)) {
        v
    } else {
        xa_be_a64_chk_err("Invalid AArch64 ", what, v)
    }
}

/// Mask an encoded AArch64 instruction word to 32 unsigned bits.
pub fn xa_be_a64_u32(w: Val) -> Val {
    (w & 4294967295)
}

/// Encode a 64-bit move-wide instruction (MOVZ/MOVK/MOVN) with imm16 and 16-bit lane shift hw (0..3).
pub fn xa_be_a64_movw_word(base: Val, rd: Val, imm16: Val, hw: Val) -> Val {
    xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_u(hw, 3, "movw hw") << 21)) | (al_wrap((xa_be_a64_chk_u(imm16, 65535, "movw imm16") << 5)) | xa_be_a64_chk_reg31(rd, "movw rd")))))
}

/// Encode a standard 3-register ARMv8 data-processing/FP instruction word (rd, rn, rm).
pub fn xa_be_a64_dproc2_word(base: Val, rd: Val, rn: Val, rm: Val) -> Val {
    xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_reg31(rm, "rm") << 16)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd")))))
}

/// Encode a shifted 3-register ARMv8 ALU/logical instruction word (rd, rn, rm, shift 0..63).
pub fn xa_be_a64_dproc2_sh_word(base: Val, rd: Val, rn: Val, rm: Val, sh: Val) -> Val {
    xa_be_a64_u32((xa_be_a64_dproc2_word(base, rd, rn, rm) | al_wrap((xa_be_a64_chk_u(sh, 63, "shift") << 10))))
}

/// Encode a 4-register ARMv8 multiply-accumulate instruction word (MADD/MSUB/FMADD: rd, rn, rm, ra).
pub fn xa_be_a64_dproc3_word(base: Val, rd: Val, rn: Val, rm: Val, ra: Val) -> Val {
    xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_reg31(rm, "rm") << 16)) | (al_wrap((xa_be_a64_chk_reg31(ra, "ra") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd"))))))
}

/// Encode an ARMv8 12-bit unsigned immediate ALU/load-store word (rd, rn, imm12).
pub fn xa_be_a64_imm12_word(base: Val, rd: Val, rn: Val, imm12: Val) -> Val {
    xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_u(imm12, 4095, "imm12") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd")))))
}

/// Encode an ARMv8 logical-immediate or bitfield instruction word (N, immr, imms, rn, rd).
pub fn xa_be_a64_bitm_word(base: Val, rd: Val, rn: Val, n: Val, immr: Val, imms: Val) -> Val {
    xa_be_a64_u32((base | (al_wrap(((n & 1) << 22)) | (al_wrap((xa_be_a64_chk_u(immr, 63, "immr") << 16)) | (al_wrap((xa_be_a64_chk_u(imms, 63, "imms") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd")))))))
}

/// Encode an ARMv8 unscaled load/store (LDUR*/STUR*) with 9-bit signed byte offset [-256, 255].
pub fn xa_be_a64_ldst_unscaled_word(base: Val, rt: Val, rn: Val, simm9: Val) -> Val {
    let s = xa_be_a64_chk_s(simm9, -256, 255, "simm9");
    xa_be_a64_u32((base | (al_wrap(((s & 511) << 12)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rt, "rt")))))
}

/// Encode an ARMv8 register-offset load/store `[Xn, Xm, LSL #scale]` with S-bit scaling toggle (0 or 1, else raises).
pub fn xa_be_a64_ldst_reg_word(base: Val, rt: Val, rn: Val, rm: Val, sbit: Val) -> Val {
    xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_reg31(rm, "rm") << 16)) | (al_wrap((xa_be_a64_chk_u(sbit, 1, "ldst-reg S bit") << 12)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rt, "rt"))))))
}

/// Encode an ARMv8 unsigned scaled-offset load/store (LDR*/STR*), verifying alignment and imm12 range via bit-shifts.
pub fn xa_be_a64_ldst_scaled_word(base: Val, rt: Val, rn: Val, off: Val, scale: Val) -> Val {
    let lg = {
        match scale {
            1 => {
                0
            }
            2 => {
                1
            }
            4 => {
                2
            }
            8 => {
                3
            }
            16 => {
                4
            }
            _ => {
                -1
            }
        }
    };
    let u = xa_be_a64_chk_u(off, (if (lg >= 0) { al_wrap((4095 << (lg & 63))) } else { (4095 * scale) }), "scaled offset");
    if (lg >= 0) {
        if (!((u & al_wrap((scale - 1))) == 0)) {
            panic!("{}", concat("Unaligned scaled offset: ", off.to_string()));
        } else {
            xa_be_a64_imm12_word(base, rt, rn, (u >> (lg & 63)))
        }
    } else if (!(al_mod(u, scale) == 0)) {
        panic!("{}", concat("Unaligned scaled offset: ", off.to_string()));
    } else {
        xa_be_a64_imm12_word(base, rt, rn, al_div(u, scale))
    }
}

/// Encode an ARMv8 64-bit register-pair load/store (STP/LDP pre, post, or signed offset) with simm7.
pub fn xa_be_a64_pair_word(base: Val, rt1: Val, rt2: Val, rn: Val, simm7: Val) -> Val {
    let s = xa_be_a64_chk_s(simm7, -64, 63, "pair simm7");
    xa_be_a64_u32((base | (al_wrap(((s & 127) << 15)) | (al_wrap((xa_be_a64_chk_reg31(rt2, "rt2") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rt1, "rt1"))))))
}

/// NEON (AdvSIMD) integer arrangement bits Q<<30 | size<<22 for `b8 b16 h4 h8 s2 s4 d2`; `d2-ok` is nil for the
/// ops that reserve 64-bit lanes (MUL, MLA). Raises on any other arrangement.
pub fn xa_be_a64_v_arr_bits(arr: Val, d2_ok: Val) -> Val {
    let __xar_case_k = arr;
    if __xar_case_k == sym("b8") {
        0
    } else if __xar_case_k == sym("b16") {
        1073741824
    } else if __xar_case_k == sym("h4") {
        4194304
    } else if __xar_case_k == sym("h8") {
        1077936128
    } else if __xar_case_k == sym("s2") {
        8388608
    } else if __xar_case_k == sym("s4") {
        1082130432
    } else if __xar_case_k == sym("d2") {
        if al_truthy(&(d2_ok)) {
            1086324736
        } else {
            panic!("{}", "Invalid AArch64 NEON arrangement d2 for this op");
        }
    } else {
        panic!("{}", concat("Invalid AArch64 NEON arrangement: ", arr.to_string()));
    }
}

/// NEON floating-point arrangement bits Q<<30 | sz<<22 for `s2 s4 d2` (bit 23 belongs to the FP opcode).
pub fn xa_be_a64_v_fp_arr_bits(arr: Val) -> Val {
    let __xar_case_k = arr;
    if __xar_case_k == sym("s2") {
        0
    } else if __xar_case_k == sym("s4") {
        1073741824
    } else if __xar_case_k == sym("d2") {
        1077936128
    } else {
        panic!("{}", concat("Invalid AArch64 NEON FP arrangement: ", arr.to_string()));
    }
}

/// Element width in bits of a NEON arrangement symbol.
pub fn xa_be_a64_v_arr_ebits(arr: Val) -> Val {
    let __xar_case_k = arr;
    if __xar_case_k == sym("b8") || __xar_case_k == sym("b16") {
        8
    } else if __xar_case_k == sym("h4") || __xar_case_k == sym("h8") {
        16
    } else if __xar_case_k == sym("s2") || __xar_case_k == sym("s4") {
        32
    } else if __xar_case_k == sym("d2") {
        64
    } else {
        panic!("{}", concat("Invalid AArch64 NEON arrangement: ", arr.to_string()));
    }
}

/// NEON across-lanes (ADDV/SMINV/SMAXV) arrangement bits: as xa-be-a64-v-arr-bits minus the reserved s2 and d2.
pub fn xa_be_a64_v_across_bits(arr: Val) -> Val {
    if al_eq(arr, sym("s2")) {
        panic!("{}", "Invalid AArch64 NEON across-lanes arrangement s2");
    } else {
        xa_be_a64_v_arr_bits(arr, None)
    }
}

/// Encode a NEON shift-by-immediate (USHR/USRA): immh:immb = 2*esize - shift for a shift of 1..esize bits; only
/// the Q bit of the arrangement is used (immh carries the element size).
pub fn xa_be_a64_v_shr_word(base: Val, arr: Val, rd: Val, rn: Val, sh: Val) -> Val {
    let eb = xa_be_a64_v_arr_ebits(arr);
    let s = xa_be_a64_chk_s(sh, 1, eb, "NEON shift");
    let qbit = (xa_be_a64_v_arr_bits(arr, true) & 1073741824);
    xa_be_a64_dproc2_word(((base | qbit) | al_wrap((al_wrap((al_wrap((2 * eb)) - s)) << 16))), rd, rn, 0)
}

/// imm5 field of a NEON element copy (DUP/UMOV/SMOV): index << (log2(bytes) + 1) | 1 << log2(bytes), the index
/// ranging over one 128-bit register.
pub fn xa_be_a64_v_imm5(ebits: Val, idx: Val) -> Val {
    let lg = {
        match ebits {
            8 => {
                0
            }
            16 => {
                1
            }
            32 => {
                2
            }
            64 => {
                3
            }
            _ => {
                panic!("{}", "Invalid AArch64 NEON element width");
            }
        }
    };
    (al_wrap((xa_be_a64_chk_u(idx, al_wrap(((16 >> (lg & 63)) - 1)), "NEON lane index") << (al_wrap((lg + 1)) & 63))) | al_wrap((1 << (lg & 63))))
}

/// Encode a NEON element copy word: base | imm5<<16 | Rn<<5 | Rd (imm5 occupies the 3-register Rm field).
pub fn xa_be_a64_v_copy_word(base: Val, ebits: Val, rd: Val, rn: Val, idx: Val) -> Val {
    xa_be_a64_dproc2_word(base, rd, rn, xa_be_a64_v_imm5(ebits, idx))
}

/// Look up a label's resolved virtual address in the assembler symbol table, enforcing code-label checks.
pub fn xa_be_a64_lookup_lbl(name: Val, lbls: Val, code_p: Val) -> Val {
    let info = (if lbls.is_none() { None } else { lbls.get(name) });
    if info.is_none() {
        panic!("{}", concat("Unknown AArch64 label: ", name.to_string()));
    } else if pairp(info) {
        if (al_truthy(&(code_p)) && tail(info).is_none()) {
            panic!("{}", concat("AArch64 code label required: ", name.to_string()));
        } else {
            head(info)
        }
    } else {
        info
    }
}

/// Encode a 2-instruction `ADRP rd, page; ADD rd, rd, #pageoff` PC-relative address sequence (±4 GiB).
pub fn xa_be_a64_adrp_words_addr(rd: Val, tgt_vaddr: Val, pc_vaddr: Val) -> Val {
    let pc_page = (pc_vaddr >> 12);
    let tgt_page = (tgt_vaddr >> 12);
    let imm21 = (tgt_page - pc_page);
    let _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21");
    let immlo = (imm21 & 3);
    let immhi = ((imm21 >> 2) & 524287);
    let w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | xa_be_a64_chk_reg31(rd, "adrp rd")))));
    let __th_1 = (tgt_vaddr & 4095);
    let __th_2 = xa_be_a64_imm12_word(2432696320, rd, rd, __th_1);
    cons(w0, __th_2)
}

/// Resolve a label address and encode its 2-word ADRP+ADD sequence relative to pc-vaddr.
pub fn xa_be_a64_adrp_words(rd: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    xa_be_a64_adrp_words_addr(rd, xa_be_a64_lookup_lbl(lbl, lbls, None), pc_vaddr)
}

/// Encode a 2-word `ADRP rd, page; ADD rd, rd, #(pageoff + addend)` for an 8B-aligned label and tag addend in 0..7.
pub fn xa_be_a64_adrp_add_words_addr(rd: Val, tgt_vaddr: Val, addend: Val, pc_vaddr: Val) -> Val {
    let _a = xa_be_a64_chk_u(addend, 7, "adrp addend");
    let _al = if ((tgt_vaddr & 7) == 0) {
        true
    } else {
        panic!("{}", "Unaligned AArch64 adr-lbl-add target")
    };
    let _r = if (numberp(rd) && (!f64p(rd)) && (rd >= 0) && (rd <= 30)) {
        rd
    } else {
        panic!("{}", concat("Invalid AArch64 adr-lbl-add rd: ", rd.to_string()))
    };
    let pc_page = (pc_vaddr >> 12);
    let tgt_page = (tgt_vaddr >> 12);
    let imm21 = (tgt_page - pc_page);
    let _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21");
    let immlo = (imm21 & 3);
    let immhi = ((imm21 >> 2) & 524287);
    let w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rd))));
    let w1 = xa_be_a64_imm12_word(2432696320, rd, rd, al_wrap(((tgt_vaddr & 4095) + addend)));
    cons(w0, w1)
}

/// Resolve a label and encode its 2-word `ADRP + ADD #(pageoff + addend)` tagged-address sequence.
pub fn xa_be_a64_adrp_add_words(rd: Val, lbl: Val, addend: Val, pc_vaddr: Val, lbls: Val) -> Val {
    xa_be_a64_adrp_add_words_addr(rd, xa_be_a64_lookup_lbl(lbl, lbls, None), addend, pc_vaddr)
}

/// Encode a 2-word `ADRP rt, page; LDR rt, [rt, #pageoff]` for an 8B-aligned global label.
pub fn xa_be_a64_adrp_ldr_words_addr(rt: Val, tgt_vaddr: Val, pc_vaddr: Val) -> Val {
    let _al = (if ((tgt_vaddr & 7) == 0) { true } else { panic!("{}", "Unaligned AArch64 adr-ldr-x target") });
    let _r = if (numberp(rt) && (!f64p(rt)) && (rt >= 0) && (rt <= 30)) {
        rt
    } else {
        panic!("{}", concat("Invalid AArch64 adr-ldr-x rt: ", rt.to_string()))
    };
    let pc_page = (pc_vaddr >> 12);
    let tgt_page = (tgt_vaddr >> 12);
    let imm21 = (tgt_page - pc_page);
    let _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21");
    let immlo = (imm21 & 3);
    let immhi = ((imm21 >> 2) & 524287);
    let w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rt))));
    let w1 = xa_be_a64_ldst_scaled_word(4181721088, rt, rt, (tgt_vaddr & 4095), 8);
    cons(w0, w1)
}

/// Resolve an 8B-aligned label and encode its 2-word `ADRP + LDR` global load sequence.
pub fn xa_be_a64_adrp_ldr_words(rt: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    xa_be_a64_adrp_ldr_words_addr(rt, xa_be_a64_lookup_lbl(lbl, lbls, None), pc_vaddr)
}

/// Encode a 2-word `ADRP rd, page; STR rt, [rd, #pageoff]` for an 8B-aligned global label (`rt != rd`).
pub fn xa_be_a64_adrp_str_words_addr(rt: Val, rd: Val, tgt_vaddr: Val, pc_vaddr: Val) -> Val {
    let _al = (if ((tgt_vaddr & 7) == 0) { true } else { panic!("{}", "Unaligned AArch64 adr-str-x target") });
    let _r = if (numberp(rd) && (!f64p(rd)) && (rd >= 0) && (rd <= 30) && (!(rt == rd))) {
        rd
    } else {
        panic!("{}", concat("Invalid AArch64 adr-str-x rd: ", rd.to_string()))
    };
    let pc_page = (pc_vaddr >> 12);
    let tgt_page = (tgt_vaddr >> 12);
    let imm21 = (tgt_page - pc_page);
    let _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21");
    let immlo = (imm21 & 3);
    let immhi = ((imm21 >> 2) & 524287);
    let w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rd))));
    let w1 = xa_be_a64_ldst_scaled_word(4177526784, rt, rd, (tgt_vaddr & 4095), 8);
    cons(w0, w1)
}

/// Resolve an 8B-aligned label and encode its 2-word `ADRP + STR` global store sequence.
pub fn xa_be_a64_adrp_str_words(rt: Val, rd: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    xa_be_a64_adrp_str_words_addr(rt, rd, xa_be_a64_lookup_lbl(lbl, lbls, None), pc_vaddr)
}

/// Encode an unconditional PC-relative branch (`B`/`BL`) from a 4-byte-aligned ±128 MiB byte delta.
pub fn xa_be_a64_branch_delta_word(base: Val, delta: Val, lbl: Val) -> Val {
    if ((delta >= -134217728) && (delta < 134217728) && ((delta & 3) == 0)) {
        xa_be_a64_u32((base | ((delta >> 2) & 67108863)))
    } else {
        panic!("{}", concat("AArch64 branch target out of ±128MiB range: ", lbl.to_string()));
    }
}

/// Resolve a code label and encode a PC-relative `B` or `BL` instruction word.
pub fn xa_be_a64_branch_word(base: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
    xa_be_a64_branch_delta_word(base, (tgt - pc_vaddr), lbl)
}

/// Encode `B.<cond> label` within ARMv8's ±1 MiB signed imm19 branch range.
pub fn xa_be_a64_bcond_word(cc: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
    let delta = (tgt - pc_vaddr);
    let code = xa_be_a64_cc_code(cc);
    if ((delta >= -1048576) && (delta < 1048576) && ((delta & 3) == 0)) {
        xa_be_a64_u32((1409286144 | (al_wrap((((delta >> 2) & 524287) << 5)) | code)))
    } else {
        panic!("{}", concat("AArch64 b.cond target out of ±1MiB range: ", lbl.to_string()));
    }
}

/// Encode a widened 8-byte conditional branch (`B.!cond +8; B label`, or `B label; NOP` for AL/NV)
/// to reach targets beyond ±1 MiB up to ±128 MiB.
pub fn xa_be_a64_bcond_far_words(cc: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let c = xa_be_a64_cc_code(cc);
    if (c >= 14) {
        cons(xa_be_a64_branch_word(335544320, lbl, pc_vaddr, lbls), 3573751839)
    } else {
        let inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc));
        let w0 = xa_be_a64_u32((1409286144 | (al_wrap((2 << 5)) | inv)));
        let w1 = xa_be_a64_branch_word(335544320, lbl, (pc_vaddr + 4), lbls);
        cons(w0, w1)
    }
}

/// Encode `CBZ`/`CBNZ Xt, label` within ARMv8's ±1 MiB signed imm19 range.
pub fn xa_be_a64_cbz_word(is_nz: Val, rt: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
    let delta = (tgt - pc_vaddr);
    let base = (if al_truthy(&(is_nz)) { 3036676096 } else { 3019898880 });
    let r = xa_be_a64_chk_reg31(rt, "cbz rt");
    if ((delta >= -1048576) && (delta < 1048576) && ((delta & 3) == 0)) {
        xa_be_a64_u32((base | (al_wrap((((delta >> 2) & 524287) << 5)) | r)))
    } else {
        panic!("{}", concat("AArch64 cbz/cbnz target out of ±1MiB range: ", lbl.to_string()));
    }
}

/// Encode a widened 8-byte `CB(N)Z Xt, +8; B label` branch for targets beyond ±1 MiB.
pub fn xa_be_a64_cbz_far_words(is_nz: Val, rt: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let inv_base = (if al_truthy(&(is_nz)) { 3019898880 } else { 3036676096 });
    let r = xa_be_a64_chk_reg31(rt, "cbz rt");
    let w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)));
    let w1 = xa_be_a64_branch_word(335544320, lbl, (pc_vaddr + 4), lbls);
    cons(w0, w1)
}

/// Encode `TBZ`/`TBNZ Xt, #bit, label` within ARMv8's ±32 KiB signed imm14 range.
pub fn xa_be_a64_tbz_word(is_nz: Val, rt: Val, bit: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let tgt = xa_be_a64_lookup_lbl(lbl, lbls, true);
    let delta = (tgt - pc_vaddr);
    let base = (if al_truthy(&(is_nz)) { 922746880 } else { 905969664 });
    let b = xa_be_a64_chk_u(bit, 63, "tbz bit");
    let b5 = (b >> 5);
    let b40 = (b & 31);
    let r = xa_be_a64_chk_reg31(rt, "tbz rt");
    if ((delta >= -32768) && (delta < 32768) && ((delta & 3) == 0)) {
        xa_be_a64_u32((base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((((delta >> 2) & 16383) << 5)) | r)))))
    } else {
        panic!("{}", concat("AArch64 tbz/tbnz target out of ±32KiB range: ", lbl.to_string()));
    }
}

/// Encode a widened 8-byte `TB(N)Z Xt, #bit, +8; B label` branch for targets beyond ±32 KiB.
pub fn xa_be_a64_tbz_far_words(is_nz: Val, rt: Val, bit: Val, lbl: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let inv_base = (if al_truthy(&(is_nz)) { 905969664 } else { 922746880 });
    let b = xa_be_a64_chk_u(bit, 63, "tbz bit");
    let b5 = (b >> 5);
    let b40 = (b & 31);
    let r = xa_be_a64_chk_reg31(rt, "tbz rt");
    let w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))));
    let w1 = xa_be_a64_branch_word(335544320, lbl, (pc_vaddr + 4), lbls);
    cons(w0, w1)
}

/// Assemble one symbolic AArch64 IR instruction into its 32-bit little-endian ARMv8-A machine word.
pub fn xa_be_a64_inst_word(ins: Val, pc_vaddr: Val, lbls: Val) -> Val {
    let op = head(ins);
    let args = tail(ins);
    let a1 = (if pairp(args) { head(args) } else { None });
    let r1 = (if pairp(args) { tail(args) } else { None });
    let a2 = (if pairp(r1) { head(r1) } else { None });
    let r2 = (if pairp(r1) { tail(r1) } else { None });
    let a3 = (if pairp(r2) { head(r2) } else { None });
    let r3 = (if pairp(r2) { tail(r2) } else { None });
    let a4 = (if pairp(r3) { head(r3) } else { None });
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") {
        xa_be_a64_movw_word(3531603968, a1, a2, a3)
    } else if __xar_case_k == sym("movk") {
        xa_be_a64_movw_word(4068474880, a1, a2, a3)
    } else if __xar_case_k == sym("movn") {
        xa_be_a64_movw_word(2457862144, a1, a2, a3)
    } else if __xar_case_k == sym("mov-rr") {
        if ((a1 == 31) || (a2 == 31)) {
            xa_be_a64_imm12_word(2432696320, a1, a2, 0)
        } else {
            xa_be_a64_dproc2_word(2852126720, a1, 31, a2)
        }
    } else if __xar_case_k == sym("add-r") {
        xa_be_a64_dproc2_word(2332033024, a1, a2, a3)
    } else if __xar_case_k == sym("adds-r") {
        xa_be_a64_dproc2_word(2868903936, a1, a2, a3)
    } else if __xar_case_k == sym("sub-r") {
        xa_be_a64_dproc2_word(3405774848, a1, a2, a3)
    } else if __xar_case_k == sym("subs-r") {
        xa_be_a64_dproc2_word(3942645760, a1, a2, a3)
    } else if __xar_case_k == sym("add-r-lsl") {
        xa_be_a64_dproc2_sh_word(2332033024, a1, a2, a3, a4)
    } else if __xar_case_k == sym("add-r-lsr") {
        xa_be_a64_dproc2_sh_word(2336227328, a1, a2, a3, a4)
    } else if __xar_case_k == sym("add-r-asr") {
        xa_be_a64_dproc2_sh_word(2340421632, a1, a2, a3, a4)
    } else if __xar_case_k == sym("sub-r-lsl") {
        xa_be_a64_dproc2_sh_word(3405774848, a1, a2, a3, a4)
    } else if __xar_case_k == sym("sub-r-lsr") {
        xa_be_a64_dproc2_sh_word(3409969152, a1, a2, a3, a4)
    } else if __xar_case_k == sym("sub-r-asr") {
        xa_be_a64_dproc2_sh_word(3414163456, a1, a2, a3, a4)
    } else if __xar_case_k == sym("and-r-lsl") {
        xa_be_a64_dproc2_sh_word(2315255808, a1, a2, a3, a4)
    } else if __xar_case_k == sym("and-r-lsr") {
        xa_be_a64_dproc2_sh_word(2319450112, a1, a2, a3, a4)
    } else if __xar_case_k == sym("and-r-asr") {
        xa_be_a64_dproc2_sh_word(2323644416, a1, a2, a3, a4)
    } else if __xar_case_k == sym("orr-r-lsl") {
        xa_be_a64_dproc2_sh_word(2852126720, a1, a2, a3, a4)
    } else if __xar_case_k == sym("orr-r-lsr") {
        xa_be_a64_dproc2_sh_word(2856321024, a1, a2, a3, a4)
    } else if __xar_case_k == sym("orr-r-asr") {
        xa_be_a64_dproc2_sh_word(2860515328, a1, a2, a3, a4)
    } else if __xar_case_k == sym("eor-r-lsl") {
        xa_be_a64_dproc2_sh_word(3388997632, a1, a2, a3, a4)
    } else if __xar_case_k == sym("eor-r-lsr") {
        xa_be_a64_dproc2_sh_word(3393191936, a1, a2, a3, a4)
    } else if __xar_case_k == sym("eor-r-asr") {
        xa_be_a64_dproc2_sh_word(3397386240, a1, a2, a3, a4)
    } else if __xar_case_k == sym("add-ext") {
        xa_be_a64_dproc2_word(2334154752, a1, a2, a3)
    } else if __xar_case_k == sym("sub-ext") {
        xa_be_a64_dproc2_word(3407896576, a1, a2, a3)
    } else if __xar_case_k == sym("cmp-sp") {
        xa_be_a64_dproc2_word(3944767488, 31, a1, a2)
    } else if __xar_case_k == sym("add-i") {
        xa_be_a64_imm12_word(2432696320, a1, a2, a3)
    } else if __xar_case_k == sym("add-i12") {
        xa_be_a64_imm12_word(2436890624, a1, a2, a3)
    } else if __xar_case_k == sym("sub-i") {
        xa_be_a64_imm12_word(3506438144, a1, a2, a3)
    } else if __xar_case_k == sym("sub-i12") {
        xa_be_a64_imm12_word(3510632448, a1, a2, a3)
    } else if __xar_case_k == sym("adds-i") {
        xa_be_a64_imm12_word(2969567232, a1, a2, a3)
    } else if __xar_case_k == sym("adds-i12") {
        xa_be_a64_imm12_word(2973761536, a1, a2, a3)
    } else if __xar_case_k == sym("subs-i") {
        xa_be_a64_imm12_word(4043309056, a1, a2, a3)
    } else if __xar_case_k == sym("subs-i12") {
        xa_be_a64_imm12_word(4047503360, a1, a2, a3)
    } else if __xar_case_k == sym("cmp-r") {
        xa_be_a64_dproc2_word(3942645760, 31, a1, a2)
    } else if __xar_case_k == sym("cmp-r-lsl") {
        xa_be_a64_dproc2_sh_word(3942645760, 31, a1, a2, a3)
    } else if __xar_case_k == sym("cmp-r-lsr") {
        xa_be_a64_dproc2_sh_word(3946840064, 31, a1, a2, a3)
    } else if __xar_case_k == sym("cmp-r-asr") {
        xa_be_a64_dproc2_sh_word(3951034368, 31, a1, a2, a3)
    } else if __xar_case_k == sym("cmp-i") {
        xa_be_a64_imm12_word(4043309056, 31, a1, a2)
    } else if __xar_case_k == sym("ccmp-i") {
        let rn = xa_be_a64_chk_reg31(a1, "ccmp rn");
        let imm5 = xa_be_a64_chk_u(a2, 31, "ccmp imm5");
        let nzcv = xa_be_a64_chk_u(a3, 15, "ccmp nzcv");
        let cc = xa_be_a64_cc_code(a4);
        xa_be_a64_u32((4198500352 | (al_wrap((imm5 << 16)) | (al_wrap((cc << 12)) | (al_wrap((rn << 5)) | nzcv)))))
    } else if __xar_case_k == sym("cmp-i12") {
        xa_be_a64_imm12_word(4047503360, 31, a1, a2)
    } else if __xar_case_k == sym("cmn-i") {
        xa_be_a64_imm12_word(2969567232, 31, a1, a2)
    } else if __xar_case_k == sym("cmn-i12") {
        xa_be_a64_imm12_word(2973761536, 31, a1, a2)
    } else if __xar_case_k == sym("cmp-r-asr63") {
        xa_be_a64_dproc2_word(3951098880, 31, a1, a2)
    } else if __xar_case_k == sym("and-r") {
        xa_be_a64_dproc2_word(2315255808, a1, a2, a3)
    } else if __xar_case_k == sym("bic-r") {
        xa_be_a64_dproc2_word(2317352960, a1, a2, a3)
    } else if __xar_case_k == sym("orr-r") {
        xa_be_a64_dproc2_word(2852126720, a1, a2, a3)
    } else if __xar_case_k == sym("eor-r") {
        xa_be_a64_dproc2_word(3388997632, a1, a2, a3)
    } else if __xar_case_k == sym("orn-r") {
        xa_be_a64_dproc2_word(2854223872, a1, a2, a3)
    } else if __xar_case_k == sym("mvn-r") {
        xa_be_a64_dproc2_word(2854223872, a1, 31, a2)
    } else if __xar_case_k == sym("tst-r") {
        xa_be_a64_dproc2_word(3925868544, 31, a1, a2)
    } else if __xar_case_k == sym("tst-r-lsl") {
        xa_be_a64_dproc2_sh_word(3925868544, 31, a1, a2, a3)
    } else if __xar_case_k == sym("tst-r-lsr") {
        xa_be_a64_dproc2_sh_word(3930062848, 31, a1, a2, a3)
    } else if __xar_case_k == sym("tst-r-asr") {
        xa_be_a64_dproc2_sh_word(3934257152, 31, a1, a2, a3)
    } else if __xar_case_k == sym("neg-r") {
        xa_be_a64_dproc2_word(3405774848, a1, 31, a2)
    } else if __xar_case_k == sym("and-bm") {
        xa_be_a64_bitm_word(2449473536, a1, a2, 1, a3, a4)
    } else if __xar_case_k == sym("orr-bm") {
        xa_be_a64_bitm_word(2986344448, a1, a2, 1, a3, a4)
    } else if __xar_case_k == sym("eor-bm") {
        xa_be_a64_bitm_word(3523215360, a1, a2, 1, a3, a4)
    } else if __xar_case_k == sym("tst-bm") {
        xa_be_a64_bitm_word(4060086272, 31, a1, 1, a2, a3)
    } else if __xar_case_k == sym("and-bm0") {
        xa_be_a64_bitm_word(2449473536, a1, a2, 0, a3, a4)
    } else if __xar_case_k == sym("orr-bm0") {
        xa_be_a64_bitm_word(2986344448, a1, a2, 0, a3, a4)
    } else if __xar_case_k == sym("eor-bm0") {
        xa_be_a64_bitm_word(3523215360, a1, a2, 0, a3, a4)
    } else if __xar_case_k == sym("tst-bm0") {
        xa_be_a64_bitm_word(4060086272, 31, a1, 0, a2, a3)
    } else if __xar_case_k == sym("mul") {
        xa_be_a64_dproc2_word(2600500224, a1, a2, a3)
    } else if __xar_case_k == sym("madd") {
        xa_be_a64_dproc3_word(2600468480, a1, a2, a3, a4)
    } else if __xar_case_k == sym("msub") {
        xa_be_a64_dproc3_word(2600501248, a1, a2, a3, a4)
    } else if __xar_case_k == sym("smulh") {
        xa_be_a64_dproc2_word(2604694528, a1, a2, a3)
    } else if __xar_case_k == sym("umulh") {
        xa_be_a64_dproc2_word(2613083136, a1, a2, a3)
    } else if __xar_case_k == sym("sdiv") {
        xa_be_a64_dproc2_word(2596277248, a1, a2, a3)
    } else if __xar_case_k == sym("udiv") {
        xa_be_a64_dproc2_word(2596276224, a1, a2, a3)
    } else if __xar_case_k == sym("udiv32") {
        xa_be_a64_dproc2_word(448792576, a1, a2, a3)
    } else if __xar_case_k == sym("lslv") {
        xa_be_a64_dproc2_word(2596282368, a1, a2, a3)
    } else if __xar_case_k == sym("lsrv") {
        xa_be_a64_dproc2_word(2596283392, a1, a2, a3)
    } else if __xar_case_k == sym("asrv") {
        xa_be_a64_dproc2_word(2596284416, a1, a2, a3)
    } else if __xar_case_k == sym("rorv") {
        xa_be_a64_dproc2_word(2596285440, a1, a2, a3)
    } else if __xar_case_k == sym("rorv32") {
        xa_be_a64_dproc2_word(448801792, a1, a2, a3)
    } else if __xar_case_k == sym("ror-i32") {
        let sh = xa_be_a64_chk_u(a3, 31, "ror-i32");
        xa_be_a64_u32((327155712 | (al_wrap((xa_be_a64_chk_reg31(a2, "rn") << 16)) | (al_wrap((sh << 10)) | (al_wrap((a2 << 5)) | xa_be_a64_chk_reg31(a1, "rd"))))))
    } else if __xar_case_k == sym("ror-i64") {
        let sh = xa_be_a64_chk_u(a3, 63, "ror-i64");
        xa_be_a64_u32((2478833664 | (al_wrap((xa_be_a64_chk_reg31(a2, "rn") << 16)) | (al_wrap((sh << 10)) | (al_wrap((a2 << 5)) | xa_be_a64_chk_reg31(a1, "rd"))))))
    } else if __xar_case_k == sym("ubfm") {
        xa_be_a64_bitm_word(3544186880, a1, a2, 1, a3, a4)
    } else if __xar_case_k == sym("sbfm") {
        xa_be_a64_bitm_word(2470445056, a1, a2, 1, a3, a4)
    } else if __xar_case_k == sym("clz") {
        xa_be_a64_dproc2_word(3670020096, a1, a2, 0)
    } else if __xar_case_k == sym("rbit") {
        xa_be_a64_dproc2_word(3670016000, a1, a2, 0)
    } else if __xar_case_k == sym("rev") {
        xa_be_a64_dproc2_word(3670019072, a1, a2, 0)
    } else if __xar_case_k == sym("rev32") {
        xa_be_a64_dproc2_word(1522534400, a1, a2, 0)
    } else if __xar_case_k == sym("csel") {
        xa_be_a64_u32((xa_be_a64_dproc2_word(2592079872, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    } else if __xar_case_k == sym("csinc") {
        xa_be_a64_u32((xa_be_a64_dproc2_word(2592080896, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    } else if __xar_case_k == sym("csinv") {
        xa_be_a64_u32((xa_be_a64_dproc2_word(3665821696, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    } else if __xar_case_k == sym("csneg") {
        xa_be_a64_u32((xa_be_a64_dproc2_word(3665822720, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    } else if __xar_case_k == sym("cset") {
        let inv = (xa_be_a64_cc_code(a2) ^ 1);
        xa_be_a64_u32((xa_be_a64_dproc2_word(2592080896, a1, 31, 31) | al_wrap((inv << 12))))
    } else if __xar_case_k == sym("ldur-x") {
        xa_be_a64_ldst_unscaled_word(4164943872, a1, a2, a3)
    } else if __xar_case_k == sym("stur-x") {
        xa_be_a64_ldst_unscaled_word(4160749568, a1, a2, a3)
    } else if __xar_case_k == sym("ldur-w") {
        xa_be_a64_ldst_unscaled_word(3091202048, a1, a2, a3)
    } else if __xar_case_k == sym("stur-w") {
        xa_be_a64_ldst_unscaled_word(3087007744, a1, a2, a3)
    } else if __xar_case_k == sym("ldursw-x") {
        xa_be_a64_ldst_unscaled_word(3095396352, a1, a2, a3)
    } else {
        xa_be_a64_inst_word_g2(pc_vaddr, lbls, op, a1, a2, a3, a4)
    }
}

/// Encodes AArch64 system, exception, cache-maintenance, and sysreg instructions into 32-bit machine words.
// local
fn xa_be_a64_sys_word(op: Val, a1: Val, a2: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("svc") {
        xa_be_a64_u32((3556769793 | al_wrap((xa_be_a64_chk_u(a1, 65535, "svc") << 5))))
    } else if __xar_case_k == sym("hvc") {
        xa_be_a64_u32((3556769794 | al_wrap((xa_be_a64_chk_u(a1, 65535, "hvc") << 5))))
    } else if __xar_case_k == sym("smc") {
        xa_be_a64_u32((3556769795 | al_wrap((xa_be_a64_chk_u(a1, 65535, "smc") << 5))))
    } else if __xar_case_k == sym("brk") {
        xa_be_a64_u32((3558866944 | al_wrap((xa_be_a64_chk_u(a1, 65535, "brk") << 5))))
    } else if __xar_case_k == sym("dc-cvau") {
        xa_be_a64_u32((3574299424 | xa_be_a64_chk_reg31(a1, "dc-cvau")))
    } else if __xar_case_k == sym("dc-cvac") {
        xa_be_a64_u32((3574299168 | xa_be_a64_chk_reg31(a1, "dc-cvac")))
    } else if __xar_case_k == sym("dc-civac") {
        xa_be_a64_u32((3574300192 | xa_be_a64_chk_reg31(a1, "dc-civac")))
    } else if __xar_case_k == sym("dc-ivac") {
        xa_be_a64_u32((3574101536 | xa_be_a64_chk_reg31(a1, "dc-ivac")))
    } else if __xar_case_k == sym("ic-ivau") {
        xa_be_a64_u32((3574297888 | xa_be_a64_chk_reg31(a1, "ic-ivau")))
    } else if __xar_case_k == sym("mrs-ctr-el0") {
        xa_be_a64_u32((3577413664 | xa_be_a64_chk_reg31(a1, "mrs-ctr-el0")))
    } else if __xar_case_k == sym("msr-tpidr") {
        xa_be_a64_u32((3575369792 | xa_be_a64_chk_reg31(a1, "msr")))
    } else if __xar_case_k == sym("mrs-tpidr") {
        xa_be_a64_u32((3577466944 | xa_be_a64_chk_reg31(a1, "mrs")))
    } else if __xar_case_k == sym("mrs-cntvct") {
        xa_be_a64_u32((3577471040 | xa_be_a64_chk_reg31(a1, "cntvct")))
    } else if __xar_case_k == sym("mrs-sysreg") {
        xa_be_a64_u32((3576692736 | (al_wrap((xa_be_a64_chk_u(a2, 32767, "mrs-sysreg") << 5)) | xa_be_a64_chk_reg31(a1, "mrs-sysreg"))))
    } else {
        xa_be_a64_u32((3574595584 | (al_wrap((xa_be_a64_chk_u(a2, 32767, "msr-sysreg") << 5)) | xa_be_a64_chk_reg31(a1, "msr-sysreg"))))
    }
}

/// Dispatch group 2 of `xa-be-a64-inst-word` covering the `ldur-h` through `v-fmul` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-inst-word-g3`.
// local
fn xa_be_a64_inst_word_g2(pc_vaddr: Val, lbls: Val, op: Val, a1: Val, a2: Val, a3: Val, a4: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldur-h") {
        xa_be_a64_ldst_unscaled_word(2017460224, a1, a2, a3)
    } else if __xar_case_k == sym("stur-h") {
        xa_be_a64_ldst_unscaled_word(2013265920, a1, a2, a3)
    } else if __xar_case_k == sym("ldursh-x") {
        xa_be_a64_ldst_unscaled_word(2021654528, a1, a2, a3)
    } else if __xar_case_k == sym("ldur-b") {
        xa_be_a64_ldst_unscaled_word(943718400, a1, a2, a3)
    } else if __xar_case_k == sym("stur-b") {
        xa_be_a64_ldst_unscaled_word(939524096, a1, a2, a3)
    } else if __xar_case_k == sym("ldursb-x") {
        xa_be_a64_ldst_unscaled_word(947912704, a1, a2, a3)
    } else if __xar_case_k == sym("ldur-d") {
        xa_be_a64_ldst_unscaled_word(4232052736, a1, a2, a3)
    } else if __xar_case_k == sym("stur-d") {
        xa_be_a64_ldst_unscaled_word(4227858432, a1, a2, a3)
    } else if __xar_case_k == sym("ldur-s") {
        xa_be_a64_ldst_unscaled_word(3158310912, a1, a2, a3)
    } else if __xar_case_k == sym("stur-s") {
        xa_be_a64_ldst_unscaled_word(3154116608, a1, a2, a3)
    } else if __xar_case_k == sym("ldur-q") {
        xa_be_a64_ldst_unscaled_word(1019215872, a1, a2, a3)
    } else if __xar_case_k == sym("stur-q") {
        xa_be_a64_ldst_unscaled_word(1015021568, a1, a2, a3)
    } else if __xar_case_k == sym("ldr-x") {
        xa_be_a64_ldst_scaled_word(4181721088, a1, a2, a3, 8)
    } else if __xar_case_k == sym("str-x") {
        xa_be_a64_ldst_scaled_word(4177526784, a1, a2, a3, 8)
    } else if __xar_case_k == sym("ldr-w") {
        xa_be_a64_ldst_scaled_word(3107979264, a1, a2, a3, 4)
    } else if __xar_case_k == sym("str-w") {
        xa_be_a64_ldst_scaled_word(3103784960, a1, a2, a3, 4)
    } else if __xar_case_k == sym("ldrsw-x") {
        xa_be_a64_ldst_scaled_word(3112173568, a1, a2, a3, 4)
    } else if __xar_case_k == sym("ldr-h") {
        xa_be_a64_ldst_scaled_word(2034237440, a1, a2, a3, 2)
    } else if __xar_case_k == sym("str-h") {
        xa_be_a64_ldst_scaled_word(2030043136, a1, a2, a3, 2)
    } else if __xar_case_k == sym("ldrsh-x") {
        xa_be_a64_ldst_scaled_word(2038431744, a1, a2, a3, 2)
    } else if __xar_case_k == sym("ldr-b") {
        xa_be_a64_ldst_scaled_word(960495616, a1, a2, a3, 1)
    } else if __xar_case_k == sym("str-b") {
        xa_be_a64_ldst_scaled_word(956301312, a1, a2, a3, 1)
    } else if __xar_case_k == sym("ldrsb-x") {
        xa_be_a64_ldst_scaled_word(964689920, a1, a2, a3, 1)
    } else if __xar_case_k == sym("ldr-d") {
        xa_be_a64_ldst_scaled_word(4248829952, a1, a2, a3, 8)
    } else if __xar_case_k == sym("str-d") {
        xa_be_a64_ldst_scaled_word(4244635648, a1, a2, a3, 8)
    } else if __xar_case_k == sym("ldr-s") {
        xa_be_a64_ldst_scaled_word(3175088128, a1, a2, a3, 4)
    } else if __xar_case_k == sym("str-s") {
        xa_be_a64_ldst_scaled_word(3170893824, a1, a2, a3, 4)
    } else if __xar_case_k == sym("ldr-q") {
        xa_be_a64_ldst_scaled_word(1035993088, a1, a2, a3, 16)
    } else if __xar_case_k == sym("str-q") {
        xa_be_a64_ldst_scaled_word(1031798784, a1, a2, a3, 16)
    } else if __xar_case_k == sym("ldr-rx") {
        xa_be_a64_ldst_reg_word(4167067648, a1, a2, a3, a4)
    } else if __xar_case_k == sym("str-rx") {
        xa_be_a64_ldst_reg_word(4162873344, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldr-rw") {
        xa_be_a64_ldst_reg_word(3093325824, a1, a2, a3, a4)
    } else if __xar_case_k == sym("str-rw") {
        xa_be_a64_ldst_reg_word(3089131520, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldrsw-rx") {
        xa_be_a64_ldst_reg_word(3097520128, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldr-rh") {
        xa_be_a64_ldst_reg_word(2019584000, a1, a2, a3, a4)
    } else if __xar_case_k == sym("str-rh") {
        xa_be_a64_ldst_reg_word(2015389696, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldrsh-rx") {
        xa_be_a64_ldst_reg_word(2023778304, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldr-rb") {
        xa_be_a64_ldst_reg_word(945842176, a1, a2, a3, a4)
    } else if __xar_case_k == sym("str-rb") {
        xa_be_a64_ldst_reg_word(941647872, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldrsb-rx") {
        xa_be_a64_ldst_reg_word(950036480, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldr-rd") {
        xa_be_a64_ldst_reg_word(4234176512, a1, a2, a3, a4)
    } else if __xar_case_k == sym("str-rd") {
        xa_be_a64_ldst_reg_word(4229982208, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldr-rs") {
        xa_be_a64_ldst_reg_word(3160434688, a1, a2, a3, a4)
    } else if __xar_case_k == sym("str-rs") {
        xa_be_a64_ldst_reg_word(3156240384, a1, a2, a3, a4)
    } else if __xar_case_k == sym("stp-pre") {
        xa_be_a64_pair_word(2843738112, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldp-post") {
        xa_be_a64_pair_word(2831155200, a1, a2, a3, a4)
    } else if __xar_case_k == sym("stp-off") {
        xa_be_a64_pair_word(2835349504, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldp-off") {
        xa_be_a64_pair_word(2839543808, a1, a2, a3, a4)
    } else if __xar_case_k == sym("stp-d-off") {
        xa_be_a64_pair_word(1828716544, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldp-d-off") {
        xa_be_a64_pair_word(1832910848, a1, a2, a3, a4)
    } else if __xar_case_k == sym("stp-q-off") {
        xa_be_a64_pair_word(2902458368, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldp-q-off") {
        xa_be_a64_pair_word(2906652672, a1, a2, a3, a4)
    } else if __xar_case_k == sym("ldar-x") {
        xa_be_a64_dproc2_word(3370122240, a1, a2, 0)
    } else if __xar_case_k == sym("stlr-x") {
        xa_be_a64_dproc2_word(3365927936, a1, a2, 0)
    } else if __xar_case_k == sym("ldaxr-x") {
        xa_be_a64_dproc2_word(3361733632, a1, a2, 0)
    } else if __xar_case_k == sym("stlxr-x") {
        xa_be_a64_dproc2_word(3355507712, a2, a3, a1)
    } else if __xar_case_k == sym("ldar-w") {
        xa_be_a64_dproc2_word(2296380416, a1, a2, 0)
    } else if __xar_case_k == sym("stlr-w") {
        xa_be_a64_dproc2_word(2292186112, a1, a2, 0)
    } else if __xar_case_k == sym("ldaxr-w") {
        xa_be_a64_dproc2_word(2287991808, a1, a2, 0)
    } else if __xar_case_k == sym("stlxr-w") {
        xa_be_a64_dproc2_word(2281765888, a2, a3, a1)
    } else if __xar_case_k == sym("ldar-h") {
        xa_be_a64_dproc2_word(1222638592, a1, a2, 0)
    } else if __xar_case_k == sym("stlr-h") {
        xa_be_a64_dproc2_word(1218444288, a1, a2, 0)
    } else if __xar_case_k == sym("ldaxr-h") {
        xa_be_a64_dproc2_word(1214249984, a1, a2, 0)
    } else if __xar_case_k == sym("stlxr-h") {
        xa_be_a64_dproc2_word(1208024064, a2, a3, a1)
    } else if __xar_case_k == sym("ldar-b") {
        xa_be_a64_dproc2_word(148896768, a1, a2, 0)
    } else if __xar_case_k == sym("stlr-b") {
        xa_be_a64_dproc2_word(144702464, a1, a2, 0)
    } else if __xar_case_k == sym("ldaxr-b") {
        xa_be_a64_dproc2_word(140508160, a1, a2, 0)
    } else if __xar_case_k == sym("stlxr-b") {
        xa_be_a64_dproc2_word(134282240, a2, a3, a1)
    } else if __xar_case_k == sym("dmb-oshld") {
        3573756351
    } else if __xar_case_k == sym("dmb-osh") {
        3573756863
    } else if __xar_case_k == sym("dmb-ishld") {
        3573758399
    } else if __xar_case_k == sym("dmb-ish") {
        3573758911
    } else if __xar_case_k == sym("dsb-ish") {
        3573758879
    } else if __xar_case_k == sym("dsb-ishst") {
        3573758623
    } else if __xar_case_k == sym("dsb-sy") {
        3573759903
    } else if __xar_case_k == sym("isb") {
        3573759967
    } else if __xar_case_k == sym("wfi") {
        3573751935
    } else if __xar_case_k == sym("yield") {
        3573751871
    } else if __xar_case_k == sym("clrex") {
        3573759839
    } else if __xar_case_k == sym("b") {
        xa_be_a64_branch_word(335544320, a1, pc_vaddr, lbls)
    } else if __xar_case_k == sym("bl") {
        xa_be_a64_branch_word(2483027968, a1, pc_vaddr, lbls)
    } else if __xar_case_k == sym("bcond") {
        xa_be_a64_bcond_word(a1, a2, pc_vaddr, lbls)
    } else if __xar_case_k == sym("cbz") {
        xa_be_a64_cbz_word(None, a1, a2, pc_vaddr, lbls)
    } else if __xar_case_k == sym("cbnz") {
        xa_be_a64_cbz_word(true, a1, a2, pc_vaddr, lbls)
    } else if __xar_case_k == sym("tbz") {
        xa_be_a64_tbz_word(None, a1, a2, a3, pc_vaddr, lbls)
    } else if __xar_case_k == sym("tbnz") {
        xa_be_a64_tbz_word(true, a1, a2, a3, pc_vaddr, lbls)
    } else if __xar_case_k == sym("br") {
        xa_be_a64_dproc2_word(3592355840, 0, a1, 0)
    } else if __xar_case_k == sym("blr") {
        xa_be_a64_dproc2_word(3594452992, 0, a1, 0)
    } else if __xar_case_k == sym("ret") {
        3596551104
    } else if __xar_case_k == sym("svc") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") || __xar_case_k == sym("brk") || __xar_case_k == sym("dc-cvau") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("mrs-ctr-el0") || __xar_case_k == sym("msr-tpidr") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("msr-sysreg") {
        xa_be_a64_sys_word(op, a1, a2)
    } else if __xar_case_k == sym("nop") {
        3573751839
    } else if __xar_case_k == sym("fadd-d") {
        xa_be_a64_dproc2_word(509618176, a1, a2, a3)
    } else if __xar_case_k == sym("fsub-d") {
        xa_be_a64_dproc2_word(509622272, a1, a2, a3)
    } else if __xar_case_k == sym("fmul-d") {
        xa_be_a64_dproc2_word(509609984, a1, a2, a3)
    } else if __xar_case_k == sym("fdiv-d") {
        xa_be_a64_dproc2_word(509614080, a1, a2, a3)
    } else if __xar_case_k == sym("fsqrt-d") {
        xa_be_a64_dproc2_word(509722624, a1, a2, 0)
    } else if __xar_case_k == sym("frintm-d") {
        xa_be_a64_dproc2_word(509952000, a1, a2, 0)
    } else if __xar_case_k == sym("frintp-d") {
        xa_be_a64_dproc2_word(509919232, a1, a2, 0)
    } else if __xar_case_k == sym("frintz-d") {
        xa_be_a64_dproc2_word(509984768, a1, a2, 0)
    } else if __xar_case_k == sym("fmadd-d") {
        xa_be_a64_dproc3_word(524288000, a1, a2, a3, a4)
    } else if __xar_case_k == sym("fcmp-d") {
        xa_be_a64_dproc2_word(509616128, 0, a1, a2)
    } else if __xar_case_k == sym("fcsel-d") {
        xa_be_a64_u32((xa_be_a64_dproc2_word(509611008, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    } else if __xar_case_k == sym("fmov-dd") {
        xa_be_a64_dproc2_word(509624320, a1, a2, 0)
    } else if __xar_case_k == sym("fmov-dx") {
        xa_be_a64_dproc2_word(2657550336, a1, a2, 0)
    } else if __xar_case_k == sym("fmov-xd") {
        xa_be_a64_dproc2_word(2657484800, a1, a2, 0)
    } else if __xar_case_k == sym("scvtf-dx") {
        xa_be_a64_dproc2_word(2657222656, a1, a2, 0)
    } else if __xar_case_k == sym("fcvtzs-xd") {
        xa_be_a64_dproc2_word(2658664448, a1, a2, 0)
    } else if __xar_case_k == sym("fadd-s") {
        xa_be_a64_dproc2_word(505423872, a1, a2, a3)
    } else if __xar_case_k == sym("fsub-s") {
        xa_be_a64_dproc2_word(505427968, a1, a2, a3)
    } else if __xar_case_k == sym("fmul-s") {
        xa_be_a64_dproc2_word(505415680, a1, a2, a3)
    } else if __xar_case_k == sym("fdiv-s") {
        xa_be_a64_dproc2_word(505419776, a1, a2, a3)
    } else if __xar_case_k == sym("fsqrt-s") {
        xa_be_a64_dproc2_word(505528320, a1, a2, 0)
    } else if __xar_case_k == sym("fmadd-s") {
        xa_be_a64_dproc3_word(520093696, a1, a2, a3, a4)
    } else if __xar_case_k == sym("fcmp-s") {
        xa_be_a64_dproc2_word(505421824, 0, a1, a2)
    } else if __xar_case_k == sym("fmov-ss") {
        xa_be_a64_dproc2_word(505430016, a1, a2, 0)
    } else if __xar_case_k == sym("fmov-sx") {
        xa_be_a64_dproc2_word(505872384, a1, a2, 0)
    } else if __xar_case_k == sym("fmov-xs") {
        xa_be_a64_dproc2_word(505806848, a1, a2, 0)
    } else if __xar_case_k == sym("fcvt-ds") {
        xa_be_a64_dproc2_word(505593856, a1, a2, 0)
    } else if __xar_case_k == sym("fcvt-sd") {
        xa_be_a64_dproc2_word(509755392, a1, a2, 0)
    } else if __xar_case_k == sym("cnt-8b") {
        xa_be_a64_dproc2_word(237000704, a1, a2, 0)
    } else if __xar_case_k == sym("addv-8b") {
        xa_be_a64_dproc2_word(238139392, a1, a2, 0)
    } else if __xar_case_k == sym("v-add") {
        xa_be_a64_dproc2_word((237011968 | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4)
    } else if __xar_case_k == sym("v-sub") {
        xa_be_a64_dproc2_word((773882880 | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4)
    } else if __xar_case_k == sym("v-mul") {
        xa_be_a64_dproc2_word((237018112 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    } else if __xar_case_k == sym("v-mla") {
        xa_be_a64_dproc2_word((237016064 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    } else if __xar_case_k == sym("v-smin") {
        xa_be_a64_dproc2_word((237005824 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    } else if __xar_case_k == sym("v-smax") {
        xa_be_a64_dproc2_word((237003776 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    } else if __xar_case_k == sym("v-cmeq") {
        xa_be_a64_dproc2_word((773884928 | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fadd") {
        xa_be_a64_dproc2_word((237032448 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fsub") {
        xa_be_a64_dproc2_word((245421056 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fmul") {
        xa_be_a64_dproc2_word((773905408 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else {
        xa_be_a64_inst_word_g3(op, a1, a2, a3, a4)
    }
}

/// Dispatch group 3 of `xa-be-a64-inst-word` covering the `v-fmla` through `str-rq` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
fn xa_be_a64_inst_word_g3(op: Val, a1: Val, a2: Val, a3: Val, a4: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("v-fmla") {
        xa_be_a64_dproc2_word((237030400 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fmls") {
        xa_be_a64_dproc2_word((245419008 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fcmeq") {
        xa_be_a64_dproc2_word((237036544 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else if __xar_case_k == sym("v-cmgt") {
        xa_be_a64_dproc2_word((236991488 | xa_be_a64_v_arr_bits(a1, true)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fcmgt") {
        xa_be_a64_dproc2_word((782296064 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fdiv") {
        xa_be_a64_dproc2_word((773913600 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    } else if __xar_case_k == sym("v-fsqrt") {
        xa_be_a64_dproc2_word((782366720 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, 0)
    } else if __xar_case_k == sym("v-orr") {
        xa_be_a64_dproc2_word((245373952 | {
            let __xar_case_k_2 = a1;
            if __xar_case_k_2 == sym("b8") {
                0
            } else if __xar_case_k_2 == sym("b16") {
                1073741824
            } else {
                panic!("{}", "Invalid AArch64 NEON orr arrangement");
            }
        }), a2, a3, a4)
    } else if __xar_case_k == sym("v-and") {
        xa_be_a64_dproc2_word((236985344 | {
            let __xar_case_k_2 = a1;
            if __xar_case_k_2 == sym("b8") {
                0
            } else if __xar_case_k_2 == sym("b16") {
                1073741824
            } else {
                panic!("{}", "Invalid AArch64 NEON and arrangement");
            }
        }), a2, a3, a4)
    } else if __xar_case_k == sym("v-bsl") {
        xa_be_a64_dproc2_word((778050560 | {
            let __xar_case_k_2 = a1;
            if __xar_case_k_2 == sym("b8") {
                0
            } else if __xar_case_k_2 == sym("b16") {
                1073741824
            } else {
                panic!("{}", "Invalid AArch64 NEON bsl arrangement");
            }
        }), a2, a3, a4)
    } else if __xar_case_k == sym("v-eor") {
        if numberp(a1) {
            xa_be_a64_dproc2_word(1847598080, a1, a2, a3)
        } else {
            xa_be_a64_dproc2_word((773856256 | {
                let __xar_case_k_2 = a1;
                if __xar_case_k_2 == sym("b8") {
                    0
                } else if __xar_case_k_2 == sym("b16") {
                    1073741824
                } else {
                    panic!("{}", "Invalid AArch64 NEON eor arrangement");
                }
            }), a2, a3, a4)
        }
    } else if __xar_case_k == sym("v-mov") {
        xa_be_a64_dproc2_word(1319115776, a1, a2, a2)
    } else if __xar_case_k == sym("v-fcvtl") {
        xa_be_a64_dproc2_word(241268736, a1, a2, 0)
    } else if __xar_case_k == sym("v-fcvtl2") {
        xa_be_a64_dproc2_word(1315010560, a1, a2, 0)
    } else if __xar_case_k == sym("v-sxtl") {
        xa_be_a64_dproc2_word(253797376, a1, a2, 0)
    } else if __xar_case_k == sym("v-ushr") {
        xa_be_a64_v_shr_word(788530176, a1, a2, a3, a4)
    } else if __xar_case_k == sym("v-usra") {
        xa_be_a64_v_shr_word(788534272, a1, a2, a3, a4)
    } else if __xar_case_k == sym("v-addv") {
        xa_be_a64_dproc2_word((238139392 | xa_be_a64_v_across_bits(a1)), a2, a3, 0)
    } else if __xar_case_k == sym("v-sminv") {
        xa_be_a64_dproc2_word((238135296 | xa_be_a64_v_across_bits(a1)), a2, a3, 0)
    } else if __xar_case_k == sym("v-smaxv") {
        xa_be_a64_dproc2_word((238069760 | xa_be_a64_v_across_bits(a1)), a2, a3, 0)
    } else if __xar_case_k == sym("v-addp-d") {
        xa_be_a64_dproc2_word(1592899584, a1, a2, 0)
    } else if __xar_case_k == sym("v-faddp-d") {
        xa_be_a64_dproc2_word(2121324544, a1, a2, 0)
    } else if __xar_case_k == sym("v-dup-gpr") {
        let ab = xa_be_a64_v_arr_bits(a1, true);
        xa_be_a64_v_copy_word((234884096 | (ab & 1073741824)), xa_be_a64_v_arr_ebits(a1), a2, a3, 0)
    } else if __xar_case_k == sym("v-dup-elt") {
        let ab = xa_be_a64_v_arr_bits(a1, true);
        xa_be_a64_v_copy_word((234882048 | (ab & 1073741824)), xa_be_a64_v_arr_ebits(a1), a2, a3, a4)
    } else if __xar_case_k == sym("v-dup-s") {
        xa_be_a64_v_copy_word(1577059328, 32, a1, a2, a3)
    } else if __xar_case_k == sym("v-dup-d") {
        xa_be_a64_v_copy_word(1577059328, 64, a1, a2, a3)
    } else if __xar_case_k == sym("v-umov-b") {
        xa_be_a64_v_copy_word(234896384, 8, a1, a2, a3)
    } else if __xar_case_k == sym("v-umov-h") {
        xa_be_a64_v_copy_word(234896384, 16, a1, a2, a3)
    } else if __xar_case_k == sym("v-umov-s") {
        xa_be_a64_v_copy_word(234896384, 32, a1, a2, a3)
    } else if __xar_case_k == sym("v-umov-d") {
        xa_be_a64_v_copy_word(1308638208, 64, a1, a2, a3)
    } else if __xar_case_k == sym("v-smov-b") {
        xa_be_a64_v_copy_word(1308634112, 8, a1, a2, a3)
    } else if __xar_case_k == sym("v-smov-h") {
        xa_be_a64_v_copy_word(1308634112, 16, a1, a2, a3)
    } else if __xar_case_k == sym("v-smov-s") {
        xa_be_a64_v_copy_word(1308634112, 32, a1, a2, a3)
    } else if __xar_case_k == sym("v-movi0") {
        xa_be_a64_u32((1862329344 | xa_be_a64_chk_reg31(a1, "rd")))
    } else if __xar_case_k == sym("fmov-di") {
        xa_be_a64_u32((509612032 | (al_wrap((xa_be_a64_chk_u(a2, 255, "fmov imm8") << 13)) | xa_be_a64_chk_reg31(a1, "rd"))))
    } else if __xar_case_k == sym("ldr-rq") {
        xa_be_a64_ldst_reg_word(1021339648, a1, a2, a3, a4)
    } else if __xar_case_k == sym("str-rq") {
        xa_be_a64_ldst_reg_word(1017145344, a1, a2, a3, a4)
    } else if __xar_case_k == sym("casal-x") {
        xa_be_a64_dproc2_word(3370187776, a2, a3, a1)
    } else if __xar_case_k == sym("casal-w") {
        xa_be_a64_dproc2_word(2296445952, a2, a3, a1)
    } else if __xar_case_k == sym("casal-h") {
        xa_be_a64_dproc2_word(1222704128, a2, a3, a1)
    } else if __xar_case_k == sym("casal-b") {
        xa_be_a64_dproc2_word(148962304, a2, a3, a1)
    } else if __xar_case_k == sym("ldaddal-x") {
        xa_be_a64_dproc2_word(4175429632, a2, a3, a1)
    } else if __xar_case_k == sym("ldaddal-w") {
        xa_be_a64_dproc2_word(3101687808, a2, a3, a1)
    } else if __xar_case_k == sym("ldaddal-h") {
        xa_be_a64_dproc2_word(2027945984, a2, a3, a1)
    } else if __xar_case_k == sym("ldaddal-b") {
        xa_be_a64_dproc2_word(954204160, a2, a3, a1)
    } else if __xar_case_k == sym("swpal-x") {
        xa_be_a64_dproc2_word(4175462400, a2, a3, a1)
    } else if __xar_case_k == sym("swpal-w") {
        xa_be_a64_dproc2_word(3101720576, a2, a3, a1)
    } else if __xar_case_k == sym("swpal-h") {
        xa_be_a64_dproc2_word(2027978752, a2, a3, a1)
    } else if __xar_case_k == sym("swpal-b") {
        xa_be_a64_dproc2_word(954236928, a2, a3, a1)
    } else if __xar_case_k == sym("ldsetal-x") {
        xa_be_a64_dproc2_word(4175441920, a2, a3, a1)
    } else if __xar_case_k == sym("ldsetal-w") {
        xa_be_a64_dproc2_word(3101700096, a2, a3, a1)
    } else if __xar_case_k == sym("ldclral-x") {
        xa_be_a64_dproc2_word(4175433728, a2, a3, a1)
    } else if __xar_case_k == sym("ldclral-w") {
        xa_be_a64_dproc2_word(3101691904, a2, a3, a1)
    } else if __xar_case_k == sym("fmsub-d") {
        xa_be_a64_dproc3_word(524320768, a1, a2, a3, a4)
    } else if __xar_case_k == sym("fmsub-s") {
        xa_be_a64_dproc3_word(520126464, a1, a2, a3, a4)
    } else if __xar_case_k == sym("crc32cb") {
        xa_be_a64_dproc2_word(448811008, a1, a2, a3)
    } else if __xar_case_k == sym("crc32ch") {
        xa_be_a64_dproc2_word(448812032, a1, a2, a3)
    } else if __xar_case_k == sym("crc32cw") {
        xa_be_a64_dproc2_word(448813056, a1, a2, a3)
    } else if __xar_case_k == sym("crc32cx") {
        xa_be_a64_dproc2_word(2596297728, a1, a2, a3)
    } else if __xar_case_k == sym("v-rev32") {
        xa_be_a64_dproc2_word(1847592960, a1, a2, 0)
    } else if __xar_case_k == sym("v-sha1c") {
        xa_be_a64_dproc2_word(1577058304, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha1p") {
        xa_be_a64_dproc2_word(1577062400, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha1m") {
        xa_be_a64_dproc2_word(1577066496, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha1su0") {
        xa_be_a64_dproc2_word(1577070592, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha1h") {
        xa_be_a64_dproc2_word(1579681792, a1, a2, 0)
    } else if __xar_case_k == sym("v-sha1su1") {
        xa_be_a64_dproc2_word(1579685888, a1, a2, 0)
    } else if __xar_case_k == sym("v-sha256h") {
        xa_be_a64_dproc2_word(1577074688, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha256h2") {
        xa_be_a64_dproc2_word(1577078784, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha256su0") {
        xa_be_a64_dproc2_word(1579689984, a1, a2, 0)
    } else if __xar_case_k == sym("v-sha256su1") {
        xa_be_a64_dproc2_word(1577082880, a1, a2, a3)
    } else if __xar_case_k == sym("v-aese") {
        xa_be_a64_dproc2_word(1311262720, a1, a2, 0)
    } else if __xar_case_k == sym("v-aesd") {
        xa_be_a64_dproc2_word(1311266816, a1, a2, 0)
    } else if __xar_case_k == sym("v-aesmc") {
        xa_be_a64_dproc2_word(1311270912, a1, a2, 0)
    } else if __xar_case_k == sym("v-aesimc") {
        xa_be_a64_dproc2_word(1311275008, a1, a2, 0)
    } else if __xar_case_k == sym("v-pmull") {
        xa_be_a64_dproc2_word(249618432, a1, a2, a3)
    } else if __xar_case_k == sym("v-pmull2") {
        xa_be_a64_dproc2_word(1323360256, a1, a2, a3)
    } else if __xar_case_k == sym("v-ext") {
        xa_be_a64_dproc2_word((1845493760 | al_wrap((xa_be_a64_chk_u(a4, 15, "ext imm4") << 11))), a1, a2, a3)
    } else if __xar_case_k == sym("v-rbit") {
        xa_be_a64_dproc2_word(1851807744, a1, a2, 0)
    } else if __xar_case_k == sym("v-zip1-d") {
        xa_be_a64_dproc2_word(1321220096, a1, a2, a3)
    } else if __xar_case_k == sym("v-ins-s") {
        xa_be_a64_v_copy_word(1308630016, 32, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha512h") {
        xa_be_a64_dproc2_word(3462430720, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha512h2") {
        xa_be_a64_dproc2_word(3462431744, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha512su1") {
        xa_be_a64_dproc2_word(3462432768, a1, a2, a3)
    } else if __xar_case_k == sym("v-sha512su0") {
        xa_be_a64_dproc2_word(3468722176, a1, a2, 0)
    } else if __xar_case_k == sym("v-rev64") {
        xa_be_a64_dproc2_word(1310722048, a1, a2, 0)
    } else if __xar_case_k == sym("v-eor3") {
        xa_be_a64_dproc3_word(3456106496, a1, a2, a3, a4)
    } else if __xar_case_k == sym("v-bcax") {
        xa_be_a64_dproc3_word(3458203648, a1, a2, a3, a4)
    } else if __xar_case_k == sym("v-rax1") {
        xa_be_a64_dproc2_word(3462433792, a1, a2, a3)
    } else if __xar_case_k == sym("v-xar") {
        xa_be_a64_dproc2_sh_word(3464495104, a1, a2, a3, a4)
    } else if __xar_case_k == sym("v-rev32-h") {
        xa_be_a64_dproc2_word(1851787264, a1, a2, 0)
    } else if __xar_case_k == sym("v-shl-s4") {
        xa_be_a64_dproc2_word((1325421568 | al_wrap(((32 + xa_be_a64_chk_u(a3, 31, "shl imm")) << 16))), a1, a2, 0)
    } else if __xar_case_k == sym("v-sri-s4") {
        xa_be_a64_dproc2_word((1862288384 | al_wrap(((64 - xa_be_a64_chk_u(a3, 32, "sri imm")) << 16))), a1, a2, 0)
    } else if __xar_case_k == sym("v-zip1-s4") {
        xa_be_a64_dproc2_word(1317025792, a1, a2, a3)
    } else if __xar_case_k == sym("v-zip2-s4") {
        xa_be_a64_dproc2_word(1317042176, a1, a2, a3)
    } else if __xar_case_k == sym("v-zip2-d") {
        xa_be_a64_dproc2_word(1321236480, a1, a2, a3)
    } else if __xar_case_k == sym("adcs") {
        xa_be_a64_dproc2_word(3120562176, a1, a2, a3)
    } else if __xar_case_k == sym("adc") {
        xa_be_a64_dproc2_word(2583691264, a1, a2, a3)
    } else {
        xa_be_a64_inst_word_pq(op, a1, a2, a3, a4)
    }
}

/// Extended integer NEON and binary16 conversion encodings.
// local
fn xa_be_a64_inst_word_pq(op: Val, a1: Val, a2: Val, a3: Val, a4: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("v-uzp1-s4") {
        xa_be_a64_dproc2_word(1317017600, a1, a2, a3)
    } else if __xar_case_k == sym("v-rev64-s4") {
        xa_be_a64_dproc2_word(1319110656, a1, a2, 0)
    } else if __xar_case_k == sym("v-addp-s4") {
        xa_be_a64_dproc2_word(1319156736, a1, a2, a3)
    } else if __xar_case_k == sym("v-sdot-s4") {
        xa_be_a64_dproc2_word(1317049344, a1, a2, a3)
    } else if __xar_case_k == sym("v-umull-s2") {
        xa_be_a64_dproc2_word(782286848, a1, a2, a3)
    } else if __xar_case_k == sym("v-smull-s2") {
        xa_be_a64_dproc2_word(245415936, a1, a2, a3)
    } else if __xar_case_k == sym("v-smull-s4") {
        xa_be_a64_dproc2_word(241221632, a1, a2, a3)
    } else if __xar_case_k == sym("v-smull2-s4") {
        xa_be_a64_dproc2_word(1314963456, a1, a2, a3)
    } else if __xar_case_k == sym("v-smull-h8") {
        xa_be_a64_dproc2_word(237027328, a1, a2, a3)
    } else if __xar_case_k == sym("v-smull2-h8") {
        xa_be_a64_dproc2_word(1310769152, a1, a2, a3)
    } else if __xar_case_k == sym("v-saddlp-s4") {
        xa_be_a64_dproc2_word(1314924544, a1, a2, 0)
    } else if __xar_case_k == sym("fcvt-sh") {
        xa_be_a64_dproc2_word(518144000, a1, a2, 0)
    } else if __xar_case_k == sym("fcvt-hs") {
        xa_be_a64_dproc2_word(505659392, a1, a2, 0)
    } else if __xar_case_k == sym("v-fcvtl-h") {
        xa_be_a64_dproc2_word(237074432, a1, a2, 0)
    } else if __xar_case_k == sym("v-fcvtl2-h") {
        xa_be_a64_dproc2_word(1310816256, a1, a2, 0)
    } else if __xar_case_k == sym("v-fcvtn-h") {
        xa_be_a64_dproc2_word(237070336, a1, a2, 0)
    } else if __xar_case_k == sym("v-fcvtn2-h") {
        xa_be_a64_dproc2_word(1310812160, a1, a2, 0)
    } else if __xar_case_k == sym("v-shll-s2") {
        xa_be_a64_dproc2_word(782317568, a1, a2, 0)
    } else if __xar_case_k == sym("v-sshr") {
        xa_be_a64_v_shr_word(251659264, a1, a2, a3, a4)
    } else if __xar_case_k == sym("v-shl-d2") {
        xa_be_a64_dproc2_word((1329615872 | al_wrap((xa_be_a64_chk_u(a3, 63, "shl imm") << 16))), a1, a2, 0)
    } else if __xar_case_k == sym("v-shl-s2") {
        xa_be_a64_dproc2_word((253776896 | al_wrap((xa_be_a64_chk_u(a3, 31, "shl imm") << 16))), a1, a2, 0)
    } else if __xar_case_k == sym("raw-u32") {
        a1
    } else {
        panic!("{}", concat("Unknown AArch64 opcode: ", op.to_string()));
    }
}

/// Split a 64-bit integer into its four 16-bit unsigned halfwords (hw0..hw3) for MOVZ/MOVN/MOVK synthesis.
pub fn xa_be_a64_u64_chunks(n: Val) -> Val {
    let w0 = al_mod(n, 65536);
    let q0 = al_div((n - w0), 65536);
    let w1 = al_mod(q0, 65536);
    let q1 = al_div((q0 - w1), 65536);
    let w2 = al_mod(q1, 65536);
    let q2 = al_div((q1 - w2), 65536);
    let w3 = al_mod(q2, 65536);
    vec![w0, w1, w2, w3]
}

/// Count how many 16-bit chunks equal 0 or 0xffff to choose the shorter MOVZ vs MOVN immediate sequence.
pub fn xa_be_a64_count_eq(xs: XaBeA64I64List, v: i64, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else {
        xa_be_a64_count_eq(tail(xs), v, (if (head(xs) == v) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Emit minimal MOVZ/MOVN + MOVK instructions skipping all-zero (or all-one) 16-bit halfwords.
pub fn xa_be_a64_emit_imm64_movk_loop(rd: Val, chunks: Val, hw: Val, started: Val, inv_p: Val, acc: Val) -> Val {
    if chunks.is_none() {
        acc
    } else {
        let w = head(chunks);
        let skip = (if al_truthy(&(inv_p)) { (w == 65535) } else { (w == 0) });
        if al_truthy(&(skip)) {
            xa_be_a64_emit_imm64_movk_loop(rd, tail(chunks), al_wrap((hw + 1)), started, inv_p, acc)
        } else {
            let ins = (if al_truthy(&(started)) { vec![sym("movk"), rd, w, hw] } else { (if al_truthy(&(inv_p)) { vec![sym("movn"), rd, (w ^ 65535), hw] } else { vec![sym("movz"), rd, w, hw] }) });
            xa_be_a64_emit_imm64_movk_loop(rd, tail(chunks), al_wrap((hw + 1)), true, inv_p, cons(ins, acc))
        }
    }
}

/// Materialize any 64-bit constant into `rd` using fast fixnum MOVZ/MOVN, 1-word logical-immediate ORR when encodable,
/// else the shortest MOVZ/MOVN + MOVK sequence.
pub fn xa_be_a64_emit_imm64_onto(rd: Val, val: Val, acc: Val) -> Val {
    if ((val >= 0) && (val <= 65535)) {
        cons(vec![sym("movz"), rd, val, 0], acc)
    } else if ((val < 0) && (val >= -65536)) {
        cons(vec![sym("movn"), rd, al_wrap((-1 - val)), 0], acc)
    } else {
        let cs = xa_be_a64_u64_chunks(val);
        let n0 = xa_be_a64_count_eq(cs, 0, 0);
        let nf = xa_be_a64_count_eq(cs, 65535, 0);
        if (n0 == 4) {
            cons(vec![sym("movz"), rd, 0, 0], acc)
        } else if (nf == 4) {
            cons(vec![sym("movn"), rd, 0, 0], acc)
        } else if ((rd < 31) && (n0 < 3) && (nf < 3)) {
            let bm = xa_be_a64_encode_bitmask(val);
            if (!bm.is_none()) {
                cons(
                    vec![
                        (if (nth(0, bm) == 1) { sym("orr-bm") } else { sym("orr-bm0") }),
                        rd,
                        31,
                        nth(1, bm),
                        nth(2, bm)
                    ],
                    acc
                )
            } else if (nf > n0) {
                xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, true, acc)
            } else {
                xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, None, acc)
            }
        } else if (nf > n0) {
            xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, true, acc)
        } else {
            xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, None, acc)
        }
    }
}

/// Fast fixnum trailing-zero scanner for positive 32-bit masks (zero BigInt allocations).
pub fn xa_be_a64_fx_ctz_shift(w: Val, r: Val) -> Val {
    if ((w & 1) == 1) {
        cons(r, w)
    } else {
        xa_be_a64_fx_ctz_shift((w >> 1), al_wrap((r + 1)))
    }
}

/// Fast fixnum bit-length counter for all-ones positive fixnum `(1<<k)-1`.
pub fn xa_be_a64_fx_ones_len(w: Val, acc: Val) -> Val {
    if (w == 0) {
        acc
    } else {
        xa_be_a64_fx_ones_len((w >> 1), al_wrap((acc + 1)))
    }
}

/// Fast N=1 bitmask encoder for positive 32-bit integers (`0 < u < 2^32`) using pure fixnum ops.
pub fn xa_be_a64_encode_bm_u32(u: Val) -> Val {
    let p = xa_be_a64_fx_ctz_shift(u, 0);
    let r = head(p);
    let s = tail(p);
    if ((s & al_wrap((s + 1))) == 0) {
        vec![1, (al_wrap((64 - r)) & 63), al_wrap((xa_be_a64_fx_ones_len(s, 0) - 1))]
    } else {
        None
    }
}

/// Fast N=1 bitmask encoder for negative 32-bit integers (`-2^32 <= val <= -2`) via `inv = -1 - val`.
pub fn xa_be_a64_encode_bm_neg32(val: Val) -> Val {
    let inv = al_wrap((-1 - val));
    let p = xa_be_a64_fx_ctz_shift(inv, 0);
    let r0 = head(p);
    let s0 = tail(p);
    if ((s0 & al_wrap((s0 + 1))) == 0) {
        let k0 = xa_be_a64_fx_ones_len(s0, 0);
        let k = al_wrap((64 - k0));
        let r = (al_wrap((r0 + k0)) & 63);
        vec![1, (al_wrap((64 - r)) & 63), al_wrap((k - 1))]
    } else {
        None
    }
}

/// Bitmask encoder: returns (list n immr imms) for N=1 (64b) and N=0 (32/16/8/4/2b) or nil
/// Find the lowest set bit position `r` and shifted remainder of a candidate bitmask pattern.
pub fn xa_be_a64_bitmask_match_loop(w: Val, r: Val) -> Val {
    if (r >= 64) {
        None
    } else {
        let lsb = al_mod(w, 2);
        let next = al_div((w - lsb), 2);
        if (lsb == 1) {
            cons(r, w)
        } else {
            xa_be_a64_bitmask_match_loop(next, al_wrap((r + 1)))
        }
    }
}

/// Verify that a shifted value consists solely of a contiguous run of 1-bits and return its length, or nil.
pub fn xa_be_a64_count_ones_u64(w: Val, acc: Val) -> Val {
    if (w == 0) {
        acc
    } else {
        let b = al_mod(w, 2);
        if (b == 0) {
            None
        } else {
            xa_be_a64_count_ones_u64(al_div((w - 1), 2), al_wrap((acc + 1)))
        }
    }
}

/// Attempt ARMv8 N=0 repeating sub-element bitmask encoding (element width 2/4/8/16/32 bits).
pub fn xa_be_a64_encode_bitmask_sub_one(u: Val, esize: Val, mode: Val, mult: Val) -> Val {
    let pat = al_mod(u, mode);
    if ((pat == 0) || (pat == al_wrap((mode - 1))) || (!(u == (pat * mult)))) {
        None
    } else {
        let emask = al_wrap((mode - 1));
        if ((pat & 1) == 0) {
            let m = xa_be_a64_bitmask_match_loop(pat, 0);
            let r = head(m);
            let k = xa_be_a64_count_ones_u64(tail(m), 0);
            if ((!k.is_none()) && (k >= 1) && (k < esize)) {
                vec![
                    0,
                    (al_wrap((esize - r)) & al_wrap((esize - 1))),
                    al_wrap((al_wrap((64 - al_wrap((2 * esize)))) + al_wrap((k - 1))))
                ]
            } else {
                None
            }
        } else {
            let inv_p = al_wrap((emask - pat));
            let m = xa_be_a64_bitmask_match_loop(inv_p, 0);
            let r0 = head(m);
            let k0 = xa_be_a64_count_ones_u64(tail(m), 0);
            if ((!k0.is_none()) && (k0 >= 1) && (k0 < esize)) {
                let k = al_wrap((esize - k0));
                let r = (al_wrap((r0 + k0)) & al_wrap((esize - 1)));
                vec![
                    0,
                    (al_wrap((esize - r)) & al_wrap((esize - 1))),
                    al_wrap((al_wrap((64 - al_wrap((2 * esize)))) + al_wrap((k - 1))))
                ]
            } else {
                None
            }
        }
    }
}

/// Search ARMv8 sub-64-bit repeating element widths (32..2) for a valid N=0 logical immediate encoding.
pub fn xa_be_a64_encode_bitmask_sub(u: Val, esizes: Val) -> Val {
    if esizes.is_none() {
        None
    } else {
        let e = head(esizes);
        let mode = {
            match e {
                32 => {
                    4294967296
                }
                16 => {
                    65536
                }
                8 => {
                    256
                }
                4 => {
                    16
                }
                _ => {
                    4
                }
            }
        };
        let mult = {
            match e {
                32 => {
                    4294967297
                }
                16 => {
                    281479271743489
                }
                8 => {
                    72340172838076673
                }
                4 => {
                    1229782938247303441
                }
                _ => {
                    6148914691236517205
                }
            }
        };
        let hit = xa_be_a64_encode_bitmask_sub_one(u, e, mode, mult);
        if (!hit.is_none()) {
            hit
        } else {
            xa_be_a64_encode_bitmask_sub(u, tail(esizes))
        }
    }
}

/// Encode a 64-bit integer as an ARMv8 logical bitmask immediate `(N immr imms)` for AND/ORR/EOR/TST, or nil.
pub fn xa_be_a64_encode_bitmask(val: Val) -> Val {
    if (val == 7) {
        vec![1, 0, 2]
    } else if (val == -8) {
        vec![1, 61, 60]
    } else if (val == 248) {
        vec![1, 61, 4]
    } else if (val == 255) {
        vec![1, 0, 7]
    } else if (val == 1) {
        vec![1, 0, 0]
    } else if (val == 3) {
        vec![1, 0, 1]
    } else if (val == 15) {
        vec![1, 0, 3]
    } else if (val == 31) {
        vec![1, 0, 4]
    } else if (val == 63) {
        vec![1, 0, 5]
    } else if (val == 127) {
        vec![1, 0, 6]
    } else if (val == 65535) {
        vec![1, 0, 15]
    } else if (val == 4294967295) {
        vec![1, 0, 31]
    } else if (val == -16) {
        vec![1, 60, 59]
    } else if (val == -4096) {
        vec![1, 52, 51]
    } else if ((val == 0) || (val == -1)) {
        None
    } else if ((val > 0) && (val < 4294967296)) {
        xa_be_a64_encode_bm_u32(val)
    } else if ((val < -1) && (val >= -4294967296)) {
        xa_be_a64_encode_bm_neg32(val)
    } else {
        let u = al_mod(val, 18446744073709551616i128);
        if ((u == 0) || (u == 18446744073709551615i128)) {
            None
        } else {
            let inv_u = (18446744073709551615i128 - u);
            let lo1 = al_mod(u, 2);
            let n1 = if (lo1 == 0) {
                {
                    let m = xa_be_a64_bitmask_match_loop(u, 0);
                    let r = head(m);
                    let k = xa_be_a64_count_ones_u64(tail(m), 0);
                    if ((!k.is_none()) && (k >= 1) && (k <= 63)) {
                        vec![1, (al_wrap((64 - r)) & 63), al_wrap((k - 1))]
                    } else {
                        None
                    }
                }
            } else {
                {
                    let m = xa_be_a64_bitmask_match_loop(inv_u, 0);
                    let r0 = head(m);
                    let k0 = xa_be_a64_count_ones_u64(tail(m), 0);
                    if ((!k0.is_none()) && (k0 >= 1) && (k0 <= 63)) {
                        let k = al_wrap((64 - k0));
                        let r = al_mod(al_wrap((r0 + k0)), 64);
                        vec![1, (al_wrap((64 - r)) & 63), al_wrap((k - 1))]
                    } else {
                        None
                    }
                }
            };
            if (!n1.is_none()) {
                n1
            } else {
                xa_be_a64_encode_bitmask_sub(u, vec![32, 16, 8, 4, 2])
            }
        }
    }
}

/// Convert an N=1 bitmask opcode (`and-bm`/`orr-bm`/`eor-bm`/`tst-bm`) to its N=0 (`*-bm0`) variant.
pub fn xa_be_a64_bm0_op(bm_op: Val) -> Val {
    let __xar_case_k = bm_op;
    if __xar_case_k == sym("and-bm") {
        sym("and-bm0")
    } else if __xar_case_k == sym("orr-bm") {
        sym("orr-bm0")
    } else if __xar_case_k == sym("eor-bm") {
        sym("eor-bm0")
    } else if __xar_case_k == sym("tst-bm") {
        sym("tst-bm0")
    } else {
        bm_op
    }
}

/// Emit a single-instruction logical immediate when the mask encodes cleanly, else materialize via `tmp`.
pub fn xa_be_a64_emit_bitm_op_onto(bm_op: Val, rr_op: Val, rd: Val, rn: Val, val: Val, tmp: Val, acc: Val) -> Val {
    let bm = xa_be_a64_encode_bitmask(val);
    if (!bm.is_none()) {
        let op = (if (nth(0, bm) == 1) { bm_op } else { xa_be_a64_bm0_op(bm_op) });
        cons(vec![op, rd, rn, nth(1, bm), nth(2, bm)], acc)
    } else {
        let __th_1 = acc;
        let __th_2 = xa_be_a64_emit_imm64_onto(tmp, val, __th_1);
        cons(vec![rr_op, rd, rn, tmp], __th_2)
    }
}

/// Emit `rd = rn + off` using ADD/SUB imm12, shifted imm12 (<<12), 2-step 24-bit imm, or imm64 + ADD/ADD-EXT.
pub fn xa_be_a64_emit_add_off_onto(rd: Val, rn: Val, off: Val, tmp: Val, acc: Val) -> Val {
    if (off == 0) {
        if (rd == rn) {
            acc
        } else {
            cons(vec![sym("mov-rr"), rd, rn], acc)
        }
    } else if ((off > 0) && (off <= 4095)) {
        cons(vec![sym("add-i"), rd, rn, off], acc)
    } else if ((off < 0) && (off >= -4095)) {
        cons(vec![sym("sub-i"), rd, rn, (0 - off)], acc)
    } else if ((off > 0) && (off <= 16773120) && (al_mod(off, 4096) == 0)) {
        cons(vec![sym("add-i12"), rd, rn, al_div(off, 4096)], acc)
    } else if ((off < 0) && (off >= -16773120) && (al_mod((0 - off), 4096) == 0)) {
        cons(vec![sym("sub-i12"), rd, rn, al_div((0 - off), 4096)], acc)
    } else if ((off > 0) && (off <= 16777215)) {
        let hi = al_div(off, 4096);
        let lo = (off & 4095);
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("add-i12"), rd, rn, hi], __th_1);
        cons(vec![sym("add-i"), rd, rd, lo], __th_2)
    } else if ((off < 0) && (off >= -16777215)) {
        let a = (0 - off);
        let hi = al_div(a, 4096);
        let lo = (a & 4095);
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("sub-i12"), rd, rn, hi], __th_1);
        cons(vec![sym("sub-i"), rd, rd, lo], __th_2)
    } else {
        let treg = (if ((rd == rn) || (rd == 31)) { tmp } else { rd });
        let __th_1 = acc;
        let __th_2 = xa_be_a64_emit_imm64_onto(treg, off, __th_1);
        cons(
            vec![(if ((rd == 31) || (rn == 31)) { sym("add-ext") } else { sym("add-r") }), rd, rn, treg],
            __th_2
        )
    }
}

/// Smart load/store with arbitrary offset:
/// `width-kind`: 'x 'w 'sw 'h 'sh 'b 'sb 'd 's 'q
/// Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its unscaled LDUR* mnemonic.
pub fn xa_be_a64_ld_unscaled_op(wk: Val) -> Val {
    let __xar_case_k = wk;
    if __xar_case_k == sym("x") {
        sym("ldur-x")
    } else if __xar_case_k == sym("w") {
        sym("ldur-w")
    } else if __xar_case_k == sym("sw") {
        sym("ldursw-x")
    } else if __xar_case_k == sym("h") {
        sym("ldur-h")
    } else if __xar_case_k == sym("sh") {
        sym("ldursh-x")
    } else if __xar_case_k == sym("b") {
        sym("ldur-b")
    } else if __xar_case_k == sym("sb") {
        sym("ldursb-x")
    } else if __xar_case_k == sym("d") {
        sym("ldur-d")
    } else if __xar_case_k == sym("s") {
        sym("ldur-s")
    } else if __xar_case_k == sym("q") {
        sym("ldur-q")
    } else {
        sym("ldur-x")
    }
}

/// Map a width-kind symbol (`x/w/h/b/d/s/q`) to its unscaled STUR* mnemonic.
pub fn xa_be_a64_st_unscaled_op(wk: Val) -> Val {
    let __xar_case_k = wk;
    if __xar_case_k == sym("x") {
        sym("stur-x")
    } else if __xar_case_k == sym("w") {
        sym("stur-w")
    } else if __xar_case_k == sym("h") {
        sym("stur-h")
    } else if __xar_case_k == sym("b") {
        sym("stur-b")
    } else if __xar_case_k == sym("d") {
        sym("stur-d")
    } else if __xar_case_k == sym("s") {
        sym("stur-s")
    } else if __xar_case_k == sym("q") {
        sym("stur-q")
    } else {
        sym("stur-x")
    }
}

/// Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its scaled unsigned-offset LDR* mnemonic.
pub fn xa_be_a64_ld_scaled_op(wk: Val) -> Val {
    let __xar_case_k = wk;
    if __xar_case_k == sym("x") {
        sym("ldr-x")
    } else if __xar_case_k == sym("w") {
        sym("ldr-w")
    } else if __xar_case_k == sym("sw") {
        sym("ldrsw-x")
    } else if __xar_case_k == sym("h") {
        sym("ldr-h")
    } else if __xar_case_k == sym("sh") {
        sym("ldrsh-x")
    } else if __xar_case_k == sym("b") {
        sym("ldr-b")
    } else if __xar_case_k == sym("sb") {
        sym("ldrsb-x")
    } else if __xar_case_k == sym("d") {
        sym("ldr-d")
    } else if __xar_case_k == sym("s") {
        sym("ldr-s")
    } else if __xar_case_k == sym("q") {
        sym("ldr-q")
    } else {
        sym("ldr-x")
    }
}

/// Map a width-kind symbol (`x/w/h/b/d/s/q`) to its scaled unsigned-offset STR* mnemonic.
pub fn xa_be_a64_st_scaled_op(wk: Val) -> Val {
    let __xar_case_k = wk;
    if __xar_case_k == sym("x") {
        sym("str-x")
    } else if __xar_case_k == sym("w") {
        sym("str-w")
    } else if __xar_case_k == sym("h") {
        sym("str-h")
    } else if __xar_case_k == sym("b") {
        sym("str-b")
    } else if __xar_case_k == sym("d") {
        sym("str-d")
    } else if __xar_case_k == sym("s") {
        sym("str-s")
    } else if __xar_case_k == sym("q") {
        sym("str-q")
    } else {
        sym("str-x")
    }
}

/// Return the natural byte alignment/scale (1, 2, 4, 8, or 16) for a load/store width-kind.
pub fn xa_be_a64_wk_scale(wk: Val) -> Val {
    let __xar_case_k = wk;
    if __xar_case_k == sym("x") || __xar_case_k == sym("d") {
        8
    } else if __xar_case_k == sym("w") || __xar_case_k == sym("sw") || __xar_case_k == sym("s") {
        4
    } else if __xar_case_k == sym("h") || __xar_case_k == sym("sh") {
        2
    } else if __xar_case_k == sym("b") || __xar_case_k == sym("sb") {
        1
    } else if __xar_case_k == sym("q") {
        16
    } else {
        8
    }
}

/// Test whether an offset fits directly in either LDUR/STUR simm9 [-256, 255] or scaled imm12.
pub fn xa_be_a64_off_direct_p(off: Val, scale: Val) -> Val {
    (
        ((off >= -256) && (off <= 255)) ||
        ((off >= 0) && ((off <= (4095 * scale)) && (al_mod(off, scale) == 0)))
    )
}

/// Emit a load from `[rn + off]` using LDUR/LDR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + LDR.
pub fn xa_be_a64_emit_load_off_onto(wk: Val, rt: Val, rn: Val, off: Val, tmp_hint: Val, acc: Val) -> Val {
    let scale = xa_be_a64_wk_scale(wk);
    if ((off >= -256) && (off <= 255)) {
        cons(vec![xa_be_a64_ld_unscaled_op(wk), rt, rn, off], acc)
    } else if ((off >= 0) && (off <= (4095 * scale)) && (al_mod(off, scale) == 0)) {
        cons(vec![xa_be_a64_ld_scaled_op(wk), rt, rn, off], acc)
    } else {
        let is_fp = (al_eq(wk, sym("d")) || (al_eq(wk, sym("s")) || al_eq(wk, sym("q"))));
        let areg = (if (!al_truthy(&(is_fp))) { (if ((rt >= 0) && (rt <= 30) && (!(rt == rn))) { rt } else { tmp_hint }) } else { tmp_hint });
        if ((off > 0) && (off <= 16777215)) {
            let hi = al_div(off, 4096);
            let lo = (off & 4095);
            if (al_mod(lo, scale) == 0) {
                let __th_1 = acc;
                let __th_2 = cons(vec![sym("add-i12"), areg, rn, hi], __th_1);
                cons(vec![xa_be_a64_ld_scaled_op(wk), rt, areg, lo], __th_2)
            } else if (lo <= 255) {
                let __th_1 = acc;
                let __th_2 = cons(vec![sym("add-i12"), areg, rn, hi], __th_1);
                cons(vec![xa_be_a64_ld_unscaled_op(wk), rt, areg, lo], __th_2)
            } else {
                let acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (if (areg == 17) { 16 } else { 17 }), acc);
                cons(vec![xa_be_a64_ld_scaled_op(wk), rt, areg, 0], acc1)
            }
        } else if ((off < -256) &&
            (off >= -16777215) &&
            (al_div((0 - off), 4096) > 0) &&
            (((0 - off) & 4095) <= 256)) {
            let a = (0 - off);
            let hi = al_div(a, 4096);
            let lo = (a & 4095);
            let __th_1 = acc;
            let __th_2 = cons(vec![sym("sub-i12"), areg, rn, hi], __th_1);
            cons(vec![xa_be_a64_ld_unscaled_op(wk), rt, areg, al_wrap((0 - lo))], __th_2)
        } else {
            let acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (if (areg == 17) { 16 } else { 17 }), acc);
            cons(vec![xa_be_a64_ld_scaled_op(wk), rt, areg, 0], acc1)
        }
    }
}

/// Emit a store to `[rn + off]` using STUR/STR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + STR
/// (preserving live `rt`/`rn` and adjusting `off` by +16 if an emergency stack push is needed when `rn == sp`).
pub fn xa_be_a64_emit_store_off_onto(wk: Val, rt: Val, rn: Val, off: Val, tmp_hint: Val, acc: Val) -> Val {
    let scale = xa_be_a64_wk_scale(wk);
    if ((off >= -256) && (off <= 255)) {
        cons(vec![xa_be_a64_st_unscaled_op(wk), rt, rn, off], acc)
    } else if ((off >= 0) && (off <= (4095 * scale)) && (al_mod(off, scale) == 0)) {
        cons(vec![xa_be_a64_st_scaled_op(wk), rt, rn, off], acc)
    } else {
        let is_fp = (al_eq(wk, sym("d")) || (al_eq(wk, sym("s")) || al_eq(wk, sym("q"))));
        let cand = if ((!al_truthy(&(is_fp))) && (tmp_hint == rt)) {
            (if (tmp_hint == 17) { 16 } else { 17 })
        } else {
            tmp_hint
        };
        let areg = (if (cand == rn) { (if (cand == 17) { 16 } else { 17 }) } else { cand });
        if (((!al_truthy(&(is_fp))) && (areg == rt)) || (areg == rn)) {
            let sreg = (if ((!(rt == 15)) && (!(rn == 15))) { 15 } else { (if ((!(rt == 14)) && (!(rn == 14))) { 14 } else { 13 }) });
            let __th_1 = acc;
            let __th_2 = cons(vec![sym("sub-i"), 31, 31, 16], __th_1);
            let __th_3 = cons(vec![sym("str-x"), sreg, 31, 0], __th_2);
            let __th_4 = xa_be_a64_emit_add_off_onto(sreg, rn, (if (rn == 31) { al_wrap((off + 16)) } else { off }), sreg, __th_3);
            let __th_5 = cons(vec![xa_be_a64_st_scaled_op(wk), rt, sreg, 0], __th_4);
            let __th_6 = cons(vec![sym("ldr-x"), sreg, 31, 0], __th_5);
            cons(vec![sym("add-i"), 31, 31, 16], __th_6)
        } else if ((off > 0) && (off <= 16777215)) {
            let hi = al_div(off, 4096);
            let lo = (off & 4095);
            if (al_mod(lo, scale) == 0) {
                let __th_1 = acc;
                let __th_2 = cons(vec![sym("add-i12"), areg, rn, hi], __th_1);
                cons(vec![xa_be_a64_st_scaled_op(wk), rt, areg, lo], __th_2)
            } else if (lo <= 255) {
                let __th_1 = acc;
                let __th_2 = cons(vec![sym("add-i12"), areg, rn, hi], __th_1);
                cons(vec![xa_be_a64_st_unscaled_op(wk), rt, areg, lo], __th_2)
            } else {
                let acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (if (areg == 17) { 16 } else { 17 }), acc);
                cons(vec![xa_be_a64_st_scaled_op(wk), rt, areg, 0], acc1)
            }
        } else if ((off < -256) &&
            (off >= -16777215) &&
            (al_div((0 - off), 4096) > 0) &&
            (((0 - off) & 4095) <= 256)) {
            let a = (0 - off);
            let hi = al_div(a, 4096);
            let lo = (a & 4095);
            let __th_1 = acc;
            let __th_2 = cons(vec![sym("sub-i12"), areg, rn, hi], __th_1);
            cons(vec![xa_be_a64_st_unscaled_op(wk), rt, areg, al_wrap((0 - lo))], __th_2)
        } else {
            let acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (if (areg == 17) { 16 } else { 17 }), acc);
            cons(vec![xa_be_a64_st_scaled_op(wk), rt, areg, 0], acc1)
        }
    }
}

/// Compute the byte padding needed to advance `pos` to the next multiple of power-of-2 `align` (or general `align`).
pub fn xa_be_a64_align_pad(pos: Val, align: Val) -> Val {
    let rem = if ((align & al_wrap((align - 1))) == 0) {
        (pos & al_wrap((align - 1)))
    } else {
        al_mod(pos, align)
    };
    if (rem == 0) {
        0
    } else {
        al_wrap((align - rem))
    }
}

/// Test whether an assembler form is a data/directive item rather than an executable instruction.
pub fn xa_be_a64_data_form_p(op: Val) -> Val {
    (
        al_eq(op, sym("lbl")) ||
        (
            al_eq(op, sym("align8")) ||
            (
                al_eq(op, sym("align16")) ||
                (
                    al_eq(op, sym("align32")) ||
                    (
                        al_eq(op, sym("u64")) ||
                        (
                            al_eq(op, sym("u64-lbl")) ||
                            (al_eq(op, sym("addr")) || (al_eq(op, sym("bytes")) || al_eq(op, sym("zeros"))))
                        )
                    )
                )
            )
        )
    )
}

/// Push `n` AArch64 `nop` (`0xd503201f`) 4-byte chunks onto `acc` (in reverse order).
// local
fn xa_be_a64_push_nops_enc(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_be_a64_push_nops_enc(al_wrap((n - 1)), cons(xa_pk_u32(3573751839), acc))
    }
}

/// Bind queued label names to a virtual address and code/data flag, rejecting duplicate definitions.
pub fn xa_be_a64_bind_pending(pending: Val, vaddr: Val, code_p: Val, lbls: Val) -> Val {
    if pending.is_none() {
        lbls
    } else {
        let nm = head(pending);
        if lbls.contains_key(nm) {
            panic!("{}", concat("Duplicate AArch64 label: ", nm.to_string()));
        } else {
            xa_be_a64_bind_pending(tail(pending), vaddr, code_p, map_put(lbls, nm, cons(vaddr, code_p)))
        }
    }
}

/// Return the encoded byte length of one AArch64 instruction, far-branch pair (8B), or data directive.
pub fn xa_be_a64_form_size(form: Val, pos: Val) -> Val {
    let op = head(form);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") {
        0
    } else if __xar_case_k == sym("align8") {
        xa_be_a64_align_pad(pos, 8)
    } else if __xar_case_k == sym("align16") {
        xa_be_a64_align_pad(pos, 16)
    } else if __xar_case_k == sym("align32") {
        xa_be_a64_align_pad(pos, 32)
    } else if __xar_case_k == sym("u64") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
        8
    } else if __xar_case_k == sym("bytes") {
        (nth(1, form)).len()
    } else if __xar_case_k == sym("zeros") {
        let cnt = nth(1, form);
        if (cnt > 0) {
            cnt
        } else {
            0
        }
    } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("adrp-lbl") || __xar_case_k == sym("adrp-add-lbl") || __xar_case_k == sym("adrp-ldr-lbl") || __xar_case_k == sym("adrp-str-lbl") || __xar_case_k == sym("adr-ldr-w") || __xar_case_k == sym("adr-ldr-h") || __xar_case_k == sym("adr-ldr-b") || __xar_case_k == sym("adr-str-w") || __xar_case_k == sym("adr-str-h") || __xar_case_k == sym("adr-str-b") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
        8
    } else if __xar_case_k == sym("qs-chk") {
        12
    } else {
        4
    }
}

/// Pass-1 layout walk assigning virtual addresses to all labels and checking 4-byte instruction alignment.
pub fn xa_be_a64_layout_loop(forms: Val, pos: Val, vbase: Val, pending: Val, lbls: Val) -> Val {
    if forms.is_none() {
        cons(
            pos,
            if pending.is_none() {
                lbls
            } else {
                xa_be_a64_bind_pending(pending, (vbase + pos), None, lbls)
            }
        )
    } else {
        let form = head(forms);
        let op = head(form);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            xa_be_a64_layout_loop(tail(forms), pos, vbase, cons(head(tail(form)), pending), lbls)
        } else if __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") {
            let pad = xa_be_a64_align_pad(pos, (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) }));
            xa_be_a64_layout_loop(tail(forms), al_wrap((pos + pad)), vbase, pending, lbls)
        } else if __xar_case_k == sym("u64") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") || __xar_case_k == sym("bytes") || __xar_case_k == sym("zeros") {
            let sz = xa_be_a64_form_size(form, pos);
            xa_be_a64_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, if pending.is_none() {
                lbls
            } else {
                xa_be_a64_bind_pending(pending, (vbase + pos), None, lbls)
            })
        } else {
            if (!((pos & 3) == 0)) {
                panic!("{}", concat("Unaligned AArch64 instruction at ", pos.to_string()));
            } else {
                let sz = {
                    let __xar_case_k_2 = op;
                    if __xar_case_k_2 == sym("adr-lbl") || __xar_case_k_2 == sym("adr-lbl-add") || __xar_case_k_2 == sym("adr-ldr-x") || __xar_case_k_2 == sym("adr-str-x") || __xar_case_k_2 == sym("adrp-lbl") || __xar_case_k_2 == sym("adrp-add-lbl") || __xar_case_k_2 == sym("adrp-ldr-lbl") || __xar_case_k_2 == sym("adrp-str-lbl") || __xar_case_k_2 == sym("adr-ldr-w") || __xar_case_k_2 == sym("adr-ldr-h") || __xar_case_k_2 == sym("adr-ldr-b") || __xar_case_k_2 == sym("adr-str-w") || __xar_case_k_2 == sym("adr-str-h") || __xar_case_k_2 == sym("adr-str-b") || __xar_case_k_2 == sym("bcond-far") || __xar_case_k_2 == sym("cbz-far") || __xar_case_k_2 == sym("cbnz-far") || __xar_case_k_2 == sym("tbz-far") || __xar_case_k_2 == sym("tbnz-far") {
                        8
                    } else {
                        4
                    }
                };
                xa_be_a64_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, if pending.is_none() {
                    lbls
                } else {
                    xa_be_a64_bind_pending(pending, (vbase + pos), true, lbls)
                })
            }
        }
    }
}

/// Rewrite out-of-range conditional branches (`bcond`/`cbz`/`cbnz` > ±1 MiB, `tbz`/`tbnz` > ±32 KiB) to `*-far`.
pub fn xa_be_a64_widen_bcond_loop(forms: Val, pos: Val, vbase: Val, lbls: Val, changed: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(changed, reverse(acc))
    } else {
        let form = head(forms);
        let op = head(form);
        let sz = xa_be_a64_form_size(form, pos);
        if (al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) {
            let tgt = xa_be_a64_lookup_lbl(nth(2, form), lbls, true);
            let delta = (tgt - (vbase + pos));
            if ((delta < -1048576) || (delta >= 1048576)) {
                let far_op = {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("bcond") {
                        sym("bcond-far")
                    } else if __xar_case_k == sym("cbz") {
                        sym("cbz-far")
                    } else {
                        sym("cbnz-far")
                    }
                };
                xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, true, cons(vec![far_op, nth(1, form), nth(2, form)], acc))
            } else {
                xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc))
            }
        } else if (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) {
            let tgt = xa_be_a64_lookup_lbl(nth(3, form), lbls, true);
            let delta = (tgt - (vbase + pos));
            if ((delta < -32768) || (delta >= 32768)) {
                let far_op = (if al_eq(op, sym("tbz")) { sym("tbz-far") } else { sym("tbnz-far") });
                xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, true, cons(vec![far_op, nth(1, form), nth(2, form), nth(3, form)], acc))
            } else {
                xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc))
            }
        } else {
            xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc))
        }
    }
}

/// Fast check for any `tbz`/`tbnz` exceeding ±32 KiB when total code span is between 32 KiB and 1 MiB.
pub fn xa_be_a64_has_oob_tbz_p(forms: Val, pos: Val, vbase: Val, lbls: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let form = head(forms);
        let op = head(form);
        let sz = xa_be_a64_form_size(form, pos);
        if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
            al_truthy(&({
                let delta = (xa_be_a64_lookup_lbl(nth(3, form), lbls, true) - (vbase + pos));
                ((delta < -32768) || (delta >= 32768))
            }))) {
            true
        } else {
            xa_be_a64_has_oob_tbz_p(tail(forms), (pos + sz), vbase, lbls)
        }
    }
}

/// Iterate layout and conditional-branch widening until all branch displacements fit their instruction ranges.
pub fn xa_be_a64_layout_code_fixpoint(forms: Val, start_pos: Val, vbase: Val) -> Val {
    let lay = xa_be_a64_layout_loop(forms, start_pos, vbase, None, HashMap::new());
    let span = (head(lay) - start_pos);
    if (span < 32768) {
        vec![head(lay), tail(lay), forms]
    } else if ((span < 1048576) &&
        (!(al_truthy(&(xa_be_a64_has_oob_tbz_p(forms, start_pos, vbase, tail(lay))))))) {
        vec![head(lay), tail(lay), forms]
    } else {
        let wr = xa_be_a64_widen_bcond_loop(forms, start_pos, vbase, tail(lay), None, None);
        if al_truthy(&(head(wr))) {
            xa_be_a64_layout_code_fixpoint(tail(wr), start_pos, vbase)
        } else {
            vec![head(lay), tail(lay), forms]
        }
    }
}

/// Pass-2 encoder converting laid-out code (`code-p = t`) or data (`code-p = nil`) forms into little-endian chunks.
/// Emits AArch64 `nop` (`0xd503201f`) padding for `align32` in code, and zero bytes in data.
pub fn xa_be_a64_encode_loop_ex(forms: Val, pos: Val, vbase: Val, lbls: Val, code_p: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let form = head(forms);
        let op = head(form);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            xa_be_a64_encode_loop_ex(tail(forms), pos, vbase, lbls, code_p, acc)
        } else if __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") {
            let pad = xa_be_a64_align_pad(pos, (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) }));
            xa_be_a64_encode_loop_ex(tail(forms), (pos + pad), vbase, lbls, code_p, if (al_truthy(&(code_p)) && al_eq(op, sym("align32")) && ((pad & 3) == 0)) {
                xa_be_a64_push_nops_enc((pad >> 2), acc)
            } else {
                xa_push_zeros_raw(pad, acc)
            })
        } else if __xar_case_k == sym("zeros") {
            let cnt = nth(1, form);
            if (cnt > 0) {
                xa_be_a64_encode_loop_ex(tail(forms), (pos + cnt), vbase, lbls, code_p, xa_push_zeros_raw(cnt, acc))
            } else {
                xa_be_a64_encode_loop_ex(tail(forms), pos, vbase, lbls, code_p, acc)
            }
        } else if __xar_case_k == sym("bytes") {
            let s = nth(1, form);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + s.len()), vbase, lbls, code_p, xa_push_ascii_raw(s, acc))
        } else if __xar_case_k == sym("u64") {
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, xa_push_u64_raw(nth(1, form), acc))
        } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            let tgt = xa_be_a64_lookup_lbl(nth(1, form), lbls, None);
            let addend = (if (xa_list_len(form) >= 3) { nth(2, form) } else { 0 });
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, xa_push_u64_raw((tgt + addend), acc))
        } else if __xar_case_k == sym("adr-lbl") {
            let ws = xa_be_a64_adrp_words(nth(1, form), nth(2, form), (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        } else if __xar_case_k == sym("adr-lbl-add") {
            let ws = xa_be_a64_adrp_add_words(nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        } else if __xar_case_k == sym("adr-ldr-x") {
            let ws = xa_be_a64_adrp_ldr_words(nth(1, form), nth(2, form), (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        } else if __xar_case_k == sym("adr-str-x") {
            let ws = xa_be_a64_adrp_str_words(nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        } else if __xar_case_k == sym("bcond-far") {
            let ws = xa_be_a64_bcond_far_words(nth(1, form), nth(2, form), (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        } else if __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
            let ws = xa_be_a64_cbz_far_words(al_eq(op, sym("cbnz-far")), nth(1, form), nth(2, form), (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        } else if __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
            let ws = xa_be_a64_tbz_far_words(al_eq(op, sym("tbnz-far")), nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        } else {
            let w = xa_be_a64_inst_word(form, (vbase + pos), lbls);
            xa_be_a64_encode_loop_ex(tail(forms), (pos + 4), vbase, lbls, code_p, cons(xa_pk_u32(w), acc))
        }
    }
}

/// Pass-2 code encoder converting laid-out code forms into packed little-endian byte chunks.
pub fn xa_be_a64_encode_loop(forms: Val, pos: Val, vbase: Val, lbls: Val, acc: Val) -> Val {
    xa_be_a64_encode_loop_ex(forms, pos, vbase, lbls, true, acc)
}

/// Emit the 64-byte ELF64 executable header for Linux AArch64 (`e_machine = EM_AARCH64 = 183`).
pub fn xa_be_a64_push_ehdr(entry: Val, phnum: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(xa_pk4(127, 69, 76, 70), __th_1);
    let __th_3 = cons(xa_pk4(2, 1, 1, 0), __th_2);
    let __th_4 = cons(-8, __th_3);
    let __th_5 = cons(xa_pk4(2, 0, 183, 0), __th_4);
    let __th_6 = cons(xa_pk4(1, 0, 0, 0), __th_5);
    let __th_7 = xa_push_u64_raw(entry, __th_6);
    let __th_8 = xa_push_u64_raw(64, __th_7);
    let __th_9 = cons(-12, __th_8);
    let __th_10 = cons(xa_pk4(64, 0, 56, 0), __th_9);
    let __th_11 = cons(xa_pk_u32(phnum), __th_10);
    cons(-4, __th_11)
}

/// Emit one 56-byte `PT_LOAD` ELF64 program header describing an RX code or RW data+bss segment.
pub fn xa_be_a64_push_phdr(flags: Val, off: Val, vaddr: Val, filesz: Val, memsz: Val, align: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(xa_pk_u32(1), __th_1);
    let __th_3 = cons(xa_pk_u32(flags), __th_2);
    let __th_4 = xa_push_u64_raw(off, __th_3);
    let __th_5 = xa_push_u64_raw(vaddr, __th_4);
    let __th_6 = xa_push_u64_raw(vaddr, __th_5);
    let __th_7 = xa_push_u64_raw(filesz, __th_6);
    let __th_8 = xa_push_u64_raw(memsz, __th_7);
    xa_push_u64_raw(align, __th_8)
}

/// File offset and virtual address of the RW data segment behind `code-end` code bytes, as (offset . vaddr). The
/// offset is only 16-byte aligned, so no zero padding fills the file up to a 64 KiB boundary; the address keeps
/// it congruent modulo the 64 KiB maximum page size and starts past the code segment's last 64 KiB page, so
/// 4/16/64 KiB page kernels and qemu-aarch64 map the two segments without overlap.
pub fn xa_be_a64_data_seg_layout(code_end: i64, vbase: i64) -> Val {
    let off = xa_be_a64_align_up(code_end, 16);
    cons(off, ((vbase + xa_be_a64_align_up(code_end, 65536)) + (off & 65535)))
}

/// Two-segment static Linux AArch64 ELF64 writer:
/// Segment 0 (RX): ELF header + 2 Phdrs (176B) + 16B zero pad (32B aligned, 0x4000c0) + code-forms
/// Segment 1 (RW): data-forms + bss, unpadded in the file and 64 KiB page-congruent in memory
pub fn xa_be_a64_emit_elf(code_forms: Val, data_forms: Val, bss_size: Val) -> Val {
    let vbase = 4194304;
    let code_off = xa_elf_code_off();
    let cinfo = xa_be_a64_layout_code_fixpoint(code_forms, code_off, vbase);
    let code_end = nth(0, cinfo);
    let tbl1 = nth(1, cinfo);
    let wcode = nth(2, cinfo);
    let dseg = xa_be_a64_data_seg_layout(code_end, vbase);
    let data_off = head(dseg);
    let data_vaddr = tail(dseg);
    let dlay = xa_be_a64_layout_loop(data_forms, 0, data_vaddr, None, tbl1);
    let data_sz = head(dlay);
    let tbl2 = tail(dlay);
    let bss_pad = xa_be_a64_align_pad(data_sz, 8);
    let bss_vaddr = ((data_vaddr + data_sz) + bss_pad);
    let tbl3 = map_put(tbl2, "xa_bss_base", cons(bss_vaddr, None));
    let entry = xa_be_a64_lookup_lbl("_start", tbl3, true);
    let dmemsz = ((data_sz + bss_pad) + bss_size);
    let r0 = xa_be_a64_push_ehdr(entry, 2, None);
    let r1 = xa_be_a64_push_phdr(5, 0, vbase, code_end, code_end, 65536, r0);
    let r2 = xa_be_a64_push_phdr(6, data_off, data_vaddr, data_sz, dmemsz, 65536, r1);
    let r2p = xa_push_zeros_raw(xa_elf_hdr_pad(code_off, 176), r2);
    let r3 = xa_be_a64_encode_loop(wcode, code_off, vbase, tbl3, r2p);
    let gap = (data_off - code_end);
    let r4 = xa_push_zeros_raw(gap, r3);
    let r5 = xa_be_a64_encode_loop_ex(data_forms, 0, data_vaddr, tbl3, None, r4);
    let tot_bytes = (data_off + data_sz);
    cons(tot_bytes, reverse(r5))
}

/// Push one packed instruction word onto the reversed chunk list shared with the x86-64 encoder.
// local
fn xa_be_a64_obj_push_u32(w: Val, acc: Val) -> Val {
    cons(xa_pk_u32(w), acc)
}

/// Keep the existing modulo-2^64 encoding of arbitrary integer data words.
// local
fn xa_be_a64_obj_push_u64(v: Val, acc: Val) -> Val {
    let u = (if (v < 0) { (v + 18446744073709551616i128) } else { v });
    let lo = al_mod(u, 4294967296);
    let hi = al_mod(al_div(u, 4294967296), 4294967296);
    xa_be_a64_obj_push_u32(hi, xa_be_a64_obj_push_u32(lo, acc))
}

/// Query an option from an opts map or alist, returning `default` when absent.
pub fn xa_be_a64_obj_opt(opts: Val, key: Val, default: Val) -> Val {
    if opts.is_none() {
        default
    } else if pairp(opts) {
        let h = head(opts);
        if (pairp(h) && ((head(h) == key) || (head(h).to_string() == key.to_string()))) {
            tail(h)
        } else {
            xa_be_a64_obj_opt(tail(opts), key, default)
        }
    } else {
        let v = opts.get(key);
        if v.is_none() {
            default
        } else {
            v
        }
    }
}

/// Build a name -> t membership map from a list of external symbol name strings.
pub fn xa_be_a64_obj_ext_set(exts: Val, m: Val) -> Val {
    if exts.is_none() {
        m
    } else {
        xa_be_a64_obj_ext_set(tail(exts), map_put(m, head(exts), true))
    }
}

/// Build a name -> offset map for extra .bss labels supplied via opts.
pub fn xa_be_a64_obj_bss_map(pairs: Val, m: Val) -> Val {
    if pairs.is_none() {
        m
    } else {
        let p = head(pairs);
        xa_be_a64_obj_bss_map(tail(pairs), map_put(m, head(p), tail(p)))
    }
}

/// Classify a symbolic relocation target into its section/binding kind (text, data, bss, or ext).
pub fn xa_be_a64_obj_sym_kind(name: Val, text_lbls: Val, data_lbls: Val, bss_lbls: Val, ext_set: Val) -> Val {
    if ((!text_lbls.is_none()) && text_lbls.contains_key(name)) {
        sym("text")
    } else if ((!data_lbls.is_none()) && data_lbls.contains_key(name)) {
        sym("data")
    } else if ((!bss_lbls.is_none()) && bss_lbls.contains_key(name)) {
        sym("bss")
    } else if ((!ext_set.is_none()) && ext_set.contains_key(name)) {
        sym("ext")
    } else {
        panic!("{}", concat("xa-be-a64-emit-obj-bundle: unresolved symbol: ", name.to_string()));
    }
}

/// Select the AArch64 scaled LDR/STR base opcode and relocation kind for a bit width (8, 16, 32, or 64).
pub fn xa_be_a64_obj_ldst_info(is_store: Val, width: Val) -> Val {
    match width {
        64 => {
            cons((if al_truthy(&(is_store)) { 4177526784 } else { 4181721088 }), sym("a64-ldst64-lo12"))
        }
        32 => {
            cons((if al_truthy(&(is_store)) { 3103784960 } else { 3107979264 }), sym("a64-ldst32-lo12"))
        }
        16 => {
            cons((if al_truthy(&(is_store)) { 2030043136 } else { 2034237440 }), sym("a64-ldst16-lo12"))
        }
        8 => {
            cons((if al_truthy(&(is_store)) { 956301312 } else { 960495616 }), sym("a64-ldst8-lo12"))
        }
        _ => {
            panic!("{}", concat("xa-be-a64-emit-obj-bundle: unsupported ldst width: ", width.to_string()));
        }
    }
}

/// Collect ordered label definitions from a code or data form list into ObjBundle local-def records.
pub fn xa_be_a64_obj_collect_defs(forms: Val, sec: Val, lbls: Val, kind: Val, seen: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let form = head(forms);
        if (pairp(form) && al_eq(head(form), sym("lbl"))) {
            let nm = nth(1, form);
            if ((!stringp(nm)) || seen.contains_key(nm)) {
                xa_be_a64_obj_collect_defs(tail(forms), sec, lbls, kind, seen, acc)
            } else {
                let info = lbls.get(nm);
                let off = (if pairp(info) { head(info) } else { info });
                xa_be_a64_obj_collect_defs(tail(forms), sec, lbls, kind, map_put(seen, nm, true), cons(xa_obj_mk_sym(nm, sec, off, 0, kind), acc))
            }
        } else {
            xa_be_a64_obj_collect_defs(tail(forms), sec, lbls, kind, seen, acc)
        }
    }
}

/// Collect .bss local-def records from (name . off) pairs plus xa_bss_base.
pub fn xa_be_a64_obj_collect_bss_defs(pairs: Val, seen: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let p = head(pairs);
        let nm = head(p);
        let off = tail(p);
        if seen.contains_key(nm) {
            xa_be_a64_obj_collect_bss_defs(tail(pairs), seen, acc)
        } else {
            xa_be_a64_obj_collect_bss_defs(tail(pairs), map_put(seen, nm, true), cons(xa_obj_mk_sym(nm, sym("bss"), off, 0, sym("obj")), acc))
        }
    }
}

/// Resolve user-supplied global-defs entries (5-tuple, (c-name . lbl-name), or string) to ObjBundle sym records.
pub fn xa_be_a64_obj_resolve_globals(gdefs: Val, text_lbls: Val, data_lbls: Val, bss_lbls: Val, acc: Val) -> Val {
    if gdefs.is_none() {
        reverse(acc)
    } else {
        let g = head(gdefs);
        if (pairp(g) && (xa_list_len(g) >= 5) && numberp(xa_obj_sym_off(g))) {
            xa_be_a64_obj_resolve_globals(tail(gdefs), text_lbls, data_lbls, bss_lbls, cons(g, acc))
        } else {
            let cname = (if stringp(g) { g } else { (if (pairp(g) && (xa_list_len(g) >= 5)) { xa_obj_sym_name(g) } else { (if pairp(g) { head(g) } else { panic!("{}", "xa-be-a64-emit-obj-bundle: invalid global-def") }) }) });
            let lname = (if stringp(g) { g } else { (if (pairp(g) && (xa_list_len(g) >= 5)) { (if stringp(xa_obj_sym_off(g)) { xa_obj_sym_off(g) } else { cname }) } else { (if pairp(g) { tail(g) } else { cname }) }) });
            let sym_2 = (if text_lbls.contains_key(lname) { xa_obj_mk_sym(cname, sym("text"), head(text_lbls.get(lname)), 0, sym("func")) } else { (if data_lbls.contains_key(lname) { xa_obj_mk_sym(cname, sym("data"), head(data_lbls.get(lname)), 0, sym("obj")) } else { (if bss_lbls.contains_key(lname) { xa_obj_mk_sym(cname, sym("bss"), bss_lbls.get(lname), 0, sym("obj")) } else { panic!("{}", concat("xa-be-a64-emit-obj-bundle: global symbol not defined: ", lname.to_string())) }) }) });
            xa_be_a64_obj_resolve_globals(tail(gdefs), text_lbls, data_lbls, bss_lbls, cons(sym_2, acc))
        }
    }
}

/// Encode relocatable .text forms, resolving intra-.text branches directly and collecting relocations.
/// Compact 6-arg inner loop encoding relocatable .text forms using packed `oenv = (vec text-lbls data-lbls bss-lbls apple-p)`
/// and `ext-st = (cons ext-set exts-acc)` so loop state stays in registers on x86-64.
// local
fn xa_be_a64_obj_encode_code_loop(forms: Val, pos: Val, oenv: Val, bytes_acc: Val, trels_acc: Val, ext_st: Val) -> Val {
    if forms.is_none() {
        vec![xa_obj_chunks_str(bytes_acc), reverse(trels_acc), reverse(tail(ext_st))]
    } else {
        let form = head(forms);
        let op = head(form);
        let text_lbls = oenv[0];
        if (al_truthy(&(oenv[3])) && al_eq(op, sym("svc"))) {
            panic!("{}", "Apple targets forbid raw Linux svc instruction");
        } else {
            let __xar_case_k = op;
            if __xar_case_k == sym("lbl") {
                xa_be_a64_obj_encode_code_loop(tail(forms), pos, oenv, bytes_acc, trels_acc, ext_st)
            } else if __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") {
                let pad = xa_be_a64_align_pad(pos, (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) }));
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + pad)), oenv, if (al_eq(op, sym("align32")) && ((pad & 3) == 0)) {
                    xa_be_a64_push_nops_enc((pad >> 2), bytes_acc)
                } else {
                    xa_push_zeros_raw(pad, bytes_acc)
                }, trels_acc, ext_st)
            } else if __xar_case_k == sym("zeros") {
                let cnt = head(tail(form));
                if (cnt > 0) {
                    xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + cnt)), oenv, xa_push_zeros_raw(cnt, bytes_acc), trels_acc, ext_st)
                } else {
                    xa_be_a64_obj_encode_code_loop(tail(forms), pos, oenv, bytes_acc, trels_acc, ext_st)
                }
            } else if __xar_case_k == sym("bytes") {
                let s = head(tail(form));
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + s.len())), oenv, xa_push_ascii_raw(s, bytes_acc), trels_acc, ext_st)
            } else if __xar_case_k == sym("u64") {
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u64(head(tail(form)), bytes_acc), trels_acc, ext_st)
            } else if __xar_case_k == sym("bl") || __xar_case_k == sym("b") {
                let lbl = head(tail(form));
                if text_lbls.contains_key(lbl) {
                    let w = xa_be_a64_inst_word(form, pos, text_lbls);
                    xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 4)), oenv, xa_be_a64_obj_push_u32(w, bytes_acc), trels_acc, ext_st)
                } else {
                    let w = (if al_eq(op, sym("bl")) { 2483027968 } else { 335544320 });
                    let rk = (if al_eq(op, sym("bl")) { sym("a64-call26") } else { sym("a64-jump26") });
                    let tr = xa_obj_mk_treloc(pos, rk, sym("ext"), lbl, 0, al_wrap((pos + 4)));
                    let ext_set = head(ext_st);
                    let exts_acc = tail(ext_st);
                    let ext_st1 = if ext_set.contains_key(lbl) {
                        ext_st
                    } else {
                        cons(map_put(ext_set, lbl, true), cons(lbl, exts_acc))
                    };
                    xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 4)), oenv, xa_be_a64_obj_push_u32(w, bytes_acc), cons(tr, trels_acc), ext_st1)
                }
            } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adrp-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adrp-add-lbl") {
                let rd = xa_be_a64_chk_reg31(head(tail(form)), "adrp rd");
                let lbl = nth(2, form);
                let addend = (if pairp(tail(tail(tail(form)))) { nth(3, form) } else { 0 });
                let sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, oenv[1], oenv[2], head(ext_st));
                let w0 = xa_be_a64_u32((2415919104 | rd));
                let w1 = xa_be_a64_imm12_word(2432696320, rd, rd, 0);
                let tr0 = xa_obj_mk_treloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4)));
                let tr1 = xa_obj_mk_treloc(al_wrap((pos + 4)), sym("a64-add-lo12"), sk, lbl, addend, al_wrap((pos + 8)));
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)), cons(tr1, cons(tr0, trels_acc)), ext_st)
            } else if __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-ldr-w") || __xar_case_k == sym("adr-ldr-h") || __xar_case_k == sym("adr-ldr-b") || __xar_case_k == sym("adrp-ldr-lbl") {
                let rt = xa_be_a64_chk_reg31(head(tail(form)), "adrp-ldr rt");
                let lbl = nth(2, form);
                let width = (if al_eq(op, sym("adr-ldr-x")) { 64 } else { (if al_eq(op, sym("adr-ldr-w")) { 32 } else { (if al_eq(op, sym("adr-ldr-h")) { 16 } else { (if al_eq(op, sym("adr-ldr-b")) { 8 } else { (if pairp(tail(tail(tail(form)))) { nth(3, form) } else { 64 }) }) }) }) });
                let addend = (if (al_eq(op, sym("adrp-ldr-lbl")) && (xa_list_len(form) >= 5)) { nth(4, form) } else { 0 });
                let li = xa_be_a64_obj_ldst_info(None, width);
                let sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, oenv[1], oenv[2], head(ext_st));
                let w0 = xa_be_a64_u32((2415919104 | rt));
                let w1 = xa_be_a64_ldst_scaled_word(head(li), rt, rt, 0, (width >> 3));
                let tr0 = xa_obj_mk_treloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4)));
                let tr1 = xa_obj_mk_treloc(al_wrap((pos + 4)), tail(li), sk, lbl, addend, al_wrap((pos + 8)));
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)), cons(tr1, cons(tr0, trels_acc)), ext_st)
            } else if __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("adr-str-w") || __xar_case_k == sym("adr-str-h") || __xar_case_k == sym("adr-str-b") || __xar_case_k == sym("adrp-str-lbl") {
                let rt = xa_be_a64_chk_reg31(head(tail(form)), "adrp-str rt");
                let rd = xa_be_a64_chk_reg31(nth(2, form), "adrp-str rd");
                let lbl = nth(3, form);
                let width = (if al_eq(op, sym("adr-str-x")) { 64 } else { (if al_eq(op, sym("adr-str-w")) { 32 } else { (if al_eq(op, sym("adr-str-h")) { 16 } else { (if al_eq(op, sym("adr-str-b")) { 8 } else { (if (xa_list_len(form) >= 5) { nth(4, form) } else { 64 }) }) }) }) });
                let addend = (if (al_eq(op, sym("adrp-str-lbl")) && (xa_list_len(form) >= 6)) { nth(5, form) } else { 0 });
                let li = xa_be_a64_obj_ldst_info(true, width);
                let sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, oenv[1], oenv[2], head(ext_st));
                let w0 = xa_be_a64_u32((2415919104 | rd));
                let w1 = xa_be_a64_ldst_scaled_word(head(li), rt, rd, 0, (width >> 3));
                let tr0 = xa_obj_mk_treloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4)));
                let tr1 = xa_obj_mk_treloc(al_wrap((pos + 4)), tail(li), sk, lbl, addend, al_wrap((pos + 8)));
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)), cons(tr1, cons(tr0, trels_acc)), ext_st)
            } else if __xar_case_k == sym("bcond-far") {
                let ws = xa_be_a64_bcond_far_words(head(tail(form)), nth(2, form), pos, text_lbls);
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(tail(ws), xa_be_a64_obj_push_u32(head(ws), bytes_acc)), trels_acc, ext_st)
            } else if __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
                let ws = xa_be_a64_cbz_far_words(al_eq(op, sym("cbnz-far")), head(tail(form)), nth(2, form), pos, text_lbls);
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(tail(ws), xa_be_a64_obj_push_u32(head(ws), bytes_acc)), trels_acc, ext_st)
            } else if __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
                let ws = xa_be_a64_tbz_far_words(al_eq(op, sym("tbnz-far")), head(tail(form)), nth(2, form), nth(3, form), pos, text_lbls);
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(tail(ws), xa_be_a64_obj_push_u32(head(ws), bytes_acc)), trels_acc, ext_st)
            } else {
                let w = xa_be_a64_inst_word(form, pos, text_lbls);
                xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 4)), oenv, xa_be_a64_obj_push_u32(w, bytes_acc), trels_acc, ext_st)
            }
        }
    }
}

/// Encode relocatable .text forms into bytes, AArch64 relocations, and discovered external symbols (enforcing Apple zero-svc).
pub fn xa_be_a64_obj_encode_code(forms: Val, pos: Val, text_lbls: Val, data_lbls: Val, bss_lbls: Val, ext_set: Val, apple_p: Val, bytes_acc: Val, trels_acc: Val, exts_acc: Val) -> Val {
    xa_be_a64_obj_encode_code_loop(forms, pos, vec![text_lbls, data_lbls, bss_lbls, apple_p], bytes_acc, trels_acc, cons(ext_set, exts_acc))
}

/// Encode relocatable .data forms into bytes and collect 64-bit pointer relocations for u64-lbl/addr.
pub fn xa_be_a64_obj_encode_data(forms: Val, pos: Val, text_lbls: Val, data_lbls: Val, bss_lbls: Val, ext_set: Val, bytes_acc: Val, drels_acc: Val) -> Val {
    if forms.is_none() {
        cons(xa_obj_chunks_str(bytes_acc), reverse(drels_acc))
    } else {
        let form = head(forms);
        let op = head(form);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            xa_be_a64_obj_encode_data(tail(forms), pos, text_lbls, data_lbls, bss_lbls, ext_set, bytes_acc, drels_acc)
        } else if __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") {
            let pad = xa_be_a64_align_pad(pos, (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) }));
            xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + pad)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(pad, bytes_acc), drels_acc)
        } else if __xar_case_k == sym("zeros") {
            let cnt = nth(1, form);
            if (cnt > 0) {
                xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + cnt)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(cnt, bytes_acc), drels_acc)
            } else {
                xa_be_a64_obj_encode_data(tail(forms), pos, text_lbls, data_lbls, bss_lbls, ext_set, bytes_acc, drels_acc)
            }
        } else if __xar_case_k == sym("bytes") {
            let s = nth(1, form);
            xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + s.len())), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_ascii_raw(s, bytes_acc), drels_acc)
        } else if __xar_case_k == sym("u64") {
            let v = nth(1, form);
            if stringp(v) {
                let sk = xa_be_a64_obj_sym_kind(v, text_lbls, data_lbls, bss_lbls, ext_set);
                let dr = xa_obj_mk_dreloc(pos, sk, v, 0);
                xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + 8)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(8, bytes_acc), cons(dr, drels_acc))
            } else {
                xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + 8)), text_lbls, data_lbls, bss_lbls, ext_set, xa_be_a64_obj_push_u64(v, bytes_acc), drels_acc)
            }
        } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            let lbl = nth(1, form);
            let addend = (if (xa_list_len(form) >= 3) { nth(2, form) } else { 0 });
            let sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, data_lbls, bss_lbls, ext_set);
            let dr = xa_obj_mk_dreloc(pos, sk, lbl, addend);
            xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + 8)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(8, bytes_acc), cons(dr, drels_acc))
        } else {
            panic!("{}", concat("xa-be-a64-emit-obj-bundle: unsupported .data form: ", op.to_string()));
        }
    }
}

/// Build a map of static quote IDs from `(qid . datum)` list `sq` for O(1) filtering.
// local
fn xa_be_a64_qs_qid_set(sq: Val, m: Val) -> Val {
    if sq.is_none() {
        m
    } else {
        xa_be_a64_qs_qid_set(tail(sq), map_put(m, head(head(sq)), true))
    }
}

/// Append one field unpack of AArch64 `xa_qs_fix` onto reversed IR `acc`: load u32 `[x7+src-off]`,
/// decode tag 1 (DAG cell), 2 (source slot deref), 4 (static string), or sign-extended small fixnum / nil (7),
/// and store the 64-bit value at `[x2+dst-off]`.
// local
fn xa_be_a64_qs_fix_field_ir(src_off: Val, dst_off: Val, sfx: Val, acc: Val) -> Val {
    let la = concat(".Lxa_qs_fa", sfx);
    let lb = concat(".Lxa_qs_fb", sfx);
    let lc = concat(".Lxa_qs_fc", sfx);
    let le = concat(".Lxa_qs_fe", sfx);
    xa_rev_prepend(
        vec![
            vec![sym("ldr-w"), 0, 7, src_off],
            vec![sym("and-bm"), 9, 0, 0, 2],
            vec![sym("cmp-i"), 9, 1],
            vec![sym("bcond"), "ne", la],
            vec![sym("ubfm"), 0, 0, 3, 63],
            vec![sym("add-r-lsl"), 0, 0, 0, 1],
            vec![sym("add-r-lsl"), 0, 6, 0, 3],
            vec![sym("add-i"), 0, 0, 1],
            vec![sym("b"), le],
            vec![sym("lbl"), la],
            vec![sym("cmp-i"), 9, 2],
            vec![sym("bcond"), "ne", lb],
            vec![sym("ubfm"), 0, 0, 3, 63],
            vec![sym("ldr-rx"), 0, 8, 0, 1],
            vec![sym("ldr-x"), 0, 0, 0],
            vec![sym("b"), le],
            vec![sym("lbl"), lb],
            vec![sym("cmp-i"), 9, 4],
            vec![sym("bcond"), "ne", lc],
            vec![sym("ubfm"), 0, 0, 3, 63],
            vec![sym("ldr-rx"), 0, 8, 0, 1],
            vec![sym("add-i"), 0, 0, 2],
            vec![sym("b"), le],
            vec![sym("lbl"), lc],
            vec![sym("sbfm"), 0, 0, 0, 31],
            vec![sym("lbl"), le],
            vec![sym("str-x"), 0, 2, dst_off]
        ],
        acc
    )
}

/// Self-contained AArch64 `xa_qs_chk` / `xa_qs_fix` routines (forward IR). Fast path uses acquire `ldar` on
/// `[xa_qs_state]` without touching NZCV; slow path preserves x0..x10, x16..x17, x29..x30, and NZCV, takes the
/// ARMv8.0 LL/SC spin lock at `[xa_qs_state+8]`, unpacks `xqp_all` into `.bss` `xa_qs_cells`, fills every `xq_*`
/// root slot, and publishes `[xa_qs_state] = 1` with release `stlr`.
pub fn xa_be_a64_qs_routines_ir() -> Val {
    let __th_1 = None;
    let __th_2 = xa_rev_prepend(
        vec![
            vec![sym("lbl"), "xa_qs_chk"],
            vec![sym("stp-pre"), 16, 17, 31, -2],
            vec![sym("adr-lbl"), 16, "xa_qs_state"],
            vec![sym("ldar-x"), 17, 16],
            vec![sym("cbz"), 17, ".Lxa_qs_slow"],
            vec![sym("ldp-post"), 16, 17, 31, 2],
            vec![sym("ret")],
            vec![sym("lbl"), ".Lxa_qs_slow"],
            vec![sym("sub-i"), 31, 31, 112],
            vec![sym("stp-off"), 0, 1, 31, 0],
            vec![sym("stp-off"), 2, 3, 31, 2],
            vec![sym("stp-off"), 4, 5, 31, 4],
            vec![sym("stp-off"), 6, 7, 31, 6],
            vec![sym("stp-off"), 8, 9, 31, 8],
            vec![sym("mrs-sysreg"), 17, 23056],
            vec![sym("stp-off"), 10, 17, 31, 10],
            vec![sym("stp-off"), 29, 30, 31, 12],
            vec![sym("mov-rr"), 3, 16],
            vec![sym("add-i"), 4, 3, 8],
            vec![sym("movz"), 5, 1, 0],
            vec![sym("lbl"), ".Lxa_qs_retry"],
            vec![sym("ldar-x"), 0, 3],
            vec![sym("cbnz"), 0, ".Lxa_qs_out"],
            vec![sym("ldaxr-x"), 0, 4],
            vec![sym("cbnz"), 0, ".Lxa_qs_spin"],
            vec![sym("stlxr-x"), 1, 5, 4],
            vec![sym("cbnz"), 1, ".Lxa_qs_spin"],
            vec![sym("ldar-x"), 0, 3],
            vec![sym("cbnz"), 0, ".Lxa_qs_unlock"],
            vec![sym("bl"), "xa_qs_fix"],
            vec![sym("stlr-x"), 5, 3],
            vec![sym("lbl"), ".Lxa_qs_unlock"],
            vec![sym("movz"), 0, 0, 0],
            vec![sym("stlr-x"), 0, 4],
            vec![sym("b"), ".Lxa_qs_out"],
            vec![sym("lbl"), ".Lxa_qs_spin"],
            vec![sym("clrex")],
            vec![sym("yield")],
            vec![sym("b"), ".Lxa_qs_retry"],
            vec![sym("lbl"), ".Lxa_qs_out"],
            vec![sym("ldp-off"), 29, 30, 31, 12],
            vec![sym("ldp-off"), 10, 17, 31, 10],
            vec![sym("msr-sysreg"), 17, 23056],
            vec![sym("ldp-off"), 8, 9, 31, 8],
            vec![sym("ldp-off"), 6, 7, 31, 6],
            vec![sym("ldp-off"), 4, 5, 31, 4],
            vec![sym("ldp-off"), 2, 3, 31, 2],
            vec![sym("ldp-off"), 0, 1, 31, 0],
            vec![sym("add-i"), 31, 31, 112],
            vec![sym("ldp-post"), 16, 17, 31, 2],
            vec![sym("ret")],
            vec![sym("lbl"), "xa_qs_fix"],
            vec![sym("adr-lbl"), 6, "xa_qs_cells"],
            vec![sym("mov-rr"), 2, 6],
            vec![sym("adr-lbl"), 7, "xqp_all"],
            vec![sym("ldr-x"), 1, 3, 24],
            vec![sym("adr-lbl"), 8, "xa_qs_src"],
            vec![sym("movz"), 10, 6152, 0],
            vec![sym("lbl"), ".Lxa_qs_cell"],
            vec![sym("cbz"), 1, ".Lxa_qs_roots"],
            vec![sym("str-x"), 10, 2, 0]
        ],
        __th_1
    );
    let __th_3 = xa_be_a64_qs_fix_field_ir(0, 8, "a", __th_2);
    let __th_4 = xa_be_a64_qs_fix_field_ir(4, 16, "d", __th_3);
    let __th_5 = xa_rev_prepend(
        vec![
            vec![sym("add-i"), 7, 7, 8],
            vec![sym("add-i"), 2, 2, 24],
            vec![sym("sub-i"), 1, 1, 1],
            vec![sym("b"), ".Lxa_qs_cell"],
            vec![sym("lbl"), ".Lxa_qs_roots"],
            vec![sym("adr-lbl"), 7, "xa_qs_roots"],
            vec![sym("ldr-x"), 1, 3, 32],
            vec![sym("lbl"), ".Lxa_qs_rloop"],
            vec![sym("cbz"), 1, ".Lxa_qs_done"],
            vec![sym("ldr-x"), 0, 7, 0],
            vec![sym("add-r"), 0, 0, 6],
            vec![sym("ldr-x"), 9, 7, 8],
            vec![sym("str-x"), 0, 9, 0],
            vec![sym("add-i"), 7, 7, 16],
            vec![sym("sub-i"), 1, 1, 1],
            vec![sym("b"), ".Lxa_qs_rloop"],
            vec![sym("lbl"), ".Lxa_qs_done"],
            vec![sym("ret")]
        ],
        __th_4
    );
    reverse(__th_5)
}

/// Collect the set of static quote slot labels (`xq_<qid>`) listed in `xa_qs_roots` of AArch64 `data-forms`.
pub fn xa_be_a64_qs_roots_set(data_forms: Val, in_roots: Val, m: Val) -> Val {
    if data_forms.is_none() {
        m
    } else {
        let f = head(data_forms);
        let op = (if pairp(f) { head(f) } else { None });
        if al_eq(op, sym("lbl")) {
            let nm = nth(1, f);
            if (nm == "xa_qs_roots") {
                xa_be_a64_qs_roots_set(tail(data_forms), true, m)
            } else if al_truthy(&(in_roots)) {
                m
            } else {
                xa_be_a64_qs_roots_set(tail(data_forms), None, m)
            }
        } else if (al_truthy(&(in_roots)) &&
            (al_eq(op, sym("addr")) || al_eq(op, sym("u64-lbl"))) &&
            stringp(nth(1, f))) {
            xa_be_a64_qs_roots_set(tail(data_forms), true, map_put(m, nth(1, f), true))
        } else {
            xa_be_a64_qs_roots_set(tail(data_forms), in_roots, m)
        }
    }
}

/// Shift `(label . offset)` BSS pairs by `base`, prepending onto `acc`.
pub fn xa_be_a64_qs_shift_bss_pairs(pairs: Val, base: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        xa_be_a64_qs_shift_bss_pairs(tail(pairs), base, cons(cons(head(p), al_wrap((base + tail(p)))), acc))
    }
}

/// True when any string operand in `ops` is a static quote slot in `qs-set`.
// local
fn xa_be_a64_qs_ops_in_set_p(ops: Val, qs_set: Val) -> Val {
    if (!pairp(ops)) {
        None
    } else if (stringp(head(ops)) && qs_set.contains_key(head(ops))) {
        true
    } else {
        xa_be_a64_qs_ops_in_set_p(tail(ops), qs_set)
    }
}

/// Guard every `(adr-ldr-x reg lbl)` targeting a static quote slot in `qs-set` with a register/flag-preserving
/// `stp x29, x30; bl xa_qs_chk; ldp x29, x30` prefix for relocatable object bundles; fail closed on other refs.
// local
fn xa_be_a64_qs_rewrite_obj_code(forms: Val, qs_set: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("adr-ldr-x")) && qs_set.contains_key(nth(2, f))) {
            xa_be_a64_qs_rewrite_obj_code(tail(forms), qs_set, cons(
                f,
                cons(
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    cons(vec![sym("bl"), "xa_qs_chk"], cons(vec![sym("stp-pre"), 29, 30, 31, -2], acc))
                )
            ))
        } else if (pairp(f) &&
            (!(al_eq(head(f), sym("lbl")))) &&
            al_truthy(&(xa_be_a64_qs_ops_in_set_p(tail(f), qs_set)))) {
            panic!("{}", concat("xa-be-a64-qs-rewrite-obj-code: unguarded static quote op: ", head(f).to_string()));
        } else {
            xa_be_a64_qs_rewrite_obj_code(tail(forms), qs_set, cons(f, acc))
        }
    }
}

/// Synthesize module init IR under `initlbl` building all quotes eagerly (used by XAO, JIT, and sandbox builds).
pub fn xa_be_a64_init_program_ir_as(initlbl: Val, allowskip: Val, cmod: Val, top_fn: Val, fn_lbl_map: Val) -> Val {
    xa_be_a64_init_program_core(
        initlbl,
        allowskip,
        cmod,
        reverse(xa_cmod_xcmquos(cmod)),
        top_fn,
        fn_lbl_map
    )
}

/// Dispatch `xa_init_program` to the lazy global static-quote DAG builder when non-sandbox static quotes exist.
pub fn xa_be_a64_init_program_qs_dispatch(cmod: Val, top_fn: Val, fn_lbl_map: Val) -> Val {
    let sq = if al_truthy(&(xa_cmod_sandbox_p(cmod))) {
        None
    } else {
        xa_qs_static_quos(reverse(xa_cmod_xcmquos(cmod)), None)
    };
    if sq.is_none() {
        xa_be_a64_init_program_ir_as("xa_init_program", true, cmod, top_fn, fn_lbl_map)
    } else {
        xa_be_a64_init_program_qs(cmod, sq, top_fn, fn_lbl_map)
    }
}

/// Build `xa_init_program` plus lazy global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`) and AArch64
/// unpack routines (`xa_qs_chk`, `xa_qs_fix`), keeping only eager quotes in `xa_init_program`.
pub fn xa_be_a64_init_program_qs(cmod: Val, sq: Val, top_fn: Val, fn_lbl_map: Val) -> Val {
    let st0 = vec![
        cmod,
        HashMap::new(),
        None,
        0,
        HashMap::new(),
        None,
        0,
        HashMap::new(),
        HashMap::new(),
        None,
        0
    ];
    let ir = xa_qs_images_loop(sq, None, st0);
    let st1 = al_at(ir, 1);
    let qmod1 = al_at(st1, 0);
    let ncells = al_at(st1, 10);
    let packed = bytes_concat(reverse(al_at(st1, 9)));
    let eager = xa_qs_eager_quos(reverse(xa_cmod_xcmquos(qmod1)), xa_be_a64_qs_qid_set(sq, HashMap::new()), None);
    let ipr = xa_be_a64_init_program_core("xa_init_program", true, qmod1, eager, top_fn, fn_lbl_map);
    let mod1 = head(ipr);
    let qs_data = xa_qs_data(al_at(ir, 0), al_at(st1, 5), reverse(al_at(st1, 2)), packed, ncells, mod1);
    let mod2 = xa_be_a64_cmod_set_data(mod1, xa_rev_prepend(qs_data, xa_cmod_xcmdata(mod1)));
    cons(mod2, xa_append_fast(tail(ipr), xa_be_a64_qs_routines_ir()))
}

/// Collect relocatable AArch64 code/data/bss forms into a unified ObjBundle feeding both ELF64 and Mach-O emitters.
pub fn xa_be_a64_emit_obj_bundle(code_forms0: Val, data_forms0: Val, bss_size0: Val, global_defs: Val, ext_syms: Val, tgt_desc: Val, opts: Val) -> Val {
    let dsplit = xa_rt_bss_split(data_forms0, sym("lbl"), sym("zeros"));
    let data_forms = head(dsplit);
    let ubss_sz = head(tail(dsplit));
    let ubss_base = (if (ubss_sz > 0) { xa_be_a64_align_up(bss_size0, 16) } else { bss_size0 });
    let bss_size = al_wrap((ubss_base + ubss_sz));
    let qs_set = xa_be_a64_qs_roots_set(data_forms, None, HashMap::new());
    let code_forms = if (qs_set.len() > 0) {
        xa_be_a64_qs_rewrite_obj_code(code_forms0, qs_set, None)
    } else {
        code_forms0
    };
    let cinfo = xa_be_a64_layout_code_fixpoint(code_forms, 0, 0);
    let text_lbls = nth(1, cinfo);
    let wcode = nth(2, cinfo);
    let dlay = xa_be_a64_layout_loop(data_forms, 0, 0, None, HashMap::new());
    let data_lbls = tail(dlay);
    let extra_bss0 = xa_be_a64_obj_opt(opts, sym("bss-lbls"), None);
    let extra_bss = if (ubss_sz > 0) {
        xa_be_a64_qs_shift_bss_pairs(tail(tail(dsplit)), ubss_base, extra_bss0)
    } else {
        extra_bss0
    };
    let bss_pairs = cons(cons("xa_bss_base", 0), extra_bss);
    let bss_lbls = xa_be_a64_obj_bss_map(bss_pairs, HashMap::new());
    let ext_set0 = xa_be_a64_obj_ext_set(ext_syms, HashMap::new());
    let apple_p = (if (!tgt_desc.is_none()) { xa_tgt_apple_p(tgt_desc) } else { None });
    let cres = xa_be_a64_obj_encode_code(wcode, 0, text_lbls, data_lbls, bss_lbls, ext_set0, apple_p, None, None, ext_syms);
    let text_bytes = nth(0, cres);
    let all_exts = nth(2, cres);
    let dres = xa_be_a64_obj_encode_data(data_forms, 0, text_lbls, data_lbls, bss_lbls, ext_set0, None, None);
    let data_bytes = head(dres);
    let tmap = xa_obj_map_num_trelocs(nth(1, cres), text_lbls, data_lbls, HashMap::new(), None, None);
    let dmap = xa_obj_map_num_drelocs(tail(dres), text_lbls, data_lbls, nth(2, tmap), nth(1, tmap), None);
    let text_relocs = nth(0, tmap);
    let data_relocs = nth(0, dmap);
    let t_defs = xa_be_a64_obj_collect_defs(wcode, sym("text"), text_lbls, sym("func"), HashMap::new(), None);
    let d_defs = xa_be_a64_obj_collect_defs(data_forms, sym("data"), data_lbls, sym("obj"), HashMap::new(), None);
    let b_defs = xa_be_a64_obj_collect_bss_defs(bss_pairs, HashMap::new(), None);
    let local_defs = xa_append_fast(t_defs, xa_append_fast(d_defs, xa_append_fast(b_defs, reverse(nth(1, dmap)))));
    let resolved_globals = xa_be_a64_obj_resolve_globals(global_defs, text_lbls, data_lbls, bss_lbls, None);
    let os = xa_tgt_os(tgt_desc);
    let obj_fmt = xa_tgt_obj_fmt(tgt_desc);
    let lib_p = xa_be_a64_obj_opt(opts, sym("lib-p"), None);
    let lib_pfx = xa_be_a64_obj_opt(opts, sym("lib-pfx"), "");
    let minos = xa_be_a64_obj_opt(opts, sym("minos"), 0);
    let sdk = xa_be_a64_obj_opt(opts, sym("sdk"), 0);
    xa_obj_mk_bundle(
        "aarch64",
        os,
        obj_fmt,
        lib_p,
        lib_pfx,
        minos,
        sdk,
        text_bytes,
        data_bytes,
        bss_size,
        text_relocs,
        data_relocs,
        local_defs,
        resolved_globals,
        all_exts
    )
}

