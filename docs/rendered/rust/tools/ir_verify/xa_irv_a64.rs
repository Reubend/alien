// [Alien pure view (rust) | 136 fns, 0 structs | 4 effectful]
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;
pub fn al_int_add(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_add(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_sub(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_sub(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_mul(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_mul(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,
// as Alien raises a type error.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum AlienNum {
    Int(AlienInt),
    F64(f64),
}
impl From<i32> for AlienNum {
    fn from(x: i32) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i64> for AlienNum {
    fn from(x: i64) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i128> for AlienNum {
    fn from(x: i128) -> Self {
        AlienNum::Int(x)
    }
}
impl From<f64> for AlienNum {
    fn from(x: f64) -> Self {
        AlienNum::F64(x)
    }
}
impl PartialOrd for AlienNum {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {
        match (self, o) {
            (AlienNum::Int(a), AlienNum::Int(b)) => a.partial_cmp(b),
            (AlienNum::F64(a), AlienNum::F64(b)) => a.partial_cmp(b),
            _ => panic!("Alien num comparison: cannot mix int and f64"),
        }
    }
}
impl std::fmt::Display for AlienNum {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AlienNum::Int(v) => write!(f, "{}", v),
            AlienNum::F64(v) => write!(f, "{:?}", v),
        }
    }
}
pub fn al_num_from<T: Into<AlienNum>>(x: T) -> AlienNum {
    x.into()
}
pub fn al_num_arith(a: AlienNum, b: AlienNum, op: char) -> AlienNum {
    match (a, b) {
        (AlienNum::Int(x), AlienNum::Int(y)) => AlienNum::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),
        (AlienNum::F64(x), AlienNum::F64(y)) => AlienNum::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),
        _ => panic!("Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)"),
    }
}
pub fn al_num_add(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '+')
}
impl std::ops::Add for AlienNum {
    type Output = AlienNum;
    fn add(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '+')
    }
}
pub fn al_num_sub(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '-')
}
impl std::ops::Sub for AlienNum {
    type Output = AlienNum;
    fn sub(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '-')
    }
}
pub fn al_num_mul(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '*')
}
impl std::ops::Mul for AlienNum {
    type Output = AlienNum;
    fn mul(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '*')
    }
}

fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Return true when `x` is a fixnum integer (not a float or BigInt).
// local
fn xav_a64_fx_p(x: Val) -> bool {
    fixnump(x)
}

/// Return true when `r` is a valid AArch64 register index in `0..31`.
// local
fn xav_a64_reg31_p(r: Val) -> bool {
    (if al_truthy(&(fixnump(r))) { ((r >= 0) && (r <= 31)) } else { None })
}

/// Return true when `r` is a valid non-SP/XZR GPR index in `0..30`.
// local
fn xav_a64_gpr30_p(r: Val) -> bool {
    (if al_truthy(&(fixnump(r))) { ((r >= 0) && (r <= 30)) } else { None })
}

/// Return true when `cc` is a valid ARMv8 condition code string.
// local
fn xav_a64_cc_p(cc: Val) -> bool {
    (
        stringp(cc) &&
        (
            (cc == "eq") ||
            (
                (cc == "e") ||
                (
                    (cc == "ne") ||
                    (
                        (cc == "cs") ||
                        (
                            (cc == "hs") ||
                            (
                                (cc == "ae") ||
                                (
                                    (cc == "cc") ||
                                    (
                                        (cc == "lo") ||
                                        (
                                            (cc == "b") ||
                                            (
                                                (cc == "mi") ||
                                                (
                                                    (cc == "s") ||
                                                    (
                                                        (cc == "pl") ||
                                                        (
                                                            (cc == "ns") ||
                                                            (
                                                                (cc == "vs") ||
                                                                (
                                                                    (cc == "o") ||
                                                                    (
                                                                        (cc == "vc") ||
                                                                        (
                                                                            (cc == "no") ||
                                                                            (
                                                                                (cc == "hi") ||
                                                                                (
                                                                                    (cc == "a") ||
                                                                                    (
                                                                                        (cc == "ls") ||
                                                                                        (
                                                                                            (cc == "be") ||
                                                                                            (
                                                                                                (cc == "ge") ||
                                                                                                (
                                                                                                    (cc == "lt") ||
                                                                                                    ((cc == "l") || ((cc == "gt") || ((cc == "g") || ((cc == "le") || (cc == "al")))))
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
}

/// Return true when `op` is a forbidden privileged, exception, system-register, PAC/BTI, or cache-maintenance mnemonic.
pub fn xav_a64_priv_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("svc") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") || __xar_case_k == sym("eret") || __xar_case_k == sym("wfi") || __xar_case_k == sym("msr") || __xar_case_k == sym("mrs") || __xar_case_k == sym("msr-tpidr") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-ctr-el0") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("msr-sysreg") || __xar_case_k == sym("dc-cvau") || __xar_case_k == sym("dc-zva") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("ic-iallu") || __xar_case_k == sym("sys") || __xar_case_k == sym("sysl") || __xar_case_k == sym("at") || __xar_case_k == sym("tlbi") || __xar_case_k == sym("tlbi-aside1is") || __xar_case_k == sym("tlbi-vae1is") || __xar_case_k == sym("msr-daifset") || __xar_case_k == sym("msr-daifclr") || __xar_case_k == sym("paciasp") || __xar_case_k == sym("autiasp") || __xar_case_k == sym("pacibsp") || __xar_case_k == sym("autibsp") || __xar_case_k == sym("pacia") || __xar_case_k == sym("autia") || __xar_case_k == sym("pacib") || __xar_case_k == sym("autib") || __xar_case_k == sym("bti") || __xar_case_k == sym("retaa") || __xar_case_k == sym("retab") || __xar_case_k == sym("braa") || __xar_case_k == sym("brab") || __xar_case_k == sym("blraa") || __xar_case_k == sym("blrab") || __xar_case_k == sym("xpaclri") {
        true
    } else {
        None
    }
}

/// Return true when `arr` is an encodable NEON arrangement for vector opcode `op`.
// local
fn xav_a64_v_arr_p(op: Val, arr: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("v-fmls") {
        (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2")))
    } else if __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") {
        (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
    } else if __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (
                    al_eq(arr, sym("h4")) ||
                    (al_eq(arr, sym("h8")) || (al_eq(arr, sym("s2")) || al_eq(arr, sym("s4"))))
                )
            )
        )
    } else if __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (al_eq(arr, sym("h4")) || (al_eq(arr, sym("h8")) || al_eq(arr, sym("s4"))))
            )
        )
    } else if __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") {
        (al_eq(arr, sym("b8")) || al_eq(arr, sym("b16")))
    } else {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (
                    al_eq(arr, sym("h4")) ||
                    (
                        al_eq(arr, sym("h8")) ||
                        (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
                    )
                )
            )
        )
    }
}

/// Return the element bit-width for a NEON arrangement symbol, or 0 if invalid.
// local
fn xav_a64_v_ebits(arr: Val) -> i64 {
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
        0
    }
}

/// Return true when `idx` is a valid lane index for `ebits`-bit elements inside a 128-bit NEON register.
// local
fn xav_a64_v_lane_p(ebits: i64, idx: Val) -> bool {
    if al_truthy(&(fixnump(idx))) {
        (
            (idx >= 0) &&
            (idx <= {
                match ebits {
                    8 => {
                        15
                    }
                    16 => {
                        7
                    }
                    32 => {
                        3
                    }
                    64 => {
                        1
                    }
                    _ => {
                        -1
                    }
                }
            })
        )
    } else {
        None
    }
}

/// Return scaled byte alignment for a scaled AArch64 load/store mnemonic.
// local
fn xav_a64_mem_scale(op: Val) -> i64 {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("str-d") {
        8
    } else if __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("str-s") {
        4
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("ldrsh-x") {
        2
    } else if __xar_case_k == sym("ldr-q") || __xar_case_k == sym("str-q") {
        16
    } else {
        1
    }
}

/// Validate operands for AArch64 instruction group 1 (ALU, bitfield, select, scalar/vector memory).
// local
fn xav_a64_chk_inst_g1(ins: Vec<Val>, fn_name: String, idx: i64, op: Val) -> String {
    let n = xav_list_len(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") {
        let l = xav_i1(ins);
        if (!((n == 2) && (!l.is_none()))) {
            concat(fn_name, "@", idx.to_string(), ": invalid lbl")
        } else if al_truthy(&(fixnump(l))) {
            ""
        } else if (!stringp(l)) {
            concat(fn_name, "@", idx.to_string(), ": invalid lbl")
        } else if ((l == fn_name) && ((idx == 0) || (idx == 1))) {
            ""
        } else if (al_truthy(&(xav_a64_local_lbl_p(l))) &&
            (!al_truthy(&(xav_amir_rt_reserved_lbl_p(l)))) &&
            (!(al_truthy(&(xav_str_contains_p(l, "#")))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": forbidden AArch64 label definition outside local code namespaces: ", l)
        }
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) <= 65535) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 3)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid movw operand")
        }
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("tst-r") {
        if ((n == 3) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid 2-reg operand")
        }
    } else if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            (!(xav_i1(ins) == xav_i2(ins))) &&
            (!(xav_i1(ins) == xav_i3(ins)))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid stlxr operand")
        }
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("crc32cb") || __xar_case_k == sym("crc32ch") || __xar_case_k == sym("crc32cw") || __xar_case_k == sym("crc32cx") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-zip1-d") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid 3-reg operand")
        }
    } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= 0) &&
            (xav_i4(ins) <= 63)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid shifted 3-reg operand")
        }
    } else if __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 63)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid shifted cmp/tst operand")
        }
    } else if __xar_case_k == sym("msub") || __xar_case_k == sym("madd") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmsub-s") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i4(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid 4-reg operand")
        }
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("subs-i12") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 4095)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid imm12 operand")
        }
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") {
        if ((n == 3) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) <= 4095)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid cmp-i operand")
        }
    } else if __xar_case_k == sym("ccmp-i") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) <= 31) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 15) &&
            al_truthy(&(xav_a64_cc_p(xav_i4(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid ccmp-i operand")
        }
    } else if __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") {
        let lim = (if al_eq(op, sym("ror-i32")) { 31 } else { 63 });
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= lim)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid rotate operand")
        }
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_gpr30_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 63) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= 0) &&
            (xav_i4(ins) <= 63)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid logical bitmask operand (rd=31 writes sp)")
        }
    } else if __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 63) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= 0) &&
            (xav_i4(ins) <= 63)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid bitfield operand")
        }
    } else if __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) <= 63) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 63)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid tst-bm operand")
        }
    } else if __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("fcsel-d") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_cc_p(xav_i4(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid csel operand")
        }
    } else if __xar_case_k == sym("cset") {
        if ((n == 3) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_cc_p(xav_i2(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid cset operand")
        }
    } else {
        xav_a64_chk_inst_g2(ins, fn_name, idx, op, n)
    }
}

/// Validate operands for AArch64 instruction group 2 (loads/stores, pairs, branches, barriers, NEON).
// local
fn xav_a64_chk_inst_g2(ins: Vec<Val>, fn_name: String, idx: i64, op: Val, n: i64) -> String {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("stur-q") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= -256) &&
            (xav_i3(ins) <= 255)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid unscaled mem simm9 operand")
        }
    } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("str-q") {
        let sc = xav_a64_mem_scale(op);
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= al_wrap((4095 * sc))) &&
            (al_mod(xav_i3(ins), sc) == 0)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid scaled mem operand")
        }
    } else if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rq") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            ((xav_i4(ins) == 0) || (xav_i4(ins) == 1))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid reg-offset mem operand")
        }
    } else if __xar_case_k == sym("stp-pre") {
        if (!((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= -64) &&
            (xav_i4(ins) <= 63))) {
            concat(fn_name, "@", idx.to_string(), ": invalid stp-pre operand")
        } else if (!(xav_i3(ins) == 31)) {
            concat(fn_name, "@", idx.to_string(), ": forbidden stp-pre writeback on non-sp base x", xav_i3(ins).to_string())
        } else {
            ""
        }
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= -64) &&
            (xav_i4(ins) <= 63)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid stp pair operand")
        }
    } else if __xar_case_k == sym("ldp-post") {
        if (!((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            (!(xav_i1(ins) == xav_i2(ins))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= -64) &&
            (xav_i4(ins) <= 63))) {
            concat(fn_name, "@", idx.to_string(), ": invalid ldp-post operand")
        } else if (!(xav_i3(ins) == 31)) {
            concat(fn_name, "@", idx.to_string(), ": forbidden ldp-post writeback on non-sp base x", xav_i3(ins).to_string())
        } else {
            ""
        }
    } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            (!(xav_i1(ins) == xav_i2(ins))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= -64) &&
            (xav_i4(ins) <= 63)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid ldp pair operand")
        }
    } else if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
        if ((n == 2) && (!xav_i1(ins).is_none())) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": missing branch target")
        }
    } else if __xar_case_k == sym("bcond") {
        if ((n == 3) && al_truthy(&(xav_a64_cc_p(xav_i1(ins)))) && (!xav_i2(ins).is_none())) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid bcond operand")
        }
    } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
        if ((n == 3) && al_truthy(&(xav_a64_gpr30_p(xav_i1(ins)))) && (!xav_i2(ins).is_none())) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid cbz/cbnz operand")
        }
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_gpr30_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) <= 63) &&
            (!xav_i3(ins).is_none())) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid tbz/tbnz operand")
        }
    } else if __xar_case_k == sym("adr-lbl") {
        if ((n == 3) && al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) && (!xav_i2(ins).is_none())) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid adr-lbl operand")
        }
    } else if __xar_case_k == sym("adr-lbl-add") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_gpr30_p(xav_i1(ins)))) &&
            (!xav_i2(ins).is_none()) &&
            al_truthy(&(xav_a64_fx_p(xav_i3(ins)))) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) <= 7)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid adr-lbl-add operand")
        }
    } else if __xar_case_k == sym("adr-ldr-x") {
        if ((n == 3) && al_truthy(&(xav_a64_gpr30_p(xav_i1(ins)))) && (!xav_i2(ins).is_none())) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid adr-ldr-x operand")
        }
    } else if __xar_case_k == sym("adr-str-x") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_gpr30_p(xav_i2(ins)))) &&
            (!(xav_i1(ins) == xav_i2(ins))) &&
            (!xav_i3(ins).is_none())) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid adr-str-x operand")
        }
    } else if __xar_case_k == sym("br") || __xar_case_k == sym("blr") {
        if ((n == 2) && al_truthy(&(xav_a64_gpr30_p(xav_i1(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid indirect branch operand")
        }
    } else if __xar_case_k == sym("ret") || __xar_case_k == sym("nop") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") {
        if (n == 1) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": unexpected operand on nullary op")
        }
    } else if __xar_case_k == sym("align32") {
        if ((n == 1) && (idx == 0)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": align32 is only allowed at function entry (index 0)")
        }
    } else if __xar_case_k == sym("brk") {
        if ((n == 2) && al_truthy(&(xav_a64_fx_p(xav_i1(ins)))) && (xav_i1(ins) == 0)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid brk immediate")
        }
    } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-bsl") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_v_arr_p(op, xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i4(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON 3-reg operand")
        }
    } else if __xar_case_k == sym("v-eor") {
        if (((n == 5) &&
                al_truthy(&(xav_a64_v_arr_p(op, xav_i1(ins)))) &&
                al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
                al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
                al_truthy(&(xav_a64_reg31_p(xav_i4(ins))))) ||
            ((n == 4) &&
                al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
                al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
                al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON v-eor operand")
        }
    } else if __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-saddlp-s4") {
        if ((n == 3) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON 2-reg operand")
        }
    } else if __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-fsqrt") {
        if ((n == 4) &&
            al_truthy(&(xav_a64_v_arr_p(op, xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON 2-reg-arr operand")
        }
    } else if __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_v_arr_p(op, xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i4(ins)))) &&
            (xav_i4(ins) >= 1) &&
            (xav_i4(ins) <= xav_a64_v_ebits(xav_i1(ins)))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON shift operand")
        }
    } else if __xar_case_k == sym("v-dup-elt") {
        if ((n == 5) &&
            al_truthy(&(xav_a64_v_arr_p(op, xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i3(ins)))) &&
            al_truthy(&(xav_a64_v_lane_p(xav_a64_v_ebits(xav_i1(ins)), xav_i4(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON dup-elt operand")
        }
    } else if __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        let eb = {
            let __xar_case_k_2 = op;
            if __xar_case_k_2 == sym("v-umov-b") || __xar_case_k_2 == sym("v-smov-b") {
                8
            } else if __xar_case_k_2 == sym("v-umov-h") || __xar_case_k_2 == sym("v-smov-h") {
                16
            } else if __xar_case_k_2 == sym("v-dup-s") || __xar_case_k_2 == sym("v-umov-s") || __xar_case_k_2 == sym("v-smov-s") {
                32
            } else {
                64
            }
        };
        if ((n == 4) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_reg31_p(xav_i2(ins)))) &&
            al_truthy(&(xav_a64_v_lane_p(eb, xav_i3(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON lane operand")
        }
    } else if __xar_case_k == sym("v-movi0") {
        if ((n == 2) && al_truthy(&(xav_a64_reg31_p(xav_i1(ins))))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid NEON movi0 operand")
        }
    } else if __xar_case_k == sym("fmov-di") {
        if ((n == 3) &&
            al_truthy(&(xav_a64_reg31_p(xav_i1(ins)))) &&
            al_truthy(&(xav_a64_fx_p(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) <= 255)) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid fmov immediate operand")
        }
    } else {
        concat(fn_name, "@", idx.to_string(), ": unknown or disallowed AArch64 opcode: ", op.to_string())
    }
}

/// Validate one symbolic AArch64 instruction for privileged opcodes, standalone `brk`, and operand legality.
pub fn xav_a64_check_inst_op(ins: Val, fn_name: String, idx: i64, prev_trap_bl: bool, strict_p: bool, allow_priv: bool) -> String {
    if (!pairp(ins)) {
        concat(fn_name, "@", idx.to_string(), ": non-list AArch64 instruction")
    } else if al_truthy(&(xav_a64_d4a_priv_op_p(head(ins)))) {
        xav_a64_chk_d4a_op(ins, fn_name, idx, strict_p, allow_priv)
    } else if al_truthy(&(xav_a64_priv_op_p(head(ins)))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden privileged/system instruction: ", head(ins).to_string())
    } else if (al_eq(head(ins), sym("brk")) && (!al_truthy(&(prev_trap_bl)))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden standalone brk instruction outside trap stub")
    } else {
        xav_a64_chk_inst_g1(ins, fn_name, idx, head(ins))
    }
}

/// Return true when `lbl` names an intra-function local block or trampoline label.
pub fn xav_a64_local_lbl_p(lbl: Val) -> bool {
    if al_truthy(&(fixnump(lbl))) {
        true
    } else if (!stringp(lbl)) {
        None
    } else if ((lbl.len() >= 2) && al_truthy(&(string_eq_at(lbl, 0, ".L")))) {
        true
    } else if ((lbl.len() >= 5) &&
        (al_truthy(&(string_eq_at(lbl, 0, "xjta_"))) ||
            al_truthy(&(string_eq_at(lbl, 0, "xjtd_"))) ||
            al_truthy(&(string_eq_at(lbl, 0, "xjtb_"))))) {
        true
    } else {
        None
    }
}

/// Return true when `lbl` names a static data/table/closure object that must never be jumped or called directly.
// local
fn xav_a64_data_lbl_p(lbl: Val) -> bool {
    if (!stringp(lbl)) {
        None
    } else {
        al_or(
            xav_str_starts_with_p(lbl, "xjtbl_"),
            || al_or(
                xav_str_starts_with_p(lbl, "xstr_"),
                || al_or(
                    xav_str_starts_with_p(lbl, "xraw_"),
                    || al_or(
                        xav_str_starts_with_p(lbl, "xglb_"),
                        || al_or(
                            xav_str_starts_with_p(lbl, "xbig_"),
                            || al_or(
                                xav_str_starts_with_p(lbl, "xsym_"),
                                || al_or(
                                    xav_str_starts_with_p(lbl, "xquo_"),
                                    || al_or(
                                        xav_str_starts_with_p(lbl, "xf64_"),
                                        || al_or(
                                            xav_str_starts_with_p(lbl, "xclo_"),
                                            || al_or(
                                                xav_str_starts_with_p(lbl, "xrt_"),
                                                || al_or(xav_str_starts_with_p(lbl, "rt_clo_"), || xav_str_starts_with_p(lbl, "rt_acr_clo_"))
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
    }
}

/// Return true when `lbl` is a noreturn runtime trap or unwind label (never wildcarding `rt_sb_`, since
/// `rt_sandbox_tick` and `rt_sb_chk_cap` return normally).
pub fn xav_a64_trap_lbl_p(lbl: Val) -> bool {
    if stringp(lbl) {
        if (!(lbl == "rt_err_i64_msg")) {
            al_or(
                xav_trap_label_p(lbl),
                || al_or(
                    xav_str_starts_with_p(lbl, "rt_err_"),
                    || (
                        (lbl == "rt_sb_stack_err") ||
                        (
                            (lbl == "rt_sb_cap_err") ||
                            (
                                (lbl == "rt_sandbox_fuel_err") ||
                                (
                                    (lbl == "rt_prim_oob") ||
                                    (
                                        (lbl == "rt_div_zero") ||
                                        (
                                            (lbl == "rt_fx_ovf") ||
                                            (
                                                (lbl == "rt_type_err") ||
                                                (
                                                    (lbl == "rt_gc_oom") ||
                                                    (
                                                        (lbl == "rt_fatal_str") ||
                                                        (
                                                            (lbl == "rt_bad_ret") ||
                                                            ((lbl == "rt_error") || ((lbl == "rt_b_error") || (lbl == "rt_unwind_return")))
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Check call/tail-branch target `tgt` against Tier A (defined function entries, callable `rt_*`, or externally
/// callable entries xav-env-ext-call-p) and Tier B (`--strict-unpriv`) runtime/module policies.
pub fn xav_a64_target_policy_err(tgt: Val, fn_entries: XaiStrSet, strict_p: bool, fn_name: String, idx: i64) -> String {
    if (!stringp(tgt)) {
        concat(fn_name, "@", idx.to_string(), ": invalid non-string external target: ", tgt.to_string())
    } else if al_truthy(&(xav_a64_data_lbl_p(tgt))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden transfer to data/closure label: ", tgt)
    } else if al_truthy(&(xav_str_starts_with_p(tgt, "rt_"))) {
        if (xav_amir_vec_scratch_size(tgt) > 0) {
            concat(fn_name, "@", idx.to_string(), ": x86-64-only scratch helper on AArch64: ", tgt)
        } else if (tgt == "rt_x64_wr_slow") {
            concat(fn_name, "@", idx.to_string(), ": x86-64-only helper on AArch64: ", tgt)
        } else if (!al_truthy(&(xav_amir_rt_callable_p(tgt)))) {
            concat(fn_name, "@", idx.to_string(), ": non-user-callable runtime routine: ", tgt)
        } else if (al_truthy(&(strict_p)) && (!al_truthy(&(xav_amir_rt_strict_unpriv_p(tgt))))) {
            concat(fn_name, "@", idx.to_string(), ": forbidden effectful runtime routine under --strict-unpriv: ", tgt)
        } else {
            ""
        }
    } else if fn_entries.contains_key(tgt) {
        ""
    } else if al_truthy(&(strict_p)) {
        concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit call/jump under --strict-unpriv: ", tgt)
    } else if (!al_truthy(&(xav_env_ext_call_p(tgt)))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit call/jump to non-exported label: ", tgt)
    } else {
        ""
    }
}

/// Check `adr-lbl` / `adr-lbl-add` target `lbl` against Tier A/B closure and cross-unit policies, and (both tiers)
/// reject runtime data, trampoline, or internal labels other than static closures and user-callable routines (the
/// address of a runtime cell such as `rt_sa_main_tc` would hand MIR an untracked thread-context alias).
// local
fn xav_a64_adr_policy_err(lbl: Val, fn_entries: XaiStrSet, local_lbls: XaiStrSet, strict_p: bool, fn_name: String, idx: i64) -> String {
    if (!stringp(lbl)) {
        if (al_truthy(&(fixnump(lbl))) && local_lbls.contains_key(xav_lbl_key(lbl))) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": adr-lbl references undefined local label: ", lbl.to_string())
        }
    } else if al_truthy(&(xav_a64_local_lbl_p(lbl))) {
        if local_lbls.contains_key(lbl) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": adr-lbl references undefined local label: ", lbl)
        }
    } else if (al_truthy(&(xav_amir_rt_reserved_lbl_p(lbl))) ||
        al_truthy(&(xav_amir_rt_tramp_code_lbl_p(lbl)))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden adr-lbl of runtime or trampoline label: ", lbl)
    } else if (al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))) &&
        (!al_truthy(&(xav_a64_clo_lbl_p(lbl)))) &&
        ((!al_truthy(&(xav_amir_rt_callable_p(lbl)))) ||
            (xav_amir_vec_scratch_size(lbl) > 0) ||
            (lbl == "rt_x64_wr_slow"))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden adr-lbl of runtime data or internal label: ", lbl)
    } else if (al_truthy(&(strict_p)) && (!al_truthy(&(xav_amir_clo_strict_unpriv_p(lbl))))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden adr-lbl of effectful builtin closure under --strict-unpriv: ", lbl)
    } else if ((al_truthy(&(xav_amir_user_ns_p(lbl, "xfn_"))) || al_truthy(&(xav_amir_user_ns_p(lbl, "xfn:")))) &&
        (!fn_entries.contains_key(lbl))) {
        if al_truthy(&(strict_p)) {
            concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit code address under --strict-unpriv: ", lbl)
        } else if (!al_truthy(&(xav_env_ext_call_p(lbl)))) {
            concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit adr-lbl of non-exported code label: ", lbl)
        } else {
            ""
        }
    } else {
        ""
    }
}

/// Check the `adr-ldr-x` (PC-relative load) label: only static value cells (module data, `rt_val_*`) may be read, never
/// a local or function code label, a jump table, or another runtime cell (e.g. the thread-context pointer
/// `rt_sa_main_tc`, which would escape TC provenance tracking).
// local
fn xav_a64_adr_ldr_policy_err(lbl: Val, fn_entries: XaiStrSet, fn_name: String, idx: i64) -> String {
    if (!stringp(lbl)) {
        concat(fn_name, "@", idx.to_string(), ": forbidden adr-ldr-x of local code label: ", lbl.to_string())
    } else if (al_truthy(&(xav_a64_local_lbl_p(lbl))) ||
        fn_entries.contains_key(lbl) ||
        al_truthy(&(xav_amir_user_ns_p(lbl, "xfn_"))) ||
        al_truthy(&(xav_amir_user_ns_p(lbl, "xfn:"))) ||
        al_truthy(&(xav_amir_user_ns_p(lbl, "xjtbl_"))) ||
        al_truthy(&(xav_amir_rt_tramp_code_lbl_p(lbl)))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden adr-ldr-x of code or jump-table label: ", lbl)
    } else if (al_truthy(&(xav_amir_rt_reserved_lbl_p(lbl))) ||
        (al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))) &&
            (!(al_truthy(&(xav_str_starts_with_p(lbl, "rt_val_"))))))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden adr-ldr-x of runtime cell: ", lbl)
    } else {
        ""
    }
}

/// True when `adr-ldr-x` label `lbl` names a cell holding a tagged Alien value (module global `xglb_*`, interned symbol
/// `xsym_*`, quoted constant `xq_*`, bignum `xbig_*`, runtime constant `rt_val_*`), not raw constant-pool bits.
// local
fn xav_a64_value_cell_lbl_p(lbl: Val) -> bool {
    if stringp(lbl) {
        al_or(
            xav_str_starts_with_p(lbl, "xglb_"),
            || al_or(
                xav_str_starts_with_p(lbl, "xsym_"),
                || al_or(
                    xav_str_starts_with_p(lbl, "xq_"),
                    || al_or(xav_str_starts_with_p(lbl, "xbig_"), || xav_str_starts_with_p(lbl, "rt_val_"))
                )
            )
        )
    } else {
        None
    }
}

/// Return the bitmask of GPRs `0..30` written by `ins` (excluding `sp=31`, including `stp-pre`/`ldp-post` base
/// writeback and `bl`/`blr` caller-saved `x0..x17` + `x30`).
// local
fn xav_a64_gpr_write_mask(ins: Vec<Val>) -> i64 {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("add-i") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movz") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("cset") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("movk") || __xar_case_k == sym("csel") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("movn") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") {
        let r1 = xav_i1(ins);
        if (al_truthy(&(fixnump(r1))) && (r1 >= 0) && (r1 < 31)) {
            xav_bit(r1)
        } else {
            0
        }
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("lbl") || __xar_case_k == sym("bcond") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("b") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
        0
    } else if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") {
        (262143 | xav_bit(30))
    } else if __xar_case_k == sym("ldp-off") {
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        ((if (r1 < 31) { xav_bit(r1) } else { 0 }) | (if (r2 < 31) { xav_bit(r2) } else { 0 }))
    } else if __xar_case_k == sym("stp-pre") {
        let rb = xav_i3(ins);
        if (rb < 31) {
            xav_bit(rb)
        } else {
            0
        }
    } else if __xar_case_k == sym("ldp-post") {
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let rb = xav_i3(ins);
        ((if (r1 < 31) { xav_bit(r1) } else { 0 }) | ((if (r2 < 31) { xav_bit(r2) } else { 0 }) | (if (rb < 31) { xav_bit(rb) } else { 0 })))
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("br") || __xar_case_k == sym("nop") || __xar_case_k == sym("align32") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("msr-sysreg") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("tlbi-aside1is") || __xar_case_k == sym("tlbi-vae1is") || __xar_case_k == sym("msr-daifset") || __xar_case_k == sym("msr-daifclr") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-zip1-d") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") {
        0
    } else if __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") {
        262143
    } else if __xar_case_k == sym("adr-str-x") {
        let r2 = xav_i2(ins);
        if (r2 < 31) {
            xav_bit(r2)
        } else {
            0
        }
    } else if __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") {
        let rs = xav_i1(ins);
        if (rs < 31) {
            xav_bit(rs)
        } else {
            0
        }
    } else if __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        let rt = xav_i2(ins);
        if (rt < 31) {
            xav_bit(rt)
        } else {
            0
        }
    } else {
        let r1 = xav_i1(ins);
        if (al_truthy(&(fixnump(r1))) && (r1 >= 0) && (r1 < 31)) {
            xav_bit(r1)
        } else {
            0
        }
    }
}

/// Return bitmask `(1 << r)` for GPR `r`, including bit 31 only when `sp-p` is true (`reg 31` is SP, not XZR).
// local
fn xav_a64_reg_bit(r: i64, sp_p: bool) -> i64 {
    if ((r < 0) || (r > 31)) {
        0
    } else if (r == 31) {
        if al_truthy(&(sp_p)) {
            xav_bit(31)
        } else {
            0
        }
    } else {
        xav_bit(r)
    }
}

/// Return the bitmask of GPR value-source operands read by `ins` (excluding memory base registers on loads/stores,
/// and distinguishing `reg 31` = SP vs XZR per opcode matching `xa-be-a64-inst-word`).
// local
fn xav_a64_gpr_val_read_mask(ins: Vec<Val>) -> i64 {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("lbl") || __xar_case_k == sym("bl") || __xar_case_k == sym("bcond") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("b") || __xar_case_k == sym("ret") || __xar_case_k == sym("cset") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("brk") {
        0
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("sub-i") {
        xav_a64_reg_bit(xav_i2(ins), true)
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") {
        xav_a64_reg_bit(xav_i2(ins), None)
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("csel") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") {
        (xav_a64_reg_bit(xav_i2(ins), None) | xav_a64_reg_bit(xav_i3(ins), None))
    } else if __xar_case_k == sym("stp-off") {
        (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("msr-sysreg") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("tlbi-aside1is") || __xar_case_k == sym("tlbi-vae1is") {
        xav_a64_reg_bit(xav_i1(ins), None)
    } else if __xar_case_k == sym("cmp-i") {
        xav_a64_reg_bit(xav_i1(ins), true)
    } else if __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") {
        15
    } else if __xar_case_k == sym("nop") || __xar_case_k == sym("align32") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("movn") || __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("msr-daifset") || __xar_case_k == sym("msr-daifclr") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-zip1-d") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") {
        0
    } else if __xar_case_k == sym("movk") {
        xav_a64_reg_bit(xav_i1(ins), None)
    } else if __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("subs-i12") {
        xav_a64_reg_bit(xav_i2(ins), true)
    } else if __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") {
        (xav_a64_reg_bit(xav_i2(ins), true) | xav_a64_reg_bit(xav_i3(ins), None))
    } else if __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") {
        xav_a64_reg_bit(xav_i1(ins), true)
    } else if __xar_case_k == sym("cmp-sp") {
        (xav_a64_reg_bit(xav_i1(ins), true) | xav_a64_reg_bit(xav_i2(ins), None))
    } else if __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") {
        xav_a64_reg_bit(xav_i2(ins), None)
    } else if __xar_case_k == sym("v-dup-gpr") {
        xav_a64_reg_bit(xav_i3(ins), None)
    } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("crc32cb") || __xar_case_k == sym("crc32ch") || __xar_case_k == sym("crc32cw") || __xar_case_k == sym("crc32cx") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") {
        (xav_a64_reg_bit(xav_i2(ins), None) | xav_a64_reg_bit(xav_i3(ins), None))
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        (xav_a64_reg_bit(xav_i2(ins), None) | (xav_a64_reg_bit(xav_i3(ins), None) | xav_a64_reg_bit(xav_i4(ins), None)))
    } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    } else if __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("br") || __xar_case_k == sym("blr") || __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
        xav_a64_reg_bit(xav_i1(ins), None)
    } else if __xar_case_k == sym("stp-pre") {
        (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    } else if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
        xav_a64_reg_bit(xav_i2(ins), None)
    } else if __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") {
        (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    } else if __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        xav_a64_reg_bit(xav_i1(ins), None)
    } else {
        0
    }
}

/// Construct a 32-slot AArch64 abstract state vector:
///   0:sp-off 1:framed 2:fp-saved 3:fp-off 4:cs-dirty (bits 0..6 x19..x25, 7..14 d8..d15)
///   5:cs-saves (keys 19..25 GPR, 108..115 d8..d15) 6:ubnds 7:um 8:hp-pre 9:hp-cand 10:hp-rem 11:clo-m 12:clofn-m
///   13:consts 14:tc-ptrs 15:stk-ptrs 16:unk-m 17:ctop-m 18:ccand-m 19:crec-m
///   20:flags 21:x9-save-sp (0 when unsaved, else exact negative sp-off of saved x9)
///   22:elig-m (closure-eligible GPRs) 23:eslots (stack words: bit 1 eligible, bit 2 static-address tainted, bit 4
///      a spilled dead scratch register, xav-a64-dead-spill-p)
///   24:tcf (TC words written here: bit 1 forged / not eligible, bit 2 static-address tainted)
///   25:sa-m (GPRs holding or derived from a static label address)
///   26:hstk (own installed catch handlers: nil never installed, (h (blk sp fp) ...) innermost first, or unk)
///   27:ftop-m (GPRs holding the current catch top, loaded from [x28 + 208] since the last catch-top store or call)
///   28:fsa-m (FP/SIMD registers v0..v31 holding bits derived from a static label address)
///   29:fuel-m (sandbox fuel copies, xav-a64-step-fuel: bits 0..29 x0..x29 equal [x28 + 328], bits 30..59 x0..x29
///      hold it minus a positive immediate)
///   30:env-w (closure-environment identity, xav-a64-step-env: bits 0..28 Q (x0..x28 other than x9 known bit-identical
///      to x9), bits 29..57 WR (clofn-m code words of a guarded closure bit-identical to the current x9), bit 58 EN (x9
///      still holds the closure an x9 reader was entered with, xav-a64-env-en-p)) 31:hdlv (xav-a64-hdlv-post)
///   32:us (allocated but unwritten stack bytes as ascending disjoint entry-SP-relative `(lo . hi)` ranges, xav-a64-step-us)
///   33:cd-m (call-clobbered-dead GPR bitmask for x0..x30, mirroring x86-64 slot 13, xav-a64-step-cd)
///   flags (20): 1 after rt_alloc, 2 x9 verified non-null catch top, 4 x9 spilled, 8 catch top proven null (ztop), 16 mv-marker cleared
// local
fn xav_a64_mk_st(sp_off: i64, framed: Val, fp_saved: Val, fp_off: i64, cs_dirty: i64, cs_saves: XaiIntIntMap, ubnds: XaiIntIntMap, um: i64, hp_pre: XaiIntIntMap, hp_cand: i64, hp_rem: i64, clo_m: i64, clofn_m: i64, consts: XaiIntIntMap, tc_ptrs: XaiIntIntMap, stk_ptrs: XaiIntIntMap, unk_m: i64, ctop_m: i64, ccand_m: i64, crec_m: i64, flags: i64, x9_save_sp: i64, elig_m: i64, eslots: XaiIntIntMap, tcf: XaiIntIntMap, sa_m: i64, hstk: Val, ftop_m: i64, fsa_m: i64, fuel_m: i64, env_w: i64, hdlv: i64, us: Val, cd_m: i64) -> Vec<Val> {
    vec![
        sp_off,
        framed,
        fp_saved,
        fp_off,
        cs_dirty,
        cs_saves,
        ubnds,
        um,
        hp_pre,
        hp_cand,
        hp_rem,
        clo_m,
        clofn_m,
        consts,
        tc_ptrs,
        stk_ptrs,
        unk_m,
        ctop_m,
        ccand_m,
        crec_m,
        flags,
        x9_save_sp,
        elig_m,
        eslots,
        tcf,
        sa_m,
        hstk,
        ftop_m,
        fsa_m,
        fuel_m,
        env_w,
        hdlv,
        us,
        cd_m
    ]
}

/// Return the initial AArch64 entry state (sp-off=0, unframed, all callee-saved clean, x28 -> TC+0, only the
/// parameter registers x0..x7 closure-eligible).
// local
fn xav_a64_entry_st() -> Vec<Val> {
    xav_a64_mk_st(0, None, None, 0, 0, HashMap::new(), HashMap::new(), 0, HashMap::new(), 0, 0, 0, 0, HashMap::new(), map_put(HashMap::new(), 28, 0), HashMap::new(), 0, 0, 0, 0, 31744, 0, 255, HashMap::new(), HashMap::new(), 0, None, 0, 0, 0, 0, 0, None, 0)
}

/// True when catch-handler stack `h` may hold a record this function installed (or is unknown), so the frame must not
/// be left and a potential throw reaches one of its handlers.
// local
fn xav_a64_hstk_live_p(h: Val) -> bool {
    (al_eq(h, sym("unk")) || (pairp(h) && pairp(tail(h))))
}

/// Merge two catch-handler stacks at a CFG join: equal stacks stay, two empty ones become installed-before `(h)`, and
/// any other pair is a mismatch (`unk`, which the caller rejects).
// local
fn xav_a64_hstk_merge(a: Val, b: Val) -> Val {
    if (a == b) {
        a
    } else if ((!al_truthy(&(xav_a64_hstk_live_p(a)))) && (!al_truthy(&(xav_a64_hstk_live_p(b))))) {
        vec![sym("h")]
    } else {
        sym("unk")
    }
}

/// Intersect two `int -> int` maps keeping only keys mapped to the exact same value on both sides.
// local
fn xav_a64_map_eq_inter_loop(ks: XaiIntList, a: XaiIntIntMap, b: XaiIntIntMap, acc: XaiIntIntMap) -> XaiIntIntMap {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if (b.contains_key(k) && (a.get(k) == b.get(k))) {
            xav_a64_map_eq_inter_loop(tail(ks), a, b, map_put(acc, k, a.get(k)))
        } else {
            xav_a64_map_eq_inter_loop(tail(ks), a, b, acc)
        }
    }
}

/// Compare two `int -> int` maps by pointer identity, length, then entries (every entry of `a` in `b` with the same
/// value: an unordered map-fold, so no sorted key list is built).
// local
fn xav_a64_imap_eq_p(a: XaiIntIntMap, b: XaiIntIntMap) -> bool {
    if al_eq(a, b) {
        true
    } else if (!(a.len() == b.len())) {
        None
    } else if (a.len() == 0) {
        true
    } else {
        al_map_fold((|acc: bool, k: i64, v| -> bool {
            (if al_truthy(&(acc)) { (b.contains_key(k) && (v == b.get(k))) } else { None })
        }), true, a)
    }
}

/// Merge two AArch64 unsigned upper-bound maps (`r in 0..30`, bitmask `um`), keeping `max` on common regs.
// local
fn xav_a64_ubnd_merge_loop(ks: XaiIntList, u1: XaiIntIntMap, u2: XaiIntIntMap, acc: XaiIntIntMap, am: i64) -> (XaiIntIntMap, i64) {
    if ks.is_none() {
        (acc, am)
    } else {
        let r = head(ks);
        if u2.contains_key(r) {
            let v1 = u1.get(r);
            let v2 = u2.get(r);
            if ((!(v1 == v2)) && ((v1 >= 2147483648) || (v2 >= 2147483648))) {
                xav_a64_ubnd_merge_loop(tail(ks), u1, u2, acc, am)
            } else {
                xav_a64_ubnd_merge_loop(tail(ks), u1, u2, map_put(acc, r, (if (v2 > v1) { v2 } else { v1 })), (am | xav_bit(r)))
            }
        } else {
            xav_a64_ubnd_merge_loop(tail(ks), u1, u2, acc, am)
        }
    }
}

/// Delete every GPR in 31-bit mask `kill` from an `int -> int` map.
// local
fn xav_a64_del_mask_loop(m: XaiIntIntMap, kill: i64, r: i64) -> XaiIntIntMap {
    if ((kill == 0) || (m.len() == 0)) {
        m
    } else if ((kill & 1) == 0) {
        xav_a64_del_mask_loop(m, (kill >> 1), al_wrap((r + 1)))
    } else {
        xav_a64_del_mask_loop(map_del(m, r), (kill >> 1), al_wrap((r + 1)))
    }
}

/// Clear bitmask `kill` from `(ubnds, um)` for GPRs `0..30`.
// local
fn xav_a64_ubnd_kill(ubnds: XaiIntIntMap, um: i64, kill: i64) -> (XaiIntIntMap, i64) {
    let k = (um & kill);
    if (k == 0) {
        (ubnds, um)
    } else {
        (xav_a64_del_mask_loop(ubnds, k, 0), (um & (k ^ 2147483647)))
    }
}

/// Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`).
// local
fn xav_a64_ubnd_tighten(ubnds: XaiIntIntMap, um: i64, r: i64, u: i64) -> (XaiIntIntMap, i64) {
    if ((r < 0) || (r >= 31) || (u <= 0)) {
        (ubnds, um)
    } else {
        let bit = xav_bit(r);
        if (!((um & bit) == 0)) {
            if (u < ubnds.get(r)) {
                (map_put(ubnds, r, u), um)
            } else {
                (ubnds, um)
            }
        } else {
            (map_put(ubnds, r, u), (um | bit))
        }
    }
}

/// Exact structural equality of two AArch64 abstract states.
// local
fn xav_a64_st_eq_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    if al_eq(a, b) {
        true
    } else {
        if (al_at(a, 0) == al_at(b, 0)) {
            if al_eq(al_at(a, 1), al_at(b, 1)) {
                if al_eq(al_at(a, 2), al_at(b, 2)) {
                    if (al_at(a, 3) == al_at(b, 3)) {
                        if (al_at(a, 4) == al_at(b, 4)) {
                            if (al_at(a, 7) == al_at(b, 7)) {
                                if (al_at(a, 9) == al_at(b, 9)) {
                                    if (al_at(a, 10) == al_at(b, 10)) {
                                        if (al_at(a, 11) == al_at(b, 11)) {
                                            if (al_at(a, 12) == al_at(b, 12)) {
                                                if (al_at(a, 16) == al_at(b, 16)) {
                                                    if (al_at(a, 17) == al_at(b, 17)) {
                                                        if (al_at(a, 18) == al_at(b, 18)) {
                                                            if (al_at(a, 19) == al_at(b, 19)) {
                                                                if (al_at(a, 20) == al_at(b, 20)) {
                                                                    if (al_at(a, 21) == al_at(b, 21)) {
                                                                        if (al_at(a, 22) == al_at(b, 22)) {
                                                                            if (al_at(a, 25) == al_at(b, 25)) {
                                                                                if (al_eq(al_at(a, 26), al_at(b, 26)) || (al_at(a, 26) == al_at(b, 26))) {
                                                                                    if (al_at(a, 27) == al_at(b, 27)) {
                                                                                        if (al_at(a, 28) == al_at(b, 28)) {
                                                                                            if (al_at(a, 29) == al_at(b, 29)) {
                                                                                                if (al_at(a, 30) == al_at(b, 30)) {
                                                                                                    if (al_at(a, 31) == al_at(b, 31)) {
                                                                                                        if (al_at(a, 33) == al_at(b, 33)) {
                                                                                                            if (al_eq(al_at(a, 32), al_at(b, 32)) || (al_at(a, 32) == al_at(b, 32))) {
                                                                                                                if al_truthy(&(if al_eq(al_at(a, 23), al_at(b, 23)) {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        xav_a64_imap_eq_p(al_at(a, 23), al_at(b, 23))
                                                                                                                    })) {
                                                                                                                    if al_truthy(&(if al_eq(al_at(a, 24), al_at(b, 24)) {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            xav_a64_imap_eq_p(al_at(a, 24), al_at(b, 24))
                                                                                                                        })) {
                                                                                                                        if al_truthy(&(if al_eq(al_at(a, 5), al_at(b, 5)) {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                xav_a64_imap_eq_p(al_at(a, 5), al_at(b, 5))
                                                                                                                            })) {
                                                                                                                            if al_truthy(&(if al_eq(al_at(a, 6), al_at(b, 6)) {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    xav_a64_imap_eq_p(al_at(a, 6), al_at(b, 6))
                                                                                                                                })) {
                                                                                                                                if al_truthy(&(if al_eq(al_at(a, 8), al_at(b, 8)) {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        xav_a64_imap_eq_p(al_at(a, 8), al_at(b, 8))
                                                                                                                                    })) {
                                                                                                                                    if al_truthy(&(if al_eq(al_at(a, 13), al_at(b, 13)) {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            xav_a64_imap_eq_p(al_at(a, 13), al_at(b, 13))
                                                                                                                                        })) {
                                                                                                                                        if al_truthy(&(if al_eq(al_at(a, 14), al_at(b, 14)) {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                xav_a64_imap_eq_p(al_at(a, 14), al_at(b, 14))
                                                                                                                                            })) {
                                                                                                                                            if al_eq(al_at(a, 15), al_at(b, 15)) {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                xav_a64_imap_eq_p(al_at(a, 15), al_at(b, 15))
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

/// Collect bitmask of keys in `ks` that are missing from `other`, for union tainting at CFG merge.
// local
fn xav_a64_ptr_only_b_loop(ks: XaiIntList, other: XaiIntIntMap, unk: i64) -> i64 {
    if ks.is_none() {
        unk
    } else {
        let k = head(ks);
        xav_a64_ptr_only_b_loop(tail(ks), other, (if other.contains_key(k) { unk } else { (unk | xav_bit(k)) }))
    }
}

/// Merge two `tc-ptrs` or `stk-ptrs` maps over their key UNION: identical offsets stay exact; one-sided or
/// disagreeing keys are tainted into `unk` (with `crec-keep` masking registers proven valid catch records on both edges).
// local
fn xav_a64_ptr_merge_a(ks: XaiIntList, a: XaiIntIntMap, b: XaiIntIntMap, crec_keep: i64, acc: XaiIntIntMap, unk: i64) -> (XaiIntIntMap, i64) {
    if ks.is_none() {
        (acc, unk)
    } else {
        let k = head(ks);
        if (b.contains_key(k) && (a.get(k) == b.get(k))) {
            xav_a64_ptr_merge_a(tail(ks), a, b, crec_keep, map_put(acc, k, a.get(k)), unk)
        } else if (!((crec_keep & xav_bit(k)) == 0)) {
            xav_a64_ptr_merge_a(tail(ks), a, b, crec_keep, acc, unk)
        } else {
            xav_a64_ptr_merge_a(tail(ks), a, b, crec_keep, acc, (unk | xav_bit(k)))
        }
    }
}

/// Collect bitmask of GPRs mapped to exact catch-record base offset `8704` in `tc-ptrs`.
// local
fn xav_a64_tc_crec_mask(ks: XaiIntList, tc: XaiIntIntMap, acc: i64) -> i64 {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xav_a64_tc_crec_mask(tail(ks), tc, (if (tc.get(k) == 8704) { (acc | xav_bit(k)) } else { acc }))
    }
}

/// Merge two AArch64 abstract states at a CFG join; fails closed when stack depth or frame status disagrees.
// local
fn xav_a64_st_merge(a: Vec<Val>, b: Vec<Val>, fn_name: String, blk: i64) -> (bool, Vec<Val>, String) {
    if (!((al_at(a, 0) == al_at(b, 0)) &&
        al_eq(al_at(a, 1), al_at(b, 1)) &&
        al_eq(al_at(a, 2), al_at(b, 2)) &&
        (al_at(a, 3) == al_at(b, 3)))) {
        (None, a, concat(fn_name, "@B", blk.to_string(), ": stack/frame mismatch at CFG merge (sp=", (al_at(a, 0)).to_string(), " vs ", (al_at(b, 0)).to_string(), ", framed=", (al_at(a, 1)).to_string(), " vs ", (al_at(b, 1)).to_string(), ")"))
    } else if al_truthy(&(xav_a64_st_eq_p(a, b))) {
        (true, a, "")
    } else if al_eq(xav_a64_hstk_merge(al_at(a, 26), al_at(b, 26)), sym("unk")) {
        (None, a, concat(fn_name, "@B", blk.to_string(), ": catch handler stack mismatch at CFG merge"))
    } else {
        let (nu, num) = (if al_eq(al_at(a, 6), al_at(b, 6)) { (al_at(a, 6), al_at(a, 7)) } else { (if ((al_at(a, 7) & al_at(b, 7)) == 0) { (HashMap::new(), 0) } else { xav_a64_ubnd_merge_loop(map_keys(al_at(a, 6)), al_at(a, 6), al_at(b, 6), HashMap::new(), 0) }) });
        let crec_a = (al_at(a, 19) | if ((al_at(a, 20) & 8) == 0) {
            0
        } else {
            xav_a64_tc_crec_mask(map_keys(al_at(a, 14)), al_at(a, 14), 0)
        });
        let crec_b = (al_at(b, 19) | if ((al_at(b, 20) & 8) == 0) {
            0
        } else {
            xav_a64_tc_crec_mask(map_keys(al_at(b, 14)), al_at(b, 14), 0)
        });
        let ncrec = (crec_a & crec_b);
        let not_crec = (ncrec ^ 2147483647);
        let diff_bm = (((al_at(a, 17) ^ al_at(b, 17)) | ((al_at(a, 18) ^ al_at(b, 18)) | (crec_a ^ crec_b))) & not_crec);
        let unk0 = (((al_at(a, 16) | al_at(b, 16)) & not_crec) | diff_bm);
        let (ntc, unk1b) = if al_eq(al_at(a, 14), al_at(b, 14)) {
    (al_at(a, 14), (unk0 & not_crec))
} else {
    {
        let (ntc0, unk1) = xav_a64_ptr_merge_a(map_keys(al_at(a, 14)), al_at(a, 14), al_at(b, 14), ncrec, HashMap::new(), unk0);
        (ntc0, (xav_a64_ptr_only_b_loop(map_keys(al_at(b, 14)), al_at(a, 14), unk1) & not_crec))
    }
};
        let (nstk, unk3) = if al_eq(al_at(a, 15), al_at(b, 15)) {
    (al_at(a, 15), unk1b)
} else {
    {
        let (nstk0, unk2) = xav_a64_ptr_merge_a(map_keys(al_at(a, 15)), al_at(a, 15), al_at(b, 15), 0, HashMap::new(), unk1b);
        (nstk0, xav_a64_ptr_only_b_loop(map_keys(al_at(b, 15)), al_at(a, 15), unk2))
    }
};
        let cs_saves = (if al_eq(al_at(a, 5), al_at(b, 5)) { al_at(a, 5) } else { (if (((al_at(a, 5)).len() == 0) || ((al_at(b, 5)).len() == 0)) { HashMap::new() } else { xav_a64_map_eq_inter_loop(map_keys(al_at(a, 5)), al_at(a, 5), al_at(b, 5), HashMap::new()) }) });
        let hp_pre = xav_a64_hp_pre_merge(al_at(a, 8), al_at(b, 8));
        let consts0 = (if al_eq(al_at(a, 13), al_at(b, 13)) { al_at(a, 13) } else { (if (((al_at(a, 13)).len() == 0) || ((al_at(b, 13)).len() == 0)) { HashMap::new() } else { xav_a64_map_eq_inter_loop(map_keys(al_at(a, 13)), al_at(a, 13), al_at(b, 13), HashMap::new()) }) });
        let consts = xav_a64_merge_disc_consts(
            consts0,
            al_at(a, 13),
            al_at(b, 13),
            al_at(a, 23),
            al_at(b, 23),
            al_at(a, 25),
            al_at(b, 25)
        );
        let hp_rem = (if (al_at(a, 10) < al_at(b, 10)) { al_at(a, 10) } else { al_at(b, 10) });
        let same_x9s = ((al_at(a, 21) < 0) && (al_at(a, 21) == al_at(b, 21)));
        let nx9s = (if al_truthy(&(same_x9s)) { al_at(a, 21) } else { 0 });
        let nflags = xav_a64_flags_merge(al_at(a, 20), al_at(b, 20), same_x9s);
        let (nelig, neslots, ntcf) = xav_a64_elig_merge(a, b);
        (true, xav_a64_mk_st(al_at(a, 0), al_at(a, 1), al_at(a, 2), al_at(a, 3), (al_at(a, 4) | al_at(b, 4)), cs_saves, nu, num, hp_pre, (al_at(a, 9) & al_at(b, 9)), hp_rem, (al_at(a, 11) & al_at(b, 11)), (al_at(a, 12) & al_at(b, 12)), consts, ntc, nstk, unk3, (al_at(a, 17) & al_at(b, 17)), (al_at(a, 18) & al_at(b, 18)), ncrec, nflags, nx9s, nelig, neslots, ntcf, (al_at(a, 25) | al_at(b, 25)), xav_a64_hstk_merge(al_at(a, 26), al_at(b, 26)), (al_at(a, 27) & al_at(b, 27)), (al_at(a, 28) | al_at(b, 28)), (al_at(a, 29) & al_at(b, 29)), (al_at(a, 30) & al_at(b, 30)), xav_a64_hdlv_merge(a, b), xav_us_union(al_at(a, 32), al_at(b, 32)), (al_at(a, 33) | al_at(b, 33))), "")
    }
}

/// Return true when byte span `[elo, ehi)` is completely contained within audited public writable Thread-Context
/// (`x28`) slots (Appendix B of docs/AIR.md: 200=extra-argc, 208=catch-top, 216=mv-count, 224=mv-marker,
/// 232..263=mv-roots, 328=sandbox-fuel, 512..8703=extra-args [zero control/cap fields], 8704..8735=initial
/// catch frame; FFI slots 70016/70024/70056 forbidden under --strict-unpriv). Rejects wide stores spilling out.
// local
fn xav_a64_tc_store_span_ok_p(elo: i64, ehi: i64, strict_p: bool) -> bool {
    let w = al_wrap((ehi - elo));
    (
        (
            (w == 8) &&
            (
                (elo == 200) ||
                (
                    (elo == 208) ||
                    (
                        (elo == 216) ||
                        (
                            (elo == 224) ||
                            (
                                (elo == 328) ||
                                ((!al_truthy(&(strict_p))) && ((elo == 70016) || ((elo == 70024) || (elo == 70056))))
                            )
                        )
                    )
                )
            )
        ) ||
        (
            ((elo >= 232) && ((ehi <= 264) && ((elo & 7) == 0))) ||
            (
                ((elo >= 512) && ((ehi <= 8704) && ((elo & 7) == 0))) ||
                ((elo >= 8704) && ((ehi <= 8736) && ((elo & 7) == 0)))
            )
        )
    )
}

/// Compute `[lo, hi)` byte bounds of a memory store relative to its base register, or `(values nil -1 0 0)`.
// local
fn xav_a64_store_span(ins: Vec<Val>) -> (bool, i64, i64, i64) {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 8)))
    } else if __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 4)))
    } else if __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 2)))
    } else if __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 1)))
    } else if __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 16)))
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") {
        let o = al_wrap((8 * xav_i4(ins)));
        (true, xav_i3(ins), o, al_wrap((o + 16)))
    } else if __xar_case_k == sym("stp-q-off") {
        let o = al_wrap((16 * xav_i4(ins)));
        (true, xav_i3(ins), o, al_wrap((o + 32)))
    } else if __xar_case_k == sym("stp-pre") {
        let o = al_wrap((8 * xav_i4(ins)));
        (true, xav_i3(ins), o, al_wrap((o + 16)))
    } else {
        (None, -1, 0, 0)
    }
}

/// Return the index register `Rm` of a register-offset load or store (`ldr-r*`, `ldrs*-r*`, `str-r*`), or -1. The
/// address is `Rn + (Rm << s)`, so with `s = 0` the index is as much an address operand as the base.
// local
fn xav_a64_dyn_index(ins: Vec<Val>) -> i64 {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") {
        xav_i3(ins)
    } else {
        -1
    }
}

/// True when GPR `r` (0..30) holds a frame, stack, TC, catch or unknown-offset pointer (x28, x29, `tc-ptrs`, `stk-ptrs`,
/// `unk-m`, `ctop-m`, `ccand-m`, `crec-m`), which no indexed or atomic store may use as an address operand.
// local
fn xav_a64_frame_ptr_reg_p(r: i64, st: Vec<Val>) -> bool {
    (
        (r == 28) ||
        (
            (r == 29) ||
            (
                (r == 30) ||
                (
                    (al_at(st, 14)).contains_key(r) ||
                    (
                        (al_at(st, 15)).contains_key(r) ||
                        (
                            (r < 31) &&
                            (!(((al_at(st, 16) | (al_at(st, 17) | (al_at(st, 18) | al_at(st, 19)))) & xav_bit(r)) == 0))
                        )
                    )
                )
            )
        )
    )
}

/// Return base register for an indexed or atomic store (`str-r*`, `stlr-*`, `stlxr-*`, LSE atomics), or -1.
// local
fn xav_a64_dyn_store_base(ins: Vec<Val>) -> i64 {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
        xav_i2(ins)
    } else if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        xav_i3(ins)
    } else {
        -1
    }
}

/// Return the bitmask of the GPR keys (0..30) of register map `m` (an unordered map-fold over its keys).
// local
fn xav_a64_map_bitmask(m: XaiIntIntMap) -> i64 {
    if (m.len() == 0) {
        0
    } else {
        al_map_fold((|acc: i64, r: i64, _v| -> i64 {
            if ((r >= 0) && (r < 31)) {
                (acc | xav_bit(r))
            } else {
                acc
            }
        }), 0, m)
    }
}

/// Return the bitmask of all GPRs (0..30) holding tracked or unknown TC/frame/stack/catch pointer provenance.
// local
fn xav_a64_all_ptr_mask(st: Vec<Val>) -> i64 {
    (1879048192 | (al_at(st, 16) | (al_at(st, 17) | (al_at(st, 18) | (al_at(st, 19) | ((if ((al_at(st, 14)).len() <= 1) { 0 } else { xav_a64_map_bitmask(al_at(st, 14)) }) | xav_a64_map_bitmask(al_at(st, 15))))))))
}

/// Resolve a stack base register (`31`=SP, `29`=FP when framed, or `stk-ptrs`) to its entry-SP-relative offset.
// local
fn xav_a64_stk_base_off(base: i64, st: Vec<Val>) -> (bool, i64) {
    if (base == 31) {
        (true, al_at(st, 0))
    } else if ((base == 29) && al_truthy(&(al_at(st, 1)))) {
        (true, al_at(st, 3))
    } else if (al_at(st, 15)).contains_key(base) {
        (true, (al_at(st, 15)).get(base))
    } else {
        (None, 0)
    }
}

/// True when `[base + disp]` is the thread-context word at byte offset `off` in state `st` (through x28 or an exact
/// `tc-ptrs` copy of it).
// local
fn xav_a64_tc_off_p(st: Vec<Val>, base: Val, disp: Val, off: i64) -> bool {
    if al_truthy(&(fixnump(base))) {
        if al_truthy(&(fixnump(disp))) {
            (
                ((base == 28) && (disp == off)) ||
                ((al_at(st, 14)).contains_key(base) && (al_wrap(((al_at(st, 14)).get(base) + disp)) == off))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// True when TC store `ins` at offset `elo` may write the sandbox fuel word: only a whole `str-x` / `stur-x` of a GPR
/// holding the current fuel minus a positive immediate (fuel-m bits 30..59), the compiler's fuel tick, so guest code
/// can never reset or raise its own budget (W6-A R3).
// local
fn xav_a64_fuel_store_ok_p(ins: Vec<Val>, st: Vec<Val>, elo: i64) -> bool {
    let rt = xav_i1(ins);
    if (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) {
        if (elo == 328) {
            if al_truthy(&(fixnump(rt))) {
                ((rt < 30) && (!(((al_at(st, 29) >> 30) & xav_bit(rt)) == 0)))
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

/// True when local label `lbl` of `imap` starts a block whose first instruction calls or branches to
/// rt_sandbox_fuel_err (a cold fuel-exhaustion stub).
// local
fn xav_a64_fuel_stub_p(imap: Vec<Val>, lbl: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let ins = al_at(imap, i);
        (al_eq(head(ins), sym("lbl")) && (xav_lbl_key(xav_i1(ins)) == xav_lbl_key(lbl)))
    })) {
        let j = xav_a64_skip_lbl_idx(imap, al_wrap((i + 1)), n);
        if (j < n) {
            {
                let nx = al_at(imap, j);
                (
                    (al_eq(head(nx), sym("bl")) || al_eq(head(nx), sym("b"))) &&
                    (xav_i1(nx) == "rt_sandbox_fuel_err")
                )
            }
        } else {
            None
        }
    } else {
        xav_a64_fuel_stub_p(imap, lbl, al_wrap((i + 1)), n)
    }
}

/// First index at or after `i` (below `n`) of `imap` that is no `lbl` pseudo-instruction.
// local
fn xav_a64_skip_lbl_idx(imap: Vec<Val>, i: i64, n: i64) -> i64 {
    if ((i < n) && al_eq(head(al_at(imap, i)), sym("lbl"))) {
        xav_a64_skip_lbl_idx(imap, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Fuel tick shape check of instruction `i` of block `[s, ..)` in state `st` (before it): "" unless it stores to the
/// fuel word [x28 + 328] without the instruction before it being the `subs-i` that produced the stored register (its
/// flags reach the check) and the one after it `b.lt` to rt_sandbox_fuel_err or a cold stub calling it, the compiler
/// fuel tick; without that trap a guest could keep storing smaller budgets past zero until the signed fuel wraps.
// local
fn xav_a64_fuel_tick_err(imap: Vec<Val>, s: i64, i: i64, st: Vec<Val>, fn_name: String) -> String {
    let ins = al_at(imap, i);
    if (!((al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
        al_truthy(&(xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), 328))))) {
        ""
    } else {
        let n = imap.len();
        let rt = xav_i1(ins);
        let pv = (if (i > s) { al_at(imap, al_wrap((i - 1))) } else { vec![sym("none")] });
        let nx = (if (al_wrap((i + 1)) < n) { al_at(imap, al_wrap((i + 1))) } else { vec![sym("none")] });
        let tgt = (if al_eq(head(nx), sym("bcond")) { xav_i2(nx) } else { None });
        if (!(al_eq(head(pv), sym("subs-i")) && (xav_i1(pv) == rt))) {
            concat(fn_name, "@", i.to_string(), ": sandbox fuel [x28 + 328] store not directly after the subs-i of its fuel tick")
        } else if (!(al_eq(head(nx), sym("bcond")) &&
            ((xav_i1(nx) == "lt") || (xav_i1(nx) == "l")) &&
            ((tgt == "rt_sandbox_fuel_err") || al_truthy(&(xav_a64_fuel_stub_p(imap, tgt, 0, n)))))) {
            concat(fn_name, "@", i.to_string(), ": sandbox fuel [x28 + 328] store not directly followed by the b.lt", " rt_sandbox_fuel_err trap of its fuel tick")
        } else {
            ""
        }
    }
}

/// Sandbox fuel copies (slot 29) after `ins` from state `st` (`wmask` its GPR write mask): bits 0..29 mark x0..x29
/// equal to the current fuel [x28 + 328] (a qword load of it, or a copy), bits 30..59 mark them holding it minus a
/// positive immediate (one flag-setting `subs-i` of a current-fuel copy, the compiler tick, or a copy); the fuel store
/// leaves its source the only copy equal to the new fuel, and a call (whose callee ticks the fuel) or any other write
/// drops the marks.
// local
fn xav_a64_step_fuel(ins: Vec<Val>, st: Vec<Val>, wmask: i64) -> i64 {
    let op = head(ins);
    let fm = al_at(st, 29);
    let keep = ((wmask ^ -1) & 1073741823);
    let f0 = ((fm & keep) | al_wrap((((fm >> 30) & keep) << 30)));
    let __xar_case_k = op;
    if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") {
        0
    } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") {
        let rd = xav_i1(ins);
        if (al_truthy(&(fixnump(rd))) &&
            (rd < 30) &&
            al_truthy(&(xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), 328)))) {
            (f0 | xav_bit(rd))
        } else {
            f0
        }
    } else if __xar_case_k == sym("subs-i") {
        let rd = xav_i1(ins);
        let rn = xav_i2(ins);
        let k = xav_i3(ins);
        if ((rd < 30) && (rn < 30) && al_truthy(&(fixnump(k))) && (k >= 1) && (!((fm & xav_bit(rn)) == 0))) {
            (f0 | al_wrap((xav_bit(rd) << 30)))
        } else {
            f0
        }
    } else if __xar_case_k == sym("mov-rr") {
        let rd = xav_i1(ins);
        let rn = xav_i2(ins);
        if ((rd < 30) && (rn < 30)) {
            (f0 | ((if ((fm & xav_bit(rn)) == 0) { 0 } else { xav_bit(rd) }) | (if (((fm >> 30) & xav_bit(rn)) == 0) { 0 } else { al_wrap((xav_bit(rd) << 30)) })))
        } else {
            f0
        }
    } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") {
        let rt = xav_i1(ins);
        if (al_truthy(&(fixnump(rt))) &&
            (rt < 30) &&
            al_truthy(&(xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), 328)))) {
            xav_bit(rt)
        } else {
            f0
        }
    } else {
        f0
    }
}

/// Invalidate any callee-saved slot entry in `cs-saves` whose 8-byte slot overlaps `[lo, hi)` (except `keep1`/`keep2`).
// local
fn xav_a64_inval_cs_slots(ks: XaiIntList, cs: XaiIntIntMap, lo: i64, hi: i64, keep1: i64, keep2: i64) -> XaiIntIntMap {
    if ks.is_none() {
        cs
    } else {
        let r = head(ks);
        let off = cs.get(r);
        if ((!(r == keep1)) && (!(r == keep2)) && (off < hi) && (al_wrap((off + 8)) > lo)) {
            xav_a64_inval_cs_slots(tail(ks), map_del(cs, r), lo, hi, keep1, keep2)
        } else {
            xav_a64_inval_cs_slots(tail(ks), cs, lo, hi, keep1, keep2)
        }
    }
}

/// Update callee-saved `(cs-dirty, cs-saves)` across one instruction in unified entry-SP-relative coordinates
/// (covering `x29`, `sp`, and derived `stk-ptrs` saves, reloads, and clobbering stores).
// local
fn xav_a64_step_cs(ins: Vec<Val>, st: Vec<Val>, wmask: i64) -> (i64, XaiIntIntMap) {
    let op = head(ins);
    let dirty = al_at(st, 4);
    let saves = al_at(st, 5);
    if (al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) {
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i2(ins), st);
        if (!al_truthy(&(is_stk))) {
            (dirty, saves)
        } else {
            let rt = xav_i1(ins);
            let off = al_wrap((boff + xav_i3(ins)));
            let is_save = ((rt >= 19) && ((rt <= 25) && ((dirty & xav_bit(al_wrap((rt - 19)))) == 0)));
            let s1 = xav_a64_inval_cs_slots(map_keys(saves), saves, off, al_wrap((off + 8)), (if al_truthy(&(is_save)) { rt } else { -1 }), -1);
            (dirty, (if al_truthy(&(is_save)) { map_put(s1, rt, off) } else { s1 }))
        }
    } else if al_eq(op, sym("stp-off")) {
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i3(ins), st);
        if (!al_truthy(&(is_stk))) {
            (dirty, saves)
        } else {
            let r1 = xav_i1(ins);
            let r2 = xav_i2(ins);
            let off = al_wrap((boff + al_wrap((8 * xav_i4(ins)))));
            let s1_ok = ((r1 >= 19) && ((r1 <= 25) && ((dirty & xav_bit(al_wrap((r1 - 19)))) == 0)));
            let s2_ok = ((r2 >= 19) && ((r2 <= 25) && ((dirty & xav_bit(al_wrap((r2 - 19)))) == 0)));
            let s0 = xav_a64_inval_cs_slots(map_keys(saves), saves, off, al_wrap((off + 16)), (if al_truthy(&(s1_ok)) { r1 } else { -1 }), (if al_truthy(&(s2_ok)) { r2 } else { -1 }));
            let s1 = (if al_truthy(&(s1_ok)) { map_put(s0, r1, off) } else { s0 });
            let s2 = (if al_truthy(&(s2_ok)) { map_put(s1, r2, al_wrap((off + 8))) } else { s1 });
            (dirty, s2)
        }
    } else if (al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) {
        let rt = xav_i1(ins);
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i2(ins), st);
        if (al_truthy(&(is_stk)) && (rt >= 19) && (rt <= 25)) {
            let b = xav_bit(al_wrap((rt - 19)));
            let off = al_wrap((boff + xav_i3(ins)));
            if (saves.contains_key(rt) && (saves.get(rt) == off)) {
                ((dirty & (b ^ 32767)), saves)
            } else {
                ((dirty | b), saves)
            }
        } else {
            ((dirty | ((wmask >> 19) & 127)), saves)
        }
    } else if al_eq(op, sym("ldp-off")) {
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i3(ins), st);
        if (!al_truthy(&(is_stk))) {
            ((dirty | ((wmask >> 19) & 127)), saves)
        } else {
            let r1 = xav_i1(ins);
            let r2 = xav_i2(ins);
            let off = al_wrap((boff + al_wrap((8 * xav_i4(ins)))));
            let d1 = if ((r1 >= 19) && (r1 <= 25)) {
                {
                    let b = xav_bit(al_wrap((r1 - 19)));
                    if (saves.contains_key(r1) && (saves.get(r1) == off)) {
                        (dirty & (b ^ 32767))
                    } else {
                        (dirty | b)
                    }
                }
            } else {
                dirty
            };
            let d2 = if ((r2 >= 19) && (r2 <= 25)) {
                {
                    let b = xav_bit(al_wrap((r2 - 19)));
                    if (saves.contains_key(r2) && (saves.get(r2) == al_wrap((off + 8)))) {
                        (d1 & (b ^ 32767))
                    } else {
                        (d1 | b)
                    }
                }
            } else {
                d1
            };
            (d2, saves)
        }
    } else if (al_eq(op, sym("movz")) ||
        al_eq(op, sym("mov-rr")) ||
        al_eq(op, sym("add-i")) ||
        al_eq(op, sym("sub-i")) ||
        al_eq(op, sym("cmp-i")) ||
        al_eq(op, sym("cmp-r")) ||
        al_eq(op, sym("lbl")) ||
        al_eq(op, sym("bl")) ||
        al_eq(op, sym("blr")) ||
        al_eq(op, sym("tst-bm")) ||
        al_eq(op, sym("and-bm")) ||
        al_eq(op, sym("cset")) ||
        al_eq(op, sym("movk")) ||
        al_eq(op, sym("ubfm")) ||
        al_eq(op, sym("sbfm"))) {
        ((dirty | ((wmask >> 19) & 127)), saves)
    } else {
        let (is_st, base, lo, hi) = xav_a64_store_span(ins);
        let (is_stk, boff) = (if al_truthy(&(is_st)) { xav_a64_stk_base_off(base, st) } else { (None, 0) });
        let s1 = if al_truthy(&(is_stk)) {
            xav_a64_inval_cs_slots(map_keys(saves), saves, al_wrap((boff + lo)), al_wrap((boff + hi)), -1, -1)
        } else {
            saves
        };
        let cs_w = ((wmask >> 19) & 127);
        ((dirty | cs_w), s1)
    }
}

/// Return the `cs-dirty` bit (7..14) of callee-saved FP/SIMD register `r` in 8..15 (AAPCS64 preserves the low 64 bits
/// d8..d15 of v8..v15), or 0 for any other register.
// local
fn xav_a64_fp_cs_bit(r: Val) -> i64 {
    if (al_truthy(&(fixnump(r))) && (r >= 8) && (r <= 15)) {
        xav_bit(al_wrap((r - 1)))
    } else {
        0
    }
}

/// Return the bit of FP/SIMD register `r` (0..31), or 0.
// local
fn xav_a64_vbit(r: Val) -> i64 {
    if (al_truthy(&(fixnump(r))) && (r >= 0) && (r <= 31)) {
        xav_bit(r)
    } else {
        0
    }
}

/// Return the bitmask of FP/SIMD destination registers v0..v31 written by `ins` (scalar FP ops, FP loads, NEON lane and
/// vector ops, `fmov-dx`/`scvtf-dx`/`v-dup-gpr` from a GPR); `bl`/`blr` count none here.
pub fn xav_a64_fp_dest_mask(ins: Vec<Val>) -> i64 {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("add-i") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("movz") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("str-x") || __xar_case_k == sym("lbl") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("bl") || __xar_case_k == sym("bcond") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("b") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("and-bm") {
        0
    } else if __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-zip1-d") || __xar_case_k == sym("v-saddlp-s4") {
        xav_a64_vbit(xav_i1(ins))
    } else if __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") {
        (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)))
    } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") {
        xav_a64_vbit(xav_i2(ins))
    } else if __xar_case_k == sym("v-eor") {
        xav_a64_vbit((if (xav_list_len(ins) == 4) { xav_i1(ins) } else { xav_i2(ins) }))
    } else {
        0
    }
}

/// Return the d8..d15 `cs-dirty` bits (7..14) for the FP/SIMD destinations of `ins` (xav-a64-fp-dest-mask).
// local
fn xav_a64_fp_cs_wmask(ins: Vec<Val>) -> i64 {
    ((xav_a64_fp_dest_mask(ins) >> 1) & 32640)
}

/// Return the bitmask of FP/SIMD source registers of an FP/SIMD compute op or FP-to-GPR move `ins` (accumulating,
/// SHA and high-half-inserting `v-fcvtn2-h` ops also read their destination); 0 for loads/stores, GPR-to-FP moves, immediates.
// local
fn xav_a64_fp_src_mask(ins: Vec<Val>) -> i64 {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("v-saddlp-s4") {
        xav_a64_vbit(xav_i2(ins))
    } else if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-zip1-d") {
        (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)))
    } else if __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-sdot-s4") {
        (xav_a64_vbit(xav_i1(ins)) | (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins))))
    } else if __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-fcvtn2-h") {
        (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)))
    } else if __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmsub-s") {
        (xav_a64_vbit(xav_i2(ins)) | (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins))))
    } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") {
        (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins)))
    } else if __xar_case_k == sym("v-eor") {
        if (xav_list_len(ins) == 4) {
            (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)))
        } else {
            (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins)))
        }
    } else if __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-bsl") {
        (xav_a64_vbit(xav_i2(ins)) | (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins))))
    } else if __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-fsqrt") {
        xav_a64_vbit(xav_i3(ins))
    } else if __xar_case_k == sym("v-usra") {
        (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)))
    } else {
        0
    }
}

/// Advance `fsa-m` (FP/SIMD registers holding bits of a static label address): a GPR-to-FP move or conversion of a
/// `sa-m` register, an FP load of a tainted own stack/TC word, and any FP compute op with a tainted source taint their
/// destination; other writes clean it, and calls keep v8..v15 plus any callee-returned `fsa`.
// local
fn xav_a64_step_fsa(ins: Vec<Val>, st: Vec<Val>, csa: i64) -> i64 {
    let op = head(ins);
    let f = al_at(st, 28);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("lbl") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("cset") || __xar_case_k == sym("movk") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        f
    } else if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") {
        ((f & 65280) | ((csa >> 8) & 4294902015))
    } else {
        let dm = xav_a64_fp_dest_mask(ins);
        if (dm == 0) {
            f
        } else {
            let f0 = (f & (dm ^ 4294967295));
            let sa_raw = al_at(st, 25);
            let sa_all = ((sa_raw & 1073741823) | (sa_raw >> 30));
            let taint = {
                let __xar_case_k_2 = op;
                if __xar_case_k_2 == sym("fmov-dx") || __xar_case_k_2 == sym("fmov-sx") || __xar_case_k_2 == sym("scvtf-dx") {
                    (!((sa_all & xav_a64_reg_bit(xav_i2(ins), None)) == 0))
                } else if __xar_case_k_2 == sym("v-dup-gpr") {
                    (!((sa_all & xav_a64_reg_bit(xav_i3(ins), None)) == 0))
                } else if __xar_case_k_2 == sym("ldr-d") || __xar_case_k_2 == sym("ldur-d") || __xar_case_k_2 == sym("ldr-s") || __xar_case_k_2 == sym("ldur-s") || __xar_case_k_2 == sym("ldr-q") || __xar_case_k_2 == sym("ldur-q") || __xar_case_k_2 == sym("ldr-rd") || __xar_case_k_2 == sym("ldr-rs") || __xar_case_k_2 == sym("ldr-rq") || __xar_case_k_2 == sym("ldp-d-off") || __xar_case_k_2 == sym("ldp-q-off") {
                    let b = nth((if (al_eq(op, sym("ldp-d-off")) || al_eq(op, sym("ldp-q-off"))) { 3 } else { 2 }), ins);
                    let ro_f64 = xav_a64_ro_load_ok_p(ins, al_map_get_or(al_at(st, 13), b, 0), al_at(st, 6), al_at(st, 7));
                    let b_t = (if al_truthy(&(ro_f64)) { 0 } else { xav_a64_reg_bit(b, None) });
                    let i_t = (if (xav_a64_dyn_index(ins) >= 0) { xav_a64_reg_bit(xav_i3(ins), None) } else { 0 });
                    al_or(
                        if (!al_truthy(&(ro_f64))) {
                            al_or(
                                xav_a64_load_reads_sa_p(ins, st),
                                || (if ((al_at(st, 23)).len() > 0) { xav_a64_load_reads_hi_p(ins, st) } else { None })
                            )
                        } else {
                            None
                        },
                        || (!((sa_all & (b_t | i_t)) == 0))
                    )
                } else {
                    (!((f & xav_a64_fp_src_mask(ins)) == 0))
                }
            };
            if al_truthy(&(taint)) {
                (f0 | dm)
            } else {
                f0
            }
        }
    }
}

/// True when FP register `r` is a clean (unclobbered) callee-saved d8..d15 register, so storing it records a save.
// local
fn xav_a64_fp_cs_clean_p(r: Val, dirty: i64) -> bool {
    let b = xav_a64_fp_cs_bit(r);
    ((b > 0) && ((dirty & b) == 0))
}

/// Reload transfer for callee-saved FP register `r` from entry-SP-relative slot `off`: restoring from the exact slot its
/// clean value was saved to clears its dirty bit, any other write of d8..d15 sets it.
// local
fn xav_a64_fp_cs_reload(r: Val, stk: bool, off: i64, dirty: i64, saves: XaiIntIntMap) -> i64 {
    let b = xav_a64_fp_cs_bit(r);
    if (b == 0) {
        dirty
    } else if (al_truthy(&(stk)) &&
        saves.contains_key(al_wrap((100 + r))) &&
        (saves.get(al_wrap((100 + r))) == off)) {
        (dirty & (b ^ 32767))
    } else {
        (dirty | b)
    }
}

/// Update the d8..d15 part of `(cs-dirty, cs-saves)` (keys 108..115) after the GPR step `xav-a64-step-cs` (which already
/// invalidated every save slot a store overlaps): stack saves by `str-d`/`stur-d`/`str-q`/`stur-q`/`stp-d-off`/
/// `stp-q-off` of a clean register, exact-slot reloads by `ldr-d`/`ldur-d`/`ldr-q`/`ldur-q`/`ldp-d-off`/`ldp-q-off`.
// local
fn xav_a64_step_cs_fp(ins: Vec<Val>, st: Vec<Val>, dirty: i64, saves: XaiIntIntMap) -> (i64, XaiIntIntMap) {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("lbl") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("cset") || __xar_case_k == sym("movk") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        (dirty, saves)
    } else if __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i2(ins), st);
        if (al_truthy(&(is_stk)) && al_truthy(&(xav_a64_fp_cs_clean_p(xav_i1(ins), dirty)))) {
            (dirty, map_put(saves, al_wrap((100 + xav_i1(ins))), al_wrap((boff + xav_i3(ins)))))
        } else {
            (dirty, saves)
        }
    } else if __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i3(ins), st);
        if (!al_truthy(&(is_stk))) {
            (dirty, saves)
        } else {
            let sc = (if al_eq(op, sym("stp-d-off")) { 8 } else { 16 });
            let off = al_wrap((boff + al_wrap((sc * xav_i4(ins)))));
            let r1 = xav_i1(ins);
            let r2 = xav_i2(ins);
            let s1 = if al_truthy(&(xav_a64_fp_cs_clean_p(r1, dirty))) {
                map_put(saves, al_wrap((100 + r1)), off)
            } else {
                saves
            };
            (dirty, if al_truthy(&(xav_a64_fp_cs_clean_p(r2, dirty))) {
                map_put(s1, al_wrap((100 + r2)), al_wrap((off + sc)))
            } else {
                s1
            })
        }
    } else if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") {
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i2(ins), st);
        (xav_a64_fp_cs_reload(xav_i1(ins), is_stk, al_wrap((boff + xav_i3(ins))), dirty, saves), saves)
    } else if __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") {
        let (is_stk, boff) = xav_a64_stk_base_off(xav_i3(ins), st);
        let sc = (if al_eq(op, sym("ldp-d-off")) { 8 } else { 16 });
        let off = al_wrap((boff + al_wrap((sc * xav_i4(ins)))));
        let d1 = xav_a64_fp_cs_reload(xav_i1(ins), is_stk, off, dirty, saves);
        (xav_a64_fp_cs_reload(xav_i2(ins), is_stk, al_wrap((off + sc)), d1, saves), saves)
    } else {
        ((dirty | xav_a64_fp_cs_wmask(ins)), saves)
    }
}

/// Advance per-GPR unsigned upper bounds `(ubnds, um)` across one AArch64 instruction.
// local
fn xav_a64_step_ubnds(ins: Vec<Val>, ubnds: XaiIntIntMap, um: i64, wmask: i64) -> (XaiIntIntMap, i64) {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") {
        let rd = xav_i1(ins);
        let imm = xav_i2(ins);
        let hw = xav_i3(ins);
        if ((rd < 31) && (hw == 0)) {
            (map_put(ubnds, rd, al_wrap((imm + 1))), (um | xav_bit(rd)))
        } else {
            xav_a64_ubnd_kill(ubnds, um, wmask)
        }
    } else if __xar_case_k == sym("mov-rr") {
        let rd = xav_i1(ins);
        let rn = xav_i2(ins);
        if ((rd < 31) && (rn < 31) && (!((um & xav_bit(rn)) == 0))) {
            (map_put(ubnds, rd, ubnds.get(rn)), (um | xav_bit(rd)))
        } else {
            xav_a64_ubnd_kill(ubnds, um, wmask)
        }
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("ubfm") {
        let rd = xav_i1(ins);
        let rn = xav_i2(ins);
        let sub = (if ((rn < 31) && (!((um & xav_bit(rn)) == 0))) { ubnds.get(rn) } else { 0 });
        let ub = (if (rd < 31) { xav_a64_ubnd_alu_val(op, ins, sub) } else { 0 });
        if (ub > 0) {
            (map_put(ubnds, rd, ub), (um | xav_bit(rd)))
        } else {
            xav_a64_ubnd_kill(ubnds, um, wmask)
        }
    } else if __xar_case_k == sym("sbfm") || __xar_case_k == sym("add-i") {
        let rd = xav_i1(ins);
        let rn = xav_i2(ins);
        if ((rd < 31) && (rn < 31) && (!((um & xav_bit(rn)) == 0))) {
            let ub = xav_a64_ubnd_alu_val(op, ins, ubnds.get(rn));
            if (ub > 0) {
                (map_put(ubnds, rd, ub), (um | xav_bit(rd)))
            } else {
                xav_a64_ubnd_kill(ubnds, um, wmask)
            }
        } else {
            xav_a64_ubnd_kill(ubnds, um, wmask)
        }
    } else if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-rb") {
        let rd = xav_i1(ins);
        if (rd < 31) {
            (map_put(ubnds, rd, 256), (um | xav_bit(rd)))
        } else {
            (ubnds, um)
        }
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-rh") {
        let rd = xav_i1(ins);
        if (rd < 31) {
            (map_put(ubnds, rd, 65536), (um | xav_bit(rd)))
        } else {
            (ubnds, um)
        }
    } else if __xar_case_k == sym("cset") {
        let rd = xav_i1(ins);
        if (rd < 31) {
            (map_put(ubnds, rd, 2), (um | xav_bit(rd)))
        } else {
            (ubnds, um)
        }
    } else {
        xav_a64_ubnd_kill(ubnds, um, wmask)
    }
}

/// Advance tracked small GPR constants `consts` (used for large `sub-ext sp` and `add-r x27` checks), plus the code
/// address markers of `adr-lbl` (local labels, and verified function entries / closure dispatchers for the A7 sinks; an
/// x9 reader's own entry gets the self marker). `movz`/`movn`/`movk` keep an exact 48-bit sign-extended word exact
/// (xav-a64-put-k48); a `movk` on a far-negative marker would drop its high bits and turn a code address into a small
/// exact constant (W9-3), so it untracks the register.
// local
fn xav_a64_step_consts(ins: Vec<Val>, consts: XaiIntIntMap, wmask: i64, fn_entries: XaiStrSet, strict_p: bool, fn_name: String, ro_p: bool, xlens: XaiStrIntMap) -> XaiIntIntMap {
    let op = head(ins);
    let c0 = xav_a64_consts_inval_cset(consts, wmask);
    if (al_eq(op, sym("adr-lbl")) &&
        (xav_i1(ins) < 31) &&
        al_truthy(&(xav_a64_local_lbl_p(xav_i2(ins))))) {
        map_put(c0, xav_i1(ins), xav_a64_code_lbl_mark())
    } else if (al_eq(op, sym("adr-lbl")) &&
        (xav_i1(ins) < 31) &&
        (!(xav_a64_code_addr_mark(xav_i2(ins), fn_entries, strict_p) == 0))) {
        let mk = xav_a64_code_addr_mark(xav_i2(ins), fn_entries, strict_p);
        map_put(c0, xav_i1(ins), if ((mk == xav_a64_env_entry_mark()) && (xav_i2(ins) == fn_name)) {
            xav_a64_self_entry_mark()
        } else {
            mk
        })
    } else if (al_truthy(&(ro_p)) &&
        al_eq(op, sym("adr-lbl")) &&
        (xav_i1(ins) < 31) &&
        stringp(xav_i2(ins)) &&
        al_truthy(&(xav_amir_user_ns_p(xav_i2(ins), "xba_dfk_")))) {
        map_put(c0, xav_i1(ins), -281474976710667)
    } else if (al_truthy(&(ro_p)) &&
        al_eq(op, sym("adr-lbl-add")) &&
        (xav_i1(ins) < 31) &&
        (xav_i3(ins) == 2) &&
        stringp(xav_i2(ins)) &&
        al_truthy(&(xav_amir_user_ns_p(xav_i2(ins), "xstr_")))) {
        let bl = al_map_get_or(xlens, xav_i2(ins), -1);
        if ((bl > 0) && (bl <= 16777215)) {
            map_put(c0, xav_i1(ins), al_wrap((-281474976720000 - bl)))
        } else {
            xav_a64_del_mask_loop(c0, wmask, 0)
        }
    } else if ((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
        (xav_i1(ins) < 31) &&
        (xav_i2(ins) < 31) &&
        (!(xav_a64_xstr_step_add(op, ins, al_map_get_or(c0, xav_i2(ins), 0)) == 0))) {
        map_put(c0, xav_i1(ins), xav_a64_xstr_step_add(op, ins, al_map_get_or(c0, xav_i2(ins), 0)))
    } else if ((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) && (xav_i1(ins) < 31)) {
        xav_a64_put_k48(
            c0,
            xav_i1(ins),
            xav_a64_movw_lo(op, xav_i2(ins), xav_i3(ins)),
            xav_a64_movw_hi(op, xav_i2(ins), xav_i3(ins))
        )
    } else if (al_eq(op, sym("movk")) &&
        (xav_i1(ins) < 31) &&
        c0.contains_key(xav_i1(ins)) &&
        al_truthy(&(xav_a64_k48_p(c0.get(xav_i1(ins)))))) {
        let rd = xav_i1(ins);
        let old = c0.get(rd);
        let hw = xav_i3(ins);
        let lo = (old & 281474976710655);
        if (hw <= 2) {
            xav_a64_put_k48(
                c0,
                rd,
                ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63)))),
                (if (old < 0) { 65535 } else { 0 })
            )
        } else {
            xav_a64_put_k48(c0, rd, lo, xav_i2(ins))
        }
    } else if (al_eq(op, sym("mov-rr")) &&
        (xav_i1(ins) < 31) &&
        (xav_i2(ins) < 31) &&
        c0.contains_key(xav_i2(ins))) {
        map_put(c0, xav_i1(ins), c0.get(xav_i2(ins)))
    } else {
        xav_a64_del_mask_loop(c0, wmask, 0)
    }
}

/// Advance stack/frame fields `(sp-off framed fp-saved fp-off)` and check `x29`/`x30`/`sp` invariants.
// local
fn xav_a64_step_frame(ins: Vec<Val>, st: Vec<Val>, wmask: i64, fn_name: String, idx: i64, next_brk: bool) -> (bool, i64, bool, bool, i64, String) {
    let op = head(ins);
    let sp = al_at(st, 0);
    let fr = al_at(st, 1);
    let fps = al_at(st, 2);
    let fpo = al_at(st, 3);
    let consts = al_at(st, 13);
    if (al_eq(head(ins), sym("stp-pre")) && (ins == vec![sym("stp-pre"), 29, 30, 31, -2])) {
        if (al_truthy(&(fr)) || al_truthy(&(fps))) {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": nested stp-pre x29/x30 while frame is active"))
        } else {
            (true, al_wrap((sp - 16)), None, true, al_wrap((sp - 16)), "")
        }
    } else if (al_eq(op, sym("stp-pre")) && (xav_i3(ins) == 31)) {
        let d = al_wrap((8 * xav_i4(ins)));
        if ((d < 0) && ((d & 15) == 0)) {
            (true, al_wrap((sp + d)), fr, fps, fpo, "")
        } else {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": unaligned or non-negative stp-pre on sp"))
        }
    } else if (al_eq(head(ins), sym("ldp-post")) && (ins == vec![sym("ldp-post"), 29, 30, 31, 2])) {
        if (al_truthy(&(fps)) && (sp == fpo)) {
            (true, al_wrap((sp + 16)), None, None, 0, "")
        } else {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": unbalanced ldp-post x29/x30 (fps=", fps.to_string(), " sp=", sp.to_string(), " fp=", fpo.to_string(), ")"))
        }
    } else if (al_eq(op, sym("ldp-post")) && (xav_i3(ins) == 31)) {
        let d = al_wrap((8 * xav_i4(ins)));
        let nsp = al_wrap((sp + d));
        if ((!((wmask & (xav_bit(29) | xav_bit(30))) == 0)) &&
            (!(al_eq(head(ins), sym("ldp-post")) &&
                (ins == vec![sym("ldp-post"), 9, 30, 31, 2]) &&
                (!((al_at(st, 20) & 4) == 0)) &&
                (al_at(st, 21) < 0) &&
                (sp == al_at(st, 21))))) {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": ldp-post reloads x29/x30 from an unverified stack slot"))
        } else if ((d > 0) &&
            ((d & 15) == 0) &&
            (nsp <= (if (al_truthy(&(fr)) || al_truthy(&(fps))) { fpo } else { 0 }))) {
            (true, nsp, fr, fps, fpo, "")
        } else {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": unbalanced ldp-post on sp"))
        }
    } else if (al_eq(head(ins), sym("mov-rr")) && (ins == vec![sym("mov-rr"), 29, 31])) {
        if (al_truthy(&(fps)) && (!al_truthy(&(fr))) && (sp == fpo)) {
            (true, sp, true, true, fpo, "")
        } else {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": corrupted frame pointer x29 setup"))
        }
    } else if (al_eq(head(ins), sym("mov-rr")) && (ins == vec![sym("mov-rr"), 31, 29])) {
        if al_truthy(&(fr)) {
            (true, fpo, fr, fps, fpo, "")
        } else {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": mov sp, x29 without active frame"))
        }
    } else if (al_eq(op, sym("mov-rr")) && (xav_i1(ins) == 31)) {
        (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": untracked modification of sp"))
    } else if ((al_eq(op, sym("sub-i")) ||
            al_eq(op, sym("sub-i12")) ||
            al_eq(op, sym("add-i")) ||
            al_eq(op, sym("add-i12"))) &&
        (xav_i1(ins) == 31)) {
        if (!(xav_i2(ins) == 31)) {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": sp set from non-sp base register"))
        } else {
            let mag = if (al_eq(op, sym("sub-i12")) || al_eq(op, sym("add-i12"))) {
                al_wrap((xav_i3(ins) * 4096))
            } else {
                xav_i3(ins)
            };
            let nsp = if (al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) {
                al_wrap((sp - mag))
            } else {
                al_wrap((sp + mag))
            };
            if (!((nsp & 15) == 0)) {
                (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": unaligned stack pointer sp (", nsp.to_string(), ")"))
            } else if (nsp > (if (al_truthy(&(fr)) || al_truthy(&(fps))) { fpo } else { 0 })) {
                (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": stack pointer sp raised above frame base"))
            } else {
                (true, nsp, fr, fps, fpo, "")
            }
        }
    } else if ((al_eq(op, sym("sub-ext")) || al_eq(op, sym("add-ext"))) && (xav_i1(ins) == 31)) {
        if ((xav_i2(ins) == 31) && consts.contains_key(xav_i3(ins))) {
            let mag = consts.get(xav_i3(ins));
            let nsp = (if al_eq(op, sym("sub-ext")) { al_wrap((sp - mag)) } else { al_wrap((sp + mag)) });
            if ((mag > 0) &&
                ((nsp & 15) == 0) &&
                (nsp <= (if (al_truthy(&(fr)) || al_truthy(&(fps))) { fpo } else { 0 }))) {
                (true, nsp, fr, fps, fpo, "")
            } else {
                (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": unaligned or out-of-range sp ext adjustment"))
            }
        } else {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": unknown dynamic sp adjustment"))
        }
    } else if (!((wmask & xav_bit(29)) == 0)) {
        (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": corrupted frame pointer x29"))
    } else if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
        let noreturn_trap = if al_eq(op, sym("bl")) {
            (if al_truthy(&(xav_a64_trap_lbl_p(xav_i1(ins)))) { next_brk } else { None })
        } else {
            None
        };
        if (!((sp & 15) == 0)) {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": unaligned stack pointer sp at call"))
        } else if ((!al_truthy(&(fps))) && (!al_truthy(&(noreturn_trap)))) {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": call clobbers unsaved link register x30"))
        } else if ((!al_truthy(&(fr))) &&
            (!al_truthy(&(noreturn_trap))) &&
            (!(al_eq(op, sym("bl")) && al_truthy(&(xav_a64_rt_mv_clr_p(xav_i1(ins))))))) {
            (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": call before frame pointer x29 is set up"))
        } else {
            (true, sp, fr, fps, fpo, "")
        }
    } else if (!((wmask & xav_bit(30)) == 0)) {
        (None, sp, fr, fps, fpo, concat(fn_name, "@", idx.to_string(), ": corrupted link register x30"))
    } else {
        (true, sp, fr, fps, fpo, "")
    }
}

/// Check function exit invariants at `ret`, non-trap tail-`b`, or closure tail-`br`.
// local
fn xav_a64_check_exit(st: Vec<Val>, fn_name: String, idx: i64, what: String, ret_m: i64) -> String {
    if (al_truthy(&(al_at(st, 1))) || al_truthy(&(al_at(st, 2)))) {
        concat(fn_name, "@", idx.to_string(), ": ", what, " with unbalanced x29/x30 frame still active")
    } else if (!(al_at(st, 0) == 0)) {
        concat(fn_name, "@", idx.to_string(), ": ", what, " with unbalanced stack pointer sp (", (al_at(st, 0)).to_string(), ")")
    } else if (!(al_at(st, 4) == 0)) {
        concat(fn_name, "@", idx.to_string(), ": ", what, " with unrestored callee-saved register(s) mask=", (al_at(st, 4)).to_string())
    } else if al_truthy(&(xav_a64_hstk_live_p(al_at(st, 26)))) {
        concat(fn_name, "@", idx.to_string(), ": ", what, " with own catch record still installed")
    } else if (!(xav_a64_exit_ptr_err(st, what, ret_m) == "")) {
        concat(fn_name, "@", idx.to_string(), ": ", xav_a64_exit_ptr_err(st, what, ret_m))
    } else {
        ""
    }
}

/// Advance exact `tc-ptrs`, `stk-ptrs` (unified entry-SP-relative, framed or unframed), `unk-m`, and catch-record
/// provenance `(ctop-m, ccand-m, crec-m)` using a strict whitelist: ANY non-whitelisted op reading a pointer value
/// taints its written GPRs into `unk-m`, and non-plain TC loads taint their destination into `unk-m`.
// local
fn xav_a64_step_ptrs(ins: Vec<Val>, st: Vec<Val>, wmask: i64, framed: bool, sp_off: i64, fp_off: i64, t2_in_b: i64) -> (XaiIntIntMap, XaiIntIntMap, i64, i64, i64, i64) {
    if ((wmask & 2147483647) == 0) {
        (al_at(st, 14), al_at(st, 15), al_at(st, 16), al_at(st, 17), al_at(st, 18), al_at(st, 19))
    } else {
        let op = head(ins);
        let keep = (wmask ^ 2147483647);
        let tc_in = al_at(st, 14);
        let stk_in = al_at(st, 15);
        let unk_in = al_at(st, 16);
        let ctop_in = al_at(st, 17);
        let ccand_in = al_at(st, 18);
        let crec_in = al_at(st, 19);
        let tc0 = if (tc_in.len() <= 1) {
            tc_in
        } else {
            map_put(xav_a64_del_mask_loop(tc_in, wmask, 0), 28, 0)
        };
        let stk0 = xav_a64_del_mask_loop(stk_in, wmask, 0);
        let unk0 = (unk_in & keep);
        let ctop0 = (ctop_in & keep);
        let ccand0 = (ccand_in & keep);
        let crec0 = (crec_in & keep);
        let consts = al_at(st, 13);
        let rd = (if (pairp(tail(ins)) && al_truthy(&(fixnump(xav_i1(ins))))) { xav_i1(ins) } else { -1 });
        let rbit = (if ((rd >= 0) && (rd < 31)) { xav_bit(rd) } else { 0 });
        if (al_eq(head(ins), sym("ldp-post")) &&
            (ins == vec![sym("ldp-post"), 9, 30, 31, 2]) &&
            (!((al_at(st, 20) & 4) == 0)) &&
            (al_at(st, 21) < 0) &&
            (al_at(st, 0) == al_at(st, 21))) {
            (tc0, stk0, (unk0 | xav_bit(9)), (ctop0 | xav_bit(9)), ccand0, crec0)
        } else if ((al_eq(op, sym("ldr-x")) ||
                al_eq(op, sym("ldur-x")) ||
                al_eq(op, sym("ldr-w")) ||
                al_eq(op, sym("ldur-w")) ||
                al_eq(op, sym("ldrsw-x")) ||
                al_eq(op, sym("ldursw-x")) ||
                al_eq(op, sym("ldr-h")) ||
                al_eq(op, sym("ldur-h")) ||
                al_eq(op, sym("ldrsh-x")) ||
                al_eq(op, sym("ldursh-x")) ||
                al_eq(op, sym("ldr-b")) ||
                al_eq(op, sym("ldur-b")) ||
                al_eq(op, sym("ldrsb-x")) ||
                al_eq(op, sym("ldursb-x"))) &&
            (rbit > 0)) {
            let (is_tc, toff) = xav_a64_tc_base_off(xav_i2(ins), tc_in);
            if ((!al_truthy(&(is_tc))) &&
                al_eq(op, sym("ldr-x")) &&
                (xav_i3(ins) == 0) &&
                (xav_i2(ins) < 31) &&
                (!(((ctop_in | crec_in) & xav_bit(xav_i2(ins))) == 0))) {
                (tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0)
            } else if (!al_truthy(&(is_tc))) {
                (tc0, stk0, (unk0 | xav_a64_link_taint_mask(ins, st, wmask, t2_in_b)), ctop0, ccand0, crec0)
            } else if (al_eq(op, sym("ldr-x")) && (al_wrap((toff + xav_i3(ins))) == 208)) {
                (tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0)
            } else if al_truthy(&(xav_a64_tc_plain_load_p(ins, toff))) {
                (tc0, stk0, unk0, ctop0, ccand0, crec0)
            } else {
                (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            }
        } else if ((al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-post"))) &&
            ((xav_i3(ins) == 28) || tc_in.contains_key(xav_i3(ins)))) {
            (tc0, stk0, (unk0 | wmask), ctop0, ccand0, crec0)
        } else if ((wmask & 2147483647) == 0) {
            (tc0, stk0, unk0, ctop0, ccand0, crec0)
        } else if (al_eq(op, sym("mov-rr")) && (rbit > 0)) {
            let rn = xav_i2(ins);
            if (rn == 28) {
                (map_put(tc0, rd, 0), stk0, unk0, ctop0, ccand0, crec0)
            } else if tc_in.contains_key(rn) {
                (map_put(tc0, rd, tc_in.get(rn)), stk0, unk0, ctop0, ccand0, crec0)
            } else if (al_truthy(&(framed)) && (rn == 29)) {
                (tc0, map_put(stk0, rd, fp_off), unk0, ctop0, ccand0, crec0)
            } else if ((rn == 29) || (rn == 30)) {
                (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            } else if (rn == 31) {
                (tc0, map_put(stk0, rd, sp_off), unk0, ctop0, ccand0, crec0)
            } else if stk_in.contains_key(rn) {
                (tc0, map_put(stk0, rd, stk_in.get(rn)), unk0, ctop0, ccand0, crec0)
            } else if ((rn < 31) && (!((crec_in & xav_bit(rn)) == 0))) {
                (tc0, stk0, unk0, ctop0, ccand0, (crec0 | rbit))
            } else if ((rn < 31) && (!((ctop_in & xav_bit(rn)) == 0))) {
                (tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0)
            } else if ((rn < 31) && (!((ccand_in & xav_bit(rn)) == 0))) {
                (tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0)
            } else if ((rn < 31) && (!((unk_in & xav_bit(rn)) == 0))) {
                (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            } else {
                (tc0, stk0, unk0, ctop0, ccand0, crec0)
            }
        } else if ((al_eq(op, sym("add-i")) ||
                al_eq(op, sym("add-i12")) ||
                al_eq(op, sym("sub-i")) ||
                al_eq(op, sym("sub-i12"))) &&
            (rbit > 0)) {
            let rn = xav_i2(ins);
            let mag = if (al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12"))) {
                al_wrap((xav_i3(ins) * 4096))
            } else {
                xav_i3(ins)
            };
            let delta = (if (al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) { al_wrap((0 - mag)) } else { mag });
            if ((rn == 28) || tc_in.contains_key(rn)) {
                (map_put(tc0, rd, al_wrap(((if (rn == 28) { 0 } else { tc_in.get(rn) }) + delta))), stk0, unk0, ctop0, ccand0, crec0)
            } else if ((al_truthy(&(framed)) && (rn == 29)) || (rn == 31) || stk_in.contains_key(rn)) {
                let bo = (if (rn == 29) { fp_off } else { (if (rn == 31) { sp_off } else { stk_in.get(rn) }) });
                (tc0, map_put(stk0, rd, al_wrap((bo + delta))), unk0, ctop0, ccand0, crec0)
            } else if (al_eq(op, sym("add-i")) &&
                (delta == 32) &&
                (rn < 31) &&
                (!((al_at(st, 27) & xav_bit(rn)) == 0))) {
                (tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0)
            } else if ((rn == 29) ||
                (rn == 30) ||
                ((rn < 31) && (!(((unk_in | (ctop_in | (ccand_in | crec_in))) & xav_bit(rn)) == 0)))) {
                (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            } else {
                (tc0, stk0, unk0, ctop0, ccand0, crec0)
            }
        } else if ((al_eq(op, sym("add-r")) ||
                al_eq(op, sym("sub-r")) ||
                al_eq(op, sym("add-ext")) ||
                al_eq(op, sym("sub-ext"))) &&
            (rbit > 0)) {
            let rn = xav_i2(ins);
            let rm = xav_i3(ins);
            let is_sub = (al_eq(op, sym("sub-r")) || al_eq(op, sym("sub-ext")));
            let has_c = (consts.contains_key(rm) && (consts.get(rm) >= 0));
            let delta = if al_truthy(&(has_c)) {
                (if al_truthy(&(is_sub)) { al_wrap((0 - consts.get(rm))) } else { consts.get(rm) })
            } else {
                0
            };
            let pm = (xav_a64_all_ptr_mask(st) | (if (al_eq(op, sym("add-ext")) || al_eq(op, sym("sub-ext"))) { xav_bit(31) } else { 0 }));
            let rm_ptr = ((rm < 31) && (!((pm & xav_bit(rm)) == 0)));
            if ((!al_truthy(&(rm_ptr))) && ((rn == 28) || tc_in.contains_key(rn))) {
                if al_truthy(&(has_c)) {
                    (map_put(tc0, rd, al_wrap(((if (rn == 28) { 0 } else { tc_in.get(rn) }) + delta))), stk0, unk0, ctop0, ccand0, crec0)
                } else {
                    (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
                }
            } else if ((!al_truthy(&(rm_ptr))) &&
                ((al_truthy(&(framed)) && (rn == 29)) ||
                    ((al_eq(op, sym("add-ext")) || al_eq(op, sym("sub-ext"))) && (rn == 31)) ||
                    stk_in.contains_key(rn))) {
                if al_truthy(&(has_c)) {
                    let bo = (if (rn == 29) { fp_off } else { (if (rn == 31) { sp_off } else { stk_in.get(rn) }) });
                    (tc0, map_put(stk0, rd, al_wrap((bo + delta))), unk0, ctop0, ccand0, crec0)
                } else {
                    (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
                }
            } else if (!((xav_a64_gpr_val_read_mask(ins) & pm) == 0)) {
                (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            } else {
                (tc0, stk0, unk0, ctop0, ccand0, crec0)
            }
        } else {
            let pm = (xav_a64_all_ptr_mask(st) | xav_bit(31));
            let reads_ptr = (!((xav_a64_gpr_val_read_mask(ins) & pm) == 0));
            (tc0, stk0, (unk0 | if al_truthy(&(reads_ptr)) {
                (wmask & 2147483647)
            } else {
                xav_a64_link_taint_mask(ins, st, wmask, t2_in_b)
            }), ctop0, ccand0, crec0)
        }
    }
}

/// Write mask of `ins` for facts anchored on the current `x27` (`hp-pre`, `hp-cand`): a call may allocate or collect,
/// moving `x27` and `x26`, so `bl`/`blr` count as writing both.
// local
fn xav_a64_hp_wmask(ins: Vec<Val>, wmask: i64) -> i64 {
    if (al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr"))) {
        (wmask | (xav_bit(27) | xav_bit(26)))
    } else {
        wmask
    }
}

/// Advance `hp-pre` (positive 8-byte-aligned deltas above `x27` and dynamic alignment mask `100`, xav-a64-hp-pre-step).
// local
fn xav_a64_step_hp_pre(ins: Vec<Val>, hp_pre: XaiIntIntMap, consts: XaiIntIntMap, ubnds: XaiIntIntMap, um: i64, wmask: i64) -> XaiIntIntMap {
    let op = head(ins);
    if ((hp_pre.len() == 0) &&
        (!(al_eq(op, sym("add-i")) ||
            al_eq(op, sym("add-i12")) ||
            al_eq(op, sym("add-r")) ||
            al_eq(op, sym("add-ext")) ||
            al_eq(op, sym("ubfm")) ||
            (al_eq(op, sym("and-bm")) && (xav_i3(ins) == 61) && (xav_i4(ins) == 60))))) {
        hp_pre
    } else {
        xav_a64_hp_pre_step(ins, hp_pre, consts, ubnds, um, wmask)
    }
}

/// True when `lbl` names a static closure object (`rt_clo_*` excluding code routines `rt_clo_name` and
/// `rt_clo_name_in_table`, `rt_acr_clo_*`, `xclo_*` / `xclo:*` bare or behind an object prefix, xav-sclo-lbl-p),
/// whose tagged address `+ 4` is a real closure value.
// local
fn xav_a64_clo_lbl_p(lbl: Val) -> bool {
    if stringp(lbl) {
        al_or(
            if al_truthy(&(xav_str_starts_with_p(lbl, "rt_clo_"))) {
                ((!(lbl == "rt_clo_name")) && (!(lbl == "rt_clo_name_in_table")))
            } else {
                None
            },
            || al_or(xav_str_starts_with_p(lbl, "rt_acr_clo_"), || xav_sclo_lbl_p(lbl))
        )
    } else {
        None
    }
}

/// Return how runtime routine `lbl` receives the closure it calls after only a tag check (so a forged tag-4 word reaches
/// an arbitrary code address, exactly like an inline `blr`): 1 in x0 (`rt_call_clo*`), 2 as `argv[0]` of the variadic
/// `(x0 = argc, x1 = argv)` convention (`rt_b_funcall`, `rt_b_apply`), or 0 for any other label.
// local
fn xav_a64_clo_disp_kind(lbl: Val) -> i64 {
    if (!stringp(lbl)) {
        0
    } else if ((lbl == "rt_call_clo") ||
        (lbl == "rt_call_clo_vec") ||
        (lbl == "rt_call_clo_task") ||
        (lbl == "rt_call_clo_task_vec")) {
        1
    } else if ((lbl == "rt_b_funcall") || (lbl == "rt_b_apply")) {
        2
    } else {
        0
    }
}

/// Marker value in `consts` of a register holding the address of a verified, callable function entry or runtime routine
/// from `adr-lbl` (a legal rt_tail_guard target or rt_alloc_clo code pointer); far negative like xav-a64-code-lbl-mark.
// local
fn xav_a64_fn_entry_mark() -> i64 {
    -1152921504606846973
}

/// Marker value in `consts` of a register holding the address of a verified function entry that reads x9 as its
/// closure environment (xav-a64-env-fn-p): a legal rt_alloc_clo code pointer, never a rt_tail_guard target (W9-3: only
/// the reader's own entry, xav-a64-self-entry-mark, while x9 is its unmodified entry closure).
// local
fn xav_a64_env_entry_mark() -> i64 {
    -1152921504606846972
}

/// Marker value in `consts` of a register holding the address of a closure dispatcher of kind `k` (xav-a64-clo-disp-kind)
/// from `adr-lbl`: a legal rt_tail_guard target only when xav-a64-clo-disp-ok-p holds, never closure code.
// local
fn xav_a64_disp_mark(k: i64) -> i64 {
    al_wrap((-1152921504606846973 + al_wrap((2 * k))))
}

/// Return the `consts` marker for `adr-lbl` of non-local label `lbl`: the dispatcher or function-entry marker when a
/// direct `bl`/`b` to it would pass xav-a64-target-policy-err, or 0 for trap/unwind labels, the register-target
/// trampolines (`rt_tail_guard*`, `rt_alloc_clo`) and every rejected or data label.
// local
fn xav_a64_code_addr_mark(lbl: Val, fn_entries: XaiStrSet, strict_p: bool) -> i64 {
    if (!stringp(lbl)) {
        0
    } else if (al_truthy(&(xav_a64_trap_lbl_p(lbl))) ||
        al_truthy(&(xav_str_starts_with_p(lbl, "rt_tail_guard"))) ||
        (lbl == "rt_alloc_clo") ||
        (lbl == "rt_arena_unwind_to")) {
        0
    } else if (!(xav_a64_target_policy_err(lbl, fn_entries, strict_p, "", 0) == "")) {
        0
    } else if (xav_a64_clo_disp_kind(lbl) > 0) {
        xav_a64_disp_mark(xav_a64_clo_disp_kind(lbl))
    } else if al_truthy(&(xav_rt_variadic_name_p(lbl))) {
        0
    } else if al_truthy(&(xav_a64_env_fn_p(lbl, fn_entries))) {
        xav_a64_env_entry_mark()
    } else {
        xav_a64_fn_entry_mark()
    }
}

/// `m` without every key whose 8-byte word `[k, k + 8)` overlaps the byte span `[lo, hi)` (an unordered map-fold: the
/// deletions do not depend on the visiting order, so no sorted key list is built).
// local
fn xav_a64_del_overlap(m: XaiIntIntMap, lo: i64, hi: i64) -> XaiIntIntMap {
    if (m.len() == 0) {
        m
    } else {
        al_map_fold((|acc: XaiIntIntMap, k: i64, _v| -> XaiIntIntMap {
            if ((k < hi) && (al_wrap((k + 8)) > lo)) {
                map_del(acc, k)
            } else {
                acc
            }
        }), m, m)
    }
}

/// `m` with every key below `lim` released (stack words under sp, which a callee, the unwinder or a signal frame may
/// overwrite): such a word loses its eligibility (bit 1) but keeps its static-address (bit 2) and dead scratch (bit 4)
/// taint, since lowering sp again exposes the same bytes; a key left with no bit is dropped.
// local
fn xav_a64_del_below(m: XaiIntIntMap, lim: i64) -> XaiIntIntMap {
    al_map_fold((|acc: XaiIntIntMap, k: i64, v: i64| -> XaiIntIntMap {
        if (k >= lim) {
            acc
        } else if ((v & 6) == 0) {
            map_del(acc, k)
        } else if ((v & 1) == 0) {
            acc
        } else {
            map_put(acc, k, (v & 6))
        }
    }), m, m)
}

/// True when GPR `r` (0..30) is closure-eligible in mask `em`.
// local
fn xav_a64_elig_reg_p(r: Val, em: i64) -> bool {
    if al_truthy(&(fixnump(r))) {
        ((r >= 0) && ((r < 31) && (!((em & xav_bit(r)) == 0))))
    } else {
        None
    }
}

/// True when a 64-bit load of `[base + off]` may yield a closure-eligible word: an own stack slot only when it was last
/// written whole by an eligible register, a TC word only in the extra-argument (512..8703) or multi-value root
/// (232..263) areas and not forged in this function, never through x26/x27 or a TC/frame/catch pointer of unknown
/// offset, and otherwise heap or global memory under the AIR-verified typed-value invariant.
// local
fn xav_a64_load_elig_p(base: i64, off: i64, st: Vec<Val>) -> bool {
    let (is_stk, boff) = xav_a64_stk_base_off(base, st);
    if al_truthy(&(is_stk)) {
        ((al_map_get_or(al_at(st, 23), al_wrap((boff + off)), 0) & 1) == 1)
    } else {
        let (is_tc, toff) = xav_a64_tc_base_off(base, al_at(st, 14));
        if al_truthy(&(is_tc)) {
            let w = al_wrap((toff + off));
            (
                ((w & 7) == 0) &&
                (
                    ((al_map_get_or(al_at(st, 24), w, 0) & 1) == 0) &&
                    (
                        (!((al_at(st, 24)).contains_key(-16))) &&
                        (((w >= 232) && (w < 264)) || ((w >= 512) && (w < 8704)))
                    )
                )
            )
        } else {
            let sa_raw = al_at(st, 25);
            let sa_all = ((sa_raw & 1073741823) | (sa_raw >> 30));
            (
                (base < 31) &&
                (
                    (!(base == 26)) &&
                    ((!(base == 27)) && (((sa_all | xav_a64_all_ptr_mask(st)) & xav_bit(base)) == 0))
                )
            )
        }
    }
}

/// True when register-offset index `x` keeps a load in heap memory: XZR, or a register that is neither a frame / stack /
/// TC / catch pointer, x26/x27, nor a static label address (with shift 0 the index is a full address operand).
// local
fn xav_a64_heap_index_p(x: i64, st: Vec<Val>) -> bool {
    if (x == 31) {
        true
    } else {
        {
            let sa_raw = al_at(st, 25);
            let sa_all = ((sa_raw & 1073741823) | (sa_raw >> 30));
            (
                (!(x == 26)) &&
                (
                    (!(x == 27)) &&
                    ((!(al_truthy(&(xav_a64_frame_ptr_reg_p(x, st))))) && ((sa_all & xav_bit(x)) == 0))
                )
            )
        }
    }
}

/// Return the closure-eligibility bits a GPR-writing `ins` generates (A7). A register is eligible when, if its low 3
/// bits are the closure tag 4, it holds a real closure: call results x0..x7, copies and `csel` of eligible registers,
/// 64-bit loads passing xav-a64-load-elig-p (a dynamic `ldr-rx` only from heap memory), an `adr-lbl-add` of a closure
/// label + 4, an `adr-ldr-x` of a value cell, `cset`, and an exact `movz`/`movk` constant (post-step `nconsts`)
/// whose low 3 bits are not 4; 0 for every other op.
// local
fn xav_a64_elig_gen(ins: Vec<Val>, st: Vec<Val>, rbit: i64, nconsts: XaiIntIntMap) -> i64 {
    let op = head(ins);
    let em = al_at(st, 22);
    let __xar_case_k = op;
    if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") {
        255
    } else if __xar_case_k == sym("cset") {
        rbit
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") {
        let rd = xav_i1(ins);
        if (nconsts.contains_key(rd) && (nconsts.get(rd) >= 0) && (!((nconsts.get(rd) & 7) == 4))) {
            rbit
        } else {
            0
        }
    } else if __xar_case_k == sym("mov-rr") {
        if al_truthy(&(xav_a64_elig_reg_p(xav_i2(ins), em))) {
            rbit
        } else {
            0
        }
    } else if __xar_case_k == sym("csel") {
        if (al_truthy(&(xav_a64_elig_reg_p(xav_i2(ins), em))) &&
            al_truthy(&(xav_a64_elig_reg_p(xav_i3(ins), em)))) {
            rbit
        } else {
            0
        }
    } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") {
        if al_truthy(&(xav_a64_load_elig_p(xav_i2(ins), xav_i3(ins), st))) {
            rbit
        } else {
            0
        }
    } else if __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldaxr-x") {
        if al_truthy(&(xav_a64_load_elig_p(xav_i2(ins), 0, st))) {
            rbit
        } else {
            0
        }
    } else if __xar_case_k == sym("ldr-rx") {
        let b = xav_i2(ins);
        let x = xav_i3(ins);
        if ((!(b == 31)) &&
            (!(b == 29)) &&
            (!(b == 28)) &&
            (!((al_at(st, 14)).contains_key(b))) &&
            (!((al_at(st, 15)).contains_key(b))) &&
            al_truthy(&(xav_a64_heap_index_p(x, st))) &&
            al_truthy(&(xav_a64_load_elig_p(b, 0, st)))) {
            rbit
        } else {
            0
        }
    } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") {
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let b = xav_i3(ins);
        let off = (if al_eq(op, sym("ldp-post")) { 0 } else { al_wrap((8 * xav_i4(ins))) });
        ((if ((r1 < 31) && al_truthy(&(xav_a64_load_elig_p(b, off, st)))) { xav_bit(r1) } else { 0 }) | if ((r2 < 31) && al_truthy(&(xav_a64_load_elig_p(b, al_wrap((off + 8)), st)))) {
            xav_bit(r2)
        } else {
            0
        })
    } else if __xar_case_k == sym("adr-lbl-add") {
        if (al_truthy(&(xav_a64_clo_lbl_p(xav_i2(ins)))) && (xav_i3(ins) == 4)) {
            rbit
        } else {
            0
        }
    } else if __xar_case_k == sym("adr-ldr-x") {
        if al_truthy(&(xav_a64_value_cell_lbl_p(xav_i2(ins)))) {
            rbit
        } else {
            0
        }
    } else {
        0
    }
}

/// Return the address-register bitmask (base, plus index for `ldr-r*`) of a GPR load `ins`, or -1 for any other op.
// local
fn xav_a64_load_addr_mask(ins: Vec<Val>) -> i64 {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") {
        xav_a64_reg_bit(xav_i2(ins), None)
    } else if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        (xav_a64_reg_bit(xav_i2(ins), None) | xav_a64_reg_bit(xav_i3(ins), None))
    } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") {
        xav_a64_reg_bit(xav_i3(ins), None)
    } else {
        -1
    }
}

/// Advance `ftop-m`: a 64-bit load of the catch top word [x28 + 208] (directly or through an exact TC pointer) and copies
/// of it hold the current top; any catch-top store or call clears the mask (the top may have changed).
// local
fn xav_a64_step_ftop(ins: Vec<Val>, st: Vec<Val>, wmask: i64) -> i64 {
    let op = head(ins);
    let f0 = (al_at(st, 27) & ((wmask & 2147483647) ^ 2147483647));
    let rd = (if (pairp(tail(ins)) && al_truthy(&(fixnump(xav_i1(ins))))) { xav_i1(ins) } else { -1 });
    if (al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || al_truthy(&(xav_a64_top_store_p(ins, st)))) {
        0
    } else if ((rd < 0) || (rd >= 31)) {
        f0
    } else if (al_eq(op, sym("mov-rr")) &&
        (xav_i2(ins) < 31) &&
        (!((al_at(st, 27) & xav_bit(xav_i2(ins))) == 0))) {
        (f0 | xav_bit(rd))
    } else if (al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) {
        let (is_tc, toff) = xav_a64_tc_base_off(xav_i2(ins), al_at(st, 14));
        if (al_truthy(&(is_tc)) && (al_wrap((toff + xav_i3(ins))) == 208)) {
            (f0 | xav_bit(rd))
        } else {
            f0
        }
    } else {
        f0
    }
}

/// Advance the static-label-address taint `sa-m` (bits 0..29 intra-procedural and direct-call static addresses; bits
/// 30..59 imprecise `clo-gen` union from indirect `blr`/`rt_call_clo`/`rt_b_funcall`/`rt_b_apply` calls): stores through
/// either half are rejected (xav-a64-check-store), and loads through low `sa-m` propagate taint and block closure
/// eligibility (xav-a64-load-elig-p).
// local
fn xav_a64_step_sa(ins: Vec<Val>, st: Vec<Val>, wmask: i64, csa: i64, xstr_b: bool) -> i64 {
    let op = head(ins);
    let sa_raw = al_at(st, 25);
    let w30 = (wmask & 1073741823);
    if (w30 == 0) {
        sa_raw
    } else if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
        let keep = (w30 ^ 1073741823);
        let is_ind = (
            al_eq(op, sym("blr")) ||
            (
                (xav_i1(ins) == "rt_call_clo") ||
                ((xav_i1(ins) == "rt_b_funcall") || (xav_i1(ins) == "rt_b_apply"))
            )
        );
        let ind_hi = (if al_truthy(&(is_ind)) { ((csa & 2199023255552) == 0) } else { None });
        let g8 = (csa & 255);
        let x0_hi = (!((csa & 8796093022208) == 0));
        let x1_hi = (!((csa & 4398046511104) == 0));
        let hi_m = ((if al_truthy(&(x0_hi)) { 1 } else { 0 }) | (if al_truthy(&(x1_hi)) { 2 } else { 0 }));
        let lo = ((sa_raw & keep) | (if al_truthy(&(ind_hi)) { 0 } else { (if al_truthy(&(is_ind)) { g8 } else { (g8 & (hi_m ^ 255)) }) }));
        let hi = (((sa_raw >> 30) & keep) | (if al_truthy(&(ind_hi)) { g8 } else { (if al_truthy(&(is_ind)) { 0 } else { hi_m }) }));
        (lo | al_wrap((hi << 30)))
    } else if (al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add"))) {
        let keep = (w30 ^ 1073741823);
        let lo = ((sa_raw & keep) | w30);
        let hi = ((sa_raw >> 30) & keep);
        (lo | al_wrap((hi << 30)))
    } else if ((sa_raw == 0) &&
        (al_at(st, 28) == 0) &&
        al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("cset") || __xar_case_k == sym("movk") || __xar_case_k == sym("csel") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") {
                true
            } else {
                (xav_a64_load_addr_mask(ins) < 0)
            }
        }))) {
        0
    } else {
        let keep = (w30 ^ 1073741823);
        let sa = (sa_raw & 1073741823);
        let hi = (sa_raw >> 30);
        let sa0 = (sa & keep);
        let hi0 = (hi & keep);
        let lm = xav_a64_load_addr_mask(ins);
        if al_truthy(&(xav_a64_fp_to_gpr_op_p(op))) {
            if ((al_at(st, 28) & xav_a64_fp_src_mask(ins)) == 0) {
                (sa0 | al_wrap((hi0 << 30)))
            } else {
                ((sa0 | w30) | al_wrap((hi0 << 30)))
            }
        } else if (al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-post"))) {
            if ((sa_raw == 0) &&
                ((al_at(st, 23)).len() == 0) &&
                ((al_at(st, 24)).len() == 0) &&
                al_eq(op, sym("ldp-off")) &&
                (xav_i3(ins) == 29) &&
                al_truthy(&(al_at(st, 1))) &&
                (al_wrap((al_at(st, 3) + al_wrap((8 * xav_i4(ins))))) >= al_at(st, 0))) {
                0
            } else {
                xav_a64_step_sa_ldp(ins, st, sa0, sa, hi0, hi, w30)
            }
        } else if (lm >= 0) {
            let lm1 = if al_truthy(&(xstr_b)) {
                (lm & (xav_a64_reg_bit(xav_i2(ins), None) ^ 2147483647))
            } else {
                lm
            };
            let l_sa = if (!((lm1 & sa) == 0)) {
                true
            } else {
                (if (!al_truthy(&(xstr_b))) { xav_a64_load_reads_sa_p(ins, st) } else { None })
            };
            let l_hi = if (!((lm1 & hi) == 0)) {
                true
            } else {
                if (!al_truthy(&(xstr_b))) {
                    (if ((al_at(st, 23)).len() > 0) { xav_a64_load_reads_hi_p(ins, st) } else { None })
                } else {
                    None
                }
            };
            ((if al_truthy(&(l_sa)) { (sa0 | w30) } else { sa0 }) | al_wrap(((if al_truthy(&(l_hi)) { (hi0 | w30) } else { hi0 }) << 30)))
        } else if (al_eq(op, sym("and-bm")) &&
            (xav_i4(ins) <= 15) &&
            ((al_wrap((xav_i4(ins) + (al_wrap((64 - xav_i3(ins))) & 63))) < 16) || (xav_i3(ins) == 61))) {
            (sa0 | al_wrap((hi0 << 30)))
        } else {
            let rm = xav_a64_gpr_val_read_mask(ins);
            let nlo = (if ((rm & sa) == 0) { sa0 } else { (sa0 | w30) });
            let nhi = (if ((rm & hi) == 0) { hi0 } else { (hi0 | w30) });
            (nlo | al_wrap((nhi << 30)))
        }
    }
}

/// True when `op` moves or converts an FP/SIMD register into a GPR.
// local
fn xav_a64_fp_to_gpr_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        true
    } else {
        None
    }
}

/// True when load `ins` may read a static-address tainted word of the own frame or thread context: an overlapping tainted
/// stack or TC word, a frame read below sp (a callee's stale data), or a register-offset load whose base or index is a
/// frame/stack/TC pointer (its slot is unknown). Spilling a label address and reloading it therefore keeps the taint.
// local
fn xav_a64_load_reads_sa_p(ins: Vec<Val>, st: Vec<Val>) -> bool {
    let op = head(ins);
    let w = xav_a64_load_width(op);
    let di = xav_a64_dyn_index(ins);
    if (w == 0) {
        None
    } else if (di >= 0) {
        let b = xav_i2(ins);
        if (b == 31) {
            true
        } else {
            al_or(
                xav_a64_frame_ptr_reg_p(b, st),
                || (if (di < 31) { xav_a64_frame_ptr_reg_p(di, st) } else { None })
            )
        }
    } else {
        let b = if (al_eq(op, sym("ldp-off")) ||
                al_eq(op, sym("ldp-post")) ||
                al_eq(op, sym("ldp-d-off")) ||
                al_eq(op, sym("ldp-q-off"))) {
            xav_i3(ins)
        } else {
            xav_i2(ins)
        };
        let off = xav_a64_load_off(ins);
        let (is_stk, boff) = xav_a64_stk_base_off(b, st);
        if al_truthy(&(is_stk)) {
            let lo = al_wrap((boff + off));
            if (lo < al_at(st, 0)) {
                true
            } else {
                xav_a64_word_bit_overlap_p(al_at(st, 23), lo, al_wrap((lo + w)), 2)
            }
        } else {
            let (is_tc, toff) = xav_a64_tc_base_off(b, al_at(st, 14));
            if al_truthy(&(is_tc)) {
                {
                    let lo = al_wrap((toff + off));
                    al_or(
                        xav_a64_word_bit_overlap_p(al_at(st, 24), lo, al_wrap((lo + w)), 2),
                        || if (al_at(st, 24)).contains_key(-16) {
                            xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + w)))
                        } else {
                            None
                        }
                    )
                }
            } else {
                None
            }
        }
    }
}

/// Return the data register stored whole into the 8-byte word at `w` by a GPR store `ins` spanning from `elo`
/// (`str-x`/`stur-x` Rt, `stp-off`/`stp-pre` Rt1 or Rt2), or -1 for any partial, FP/SIMD or other store.
// local
fn xav_a64_word_src(ins: Vec<Val>, w: i64, elo: i64) -> i64 {
    let op = head(ins);
    if (!((elo & 7) == 0)) {
        -1
    } else if ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && (w == elo)) {
        xav_i1(ins)
    } else if ((al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-pre"))) && (w == elo)) {
        xav_i1(ins)
    } else if ((al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-pre"))) && (w == al_wrap((elo + 8)))) {
        xav_i2(ins)
    } else {
        -1
    }
}

/// True when a GPR store `ins` writes a static-address tainted data register (`sa`) into memory (Rt, and Rt2 of a pair).
// local
fn xav_a64_store_data_sa_p(ins: Vec<Val>, sa: i64) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("str-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") {
        (!((sa & xav_a64_reg_bit(xav_i1(ins), None)) == 0))
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") {
        (!((sa & (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))) == 0))
    } else {
        None
    }
}

/// True when x9 of `st` is a guarded closure that is no static closure record: no static-label-address taint (sa-m),
/// which every `adr-lbl` / `adr-lbl-add` result carries, so a 40-byte record without captured slots never becomes the
/// environment of a function that reads x9 (xav-sclo-err).
// local
fn xav_a64_env_x9_ok_p(st: Vec<Val>) -> bool {
    ((!((al_at(st, 11) & 512) == 0)) && ((al_at(st, 25) & 549755814400) == 0))
}

/// Check per-instruction policy rules (calls, indirect calls, `adr-lbl`/`adr-str-x`, and FP/SIMD pointer escape).
// local
fn xav_a64_check_inst_policy(ins: Vec<Val>, st: Vec<Val>, fn_entries: XaiStrSet, local_lbls: XaiStrSet, strict_p: bool, fn_name: String, idx: i64, ctx: Vec<Val>) -> String {
    let op = head(ins);
    if al_eq(op, sym("bl")) {
        let pe = xav_a64_target_policy_err(xav_i1(ins), fn_entries, strict_p, fn_name, idx);
        if (pe == "") {
            xav_a64_sink_err(xav_i1(ins), st, fn_entries, ctx, fn_name, idx)
        } else {
            pe
        }
    } else if al_eq(op, sym("blr")) {
        let bad0 = (255 & (xav_a64_all_ptr_mask(st) | al_at(st, 33)));
        let am = if ((!(bad0 == 0)) || (!(al_at(al_at(ctx, 9), 4) == 0))) {
            xav_env_a_clo_use(al_at(ctx, 3), al_wrap((idx - 1)), 32, xav_i1(ins), true)
        } else {
            0
        };
        let bad = (bad0 & am);
        if ((al_at(st, 12) & xav_bit(xav_i1(ins))) == 0) {
            concat(fn_name, "@", idx.to_string(), ": unvalidated indirect call blr x", xav_i1(ins).to_string())
        } else if ((al_at(st, 11) & xav_bit(9)) == 0) {
            concat(fn_name, "@", idx.to_string(), ": closure call blr x", xav_i1(ins).to_string(), " without a guarded closure environment in x9")
        } else if (!(al_truthy(&(xav_a64_env_wr_p(st, xav_i1(ins)))))) {
            concat(fn_name, "@", idx.to_string(), ": closure call blr x", xav_i1(ins).to_string(), " with the code word of a guarded closure", " other than the closure environment x9 (mixed closure code word and environment)")
        } else if (!(bad == 0)) {
            concat(fn_name, "@", idx.to_string(), ": frame/stack/TC pointer passed in x", (xav_first_bit_loop(bad, 0)).to_string(), " to closure call blr")
        } else {
            xav_a64_sa_ind_store_err(st, ctx, am, fn_name, idx, "closure call blr")
        }
    } else if (al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add"))) {
        xav_a64_adr_policy_err(xav_i2(ins), fn_entries, local_lbls, strict_p, fn_name, idx)
    } else if al_eq(op, sym("adr-ldr-x")) {
        xav_a64_adr_ldr_policy_err(xav_i2(ins), fn_entries, fn_name, idx)
    } else if al_eq(op, sym("adr-str-x")) {
        let glbl = xav_i3(ins);
        if (!(stringp(glbl) &&
            (al_truthy(&(xav_str_starts_with_p(glbl, "xglb_"))) ||
                al_truthy(&(xav_str_starts_with_p(glbl, "xpc_")))))) {
            concat(fn_name, "@", idx.to_string(), ": forbidden adr-str-x to non-global/counter label: ", glbl.to_string())
        } else if (!((xav_a64_gpr_val_read_mask(ins) & (xav_a64_all_ptr_mask(st) | al_at(st, 33))) == 0)) {
            concat(fn_name, "@", idx.to_string(), ": forbidden adr-str-x escaping TC/frame/stack pointer to global: ", glbl)
        } else {
            ""
        }
    } else if (al_eq(op, sym("fmov-dx")) ||
        al_eq(op, sym("fmov-sx")) ||
        al_eq(op, sym("scvtf-dx")) ||
        al_eq(op, sym("v-dup-gpr"))) {
        if (!((xav_a64_gpr_val_read_mask(ins) & (xav_a64_all_ptr_mask(st) | al_at(st, 33))) == 0)) {
            concat(fn_name, "@", idx.to_string(), ": forbidden move of TC/frame/stack pointer into FP/SIMD register")
        } else {
            ""
        }
    } else {
        ""
    }
}

/// Update saved catch-top spill tracking `(flags, x9-save-sp)` across one instruction, invalidating `x9-save-sp`
/// if any stack store overlaps `[x9-save-sp, x9-save-sp + 16)` or if `sp` rises above it.
// local
fn xav_a64_step_x9_save(ins: Vec<Val>, st: Vec<Val>, wmask: i64, nsp: i64, f1: i64) -> (i64, i64) {
    let x9s = al_at(st, 21);
    if (al_eq(head(ins), sym("stp-pre")) &&
        (ins == vec![sym("stp-pre"), 9, 30, 31, -2]) &&
        (!((f1 & 2) == 0))) {
        ((f1 | 4), nsp)
    } else if (al_eq(head(ins), sym("ldp-post")) &&
        (ins == vec![sym("ldp-post"), 9, 30, 31, 2]) &&
        (!((f1 & 4) == 0)) &&
        (x9s < 0) &&
        (al_at(st, 0) == x9s)) {
        (((f1 & (4 ^ 67108863)) | 2), 0)
    } else {
        let f_w9 = (if (!((wmask & xav_bit(9)) == 0)) { (f1 & (2 ^ 67108863)) } else { f1 });
        let clob = if (x9s >= 0) {
            None
        } else {
            if (nsp > x9s) {
                true
            } else {
                {
                    let (is_st, base, lo, hi) = xav_a64_store_span(ins);
                    if (!al_truthy(&(is_st))) {
                        None
                    } else {
                        let (is_stk, boff) = xav_a64_stk_base_off(base, st);
                        if al_truthy(&(is_stk)) {
                            ((al_wrap((boff + lo)) < al_wrap((x9s + 16))) && (al_wrap((boff + hi)) > x9s))
                        } else {
                            None
                        }
                    }
                }
            }
        };
        if al_truthy(&(clob)) {
            ((f_w9 & (4 ^ 67108863)), 0)
        } else {
            (f_w9, x9s)
        }
    }
}

/// Advance the closure masks across one instruction: `clo-m` (guarded closures, kept by copies), `clofn-m` (code words
/// loaded by `ldur-x d s 4` from a guarded, untainted closure) and `elig-m` (xav-a64-elig-gen on written GPRs).
// local
fn xav_a64_step_clo(ins: Vec<Val>, st: Vec<Val>, wmask: i64, nconsts: XaiIntIntMap) -> (i64, i64, i64) {
    let op = head(ins);
    let keep = (wmask ^ 2147483647);
    let rd = (if (pairp(tail(ins)) && al_truthy(&(fixnump(xav_i1(ins))))) { xav_i1(ins) } else { -1 });
    let rbit = (if ((rd >= 0) && (rd < 31) && (!((wmask & xav_bit(rd)) == 0))) { xav_bit(rd) } else { 0 });
    let clo0 = (al_at(st, 11) & keep);
    let clofn0 = (al_at(st, 12) & keep);
    ((if (al_eq(op, sym("mov-rr")) &&
        (rbit > 0) &&
        (xav_i2(ins) < 31) &&
        (!((al_at(st, 11) & xav_bit(xav_i2(ins))) == 0))) { (clo0 | rbit) } else { (if (al_eq(op, sym("adr-lbl-add")) &&
        (rbit > 0) &&
        al_truthy(&(xav_a64_clo_lbl_p(xav_i2(ins)))) &&
        (xav_i3(ins) == 4)) { (clo0 | rbit) } else { clo0 }) }), if (al_eq(op, sym("ldur-x")) &&
            (rbit > 0) &&
            (xav_i3(ins) == 4) &&
            (!((al_at(st, 11) & xav_bit(xav_i2(ins))) == 0)) &&
            (((xav_a64_all_ptr_mask(st) | al_at(st, 33)) & xav_bit(xav_i2(ins))) == 0)) {
        (clofn0 | rbit)
    } else {
        clofn0
    }, ((al_at(st, 22) & keep) | (xav_a64_elig_gen(ins, st, rbit, nconsts) & wmask)))
}

/// True when GPR `s` holds the value of x9 in environment word `e` (x9 itself or a Q copy among x0..x28).
// local
fn xav_a64_env_x9_p(e: i64, s: Val) -> bool {
    if al_truthy(&(fixnump(s))) {
        ((s >= 0) && ((s < 29) && ((s == 9) || (!((e & xav_bit(s)) == 0)))))
    } else {
        None
    }
}

/// Environment word (slot 30) after `ins` from `st` (`wmask` its GPR write mask, `nclofn` the post-step clofn-m): a
/// write that may change x9 empties Q and WR (`mov-rr x9, s` of a register outside Q restarts Q as {s}; a copy from x9
/// or a Q register keeps x9's value); a `mov-rr` copy of x9 or a Q register joins Q, any other write leaves it; the
/// code-word load `ldur-x d s 4` of a guarded closure is WR when `s` is x9 or in Q. WR stays a subset of clofn-m, so
/// a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from as the environment;
/// EN survives exactly while x9 keeps its value.
// local
fn xav_a64_step_env(ins: Vec<Val>, st: Vec<Val>, wmask: i64, nclofn: i64) -> i64 {
    let ew = al_at(st, 30);
    if ((wmask & 1073741823) == 0) {
        (ew & (288230376151711744 | (536870911 | al_wrap(((nclofn & 536870911) << 29)))))
    } else {
        let op = head(ins);
        let en = (ew & 288230376151711744);
        let q = (ew & 536870911);
        let wr = ((ew >> 29) & 536870911);
        let keep = ((wmask ^ -1) & 536870911);
        let q1 = (q & keep);
        let wr1 = ((wr & keep) & nclofn);
        let mv = al_eq(op, sym("mov-rr"));
        let d = (if pairp(tail(ins)) { xav_i1(ins) } else { -1 });
        let s = if ((al_truthy(&(mv)) || al_eq(op, sym("ldur-x"))) && pairp(tail(tail(ins)))) {
            xav_i2(ins)
        } else {
            -1
        };
        let s_x9 = xav_a64_env_x9_p(q, s);
        if (!((wmask & 512) == 0)) {
            if (al_truthy(&(mv)) && (d == 9) && al_truthy(&(s_x9))) {
                (en | (q | al_wrap(((wr & nclofn) << 29))))
            } else if (al_truthy(&(mv)) && (d == 9) && al_truthy(&(fixnump(s))) && (s >= 0) && (s < 29)) {
                xav_bit(s)
            } else {
                0
            }
        } else if (al_truthy(&(mv)) && al_truthy(&(s_x9)) && al_truthy(&(fixnump(d))) && (d >= 0) && (d < 29)) {
            (en | ((q1 | xav_bit(d)) | al_wrap((wr1 << 29))))
        } else if (al_eq(op, sym("ldur-x")) &&
            al_truthy(&(s_x9)) &&
            (xav_i3(ins) == 4) &&
            al_truthy(&(fixnump(d))) &&
            (d >= 0) &&
            (d < 29)) {
            (en | (q1 | al_wrap((((wr1 | xav_bit(d)) & nclofn) << 29))))
        } else {
            (en | (q1 | al_wrap((wr1 << 29))))
        }
    }
}

/// True when code-word register `r` holds the code word of a guarded closure bit-identical to x9 (env-w WR, slot 30).
// local
fn xav_a64_env_wr_p(st: Vec<Val>, r: Val) -> bool {
    if al_truthy(&(fixnump(r))) {
        ((r >= 0) && ((r < 29) && (!(((al_at(st, 30) >> 29) & xav_bit(r)) == 0))))
    } else {
        None
    }
}

/// Step one non-branch AArch64 instruction (including `bl`/`blr`), returning `(values ok next-st err)`.
// local
fn xav_a64_step_inst(ins: Vec<Val>, st: Vec<Val>, fn_entries: XaiStrSet, local_lbls: XaiStrSet, strict_p: bool, fn_name: String, idx: i64, next_brk: bool, in_pat: bool, t2_in_b: i64, ctx: Vec<Val>) -> (bool, Vec<Val>, String) {
    let op = head(ins);
    let wmask = xav_a64_gpr_write_mask(ins);
    let w30 = (wmask & 1073741823);
    let is_call = (al_eq(op, sym("bl")) || al_eq(op, sym("blr")));
    let nonst_gpr = (
        (!(w30 == 0)) &&
        (
            (!al_truthy(&(is_call))) &&
            (!(al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("adr-str-x") {
                    true
                } else {
                    None
                }
            }))))
        )
    );
    let pure_alu = if al_truthy(&(nonst_gpr)) {
        {
            let __xar_case_k = op;
            if __xar_case_k == sym("movn") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") {
                true
            } else {
                None
            }
        }
    } else {
        None
    };
    let e_st = if al_truthy(&(nonst_gpr)) {
        ""
    } else {
        xav_a64_check_store(ins, st, strict_p, fn_name, idx, in_pat, al_at(ctx, 10))
    };
    if (!(e_st == "")) {
        (None, st, e_st)
    } else {
        let (e_res, nhp_rem) = if (((wmask & 470024192) == 0) && (!al_truthy(&(is_call)))) {
    ("", al_at(st, 10))
} else {
    xav_a64_check_reserved_writes(ins, st, wmask, strict_p, fn_name, idx)
};
        let e_pol = (if (!(e_res == "")) { e_res } else { (if al_truthy(&(pure_alu)) { "" } else { xav_a64_inst_policy_err(ins, st, fn_entries, local_lbls, strict_p, fn_name, idx, t2_in_b, ctx) }) });
        if (!(e_pol == "")) {
            (None, st, e_pol)
        } else {
            let (okf, nsp, nfr, nfps, nfpo, ef) = if (((wmask & 1610612736) == 0) &&
        (!(al_eq(op, sym("stp-pre")) || al_eq(op, sym("ldp-post")) || al_truthy(&(is_call)))) &&
        (!(pairp(tail(ins)) && (xav_i1(ins) == 31)))) {
    (true, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), "")
} else {
    xav_a64_step_frame(ins, st, wmask, fn_name, idx, next_brk)
};
            if (!al_truthy(&(okf))) {
                (None, st, ef)
            } else {
                let (ndirty0, nsaves0) = if (al_truthy(&(nonst_gpr)) && ((wmask & 66584576) == 0)) {
    (al_at(st, 4), al_at(st, 5))
} else {
    xav_a64_step_cs(ins, st, wmask)
};
                let (ndirty, nsaves1) = (if (!(w30 == 0)) { (ndirty0, nsaves0) } else { xav_a64_step_cs_fp(ins, st, ndirty0, nsaves0) });
                let nsaves = (if (al_truthy(&(al_at(st, 2))) && (!al_truthy(&(nfps)))) { HashMap::new() } else { nsaves1 });
                let (nub, num) = if (((wmask & 2147483647) == 0) ||
        ((al_at(st, 7) == 0) &&
            al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("csel") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
                    true
                } else {
                    None
                }
            })))) {
    (al_at(st, 6), al_at(st, 7))
} else {
    xav_a64_step_ubnds(ins, al_at(st, 6), al_at(st, 7), wmask)
};
                let (ntc, nstk, nunk, nctop, nccand, ncrec) = if ((nsp == al_at(st, 0)) &&
        al_eq(nfr, al_at(st, 1)) &&
        (nfpo == al_at(st, 3)) &&
        (((wmask & 2147483647) == 0) ||
            (((al_at(st, 14)).len() == 0) &&
                ((al_at(st, 15)).len() == 0) &&
                (al_at(st, 16) == 0) &&
                (al_at(st, 17) == 0) &&
                (al_at(st, 18) == 0) &&
                (al_at(st, 19) == 0) &&
                al_truthy(&({
                    let __xar_case_k = op;
                    if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("cset") || __xar_case_k == sym("movk") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
                        true
                    } else {
                        None
                    }
                }))))) {
    (al_at(st, 14), al_at(st, 15), al_at(st, 16), al_at(st, 17), al_at(st, 18), al_at(st, 19))
} else {
    xav_a64_step_ptrs(ins, st, wmask, nfr, nsp, nfpo, t2_in_b)
};
                let nconsts0 = if (((wmask & 2147483647) == 0) ||
                        (((al_at(st, 13)).len() == 0) &&
                            (!(al_eq(op, sym("movz")) ||
                                al_eq(op, sym("movn")) ||
                                al_eq(op, sym("adr-lbl")) ||
                                al_eq(op, sym("adr-lbl-add")))))) {
                    al_at(st, 13)
                } else {
                    xav_a64_step_consts(ins, al_at(st, 13), wmask, fn_entries, strict_p, fn_name, (al_at(al_at(ctx, 9), 7)).contains_key(fn_name), al_at(al_at(ctx, 9), 9))
                };
                let nconsts1 = if (!nconsts0.contains_key(101)) {
                    nconsts0
                } else {
                    xav_a64_inval_disc_consts(nconsts0, ins, st, wmask, nsp)
                };
                let hwm = xav_a64_hp_wmask(ins, wmask);
                let nhp_pre = xav_a64_step_hp_pre(ins, al_at(st, 8), al_at(st, 13), al_at(st, 6), al_at(st, 7), hwm);
                let keep = (wmask ^ 2147483647);
                let hp_cand = (if (!((hwm & (xav_bit(27) | xav_bit(26))) == 0)) { 0 } else { (al_at(st, 9) & keep) });
                let f0 = (al_at(st, 20) & if (al_truthy(&(is_call)) ||
                        ((al_eq(op, sym("str-x")) ||
                                al_eq(op, sym("stur-x")) ||
                                al_eq(op, sym("stp-off")) ||
                                al_eq(op, sym("stp-pre"))) &&
                            al_truthy(&(xav_a64_top_store_p(ins, st))))) {
                    (9 ^ 67108863)
                } else {
                    (1 ^ 67108863)
                });
                let f0b = (if (al_eq(op, sym("bl")) && (xav_i1(ins) == "rt_alloc")) { (f0 | 1) } else { f0 });
                let f1 = if al_truthy(&(xav_a64_mv_flags_active_p(op, ins, f0b, is_call, ctx))) {
                    xav_a64_step_mv_flags(ins, st, f0b, wmask, al_at(ctx, 4), al_at(ctx, 2))
                } else {
                    f0b
                };
                let ncd = (if al_truthy(&(is_call)) { xav_a64_step_cd(ins, st, wmask, al_at(ctx, 1)) } else { (if ((al_at(st, 33) == 0) || ((wmask & 2147483647) == 0)) { al_at(st, 33) } else { xav_a64_step_cd(ins, st, wmask, al_at(ctx, 1)) }) });
                let nus = if ((al_at(st, 32)).is_none() && (nsp == al_at(st, 0))) {
                    None
                } else {
                    xav_a64_step_us(ins, st, nsp)
                };
                let (clo_m, clofn_m, nelig) = (if ((wmask & 2147483647) == 0) { (al_at(st, 11), al_at(st, 12), al_at(st, 22)) } else { (if al_truthy(&(pure_alu)) { ((al_at(st, 11) & keep), (al_at(st, 12) & keep), (al_at(st, 22) & keep)) } else { xav_a64_step_clo(ins, st, wmask, nconsts1) }) });
                let csa = (if al_truthy(&(is_call)) { xav_a64_call_sa_pack(ins, st, ctx) } else { 0 });
                let (neslots, ntcf) = if (al_truthy(&(nonst_gpr)) && (nsp == al_at(st, 0))) {
    (al_at(st, 23), al_at(st, 24))
} else {
    xav_a64_step_words(ins, st, nsp, csa, al_at(al_at(ctx, 9), 8))
};
                let (f2, nx9s) = if ((al_at(st, 21) >= 0) && ((wmask & 512) == 0) && (!(al_eq(op, sym("stp-pre"))))) {
    (f1, al_at(st, 21))
} else {
    xav_a64_step_x9_save(ins, st, wmask, nsp, f1)
};
                let f2b = if al_truthy(&(is_call)) {
                    ((f2 & (33554432 ^ 67108863)) | (if (!((csa & 2199023255552) == 0)) { 33554432 } else { 0 }))
                } else {
                    f2
                };
                let nconsts = {
                    let nc1 = if ((!al_truthy(&(nonst_gpr))) && nconsts1.contains_key(4000)) {
                        xav_a64_consts_slot_inval(nconsts1, ins, st)
                    } else {
                        nconsts1
                    };
                    let __xar_case_k = op;
                    if __xar_case_k == sym("bl") || __xar_case_k == sym("csel") || __xar_case_k == sym("cset") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("adr-lbl-add") {
                        xav_a64_step_consts_extra(op, ins, st, ctx, csa, nc1, idx)
                    } else {
                        nc1
                    }
                };
                let sa_zero = ((al_at(st, 25) == 0) && ((csa == 0) && (al_at(st, 28) == 0)));
                let lw = if (al_truthy(&(sa_zero)) &&
                        (!al_truthy(&(pure_alu))) &&
                        (!(al_eq(op, sym("mov-rr")))) &&
                        (!(al_eq(op, sym("add-i"))))) {
                    xav_a64_load_width(op)
                } else {
                    0
                };
                let nsa = (if (w30 == 0) { al_at(st, 25) } else { (if (al_truthy(&(sa_zero)) &&
                    (lw == 0) &&
                    (!(al_eq(op, sym("adr-lbl")))) &&
                    (!(al_eq(op, sym("adr-lbl-add"))))) { 0 } else { xav_a64_step_sa(ins, st, wmask, csa, if (al_eq(op, sym("ldr-rb")) ||
                        al_eq(op, sym("ldr-rx")) ||
                        al_eq(op, sym("ldr-rw")) ||
                        al_eq(op, sym("ldr-rh"))) {
                    xav_a64_ro_load_ok_p(ins, al_map_get_or(al_at(st, 13), xav_i2(ins), 0), al_at(st, 6), al_at(st, 7))
                } else {
                    None
                }) }) });
                let nfsa = if (al_truthy(&(sa_zero)) && ((!(w30 == 0)) || (lw == 0))) {
                    0
                } else {
                    xav_a64_step_fsa(ins, st, csa)
                };
                let nst0 = xav_a64_mk_st(nsp, nfr, nfps, nfpo, ndirty, nsaves, nub, num, nhp_pre, hp_cand, nhp_rem, clo_m, clofn_m, nconsts, ntc, nstk, nunk, nctop, nccand, ncrec, f2b, nx9s, (if (ncd == 0) { nelig } else { (nelig & (ncd ^ 2147483647)) }), neslots, ntcf, nsa, al_at(st, 26), if ((al_at(st, 27) == 0) && (!(al_eq(op, sym("ldr-x")))) && (!(al_eq(op, sym("ldur-x"))))) {
                    0
                } else {
                    xav_a64_step_ftop(ins, st, wmask)
                }, nfsa, if ((al_at(st, 29) == 0) && (!(al_eq(op, sym("ldr-x")))) && (!(al_eq(op, sym("ldur-x"))))) {
                    0
                } else {
                    xav_a64_step_fuel(ins, st, wmask)
                }, if ((al_at(st, 30) == 0) && (!(al_eq(op, sym("mov-rr")))) && (!(al_eq(op, sym("ldur-x"))))) {
                    0
                } else {
                    xav_a64_step_env(ins, st, wmask, clofn_m)
                }, al_at(st, 31), nus, ncd);
                (true, if ((al_at(st, 31) == 0) &&
                        ((al_truthy(&(nonst_gpr)) &&
                                (((al_at(st, 23)).len() == 0) || (!(al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x")))))) ||
                            (!(al_truthy(&(is_call)) ||
                                al_eq(op, sym("str-x")) ||
                                al_eq(op, sym("stur-x")) ||
                                al_eq(op, sym("stp-off")) ||
                                al_eq(op, sym("stp-pre")) ||
                                ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) && ((al_at(st, 23)).len() > 0)))))) {
                    nst0
                } else {
                    xav_a64_step_post(ins, st, nst0, al_at(ctx, 7))
                }, "")
            }
        }
    }
}

/// Return true when AArch64 opcode `op` terminates a basic block.
// local
fn xav_a64_term_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("b") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// Build `(imap bmap l2b local-lbls)` for one AArch64 function's instruction list.
// local
fn xav_a64_index_loop(insts: Vec<Val>, idx: i64, cur_s: i64, nb: i64, prev_term: bool, blks_rev: Vec<Val>, l2b: XaiStrIntMap, llbls: XaiStrSet) -> Vec<Val> {
    if insts.is_none() {
        let b2 = (if (idx > cur_s) { cons(cons(cur_s, idx), blks_rev) } else { blks_rev });
        vec![reverse(b2), l2b, llbls]
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { None });
        let is_lbl = al_eq(op, sym("lbl"));
        let split = (if (idx > cur_s) { (if al_truthy(&(is_lbl)) { is_lbl } else { prev_term }) } else { None });
        let blks1 = (if al_truthy(&(split)) { cons(cons(cur_s, idx), blks_rev) } else { blks_rev });
        let ns = (if al_truthy(&(split)) { idx } else { cur_s });
        let nb1 = (if al_truthy(&(split)) { al_wrap((nb + 1)) } else { nb });
        let lk = (if al_truthy(&(is_lbl)) { xav_lbl_key(xav_i1(ins)) } else { None });
        let l2b1 = (if al_truthy(&(is_lbl)) { map_put(l2b, lk, nb1) } else { l2b });
        let ll1 = (if al_truthy(&(is_lbl)) { map_put(llbls, lk, true) } else { llbls });
        xav_a64_index_loop(tail(insts), al_wrap((idx + 1)), ns, nb1, xav_a64_term_op_p(op), blks1, l2b1, ll1)
    }
}

/// Validate all instructions in `imap` linearly (opcode legality, operand bounds, `brk`, `--strict-unpriv`, `--allow-priv-isa`).
// local
fn xav_a64_precheck_loop_opts(imap: Vec<Val>, i: i64, n: i64, prev_trap_bl: bool, fn_name: String, strict_p: bool, allow_priv: bool) -> String {
    if (i >= n) {
        ""
    } else {
        let ins = al_at(imap, i);
        let e = xav_a64_check_inst_op(ins, fn_name, i, prev_trap_bl, strict_p, allow_priv);
        if (!(e == "")) {
            e
        } else {
            let is_trap_bl = if pairp(ins) {
                (if al_eq(head(ins), sym("bl")) { xav_a64_trap_lbl_p(xav_i1(ins)) } else { None })
            } else {
                None
            };
            xav_a64_precheck_loop_opts(imap, al_wrap((i + 1)), n, is_trap_bl, fn_name, strict_p, allow_priv)
        }
    }
}

/// Validate all instructions in `imap` linearly with `--allow-priv-isa` disabled (interprocedural CFG builder entrypoint).
// local
fn xav_a64_precheck_loop(imap: Vec<Val>, i: i64, n: i64, prev_trap_bl: bool, fn_name: String, strict_p: bool) -> String {
    xav_a64_precheck_loop_opts(imap, i, n, prev_trap_bl, fn_name, strict_p, None)
}

/// Clone an AArch64 34-slot abstract state vector for an edge refinement.
// local
fn xav_a64_st_clone(st: Vec<Val>) -> Vec<Val> {
    vec![
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3),
        al_at(st, 4),
        al_at(st, 5),
        al_at(st, 6),
        al_at(st, 7),
        al_at(st, 8),
        al_at(st, 9),
        al_at(st, 10),
        al_at(st, 11),
        al_at(st, 12),
        al_at(st, 13),
        al_at(st, 14),
        al_at(st, 15),
        al_at(st, 16),
        al_at(st, 17),
        al_at(st, 18),
        al_at(st, 19),
        al_at(st, 20),
        al_at(st, 21),
        al_at(st, 22),
        al_at(st, 23),
        al_at(st, 24),
        al_at(st, 25),
        al_at(st, 26),
        al_at(st, 27),
        al_at(st, 28),
        al_at(st, 29),
        al_at(st, 30),
        al_at(st, 31),
        al_at(st, 32),
        al_at(st, 33)
    ]
}

/// Apply `(r < u)` to `st`, also tightening `sr` to `u - c` when `imap[i0 - 2]` is `(add-i r sr c)` on non-wrapping `sr`.
// local
fn xav_a64_st_with_ubnd_add(st: Vec<Val>, imap: Vec<Val>, s: i64, i0: i64, r: i64, u: i64) -> Vec<Val> {
    let st1 = xav_a64_st_with_ubnd(st, r, u);
    if (i0 < al_wrap((s + 2))) {
        st1
    } else {
        let p2 = al_at(imap, al_wrap((i0 - 2)));
        if (al_eq(head(p2), sym("add-i")) &&
            (xav_i1(p2) == r) &&
            al_truthy(&(fixnump(xav_i2(p2)))) &&
            (xav_i2(p2) >= 0) &&
            (xav_i2(p2) < 30) &&
            (!(xav_i2(p2) == r)) &&
            al_truthy(&(fixnump(xav_i3(p2)))) &&
            (xav_i3(p2) >= 1) &&
            (xav_i3(p2) < u) &&
            (!((al_at(st, 7) & xav_bit(xav_i2(p2))) == 0))) {
            xav_a64_st_with_ubnd(st1, xav_i2(p2), al_wrap((u - xav_i3(p2))))
        } else {
            st1
        }
    }
}

/// Apply an unsigned upper-bound refinement `(r < u)` onto an AArch64 abstract state.
// local
fn xav_a64_st_with_ubnd(st: Vec<Val>, r: i64, u: i64) -> Vec<Val> {
    let (nu, nm) = xav_a64_ubnd_tighten(al_at(st, 6), al_at(st, 7), r, u);
    map_put(map_put(xav_a64_st_clone(st), 6, nu), 7, nm)
}

/// `st` with the static-label taint (both `sa-m` halves) of `r` dropped: used only on edges that prove `r` equals a
/// small constant (`cbz` taken, `cmp-i r k` + `eq` taken / `ne` fallthrough), never on range bounds, since a value in
/// `[0, 4096)` may still carry bits of a label address (e.g. its low 12 bits).
// local
fn xav_a64_st_drop_sa(st: Vec<Val>, r: i64) -> Vec<Val> {
    let sa = al_at(st, 25);
    if ((!(sa == 0)) &&
        (r >= 0) &&
        (r < 30) &&
        (!((((sa & 1073741823) | (sa >> 30)) & xav_bit(r)) == 0))) {
        let k = (xav_bit(r) ^ 1073741823);
        map_put(xav_a64_st_clone(st), 25, ((sa & k) | al_wrap((((sa >> 30) & k) << 30))))
    } else {
        st
    }
}

/// Set bit `bit` on slot `slot` of an AArch64 abstract state (for `hp-cand`, `clo-m`, `flags` edge refinements).
// local
fn xav_a64_st_set_bit(st: Vec<Val>, slot: i64, bit: i64) -> Vec<Val> {
    let nv = xav_a64_st_clone(st);
    map_put(nv, slot, (al_at(st, slot) | bit))
}

/// Promote `r` to verified catch-record `crec-m` (clearing `unk-m` and `ccand-m` bits) on a proven `< x28+63392` edge.
// local
fn xav_a64_st_promote_crec(st: Vec<Val>, r: i64) -> Vec<Val> {
    let b = xav_bit(r);
    let clr = (b ^ 2147483647);
    let nv = xav_a64_st_clone(st);
    map_put(map_put(map_put(nv, 16, (al_at(st, 16) & clr)), 18, (al_at(st, 18) & clr)), 19, (al_at(st, 19) | b))
}

/// Record a proven nursery limit check (`r <= x26`): set `hp-cand` bit and lift `hp-rem` if `hp-pre[r] > 0`.
// local
fn xav_a64_st_prove_hp(st: Vec<Val>, r: i64) -> Vec<Val> {
    let nv = xav_a64_st_set_bit(st, 9, xav_bit(r));
    let d = al_map_get_or(al_at(st, 8), r, 0);
    if (d > al_at(st, 10)) {
        map_put(nv, 10, d)
    } else {
        nv
    }
}

/// Compute taken and fallthrough refined states for a conditional branch ending block `[s, e)`.
// local
fn xav_a64_refine_branch(imap: Vec<Val>, s: i64, e: i64, st: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    let i0 = al_wrap((e - 1));
    let ins0 = al_at(imap, i0);
    let op0 = head(ins0);
    if al_eq(op0, sym("cbz")) {
        let r = xav_i1(ins0);
        let st_t0 = xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, 1), r);
        let st_t = if ((r < 31) && (!((al_at(st, 27) & xav_bit(r)) == 0))) {
            map_put(st_t0, 20, (al_at(st_t0, 20) | 8))
        } else {
            st_t0
        };
        let is_catch = ((r == 9) && (!((al_at(st, 17) & xav_bit(9)) == 0)));
        let st_f0 = (if al_truthy(&(is_catch)) { xav_a64_st_set_bit(st, 20, 2) } else { st });
        let wr = if ((r == 0) && (i0 >= al_wrap((s + 2))) && al_eq(head(al_at(imap, al_wrap((i0 - 1)))), sym("bl"))) {
            xav_a64_sa_bl_wr_reg(xav_i1(al_at(imap, al_wrap((i0 - 1)))), imap, s, al_wrap((i0 - 1)))
        } else {
            31
        };
        let st_f1 = (if (wr < 31) { xav_a64_st_drop_sa(st_f0, wr) } else { st_f0 });
        let st_f = if ((al_at(st, 13)).contains_key(5030) && (al_at(st, 13)).contains_key(al_wrap((5000 + r)))) {
            {
                let pv = (al_at(st, 13)).get(al_wrap((5000 + r)));
                xav_a64_st_with_ubnd(st_f1, ((pv >> 12) & 31), (pv & 4095))
            }
        } else {
            st_f1
        };
        (st_t, st_f)
    } else if al_eq(op0, sym("bcond")) {
        let cc = xav_i1(ins0);
        if (i0 < al_wrap((s + 1))) {
            (st, st)
        } else {
            let ins1 = al_at(imap, al_wrap((i0 - 1)));
            let op1 = head(ins1);
            if (al_eq(op1, sym("cmp-i")) && (xav_i1(ins1) < 31)) {
                let r = xav_i1(ins1);
                let k = xav_i2(ins1);
                let clo_src = if ((k == 4) && (i0 >= al_wrap((s + 2)))) {
                    {
                        let ins2 = al_at(imap, al_wrap((i0 - 2)));
                        if (al_eq(head(ins2), sym("and-bm")) &&
                            (xav_i1(ins2) == r) &&
                            (xav_i2(ins2) < 31) &&
                            (!(xav_i2(ins2) == r)) &&
                            (xav_i3(ins2) == 0) &&
                            (xav_i4(ins2) == 2) &&
                            al_truthy(&(xav_a64_elig_reg_p(xav_i2(ins2), al_at(st, 22))))) {
                            xav_i2(ins2)
                        } else {
                            -1
                        }
                    }
                } else {
                    -1
                };
                if (((cc == "cs") || (cc == "hs") || (cc == "ae")) && (k >= 1)) {
                    (st, xav_a64_st_with_ubnd_add(st, imap, s, i0, r, k))
                } else if ((cc == "hi") || (cc == "a")) {
                    (st, xav_a64_st_with_ubnd_add(st, imap, s, i0, r, al_wrap((k + 1))))
                } else if (((cc == "cc") || (cc == "lo") || (cc == "b")) && (k >= 1)) {
                    (xav_a64_st_with_ubnd_add(st, imap, s, i0, r, k), st)
                } else if ((cc == "ls") || (cc == "be")) {
                    (xav_a64_st_with_ubnd_add(st, imap, s, i0, r, al_wrap((k + 1))), st)
                } else if ((cc == "eq") || (cc == "e")) {
                    let st_t1 = if ((k >= 0) && (k < 4096)) {
                        xav_a64_st_drop_slot_from_ld(
                            xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))), r),
                            imap,
                            al_wrap((i0 - 2)),
                            r,
                            true
                        )
                    } else {
                        xav_a64_st_with_ubnd(st, r, al_wrap((k + 1)))
                    };
                    ((if (clo_src >= 0) { xav_a64_st_set_bit(st_t1, 11, xav_bit(clo_src)) } else { st_t1 }), st)
                } else if (cc == "ne") {
                    let st_f0 = if ((k >= 0) && (k < 4096)) {
                        xav_a64_st_drop_slot_from_ld(
                            xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))), r),
                            imap,
                            al_wrap((i0 - 2)),
                            r,
                            true
                        )
                    } else {
                        xav_a64_st_with_ubnd(st, r, al_wrap((k + 1)))
                    };
                    (st, (if (clo_src >= 0) { xav_a64_st_set_bit(st_f0, 11, xav_bit(clo_src)) } else { st_f0 }))
                } else {
                    (st, st)
                }
            } else if (al_eq(op1, sym("cmp-r")) &&
                (xav_i2(ins1) == 26) &&
                (xav_i1(ins1) < 31) &&
                (al_at(st, 8)).contains_key(xav_i1(ins1))) {
                let r = xav_i1(ins1);
                if ((cc == "hi") || (cc == "a")) {
                    (st, xav_a64_st_prove_hp(st, r))
                } else if ((cc == "ls") || (cc == "be")) {
                    (xav_a64_st_prove_hp(st, r), st)
                } else {
                    (st, st)
                }
            } else if (al_eq(op1, sym("cmp-r")) &&
                (xav_i1(ins1) < 31) &&
                (!((al_at(st, 18) & xav_bit(xav_i1(ins1))) == 0)) &&
                (al_at(st, 14)).contains_key(xav_i2(ins1)) &&
                ((al_at(st, 14)).get(xav_i2(ins1)) == 63392)) {
                let r = xav_i1(ins1);
                if ((cc == "cs") || (cc == "hs") || (cc == "ae")) {
                    (st, xav_a64_st_promote_crec(st, r))
                } else if ((cc == "cc") || (cc == "lo") || (cc == "b")) {
                    (xav_a64_st_promote_crec(st, r), st)
                } else {
                    (st, st)
                }
            } else if (al_eq(op1, sym("cmp-r")) &&
                (xav_i1(ins1) < 31) &&
                (xav_i2(ins1) < 31) &&
                (al_at(st, 13)).contains_key(xav_i2(ins1))) {
                let r = xav_i1(ins1);
                let k = (al_at(st, 13)).get(xav_i2(ins1));
                if ((k <= 0) || (k > 1073741824)) {
                    (st, st)
                } else if ((cc == "hi") || (cc == "a")) {
                    (st, xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))))
                } else if ((cc == "ls") || (cc == "be")) {
                    (xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))), st)
                } else if ((cc == "cs") || (cc == "hs") || (cc == "ae")) {
                    (st, xav_a64_st_with_ubnd(st, r, k))
                } else if ((cc == "cc") || (cc == "lo") || (cc == "b")) {
                    (xav_a64_st_with_ubnd(st, r, k), st)
                } else {
                    (st, st)
                }
            } else {
                (st, st)
            }
        }
    } else {
        (st, st)
    }
}

/// Match a jump-table dispatch ending at `(br dst)` (`adr-lbl base xjtbl_*` -> `ldr-rx dst base idx 1` -> `br dst`),
/// returning `(values t jtbl-lbl idx-reg)` or `(values nil nil -1)`.
// local
fn xav_a64_match_jtbl_br(imap: Vec<Val>, s: i64, i0: i64, dst: i64) -> (bool, String, i64) {
    if (i0 < al_wrap((s + 2))) {
        (None, "", -1)
    } else {
        let ld = al_at(imap, al_wrap((i0 - 1)));
        let ad = al_at(imap, al_wrap((i0 - 2)));
        if (al_eq(head(ld), sym("ldr-rx")) &&
            (xav_i1(ld) == dst) &&
            (xav_i4(ld) == 1) &&
            (xav_i3(ld) < 31) &&
            (!(xav_i2(ld) == xav_i3(ld))) &&
            al_eq(head(ad), sym("adr-lbl")) &&
            (xav_i1(ad) == xav_i2(ld)) &&
            stringp(xav_i2(ad)) &&
            al_truthy(&(xav_str_starts_with_p(xav_i2(ad), "xjtbl_")))) {
            (true, xav_i2(ad), xav_i3(ld))
        } else {
            (None, "", -1)
        }
    }
}

/// Resolve every slot target in a jump-table manifest to its local block index, rejecting any non-local/undefined slot.
// local
fn xav_a64_jtbl_targets(slots: Vec<Val>, l2b: XaiStrIntMap, st: Vec<Val>, tlbl: String, fn_name: String, idx: i64, acc: Vec<Val>) -> (bool, Vec<Val>, String) {
    if slots.is_none() {
        (true, acc, "")
    } else {
        let t0 = head(slots);
        let tk = xav_lbl_key(t0);
        if (!l2b.contains_key(tk)) {
            (None, None, concat(fn_name, "@", idx.to_string(), ": jump-table ", tlbl, " target ", t0.to_string(), " is not a local label"))
        } else {
            xav_a64_jtbl_targets(tail(slots), l2b, st, tlbl, fn_name, idx, cons(cons(l2b.get(tk), st), acc))
        }
    }
}

/// True when `[k, k + 6)` inside `[s, lim)` is the exact compiler catch-enter sequence installing record R with handler
/// L: `(stp-off P 29 R 0) (mov-rr T 31) (str-x T R 16) (adr-lbl T L) (str-x T R 24) (str-x R 28 208)`, so the record
/// holds the current x29 and sp and the unwinder lands at a block verified with exactly that frame.
// local
fn xav_a64_catch_enter_at_p(imap: Vec<Val>, s: i64, lim: i64, k: i64) -> bool {
    if (k >= s) {
        if (al_wrap((k + 5)) < lim) {
            {
                let i0 = al_at(imap, k);
                let i1 = al_at(imap, al_wrap((k + 1)));
                let i3 = al_at(imap, al_wrap((k + 3)));
                if al_eq(head(i0), sym("stp-off")) {
                    if (xav_i2(i0) == 29) {
                        if (xav_i4(i0) == 0) {
                            if (xav_i3(i0) < 31) {
                                if al_eq(head(i1), sym("mov-rr")) {
                                    if (xav_i2(i1) == 31) {
                                        if (xav_i1(i1) < 31) {
                                            if (!(xav_i1(i1) == xav_i3(i0))) {
                                                {
                                                    let r = xav_i3(i0);
                                                    let tt = xav_i1(i1);
                                                    if (al_at(imap, al_wrap((k + 2))) == vec![sym("str-x"), tt, r, 16]) {
                                                        if al_eq(head(i3), sym("adr-lbl")) {
                                                            if (nth(1, i3) == tt) {
                                                                if al_truthy(&(xav_a64_local_lbl_p(nth(2, i3)))) {
                                                                    (
                                                                        (al_at(imap, al_wrap((k + 4))) == vec![sym("str-x"), tt, r, 24]) &&
                                                                        (al_at(imap, al_wrap((k + 5))) == vec![sym("str-x"), r, 28, 208])
                                                                    )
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
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `[k, k + 5)` inside `[s, lim)` is the 5-instruction paired catch-enter sequence:
/// `(stp-off P 29 R 0) (mov-rr T1 31) (adr-lbl T2 L) (stp-off T1 T2 R 2) (str-x R 28 208)`.
// local
fn xav_a64_catch_enter_5_at_p(imap: Vec<Val>, s: i64, lim: i64, k: i64) -> bool {
    if (k >= s) {
        if (al_wrap((k + 4)) < lim) {
            {
                let i0 = al_at(imap, k);
                let i1 = al_at(imap, al_wrap((k + 1)));
                let i2 = al_at(imap, al_wrap((k + 2)));
                if al_eq(head(i0), sym("stp-off")) {
                    if (xav_i2(i0) == 29) {
                        if (xav_i4(i0) == 0) {
                            if (xav_i3(i0) < 31) {
                                if al_eq(head(i1), sym("mov-rr")) {
                                    if (xav_i2(i1) == 31) {
                                        if (xav_i1(i1) < 31) {
                                            if (!(xav_i1(i1) == xav_i3(i0))) {
                                                if al_eq(head(i2), sym("adr-lbl")) {
                                                    if (xav_i1(i2) < 31) {
                                                        if (!(xav_i1(i2) == xav_i3(i0))) {
                                                            if (!(xav_i1(i2) == xav_i1(i1))) {
                                                                if al_truthy(&(xav_a64_local_lbl_p(nth(2, i2)))) {
                                                                    {
                                                                        let r = xav_i3(i0);
                                                                        let t1 = xav_i1(i1);
                                                                        let t2 = xav_i1(i2);
                                                                        (
                                                                            (al_at(imap, al_wrap((k + 3))) == vec![sym("stp-off"), t1, t2, r, 2]) &&
                                                                            (al_at(imap, al_wrap((k + 4))) == vec![sym("str-x"), r, 28, 208])
                                                                        )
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Return the start of the 6- or 5-instruction catch-enter sequence that store instruction `i` belongs to, or -1.
// local
fn xav_a64_catch_enter_k(imap: Vec<Val>, s: i64, lim: i64, i: i64) -> i64 {
    let op = head(al_at(imap, i));
    if (!(al_eq(op, sym("str-x")) || al_eq(op, sym("stp-off")))) {
        -1
    } else if al_truthy(&(xav_a64_catch_enter_at_p(imap, s, lim, i))) {
        i
    } else if al_truthy(&(xav_a64_catch_enter_at_p(imap, s, lim, al_wrap((i - 2))))) {
        al_wrap((i - 2))
    } else if al_truthy(&(xav_a64_catch_enter_at_p(imap, s, lim, al_wrap((i - 4))))) {
        al_wrap((i - 4))
    } else if al_truthy(&(xav_a64_catch_enter_at_p(imap, s, lim, al_wrap((i - 5))))) {
        al_wrap((i - 5))
    } else if al_truthy(&(xav_a64_catch_enter_5_at_p(imap, s, lim, i))) {
        i
    } else if al_truthy(&(xav_a64_catch_enter_5_at_p(imap, s, lim, al_wrap((i - 3))))) {
        al_wrap((i - 3))
    } else if al_truthy(&(xav_a64_catch_enter_5_at_p(imap, s, lim, al_wrap((i - 4))))) {
        al_wrap((i - 4))
    } else {
        -1
    }
}

/// True when store `i` is the compiler's catch-record pop `(ldr-x R 28 208) (ldr-x R R 0) (str-x R 28 208)`: it
/// reinstalls the link word of the current catch top.
// local
fn xav_a64_catch_pop_at_p(imap: Vec<Val>, s: i64, i: i64) -> bool {
    let ins = al_at(imap, i);
    if (i >= al_wrap((s + 2))) {
        if al_eq(head(ins), sym("str-x")) {
            if (xav_i2(ins) == 28) {
                if (xav_i3(ins) == 208) {
                    {
                        let r = xav_i1(ins);
                        (
                            (r < 28) &&
                            (
                                (al_at(imap, al_wrap((i - 1))) == vec![sym("ldr-x"), r, r, 0]) &&
                                (al_at(imap, al_wrap((i - 2))) == vec![sym("ldr-x"), r, 28, 208])
                            )
                        )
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

/// Build the CFG edge from a potential throw point in state `st` (a call, or with `trap-p` a trap branch) to the
/// innermost own catch handler of stack `h`: the unwinder pops the record and lands with the record's sp and x29, every
/// callee-saved register dirty (skipped frames never restore them). It restores nothing else: x0 is the delivered value
/// (on a trap edge this function's own x0), every x1..x25 is an unknown-offset pointer (the lanes x1..x7 dead until a
/// verified multi-value receive revives them, x9/x10 the popped record and its prev link, x19..x25 and the caller-saved
/// scratch what the thrower or the unwinder left; xav-a64-hdl-unk-m, xav-a64-hdl-hdlv), and pre-throw pointers and
/// static addresses (FP/SIMD ones too) stay tainted (xav-a64-hdl-sa-m), like the stack words below the record's sp
/// (released by xav-a64-del-below). Fails on an unknown stack, a dead frame or an sp above the record's.
// local
fn xav_a64_unwind_edges(st: Vec<Val>, h: Val, fn_name: String, idx: i64, trap_p: bool) -> (bool, Vec<Val>, String) {
    if al_eq(h, sym("unk")) {
        (None, None, concat(fn_name, "@", idx.to_string(), ": potential throw with an unknown catch handler stack"))
    } else if (!al_truthy(&(xav_a64_hstk_live_p(h)))) {
        (true, None, "")
    } else {
        let e = head(tail(h));
        let hsp = nth(1, e);
        let hfp = nth(2, e);
        if (!(al_truthy(&(al_at(st, 1))) &&
            al_truthy(&(al_at(st, 2))) &&
            (al_at(st, 3) == hfp) &&
            (al_at(st, 0) <= hsp))) {
            (None, None, concat(fn_name, "@", idx.to_string(), ": potential throw outside the frame of its installed catch record"))
        } else {
            (true, vec![
                cons(
                    head(e),
                    xav_a64_mk_st(hsp, true, true, hfp, 32767, xav_a64_inval_cs_slots(map_keys(al_at(st, 5)), al_at(st, 5), -1099511627776, hsp, -1, -1), HashMap::new(), 0, HashMap::new(), 0, 0, 0, 0, HashMap::new(), map_put(HashMap::new(), 28, 0), HashMap::new(), xav_a64_hdl_unk_m(st, trap_p), 0, 0, 0, 31744, 0, xav_a64_hdl_elig_m(st, trap_p), if ((al_at(st, 23)).len() == 0) {
                        al_at(st, 23)
                    } else {
                        xav_a64_del_below(al_at(st, 23), hsp)
                    }, al_at(st, 24), xav_a64_hdl_sa_m(st, trap_p), cons(sym("h"), tail(tail(h))), 0, al_at(st, 28), 0, 0, xav_a64_hdl_hdlv(st), xav_us_drop_below(al_at(st, 32), hsp), (al_at(st, 33) & (if al_truthy(&(trap_p)) { 2415918849 } else { 2415918848 })))
                )
            ], "")
        }
    }
}

/// Advance the catch-handler stack across instruction `i` (pre-state `st`, post-state `nst`): the catch-enter install
/// pushes `(handler-block sp fp)`, the compiler pop idiom pops, any other catch-top store makes an installed stack
/// unknown, and a call (a potential throw) yields an unwind edge to the innermost own handler (a trap edge for a direct
/// call of rt_unwind_return, which delivers this function's own x0).
// local
fn xav_a64_catch_step(ins: Vec<Val>, st: Vec<Val>, nst: Vec<Val>, imap: Vec<Val>, s: i64, lim: i64, k: i64, i: i64, l2b: XaiStrIntMap, fn_name: String) -> (bool, Vec<Val>, String, Vec<Val>) {
    let op = head(ins);
    let h = al_at(st, 26);
    if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
        let (ok, edges, err) = xav_a64_unwind_edges(st, h, fn_name, i, (al_eq(op, sym("bl")) && (xav_i1(ins) == "rt_unwind_return")));
        (ok, nst, err, edges)
    } else if (!(al_truthy(&(xav_a64_top_store_p(ins, st))))) {
        (true, nst, "", None)
    } else if ((k >= 0) &&
        (((i == al_wrap((k + 5))) && al_truthy(&(xav_a64_catch_enter_at_p(imap, s, lim, k)))) ||
            ((i == al_wrap((k + 4))) && al_truthy(&(xav_a64_catch_enter_5_at_p(imap, s, lim, k)))))) {
        let lk = xav_lbl_key(nth(2, al_at(imap, al_wrap((i - 2)))));
        let r = xav_i1(ins);
        if (!l2b.contains_key(lk)) {
            (None, nst, concat(fn_name, "@", i.to_string(), ": catch handler label is not a local block"), None)
        } else if (!(al_truthy(&(al_at(st, 1))))) {
            (None, nst, concat(fn_name, "@", i.to_string(), ": catch record installed outside an active x29 frame"), None)
        } else if (((al_at(st, 19) & xav_bit(r)) == 0) && ((al_at(st, 20) & 8) == 0)) {
            (None, nst, concat(fn_name, "@", i.to_string(), ": TC initial catch frame installed while the catch top may be non-null"), None)
        } else if al_eq(h, sym("unk")) {
            (true, xav_a64_top_store_clear(nst), "", None)
        } else {
            (true, map_put(xav_a64_top_store_clear(nst), 26, cons(
                sym("h"),
                cons(vec![l2b.get(lk), al_at(st, 0), al_at(st, 3)], (if pairp(h) { tail(h) } else { None }))
            )), "", None)
        }
    } else if al_truthy(&(xav_a64_catch_pop_at_p(imap, s, i))) {
        let n2 = xav_a64_top_store_clear(nst);
        (true, if al_truthy(&(xav_a64_hstk_live_p(h))) {
            map_put(n2, 26, (if al_eq(h, sym("unk")) { h } else { cons(sym("h"), tail(tail(h))) }))
        } else {
            n2
        }, "", None)
    } else if h.is_none() {
        (true, xav_a64_top_store_clear(nst), "", None)
    } else {
        (true, map_put(xav_a64_top_store_clear(nst), 26, sym("unk")), "", None)
    }
}

/// State after any store to the catch top: every record built so far (`crec-m`) or about to be (`ccand-m`) may now alias
/// a live record and keeps only its unknown-pointer taint, and `ftop-m` plus the proven-null top flag 8 are void, so a
/// new record must be rebuilt from a fresh catch-top load (it then lies strictly above every live record).
// local
fn xav_a64_top_store_clear(nst: Vec<Val>) -> Vec<Val> {
    let n2 = xav_a64_st_clone(nst);
    map_put(map_put(map_put(map_put(map_put(n2, 16, (al_at(nst, 16) | (al_at(nst, 18) | al_at(nst, 19)))), 18, 0), 19, 0), 27, 0), 20, (al_at(nst, 20) & (8 ^ 67108863)))
}

/// True when `ins` stores to the catch top word [x28 + 208] (directly or through an exact TC pointer).
// local
fn xav_a64_top_store_p(ins: Vec<Val>, st: Vec<Val>) -> bool {
    let op = head(ins);
    if (al_eq(op, sym("str-x")) ||
        al_eq(op, sym("stur-x")) ||
        al_eq(op, sym("stp-off")) ||
        al_eq(op, sym("stp-pre")) ||
        al_eq(op, sym("str-w")) ||
        al_eq(op, sym("stur-w")) ||
        al_eq(op, sym("str-h")) ||
        al_eq(op, sym("stur-h")) ||
        al_eq(op, sym("str-b")) ||
        al_eq(op, sym("stur-b")) ||
        al_eq(op, sym("str-d")) ||
        al_eq(op, sym("stur-d")) ||
        al_eq(op, sym("str-s")) ||
        al_eq(op, sym("stur-s")) ||
        al_eq(op, sym("str-q")) ||
        al_eq(op, sym("stur-q")) ||
        al_eq(op, sym("stp-d-off")) ||
        al_eq(op, sym("stp-q-off"))) {
        let (is_st, base, lo, hi) = xav_a64_store_span(ins);
        if al_truthy(&(is_st)) {
            {
                let (is_tc, toff) = xav_a64_tc_base_off(base, al_at(st, 14));
                if al_truthy(&(is_tc)) {
                    ((al_wrap((toff + lo)) < 216) && (al_wrap((toff + hi)) > 208))
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Return the unwind edges of a block terminator that is a potential throw (a direct or conditional branch to a
/// noreturn trap / unwind label), taken from the pre-terminator state `st`.
// local
fn xav_a64_term_throw_edges(ins0: Vec<Val>, st: Vec<Val>, fn_name: String, idx: i64) -> (bool, Vec<Val>, String) {
    let op0 = head(ins0);
    let tgt = {
        let __xar_case_k = op0;
        if __xar_case_k == sym("b") {
            xav_i1(ins0)
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
            xav_i2(ins0)
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
            xav_i3(ins0)
        } else {
            None
        }
    };
    if (stringp(tgt) && al_truthy(&(xav_a64_trap_lbl_p(tgt)))) {
        xav_a64_trap_unwind_edges(st, tgt, fn_name, idx)
    } else {
        (true, None, "")
    }
}

/// Step all non-terminator instructions in block `[s, lim)`, returning `(values ok st err extra-edges dead)` where the
/// extra edges lead from potential throw points to the function's own catch handlers and `dead` marks a block cut short
/// by a call to a noreturn trap / unwind label (xav-a64-trap-lbl-p), whose fallthrough never executes.
// local
fn xav_a64_step_blk_body(imap: Vec<Val>, s: i64, i: i64, lim: i64, st: Vec<Val>, fn_entries: XaiStrSet, local_lbls: XaiStrSet, l2b: XaiStrIntMap, strict_p: bool, fn_name: String, acc: Vec<Val>, t2_in_b: i64, ctx: Vec<Val>) -> (bool, Vec<Val>, String, Vec<Val>, bool) {
    if (i >= lim) {
        (true, st, "", acc, None)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("lbl") || __xar_case_k == sym("nop") || __xar_case_k == sym("align32") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-r") {
                    true
                } else {
                    None
                }
            })) &&
            ((al_at(st, 20) & 65537) == 0) &&
            (al_at(st, 31) == 0) &&
            ((!(al_truthy(&(al_at(ctx, 8))))) || (((al_at(st, 20) >> 10) & 31) >= 30))) {
            xav_a64_step_blk_body(imap, s, al_wrap((i + 1)), lim, st, fn_entries, local_lbls, l2b, strict_p, fn_name, acc, t2_in_b, ctx)
        } else {
            let next_brk = (
                al_eq(op, sym("bl")) &&
                ((al_wrap((i + 1)) < imap.len()) && (al_at(imap, al_wrap((i + 1))) == vec![sym("brk"), 0]))
            );
            let k = if (al_eq(op, sym("str-x")) || al_eq(op, sym("stp-off"))) {
                xav_a64_catch_enter_k(imap, s, lim, i)
            } else {
                -1
            };
            let (ok, nst, err) = xav_a64_step_inst(ins, st, fn_entries, local_lbls, strict_p, fn_name, i, next_brk, (k >= 0), t2_in_b, ctx);
            let fe = if (al_truthy(&(ok)) && (al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x")))) {
                xav_a64_fuel_tick_err(imap, s, i, st, fn_name)
            } else {
                ""
            };
            if ((!al_truthy(&(ok))) || (!(fe == ""))) {
                (None, st, (if (!al_truthy(&(ok))) { err } else { fe }), acc, None)
            } else if (!(al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
                    true
                } else {
                    None
                }
            })))) {
                xav_a64_step_blk_body(imap, s, al_wrap((i + 1)), lim, nst, fn_entries, local_lbls, l2b, strict_p, fn_name, acc, t2_in_b, ctx)
            } else {
                let (okc, nst2, errc, edges) = xav_a64_catch_step(ins, st, nst, imap, s, lim, k, i, l2b, fn_name);
                let acc1 = (if edges.is_none() { acc } else { append(edges, acc) });
                if (!al_truthy(&(okc))) {
                    (None, st, errc, acc, None)
                } else if (al_eq(op, sym("bl")) && al_truthy(&(xav_a64_trap_lbl_p(xav_i1(ins))))) {
                    (true, nst2, "", acc1, true)
                } else {
                    xav_a64_step_blk_body(imap, s, al_wrap((i + 1)), lim, nst2, fn_entries, local_lbls, l2b, strict_p, fn_name, acc1, t2_in_b, ctx)
                }
            }
        }
    }
}

/// Validate a block terminator and return its outgoing `(dst-blk . dst-st)` edge list.
// local
fn xav_a64_step_term(imap: Vec<Val>, b: i64, nb: i64, s: i64, e: i64, st: Vec<Val>, l2b: XaiStrIntMap, jtbl_m: HashMap<String, Vec<Val>>, fn_entries: XaiStrSet, strict_p: bool, fn_name: String, ctx: Vec<Val>) -> (bool, Vec<Val>, String) {
    let i0 = al_wrap((e - 1));
    let ins0 = al_at(imap, i0);
    let op0 = head(ins0);
    let __xar_case_k = op0;
    if __xar_case_k == sym("ret") {
        let ee = xav_a64_check_exit(st, fn_name, i0, "ret", al_at(ctx, 6));
        if (ee == "") {
            (true, None, "")
        } else {
            (None, None, ee)
        }
    } else if __xar_case_k == sym("brk") {
        (true, None, "")
    } else if __xar_case_k == sym("b") {
        let tgt = xav_i1(ins0);
        let tk = xav_lbl_key(tgt);
        if l2b.contains_key(tk) {
            (true, vec![cons(l2b.get(tk), st)], "")
        } else if al_truthy(&(xav_a64_local_lbl_p(tgt))) {
            (None, None, concat(fn_name, "@", i0.to_string(), ": branch to undefined local label: ", tgt.to_string()))
        } else {
            let pe = xav_a64_target_policy_err(tgt, fn_entries, strict_p, fn_name, i0);
            let ee = if al_truthy(&(xav_a64_trap_lbl_p(tgt))) {
                ""
            } else {
                xav_a64_check_exit(st, fn_name, i0, concat("tail branch to ", tgt.to_string()), al_at(ctx, 6))
            };
            let se = xav_a64_sink_err(tgt, st, fn_entries, ctx, fn_name, i0);
            let re = xav_a64_rmv_tail_err(tgt, al_at(ctx, 1), al_at(ctx, 6), fn_name, i0);
            if (!(pe == "")) {
                (None, None, pe)
            } else if ((!(ee == "")) &&
                (!(al_truthy(&(xav_str_starts_with_p(tgt, "rt_"))))) &&
                (!(al_truthy(&(xav_a64_env_fn_p(tgt, fn_entries)))))) {
                (None, None, ee)
            } else if (!(se == "")) {
                (None, None, se)
            } else if al_truthy(&(xav_a64_trap_lbl_p(tgt))) {
                (true, None, "")
            } else if (!(ee == "")) {
                (None, None, ee)
            } else if (!(re == "")) {
                (None, None, re)
            } else {
                (true, None, "")
            }
        }
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        if (al_wrap((b + 1)) >= nb) {
            (None, None, concat(fn_name, "@", i0.to_string(), ": conditional branch falls off end of function"))
        } else {
            let tgt = (if (al_eq(op0, sym("tbz")) || al_eq(op0, sym("tbnz"))) { xav_i3(ins0) } else { xav_i2(ins0) });
            let tk = xav_lbl_key(tgt);
            let (st_t, st_f) = xav_a64_refine_branch_mv(imap, s, e, st, al_at(ctx, 9));
            if l2b.contains_key(tk) {
                let ck = if (al_eq(op0, sym("bcond")) && (i0 >= al_wrap((s + 1)))) {
                    {
                        let ins1 = al_at(imap, al_wrap((i0 - 1)));
                        let cs = al_at(st, 13);
                        if (al_eq(head(ins1), sym("cmp-r")) &&
                            cs.contains_key(xav_i1(ins1)) &&
                            cs.contains_key(xav_i2(ins1)) &&
                            al_truthy(&(xav_a64_k48_p(cs.get(xav_i1(ins1))))) &&
                            al_truthy(&(xav_a64_k48_p(cs.get(xav_i2(ins1)))))) {
                            let eqp = (cs.get(xav_i1(ins1)) == cs.get(xav_i2(ins1)));
                            let cc = xav_i1(ins0);
                            if (((cc == "eq") && al_truthy(&(eqp))) || ((cc == "ne") && (!al_truthy(&(eqp))))) {
                                1
                            } else if (((cc == "eq") && (!al_truthy(&(eqp)))) || ((cc == "ne") && al_truthy(&(eqp)))) {
                                2
                            } else {
                                0
                            }
                        } else {
                            0
                        }
                    }
                } else {
                    0
                };
                if (ck == 1) {
                    (true, vec![cons(l2b.get(tk), st_t)], "")
                } else if (ck == 2) {
                    (true, vec![cons(al_wrap((b + 1)), st_f)], "")
                } else {
                    (true, vec![cons(l2b.get(tk), st_t), cons(al_wrap((b + 1)), st_f)], "")
                }
            } else if al_truthy(&(xav_a64_local_lbl_p(tgt))) {
                (None, None, concat(fn_name, "@", i0.to_string(), ": conditional branch to undefined local label: ", tgt.to_string()))
            } else {
                let pe = xav_a64_target_policy_err(tgt, fn_entries, strict_p, fn_name, i0);
                let ee = if al_truthy(&(xav_a64_trap_lbl_p(tgt))) {
                    ""
                } else {
                    xav_a64_check_exit(st_t, fn_name, i0, concat("conditional tail branch to ", tgt.to_string()), al_at(ctx, 6))
                };
                let se = xav_a64_sink_err(tgt, st_t, fn_entries, ctx, fn_name, i0);
                let re = xav_a64_rmv_tail_err(tgt, al_at(ctx, 1), al_at(ctx, 6), fn_name, i0);
                if (!(pe == "")) {
                    (None, None, pe)
                } else if ((!(ee == "")) &&
                    (!(al_truthy(&(xav_str_starts_with_p(tgt, "rt_"))))) &&
                    (!(al_truthy(&(xav_a64_env_fn_p(tgt, fn_entries)))))) {
                    (None, None, ee)
                } else if (!(se == "")) {
                    (None, None, se)
                } else if al_truthy(&(xav_a64_trap_lbl_p(tgt))) {
                    (true, vec![cons(al_wrap((b + 1)), st_f)], "")
                } else if (!(ee == "")) {
                    (None, None, ee)
                } else if (!(re == "")) {
                    (None, None, re)
                } else {
                    (true, vec![cons(al_wrap((b + 1)), st_f)], "")
                }
            }
        }
    } else if __xar_case_k == sym("br") {
        let r = xav_i1(ins0);
        let (is_jt, tlbl, ireg) = xav_a64_match_jtbl_br(imap, s, i0, r);
        if al_truthy(&(is_jt)) {
            let slots = al_map_get_or(jtbl_m, tlbl, None);
            if (!pairp(slots)) {
                (None, None, concat(fn_name, "@", i0.to_string(), ": missing jump-table metadata for ", tlbl.to_string()))
            } else {
                let span = xav_list_len(slots);
                let ubnds = al_at(st, 6);
                let um = al_at(st, 7);
                if ((um & xav_bit(ireg)) == 0) {
                    (None, None, concat(fn_name, "@", i0.to_string(), ": jump-table ", tlbl.to_string(), " index x", ireg.to_string(), " not proven in [0, ", span.to_string(), ")"))
                } else if (ubnds.get(ireg) > span) {
                    (None, None, concat(fn_name, "@", i0.to_string(), ": jump-table ", tlbl.to_string(), " index x", ireg.to_string(), " bound ", ubnds.get(ireg).to_string(), " exceeds table span ", span.to_string()))
                } else {
                    xav_a64_jtbl_targets(slots, l2b, st, tlbl, fn_name, i0, None)
                }
            }
        } else if ((!((al_at(st, 12) & xav_bit(r)) == 0)) && ((al_at(st, 11) & xav_bit(9)) == 0)) {
            (None, None, concat(fn_name, "@", i0.to_string(), ": closure tail br x", r.to_string(), " without a guarded closure environment in x9"))
        } else if ((!((al_at(st, 12) & xav_bit(r)) == 0)) && (!(al_truthy(&(xav_a64_env_wr_p(st, r)))))) {
            (None, None, concat(fn_name, "@", i0.to_string(), ": closure tail br x", r.to_string(), " with the code word of a guarded", " closure other than the closure environment x9 (mixed closure code word and environment)"))
        } else if (!((al_at(st, 12) & xav_bit(r)) == 0)) {
            let ee = xav_a64_check_exit(st, fn_name, i0, "closure tail br", al_at(ctx, 6));
            let re = xav_a64_rmv_tail_err("closure", al_at(ctx, 1), al_at(ctx, 6), fn_name, i0);
            let bad0 = (255 & (xav_a64_all_ptr_mask(st) | al_at(st, 33)));
            let am = if ((!(bad0 == 0)) || (!(al_at(al_at(ctx, 9), 4) == 0))) {
                xav_env_a_clo_use(imap, al_wrap((i0 - 1)), 32, r, true)
            } else {
                0
            };
            let bad = (bad0 & am);
            let ie = xav_a64_sa_ind_store_err(st, ctx, am, fn_name, i0, "closure tail br");
            if (!(ee == "")) {
                (None, None, ee)
            } else if (!(re == "")) {
                (None, None, re)
            } else if (!(bad == 0)) {
                (None, None, concat(fn_name, "@", i0.to_string(), ": frame/stack/TC pointer passed in x", (xav_first_bit_loop(bad, 0)).to_string(), " to closure tail br"))
            } else if (!(ie == "")) {
                (None, None, ie)
            } else {
                (true, None, "")
            }
        } else {
            (None, None, concat(fn_name, "@", i0.to_string(), ": unvalidated indirect branch br x", r.to_string()))
        }
    } else {
        if (al_wrap((b + 1)) >= nb) {
            (None, None, concat(fn_name, "@", i0.to_string(), ": control falls off end of function"))
        } else {
            (true, vec![cons(al_wrap((b + 1)), st)], "")
        }
    }
}

/// Push outgoing CFG edges into the worklist, merging states at already-visited blocks.
// local
fn xav_a64_push_edges(edges: Vec<Val>, in_map: HashMap<i64, Vec<Val>>, wl: Vec<Val>, fn_name: String) -> (bool, HashMap<i64, Vec<Val>>, Vec<Val>, String) {
    if edges.is_none() {
        (true, in_map, wl, "")
    } else {
        let ed = head(edges);
        let dst = head(ed);
        let nst = tail(ed);
        if (!in_map.contains_key(dst)) {
            xav_a64_push_edges(tail(edges), map_put(in_map, dst, nst), cons(dst, wl), fn_name)
        } else {
            let old = in_map.get(dst);
            let (okm, mst, em) = xav_a64_st_merge(old, nst, fn_name, dst);
            if (!al_truthy(&(okm))) {
                (None, in_map, None, em)
            } else if al_truthy(&(xav_a64_st_eq_p(old, mst))) {
                xav_a64_push_edges(tail(edges), in_map, wl, fn_name)
            } else {
                xav_a64_push_edges(tail(edges), map_put(in_map, dst, mst), cons(dst, wl), fn_name)
            }
        }
    }
}

/// The state of the first edge of `edges` that enters block 0 (the function entry) without the unmodified entry closure
/// in x9 (EN, xav-a64-env-en-p), or nil.
// local
fn xav_a64_entry_edges_bad(edges: Vec<Val>) -> Val {
    if edges.is_none() {
        None
    } else if ((head(head(edges)) == 0) && (!al_truthy(&(xav_a64_env_en_p(tail(head(edges))))))) {
        tail(head(edges))
    } else {
        xav_a64_entry_edges_bad(tail(edges))
    }
}

/// xav-a64-push-edges after the entry check of a function that reads x9 on entry (xav-a64-env-fn-p): a branch back to
/// its entry block re-enters its body with that environment, so it must still carry its unmodified entry closure in
/// x9 (instruction `i` names the branch in the diagnostic).
// local
fn xav_a64_push_edges_env(edges: Vec<Val>, in_map: HashMap<i64, Vec<Val>>, wl: Vec<Val>, fn_name: String, fn_entries: XaiStrSet, i: i64) -> (bool, HashMap<i64, Vec<Val>>, Vec<Val>, String) {
    let bad = xav_a64_entry_edges_bad(edges);
    if ((!bad.is_none()) && al_truthy(&(xav_a64_env_fn_p(fn_name, fn_entries)))) {
        (None, in_map, None, concat(fn_name, "@", i.to_string(), ": branch back to the entry of a function that reads x9 as its closure", " environment with an x9 ", if al_truthy(&(xav_a64_env_x9_ok_p(bad))) {
            "other than its unmodified entry closure"
        } else {
            "that is not a guarded closure (or is a static closure record)"
        }))
    } else {
        xav_a64_push_edges(edges, in_map, wl, fn_name)
    }
}

/// Run worklist fixpoint dataflow verification over all reachable AArch64 basic blocks.
// local
fn xav_a64_wl_loop(wl: Vec<Val>, in_map: HashMap<i64, Vec<Val>>, bmap: Vec<Val>, imap: Vec<Val>, l2b: XaiStrIntMap, llbls: XaiStrSet, jtbl_m: HashMap<String, Vec<Val>>, fn_entries: XaiStrSet, strict_p: bool, fn_name: String, steps: i64, max_steps: i64, t2_in_b: i64, ctx: Vec<Val>) -> (bool, String) {
    if wl.is_none() {
        (true, "OK")
    } else if (steps > max_steps) {
        (None, concat(fn_name, ": AArch64 CFG dataflow exceeded step budget"))
    } else {
        let b = head(wl);
        let nb = bmap.len();
        let rng = al_at(bmap, b);
        let s = head(rng);
        let e = tail(rng);
        let st0 = in_map.get(b);
        let tail_n = xav_a64_catch_unwind_len(imap, s, e);
        let is_catch_tail = (tail_n > 0);
        let last_op = head(al_at(imap, al_wrap((e - 1))));
        let body_end = (if al_truthy(&(is_catch_tail)) { al_wrap((e - tail_n)) } else { (if al_truthy(&(xav_a64_term_op_p(last_op))) { al_wrap((e - 1)) } else { e }) });
        let (okb, st1, eb, xedges, dead) = xav_a64_step_blk_body(imap, s, s, body_end, st0, fn_entries, llbls, l2b, strict_p, fn_name, None, t2_in_b, ctx);
        if (!al_truthy(&(okb))) {
            (None, eb)
        } else if al_truthy(&(dead)) {
            let (okp, nim, nwl, ep) = xav_a64_push_edges_env(xedges, in_map, tail(wl), fn_name, fn_entries, al_wrap((e - 1)));
            if (!al_truthy(&(okp))) {
                (None, ep)
            } else {
                xav_a64_wl_loop(nwl, nim, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, al_wrap((steps + 1)), max_steps, t2_in_b, ctx)
            }
        } else if al_truthy(&(is_catch_tail)) {
            let ce = xav_a64_catch_tail_err(st1, imap, s, body_end);
            if (!(ce == "")) {
                (None, concat(fn_name, "@", (al_wrap((e - tail_n))).to_string(), ": ", ce))
            } else {
                let (okp, nim, nwl, ep) = xav_a64_push_edges_env(xedges, in_map, tail(wl), fn_name, fn_entries, al_wrap((e - 1)));
                if (!al_truthy(&(okp))) {
                    (None, ep)
                } else {
                    xav_a64_wl_loop(nwl, nim, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, al_wrap((steps + 1)), max_steps, t2_in_b, ctx)
                }
            }
        } else {
            let (okt, edges, et) = xav_a64_step_term(imap, b, nb, s, e, st1, l2b, jtbl_m, fn_entries, strict_p, fn_name, ctx);
            let (okw, wedges, ew) = if al_truthy(&(okt)) {
    xav_a64_term_throw_edges(al_at(imap, al_wrap((e - 1))), st1, fn_name, al_wrap((e - 1)))
} else {
    (true, None, "")
};
            if (!al_truthy(&(okt))) {
                (None, et)
            } else if (!al_truthy(&(okw))) {
                (None, ew)
            } else {
                let (okp, nim, nwl, ep) = xav_a64_push_edges_env(append(wedges, append(xedges, edges)), in_map, tail(wl), fn_name, fn_entries, al_wrap((e - 1)));
                if (!al_truthy(&(okp))) {
                    (None, ep)
                } else {
                    xav_a64_wl_loop(nwl, nim, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, al_wrap((steps + 1)), max_steps, t2_in_b, ctx)
                }
            }
        }
    }
}

/// Build a map `xjtbl-lbl -> ordered slot target list` from a function's 6th-element jump-table manifest.
// local
fn xav_a64_build_jtbl_map(jtbls: Val, acc: HashMap<String, Vec<Val>>) -> HashMap<String, Vec<Val>> {
    if (!pairp(jtbls)) {
        acc
    } else {
        let jt = head(jtbls);
        if (pairp(jt) && stringp(head(jt))) {
            xav_a64_build_jtbl_map(tail(jtbls), map_put(acc, head(jt), tail(jt)))
        } else {
            xav_a64_build_jtbl_map(tail(jtbls), acc)
        }
    }
}

/// Collect all declared function entry labels from an AArch64 MIR function list.
// local
fn xav_a64_collect_entries(fents: Val, m: XaiStrSet) -> XaiStrSet {
    if (!pairp(fents)) {
        m
    } else {
        let fe = head(fents);
        if (pairp(fe) && stringp(head(fe))) {
            xav_a64_collect_entries(tail(fents), map_put(m, head(fe), true))
        } else {
            xav_a64_collect_entries(tail(fents), m)
        }
    }
}

/// Check for malformed, forbidden-namespace (xav-a64-fn-lbl-ok-p), or duplicate function entry labels in an AArch64 MIR dump.
// local
fn xav_a64_dup_entry_err(fents: Val, seen: XaiStrSet, s_mode_p: bool) -> Option<String> {
    if (!pairp(fents)) {
        None
    } else {
        let fe = head(fents);
        if (!(pairp(fe) && stringp(head(fe)))) {
            "malformed AArch64 MIR function entry"
        } else if (!(al_truthy(&(xav_a64_fn_lbl_ok_p(head(fe), s_mode_p))))) {
            concat("forbidden AArch64 MIR function label outside the user code namespaces: ", head(fe))
        } else if seen.contains_key(head(fe)) {
            concat("duplicate AArch64 MIR function label: ", head(fe))
        } else {
            xav_a64_dup_entry_err(tail(fents), map_put(seen, head(fe), true), s_mode_p)
        }
    }
}

/// Verify one AArch64 MIR function entry `(fn-lbl n-gc tot-bytes noguard insts [jtbls])`.
pub fn xav_a64_verify_fn(fent: Vec<Val>, fn_entries: XaiStrSet, strict_p: bool) -> (bool, String, i64) {
    xav_a64_verify_fn_cfg(fent, fn_entries, strict_p, None, None, vec![
        None,
        HashMap::new(),
        None,
        None,
        vec![HashMap::new(), HashMap::new(), HashMap::new()],
        HashMap::new(),
        1,
        None,
        true,
        vec![
            HashMap::new(),
            0,
            HashMap::new(),
            HashMap::new(),
            0,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            None
        ],
        HashMap::new()
    ])
}

/// xav-a64-verify-fn with the function's liveness CFG `cfg` (xav-a64-x9-cfg, nil when absent): a CFG that exists already
/// passed the operand pre-check over the same instruction vector, so its vector, blocks and label maps are reused.
/// A verified body is then handed to the W13 cold-safepoint and Tier-2 shards with the dump's AIR-L module `lmod`.
// local
fn xav_a64_verify_fn_cfg(fent: Vec<Val>, fn_entries: XaiStrSet, strict_p: bool, cfg: Val, lmod: Val, ctx: Vec<Val>) -> (bool, String, i64) {
    let flen = xav_list_len(fent);
    if (!(((flen == 5) || (flen == 6) || ((flen == 7) && al_truthy(&(xav_mir_ev_elem_p(nth(6, fent)))))) &&
        stringp(nth(0, fent)) &&
        al_truthy(&(fixnump(nth(1, fent)))) &&
        al_truthy(&(fixnump(nth(2, fent)))) &&
        pairp(nth(4, fent)))) {
        (None, "malformed AArch64 MIR function entry shape", 0)
    } else {
        let fn_name = nth(0, fent);
        let insts = nth(4, fent);
        let jtbls = (if (flen >= 6) { nth(5, fent) } else { None });
        let n = xav_list_len(insts);
        if (n <= 0) {
            (None, concat(fn_name, ": empty or dotted AArch64 instruction list"), 0)
        } else {
            let imap = (if pairp(cfg) { nth(0, cfg) } else { apply(vec, insts) });
            let i0 = al_at(imap, 0);
            let has_align = (pairp(i0) && (al_eq(head(i0), sym("align32")) && (n > 1)));
            let entry_ins = (if al_truthy(&(has_align)) { al_at(imap, 1) } else { i0 });
            if (!(pairp(entry_ins) && al_eq(head(entry_ins), sym("lbl")) && (nth(1, entry_ins) == fn_name))) {
                (None, concat(fn_name, ": AArch64 function must start with (lbl \"", fn_name, "\")"), 0)
            } else {
                let allow_priv = ((ctx.len() > 11) && (!((al_at(ctx, 11)).is_none())));
                let pe = if (pairp(cfg) && (!al_truthy(&(allow_priv)))) {
                    ""
                } else {
                    xav_a64_precheck_loop_opts(imap, 0, n, None, fn_name, strict_p, allow_priv)
                };
                if (!(pe == "")) {
                    (None, pe, 0)
                } else {
                    let ix = if pairp(cfg) {
                        None
                    } else {
                        xav_a64_index_loop(insts, 0, 0, 0, None, None, HashMap::new(), HashMap::new())
                    };
                    let bmap = (if pairp(cfg) { nth(1, cfg) } else { apply(vec, nth(0, ix)) });
                    let l2b = (if pairp(cfg) { nth(3, cfg) } else { nth(1, ix) });
                    let llbls = (if pairp(cfg) { nth(7, cfg) } else { nth(2, ix) });
                    let nb = bmap.len();
                    let jtbl_m = xav_a64_build_jtbl_map(jtbls, HashMap::new());
                    let env_p = xav_a64_env_fn_p(fn_name, fn_entries);
                    let t2_pm = al_at(ctx, 5);
                    let ecd = ((if al_truthy(&(env_p)) { 523520 } else { 524032 }) | if ((!t2_pm.is_none()) && t2_pm.contains_key(fn_name)) {
                        (255 & (t2_pm.get(fn_name) ^ 255))
                    } else {
                        0
                    });
                    let est0 = if al_truthy(&(env_p)) {
                        xav_a64_st_set_bit(xav_a64_st_set_bit(xav_a64_entry_st(), 11, xav_bit(9)), 30, 288230376151711744)
                    } else {
                        xav_a64_entry_st()
                    };
                    let in_map = map_put(HashMap::new(), 0, xav_a64_st_set_bit(est0, 33, ecd));
                    let mv_en = if pairp(cfg) {
                        (al_at(al_at(ctx, 4), 2)).contains_key(fn_name)
                    } else {
                        xav_a64_fn_reads_mv_p(imap, 0, n)
                    };
                    let mv_wr = (if pairp(cfg) { (al_at(al_at(ctx, 4), 0)).contains_key(fn_name) } else { true });
                    let (ok, msg) = xav_a64_wl_loop(vec![0], in_map, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, 0, al_wrap((256 + al_wrap((nb * 32)))), xav_t2_fn_in_bytes(fent, lmod), vec![
    al_at(ctx, 0),
    al_at(ctx, 1),
    al_at(ctx, 2),
    imap,
    al_at(ctx, 4),
    t2_pm,
    al_map_get_or(al_at(ctx, 1), fn_name, 1),
    mv_en,
    mv_wr,
    al_at(ctx, 9),
    (al_at(ctx, 10)).contains_key(fn_name),
    allow_priv
]);
                    let (ok1, msg1) = (if al_truthy(&(ok)) { xav_a64_csp_check(fent, imap, cfg, lmod) } else { (ok, msg) });
                    (ok1, msg1, n)
                }
            }
        }
    }
}

/// Verify all AArch64 MIR functions in a dump sequentially, totaling verified instruction count; a root entrypoint
/// that reads x9 on entry (`roots` value t, xav-a64-env-roots) or a function materializing a refused static closure
/// record (`roots` value its diagnostic) is rejected once its body verifies. `cfgm` maps each function to its liveness
/// CFG (xav-a64-env-cfgs) and `ctx` holds `(vec arg-masks raw-mv-map)`.
// local
fn xav_a64_verify_fns_loop(fents: Val, fn_entries: XaiStrSet, strict_p: bool, roots: HashMap<Val, Val>, cfgm: HashMap<Val, Val>, ctx: Vec<Val>, nf: i64, ni: i64, lmod: Val) -> (bool, String, i64, i64) {
    if fents.is_none() {
        (true, "OK", nf, ni)
    } else {
        let (ok, msg, cnt) = xav_a64_verify_fn_cfg(head(fents), fn_entries, strict_p, if (pairp(head(fents)) && stringp(nth(0, head(fents)))) {
    al_map_get_or(cfgm, nth(0, head(fents)), None)
} else {
    None
}, lmod, ctx);
        if (!al_truthy(&(ok))) {
            (None, msg, nf, ni)
        } else if ((roots.len() > 0) && stringp(al_map_get_or(roots, nth(0, head(fents)), None))) {
            (None, concat(nth(0, head(fents)), roots.get(nth(0, head(fents)))), nf, ni)
        } else if ((roots.len() > 0) && roots.contains_key(nth(0, head(fents)))) {
            let fn_ = nth(0, head(fents));
            let rv = roots.get(fn_);
            (None, (if al_truthy(&(xav_env_ext_entry_p(fn_))) { concat(fn_, ": externally callable entry reads x9 as its closure environment on entry;", " another unit can enter it without a verified environment") } else { (if al_eq(rv, sym("wp-top")) { concat(fn_, ": top-level function reads x9 as its closure environment on entry;", " the host enters it through its static closure record") } else { concat(fn_, ": root entrypoint reads x9 as its closure environment on entry, but no", " verified caller in this dump passes it one (no function that does not read x9 itself reaches it", " through direct transfers or entry addresses)") }) }), nf, ni)
        } else {
            xav_a64_verify_fns_loop(tail(fents), fn_entries, strict_p, roots, cfgm, ctx, al_wrap((nf + 1)), al_wrap((ni + cnt)), lmod)
        }
    }
}

/// Verify a `(xa-air-a64-mir-dump[-v2] <mode> <air-h> <air-l> <mir-fns>)` form (`-v2` entries carry their evidence).
pub fn xav_a64_verify_form_rt(form: Val, rt_tbls: Vec<Val>) -> (bool, String, i64, i64, i64) {
    if (!(pairp(xav_mir_dump_root_of(form, "a64")) &&
        al_truthy(&(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(form, "a64"), form))) &&
        stringp(nth(1, form)))) {
        (None, "malformed xa-air-a64-mir-dump root form", 0, 0, 0)
    } else if ((nth(2, form)).is_none() && (nth(3, form)).is_none() && (nth(4, form)).is_none()) {
        (None, "empty xa-air-a64-mir-dump (no AIR or AArch64 MIR input)", 0, 0, 0)
    } else if ((nth(1, xav_mir_dump_root_of(form, "a64")) == 1) &&
        (!al_truthy(&(xav_a64_csp_legacy_p(rt_tbls))))) {
        (None, "-v1 xa-air-a64-mir-dump root requires --legacy-dump (use the versioned -v2 dump)", 0, 0, 0)
    } else if (!((xav_mir_dump_form_ev_err(form, "a64")).is_none())) {
        (None, concat("[", nth(1, form), " A64-MIR] ", (xav_mir_dump_form_ev_err(form, "a64")).to_string()), 0, 0, 0)
    } else {
        let mode = nth(1, form);
        let hmod = nth(2, form);
        let lmod = nth(3, form);
        let mir_fns = nth(4, form);
        let strict_p = xav_rt_strict_unpriv_p(rt_tbls);
        let allow_priv = xav_rt_allow_priv_isa_p(rt_tbls);
        let (ok_h, msg_h, nf_h) = if hmod.is_none() {
    (true, "OK", 0)
} else {
    xav_air_verify_mod_opts(hmod, mir_fns.is_none())
};
        if ok_h.is_none() {
            (None, concat("[", mode, " AIR-H] ", msg_h), 0, 0, 0)
        } else {
            let (ok_l, msg_l, nf_l) = if lmod.is_none() {
    (true, "OK", 0)
} else {
    xav_air_verify_mod_opts(lmod, mir_fns.is_none())
};
            if ok_l.is_none() {
                (None, concat("[", mode, " AIR-L] ", msg_l), nf_h, 0, 0)
            } else if ((!mir_fns.is_none()) && (xav_list_len(mir_fns) < 0)) {
                (None, concat("[", mode, " A64-MIR] malformed mir-fns list"), al_wrap((nf_h + nf_l)), 0, 0)
            } else if mir_fns.is_none() {
                (true, "OK", al_wrap((nf_h + nf_l)), 0, 0)
            } else {
                let dup = al_or(
                    xav_a64_dup_entry_err(mir_fns, HashMap::new(), (mode == "a64-alien-s")),
                    || if ((!al_truthy(&(strict_p))) && ((!hmod.is_none()) || (!lmod.is_none()))) {
                        xav_a64_check_unpriv_d4a_fns(mir_fns)
                    } else {
                        None
                    }
                );
                if (!dup.is_none()) {
                    (None, concat("[", mode, " A64-MIR] ", dup), al_wrap((nf_h + nf_l)), 0, 0)
                } else {
                    let (cfgs, env1, added) = xav_a64_env_cfgs(
    mir_fns,
    xav_a64_collect_entries(mir_fns, HashMap::new()),
    (if al_truthy(&(strict_p)) { (!al_truthy(&(allow_priv))) } else { None })
);
                    let entries = (if (added.len() == 0) { env1 } else { xav_a64_env_fix_rounds(cfgs, env1, added, 63) });
                    let (roots, am) = xav_a64_alloc_roots_am(
    cfgs,
    entries,
    xav_a64_env_extents(cfgs, entries, HashMap::new()),
    strict_p,
    xav_a64_env_roots(cfgs, entries, strict_p)
);
                    let cfgm = xav_list_fold(
                        (|acc: HashMap<Val, Val>, c| -> HashMap<Val, Val> {
                            if pairp(tail(c)) {
                                map_put(acc, head(c), tail(c))
                            } else {
                                acc
                            }
                        }),
                        HashMap::new(),
                        cfgs
                    );
                    let am1 = if (am.is_none() &&
                            al_truthy(&(xav_list_fold(
                                (|acc: bool, c| -> bool {
                                    if al_truthy(&(acc)) {
                                        acc
                                    } else {
                                        (if pairp(tail(c)) { xav_a64_any_in_set_p(nth(6, tail(c)), cfgm) } else { None })
                                    }
                                }),
                                None,
                                cfgs
                            )))) {
                        xav_a64_arg_masks(cfgs)
                    } else {
                        am
                    };
                    let mv_sets = xav_a64_build_mv_sets(cfgs, cfgm);
                    let v2_p = (nth(1, xav_mir_dump_root_of(form, "a64")) == 2);
                    let (rmv_m, t2_pm) = xav_t2_a64_air_maps(mir_fns, lmod);
                    let sa_info = xav_a64_build_sa_ret(cfgs, cfgm, mv_sets, rmv_m, mir_fns, lmod);
                    let ctx = vec![
                        am1,
                        rmv_m,
                        cfgm,
                        None,
                        mv_sets,
                        t2_pm,
                        1,
                        None,
                        None,
                        sa_info,
                        xav_t2_raw_mv_set(mir_fns, lmod),
                        allow_priv
                    ];
                    let (ok_m, msg_m, mf, mi) = xav_a64_verify_fns_loop(mir_fns, entries, strict_p, roots, cfgm, ctx, 0, 0, xav_a64_csp_prep_form(form, lmod, mir_fns, rt_tbls));
                    if (!al_truthy(&(ok_m))) {
                        (None, xav_a64_mir_fail_msg(mir_fns, lmod, v2_p, mode, msg_m), al_wrap((nf_h + nf_l)), mf, mi)
                    } else {
                        let (ok_t2, msg_t2) = xav_a64_tier2_verify_mod(mir_fns, lmod, v2_p);
                        if (!al_truthy(&(ok_t2))) {
                            (None, concat("[", mode, " A64-MIR-T2] ", msg_t2), al_wrap((nf_h + nf_l)), mf, mi)
                        } else {
                            let (ok_gc, msg_gc) = xav_a64_gc_r14_verify_mod(mir_fns, lmod, cfgm, xav_rt_strict_noalloc_set());
                            if (!al_truthy(&(ok_gc))) {
                                (None, concat("[", mode, " A64-MIR-GC] ", msg_gc), al_wrap((nf_h + nf_l)), mf, mi)
                            } else {
                                (true, "OK", al_wrap((nf_h + nf_l)), mf, mi)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Verify a parsed dump file containing either an AArch64 MIR dump or a standard AIR/x86-64 MIR dump.
// !caps: (!fs-ro !try)
pub fn xav_a64_verify_air_file_rt(air_path: String, rt_tbls: Vec<Val>) -> (bool, String, i64, i64, i64) {
    if (!al_truthy(&(xav_file_exists_p(air_path)))) {
        (None, concat("AIR file not found: ", air_path), 0, 0, 0)
    } else {
        let rf = xa_try(
            (|| -> String {
                read_file(air_path)
            })
        );
        if (!(vecp(rf) && al_eq(al_at(rf, 0), sym("ok")))) {
            (None, concat("AIR read error in ", air_path, ": ", (al_at(rf, 1)).to_string()), 0, 0, 0)
        } else {
            let pr = try_parse_lisp(al_at(rf, 1));
            if (!(vecp(pr) && al_eq(al_at(pr, 0), sym("ok")))) {
                (None, concat("AIR parse error in ", air_path, ": ", (al_at(pr, 1)).to_string()), 0, 0, 0)
            } else {
                let forms = al_at(pr, 1);
                if forms.is_none() {
                    (None, concat("empty AIR file: ", air_path), 0, 0, 0)
                } else if (!tail(forms).is_none()) {
                    (None, concat("unexpected top-level forms after the AIR dump in ", air_path), 0, 0, 0)
                } else if pairp(xav_mir_dump_root_of(head(forms), "a64")) {
                    xav_a64_verify_form_rt(head(forms), rt_tbls)
                } else {
                    xav_verify_air_forms_rt(forms, rt_tbls, air_path)
                }
            }
        }
    }
}

/// Dump and verify a `.aln` source file through AArch64 MIR at `-O1` or `-O2`.
// !caps: (!fs-ro !exec !try)
pub fn xav_a64_verify_lisp_rt(comp: String, lisp_path: String, td: String, tag: String, o2: bool, rt_tbls: Vec<Val>) -> (bool, String, i64, i64, i64) {
    let ap = xav_path_join(td, concat(tag, ".a64dump"));
    let fn_name = (if al_truthy(&(o2)) { "xa-dump-air-a64-mir-o2-to" } else { "xa-dump-air-a64-mir-to" });
    let (ok_d, msg_d) = xav_run_cmd(
    vec![comp, "--call", fn_name, "--aln-file-arg", lisp_path, "--arg", ap],
    concat("dump-a64 ", tag)
);
    if ok_d.is_none() {
        (None, msg_d, 0, 0, 0)
    } else {
        xav_a64_verify_air_file_rt(ap, rt_tbls)
    }
}

/// Dump and verify a Typed Alien-S `.aln` module file through AArch64 MIR.
// !caps: (!fs-ro !exec !try)
pub fn xav_a64_verify_s_lisp_rt(comp: String, s_path: String, td: String, tag: String, rt_tbls: Vec<Val>) -> (bool, String, i64, i64, i64) {
    let ap = xav_path_join(td, concat(tag, ".a64sdump"));
    let (ok_d, msg_d) = xav_run_cmd(
    vec![comp, "--call", "xa-dump-air-a64-s-mir-to", "--aln-file-arg", s_path, "--arg", ap],
    concat("dump-a64-s ", tag)
);
    if ok_d.is_none() {
        (None, msg_d, 0, 0, 0)
    } else {
        xav_a64_verify_air_file_rt(ap, rt_tbls)
    }
}

/// CLI `--arch aarch64 --file <aln>` mode: verify AArch64 MIR at both `-O1` and `-O2`.
// !caps: (!io !fs-ro !exec !try)
pub fn xav_a64_run_file_mode(cfg: XaiCfgMap, td: String, t0: Val) -> i64 {
    let comp = cfg.get("compiler");
    let lp = cfg.get("file");
    let lbl = xav_file_label(cfg);
    if (!al_truthy(&(xav_file_exists_p(lp)))) {
        xav_finish(td, t0, None, concat("source file not found: ", lp))
    } else {
        let rt_tbls = xav_make_rt_tables_opts(cfg.get("strict-unpriv"));
        let (ok1, m1, af1, mf1, mi1) = xav_a64_verify_lisp_rt(comp, lp, td, "file_a64_o1", None, rt_tbls);
        if ok1.is_none() {
            xav_finish(td, t0, None, concat(lbl, " (AArch64 -O1): ", m1))
        } else {
            let (ok2, m2, af2, mf2, mi2) = xav_a64_verify_lisp_rt(comp, lp, td, "file_a64_o2", true, rt_tbls);
            if ok2.is_none() {
                xav_finish(td, t0, None, concat(lbl, " (AArch64 -O2): ", m2))
            } else {
                xav_finish(
                    td,
                    t0,
                    true,
                    concat("file=", lbl, " a64-o1(air_fns=", af1.to_string(), ",mir_fns=", mf1.to_string(), ",mir_insts=", mi1.to_string(), ")", " a64-o2(air_fns=", af2.to_string(), ",mir_fns=", mf2.to_string(), ",mir_insts=", mi2.to_string(), ")")
                )
            }
        }
    }
}

