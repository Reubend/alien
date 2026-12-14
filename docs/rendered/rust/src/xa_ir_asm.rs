// [Alien pure view (rust) | 221 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of string chunks, label names, or mnemonics used across IR and assembler passes.
pub type XaIrStrList = Vec<String>;

/// List of fixnum integers used for register indices, opcodes, and packed byte chunks.
pub type XaIrIntList = Vec<i64>;

/// Pair of strings for two-part assembler and label records.
pub type XaIrStrPair = (String, String);

/// Pair of fixnum integers for offset/size and code/data records.
pub type XaIrIntPair = (i64, i64);

/// String-to-integer map alias for assembler label and symbol tables.
pub type XaIrIdMap = HashMap<String, i64>;

/// String membership set alias for assembler label and routine tables.
pub type XaIrStrSet = HashMap<String, bool>;

/// Concatenate three strings using Stage-0-safe fixed-arity cat.
pub fn xa_cat3(s1: String, s2: String, s3: String) -> String {
    concat(s1, s2, s3)
}

/// Concatenate four strings without variadic cat overhead in Stage-0.
pub fn xa_cat4(s1: String, s2: String, s3: String, s4: String) -> String {
    concat(s1, concat(s2, s3, s4))
}

/// Concatenate five strings via nested fixed-arity cat calls for Stage-0 compatibility.
pub fn xa_cat5(s1: String, s2: String, s3: String, s4: String, s5: String) -> String {
    concat(s1, xa_cat4(s2, s3, s4, s5))
}

/// Pairwise-merge adjacent strings in one O(n) pass so tree-joining avoids quadratic copying.
pub fn xa_join_pass(xs: XaIrStrList, acc: XaIrStrList) -> XaIrStrList {
    if xs.is_none() {
        reverse(acc)
    } else if tail(xs).is_none() {
        reverse(cons(head(xs), acc))
    } else {
        let merged = concat(head(xs), nth(1, xs));
        xa_join_pass(tail(tail(xs)), cons(merged, acc))
    }
}

/// Concatenate a list of string chunks in O(n log n) via repeated pairwise merges.
pub fn xa_join_chunks(xs: XaIrStrList) -> String {
    if xs.is_none() {
        ""
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        xa_join_chunks(xa_join_pass(xs, None))
    }
}

/// Reverse an accumulated string-chunk list and join it via balanced pairwise concatenation.
pub fn xa_join_rev(revxs: XaIrStrList) -> String {
    xa_join_chunks(reverse(revxs))
}

/// Prepend two cells at a time so the native compiler can combine their allocation checks.
// local
fn xa_rev_prepend_pairs(xs: Val, acc: Val) -> Val {
    if pairp(xs) {
        let rest = tail(xs);
        if pairp(rest) {
            xa_rev_prepend_pairs(tail(rest), cons(head(rest), cons(head(xs), acc)))
        } else if rest.is_none() {
            cons(head(xs), acc)
        } else {
            panic!("{}", "Expected a proper list");
        }
    } else if xs.is_none() {
        acc
    } else {
        panic!("{}", "Expected a proper list");
    }
}

/// Reverse-prepend without copying the destination tail. An empty tail needs only the native reverse.
pub fn xa_rev_prepend(xs: Vec<Val>, acc: Val) -> Val {
    if acc.is_none() {
        reverse(xs)
    } else {
        xa_rev_prepend_pairs(xs, acc)
    }
}

/// Append two lists, copying only the first rather than building and then copying its reversal.
pub fn xa_append_fast(xs: Vec<Val>, ys: Vec<Val>) -> Vec<Val> {
    append(xs, ys)
}

/// Count a proper compiler list using the native unrolled list traversal.
pub fn xa_list_len(xs: Vec<Val>) -> i64 {
    xs.len()
}

/// Abort compilation with an explicit diagnostic when an unknown x86-64 IR mnemonic is encountered.
pub fn xa_op_id_bad(op: String) -> i64 {
    panic!("{}", concat("Unknown IR opcode: ", op));
}

/// Fail closed on an x86-64 MIR opcode that no sizer, encoder or GAS printer arm names (an unassigned id from 227 up, a
/// negative id): their catch-all arms used to size it as 3 bytes, encode it as the 0xF7 unary `idiv` and print `imul`.
pub fn xa_x64_mir_unknown_err(op: Val) -> Val {
    panic!("{}", concat("Unknown x86-64 MIR opcode: ", op.to_string()));
}

/// Map 'a'-prefixed x86-64 IR mnemonics (add/and/adc/ascii/align/SSE add) to dense integer opcode IDs.
pub fn xa_op_id_a(op: String) -> i64 {
    if (op == "add-ri") {
        11
    } else if (op == "add32-ri") {
        266
    } else if (op == "add-rr") {
        23
    } else if (op == "and-ri") {
        31
    } else if (op == "and-rr") {
        26
    } else if (op == "adc-rr") {
        29
    } else if (op == "ascii") {
        48
    } else if (op == "align8") {
        50
    } else if (op == "align16") {
        51
    } else if (op == "align32") {
        191
    } else if (op == "align64") {
        267
    } else if (op == "addsd-xx") {
        86
    } else if (op == "addpd-xx") {
        99
    } else if (op == "addss-xx") {
        118
    } else if (op == "addps-xx") {
        169
    } else {
        xa_op_id_bad(op)
    }
}

/// Map 'c'-prefixed x86-64 IR mnemonics (cmp/call/cpuid/cqo/cmovcc/FP conversions) to opcode IDs.
pub fn xa_op_id_c(op: String) -> i64 {
    if (op == "cmp-ri") {
        10
    } else if (op == "cmp-rr") {
        22
    } else if (op == "call") {
        9
    } else if (op == "call-r") {
        59
    } else if (op == "cpuid") {
        103
    } else if (op == "cqo") {
        52
    } else if (op == "cmovcc") {
        76
    } else if (op == "cvtsi2sd-xr") {
        92
    } else if (op == "cvttsd2si-rx") {
        93
    } else if (op == "cvtss2sd-xx") {
        116
    } else if (op == "cvtsd2ss-xx") {
        117
    } else if (op == "cmpps-xxi") {
        223
    } else {
        xa_op_id_bad(op)
    }
}

/// Map the primary 'm'-prefixed x86-64 IR mov/movzx mnemonics to dense integer opcode IDs.
pub fn xa_op_id_m(op: String) -> i64 {
    if (op == "mov-rr") {
        1
    } else if (op == "mov-rm") {
        2
    } else if (op == "mov-mr") {
        3
    } else if (op == "mov-ri") {
        4
    } else if (op == "mov-rrip") {
        16
    } else if (op == "mov-ripr") {
        17
    } else if (op == "mov-mr8") {
        39
    } else if (op == "movzx-rm8") {
        38
    } else if (op == "movzx-rx8") {
        40
    } else if (op == "mov-xr8") {
        41
    } else if (op == "mov-rx32") {
        42
    } else {
        xa_op_id_m2(op)
    }
}

/// Map extended 'm'-prefixed IR mnemonics (indexed/32-bit/16-bit/TLS/SSE/mul) to opcode IDs.
pub fn xa_op_id_m2(op: String) -> i64 {
    if (op == "mov-xr32") {
        43
    } else if (op == "mov-rx64") {
        44
    } else if (op == "mov-xr64") {
        45
    } else if (op == "mov-rr32") {
        56
    } else if (op == "mov-rgs") {
        70
    } else if (op == "mov-gsr") {
        71
    } else if (op == "mul-r") {
        63
    } else if (op == "movq-xr") {
        79
    } else if (op == "movq-rx") {
        80
    } else if (op == "movdqu-xm") {
        81
    } else if (op == "mulsd-xx") {
        88
    } else if (op == "minsd-xx") {
        184
    } else if (op == "maxsd-xx") {
        185
    } else if (op == "minps-xx") {
        200
    } else if (op == "minpd-xx") {
        201
    } else if (op == "maxps-xx") {
        202
    } else if (op == "maxpd-xx") {
        203
    } else if (op == "mulpd-xx") {
        100
    } else if (op == "movsd-xx") {
        94
    } else if (op == "movsd-xm") {
        95
    } else if (op == "movsd-mx") {
        96
    } else if (op == "movupd-xm") {
        97
    } else if (op == "movupd-mx") {
        98
    } else if (op == "movss-xm") {
        114
    } else if (op == "movss-mx") {
        115
    } else if (op == "mulss-xx") {
        119
    } else if (op == "mulps-xx") {
        170
    } else if (op == "movsxd-rx32") {
        120
    } else if (op == "mov-rm32") {
        135
    } else if (op == "movsxd-rm32") {
        261
    } else if (op == "bt-rr") {
        263
    } else if (op == "mov-mr32") {
        136
    } else if (op == "movzx-rb") {
        141
    } else if (op == "mov-mi64") {
        142
    } else if (op == "movsx-rm16") {
        143
    } else if (op == "movzx-rm16") {
        245
    } else if (op == "movzx-rx16") {
        246
    } else if (op == "mov-rx32-1") {
        247
    } else if (op == "mov-xr32-1") {
        248
    } else if (op == "mov-mr16") {
        144
    } else if (op == "movsx-rr") {
        145
    } else if (op == "mov-gsi64") {
        150
    } else if (op == "movdqu-mx") {
        151
    } else if (op == "movdqa-xx") {
        152
    } else if (op == "movdqu-xrip") {
        180
    } else {
        xa_op_id_bad(op)
    }
}

/// Map 'p'-prefixed IR mnemonics (push/pop/popcnt/pause/SSE/SSSE3 packed ops) to dense opcode IDs.
pub fn xa_op_id_p(op: String) -> i64 {
    if (op == "push") {
        18
    } else if (op == "pop") {
        19
    } else if (op == "push-i") {
        20
    } else if (op == "popcnt-rr") {
        69
    } else if (op == "pause") {
        75
    } else if (op == "pcmpeqb-xx") {
        82
    } else if (op == "por-xx") {
        83
    } else if (op == "pmovmskb-rx") {
        84
    } else if (op == "punpcklqdq-xx") {
        85
    } else if (op == "punpckhqdq-xx") {
        153
    } else if (op == "paddd-xx") {
        154
    } else if (op == "paddb-xx") {
        179
    } else if (op == "pcmpgtb-xx") {
        181
    } else if (op == "paddq-xx") {
        192
    } else if (op == "psubq-xx") {
        193
    } else if (op == "pand-xx") {
        195
    } else if (op == "psubd-xx") {
        199
    } else if (op == "pcmpgtd-xx") {
        204
    } else if (op == "pmuludq-xx") {
        205
    } else if (op == "punpckldq-xx") {
        206
    } else if (op == "pshufd-xxi") {
        155
    } else if (op == "pshufb-xx") {
        156
    } else if (op == "palignr-xxi") {
        157
    } else if (op == "pxor-xx") {
        168
    } else if (op == "pmaddwd-xx") {
        217
    } else if (op == "punpcklbw-xx") {
        218
    } else if (op == "punpckhbw-xx") {
        219
    } else if (op == "psraw-xi") {
        220
    } else if (op == "packssdw-xx") {
        222
    } else if (op == "pandn-xx") {
        224
    } else {
        xa_op_id_bad(op)
    }
}

/// Map 's'-prefixed IR mnemonics (sub/sbb/shifts/syscall/SSE scalar/setcc/SHA-NI) to opcode IDs.
pub fn xa_op_id_s(op: String) -> i64 {
    if (op == "sub-ri") {
        12
    } else if (op == "sub-rr") {
        24
    } else if (op == "sbb-rr") {
        30
    } else if (op == "shl-ri") {
        34
    } else if (op == "shr-ri") {
        35
    } else if (op == "sar-ri") {
        36
    } else if (op == "syscall") {
        53
    } else if (op == "shl-rcl") {
        57
    } else if (op == "shr-rcl") {
        58
    } else if (op == "sar-rcl") {
        67
    } else if (op == "subsd-xx") {
        87
    } else if (op == "subpd-xx") {
        194
    } else if (op == "subps-xx") {
        198
    } else if (op == "sqrtsd-xx") {
        90
    } else if (op == "sqrtpd-xx") {
        209
    } else if (op == "setcc") {
        140
    } else if (op == "sha256rnds2-xx") {
        158
    } else if (op == "sha256msg1-xx") {
        159
    } else if (op == "sha256msg2-xx") {
        160
    } else if (op == "sha1rnds4-xxi") {
        239
    } else if (op == "sha1nexte-xx") {
        240
    } else if (op == "sha1msg1-xx") {
        241
    } else if (op == "sha1msg2-xx") {
        242
    } else if (op == "shufps-xxi") {
        221
    } else {
        xa_op_id_bad(op)
    }
}

/// Map primary AVX/AVX2/FMA 'v'-prefixed f64 and vzeroupper IR mnemonics to opcode IDs.
pub fn xa_op_id_v(op: String) -> i64 {
    if (op == "vzeroupper") {
        105
    } else if (op == "vmovupd-ym") {
        106
    } else if (op == "vmovupd-my") {
        107
    } else if (op == "vaddpd-yyy") {
        108
    } else if (op == "vmulpd-yyy") {
        109
    } else if (op == "vfmadd231pd-yyy") {
        110
    } else if (op == "vfmadd231sd-xxx") {
        161
    } else if (op == "vbroadcastsd-ym") {
        111
    } else if (op == "vextractf128-xyi") {
        112
    } else if (op == "vpxor-yyy") {
        113
    } else if (op == "vsubpd-yyy") {
        212
    } else if (op == "vdivpd-yyy") {
        213
    } else if (op == "vsqrtpd-yy") {
        214
    } else if (op == "vfnmadd231sd-xxx") {
        215
    } else if (op == "vfnmadd231ss-xxx") {
        216
    } else if (op == "vcvtph2ps-xx") {
        225
    } else if (op == "vcvtps2ph-xxi") {
        226
    } else {
        xa_op_id_v2(op)
    }
}

/// Map secondary AVX/AVX2/FMA 'v'-prefixed f32 and packed-integer IR mnemonics to opcode IDs.
pub fn xa_op_id_v2(op: String) -> i64 {
    if (op == "vmovups-ym") {
        121
    } else if (op == "vmovups-my") {
        122
    } else if (op == "vaddps-yyy") {
        123
    } else if (op == "vmulps-yyy") {
        124
    } else if (op == "vfmadd231ps-yyy") {
        125
    } else if (op == "vfmadd231ss-xxx") {
        162
    } else if (op == "vbroadcastss-ym") {
        126
    } else if (op == "vmovdqu-ym") {
        127
    } else if (op == "vmovdqu-my") {
        128
    } else if (op == "vpaddd-yyy") {
        129
    } else if (op == "vpmulld-yyy") {
        130
    } else if (op == "vpcmpeqb-yyy") {
        131
    } else if (op == "vpmovmskb-ry") {
        132
    } else if (op == "vpbroadcastb-yx") {
        133
    } else if (op == "vcvtps2pd-ym") {
        134
    } else if (op == "vmovapd-yy") {
        164
    } else if (op == "vbroadcastsd-yx") {
        165
    } else if (op == "vbroadcastss-yx") {
        166
    } else if (op == "vcvtps2pd-yx") {
        167
    } else if (op == "vpmovsxdq-ym") {
        171
    } else if (op == "vpaddq-yyy") {
        172
    } else if (op == "vpmovsxdq-yx") {
        173
    } else if (op == "vpor-yyy") {
        174
    } else if (op == "vfmadd213pd-yyy") {
        175
    } else if (op == "vfmadd213ps-yyy") {
        176
    } else if (op == "vpsubq-yyy") {
        249
    } else if (op == "vpand-yyy") {
        250
    } else if (op == "vpmuludq-yyy") {
        251
    } else if (op == "vpunpcklqdq-yyy") {
        252
    } else if (op == "vpsrlq-yyi") {
        253
    } else if (op == "vpsllq-yyi") {
        254
    } else if (op == "vpshufd-yyi") {
        255
    } else if (op == "vpbroadcastq-yx") {
        256
    } else if (op == "vinserti128-yyxi") {
        257
    } else if (op == "vextracti128-xyi") {
        258
    } else if (op == "vmovq-xr") {
        259
    } else if (op == "vmovq-rx") {
        260
    } else if (op == "vpmullq-yyy") {
        264
    } else if (op == "vprolq-yyi") {
        265
    } else if (op == "vpcmpgtb-yyy") {
        268
    } else if (op == "vpcmpgtd-yyy") {
        269
    } else if (op == "vcmppd-yyyi") {
        270
    } else if (op == "vmovmskps-ry") {
        271
    } else if (op == "vmovmskpd-ry") {
        272
    } else {
        xa_op_id_bad(op)
    }
}

/// Dispatch an IR mnemonic string (or passthrough integer ID) by first byte to its numeric opcode.
pub fn xa_op_id(op: Val) -> i64 {
    if numberp(op) {
        op
    } else if (op.len() == 0) {
        panic!("{}", "Empty IR opcode");
    } else {
        match al_at(op, 0) {
            97 => {
                xa_op_id_a(op)
            }
            98 => {
                if (op == "bsf-rr") {
                    78
                } else if (op == "bsr-rr") {
                    139
                } else if (op == "bswap32") {
                    138
                } else if (op == "bswap64") {
                    207
                } else {
                    xa_op_id_bad(op)
                }
            }
            99 => {
                xa_op_id_c(op)
            }
            100 => {
                if (op == "div-r") {
                    65
                } else if (op == "div-r32") {
                    238
                } else if (op == "divsd-xx") {
                    89
                } else if (op == "divpd-xx") {
                    208
                } else {
                    xa_op_id_bad(op)
                }
            }
            102 => {
                if (op == "fence") {
                    186
                } else {
                    xa_op_id_bad(op)
                }
            }
            104 => {
                if (op == "hlt") {
                    237
                } else {
                    xa_op_id_bad(op)
                }
            }
            105 => {
                if (op == "imul-rr") {
                    37
                } else if (op == "imul-r") {
                    64
                } else if (op == "idiv-r") {
                    66
                } else if (op == "imul-rri") {
                    77
                } else if (op == "in-al-dx") {
                    227
                } else if (op == "in-ax-dx") {
                    228
                } else if (op == "in-eax-dx") {
                    229
                } else {
                    xa_op_id_bad(op)
                }
            }
            106 => {
                if (op == "jcc") {
                    5
                } else if (op == "jcc-s") {
                    6
                } else if (op == "jmp") {
                    7
                } else if (op == "jmp-s") {
                    8
                } else if (op == "jmp-r") {
                    60
                } else {
                    xa_op_id_bad(op)
                }
            }
            108 => {
                if (op == "label") {
                    0
                } else if (op == "lea-rm") {
                    14
                } else if (op == "lea-rip") {
                    15
                } else if (op == "lea-sib") {
                    148
                } else if (op == "lock-xadd-mr") {
                    72
                } else if (op == "lock-xchg-mr") {
                    73
                } else if (op == "lock-cmpxchg-mr") {
                    74
                } else {
                    xa_op_id_bad(op)
                }
            }
            109 => {
                xa_op_id_m(op)
            }
            110 => {
                if (op == "neg-r") {
                    61
                } else if (op == "not-r") {
                    62
                } else {
                    xa_op_id_bad(op)
                }
            }
            111 => {
                if (op == "or-rr") {
                    25
                } else if (op == "or-ri") {
                    32
                } else if (op == "out-dx-al") {
                    230
                } else if (op == "out-dx-ax") {
                    231
                } else if (op == "out-dx-eax") {
                    232
                } else {
                    xa_op_id_bad(op)
                }
            }
            112 => {
                xa_op_id_p(op)
            }
            113 => {
                if (op == "quad-data") {
                    46
                } else if (op == "quad-label") {
                    47
                } else {
                    xa_op_id_bad(op)
                }
            }
            114 => {
                if (op == "ret") {
                    21
                } else if (op == "rep-movsb") {
                    54
                } else if (op == "rep-movsq") {
                    55
                } else if (op == "rep-stosb") {
                    243
                } else if (op == "rep-stosq") {
                    244
                } else if (op == "rdtsc") {
                    68
                } else if (op == "ror-ri32") {
                    137
                } else if (op == "ror-ri64") {
                    183
                } else if (op == "rdgsbase") {
                    177
                } else if (op == "rdmsr") {
                    233
                } else if (op == "rdrand-r") {
                    235
                } else if (op == "rdseed-r") {
                    236
                } else if (op == "roundsd-xxi") {
                    262
                } else {
                    xa_op_id_bad(op)
                }
            }
            115 => {
                xa_op_id_s(op)
            }
            116 => {
                if (op == "test-ri") {
                    13
                } else if (op == "test-rr") {
                    28
                } else {
                    xa_op_id_bad(op)
                }
            }
            117 => {
                if (op == "ucomisd-xx") {
                    91
                } else if (op == "unpcklpd-xx") {
                    101
                } else if (op == "unpckhpd-xx") {
                    102
                } else {
                    xa_op_id_bad(op)
                }
            }
            118 => {
                xa_op_id_v(op)
            }
            119 => {
                if (op == "wrgsbase") {
                    178
                } else if (op == "wrmsr") {
                    234
                } else {
                    xa_op_id_bad(op)
                }
            }
            120 => {
                if (op == "xor-rr") {
                    27
                } else if (op == "xor-rr32") {
                    163
                } else if (op == "xor-ri") {
                    33
                } else if (op == "xgetbv") {
                    104
                } else {
                    xa_op_id_bad(op)
                }
            }
            122 => {
                if (op == "zero-bytes") {
                    49
                } else {
                    xa_op_id_bad(op)
                }
            }
            _ => {
                xa_op_id_bad(op)
            }
        }
    }
}

/// Tail-recursively convert any string-head IR instructions into dense numeric-opcode form.
pub fn xa_norm_insts_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if numberp(op) {
            xa_norm_insts_loop(tail(xs), cons(ins, acc))
        } else {
            let nins = cons(xa_op_id(op), tail(ins));
            xa_norm_insts_loop(tail(xs), cons(nins, acc))
        }
    }
}

/// Fast-path scan checking whether an instruction list still contains string mnemonics needing normalization.
pub fn xa_has_str_op_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if numberp(head(head(xs))).is_none() {
        true
    } else {
        xa_has_str_op_p(tail(xs))
    }
}

/// Normalize an IR stream to numeric opcodes only if any string mnemonics are present.
pub fn xa_norm_insts(xs: Val) -> Val {
    if xa_has_str_op_p(xs).is_none() {
        xs
    } else {
        xa_norm_insts_loop(xs, None)
    }
}

/// Prepend a zero-operand x86-64 IR instruction onto a reverse instruction accumulator.
pub fn xa_op0(op: Val, acc: Val) -> Val {
    cons(vec![xa_op_id(op)], acc)
}

/// Prepend a one-operand x86-64 IR instruction onto a reverse instruction accumulator.
pub fn xa_op1(op: Val, x: Val, acc: Val) -> Val {
    cons(vec![xa_op_id(op), x], acc)
}

/// Prepend a two-operand x86-64 IR instruction onto a reverse instruction accumulator.
pub fn xa_op2(op: Val, x: Val, y: Val, acc: Val) -> Val {
    cons(vec![xa_op_id(op), x, y], acc)
}

/// Prepend a three-operand x86-64 IR instruction onto a reverse instruction accumulator.
pub fn xa_op3(op: Val, x: Val, y: Val, z: Val, acc: Val) -> Val {
    cons(vec![xa_op_id(op), x, y, z], acc)
}

/// Detect symbols with the 'xa-' prefix so xa-asm/xa-emit pass helper calls through unchanged.
pub fn xa_asm_is_xa_sym_p(s: Val) -> Val {
    if symbolp(s).is_none() {
        None
    } else {
        let st = string_downcase(s.to_string());
        (
            (st.len() >= 3) &&
            ((&st[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-")
        )
    }
}

/// Reject nested xa-asm/xa-emit/xa-cmod-upd/xa-fnctx-upd macros inside instruction pipelines.
pub fn xa_asm_forbid_nested_p(s: Val) -> Val {
    if symbolp(s).is_none() {
        None
    } else {
        let st = string_downcase(s.to_string());
        ((st == "xa-asm") || ((st == "xa-emit") || ((st == "xa-cmod-upd") || (st == "xa-fnctx-upd"))))
    }
}

/// Verify an S-expression operand list is nil-terminated before macro-expanding IR steps.
pub fn xa_asm_proper_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xa_asm_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Lower one xa-asm step into a threaded xa-op0..3 call or pass through a valid xa-* helper.
pub fn xa_asm_step(op: Val) -> Val {
    if (symbolp(op) && (!op.is_none()) && (!(al_eq(op, true)))) {
        if al_truthy(&(xa_asm_forbid_nested_p(op))) {
            panic!("{}", concat("xa-asm: nested macro step not allowed: ", op.to_string()));
        } else {
            op
        }
    } else if (pairp(op) && al_truthy(&(xa_asm_is_xa_sym_p(head(op))))) {
        if al_truthy(&(xa_asm_forbid_nested_p(head(op)))) {
            panic!("{}", concat("xa-asm: nested macro step not allowed: ", head(op).to_string()));
        } else {
            op
        }
    } else if (pairp(op) && symbolp(head(op)) && al_truthy(&(xa_asm_proper_list_p(tail(op))))) {
        let mn = string_downcase(head(op).to_string());
        let id = xa_op_id(mn);
        let args = tail(op);
        let n = xa_list_len(args);
        if (n == 0) {
            vec![sym("xa-op0"), id]
        } else if (n == 1) {
            vec![sym("xa-op1"), id, nth(0, args)]
        } else if (n == 2) {
            vec![sym("xa-op2"), id, nth(0, args), nth(1, args)]
        } else if (n == 3) {
            vec![sym("xa-op3"), id, nth(0, args), nth(1, args), nth(2, args)]
        } else {
            panic!("{}", concat("xa-asm: invalid operand count for ", mn));
        }
    } else {
        panic!("{}", "xa-asm: invalid instruction form");
    }
}

/// Tail-recursively expand every step in an xa-asm body into a list of ->> pipeline forms.
pub fn xa_asm_steps_loop(ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_asm_steps_loop(tail(ops), cons(xa_asm_step(head(ops)), acc))
    }
}

/// Compile-time macro threading x86-64 IR instructions onto a reverse accumulator via ->>.
// macro
pub fn xa_asm(acc: Val, ops: Val) -> Val {
    cons(sym("->>"), cons(acc, xa_asm_steps_loop(ops, None)))
}

/// Lower one xa-emit step into an xa-cmod-emit call or pass through a valid xa-* module helper.
pub fn xa_emit_step(op: Val) -> Val {
    if (symbolp(op) && (!op.is_none()) && (!(al_eq(op, true)))) {
        if al_truthy(&(xa_asm_forbid_nested_p(op))) {
            panic!("{}", concat("xa-emit: nested macro step not allowed: ", op.to_string()));
        } else {
            op
        }
    } else if (pairp(op) && al_truthy(&(xa_asm_is_xa_sym_p(head(op))))) {
        if al_truthy(&(xa_asm_forbid_nested_p(head(op)))) {
            panic!("{}", concat("xa-emit: nested macro step not allowed: ", head(op).to_string()));
        } else {
            op
        }
    } else if (pairp(op) && symbolp(head(op)) && al_truthy(&(xa_asm_proper_list_p(tail(op))))) {
        let mn = string_downcase(head(op).to_string());
        let id = xa_op_id(mn);
        let args = tail(op);
        let n = xa_list_len(args);
        if (n > 4) {
            panic!("{}", concat("xa-emit: invalid operand count for ", mn));
        } else {
            vec![sym("xa-cmod-emit"), cons(sym("list"), cons(id, args))]
        }
    } else {
        panic!("{}", "xa-emit: invalid instruction form");
    }
}

/// Tail-recursively expand every step in an xa-emit body into a list of ->> pipeline forms.
pub fn xa_emit_steps_loop(ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_emit_steps_loop(tail(ops), cons(xa_emit_step(head(ops)), acc))
    }
}

/// Compile-time macro threading x86-64 IR instructions directly onto a compiler module state via ->>.
// macro
pub fn xa_emit(mod_: Val, ops: Val) -> Val {
    cons(sym("->>"), cons(mod_, xa_emit_steps_loop(ops, None)))
}

/// Linear membership test over small keyword, register, and label lists.
pub fn xa_sys_memq<A>(x: A, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == x) {
        true
    } else {
        xa_sys_memq(x, tail(xs))
    }
}

/// Emit cnt pushes of rax (= tag 7 nil) to zero-initialize large GC root frames.
pub fn xa_rt_pro_loop(cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else {
        let buf = xa_asm(acc, push(0));
        xa_rt_pro_loop((cnt - 1), buf)
    }
}

/// Emit cnt compact push-imm 7 instructions to initialize small GC root slots to nil.
pub fn xa_rt_pro_push7_loop(cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else {
        let buf = xa_asm(acc, push_i(7));
        xa_rt_pro_push7_loop((cnt - 1), buf)
    }
}

/// Initialize extra GC-traced stack frame slots with tagged nil (7) using inline pushes or rax.
pub fn xa_rt_pro_slots(extra: Val, acc: Val) -> Val {
    if (extra <= 0) {
        acc
    } else if (extra <= 4) {
        xa_rt_pro_push7_loop(extra, acc)
    } else {
        let buf = xa_asm(acc, mov_ri(0, 7));
        xa_rt_pro_loop(extra, buf)
    }
}

/// Emit the standard Alien runtime GC-scannable frame prologue: push rbp, nslots tag, rbx/r14/r15, nil slots, and raw scratch.
/// A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
pub fn xa_rt_pro_with(nslots: Val, rawb: Val, acc: Val) -> Val {
    let _n = xa_frame_slots_check(nslots);
    let buf = xa_asm(acc, push(5));
    let buf_2 = xa_asm(buf, mov_rr(5, 4));
    let buf_3 = xa_asm(buf_2, push_i(nslots));
    let buf_4 = xa_asm(buf_3, push(3));
    let buf_5 = xa_asm(buf_4, push(14));
    let buf_6 = xa_asm(buf_5, push(15));
    let extra = (nslots - 3);
    let buf_7 = xa_rt_pro_slots(extra, buf_6);
    if (rawb > 0) {
        xa_asm(buf_7, sub_ri(4, rawb))
    } else {
        buf_7
    }
}

/// Emit the standard Alien runtime frame epilogue restoring r15/r14/rbx/rsp/rbp and returning.
pub fn xa_rt_epi_onto(acc: Val) -> Val {
    xa_asm(acc, mov_rm(15, 5, -32), mov_rm(14, 5, -24), mov_rm(3, 5, -16), mov_rr(4, 5), pop(5), ret())
}

/// Emit a NUL-terminated 8-byte-aligned C string literal into .data under label lbl (shared by the
/// portable-runtime and AIR XAO data emitters).
pub fn xa_rt_data_cstr(lbl: Val, text: Val, acc: Val) -> Val {
    xa_asm(acc, label(lbl), ascii(text), zero_bytes(1), align8())
}

/// Emit a byte-addressed C string without padding; callers must align any following tagged objects.
pub fn xa_rt_data_packed_cstr(lbl: Val, text: Val, acc: Val) -> Val {
    xa_asm(acc, label(lbl), ascii(text), zero_bytes(1))
}

/// Emit a labeled 64-bit integer scalar word into .data.
pub fn xa_rt_data_q(lbl: Val, val: Val, acc: Val) -> Val {
    let buf = xa_asm(acc, label(lbl));
    xa_asm(buf, quad_data(val))
}

/// Convert a 0-based local frame slot index to its negative rbp byte offset below the saved prologue registers
/// (shared by the buffer-based init/quote emitters).
pub fn xa_slot_off(slot: i64) -> i64 {
    let s8 = (slot * 8);
    (-40 - s8)
}

/// Largest GC slot count a counted frame may declare in its `[fp-8]` header: the runtime GC stack walkers scan a frame
/// only while that header is below 65536, so the slots of a larger frame would never be traced or updated.
pub fn xa_frame_max_slots() -> i64 {
    65535
}

/// Return `nslots` when a counted frame of that many GC slots stays within `xa-frame-max-slots`; otherwise fail the
/// compile, since the GC would silently skip the whole frame and leave its objects stale after the first collection.
pub fn xa_frame_slots_check(nslots: i64) -> i64 {
    if (nslots > xa_frame_max_slots()) {
        panic!("{}", concat("Frame error: a counted GC frame needs ", concat(nslots.to_string(), " slots, above the 65535 the GC stack walkers scan (nest quoted literals less deeply or split the function)")));
    } else {
        nslots
    }
}

/// Highest init-frame GC slot a quoted `#(...)` literal may stage its elements in for one `rt_b_vec` call (16 KiB of
/// slots, half the 4096-slot sandbox frame cap). A literal whose `n` staging slots would end past it is built in place in
/// a heap vector instead (one slot), which keeps every startup init frame small and far below `xa-frame-max-slots`
/// however wide its quoted vectors are.
pub fn xa_init_qvec_slot_budget() -> i64 {
    2048
}

/// True when a quoted vector literal of `n` elements whose staging slots start at init-frame slot `slot` evaluates its
/// elements into consecutive GC slots for `rt_b_vec`; nil selects the in-place build (`rt_w2p_alloc_vec_nil`, then one
/// `rt_rem_slot` barrier store per element). Every x86-64 and AArch64 quote emitter and slot counter uses this test.
pub fn xa_init_qvec_staged_p(slot: i64, n: i64) -> bool {
    (al_wrap((slot + n)) <= xa_init_qvec_slot_budget())
}

/// Emits one static 40-byte first-class builtin closure descriptor (header 10272, entry label, arity, nenv=0, self=nil),
/// self-aligned to 8 bytes: its tagged value is address + 4, so an odd start after an unaligned record reads as tag 5.
pub fn xa_rt_data_bclo(clbl: Val, flbl: Val, arity: Val, acc: Val) -> Val {
    xa_asm(acc, align8(), label(clbl), quad_data(10272), quad_label(flbl), quad_data(arity), quad_data(0), quad_data(7))
}

/// Pack an even-length list of 32-bit unsigned constants into little-endian 64-bit .data quad words.
pub fn xa_rt_act_emit_u32s_onto(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let w0 = head(xs);
        let w1 = nth(1, xs);
        let q = ((w1 * 4294967296) + w0);
        xa_rt_act_emit_u32s_onto(tail(tail(xs)), xa_asm(acc, quad_data(q)))
    }
}

/// Return the 64 FIPS 180-4 SHA-256 round constants K[0..63].
pub fn xa_rt_act_sha_k_list() -> Val {
    vec![
        1116352408,
        1899447441,
        3049323471,
        3921009573,
        961987163,
        1508970993,
        2453635748,
        2870763221,
        3624381080,
        310598401,
        607225278,
        1426881987,
        1925078388,
        2162078206,
        2614888103,
        3248222580,
        3835390401,
        4022224774,
        264347078,
        604807628,
        770255983,
        1249150122,
        1555081692,
        1996064986,
        2554220882,
        2821834349,
        2952996808,
        3210313671,
        3336571891,
        3584528711,
        113926993,
        338241895,
        666307205,
        773529912,
        1294757372,
        1396182291,
        1695183700,
        1986661051,
        2177026350,
        2456956037,
        2730485921,
        2820302411,
        3259730800,
        3345764771,
        3516065817,
        3600352804,
        4094571909,
        275423344,
        430227734,
        506948616,
        659060556,
        883997877,
        958139571,
        1322822218,
        1537002063,
        1747873779,
        1955562222,
        2024104815,
        2227730452,
        2361852424,
        2428436474,
        2756734187,
        3204031479,
        3329325298
    ]
}

/// Emit one 4-round Intel SHA-NI group g (0..15) with interleaved message schedule expansion.
/// Expects rsi=block64, r8=&K32[0], xmm1=STATE0[A,B,E,F], xmm2=STATE1[C,D,G,H], xmm8=SHUF_MASK,
/// xmm3..xmm6 preloaded & byte-swapped with W[0..15], and xmm11..xmm14 preloaded with K[0..3].
/// Places `pshufd xmm0, xmm0, 14` immediately after the first `sha256rnds2` to hide its latency behind msg2.
pub fn xa_rt_act_emit_shani_group_onto(g: Val, acc: Val) -> Val {
    let m0 = (3 + (g & 3));
    let m1 = (3 + ((g + 1) & 3));
    let m3 = (3 + ((g + 3) & 3));
    let koff = (g * 16);
    let a2 = if (g < 4) {
        xa_asm(acc, movdqa_xx(0, (11 + g)), paddd_xx(0, m0), sha256rnds2_xx(2, 1), pshufd_xxi(0, 0, 14))
    } else {
        xa_asm(acc, movdqu_xm(0, 8, koff), paddd_xx(0, m0), sha256rnds2_xx(2, 1), pshufd_xxi(0, 0, 14))
    };
    let a3 = if ((g >= 3) && (g <= 14)) {
        xa_asm(a2, movdqa_xx(7, m0), palignr_xxi(7, m3, 4), paddd_xx(m1, 7), sha256msg2_xx(m1, m0))
    } else {
        a2
    };
    let a4 = (if ((g >= 1) && (g <= 12)) { xa_asm(a3, sha256msg1_xx(m3, m0)) } else { a3 });
    xa_asm(a4, sha256rnds2_xx(1, 2))
}

/// Tail-recursively emit all 16 4-round SHA-NI groups (rounds 0..63).
pub fn xa_rt_act_emit_shani_groups_loop(g: Val, acc: Val) -> Val {
    if (g >= 16) {
        acc
    } else {
        xa_rt_act_emit_shani_groups_loop((g + 1), xa_rt_act_emit_shani_group_onto(g, acc))
    }
}

/// Emit the shared 64-round SHA-NI block compression core: preloads all 4 message words W[0..15] up front,
/// saves initial STATE0/STATE1 in xmm9/xmm10, runs 16 4-round groups using preloaded K[0..3] in xmm11..xmm14,
/// and accumulates back into xmm1/xmm2. Preserves GPRs, xmm8, and xmm11..xmm14; clobbers xmm0, xmm3..7, xmm9..10.
pub fn xa_rt_act_emit_shani_64rounds_onto(acc: Val) -> Val {
    let __th_1 = xa_asm(acc, movdqu_xm(3, 6, 0), movdqu_xm(4, 6, 16), movdqu_xm(5, 6, 32), movdqu_xm(6, 6, 48), pshufb_xx(3, 8), pshufb_xx(4, 8), pshufb_xx(5, 8), pshufb_xx(6, 8), movdqa_xx(9, 1), movdqa_xx(10, 2));
    let __th_2 = xa_rt_act_emit_shani_groups_loop(0, __th_1);
    let __th_3 = xa_op2("paddd-xx", 1, 9, __th_2);
    xa_op2("paddd-xx", 2, 10, __th_3)
}

/// Return the 6-byte encoding of SSE4.2 `crc32 rax, qword ptr [rsi]` (F2 48 0F 38 F1 06).
pub fn xa_rt_crc32c_q_bytes() -> Val {
    bytes_concat(
        vec![
            bytes_byte(242),
            bytes_byte(72),
            bytes_byte(15),
            bytes_byte(56),
            bytes_byte(241),
            bytes_byte(6)
        ]
    )
}

/// Return the 5-byte encoding of SSE4.2 `crc32 eax, byte ptr [rsi]` (F2 0F 38 F0 06).
pub fn xa_rt_crc32c_b_bytes() -> Val {
    bytes_concat(vec![bytes_byte(242), bytes_byte(15), bytes_byte(56), bytes_byte(240), bytes_byte(6)])
}

/// Emit the x86-64 SSE4.2 (+ optional PCLMULQDQ / AVX2+VPCLMULQDQ) CRC32C leaf `rt_crc32c_hw(rdi=seed_u32, rsi=ptr, rdx=len) -> rax=crc_u32`.
/// Frameless SysV nogc leaf; callers gate on `(rt_has_sse42 & 1) != 0` (`1`=SSE4.2, `3`=SSE4.2+PCLMUL, `7`=+VPCLMUL, `2`=SW).
/// Negative len runs `m4b_detect_sse42` and returns the flag stored.
pub fn xa_rt_crc32c_hw_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, label("rt_crc32c_hw"), cmp_ri(2, 0), jcc("l", ".Lrt_crc32c_hw_probe"), mov_rr32(0, 7), not_r(0), mov_rr32(0, 0));
    let a1 = xa_rt_crc32c_fast_onto(a0);
    xa_asm(a1, label(".Lrt_crc32c_hw_1w"), cmp_ri(2, 8), jcc("b", ".Lrt_crc32c_hw_tail"), label(".Lrt_crc32c_hw_q"), ascii(xa_rt_crc32c_q_bytes()), add_ri(6, 8), sub_ri(2, 8), cmp_ri(2, 8), jcc("ae", ".Lrt_crc32c_hw_q"), label(".Lrt_crc32c_hw_tail"), cmp_ri(2, 0), jcc("e", ".Lrt_crc32c_hw_done"), label(".Lrt_crc32c_hw_b"), ascii(xa_rt_crc32c_b_bytes()), add_ri(6, 1), sub_ri(2, 1), jcc("ne", ".Lrt_crc32c_hw_b"), label(".Lrt_crc32c_hw_done"), not_r(0), mov_rr32(0, 0), ret(), label(".Lrt_crc32c_hw_probe"), call("m4b_detect_sse42"), mov_rrip(0, "rt_has_sse42"), ret(), xa_rt_crc32c_detect_onto)
}

/// Emit `m4b_detect_sse42()`, called by `m4b_detect_cpu_features`: sets `rt_has_sse42` to 1 when CPUID.1:ECX bit 20
/// (SSE4.2) is set and `ALIEN_NO_SSE42=1` is absent from the environment, else to 2 (portable CRC32C loop). Keeps rbx.
pub fn xa_rt_crc32c_detect_onto(acc: Val) -> Val {
    xa_asm(acc, label("m4b_detect_sse42"), push(3), mov_ri(0, 1), xor_rr(1, 1), cpuid(), pop(3), mov_ri(0, 2), test_ri(1, 1048576), jcc("e", ".Lrt_sse42_store"), mov_rrip(8, "rt_cli_envp"), cmp_ri(8, 0), jcc("e", ".Lrt_sse42_set"), label(".Lrt_sse42_env_lp"), mov_rm(9, 8, 0), cmp_ri(9, 0), jcc("e", ".Lrt_sse42_set"), add_ri(8, 8), lea_rip(10, ".Lrt_sse42_env_key"), mov_ri(11, 15), label(".Lrt_sse42_env_cmp"), cmp_ri(11, 0), jcc("e", ".Lrt_sse42_env_hit"), movzx_rm8(0, 9, 0), movzx_rm8(2, 10, 0), cmp_rr(0, 2), jcc("ne", ".Lrt_sse42_env_lp"), add_ri(9, 1), add_ri(10, 1), sub_ri(11, 1), jmp(".Lrt_sse42_env_cmp"), label(".Lrt_sse42_env_hit"), movzx_rm8(0, 9, 0), cmp_ri(0, 49), jcc("ne", ".Lrt_sse42_env_lp"), movzx_rm8(0, 9, 1), cmp_ri(0, 0), jcc("e", ".Lrt_sse42_no"), jmp(".Lrt_sse42_env_lp"), label(".Lrt_sse42_no"), mov_ri(0, 2), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_set"), mov_ri(0, 1), test_ri(1, 2), jcc("e", ".Lrt_sse42_store"), mov_ri(0, 3), mov_rr(10, 1), and_ri(10, 402653184), cmp_ri(10, 402653184), jcc("ne", ".Lrt_sse42_store"), mov_rrip(8, "rt_has_sse42"), test_ri(8, 8), jcc("ne", ".Lrt_sse42_cap3_sticky"), mov_rrip(8, "rt_cli_envp"), cmp_ri(8, 0), jcc("e", ".Lrt_sse42_vpchk"), label(".Lrt_sse42_noavx_lp"), mov_rm(9, 8, 0), cmp_ri(9, 0), jcc("e", ".Lrt_sse42_vpchk"), add_ri(8, 8), lea_rip(10, ".Lrt_sse42_noavx_key"), mov_ri(11, 14), label(".Lrt_sse42_noavx_cmp"), cmp_ri(11, 0), jcc("e", ".Lrt_sse42_noavx_hit"), movzx_rm8(0, 9, 0), movzx_rm8(2, 10, 0), cmp_rr(0, 2), jcc("ne", ".Lrt_sse42_noavx_lp"), add_ri(9, 1), add_ri(10, 1), sub_ri(11, 1), jmp(".Lrt_sse42_noavx_cmp"), label(".Lrt_sse42_noavx_hit"), movzx_rm8(0, 9, 0), cmp_ri(0, 49), jcc("ne", ".Lrt_sse42_noavx_lp"), movzx_rm8(0, 9, 1), cmp_ri(0, 0), jcc("e", ".Lrt_sse42_cap3"), jmp(".Lrt_sse42_noavx_lp"), label(".Lrt_sse42_cap3"), mov_ri(0, 3), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_vpchk"), push(3), mov_ri(0, 0), cpuid(), cmp_ri(0, 7), jcc("b", ".Lrt_sse42_novp"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_sse42_novp"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), test_ri(3, 32), jcc("e", ".Lrt_sse42_novp"), test_ri(1, 1024), jcc("e", ".Lrt_sse42_novp"), pop(3), mov_ri(0, 7), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_novp"), pop(3), mov_ri(0, 3), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_cap3_sticky"), mov_ri(0, 11), label(".Lrt_sse42_store"), mov_ripr("rt_has_sse42", 0), ret(), label(".Lrt_sse42_env_key"), ascii("ALIEN_NO_SSE42="), label(".Lrt_sse42_noavx_key"), ascii("ALIEN_NO_AVX2="))
}

/// Emit `rt_x64_detect_avx2_fma()` and `rt_x64_detect_avx512vl_dq()`: probe CPUID + OSXSAVE + XGETBV(0) + F16C + AVX2
/// and AVX-512F+DQ+VL for C-hosted `--out-obj`/`--lib`/ACR/Win64 binaries. Preserves rbx, rsi, rdi (SysV & Win64 safe).
pub fn xa_rt_x64_detect_avx2_onto(acc: Val) -> Val {
    xa_asm(acc, label("rt_x64_detect_avx2_fma"), push(3), xor_rr(0, 0), mov_ripr("rt_has_avx512vl_dq", 0), cpuid(), mov_rr(8, 0), cmp_ri(8, 1), jcc("b", ".Lrt_det_avx2_done"), mov_ri(0, 1), cpuid(), mov_rr(9, 1), mov_rr(10, 9), and_ri(10, 939524096), cmp_ri(10, 939524096), jcc("ne", ".Lrt_det_chk_avx2"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_det_avx2_done"), mov_ri(0, 1), mov_ripr("rt_has_f16c", 0), label(".Lrt_det_chk_avx2"), cmp_ri(8, 7), jcc("b", ".Lrt_det_avx2_done"), mov_rr(10, 9), and_ri(10, 402657280), cmp_ri(10, 402657280), jcc("ne", ".Lrt_det_avx2_done"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_det_avx2_done"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), test_ri(3, 32), jcc("e", ".Lrt_det_avx2_done"), mov_ri(0, 1), mov_ripr("rt_has_avx2_fma", 0), label(".Lrt_det_avx2_done"), pop(3), ret(), label("rt_x64_detect_avx512vl_dq"), push(3), mov_rrip(0, "rt_has_avx2_fma"), cmp_ri(0, 0), jcc("e", ".Lrt_det_a512_done"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), shr_ri(3, 16), and_ri(3, 32771), cmp_ri(3, 32771), jcc("ne", ".Lrt_det_a512_done"), xor_rr(1, 1), xgetbv(), and_ri(0, 230), cmp_ri(0, 230), jcc("ne", ".Lrt_det_a512_done"), mov_ri(0, 1), mov_ripr("rt_has_avx512vl_dq", 0), label(".Lrt_det_a512_done"), pop(3), ret())
}

/// Compare two equal-length strings right-to-left so label suffixes (e.g. .L123) diverge immediately.
pub fn xa_str_cmp_rev(s1: String, s2: String, idx: i64) -> i64 {
    if (idx < 0) {
        0
    } else {
        let c1 = al_at(s1, idx);
        let c2 = al_at(s2, idx);
        if (c1 < c2) {
            -1
        } else if (c1 > c2) {
            1
        } else {
            xa_str_cmp_rev(s1, s2, al_wrap((idx - 1)))
        }
    }
}

/// Fast length-first, reverse-byte string comparator providing a total order for AVL symbol trees.
pub fn xa_str_cmp(s1: String, s2: String) -> i64 {
    if (s1 == s2) {
        0
    } else {
        let l1 = s1.len();
        let l2 = s2.len();
        if (l1 < l2) {
            -1
        } else if (l1 > l2) {
            1
        } else {
            xa_str_cmp_rev(s1, s2, al_wrap((l1 - 1)))
        }
    }
}

/// Return the greater of two numbers (used for AVL subtree height maintenance).
pub fn xa_max2(x: Val, y: Val) -> Val {
    if (x > y) {
        x
    } else {
        y
    }
}

/// Insert or update a key-value entry in an immutable Stage-0 AVL map.
pub fn xa_avl_put(k: Val, v: Val, tr: Val) -> Val {
    map_put((if tr.is_none() { HashMap::new() } else { tr }), k, v)
}

/// Look up a string key in an AVL tree, returning (t . val) if present or nil if absent.
pub fn xa_avl_get(k: Val, tr: Val) -> Val {
    if tr.is_none() {
        None
    } else {
        let v = tr.get(k);
        if v.is_none() {
            if tr.contains_key(k) {
                cons(true, None)
            } else {
                None
            }
        } else {
            cons(true, v)
        }
    }
}

/// Look up a key in a hash-map symbol table, returning (t . val) to disambiguate stored nil from absent.
pub fn xa_sb_get(s: Val, sb: Val) -> Val {
    if sb.is_none() {
        None
    } else {
        let v = sb.get(s);
        if v.is_none() {
            if sb.contains_key(s) {
                cons(true, None)
            } else {
                None
            }
        } else {
            cons(true, v)
        }
    }
}

/// Insert or update a key in a hash-map symbol table, lazily allocating the map when nil.
pub fn xa_sb_put(s: Val, v: Val, sb: Val) -> Val {
    map_put((if sb.is_none() { HashMap::new() } else { sb }), s, v)
}

/// Non-consing lookup: returns the stored value directly (nil if absent).
/// ONLY use on maps whose stored values are never nil (else absent vs nil is ambiguous).
pub fn xa_sb_get_val(s: Val, sb: Val) -> Val {
    if sb.is_none() {
        None
    } else {
        sb.get(s)
    }
}

/// Non-consing membership test.
pub fn xa_sb_has_p(s: Val, sb: Val) -> Val {
    if sb.is_none() {
        None
    } else {
        sb.contains_key(s)
    }
}

/// Record a label's address/entry in the assembler label map, lazily creating the map if nil.
pub fn xa_lbl_put(lbl: Val, v: Val, ltbl: Val) -> Val {
    map_put((if ltbl.is_none() { HashMap::new() } else { ltbl }), lbl, v)
}

/// Map x86-64 GPR number 0..15 to its 64-bit Intel/GAS register name (rax..r15).
pub fn xa_reg_name(r: i64) -> String {
    match r {
        0 => {
            "rax"
        }
        1 => {
            "rcx"
        }
        2 => {
            "rdx"
        }
        3 => {
            "rbx"
        }
        4 => {
            "rsp"
        }
        5 => {
            "rbp"
        }
        6 => {
            "rsi"
        }
        7 => {
            "rdi"
        }
        8 => {
            "r8"
        }
        9 => {
            "r9"
        }
        10 => {
            "r10"
        }
        11 => {
            "r11"
        }
        12 => {
            "r12"
        }
        13 => {
            "r13"
        }
        14 => {
            "r14"
        }
        _ => {
            "r15"
        }
    }
}

/// Map x86-64 GPR number 0..15 to its low 8-bit register name (al..r15b).
pub fn xa_reg8_name(r: i64) -> String {
    match r {
        0 => {
            "al"
        }
        1 => {
            "cl"
        }
        2 => {
            "dl"
        }
        3 => {
            "bl"
        }
        4 => {
            "spl"
        }
        5 => {
            "bpl"
        }
        6 => {
            "sil"
        }
        7 => {
            "dil"
        }
        8 => {
            "r8b"
        }
        9 => {
            "r9b"
        }
        10 => {
            "r10b"
        }
        11 => {
            "r11b"
        }
        12 => {
            "r12b"
        }
        13 => {
            "r13b"
        }
        14 => {
            "r14b"
        }
        _ => {
            "r15b"
        }
    }
}

/// Map x86-64 GPR number 0..15 to its 32-bit register name (eax..r15d).
pub fn xa_reg32_name(r: i64) -> String {
    match r {
        0 => {
            "eax"
        }
        1 => {
            "ecx"
        }
        2 => {
            "edx"
        }
        3 => {
            "ebx"
        }
        4 => {
            "esp"
        }
        5 => {
            "ebp"
        }
        6 => {
            "esi"
        }
        7 => {
            "edi"
        }
        8 => {
            "r8d"
        }
        9 => {
            "r9d"
        }
        10 => {
            "r10d"
        }
        11 => {
            "r11d"
        }
        12 => {
            "r12d"
        }
        13 => {
            "r13d"
        }
        14 => {
            "r14d"
        }
        _ => {
            "r15d"
        }
    }
}

/// Map x86-64 GPR number 0..15 to its 16-bit register name (ax..r15w).
pub fn xa_reg16_name(r: i64) -> String {
    match r {
        0 => {
            "ax"
        }
        1 => {
            "cx"
        }
        2 => {
            "dx"
        }
        3 => {
            "bx"
        }
        4 => {
            "sp"
        }
        5 => {
            "bp"
        }
        6 => {
            "si"
        }
        7 => {
            "di"
        }
        8 => {
            "r8w"
        }
        9 => {
            "r9w"
        }
        10 => {
            "r10w"
        }
        11 => {
            "r11w"
        }
        12 => {
            "r12w"
        }
        13 => {
            "r13w"
        }
        14 => {
            "r14w"
        }
        _ => {
            "r15w"
        }
    }
}

/// Format an XMM vector register index as its Intel/GAS name (xmm0..xmm15).
pub fn xa_xmm_name(r: i64) -> String {
    concat("xmm", r.to_string())
}

/// Format a YMM AVX register index as its Intel/GAS name (ymm0..ymm15).
pub fn xa_ymm_name(r: i64) -> String {
    concat("ymm", r.to_string())
}

/// Map a canonical x86-64 condition-code mnemonic (o/no/b/ae/e/ne/be/a/s/ns/l/ge/le/g) to its 4-bit opcode nibble 0..15; fail closed on any other string.
pub fn xa_cc_code(cc: String) -> i64 {
    if (cc.len() == 0) {
        panic!("{}", "xa-cc-code: empty condition code");
    } else {
        match al_at(cc, 0) {
            110 => {
                if (cc == "ne") {
                    5
                } else if (cc == "no") {
                    1
                } else if (cc == "ns") {
                    9
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            101 => {
                if (cc == "e") {
                    4
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            108 => {
                if (cc == "l") {
                    12
                } else if (cc == "le") {
                    14
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            103 => {
                if (cc == "g") {
                    15
                } else if (cc == "ge") {
                    13
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            97 => {
                if (cc == "a") {
                    7
                } else if (cc == "ae") {
                    3
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            98 => {
                if (cc == "b") {
                    2
                } else if (cc == "be") {
                    6
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            111 => {
                if (cc == "o") {
                    0
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            115 => {
                if (cc == "s") {
                    8
                } else {
                    panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
                }
            }
            _ => {
                panic!("{}", concat("xa-cc-code: unknown condition code: ", cc));
            }
        }
    }
}

/// Format the low 8 bits of an integer as a two-character lowercase hex string via table slice.
pub fn xa_hex_byte(b: i64) -> String {
    let u = (b & 255);
    let off = al_wrap((u << 1));
    (&"000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff"[off..al_wrap((off + 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Build a hex string of cnt zero bytes using 8-byte chunks for fast padding.
pub fn xa_hex_zeros_loop(cnt: i64, acc: XaIrStrList) -> String {
    if (cnt <= 0) {
        xa_join_rev(acc)
    } else if (cnt >= 8) {
        xa_hex_zeros_loop(al_wrap((cnt - 8)), cons("0000000000000000", acc))
    } else {
        xa_hex_zeros_loop(al_wrap((cnt - 1)), cons("00", acc))
    }
}

/// Tail-recursively hex-encode bytes of an ASCII/raw string slice into a chunk accumulator.
pub fn xa_hex_str_loop(s: String, idx: i64, lim: i64, acc: XaIrStrList) -> String {
    if (idx >= lim) {
        xa_join_rev(acc)
    } else {
        let cc = al_at(s, idx);
        xa_hex_str_loop(s, al_wrap((idx + 1)), lim, cons(xa_hex_byte(cc), acc))
    }
}

/// Encode a raw byte string into lowercase hex for ELF hex output.
pub fn xa_hex_ascii(s: String) -> String {
    xa_hex_str_loop(s, 0, s.len(), None)
}

/// Pack 1 machine-code byte into a tagged fixnum chunk (byte count 1 in bits 56..63).
pub fn xa_pk1(b0: i64) -> i64 {
    (72057594037927936 | (b0 & 255))
}

/// Pack 2 machine-code bytes little-endian into a single fixnum chunk (length 2 in high byte).
pub fn xa_pk2(b0: i64, b1: i64) -> i64 {
    (144115188075855872 | ((b0 & 255) | al_wrap(((b1 & 255) << 8))))
}

/// Pack 3 machine-code bytes little-endian into a single fixnum chunk (length 3 in high byte).
pub fn xa_pk3(b0: i64, b1: i64, b2: i64) -> i64 {
    (216172782113783808 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | al_wrap(((b2 & 255) << 16)))))
}

/// Pack 4 machine-code bytes little-endian into a single fixnum chunk (length 4 in high byte).
pub fn xa_pk4(b0: i64, b1: i64, b2: i64, b3: i64) -> i64 {
    (288230376151711744 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | al_wrap(((b3 & 255) << 24))))))
}

/// Pack 5 machine-code bytes little-endian into a single fixnum chunk (length 5 in high byte).
pub fn xa_pk5(b0: i64, b1: i64, b2: i64, b3: i64, b4: i64) -> i64 {
    (360287970189639680 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | (al_wrap(((b3 & 255) << 24)) | al_wrap(((b4 & 255) << 32)))))))
}

/// Pack 6 machine-code bytes little-endian into a single fixnum chunk (length 6 in high byte).
pub fn xa_pk6(b0: i64, b1: i64, b2: i64, b3: i64, b4: i64, b5: i64) -> i64 {
    (432345564227567616 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | (al_wrap(((b3 & 255) << 24)) | (al_wrap(((b4 & 255) << 32)) | al_wrap(((b5 & 255) << 40))))))))
}

/// Pack a little-endian 32-bit word into a 4-byte fixnum chunk (length 4 in bits 56..63).
pub fn xa_pk_u32(n: i64) -> i64 {
    (288230376151711744 | (n & 4294967295))
}

/// Pack 1 prefix/opcode byte followed by a little-endian 32-bit word into a 5-byte fixnum chunk.
pub fn xa_pk1_u32(b0: i64, n: i64) -> i64 {
    (360287970189639680 | ((b0 & 255) | al_wrap(((n & 4294967295) << 8))))
}

/// Pack 2 prefix/opcode bytes followed by a little-endian 32-bit word into a 6-byte fixnum chunk.
pub fn xa_pk2_u32(b0: i64, b1: i64, n: i64) -> i64 {
    (432345564227567616 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | al_wrap(((n & 4294967295) << 16)))))
}

/// Pack 3 prefix/opcode/ModRM bytes followed by a little-endian 32-bit word into a 7-byte fixnum chunk.
pub fn xa_pk3_u32(b0: i64, b1: i64, b2: i64, n: i64) -> i64 {
    (504403158265495552 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | al_wrap(((n & 4294967295) << 24))))))
}

/// Emit a 64-bit little-endian integer as two 4-byte packed chunks onto the raw byte stream.
pub fn xa_push_u64_raw(n: Val, acc: Val) -> Val {
    if ((n >= 0) && (n <= 1152921504606846975)) {
        let lo = (n & 4294967295);
        let hi = (n >> 32);
        cons(xa_pk_u32(hi), cons(xa_pk_u32(lo), acc))
    } else {
        let lo = al_mod(n, 4294967296);
        let diff = (n - lo);
        let q = al_div(diff, 4294967296);
        let hi = al_mod(q, 4294967296);
        let a1 = cons(xa_pk_u32(lo), acc);
        cons(xa_pk_u32(hi), a1)
    }
}

/// Emit cnt bytes of NOP alignment padding as few instructions using Intel/AMD/GAS canonical 1..10-byte forms
/// (66 90 for 2B, 0F 1F /0 for 3..10B) pre-packed into fixnum chunks so fall-through paths decode fast.
pub fn xa_push_nops_raw(cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else if (cnt >= 10) {
        xa_push_nops_raw(al_wrap((cnt - 10)), cons(288230376151711744, cons(432346131684339302, acc)))
    } else {
        match cnt {
            9 => {
                cons(288230376151711744, cons(360287972406267750, acc))
            }
            8 => {
                cons(288230376151711744, cons(288230376160370447, acc))
            }
            7 => {
                cons(504403158273892111, acc)
            }
            6 => {
                cons(432345565370453862, acc)
            }
            5 => {
                cons(360287970194104079, acc)
            }
            4 => {
                cons(288230376155913999, acc)
            }
            3 => {
                cons(216172782113791759, acc)
            }
            2 => {
                cons(144115188075892838, acc)
            }
            _ => {
                cons(72057594037928080, acc)
            }
        }
    }
}

/// Test whether an integer fits in unsigned 32-bit range [0, 2^32 - 1] (enables shorter mov r32, imm32).
pub fn xa_u32_fits(n: Val) -> Val {
    ((n >= 0) && (n <= 4294967295))
}

/// Test whether an integer fits in signed 32-bit range [-2^31, 2^31 - 1].
pub fn xa_i32_fits(n: Val) -> Val {
    ((n >= -2147483648) && (n <= 2147483647))
}

/// Assert that a displacement, immediate, or branch offset fits in signed 32-bit range.
pub fn xa_chk_i32(n: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_i32_fits(n))) {
        n
    } else {
        panic!("{}", concat("32-bit immediate/disp/rel out of range: ", ctx));
    }
}

/// Test whether a displacement, immediate, or short-branch offset fits in signed 8-bit [-128, 127].
pub fn xa_i8_fits(n: i64) -> bool {
    ((n >= -128) && (n <= 127))
}

/// Return 1 if register index is extended (r8..r15 / xmm8..xmm15), else 0 for REX/VEX encoding.
pub fn xa_reg_hi(r: i64) -> i64 {
    if (r >= 8) {
        1
    } else {
        0
    }
}

/// Extract the low 3-bit hardware register encoding field (0..7).
pub fn xa_reg_lo(r: i64) -> i64 {
    (r & 7)
}

/// Compose an x86-64 REX prefix byte (0x40 | W<<3 | R<<2 | X<<1 | B).
pub fn xa_rex(w: i64, r: i64, x: i64, b: i64) -> i64 {
    (64 | (al_wrap((w << 3)) | (al_wrap((r << 2)) | (al_wrap((x << 1)) | b))))
}

/// Encodes a 64-bit x86-64 REX.W (`0x48`) prefix byte with `R` and `B` high-register bits and `X=0`.
pub fn xa_rex_w1(rhi: i64, bhi: i64) -> i64 {
    (72 | (al_wrap((rhi << 2)) | bhi))
}

/// Encodes a 64-bit REX.W (`0x48`) prefix byte with only the `B` register-extension bit set.
pub fn xa_rex_b(bhi: i64) -> i64 {
    (72 | bhi)
}

/// Compose an x86-64 ModR/M byte (mod<<6 | reg<<3 | rm).
pub fn xa_modrm(m: i64, reg: i64, rm: i64) -> i64 {
    (al_wrap((m << 6)) | (al_wrap((reg << 3)) | rm))
}

/// O1 streaming peephole emitter: folds push/pop, jmp-to-next-label, redundant movs, and dead imm loads.
/// It has no lookahead, so only flag-preserving shifts by 0 are dropped here (never `add/sub/or/xor r, 0`).
pub fn xa_peep_emit(ins: Val, acc: Val) -> Val {
    let op2 = head(ins);
    if acc.is_none() {
        match op2 {
            1 | 94 => {
                if (head(tail(ins)) == head(tail(tail(ins)))) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            34 | 35 | 36 => {
                if (head(tail(tail(ins))) == 0) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            _ => {
                cons(ins, acc)
            }
        }
    } else {
        let prev = head(acc);
        let op1 = head(prev);
        match op2 {
            0 => {
                if (((op1 == 7) || (op1 == 8)) && (head(tail(prev)) == head(tail(ins)))) {
                    cons(ins, tail(acc))
                } else {
                    cons(ins, acc)
                }
            }
            1 => {
                if (head(tail(ins)) == head(tail(tail(ins)))) {
                    acc
                } else if (op1 == 1) {
                    xa_peep_fold_movmov(prev, ins, acc)
                } else if ((op1 == 4) && (head(tail(prev)) == head(tail(ins)))) {
                    xa_peep_emit(ins, tail(acc))
                } else {
                    cons(ins, acc)
                }
            }
            2 => {
                if ((op1 == 3) &&
                    (head(tail(prev)) == 5) &&
                    (head(tail(tail(ins))) == 5) &&
                    (head(tail(tail(prev))) == head(tail(tail(tail(ins)))))) {
                    xa_peep_fold_pp(head(tail(tail(tail(prev)))), head(tail(ins)), acc)
                } else if ((op1 == 2) &&
                    (head(tail(prev)) == head(tail(ins))) &&
                    (head(tail(tail(prev))) == head(tail(tail(ins)))) &&
                    (head(tail(tail(tail(prev)))) == head(tail(tail(tail(ins))))) &&
                    (!(head(tail(prev)) == head(tail(tail(prev)))))) {
                    acc
                } else {
                    if (head(tail(tail(ins))) == 5) {
                        let fw = xa_peep_fwd_storeload2(ins, acc);
                        if fw.is_none() {
                            cons(ins, acc)
                        } else {
                            fw
                        }
                    } else {
                        cons(ins, acc)
                    }
                }
            }
            4 => {
                if (((op1 == 4) || (op1 == 1)) && (head(tail(prev)) == head(tail(ins)))) {
                    xa_peep_emit(ins, tail(acc))
                } else {
                    cons(ins, acc)
                }
            }
            34 | 35 | 36 => {
                if (head(tail(tail(ins))) == 0) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            19 => {
                if (op1 == 18) {
                    xa_peep_fold_pp(head(tail(prev)), head(tail(ins)), tail(acc))
                } else {
                    cons(ins, acc)
                }
            }
            79 => {
                if ((op1 == 79) &&
                    (head(tail(prev)) == head(tail(ins))) &&
                    (head(tail(tail(prev))) == head(tail(tail(ins))))) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            80 => {
                if (((op1 == 79) &&
                        (head(tail(prev)) == head(tail(tail(ins)))) &&
                        (head(tail(tail(prev))) == head(tail(ins)))) ||
                    ((op1 == 80) &&
                        (head(tail(prev)) == head(tail(ins))) &&
                        (head(tail(tail(prev))) == head(tail(tail(ins)))))) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            94 => {
                if (head(tail(ins)) == head(tail(tail(ins)))) {
                    acc
                } else if ((op1 == 94) &&
                    (((head(tail(prev)) == head(tail(tail(ins)))) && (head(tail(tail(prev))) == head(tail(ins)))) ||
                        ((head(tail(prev)) == head(tail(ins))) && (head(tail(tail(prev))) == head(tail(tail(ins))))))) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            _ => {
                cons(ins, acc)
            }
        }
    }
}

/// O1 peephole rule canceling back-to-back inverse or overwritten mov-rr pairs.
pub fn xa_peep_fold_movmov(prev: Val, ins: Val, acc: Val) -> Val {
    let p1 = head(tail(prev));
    let p2 = head(tail(tail(prev)));
    let i1 = head(tail(ins));
    let i2 = head(tail(tail(ins)));
    if ((p1 == i2) && (p2 == i1)) {
        acc
    } else if (p1 == i1) {
        if (p2 == i2) {
            acc
        } else if (!(i2 == i1)) {
            xa_peep_emit(ins, tail(acc))
        } else {
            cons(ins, acc)
        }
    } else {
        cons(ins, acc)
    }
}

/// Fold push src; pop dst into nothing (same reg) or mov-rr dst, src during O1 peephole.
pub fn xa_peep_fold_pp(src: Val, dst: Val, acc: Val) -> Val {
    if (src == dst) {
        acc
    } else {
        xa_peep_emit(vec![1, dst, src], acc)
    }
}

/// Detect flag-preserving no-op IR instructions (self-moves, shifts by 0) to drop anywhere. `add/sub/or/xor r, 0`
/// are NOT listed: they rewrite ZF/SF/PF/CF/OF, so they may only be elided when the next real instruction kills EFLAGS.
pub fn xa_peep_nop_p(ins: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 94 => {
            (nth(1, ins) == nth(2, ins))
        }
        34 | 35 | 36 => {
            (nth(2, ins) == 0)
        }
        _ => {
            None
        }
    }
}

/// Tail-recursively drive the O1 peephole pass over an IR stream; returns `'xa-need-norm` if symbolic opcodes appear.
pub fn xa_peep_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let i1 = head(xs);
        let r1 = tail(xs);
        let op = head(i1);
        match op {
            0 | 1 | 2 | 4 | 19 | 79 | 80 | 94 => {
                xa_peep_loop(r1, xa_peep_emit(i1, acc))
            }
            34 | 35 | 36 => {
                if (nth(2, i1) == 0) {
                    xa_peep_loop(r1, acc)
                } else {
                    xa_peep_loop(r1, cons(i1, acc))
                }
            }
            11 | 12 | 32 | 33 => {
                if ((nth(2, i1) == 0) && al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(r1))))) {
                    xa_peep_loop(r1, acc)
                } else {
                    xa_peep_loop(r1, cons(i1, acc))
                }
            }
            _ => {
                if numberp(op) {
                    xa_peep_loop(r1, cons(i1, acc))
                } else {
                    sym("xa-need-norm")
                }
            }
        }
    }
}

/// Run the O1 peephole optimizer over an instruction list, normalizing symbolic opcodes lazily on demand (`-g`
/// statement labels are kept out of its way by `xa-dws-peep`).
pub fn xa_peephole(insts: Val) -> Val {
    if al_truthy(&(xa_dws_ir_marked_p(insts))) {
        xa_dws_peep(insts, None)
    } else {
        let res = xa_peep_loop(insts, None);
        if al_eq(res, sym("xa-need-norm")) {
            xa_peep_loop(xa_norm_insts_loop(insts, None), None)
        } else {
            res
        }
    }
}

/// Test whether an instruction is a direct jmp or jcc targeting a specific label.
pub fn xa_o2_branch_to_p(ins: Val, lbl: Val) -> Val {
    let op = head(ins);
    if ((op == 7) || (op == 8)) {
        (nth(1, ins) == lbl)
    } else if ((op == 5) || (op == 6)) {
        (nth(2, ins) == lbl)
    } else {
        None
    }
}

/// Test whether an instruction unconditionally overwrites a register without reading it first.
pub fn xa_o2_overwrites_reg_p(ins: Val, reg: Val) -> Val {
    let op = head(ins);
    match op {
        4 | 16 => {
            (nth(1, ins) == reg)
        }
        1 | 2 | 14 => {
            ((nth(1, ins) == reg) && (!(nth(2, ins) == reg)))
        }
        _ => {
            None
        }
    }
}

/// Advance past consecutive numeric label definitions to inspect the first real instruction at that address.
pub fn xa_o2_skip_labels(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(head(head(xs)), 0) {
        xa_o2_skip_labels(tail(xs))
    } else {
        xs
    }
}

/// Promote a small jump-threading alist to a hash map when more than 8 labels are recorded.
pub fn xa_o2_fwd_alist_to_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let e = head(xs);
        xa_o2_fwd_alist_to_map(tail(xs), map_put(m, head(e), tail(e)))
    }
}

/// Insert a label -> forward-target entry into the O2 jump-threading table (alist for <=8 entries, hash map above).
pub fn xa_o2_fwd_put(lbl: Val, val: Val, tbl: Val, cnt: Val) -> Val {
    if (cnt < 8) {
        cons(cons(lbl, val), tbl)
    } else if (cnt == 8) {
        map_put(xa_o2_fwd_alist_to_map(reverse(tbl), HashMap::new()), lbl, val)
    } else {
        map_put(tbl, lbl, val)
    }
}

/// Build the O2 jump-threading table mapping labels that land directly on jmp or ret to their targets;
/// returns `'xa-need-norm` if any symbolic (non-numeric) opcode is encountered.
pub fn xa_o2_build_fwd_loop(xs: Val, tbl: Val, cnt: Val) -> Val {
    if xs.is_none() {
        tbl
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, 0) {
            let nxt = xa_o2_skip_labels(tail(xs));
            if nxt.is_none() {
                xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
            } else {
                let lbl = nth(1, ins);
                let ni = head(nxt);
                let nop = head(ni);
                if (!numberp(nop)) {
                    sym("xa-need-norm")
                } else if ((nop == 7) || (nop == 8)) {
                    let dst = nth(1, ni);
                    if (!(lbl == dst)) {
                        xa_o2_build_fwd_loop(tail(xs), xa_o2_fwd_put(lbl, cons(1, dst), tbl, cnt), al_wrap((cnt + 1)))
                    } else {
                        xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
                    }
                } else if (nop == 21) {
                    xa_o2_build_fwd_loop(tail(xs), xa_o2_fwd_put(lbl, cons(2, true), tbl, cnt), al_wrap((cnt + 1)))
                } else {
                    xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
                }
            }
        } else if numberp(op) {
            xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
        } else {
            sym("xa-need-norm")
        }
    }
}

/// Chase up to hops entries in the O2 jump-threading table, collapsing jump chains and jmp-to-ret.
pub fn xa_o2_resolve_lbl(lbl: Val, ftbl: Val, hops: Val, isjmp: Val) -> Val {
    if (hops <= 0) {
        cons(1, lbl)
    } else {
        let ent = xa_lbl_get_val(lbl, ftbl);
        if ent.is_none() {
            cons(1, lbl)
        } else if (head(ent) == 2) {
            if al_truthy(&(isjmp)) {
                cons(2, true)
            } else {
                cons(1, lbl)
            }
        } else {
            let dst = tail(ent);
            if (dst == lbl) {
                cons(1, lbl)
            } else {
                xa_o2_resolve_lbl(dst, ftbl, al_wrap((hops - 1)), isjmp)
            }
        }
    }
}

/// Rewrite jmp/jcc targets through the O2 jump-threading table (converting jmp-to-ret into ret).
pub fn xa_o2_thread_inst(ins: Val, ftbl: Val) -> Val {
    if ftbl.is_none() {
        ins
    } else {
        let op = head(ins);
        if ((op == 7) || (op == 8)) {
            let lbl = nth(1, ins);
            let res = xa_o2_resolve_lbl(lbl, ftbl, 4, true);
            if (head(res) == 2) {
                vec![21]
            } else if (!(tail(res) == lbl)) {
                vec![7, tail(res)]
            } else {
                ins
            }
        } else if ((op == 5) || (op == 6)) {
            let lbl = nth(2, ins);
            let res = xa_o2_resolve_lbl(lbl, ftbl, 4, None);
            if (!(tail(res) == lbl)) {
                vec![5, nth(1, ins), tail(res)]
            } else {
                ins
            }
        } else {
            ins
        }
    }
}

/// Register-only instruction (no store, call, branch, label or implicit register) that a stack-slot reload may be
/// forwarded across: returns its destination register, -1 if it writes only flags, or nil if it is not such an op.
pub fn xa_peep_fwd_dst(x: Val) -> Val {
    match head(x) {
        1 | 2 | 4 | 14 | 15 | 16 | 11 | 12 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 77 | 61 | 62 | 38 | 40 | 42 | 44 | 187 | 163 | 245 | 246 | 247 | 261 | 266 => {
            nth(1, x)
        }
        10 | 13 | 22 | 28 | 263 => {
            -1
        }
        _ => {
            None
        }
    }
}

/// Walk back over at most `k` already-emitted instructions looking for a store `mov [rbp+off], S` or prior load
/// `mov R, [rbp+off]` that a reload of [rbp+off] can be forwarded from; `wmask` accumulates registers written on the
/// way. Only register-only ops, conditional branches (fall-through path), and 8-byte stores (`mov-mr`/`mov-mi64`) to
/// OTHER, non-overlapping rbp slots may intervene; anything writing rbp is a blocker. Returns source reg, or nil.
pub fn xa_peep_fwd_find(xs: Val, off: Val, k: Val, wmask: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        None
    } else {
        let x = head(xs);
        let op = head(x);
        if (op == 3) {
            if (!(nth(1, x) == 5)) {
                None
            } else if (nth(2, x) == off) {
                let sr = nth(3, x);
                if ((sr == 5) || (sr == 4) || (!((wmask & al_wrap((1 << (sr & 63)))) == 0))) {
                    None
                } else {
                    sr
                }
            } else if ((al_wrap((nth(2, x) - off)) >= 8) || (al_wrap((off - nth(2, x))) >= 8)) {
                xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
            } else {
                None
            }
        } else if (op == 142) {
            if ((nth(1, x) == 5) && ((al_wrap((nth(2, x) - off)) >= 8) || (al_wrap((off - nth(2, x))) >= 8))) {
                xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
            } else {
                None
            }
        } else if (op == 2) {
            let xd = nth(1, x);
            if (xd == 5) {
                None
            } else if ((nth(2, x) == 5) &&
                (nth(3, x) == off) &&
                (!(xd == 4)) &&
                ((wmask & al_wrap((1 << (xd & 63)))) == 0)) {
                xd
            } else {
                xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), (wmask | al_wrap((1 << (xd & 63)))))
            }
        } else if ((op == 5) || (op == 6)) {
            xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
        } else {
            let xd = xa_peep_fwd_dst(x);
            if xd.is_none() {
                None
            } else if (xd == -1) {
                xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
            } else if (xd == 5) {
                None
            } else {
                xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), (wmask | al_wrap((1 << (xd & 63)))))
            }
        }
    }
}

/// Store/load-to-load forwarding: `mov [rbp+off], S` or `mov S, [rbp+off]` followed by `mov D, [rbp+off]` becomes
/// `mov D, S` (or drops the reload when D = S) when intervening instructions leave S and the slot intact (no GC).
/// Returns the new accumulator, or nil when the pattern does not apply.
pub fn xa_peep_fwd_storeload2(ins: Val, acc: Val) -> Val {
    if (acc.is_none() || (!(head(tail(tail(ins))) == 5))) {
        None
    } else {
        let sr = xa_peep_fwd_find(acc, head(tail(tail(tail(ins)))), 8, 0);
        if sr.is_none() {
            None
        } else if (sr == head(tail(ins))) {
            acc
        } else {
            cons(vec![1, head(tail(ins)), sr], acc)
        }
    }
}

/// O2 peephole rule folding dead lea overwrites and combining lea + mov-rm/lea displacements within i32.
pub fn xa_peep_o2_fold_lea(prev: Val, ins: Val, op2: Val, acc: Val, rem: Val) -> Val {
    if (nth(1, prev) == nth(1, ins)) {
        if (op2 == 4) {
            xa_peep_o2_emit(ins, tail(acc), rem)
        } else if ((op2 == 1) && (!(nth(2, ins) == nth(1, ins)))) {
            xa_peep_o2_emit(ins, tail(acc), rem)
        } else if (((op2 == 2) || (op2 == 14)) && (nth(1, prev) == nth(2, ins))) {
            let sum_2 = (nth(3, prev) + nth(3, ins));
            if al_truthy(&(xa_i32_fits(sum_2))) {
                xa_peep_o2_emit(vec![op2, nth(1, ins), nth(2, prev), sum_2], tail(acc), rem)
            } else {
                cons(ins, acc)
            }
        } else {
            cons(ins, acc)
        }
    } else {
        cons(ins, acc)
    }
}

/// Test whether an instruction writes a register or imposes a barrier to cross-instruction peephole copy tracking.
pub fn xa_peep_op_modifies_reg_p(ins: Val, reg: Val) -> Val {
    let op = head(ins);
    match op {
        3 | 10 | 13 | 17 | 22 | 28 | 263 | 39 | 41 | 43 | 45 | 188 | 190 | 248 | 71 | 75 | 136 | 142 | 144 | 150 | 79 | 81 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 94 | 95 | 96 | 97 | 98 | 99 | 100 | 101 | 102 | 105 | 106 | 107 | 108 | 109 | 110 | 111 | 112 | 113 | 114 | 115 | 116 | 117 | 118 | 119 | 121 | 122 | 123 | 124 | 125 | 126 | 127 | 128 | 129 | 130 | 131 | 133 | 134 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 171 | 172 | 173 | 174 | 175 | 176 | 178 | 179 | 180 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 196 | 197 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 210 | 211 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 259 | 262 | 264 | 265 | 268 | 269 | 270 => {
            None
        }
        1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 187 | 245 | 246 | 247 | 56 | 57 | 58 | 61 | 62 | 67 | 69 | 70 | 77 | 78 | 189 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 183 | 138 | 207 | 139 | 141 | 143 | 148 | 163 | 177 | 260 | 261 | 266 | 271 | 272 => {
            (nth(1, ins) == reg)
        }
        76 | 140 | 145 => {
            (nth(2, ins) == reg)
        }
        _ => {
            true
        }
    }
}

/// Test whether a single lookahead instruction is guaranteed to clobber EFLAGS without reading them.
pub fn xa_peep_eflags_safe_next_p(ins: Val) -> Val {
    if pairp(ins).is_none() {
        None
    } else {
        match head(ins) {
            9 | 10 | 11 | 12 | 13 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 31 | 32 | 33 | 59 | 163 | 266 => {
                true
            }
            _ => {
                None
            }
        }
    }
}

/// Test whether EFLAGS is provably dead across at most `depth` straight-line non-flag-reading instructions before
/// reaching an instruction that unconditionally kills EFLAGS without reading them.
pub fn xa_peep_eflags_dead_p(xs: Val, depth: Val) -> Val {
    if (xs.is_none() || (depth <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_truthy(&(xa_peep_nop_p(ins))) {
            xa_peep_eflags_dead_p(tail(xs), depth)
        } else if ((op == 50) || (op == 51) || (op == 191) || (op == 267)) {
            xa_peep_eflags_dead_p(tail(xs), depth)
        } else if al_truthy(&(xa_peep_eflags_safe_next_p(ins))) {
            true
        } else {
            match op {
                1 | 2 | 3 | 4 | 14 | 15 | 16 | 17 | 18 | 19 | 34 | 35 | 36 | 38 | 39 | 40 | 41 | 42 | 43 | 44 | 187 | 45 | 188 | 196 | 197 | 210 | 211 | 245 | 246 | 247 | 248 | 56 | 70 | 71 | 135 | 136 | 142 | 150 | 261 => {
                    xa_peep_eflags_dead_p(tail(xs), al_wrap((depth - 1)))
                }
                _ => {
                    None
                }
            }
        }
    }
}

/// Scan lookahead instruction stream skipping nops and align directives to find the next real instruction.
pub fn xa_peep_next_real_ins(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_peep_nop_p(head(xs)))) {
        xa_peep_next_real_ins(tail(xs))
    } else if al_truthy(&({
        let op = head(head(xs));
        (al_eq(op, 50) || (al_eq(op, 51) || (al_eq(op, 191) || al_eq(op, 267))))
    })) {
        xa_peep_next_real_ins(tail(xs))
    } else {
        head(xs)
    }
}

/// Drop a dead pure register producer `prev2` sitting immediately behind a non-reading `mov-mr`/`mov-mi64` store
/// `prev` when `ins` unconditionally overwrites `prev2`'s destination register without reading it.
pub fn xa_peep_o2_dead_before_store(prev: Val, ins: Val, acc: Val, rem: Val) -> Val {
    if tail(acc).is_none() {
        None
    } else {
        let prev2 = head(tail(acc));
        let op2a = head(prev2);
        if ((op2a == 1) || (op2a == 4) || (op2a == 14) || ((op2a == 2) && (head(tail(tail(prev2))) == 5))) {
            let ra = head(tail(prev2));
            let op1 = head(prev);
            if (al_truthy(&(xa_o2_overwrites_reg_p(ins, ra))) &&
                (!(head(tail(prev)) == ra)) &&
                ((op1 == 142) || (!(head(tail(tail(tail(prev)))) == ra)))) {
                xa_peep_o2_emit(ins, cons(prev, tail(tail(acc))), rem)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Process mov-rr against immediate previous instruction in O2 peephole pass.
// local
fn xa_peep_o2_emit_mov(prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    if (op1 == 1) {
        xa_peep_o2_fold_movmov(prev, ins, acc, rem)
    } else if (op1 == 14) {
        xa_peep_o2_fold_lea(prev, ins, 1, acc, rem)
    } else if ((op1 == 4) &&
        (head(tail(prev)) == head(tail(ins))) &&
        (!(head(tail(tail(ins))) == head(tail(ins))))) {
        xa_peep_o2_emit(ins, tail(acc), rem)
    } else if ((op1 == 2) &&
        (head(tail(tail(prev))) == 5) &&
        (head(tail(prev)) == head(tail(ins))) &&
        (!(head(tail(tail(ins))) == head(tail(ins))))) {
        xa_peep_o2_emit(ins, tail(acc), rem)
    } else if ((op1 == 3) || (op1 == 142)) {
        let ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
        if ds.is_none() {
            cons(ins, acc)
        } else {
            ds
        }
    } else {
        cons(ins, acc)
    }
}

/// Fold `mov r, 0` into the shorter zero-latency `xor r64, r64` (`27`) when EFLAGS is provably dead and
/// the next instruction does not immediately overwrite or copy-fold `r`.
pub fn xa_peep_o2_zero_ri(ins: Val, acc: Val, rem: Val) -> Val {
    if ((head(tail(tail(ins))) == 0) &&
        (!(pairp(rem) &&
            (al_truthy(&(xa_o2_overwrites_reg_p(head(rem), head(tail(ins))))) ||
                ((head(head(rem)) == 1) && (nth(2, head(rem)) == head(tail(ins))))))) &&
        al_truthy(&(xa_peep_eflags_dead_p(rem, 3)))) {
        cons(vec![27, head(tail(ins)), head(tail(ins))], acc)
    } else {
        cons(ins, acc)
    }
}

/// Handles a mov-rr step against the previous instruction, dropping swaps and redundant moves.
// local
fn xa_peep_o2_emit_op1(prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    if (head(tail(ins)) == head(tail(tail(ins)))) {
        acc
    } else if ((!tail(acc).is_none()) && (head(head(tail(acc))) == 1)) {
        let prev2 = head(tail(acc));
        let ra = head(tail(prev2));
        let rb = head(tail(tail(prev2)));
        let i1 = head(tail(ins));
        let i2 = head(tail(tail(ins)));
        if ((((i1 == rb) && (i2 == ra)) || ((i1 == ra) && (i2 == rb))) &&
            (xa_peep_op_modifies_reg_p(prev, ra)).is_none() &&
            (xa_peep_op_modifies_reg_p(prev, rb)).is_none()) {
            acc
        } else {
            xa_peep_o2_emit_mov(prev, op1, ins, acc, rem)
        }
    } else {
        xa_peep_o2_emit_mov(prev, op1, ins, acc, rem)
    }
}

/// Handles a mov-mi step, folding it into a preceding mov, lea, store or load when safe.
// local
fn xa_peep_o2_emit_op2(prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    if (op1 == 1) {
        if ((head(tail(prev)) == head(tail(ins))) && (head(tail(prev)) == head(tail(tail(ins))))) {
            xa_peep_o2_emit(vec![2, head(tail(ins)), head(tail(tail(prev))), head(tail(tail(tail(ins))))], tail(acc), rem)
        } else {
            xa_peep_o2_emit_copy3(prev, ins, acc, rem)
        }
    } else if (op1 == 14) {
        xa_peep_o2_fold_lea(prev, ins, 2, acc, rem)
    } else if ((op1 == 3) &&
        (head(tail(prev)) == 5) &&
        (head(tail(tail(ins))) == 5) &&
        (head(tail(tail(prev))) == head(tail(tail(tail(ins)))))) {
        xa_peep_o2_fold_pp(head(tail(tail(tail(prev)))), head(tail(ins)), acc, rem)
    } else if ((op1 == 2) &&
        (head(tail(tail(ins))) == 5) &&
        (head(tail(prev)) == head(tail(ins))) &&
        (head(tail(tail(prev))) == head(tail(tail(ins)))) &&
        (head(tail(tail(tail(prev)))) == head(tail(tail(tail(ins))))) &&
        (!(head(tail(prev)) == head(tail(tail(prev)))))) {
        acc
    } else {
        let ds = if ((op1 == 3) || (op1 == 142)) {
            xa_peep_o2_dead_before_store(prev, ins, acc, rem)
        } else {
            None
        };
        if (!ds.is_none()) {
            ds
        } else if (head(tail(tail(ins))) == 5) {
            let fw = xa_peep_fwd_storeload2(ins, acc);
            if fw.is_none() {
                cons(ins, acc)
            } else {
                fw
            }
        } else {
            cons(ins, acc)
        }
    }
}

/// Handles a store step, folding it against a preceding mov, load or store.
// local
fn xa_peep_o2_emit_op3(prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    if ((op1 == 1) &&
        (head(tail(tail(tail(ins)))) == head(tail(prev))) &&
        (!(head(tail(prev)) == head(tail(tail(prev)))))) {
        cons(vec![3, head(tail(ins)), head(tail(tail(ins))), head(tail(tail(prev)))], acc)
    } else if ((op1 == 2) &&
        (head(tail(tail(prev))) == 5) &&
        (head(tail(ins)) == 5) &&
        (head(tail(prev)) == head(tail(tail(tail(ins))))) &&
        (head(tail(tail(tail(prev)))) == head(tail(tail(ins)))) &&
        (!(head(tail(prev)) == 5))) {
        acc
    } else if ((op1 == 3) &&
        (head(tail(prev)) == 5) &&
        (head(tail(ins)) == 5) &&
        (head(tail(tail(prev))) == head(tail(tail(ins))))) {
        xa_peep_o2_emit(ins, tail(acc), rem)
    } else {
        cons(ins, acc)
    }
}

/// Handles a mov-ri step, folding it into a preceding lea, mov or store when safe.
// local
fn xa_peep_o2_emit_op4(prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    if (op1 == 14) {
        xa_peep_o2_fold_lea(prev, ins, 4, acc, rem)
    } else if ((op1 == 4) && (head(tail(prev)) == head(tail(ins)))) {
        xa_peep_o2_emit(ins, tail(acc), rem)
    } else if (op1 == 1) {
        if (head(tail(prev)) == head(tail(ins))) {
            xa_peep_o2_emit(ins, tail(acc), rem)
        } else {
            xa_peep_o2_emit_copy3(prev, ins, acc, rem)
        }
    } else if ((op1 == 2) && (head(tail(tail(prev))) == 5) && (head(tail(prev)) == head(tail(ins)))) {
        xa_peep_o2_emit(ins, tail(acc), rem)
    } else if ((op1 == 3) || (op1 == 142)) {
        let ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
        if (!ds.is_none()) {
            ds
        } else {
            xa_peep_o2_zero_ri(ins, acc, rem)
        }
    } else {
        xa_peep_o2_zero_ri(ins, acc, rem)
    }
}

/// Folds consecutive add/sub immediate steps with a zero or fitting sum.
// local
fn xa_peep_o2_emit_alu_ri(op2: Val, prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    match op2 {
        11 => {
            if ((head(tail(tail(ins))) == 0) &&
                al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
                acc
            } else if ((op1 == 11) &&
                (head(tail(prev)) == head(tail(ins))) &&
                al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
                let sum_2 = (head(tail(tail(prev))) + head(tail(tail(ins))));
                if (sum_2 == 0) {
                    tail(acc)
                } else if al_truthy(&(xa_i32_fits(sum_2))) {
                    xa_peep_o2_emit(vec![11, head(tail(ins)), sum_2], tail(acc), rem)
                } else {
                    cons(ins, acc)
                }
            } else {
                cons(ins, acc)
            }
        }
        12 => {
            if ((head(tail(tail(ins))) == 0) &&
                al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
                acc
            } else if ((op1 == 12) &&
                (head(tail(prev)) == head(tail(ins))) &&
                al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
                let sum_2 = (head(tail(tail(prev))) + head(tail(tail(ins))));
                if (sum_2 == 0) {
                    tail(acc)
                } else if al_truthy(&(xa_i32_fits(sum_2))) {
                    xa_peep_o2_emit(vec![12, head(tail(ins)), sum_2], tail(acc), rem)
                } else {
                    cons(ins, acc)
                }
            } else {
                cons(ins, acc)
            }
        }
        _ => None,
    }
}

/// Folds consecutive shift steps whose combined count stays below 64.
// local
fn xa_peep_o2_emit_shift(op2: Val, prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    match op2 {
        34 => {
            if (head(tail(tail(ins))) == 0) {
                acc
            } else if ((op1 == 34) &&
                (head(tail(prev)) == head(tail(ins))) &&
                al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
                let k1 = head(tail(tail(prev)));
                let k2 = head(tail(tail(ins)));
                let sum_2 = (k1 + k2);
                if ((k1 > 0) && (k1 < 64) && (k2 > 0) && (k2 < 64) && (sum_2 < 64)) {
                    xa_peep_o2_emit(vec![34, head(tail(ins)), sum_2], tail(acc), rem)
                } else {
                    cons(ins, acc)
                }
            } else {
                cons(ins, acc)
            }
        }
        36 => {
            if (head(tail(tail(ins))) == 0) {
                acc
            } else if ((op1 == 36) &&
                (head(tail(prev)) == head(tail(ins))) &&
                al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
                let k1 = head(tail(tail(prev)));
                let k2 = head(tail(tail(ins)));
                let sum_2 = (k1 + k2);
                if ((k1 > 0) && (k1 < 64) && (k2 > 0) && (k2 < 64) && (sum_2 < 64)) {
                    xa_peep_o2_emit(vec![36, head(tail(ins)), sum_2], tail(acc), rem)
                } else {
                    cons(ins, acc)
                }
            } else {
                cons(ins, acc)
            }
        }
        _ => None,
    }
}

/// Handles the remaining SIMD and exchange steps that only fold against an identical predecessor.
// local
fn xa_peep_o2_emit_misc(op2: Val, prev: Val, op1: Val, ins: Val, acc: Val, rem: Val) -> Val {
    match op2 {
        79 => {
            if ((op1 == 79) &&
                (head(tail(prev)) == head(tail(ins))) &&
                (head(tail(tail(prev))) == head(tail(tail(ins))))) {
                acc
            } else {
                cons(ins, acc)
            }
        }
        80 => {
            if (((op1 == 79) &&
                    (head(tail(prev)) == head(tail(tail(ins)))) &&
                    (head(tail(tail(prev))) == head(tail(ins)))) ||
                ((op1 == 80) &&
                    (head(tail(prev)) == head(tail(ins))) &&
                    (head(tail(tail(prev))) == head(tail(tail(ins)))))) {
                acc
            } else {
                cons(ins, acc)
            }
        }
        94 => {
            if ((op1 == 94) &&
                (((head(tail(prev)) == head(tail(tail(ins)))) && (head(tail(tail(prev))) == head(tail(ins)))) ||
                    ((head(tail(prev)) == head(tail(ins))) && (head(tail(tail(prev))) == head(tail(tail(ins))))))) {
                acc
            } else {
                cons(ins, acc)
            }
        }
        _ => {
            cons(ins, acc)
        }
    }
}

/// Primary O2 streaming peephole emitter adding label branch-fallthrough elimination, base forwarding, and lea folding.
/// EFLAGS-visible rewrites (zero-imm ALU elision, add/sub/shl/sar folds) lazily inspect `rem` for a flag-killing next instruction.
pub fn xa_peep_o2_emit(ins: Val, acc: Val, rem: Val) -> Val {
    let op2 = head(ins);
    if acc.is_none() {
        if (op2 == 4) {
            xa_peep_o2_zero_ri(ins, acc, rem)
        } else if (((op2 == 11) || (op2 == 12) || (op2 == 32) || (op2 == 33)) &&
            (head(tail(tail(ins))) == 0) &&
            al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
            acc
        } else {
            cons(ins, acc)
        }
    } else {
        let prev = head(acc);
        let op1 = head(prev);
        match op2 {
            0 => {
                xa_peep_o2_emit_lbl(ins, acc, rem)
            }
            1 => {
                xa_peep_o2_emit_op1(prev, op1, ins, acc, rem)
            }
            2 => {
                xa_peep_o2_emit_op2(prev, op1, ins, acc, rem)
            }
            3 => {
                xa_peep_o2_emit_op3(prev, op1, ins, acc, rem)
            }
            4 => {
                xa_peep_o2_emit_op4(prev, op1, ins, acc, rem)
            }
            11 | 12 => {
                xa_peep_o2_emit_alu_ri(op2, prev, op1, ins, acc, rem)
            }
            14 => {
                if (op1 == 1) {
                    if ((head(tail(prev)) == head(tail(ins))) && (head(tail(prev)) == head(tail(tail(ins))))) {
                        xa_peep_o2_emit(vec![14, head(tail(ins)), head(tail(tail(prev))), head(tail(tail(tail(ins))))], tail(acc), rem)
                    } else {
                        xa_peep_o2_emit_copy3(prev, ins, acc, rem)
                    }
                } else if (op1 == 14) {
                    xa_peep_o2_fold_lea(prev, ins, 14, acc, rem)
                } else if ((op1 == 3) || (op1 == 142)) {
                    let ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
                    if ds.is_none() {
                        cons(ins, acc)
                    } else {
                        ds
                    }
                } else {
                    cons(ins, acc)
                }
            }
            16 => {
                if (op1 == 1) {
                    xa_peep_o2_emit_copy3(prev, ins, acc, rem)
                } else if ((op1 == 3) || (op1 == 142)) {
                    let ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
                    if ds.is_none() {
                        cons(ins, acc)
                    } else {
                        ds
                    }
                } else {
                    cons(ins, acc)
                }
            }
            19 => {
                if (op1 == 18) {
                    xa_peep_o2_fold_pp(head(tail(prev)), head(tail(ins)), tail(acc), rem)
                } else {
                    cons(ins, acc)
                }
            }
            31 => {
                if ((op1 == 31) && (head(tail(prev)) == head(tail(ins)))) {
                    let k = (head(tail(tail(prev))) & head(tail(tail(ins))));
                    xa_peep_o2_emit(vec![31, head(tail(ins)), k], tail(acc), rem)
                } else {
                    cons(ins, acc)
                }
            }
            34 | 36 => {
                xa_peep_o2_emit_shift(op2, prev, op1, ins, acc, rem)
            }
            35 => {
                if (head(tail(tail(ins))) == 0) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            32 | 33 => {
                if ((head(tail(tail(ins))) == 0) &&
                    al_truthy(&(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem))))) {
                    acc
                } else {
                    cons(ins, acc)
                }
            }
            _ => {
                xa_peep_o2_emit_misc(op2, prev, op1, ins, acc, rem)
            }
        }
    }
}

/// Drop redundant jumps/conditional branches immediately preceding their target label (even across align16).
pub fn xa_peep_o2_emit_lbl(ins: Val, acc: Val, rem: Val) -> Val {
    let lbl = nth(1, ins);
    let prev = head(acc);
    if al_truthy(&(xa_o2_branch_to_p(prev, lbl))) {
        xa_peep_o2_emit(ins, tail(acc), rem)
    } else if (((head(prev) == 51) || (head(prev) == 191) || (head(prev) == 267)) &&
        (!tail(acc).is_none()) &&
        al_truthy(&(xa_o2_branch_to_p(head(tail(acc)), lbl)))) {
        xa_peep_o2_emit(ins, cons(prev, tail(tail(acc))), rem)
    } else {
        cons(ins, acc)
    }
}

/// Identify single-destination producer ops (mov/lea/mov-rrip) eligible for O2 3-instruction copy retargeting.
pub fn xa_peep_o2_copy3_src_p(op: Val) -> Val {
    ((op == 1) || ((op == 2) || ((op == 14) || ((op == 4) || (op == 16)))))
}

/// Retarget a producer instruction directly to the final destination register in O2 copy3 folding.
pub fn xa_peep_o2_copy3_rewrite(prev2: Val, rc: Val) -> Val {
    let op2a = head(prev2);
    if ((op2a == 2) || (op2a == 14)) {
        vec![op2a, rc, nth(2, prev2), nth(3, prev2)]
    } else {
        vec![op2a, rc, nth(2, prev2)]
    }
}

/// Identify register-immediate ALU/shift opcodes eligible for O2 `mov rA,rB; op rA,imm; mov rB,rA; kill rA` folding.
pub fn xa_peep_o2_alu_ri_p(op: Val) -> Val {
    (
        (op == 11) ||
        (
            (op == 12) ||
            ((op == 31) || ((op == 32) || ((op == 33) || ((op == 34) || ((op == 35) || (op == 36))))))
        )
    )
}

/// O2 3/4-instruction window collapsing `prod rB; mov rC, rB; kill rB` into `prod rC`, and collapsing
/// `mov rA, rB; alu-ri rA, imm; mov rB, rA; kill rA` directly into `alu-ri rB, imm` (exact same EFLAGS).
pub fn xa_peep_o2_emit_copy3(prev: Val, ins: Val, acc: Val, rem: Val) -> Val {
    if ((!tail(acc).is_none()) && (head(prev) == 1)) {
        let prev2 = head(tail(acc));
        let op2a = head(prev2);
        if (al_truthy(&(xa_peep_o2_copy3_src_p(op2a))) &&
            (head(tail(tail(prev))) == head(tail(prev2))) &&
            (!(head(tail(prev)) == head(tail(tail(prev))))) &&
            al_truthy(&(xa_o2_overwrites_reg_p(ins, head(tail(prev2)))))) {
            let rc = head(tail(prev));
            if ((op2a == 1) && (rc == head(tail(tail(prev2))))) {
                xa_peep_o2_emit(ins, tail(tail(acc)), rem)
            } else {
                xa_peep_o2_emit(ins, cons(xa_peep_o2_copy3_rewrite(prev2, rc), tail(tail(acc))), rem)
            }
        } else if (al_truthy(&(xa_peep_o2_alu_ri_p(op2a))) &&
            (head(tail(tail(prev))) == head(tail(prev2))) &&
            (!(head(tail(prev)) == head(tail(tail(prev))))) &&
            (!tail(tail(acc)).is_none()) &&
            al_truthy(&(xa_o2_overwrites_reg_p(ins, head(tail(prev2)))))) {
            let prev3 = head(tail(tail(acc)));
            if ((head(prev3) == 1) &&
                (nth(1, prev3) == head(tail(prev2))) &&
                (nth(2, prev3) == head(tail(prev)))) {
                xa_peep_o2_emit(ins, cons(vec![op2a, head(tail(prev)), head(tail(tail(prev2)))], tail(tail(tail(acc)))), rem)
            } else {
                cons(ins, acc)
            }
        } else {
            cons(ins, acc)
        }
    } else {
        cons(ins, acc)
    }
}

/// O2 peephole rule canceling redundant/inverse mov-rr pairs or delegating to 3-instruction copy folding.
pub fn xa_peep_o2_fold_movmov(prev: Val, ins: Val, acc: Val, rem: Val) -> Val {
    let p1 = head(tail(prev));
    let p2 = head(tail(tail(prev)));
    let i1 = head(tail(ins));
    let i2 = head(tail(tail(ins)));
    if ((p1 == i2) && (p2 == i1)) {
        acc
    } else if (p1 == i1) {
        if (p2 == i2) {
            acc
        } else if (!(i2 == i1)) {
            xa_peep_o2_emit(ins, tail(acc), rem)
        } else {
            cons(ins, acc)
        }
    } else {
        xa_peep_o2_emit_copy3(prev, ins, acc, rem)
    }
}

/// Fold push src; pop dst into nothing or mov-rr dst, src during O2 peephole.
pub fn xa_peep_o2_fold_pp(src: Val, dst: Val, acc: Val, rem: Val) -> Val {
    if (src == dst) {
        acc
    } else {
        xa_peep_o2_emit(vec![1, dst, src], acc, rem)
    }
}

/// Combine dead-code elimination, jump threading and folding. Return (insts . t) on change, else nil.
// local
fn xa_peep_o2_loop(xs: Val, acc: Val, ftbl: Val, dead: Val, chg: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(chg)) {
            cons(reverse(acc), true)
        } else {
            None
        }
    } else {
        let orig = head(xs);
        let r1 = tail(xs);
        let op0 = head(orig);
        if al_truthy(&(dead)) {
            if (op0 == 0) {
                let a1 = xa_peep_o2_emit(orig, acc, r1);
                xa_peep_o2_loop(r1, a1, ftbl, None, if al_truthy(&(chg)) {
                    chg
                } else {
                    (!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc)))
                })
            } else if (((op0 >= 46) && (op0 <= 51)) || (op0 == 191) || (op0 == 267)) {
                xa_peep_o2_loop(r1, cons(orig, acc), ftbl, true, chg)
            } else {
                xa_peep_o2_loop(r1, acc, ftbl, true, true)
            }
        } else {
            match op0 {
                0 | 2 | 3 | 4 | 11 | 12 | 16 | 19 | 31 | 32 | 33 => {
                    let a1 = xa_peep_o2_emit(orig, acc, r1);
                    xa_peep_o2_loop(r1, a1, ftbl, None, if al_truthy(&(chg)) {
                        chg
                    } else {
                        (!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc)))
                    })
                }
                1 => {
                    if (head(tail(orig)) == head(tail(tail(orig)))) {
                        xa_peep_o2_loop(r1, acc, ftbl, None, true)
                    } else {
                        let a1 = xa_peep_o2_emit(orig, acc, r1);
                        xa_peep_o2_loop(r1, a1, ftbl, None, if al_truthy(&(chg)) {
                            chg
                        } else {
                            (!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc)))
                        })
                    }
                }
                14 => {
                    let i0 = if (head(tail(tail(tail(orig)))) == 0) {
                        vec![1, head(tail(orig)), head(tail(tail(orig)))]
                    } else {
                        orig
                    };
                    if ((head(i0) == 1) && (head(tail(i0)) == head(tail(tail(i0))))) {
                        xa_peep_o2_loop(r1, acc, ftbl, None, true)
                    } else {
                        let a1 = xa_peep_o2_emit(i0, acc, r1);
                        xa_peep_o2_loop(r1, a1, ftbl, None, if al_truthy(&(chg)) {
                            chg
                        } else {
                            (!(al_eq(i0, orig) && pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc)))
                        })
                    }
                }
                34 | 36 => {
                    if (head(tail(tail(orig))) == 0) {
                        xa_peep_o2_loop(r1, acc, ftbl, None, true)
                    } else {
                        let a1 = xa_peep_o2_emit(orig, acc, r1);
                        xa_peep_o2_loop(r1, a1, ftbl, None, if al_truthy(&(chg)) {
                            chg
                        } else {
                            (!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc)))
                        })
                    }
                }
                35 => {
                    if (head(tail(tail(orig))) == 0) {
                        xa_peep_o2_loop(r1, acc, ftbl, None, true)
                    } else {
                        xa_peep_o2_loop(r1, cons(orig, acc), ftbl, None, chg)
                    }
                }
                7 | 8 => {
                    let ti = (if ftbl.is_none() { orig } else { xa_o2_thread_inst(orig, ftbl) });
                    let nchg = (if al_truthy(&(chg)) { chg } else { (!(al_eq(ti, orig))) });
                    xa_peep_o2_loop(r1, cons(ti, acc), ftbl, true, nchg)
                }
                5 | 6 => {
                    let ti = (if ftbl.is_none() { orig } else { xa_o2_thread_inst(orig, ftbl) });
                    let nchg = (if al_truthy(&(chg)) { chg } else { (!(al_eq(ti, orig))) });
                    xa_peep_o2_loop(r1, cons(ti, acc), ftbl, None, nchg)
                }
                21 => {
                    xa_peep_o2_loop(r1, cons(orig, acc), ftbl, true, chg)
                }
                _ => {
                    match op0 {
                        60 => {
                            xa_peep_o2_loop(r1, cons(orig, acc), ftbl, true, chg)
                        }
                        79 | 80 => {
                            let a1 = xa_peep_o2_emit(orig, acc, r1);
                            xa_peep_o2_loop(r1, a1, ftbl, None, if al_truthy(&(chg)) {
                                chg
                            } else {
                                (!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc)))
                            })
                        }
                        94 => {
                            if (head(tail(orig)) == head(tail(tail(orig)))) {
                                xa_peep_o2_loop(r1, acc, ftbl, None, true)
                            } else {
                                let a1 = xa_peep_o2_emit(orig, acc, r1);
                                xa_peep_o2_loop(r1, a1, ftbl, None, if al_truthy(&(chg)) {
                                    chg
                                } else {
                                    (!(pairp(a1) && al_eq(head(a1), orig) && al_eq(tail(a1), acc)))
                                })
                            }
                        }
                        _ => {
                            xa_peep_o2_loop(r1, cons(orig, acc), ftbl, None, chg)
                        }
                    }
                }
            }
        }
    }
}

/// Reuse the original forward list if no rewrite changed any instruction or its position.
// local
fn xa_peep_o2_run(insts: Val, ftbl: Val) -> Val {
    let res = xa_peep_o2_loop(insts, None, ftbl, None, None);
    if res.is_none() {
        cons(insts, None)
    } else {
        res
    }
}

/// Runs one `-O2` IR peephole/jump-threading/DCE pass and returns `(insts . changed-p)` so `xa-peephole-o2` skips redundant passes.
pub fn xa_peep_o2_pass_chg(insts: Val) -> Val {
    let ftbl = xa_o2_build_fwd_loop(insts, None, 0);
    if al_eq(ftbl, sym("xa-need-norm")) {
        let n = xa_norm_insts_loop(insts, None);
        xa_peep_o2_run(n, xa_o2_build_fwd_loop(n, None, 0))
    } else {
        xa_peep_o2_run(insts, ftbl)
    }
}

/// Build the jump-threading table and execute one full O2 optimization pass over an IR stream.
pub fn xa_peep_o2_pass(insts: Val) -> Val {
    head(xa_peep_o2_pass_chg(insts))
}

/// Run two consecutive O2 peephole/threading/DCE passes so secondary simplifications converge (`-g` statement labels
/// are kept out of their way by `xa-dws-peep`).
pub fn xa_peephole_o2(insts: Val) -> Val {
    if al_truthy(&(xa_dws_ir_marked_p(insts))) {
        xa_dws_peep(insts, true)
    } else {
        let p1 = xa_peep_o2_pass_chg(insts);
        if al_truthy(&(tail(p1))) {
            xa_peep_o2_pass(head(p1))
        } else {
            head(p1)
        }
    }
}

/// Bitmask with bits 0..k-1 set: the GC slots a running count of k scans.
pub fn xa_gcd_lowmask(k: Val) -> Val {
    if (k <= 0) {
        0
    } else {
        al_wrap((al_wrap((1 << (k & 63))) - 1))
    }
}

/// Count of slots needed to cover a slot mask: one plus the index of its highest set bit (0 when empty).
pub fn xa_gcd_hibit(m: Val, i: Val) -> Val {
    if (m == 0) {
        i
    } else {
        xa_gcd_hibit((m >> 1), al_wrap((i + 1)))
    }
}

/// Memory operand of an IR instruction as (base disp width kind): kind 0 load, 1 validating 8-byte store,
/// 2 other store, 3 read-modify-write, 4 lea, 5 indexed (disp/width unknown); nil when it has none.
pub fn xa_gcd_memop(ins: Val) -> Val {
    let op = head(ins);
    match op {
        2 | 135 | 143 | 245 | 38 | 261 => {
            vec![
                nth(2, ins),
                nth(3, ins),
                {
                    match op {
                        2 => {
                            8
                        }
                        135 | 261 => {
                            4
                        }
                        143 | 245 => {
                            2
                        }
                        _ => {
                            1
                        }
                    }
                },
                0
            ]
        }
        81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 171 => {
            vec![
                nth(2, ins),
                nth(3, ins),
                {
                    match op {
                        106 | 121 | 127 => {
                            32
                        }
                        81 | 97 | 134 | 171 => {
                            16
                        }
                        114 | 126 => {
                            4
                        }
                        _ => {
                            8
                        }
                    }
                },
                0
            ]
        }
        3 => {
            vec![nth(1, ins), nth(2, ins), 8, 1]
        }
        142 => {
            vec![
                nth(1, ins),
                nth(2, ins),
                8,
                (if ((nth(3, ins) == 7) || ((nth(3, ins) & 7) == 0)) { 1 } else { 2 })
            ]
        }
        39 | 136 | 144 | 96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            vec![
                nth(1, ins),
                nth(2, ins),
                {
                    match op {
                        39 => {
                            1
                        }
                        144 => {
                            2
                        }
                        136 | 115 => {
                            4
                        }
                        96 => {
                            8
                        }
                        98 | 151 => {
                            16
                        }
                        _ => {
                            32
                        }
                    }
                },
                2
            ]
        }
        72 | 73 | 74 => {
            vec![nth(1, ins), nth(2, ins), 8, 3]
        }
        14 => {
            vec![nth(2, ins), nth(3, ins), 0, 4]
        }
        40 | 42 | 44 | 187 | 196 | 197 | 210 | 120 | 148 | 246 | 247 => {
            vec![nth(2, ins), None, None, 5]
        }
        41 | 43 | 45 | 188 | 190 | 211 | 248 => {
            vec![nth(1, ins), None, None, 5]
        }
        _ => {
            None
        }
    }
}

/// Register operand positions (excluding memory bases) of a known IR opcode, or 'unk for an opcode the pass does not model.
pub fn xa_gcd_regpos(op: Val) -> Val {
    match op {
        0 | 5 | 6 | 7 | 8 | 9 | 20 | 21 | 46 | 47 | 48 | 49 | 50 | 51 | 191 | 267 | 52 | 53 | 54 | 55 | 68 | 75 | 103 | 104 | 105 | 142 | 150 | 186 | 227 | 228 | 229 | 230 | 231 | 232 | 233 | 234 | 237 | 243 | 244 => {
            None
        }
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 37 | 56 | 69 | 77 | 78 | 189 | 139 | 163 | 263 => {
            vec![1, 2]
        }
        4 | 10 | 11 | 12 | 13 | 31 | 32 | 33 | 34 | 35 | 36 | 15 | 16 | 18 | 19 | 57 | 58 | 59 | 60 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 67 | 70 | 80 | 84 | 93 | 132 | 137 | 183 | 138 | 207 | 141 | 177 | 178 | 235 | 236 | 260 | 266 | 271 | 272 => {
            vec![1]
        }
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            vec![1]
        }
        3 | 39 | 136 | 144 | 72 | 73 | 74 => {
            vec![3]
        }
        17 | 71 | 79 | 92 | 140 | 259 => {
            vec![2]
        }
        40 | 42 | 44 | 187 | 120 | 148 | 246 | 247 => {
            vec![1, 3]
        }
        196 | 197 | 210 => {
            vec![3]
        }
        211 => {
            vec![2]
        }
        41 | 43 | 45 | 188 | 190 | 248 => {
            vec![2, 3]
        }
        76 | 145 => {
            vec![2, 3]
        }
        81 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 94 | 95 | 96 | 97 | 98 | 99 | 100 | 101 | 102 | 106 | 107 | 108 | 109 | 110 | 111 | 112 | 113 | 114 | 115 | 116 | 117 | 118 | 119 | 121 | 122 | 123 | 124 | 125 | 126 | 127 | 128 | 129 | 130 | 131 | 133 | 134 | 151 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 171 | 172 | 173 | 174 | 175 | 176 | 179 | 180 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 239 | 240 | 241 | 242 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 262 | 264 | 265 | 268 | 269 | 270 => {
            None
        }
        _ => {
            sym("unk")
        }
    }
}

/// True when register r occupies one of the given operand positions of ins.
pub fn xa_gcd_reg_at_p(ins: Val, poss: Val, r: Val) -> Val {
    if poss.is_none() {
        None
    } else if (nth(head(poss), ins) == r) {
        true
    } else {
        xa_gcd_reg_at_p(ins, tail(poss), r)
    }
}

/// Slot mask of the rbp-relative byte range [lo, lo+w) inside the GC area of an n-slot frame, or -1 when the range
/// touches the count header or straddles the GC area boundary (0 when it lies wholly outside the area).
pub fn xa_gcd_range_mask(lo: Val, w: Val, n: Val) -> Val {
    let hi = al_wrap((lo + al_wrap(((if (w < 1) { 1 } else { w }) - 1))));
    let gclo = al_wrap((-8 - al_wrap((8 * n))));
    if (lo >= 0) {
        0
    } else if (hi < gclo) {
        0
    } else if (hi >= -8) {
        -1
    } else if (lo < gclo) {
        -1
    } else {
        let ihi = (al_wrap((-9 - lo)) >> 3);
        let ilo = (al_wrap((-9 - hi)) >> 3);
        (xa_gcd_lowmask(al_wrap((ihi + 1))) & (xa_gcd_lowmask(ilo) ^ -1))
    }
}

/// True when ins may sit between a slot-address lea and the call that consumes it: a simple move/lea/store that
/// neither reads nor overwrites any pending staged-pointer register.
pub fn xa_gcd_window_ok_p(ins: Val, regs: Val) -> Val {
    let op = head(ins);
    match op {
        4 | 15 | 16 | 70 => {
            (!(al_truthy(&(xa_sys_memq(nth(1, ins), regs)))))
        }
        1 => {
            (
                (!(al_truthy(&(xa_sys_memq(nth(1, ins), regs))))) &&
                (!(al_truthy(&(xa_sys_memq(nth(2, ins), regs)))))
            )
        }
        2 | 14 => {
            (
                (!(al_truthy(&(xa_sys_memq(nth(1, ins), regs))))) &&
                (!(al_truthy(&(xa_sys_memq(nth(2, ins), regs)))))
            )
        }
        3 => {
            (
                (!(al_truthy(&(xa_sys_memq(nth(1, ins), regs))))) &&
                (!(al_truthy(&(xa_sys_memq(nth(3, ins), regs)))))
            )
        }
        142 => {
            (!(al_truthy(&(xa_sys_memq(nth(1, ins), regs)))))
        }
        _ => {
            None
        }
    }
}

/// Caller-saved registers that may carry a staged-argument slot pointer into the call that consumes it.
pub fn xa_gcd_scratch_reg_p(r: Val) -> Val {
    xa_sys_memq(r, vec![0, 1, 2, 6, 7, 8, 9, 10, 11])
}

/// Jump tables emitted to the data section, as label -> list of target labels (data entries in forward order).
pub fn xa_gcd_jtables(ds: Val, cur: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else if (head(head(ds)) == 0) {
        xa_gcd_jtables(tail(ds), nth(1, head(ds)), acc)
    } else if ((head(head(ds)) == 47) && (!cur.is_none())) {
        xa_gcd_jtables(tail(ds), cur, map_put(acc, cur, cons(nth(1, head(ds)), (if acc.contains_key(cur) { acc.get(cur) } else { None }))))
    } else {
        xa_gcd_jtables(tail(ds), None, acc)
    }
}

/// Data entries a function added to the module data accumulator: the prefix of CUR before OLD, in forward order.
pub fn xa_gcd_new_data(cur: Val, old: Val, acc: Val) -> Val {
    if (cur.is_none() || al_eq(cur, old)) {
        acc
    } else {
        xa_gcd_new_data(tail(cur), old, cons(head(cur), acc))
    }
}

/// Label pre-pass over the instruction chunks: (ids leas jmpr-p count), IDS numbering the function's labels 0, 1,
/// ... in order (map label -> id), LEAS the labels materialized by lea-rip, JMPR-P whether it has an indirect jump,
/// COUNT the number of label definitions (more than the size of IDS only if a label is defined twice).
pub fn xa_gcd_label_ids(xs: Val, chunks: Val, k: Val, ids: Val, leas: Val, jr: Val) -> Val {
    if xs.is_none() {
        if chunks.is_none() {
            vec![ids, leas, jr, k]
        } else {
            xa_gcd_label_ids(head(chunks), tail(chunks), k, ids, leas, jr)
        }
    } else if al_eq(head(head(xs)), 0) {
        xa_gcd_label_ids(tail(xs), chunks, al_wrap((k + 1)), map_put(ids, head(tail(head(xs))), k), leas, jr)
    } else if al_eq(head(head(xs)), 15) {
        xa_gcd_label_ids(tail(xs), chunks, k, ids, cons(head(tail(tail(head(xs)))), leas), jr)
    } else if al_eq(head(head(xs)), 60) {
        xa_gcd_label_ids(tail(xs), chunks, k, ids, leas, true)
    } else {
        xa_gcd_label_ids(tail(xs), chunks, k, ids, leas, jr)
    }
}

/// Ids of the labels of a list that the function defines (address-taken code labels = possible landing pads).
pub fn xa_gcd_local_ids(ls: Val, ids: Val, acc: Val) -> Val {
    if ls.is_none() {
        acc
    } else if (ids.contains_key(head(ls)) && (!(al_truthy(&(xa_sys_memq(ids.get(head(ls)), acc)))))) {
        xa_gcd_local_ids(tail(ls), ids, cons(ids.get(head(ls)), acc))
    } else {
        xa_gcd_local_ids(tail(ls), ids, acc)
    }
}

/// True when ins may disturb a jump-table dispatch register rb between its table load and the jmp-r: control flow,
/// an opcode the pass does not model, or any use of rb as a register operand or memory base.
pub fn xa_gcd_jt_touch_p(ins: Val, rb: Val) -> Val {
    let op = head(ins);
    let rp = xa_gcd_regpos(op);
    let mo = xa_gcd_memop(ins);
    al_or(
        xa_sys_memq(op, vec![0, 5, 6, 7, 8, 9, 21, 46, 47, 48, 49, 59, 60]),
        || if al_eq(rp, sym("unk")) {
            true
        } else {
            al_or(xa_gcd_reg_at_p(ins, rp, rb), || ((!mo.is_none()) && (head(mo) == rb)))
        }
    )
}

/// True when the instructions after a table load, up to K of them, reach the jmp-r JINS itself without disturbing rb.
pub fn xa_gcd_jt_gap_ok_p(xs: Val, jins: Val, rb: Val, k: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(head(xs), jins) {
        true
    } else if ((k <= 0) || al_truthy(&(xa_gcd_jt_touch_p(head(xs), rb)))) {
        None
    } else {
        xa_gcd_jt_gap_ok_p(tail(xs), jins, rb, al_wrap((k - 1)))
    }
}

/// True when TAIL (the instruction list from a lea-rip of a jump table) is exactly a dispatch through it ending at the
/// jmp-r JINS: lea-rip rA, table; mov rB, [rA + idx*8]; up to two instructions that leave rB alone; jmp-r rB.
pub fn xa_gcd_jt_match_p(tail_2: Val, jins: Val) -> Val {
    let lea = head(tail_2);
    let ld = (if pairp(tail(tail_2)) { head(tail(tail_2)) } else { None });
    if pairp(ld) {
        if al_eq(head(lea), 15) {
            if al_eq(head(ld), 44) {
                if (nth(2, ld) == nth(1, lea)) {
                    if (nth(1, ld) == nth(1, jins)) {
                        xa_gcd_jt_gap_ok_p(tail(tail(tail_2)), jins, nth(1, jins), 2)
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

/// Ids of a jump table's targets, or 'all when a target is not a label of this function.
pub fn xa_gcd_table_ids(ls: Val, ids: Val, acc: Val) -> Val {
    if ls.is_none() {
        acc
    } else if ids.contains_key(head(ls)) {
        xa_gcd_table_ids(tail(ls), ids, cons(ids.get(head(ls)), acc))
    } else {
        sym("all")
    }
}

/// Flush the pending GC slot effects as an event.
pub fn xa_gcd_flush(gen: Val, kill: Val, evs: Val) -> Val {
    if ((gen == 0) && (kill == 0)) {
        evs
    } else {
        cons(vec![0, gen, kill], evs)
    }
}

/// Effect of an rbp-based memory operand (base disp width kind) or 'bail: (gen kill st).
pub fn xa_gcd_fwd_rbp(ins: Val, i: Val, mo: Val, gen: Val, kill: Val, st: Val) -> Val {
    let m = xa_gcd_range_mask(nth(1, mo), nth(2, mo), st[2]);
    let knd = nth(3, mo);
    let pregs = st[5];
    if al_truthy(&(st[4])) {
        sym("bail")
    } else if (knd == 5) {
        sym("bail")
    } else if (m < 0) {
        sym("bail")
    } else if (m == 0) {
        vec![gen, kill, st]
    } else if ((!pregs.is_none()) && (!(knd == 4))) {
        sym("bail")
    } else if (knd == 0) {
        vec![(gen | (m & (kill ^ -1))), kill, st]
    } else if ((knd == 1) && ((nth(1, mo) & 7) == 0) && (m == (m & al_wrap((0 - m))))) {
        vec![gen, (kill | m), st]
    } else if ((knd == 4) &&
        al_truthy(&(xa_gcd_scratch_reg_p(nth(1, ins)))) &&
        (!(al_truthy(&(xa_sys_memq(nth(1, ins), pregs)))))) {
        vec![
            gen,
            kill,
            map_put(map_put((if pregs.is_none() { map_put(st, 11, i) } else { st }), 5, cons(nth(1, ins), pregs)), 6, (st[6] | xa_gcd_lowmask(xa_gcd_hibit(m, 0))))
        ]
    } else {
        sym("bail")
    }
}

/// Effect of any other instruction (register operands, memory operands, lea-rip) or 'bail: (gen kill st).
pub fn xa_gcd_fwd_mem(ins: Val, i: Val, gen: Val, kill: Val, st: Val) -> Val {
    let rp = xa_gcd_regpos(head(ins));
    let pregs = st[5];
    if al_eq(rp, sym("unk")) {
        sym("bail")
    } else if al_truthy(&(xa_gcd_reg_at_p(ins, rp, 5))) {
        sym("bail")
    } else if ((!pregs.is_none()) && (!(al_truthy(&(xa_gcd_window_ok_p(ins, pregs)))))) {
        sym("bail")
    } else if al_eq(head(ins), 15) {
        vec![gen, kill, map_put(st, 7, nth(2, ins))]
    } else {
        let mo = xa_gcd_memop(ins);
        if mo.is_none() {
            vec![gen, kill, st]
        } else if al_eq(head(mo), 4) {
            if ((nth(3, mo) == 4) && al_truthy(&(st[4]))) {
                vec![gen, kill, st]
            } else {
                sym("bail")
            }
        } else if al_eq(head(mo), 5) {
            xa_gcd_fwd_rbp(ins, i, mo, gen, kill, st)
        } else {
            vec![gen, kill, st]
        }
    }
}

/// Generic forward step through xa-gcd-fwd-mem.
pub fn xa_gcd_fwd_gen(xs: Val, i: Val, gen: Val, kill: Val, evs: Val, st: Val) -> Val {
    let r = xa_gcd_fwd_mem(head(xs), i, gen, kill, st);
    if al_eq(r, sym("bail")) {
        sym("bail")
    } else if al_eq(head(head(xs)), 15) {
        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), nth(0, r), nth(1, r), evs, map_put(nth(2, r), 8, xs))
    } else {
        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), nth(0, r), nth(1, r), evs, nth(2, r))
    }
}

/// Close a block at an exit: flush, emit the exit event and leave frame-dead mode (no staged pointer may be pending).
pub fn xa_gcd_fwd_exit(xs: Val, i: Val, gen: Val, kill: Val, evs: Val, st: Val) -> Val {
    if (!st[5].is_none()) {
        sym("bail")
    } else {
        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![4], xa_gcd_flush(gen, kill, evs)), (if al_truthy(&(st[4])) { map_put(st, 4, None) } else { st }))
    }
}

/// Forward validation pass over the instruction chunks: checks every rbp use, records GC slot effects, labels,
/// branches, calls and exits as reversed events. Returns (events . instruction-count) or 'bail. Code after the
/// epilogue's mov rsp, rbp may only pop rbp, use non-rbp operands and leave the function.
pub fn xa_gcd_fwd(xs: Val, i: Val, gen: Val, kill: Val, evs: Val, st: Val) -> Val {
    if xs.is_none() {
        let more = st[9];
        if (!more.is_none()) {
            xa_gcd_fwd(head(more), i, gen, kill, evs, map_put(st, 9, tail(more)))
        } else if ((!st[5].is_none()) || al_truthy(&(st[4]))) {
            sym("bail")
        } else {
            cons(xa_gcd_flush(gen, kill, evs), i)
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        match op {
            10 | 11 | 12 | 13 | 31 | 32 | 33 | 34 | 35 | 36 | 4 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 57 | 58 | 67 | 18 | 20 | 70 | 137 | 183 | 138 | 207 | 266 => {
                if (al_eq(head(tail(ins)), 5) || (!st[5].is_none())) {
                    xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
                } else {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                }
            }
            22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 37 | 56 | 69 | 77 | 78 | 189 | 139 | 163 | 263 => {
                if (al_eq(head(tail(ins)), 5) || al_eq(head(tail(tail(ins))), 5) || (!st[5].is_none())) {
                    xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
                } else {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                }
            }
            2 => {
                let b = head(tail(tail(ins)));
                if (al_eq(b, 5) && st[5].is_none() && (!al_truthy(&(st[4]))) && (!(al_eq(head(tail(ins)), 5)))) {
                    let m = xa_gcd_range_mask(nth(3, ins), 8, st[2]);
                    if (m == 0) {
                        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                    } else if (m > 0) {
                        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), (gen | (m & (kill ^ -1))), kill, evs, st)
                    } else {
                        sym("bail")
                    }
                } else if (al_eq(b, 5) || al_eq(b, 4) || al_eq(head(tail(ins)), 5) || (!st[5].is_none())) {
                    xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
                } else {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                }
            }
            3 => {
                let b = head(tail(ins));
                if (al_eq(b, 5) && st[5].is_none() && (!al_truthy(&(st[4]))) && (!(al_eq(nth(3, ins), 5)))) {
                    let m = xa_gcd_range_mask(nth(2, ins), 8, st[2]);
                    if (m == 0) {
                        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                    } else if ((m > 0) && ((nth(2, ins) & 7) == 0)) {
                        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, (kill | m), evs, st)
                    } else {
                        sym("bail")
                    }
                } else if (al_eq(b, 5) || al_eq(b, 4) || al_eq(nth(3, ins), 5) || (!st[5].is_none())) {
                    xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
                } else {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                }
            }
            0 => {
                if (al_truthy(&(st[4])) || (!st[5].is_none())) {
                    sym("bail")
                } else {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![1, st[0].get(head(tail(ins))), i], xa_gcd_flush(gen, kill, evs)), st)
                }
            }
            5 | 6 => {
                let id = st[0].get(nth(2, ins));
                if (al_truthy(&(st[4])) || (!st[5].is_none())) {
                    sym("bail")
                } else if (!id.is_none()) {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![2, id, i], xa_gcd_flush(gen, kill, evs)), st)
                } else if al_truthy(&(st[1])) {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![7, i, 0], xa_gcd_flush(gen, kill, evs)), st)
                } else {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![8], xa_gcd_flush(gen, kill, evs)), st)
                }
            }
            7 | 8 => {
                let id = st[0].get(head(tail(ins)));
                if (!st[5].is_none()) {
                    sym("bail")
                } else if (!id.is_none()) {
                    if al_truthy(&(st[4])) {
                        sym("bail")
                    } else {
                        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![3, id, i], xa_gcd_flush(gen, kill, evs)), st)
                    }
                } else if (al_truthy(&(st[1])) && (!al_truthy(&(st[4])))) {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![4], cons(vec![7, i, 1], xa_gcd_flush(gen, kill, evs))), st)
                } else {
                    xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
                }
            }
            60 => {
                if ((!st[5].is_none()) || al_eq(head(tail(ins)), 5)) {
                    sym("bail")
                } else if al_truthy(&(st[4])) {
                    xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
                } else {
                    let tl = st[7];
                    let jt = st[10];
                    let tids = if ((!tl.is_none()) &&
                            pairp(st[8]) &&
                            jt.contains_key(tl) &&
                            al_truthy(&(xa_gcd_jt_match_p(st[8], ins)))) {
                        xa_gcd_table_ids(jt.get(tl), st[0], None)
                    } else {
                        sym("all")
                    };
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![5, tids, i], xa_gcd_flush(gen, kill, evs)), st)
                }
            }
            9 | 59 => {
                if al_truthy(&(st[4])) {
                    sym("bail")
                } else if (al_eq(op, 59) && al_eq(head(tail(ins)), 5)) {
                    sym("bail")
                } else {
                    let sp = (if (al_eq(op, 9) && st[3].contains_key(head(tail(ins)))) { 2 } else { 1 });
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(
                        vec![6, i, st[6], sp, (if st[5].is_none() { i } else { st[11] })],
                        xa_gcd_flush(gen, kill, evs)
                    ), (if st[5].is_none() { st } else { map_put(map_put(st, 5, None), 6, 0) }))
                }
            }
            21 => {
                if al_truthy(&(st[4])) {
                    xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
                } else {
                    sym("bail")
                }
            }
            46 | 47 | 48 | 49 => {
                if al_truthy(&(st[4])) {
                    sym("bail")
                } else {
                    xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
                }
            }
            1 => {
                if (al_eq(head(tail(ins)), 4) && al_eq(head(tail(tail(ins))), 5)) {
                    if (al_truthy(&(st[4])) || (!st[5].is_none())) {
                        sym("bail")
                    } else {
                        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons(vec![4], xa_gcd_flush(gen, kill, evs)), map_put(st, 4, true))
                    }
                } else if (al_eq(head(tail(ins)), 5) || al_eq(head(tail(tail(ins))), 5) || (!st[5].is_none())) {
                    xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
                } else {
                    xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                }
            }
            19 => {
                if al_eq(head(tail(ins)), 5) {
                    if al_truthy(&(st[4])) {
                        xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                    } else {
                        sym("bail")
                    }
                } else {
                    xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
                }
            }
            _ => {
                xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
            }
        }
    }
}

/// Live-in of label id t while walking backward: this pass's value when the label was already visited and is
/// near (CUR lists the visited labels k, k+1, ... in order), else -1 - (the previous pass's value), flagging staleness.
pub fn xa_gcd_lv(t1: Val, k: Val, cur: Val, old: Val) -> Val {
    let d = al_wrap((t1 - k));
    if ((d >= 0) && (d < 48)) {
        nth(d, cur)
    } else {
        al_wrap((-1 - al_vec_ref(old, t1)))
    }
}

/// Union of the live-ins of a list of label ids as (mask . stale-p).
pub fn xa_gcd_lv_union(ts: Val, k: Val, cur: Val, old: Val, acc: Val, stale: Val) -> Val {
    if ts.is_none() {
        cons(acc, stale)
    } else {
        let v = xa_gcd_lv(head(ts), k, cur, old);
        if (v < 0) {
            xa_gcd_lv_union(tail(ts), k, cur, old, (acc | al_wrap((-1 - v))), true)
        } else {
            xa_gcd_lv_union(tail(ts), k, cur, old, (acc | v), stale)
        }
    }
}

/// List of label ids 0..n-1.
pub fn xa_gcd_iota(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_gcd_iota(al_wrap((n - 1)), cons(al_wrap((n - 1)), acc))
    }
}

/// Backward state vector: 0 old (previous pass values), 1 handler ids, 2 n labels, 3 changed-p, 4 stale-p.
/// One backward liveness pass over the reversed events. LIVE is the GC slot set live at the current point, K the id
/// of the nearest following label (its block region), CUR this pass's label values. Records every GC safepoint as
/// (vec idx live-after region ins) in program order, INS the index its count store goes before. Returns (vec cur entry-live records changed-p stale-p).
pub fn xa_gcd_bwd(evs: Val, live: Val, k: Val, cur: Val, recs: Val, bs: Val) -> Val {
    if evs.is_none() {
        vec![cur, live, recs, bs[3], bs[4]]
    } else {
        let e = head(evs);
        let tag = e[0];
        match tag {
            0 => {
                xa_gcd_bwd(tail(evs), (e[1] | (live & (e[2] ^ -1))), k, cur, recs, bs)
            }
            1 => {
                let id = e[1];
                xa_gcd_bwd(tail(evs), live, id, cons(live, cur), recs, if (al_truthy(&(bs[3])) || (live == al_vec_ref(bs[0], id))) {
                    bs
                } else {
                    map_put(bs, 3, true)
                })
            }
            2 | 3 => {
                let v = xa_gcd_lv(e[1], k, cur, bs[0]);
                xa_gcd_bwd(tail(evs), ((if (tag == 2) { live } else { 0 }) | (if (v < 0) { al_wrap((-1 - v)) } else { v })), k, cur, recs, (if ((v < 0) && (!al_truthy(&(bs[4])))) { map_put(bs, 4, true) } else { bs }))
            }
            4 => {
                xa_gcd_bwd(tail(evs), 0, k, cur, recs, bs)
            }
            5 => {
                let u = xa_gcd_lv_union((if al_eq(e[1], sym("all")) { xa_gcd_iota(bs[2], None) } else { e[1] }), k, cur, bs[0], 0, None);
                xa_gcd_bwd(tail(evs), head(u), k, cur, recs, (if (al_truthy(&(tail(u))) && (!al_truthy(&(bs[4])))) { map_put(bs, 4, true) } else { bs }))
            }
            6 => {
                let hu = (if bs[1].is_none() { cons(0, None) } else { xa_gcd_lv_union(bs[1], k, cur, bs[0], 0, None) });
                let la = ((live | e[2]) | head(hu));
                let bs1 = (if (al_truthy(&(tail(hu))) && (!al_truthy(&(bs[4])))) { map_put(bs, 4, true) } else { bs });
                xa_gcd_bwd(tail(evs), la, k, cur, (if al_eq(e[3], 1) { cons(vec![e[1], la, k, e[4]], recs) } else { recs }), bs1)
            }
            7 => {
                let hu = xa_gcd_lv_union(bs[1], k, cur, bs[0], 0, None);
                let la = ((if al_eq(e[2], 0) { live } else { 0 }) | head(hu));
                let bs1 = (if (al_truthy(&(tail(hu))) && (!al_truthy(&(bs[4])))) { map_put(bs, 4, true) } else { bs });
                xa_gcd_bwd(tail(evs), la, k, cur, cons(vec![e[1], la, k, e[1]], recs), bs1)
            }
            _ => {
                xa_gcd_bwd(tail(evs), live, k, cur, recs, bs)
            }
        }
    }
}

/// Iterate backward passes to a fixed point; returns (entry-live . records) or nil after 40 passes.
pub fn xa_gcd_solve(evs: Val, nl: Val, hids: Val, old: Val, n: Val) -> Val {
    if (n > 40) {
        None
    } else {
        let r = xa_gcd_bwd(evs, 0, nl, None, None, vec![old, hids, nl, None, None]);
        if (al_truthy(&(r[3])) && al_truthy(&(r[4]))) {
            xa_gcd_solve(evs, nl, hids, apply(vec, r[0]), al_wrap((n + 1)))
        } else {
            cons(r[1], r[2])
        }
    }
}

/// List of k zeros.
pub fn xa_gcd_zeros(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_gcd_zeros(al_wrap((k - 1)), cons(0, acc))
    }
}

/// Mask of GC slots unconditionally written (and never read before written) in the entry straight-line prefix
/// before the first label, branch, exit, or safepoint. `evs` is in reverse program order, so the entry prefix
/// is the final contiguous run of tag-0 `(vec 0 gen kill)` events.
pub fn xa_gcd_entry_kill(evs: Val, gen: Val, kill: Val) -> Val {
    if evs.is_none() {
        (kill & (gen ^ -1))
    } else {
        let e = head(evs);
        if (e[0] == 0) {
            xa_gcd_entry_kill(tail(evs), (e[1] | (gen & (e[2] ^ -1))), (kill | e[2]))
        } else {
            xa_gcd_entry_kill(tail(evs), 0, 0)
        }
    }
}

/// Decide the count stores over the GC safepoint records in program order. BASE here is the count floor F: the
/// count in [rbp-8] never drops below it and slots below it stay valid (filled by the prologue or entry prefix, always
/// scanned). The count known to be in [rbp-8] is F at every block region start (label) and the stored need after each
/// store; a safepoint whose live slots reach past it stores its need (F or one past its highest live slot) after
/// nil-filling every dead slot between `l1` and `nd` (slots < `l1` were already scanned at every earlier safepoint in
/// this straight-line region, while slots >= `l1` may hold stale pointers from an earlier GC and must be nil-filled).
pub fn xa_gcd_decide(recs: Val, l: Val, rg: Val, base: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let rc = head(recs);
        let l1 = (if al_eq(rc[2], rg) { l } else { base });
        let le = rc[1];
        let h = xa_gcd_hibit(le, 0);
        let nd = (if (h > base) { h } else { base });
        if (l1 >= nd) {
            xa_gcd_decide(tail(recs), l1, rc[2], base, acc)
        } else {
            xa_gcd_decide(tail(recs), nd, rc[2], base, cons(vec![rc[3], (xa_gcd_lowmask(nd) & ((le | xa_gcd_lowmask(l1)) ^ -1)), nd], acc))
        }
    }
}

/// Prepend nil stores for every slot in mask m (slot i lives at [rbp-16-8i]) onto a reversed accumulator.
pub fn xa_gcd_emit_fills(m: Val, i: Val, acc: Val) -> Val {
    if (m == 0) {
        acc
    } else if ((m & 1) == 1) {
        xa_gcd_emit_fills((m >> 1), al_wrap((i + 1)), cons(vec![142, 5, al_wrap((-16 - al_wrap((8 * i)))), 7], acc))
    } else {
        xa_gcd_emit_fills((m >> 1), al_wrap((i + 1)), acc)
    }
}

/// Instruction indices of the labels, in id order (label events arrive in reverse program order, highest id first).
pub fn xa_gcd_label_pos(evs: Val, acc: Val) -> Val {
    if evs.is_none() {
        acc
    } else if al_eq(head(evs)[0], 1) {
        xa_gcd_label_pos(tail(evs), cons(head(evs)[2], acc))
    } else {
        xa_gcd_label_pos(tail(evs), acc)
    }
}

/// Smallest index among label ids TS whose position is at or before instruction i, or -1.
pub fn xa_gcd_min_back(ts: Val, pos: Val, i: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let q = al_vec_ref(pos, head(ts));
        xa_gcd_min_back(tail(ts), pos, i, (if ((q <= i) && ((acc < 0) || (q < acc))) { q } else { acc }))
    }
}

/// Back-edge intervals (start . end) of the event CFG: a local jump, jump-table jump (any label for 'all) or, with
/// landing pads HIDS, a safepoint that may reach a label at or before it closes a possible cycle [start, end].
pub fn xa_gcd_back_edges(evs: Val, pos: Val, hids: Val, all: Val, acc: Val) -> Val {
    if evs.is_none() {
        acc
    } else {
        let e = head(evs);
        let tag = e[0];
        let b = {
            match tag {
                2 | 3 => {
                    if (al_vec_ref(pos, e[1]) <= e[2]) {
                        al_vec_ref(pos, e[1])
                    } else {
                        -1
                    }
                }
                5 => {
                    xa_gcd_min_back((if al_eq(e[1], sym("all")) { all } else { e[1] }), pos, e[2], -1)
                }
                6 | 7 => {
                    if hids.is_none() {
                        -1
                    } else {
                        xa_gcd_min_back(hids, pos, e[1], -1)
                    }
                }
                _ => {
                    -1
                }
            }
        };
        xa_gcd_back_edges(tail(evs), pos, hids, all, (if (b < 0) { acc } else { cons(cons(b, (if (tag >= 6) { e[1] } else { e[2] })), acc) }))
    }
}

/// True when position q starts a back-edge interval closed from hot code (before COLD): a loop head label. Jumps
/// from the out-of-line slow paths back into the body are returns from rare paths, not loops.
pub fn xa_gcd_loop_head_p(q: Val, ivs: Val, cold: Val) -> Val {
    if ivs.is_none() {
        None
    } else if ((head(head(ivs)) == q) && (tail(head(ivs)) < cold)) {
        true
    } else {
        xa_gcd_loop_head_p(q, tail(ivs), cold)
    }
}

/// Largest count needed by a hot GC safepoint record (before instruction COLD) in a loop head's block region (the
/// label opening its region is a back-edge target, so it runs on every iteration that passes the head), at least M.
/// Those needs become the count floor set once by the prologue instead of count stores repeated per iteration;
/// safepoints elsewhere in a loop (one arm of a dispatch, slow paths) keep count stores on their own paths.
pub fn xa_gcd_loop_floor(recs: Val, cold: Val, ivs: Val, pos: Val, m: Val) -> Val {
    if recs.is_none() {
        m
    } else {
        let rc = head(recs);
        let h = xa_gcd_hibit(rc[1], 0);
        let k = rc[2];
        xa_gcd_loop_floor(tail(recs), cold, ivs, pos, if ((h > m) &&
                (rc[0] < cold) &&
                (k > 0) &&
                al_truthy(&(xa_gcd_loop_head_p(al_vec_ref(pos, al_wrap((k - 1))), ivs, cold)))) {
            h
        } else {
            m
        })
    }
}

/// True when some GC safepoint record needs more than M slots.
pub fn xa_gcd_needs_above_p(recs: Val, m: Val) -> Val {
    if recs.is_none() {
        None
    } else if (xa_gcd_hibit(head(recs)[1], 0) > m) {
        true
    } else {
        xa_gcd_needs_above_p(tail(recs), m)
    }
}

/// Push the instruction chunks onto the reversed accumulator ACC (the caller's code buffer), each planned
/// safepoint preceded by its nil fills and its count store.
pub fn xa_gcd_rewrite(xs: Val, chunks: Val, i: Val, plan: Val, acc: Val) -> Val {
    if xs.is_none() {
        if chunks.is_none() {
            acc
        } else {
            xa_gcd_rewrite(head(chunks), tail(chunks), i, plan, acc)
        }
    } else if plan.is_none() {
        xa_gcd_rewrite(None, chunks, i, plan, xa_rev_prepend(xs, acc))
    } else if (i == head(head(plan))) {
        let p = head(plan);
        xa_gcd_rewrite(tail(xs), chunks, al_wrap((i + 1)), tail(plan), cons(head(xs), cons(vec![142, 5, -8, nth(2, p)], xa_gcd_emit_fills(nth(1, p), 0, acc))))
    } else {
        xa_gcd_rewrite(tail(xs), chunks, al_wrap((i + 1)), plan, cons(head(xs), acc))
    }
}

/// Entry point. CHUNKS: a counted function's instructions after its prologue, as a list of forward instruction lists
/// (numeric opcodes; anything else makes the pass decline); NS: its GC slot count (slot i at [rbp-16-8i]); BASE:
/// slots 0..BASE-1 the prologue always fills (saved callee roots); DNEW/DOLD: the module data accumulator after and
/// before the function was compiled (its jump tables are the data entries in between, read only when it has an
/// indirect jump); NOGC: call targets that can neither collect nor unwind (map label -> t, nil = none); COLD: index of the first
/// instruction of the out-of-line cold code (slow paths), or a huge number. Returns (initmask plan count) for
/// xa-gcd-rewrite, or nil when the pass does not apply (keep the full nil-filling prologue). COUNT, the count the
/// prologue pushes, is the floor F: the largest need of the hot-code safepoints that may repeat inside a loop (BASE
/// when none). INITMASK = every non-base slot below F plus the slots read before written; PLAN = the count stores
/// raising the count above F where needed. nil when F = NS (that is the full prologue). In a function that
/// materializes the address of one of its own labels (a catch landing pad), every call and external jump may also
/// enter every such label.
/// Extended entry point returning `(initmask plan count ekill)` or nil when the pass declines (`ekill` is the entry
/// straight-line unconditionally-written slot mask, valid only for suppressing prologue nil-fills below the floor).
pub fn xa_gcd_run_ex(chunks: Val, ns: Val, base: Val, dnew: Val, dold: Val, nogc: Val, cold: Val) -> Val {
    if ((ns <= base) || (ns > 50) || chunks.is_none()) {
        None
    } else {
        let lp = xa_gcd_label_ids(head(chunks), tail(chunks), 0, HashMap::new(), None, None);
        let ids = head(lp);
        let hids = xa_gcd_local_ids(nth(1, lp), ids, None);
        let jt = if al_truthy(&(nth(2, lp))) {
            xa_gcd_jtables(xa_gcd_new_data(dnew, dold, None), None, HashMap::new())
        } else {
            HashMap::new()
        };
        let st0 = vec![
            ids,
            (!hids.is_none()),
            ns,
            (if nogc.is_none() { HashMap::new() } else { nogc }),
            None,
            None,
            0,
            None,
            None,
            tail(chunks),
            jt,
            0
        ];
        let fw = xa_gcd_fwd(head(chunks), 0, 0, 0, None, st0);
        if (al_eq(fw, sym("bail")) || (!(nth(3, lp) == ids.len()))) {
            None
        } else {
            let nl = ids.len();
            let sol = xa_gcd_solve(head(fw), nl, hids, apply(vec, xa_gcd_zeros(nl, None)), 0);
            if sol.is_none() {
                None
            } else {
                let fl = if (!(al_truthy(&(xa_gcd_needs_above_p(tail(sol), base))))) {
                    base
                } else {
                    {
                        let pos = apply(vec, xa_gcd_label_pos(head(fw), None));
                        xa_gcd_loop_floor(tail(sol), cold, xa_gcd_back_edges(head(fw), pos, hids, xa_gcd_iota(nl, None), None), pos, base)
                    }
                };
                let ekill = (if (fl <= base) { 0 } else { xa_gcd_entry_kill(head(fw), 0, 0) });
                let initm = (((xa_gcd_lowmask(fl) & (ekill ^ -1)) | head(sol)) & (xa_gcd_lowmask(base) ^ -1));
                let fullm = (xa_gcd_lowmask(ns) & (xa_gcd_lowmask(base) ^ -1));
                if ((fl >= ns) && (initm == fullm)) {
                    None
                } else {
                    vec![initm, (if (fl >= ns) { None } else { xa_gcd_decide(tail(sol), fl, -1, fl, None) }), fl, ekill]
                }
            }
        }
    }
}

/// Public 3-tuple entry point returning `(initmask plan count)` or nil (see `xa-gcd-run-ex`).
pub fn xa_gcd_run(chunks: Val, ns: Val, base: Val, dnew: Val, dold: Val, nogc: Val, cold: Val) -> Val {
    let r = xa_gcd_run_ex(chunks, ns, base, dnew, dold, nogc, cold);
    if r.is_none() {
        None
    } else {
        vec![nth(0, r), nth(1, r), nth(2, r)]
    }
}

/// Format a [base +/- disp] memory operand in Intel-syntax GAS assembly.
pub fn xa_gas_mem(base: i64, disp: i64) -> String {
    let bn = xa_reg_name(base);
    if (disp == 0) {
        xa_cat3("[", bn, "]")
    } else if (disp > 0) {
        xa_cat5("[", bn, " + ", disp.to_string(), "]")
    } else {
        let negd = (0 - disp);
        xa_cat5("[", bn, " - ", negd.to_string(), "]")
    }
}

/// Format a scaled SIB [base + idx*scale +/- disp] memory operand in Intel-syntax GAS assembly.
pub fn xa_gas_idxmem_disp(base: i64, idx: i64, scale: i64, disp: i64) -> String {
    let bn = xa_reg_name(base);
    let iname = xa_reg_name(idx);
    let idxpart = (if (scale == 1) { iname } else { concat(iname, concat("*", scale.to_string())) });
    let dpart = (if (disp == 0) { "" } else { (if (disp > 0) { concat(" + ", disp.to_string()) } else { concat(" - ", (0 - disp).to_string()) }) });
    concat("[", concat(bn, concat(" + ", concat(idxpart, concat(dpart, "]")))))
}

/// Format a raw string's bytes as a comma-separated decimal list for GAS .byte directives.
pub fn xa_gas_bytes_loop(s: String, idx: i64, lim: i64, acc: XaIrStrList) -> String {
    if (idx >= lim) {
        xa_join_rev(acc)
    } else {
        let cc = al_at(s, idx);
        let piece = cc.to_string();
        if acc.is_none() {
            xa_gas_bytes_loop(s, al_wrap((idx + 1)), lim, vec![piece])
        } else {
            xa_gas_bytes_loop(s, al_wrap((idx + 1)), lim, cons(piece, cons(", ", acc)))
        }
    }
}

/// Map numeric ALU/shift/compare IR opcodes to their GAS Intel mnemonic strings.
pub fn xa_gas_alu_op(op: i64) -> String {
    match op {
        23 | 11 => {
            "add"
        }
        24 | 12 => {
            "sub"
        }
        26 | 31 => {
            "and"
        }
        25 | 32 => {
            "or"
        }
        27 | 33 => {
            "xor"
        }
        29 => {
            "adc"
        }
        30 => {
            "sbb"
        }
        22 | 10 => {
            "cmp"
        }
        28 | 13 => {
            "test"
        }
        34 => {
            "shl"
        }
        35 => {
            "shr"
        }
        36 => {
            "sar"
        }
        _ => {
            "imul"
        }
    }
}

/// Render a raw byte string as a GAS .byte directive line (or empty string if length 0).
pub fn xa_gas_ascii(s: String) -> String {
    if (s.len() == 0) {
        ""
    } else {
        let body = xa_gas_bytes_loop(s, 0, s.len(), None);
        xa_cat3("  .byte ", body, "\n")
    }
}

/// Format a label ID as a GAS symbol name, prefixing numeric local labels with '.L'.
pub fn xa_gas_lbl(lbl: Val) -> Val {
    if numberp(lbl) {
        concat(".L", lbl.to_string())
    } else {
        lbl
    }
}

/// Renders GAS lines for low opcodes (labels, moves, branches and ALU immediates).
// local
fn xa_gas_inst_low(op: Val, ins: Val) -> Val {
    match op {
        0 => {
            concat(xa_gas_lbl(nth(1, ins)), ":\n")
        }
        1 => {
            xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        2 => {
            xa_gas_rm("  mov ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        3 => {
            xa_gas_mr("  mov qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
        }
        4 => {
            xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", ", (nth(2, ins)).to_string(), "\n")
        }
        5 | 6 => {
            xa_cat5("  j", nth(1, ins), " ", xa_gas_lbl(nth(2, ins)), "\n")
        }
        7 | 8 => {
            xa_cat3("  jmp ", xa_gas_lbl(nth(1, ins)), "\n")
        }
        9 => {
            xa_cat3("  call ", xa_gas_lbl(nth(1, ins)), "\n")
        }
        10 | 11 | 12 | 13 | 31 | 32 | 33 | 34 | 35 | 36 => {
            xa_gas_alu_line(concat("  ", xa_gas_alu_op(op)), xa_reg_name(nth(1, ins)), (nth(2, ins)).to_string())
        }
        14 => {
            xa_gas_learm(nth(1, ins), nth(2, ins), nth(3, ins))
        }
        15 => {
            xa_cat5("  lea ", xa_reg_name(nth(1, ins)), ", [rip + ", xa_gas_lbl(nth(2, ins)), "]\n")
        }
        16 => {
            xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr [rip + ", xa_gas_lbl(nth(2, ins)), "]\n")
        }
        17 => {
            xa_cat5("  mov qword ptr [rip + ", xa_gas_lbl(nth(1, ins)), "], ", xa_reg_name(nth(2, ins)), "\n")
        }
        18 => {
            xa_cat3("  push ", xa_reg_name(nth(1, ins)), "\n")
        }
        19 => {
            xa_cat3("  pop ", xa_reg_name(nth(1, ins)), "\n")
        }
        20 => {
            xa_cat3("  push ", (nth(1, ins)).to_string(), "\n")
        }
        21 => {
            "  ret\n"
        }
        38 => {
            xa_gas_movzxrm(nth(1, ins), nth(2, ins), nth(3, ins))
        }
        39 => {
            xa_gas_mr("  mov byte ptr ", nth(1, ins), nth(2, ins), xa_reg8_name(nth(3, ins)))
        }
        40 => {
            xa_gas_rx_disp("  movzx ", xa_reg_name(nth(1, ins)), ", byte ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
        }
        41 => {
            xa_gas_xr_disp("  mov byte ptr ", nth(1, ins), nth(2, ins), 1, xa_idx_disp(ins), xa_reg8_name(nth(3, ins)))
        }
        42 => {
            xa_gas_rx_disp("  mov ", xa_reg32_name(nth(1, ins)), ", dword ptr ", nth(2, ins), nth(3, ins), 4, xa_idx_disp(ins))
        }
        43 => {
            xa_gas_xr_disp("  mov dword ptr ", nth(1, ins), nth(2, ins), 4, xa_idx_disp(ins), xa_reg32_name(nth(3, ins)))
        }
        44 => {
            xa_gas_rx_disp("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr ", nth(2, ins), nth(3, ins), 8, xa_idx_disp(ins))
        }
        45 => {
            xa_gas_xr_disp("  mov qword ptr ", nth(1, ins), nth(2, ins), 8, xa_idx_disp(ins), xa_reg_name(nth(3, ins)))
        }
        46 => {
            xa_cat3("  .quad ", (nth(1, ins)).to_string(), "\n")
        }
        47 => {
            xa_cat3("  .quad ", xa_gas_lbl(nth(1, ins)), "\n")
        }
        48 => {
            xa_gas_ascii(nth(1, ins))
        }
        49 => {
            xa_cat3("  .zero ", (nth(1, ins)).to_string(), "\n")
        }
        50 => {
            "  .p2align 3\n"
        }
        51 => {
            "  .p2align 4\n"
        }
        52 => {
            "  cqo\n"
        }
        53 => {
            "  syscall\n"
        }
        54 => {
            "  rep movsb\n"
        }
        55 => {
            "  rep movsq\n"
        }
        56 => {
            xa_cat5("  mov ", xa_reg32_name(nth(1, ins)), ", ", xa_reg32_name(nth(2, ins)), "\n")
        }
        57 => {
            xa_cat3("  shl ", xa_reg_name(nth(1, ins)), ", cl\n")
        }
        58 => {
            xa_cat3("  shr ", xa_reg_name(nth(1, ins)), ", cl\n")
        }
        59 => {
            xa_cat3("  call ", xa_reg_name(nth(1, ins)), "\n")
        }
        60 => {
            xa_cat3("  jmp ", xa_reg_name(nth(1, ins)), "\n")
        }
        61 => {
            xa_cat3("  neg ", xa_reg_name(nth(1, ins)), "\n")
        }
        62 => {
            xa_cat3("  not ", xa_reg_name(nth(1, ins)), "\n")
        }
        63 => {
            xa_cat3("  mul ", xa_reg_name(nth(1, ins)), "\n")
        }
        64 => {
            xa_cat3("  imul ", xa_reg_name(nth(1, ins)), "\n")
        }
        65 => {
            xa_cat3("  div ", xa_reg_name(nth(1, ins)), "\n")
        }
        66 => {
            xa_cat3("  idiv ", xa_reg_name(nth(1, ins)), "\n")
        }
        67 => {
            xa_cat3("  sar ", xa_reg_name(nth(1, ins)), ", cl\n")
        }
        68 => {
            "  rdtsc\n"
        }
        69 => {
            xa_cat5("  popcnt ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 37 => {
            xa_gas_alu_line(concat("  ", xa_gas_alu_op(op)), xa_reg_name(nth(1, ins)), xa_reg_name(nth(2, ins)))
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Renders GAS lines for mid opcodes (shifts, calls, 32-bit ops and SSE2 scalar ops).
// local
fn xa_gas_inst_mid(op: Val, ins: Val) -> Val {
    match op {
        70 => {
            xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr gs:[", (nth(2, ins)).to_string(), "]\n")
        }
        71 => {
            xa_cat5("  mov qword ptr gs:[", (nth(1, ins)).to_string(), "], ", xa_reg_name(nth(2, ins)), "\n")
        }
        72 => {
            xa_gas_mr("  lock xadd qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
        }
        73 => {
            xa_gas_mr("  lock xchg qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
        }
        74 => {
            xa_gas_mr("  lock cmpxchg qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
        }
        75 => {
            "  pause\n"
        }
        76 => {
            xa_cat5("  cmov", nth(1, ins), " ", xa_reg_name(nth(2, ins)), xa_cat3(", ", xa_reg_name(nth(3, ins)), "\n"))
        }
        77 => {
            xa_cat5("  imul ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), xa_cat3(", ", (nth(3, ins)).to_string(), "\n"))
        }
        78 => {
            xa_cat5("  bsf ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        79 => {
            xa_cat5("  movq ", xa_xmm_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        80 => {
            xa_cat5("  movq ", xa_reg_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        81 => {
            xa_gas_movdquxm(nth(1, ins), nth(2, ins), nth(3, ins))
        }
        82 => {
            xa_gas_xx("  pcmpeqb ", nth(1, ins), nth(2, ins))
        }
        83 => {
            xa_gas_xx("  por ", nth(1, ins), nth(2, ins))
        }
        84 => {
            xa_cat5("  pmovmskb ", xa_reg32_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        85 => {
            xa_gas_xx("  punpcklqdq ", nth(1, ins), nth(2, ins))
        }
        86 => {
            xa_gas_xx("  addsd ", nth(1, ins), nth(2, ins))
        }
        87 => {
            xa_gas_xx("  subsd ", nth(1, ins), nth(2, ins))
        }
        88 => {
            xa_gas_xx("  mulsd ", nth(1, ins), nth(2, ins))
        }
        89 => {
            xa_gas_xx("  divsd ", nth(1, ins), nth(2, ins))
        }
        90 => {
            xa_gas_xx("  sqrtsd ", nth(1, ins), nth(2, ins))
        }
        91 => {
            xa_gas_xx("  ucomisd ", nth(1, ins), nth(2, ins))
        }
        92 => {
            xa_cat5("  cvtsi2sd ", xa_xmm_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        93 => {
            xa_cat5("  cvttsd2si ", xa_reg_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        94 => {
            xa_gas_xx("  movsd ", nth(1, ins), nth(2, ins))
        }
        95 => {
            xa_gas_movsdxm(nth(1, ins), nth(2, ins), nth(3, ins))
        }
        96 => {
            xa_gas_mr("  movsd qword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
        }
        97 => {
            xa_gas_xm("  movupd ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        98 => {
            xa_gas_mr("  movupd xmmword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
        }
        99 => {
            xa_gas_xx("  addpd ", nth(1, ins), nth(2, ins))
        }
        100 => {
            xa_gas_xx("  mulpd ", nth(1, ins), nth(2, ins))
        }
        101 => {
            xa_gas_xx("  unpcklpd ", nth(1, ins), nth(2, ins))
        }
        102 => {
            xa_gas_xx("  unpckhpd ", nth(1, ins), nth(2, ins))
        }
        103 => {
            "  cpuid\n"
        }
        104 => {
            "  xgetbv\n"
        }
        105 => {
            "  vzeroupper\n"
        }
        106 => {
            xa_gas_ym("  vmovupd ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        107 => {
            xa_gas_mr("  vmovupd ymmword ptr ", nth(1, ins), nth(2, ins), xa_ymm_name(nth(3, ins)))
        }
        108 => {
            xa_gas_yyy("  vaddpd ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        109 => {
            xa_gas_yyy("  vmulpd ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        110 => {
            xa_gas_packed_fma("  vfmadd231pd ", ins)
        }
        111 => {
            xa_gas_ym("  vbroadcastsd ", "qword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        112 => {
            xa_cat5("  vextractf128 ", xa_xmm_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), xa_cat3(", ", (nth(3, ins)).to_string(), "\n"))
        }
        113 => {
            xa_gas_yyy("  vpxor ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        114 => {
            xa_gas_xm("  movss ", "dword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        115 => {
            xa_gas_mr("  movss dword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
        }
        116 => {
            xa_gas_xx("  cvtss2sd ", nth(1, ins), nth(2, ins))
        }
        117 => {
            xa_gas_xx("  cvtsd2ss ", nth(1, ins), nth(2, ins))
        }
        118 => {
            xa_gas_xx("  addss ", nth(1, ins), nth(2, ins))
        }
        119 => {
            xa_gas_xx("  mulss ", nth(1, ins), nth(2, ins))
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Renders GAS lines for high opcodes (AVX, packed, SHA-NI, GS-base and setcc ops).
// local
fn xa_gas_inst_high(op: Val, ins: Val) -> Val {
    match op {
        135 => {
            xa_cat5("  mov ", xa_reg32_name(nth(1, ins)), ", dword ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
        }
        261 => {
            xa_cat5("  movsxd ", xa_reg_name(nth(1, ins)), ", dword ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
        }
        263 => {
            xa_cat5("  bt ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        266 => {
            xa_cat5("  add ", xa_reg32_name(nth(1, ins)), ", ", (nth(2, ins)).to_string(), "\n")
        }
        136 => {
            xa_cat5("  mov dword ptr ", xa_gas_mem(nth(1, ins), nth(2, ins)), ", ", xa_reg32_name(nth(3, ins)), "\n")
        }
        137 => {
            xa_cat5("  ror ", xa_reg32_name(nth(1, ins)), ", ", (nth(2, ins)).to_string(), "\n")
        }
        183 => {
            xa_cat5("  ror ", xa_reg_name(nth(1, ins)), ", ", (nth(2, ins)).to_string(), "\n")
        }
        187 => {
            xa_gas_rx_disp("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
        }
        188 => {
            xa_gas_xr_disp("  mov qword ptr ", nth(1, ins), nth(2, ins), 1, xa_idx_disp(ins), xa_reg_name(nth(3, ins)))
        }
        196 => {
            xa_gas_xidx("  movsd ", "qword ptr ", ins)
        }
        197 => {
            xa_gas_xidx("  movss ", "dword ptr ", ins)
        }
        210 | 211 => {
            xa_gas_vsib(ins)
        }
        215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 => {
            xa_gas_fpx(op, ins)
        }
        227 => {
            "  in al, dx\n"
        }
        228 => {
            "  in ax, dx\n"
        }
        229 => {
            "  in eax, dx\n"
        }
        230 => {
            "  out dx, al\n"
        }
        231 => {
            "  out dx, ax\n"
        }
        232 => {
            "  out dx, eax\n"
        }
        233 => {
            "  rdmsr\n"
        }
        234 => {
            "  wrmsr\n"
        }
        235 => {
            xa_cat3("  rdrand ", xa_reg_name(nth(1, ins)), "\n")
        }
        236 => {
            xa_cat3("  rdseed ", xa_reg_name(nth(1, ins)), "\n")
        }
        237 => {
            "  hlt\n"
        }
        191 => {
            if pairp(tail(ins)) {
                concat("  .skip ", (nth(1, ins)).to_string(), ", 0x90\n")
            } else {
                "  .p2align 5\n"
            }
        }
        267 => {
            if pairp(tail(ins)) {
                concat("  .skip ", (nth(1, ins)).to_string(), ", 0x90\n")
            } else {
                "  .p2align 6\n"
            }
        }
        189 => {
            xa_cat5("  tzcnt ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        190 => {
            xa_gas_xr_disp(concat("  ", xa_gas_alu_op(nth(5, ins)), " qword ptr "), nth(1, ins), nth(2, ins), 1, nth(4, ins), xa_reg_name(nth(3, ins)))
        }
        138 => {
            xa_cat3("  bswap ", xa_reg32_name(nth(1, ins)), "\n")
        }
        207 => {
            xa_cat3("  bswap ", xa_reg_name(nth(1, ins)), "\n")
        }
        139 => {
            xa_cat5("  bsr ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
        }
        120 => {
            xa_gas_rx_disp("  movsxd ", xa_reg_name(nth(1, ins)), ", dword ptr ", nth(2, ins), nth(3, ins), 4, xa_idx_disp(ins))
        }
        121 => {
            xa_gas_ym("  vmovups ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        134 => {
            xa_gas_ym("  vcvtps2pd ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        122 => {
            xa_gas_mr("  vmovups ymmword ptr ", nth(1, ins), nth(2, ins), xa_ymm_name(nth(3, ins)))
        }
        123 => {
            xa_gas_yyy("  vaddps ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        124 => {
            xa_gas_yyy("  vmulps ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        125 => {
            xa_gas_packed_fma("  vfmadd231ps ", ins)
        }
        126 => {
            xa_gas_ym("  vbroadcastss ", "dword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        127 => {
            xa_gas_ym("  vmovdqu ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        128 => {
            xa_gas_mr("  vmovdqu ymmword ptr ", nth(1, ins), nth(2, ins), xa_ymm_name(nth(3, ins)))
        }
        129 => {
            xa_gas_yyy("  vpaddd ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        130 => {
            xa_gas_yyy("  vpmulld ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        131 => {
            xa_gas_yyy("  vpcmpeqb ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        132 => {
            xa_cat5("  vpmovmskb ", xa_reg32_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), "\n")
        }
        133 => {
            xa_cat5("  vpbroadcastb ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        140 => {
            xa_cat5("  set", nth(1, ins), " ", xa_reg8_name(nth(2, ins)), "\n")
        }
        141 => {
            xa_cat5("  movzx ", xa_reg32_name(nth(1, ins)), ", ", xa_reg8_name(nth(1, ins)), "\n")
        }
        142 => {
            xa_gas_mr("  mov qword ptr ", nth(1, ins), nth(2, ins), (nth(3, ins)).to_string())
        }
        143 => {
            xa_cat5("  movsx ", xa_reg_name(nth(1, ins)), ", word ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
        }
        144 => {
            xa_gas_mr("  mov word ptr ", nth(1, ins), nth(2, ins), xa_reg16_name(nth(3, ins)))
        }
        145 => {
            xa_gas_movsx_rr(nth(1, ins), nth(2, ins), nth(3, ins))
        }
        148 => {
            xa_cat5("  lea ", xa_reg_name(nth(1, ins)), ", ", xa_gas_idxmem_disp(nth(2, ins), nth(3, ins), al_wrap((1 << (nth(4, ins) & 63))), nth(5, ins)), "\n")
        }
        150 => {
            xa_cat5("  mov qword ptr gs:[", (nth(1, ins)).to_string(), "], ", (nth(2, ins)).to_string(), "\n")
        }
        151 => {
            xa_gas_mr("  movdqu xmmword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
        }
        152 | 153 | 154 | 156 | 159 | 160 | 168 | 169 | 170 | 179 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 240 | 241 | 242 => {
            xa_gas_xx({
                match op {
                    152 => {
                        "  movdqa "
                    }
                    153 => {
                        "  punpckhqdq "
                    }
                    154 => {
                        "  paddd "
                    }
                    156 => {
                        "  pshufb "
                    }
                    159 => {
                        "  sha256msg1 "
                    }
                    160 => {
                        "  sha256msg2 "
                    }
                    168 => {
                        "  pxor "
                    }
                    169 => {
                        "  addps "
                    }
                    170 => {
                        "  mulps "
                    }
                    179 => {
                        "  paddb "
                    }
                    181 => {
                        "  pcmpgtb "
                    }
                    184 => {
                        "  minsd "
                    }
                    185 => {
                        "  maxsd "
                    }
                    192 => {
                        "  paddq "
                    }
                    193 => {
                        "  psubq "
                    }
                    194 => {
                        "  subpd "
                    }
                    195 => {
                        "  pand "
                    }
                    198 => {
                        "  subps "
                    }
                    199 => {
                        "  psubd "
                    }
                    200 => {
                        "  minps "
                    }
                    201 => {
                        "  minpd "
                    }
                    202 => {
                        "  maxps "
                    }
                    203 => {
                        "  maxpd "
                    }
                    204 => {
                        "  pcmpgtd "
                    }
                    205 => {
                        "  pmuludq "
                    }
                    206 => {
                        "  punpckldq "
                    }
                    208 => {
                        "  divpd "
                    }
                    209 => {
                        "  sqrtpd "
                    }
                    240 => {
                        "  sha1nexte "
                    }
                    241 => {
                        "  sha1msg1 "
                    }
                    _ => {
                        "  sha1msg2 "
                    }
                }
            }, nth(1, ins), nth(2, ins))
        }
        155 => {
            xa_cat5("  pshufd ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", (nth(3, ins)).to_string(), "\n"))
        }
        157 => {
            xa_cat5("  palignr ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", (nth(3, ins)).to_string(), "\n"))
        }
        262 => {
            xa_cat5("  roundsd ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", (nth(3, ins)).to_string(), "\n"))
        }
        158 => {
            xa_cat5("  sha256rnds2 ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), ", xmm0\n")
        }
        239 => {
            xa_cat5("  sha1rnds4 ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", (nth(3, ins)).to_string(), "\n"))
        }
        243 => {
            "  rep stosb\n"
        }
        244 => {
            "  rep stosq\n"
        }
        245 => {
            xa_cat5("  movzx ", xa_reg_name(nth(1, ins)), ", word ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
        }
        246 => {
            xa_gas_rx_disp("  movzx ", xa_reg_name(nth(1, ins)), ", word ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
        }
        247 => {
            xa_gas_rx_disp("  mov ", xa_reg32_name(nth(1, ins)), ", dword ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
        }
        248 => {
            xa_gas_xr_disp("  mov dword ptr ", nth(1, ins), nth(2, ins), 1, xa_idx_disp(ins), xa_reg32_name(nth(3, ins)))
        }
        161 => {
            xa_gas_xxx("  vfmadd231sd ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        162 => {
            xa_gas_xxx("  vfmadd231ss ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        163 => {
            xa_cat5("  xor ", xa_reg32_name(nth(1, ins)), ", ", xa_reg32_name(nth(2, ins)), "\n")
        }
        164 => {
            xa_cat5("  vmovapd ", xa_ymm_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), "\n")
        }
        165 => {
            xa_cat5("  vbroadcastsd ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        166 => {
            xa_cat5("  vbroadcastss ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        167 => {
            xa_cat5("  vcvtps2pd ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        171 => {
            xa_gas_ym("  vpmovsxdq ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
        }
        173 => {
            xa_cat5("  vpmovsxdq ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
        }
        172 | 174 | 175 | 176 | 212 | 213 => {
            xa_gas_yyy({
                match op {
                    172 => {
                        "  vpaddq "
                    }
                    174 => {
                        "  vpor "
                    }
                    175 => {
                        "  vfmadd213pd "
                    }
                    176 => {
                        "  vfmadd213ps "
                    }
                    212 => {
                        "  vsubpd "
                    }
                    _ => {
                        "  vdivpd "
                    }
                }
            }, nth(1, ins), nth(2, ins), nth(3, ins))
        }
        177 => {
            xa_cat3("  rdgsbase ", xa_reg_name(nth(1, ins)), "\n")
        }
        178 => {
            xa_cat3("  wrgsbase ", xa_reg_name(nth(1, ins)), "\n")
        }
        180 => {
            xa_cat5("  movdqu ", xa_xmm_name(nth(1, ins)), ", xmmword ptr [rip + ", xa_gas_lbl(nth(2, ins)), "]\n")
        }
        214 => {
            xa_cat5("  vsqrtpd ", xa_ymm_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), "\n")
        }
        238 => {
            xa_cat3("  div ", xa_reg32_name(nth(1, ins)), "\n")
        }
        186 => {
            match nth(1, ins) {
                0 => {
                    "  lfence\n"
                }
                1 => {
                    "  sfence\n"
                }
                2 => {
                    "  mfence\n"
                }
                _ => {
                    panic!("{}", concat("xa-gas-inst: invalid fence kind: ", (nth(1, ins)).to_string()));
                }
            }
        }
        182 => {
            panic!("{}", "xa-gas-inst: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object");
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Render one normalized x86-64 IR instruction as an Intel-syntax GAS assembly line.
pub fn xa_gas_inst(ins: Val) -> Val {
    let op = head(ins);
    if (op < 70) {
        xa_gas_inst_low(op, ins)
    } else if (op < 120) {
        xa_gas_inst_mid(op, ins)
    } else if (((op >= 249) && (op <= 260)) || (op == 264) || (op == 265) || ((op >= 268) && (op <= 272))) {
        xa_gas_avx2_int(op, ins)
    } else {
        xa_gas_inst_high(op, ins)
    }
}

/// Render a register-to-register sign-extension (8/16/32 -> 64) in Intel-syntax GAS.
pub fn xa_gas_movsx_rr(wty: Val, rd: Val, rs: Val) -> Val {
    let dn = xa_reg_name(rd);
    match wty {
        32 => {
            xa_cat5("  movsxd ", dn, ", ", xa_reg32_name(rs), "\n")
        }
        16 => {
            xa_cat5("  movsx ", dn, ", ", xa_reg16_name(rs), "\n")
        }
        _ => {
            xa_cat5("  movsx ", dn, ", ", xa_reg8_name(rs), "\n")
        }
    }
}

/// Render a 64-bit memory-to-register load instruction line in Intel-syntax GAS.
pub fn xa_gas_rm(pfx: Val, dst: Val, base: Val, disp: Val) -> Val {
    let m = xa_gas_mem(base, disp);
    xa_cat5(pfx, xa_reg_name(dst), ", qword ptr ", m, "\n")
}

/// Render a base+disp lea instruction line in Intel-syntax GAS.
pub fn xa_gas_learm(dst: Val, base: Val, disp: Val) -> Val {
    let m = xa_gas_mem(base, disp);
    xa_cat5("  lea ", xa_reg_name(dst), ", ", m, "\n")
}

/// Render a register/immediate-to-memory store instruction line in Intel-syntax GAS.
pub fn xa_gas_mr(pfx: Val, base: Val, disp: Val, rname: Val) -> Val {
    let m = xa_gas_mem(base, disp);
    xa_cat5(pfx, m, ", ", rname, "\n")
}

/// Render an indexed SIB memory-to-register load with optional displacement in GAS.
pub fn xa_gas_rx_disp(pfx: Val, rname: Val, mid: Val, base: Val, idx: Val, sc: Val, disp: Val) -> Val {
    let m = xa_gas_idxmem_disp(base, idx, sc, disp);
    xa_cat5(pfx, rname, mid, m, "\n")
}

/// Render a scalar SSE SIB load `(196|197 xmm base idx disp sc)` as `movsd/movss xmmN, ptr [base + idx*2^sc + disp]`.
pub fn xa_gas_xidx(pfx: Val, ptr: Val, ins: Val) -> Val {
    let m = xa_gas_idxmem_disp(nth(2, ins), nth(3, ins), al_wrap((1 << (nth(5, ins) & 63))), nth(4, ins));
    xa_cat5(pfx, xa_xmm_name(nth(1, ins)), concat(", ", ptr), m, "\n")
}

/// Render a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`, as
/// movupd / movdqu (xmmword, kinds 0 / 1) or vmovupd / vmovdqu (ymmword, kinds 2 / 3).
pub fn xa_gas_vsib(ins: Val) -> Val {
    let st_p = (head(ins) == 211);
    let k = nth(6, ins);
    let r = (if al_truthy(&(st_p)) { nth(3, ins) } else { nth(1, ins) });
    let rn = (if (k >= 2) { xa_ymm_name(r) } else { xa_xmm_name(r) });
    let m = concat((if (k >= 2) { "ymmword ptr " } else { "xmmword ptr " }), xa_gas_idxmem_disp((if al_truthy(&(st_p)) { nth(1, ins) } else { nth(2, ins) }), (if al_truthy(&(st_p)) { nth(2, ins) } else { nth(3, ins) }), al_wrap((1 << (nth(5, ins) & 63))), nth(4, ins)));
    let mn = {
        match k {
            0 => {
                "  movupd "
            }
            1 => {
                "  movdqu "
            }
            2 => {
                "  vmovupd "
            }
            _ => {
                "  vmovdqu "
            }
        }
    };
    if al_truthy(&(st_p)) {
        xa_cat5(mn, m, ", ", rn, "\n")
    } else {
        xa_cat5(mn, rn, ", ", m, "\n")
    }
}

/// Render an indexed SIB register-to-memory store with optional displacement in GAS.
pub fn xa_gas_xr_disp(pfx: Val, base: Val, idx: Val, sc: Val, disp: Val, rname: Val) -> Val {
    let m = xa_gas_idxmem_disp(base, idx, sc, disp);
    xa_cat5(pfx, m, ", ", rname, "\n")
}

/// Render a zero-extending byte memory load (movzx r64, byte ptr [base+disp]) in GAS.
pub fn xa_gas_movzxrm(dst: Val, base: Val, disp: Val) -> Val {
    let m = xa_gas_mem(base, disp);
    xa_cat5("  movzx ", xa_reg_name(dst), ", byte ptr ", m, "\n")
}

/// Render an XMM memory-load instruction line with explicit pointer width in GAS.
pub fn xa_gas_xm(pfx: Val, ptr: Val, xmm: Val, base: Val, disp: Val) -> Val {
    let m = xa_gas_mem(base, disp);
    xa_cat5(pfx, xa_xmm_name(xmm), concat(", ", ptr), m, "\n")
}

/// Render an unaligned 128-bit movdqu XMM load in Intel-syntax GAS.
pub fn xa_gas_movdquxm(xmm: Val, base: Val, disp: Val) -> Val {
    xa_gas_xm("  movdqu ", "xmmword ptr ", xmm, base, disp)
}

/// Render a scalar 64-bit movsd XMM load in Intel-syntax GAS.
pub fn xa_gas_movsdxm(xmm: Val, base: Val, disp: Val) -> Val {
    xa_gas_xm("  movsd ", "qword ptr ", xmm, base, disp)
}

/// Render a two-operand XMM-to-XMM SSE instruction line in Intel-syntax GAS.
pub fn xa_gas_xx(pfx: Val, xdst: Val, xsrc: Val) -> Val {
    xa_cat5(pfx, xa_xmm_name(xdst), ", ", xa_xmm_name(xsrc), "\n")
}

/// Render a YMM memory-load/broadcast AVX instruction line in Intel-syntax GAS.
pub fn xa_gas_ym(pfx: Val, ptr: Val, ymm: Val, base: Val, disp: Val) -> Val {
    let m = xa_gas_mem(base, disp);
    xa_cat5(pfx, xa_ymm_name(ymm), concat(", ", ptr), m, "\n")
}

/// Render a three-operand YMM AVX/AVX2/FMA instruction line in Intel-syntax GAS.
pub fn xa_gas_yyy(pfx: Val, ydst: Val, ysrc1: Val, ysrc2: Val) -> Val {
    xa_cat5(pfx, xa_ymm_name(ydst), ", ", xa_ymm_name(ysrc1), xa_cat3(", ", xa_ymm_name(ysrc2), "\n"))
}

/// Render a scalar three-operand VEX instruction with XMM operands in Intel syntax.
pub fn xa_gas_xxx(pfx: Val, dst: Val, src1: Val, src2: Val) -> Val {
    xa_cat5(pfx, xa_xmm_name(dst), ", ", xa_xmm_name(src1), xa_cat3(", ", xa_xmm_name(src2), "\n"))
}

/// Packed FMA defaults to YMM for legacy runtime kernels; an explicit zero selects XMM.
// local
fn xa_gas_packed_fma(pfx: Val, ins: Val) -> Val {
    let d = nth(1, ins);
    let a = nth(2, ins);
    let b = nth(3, ins);
    if (nth(4, ins) == 0) {
        xa_gas_xxx(pfx, d, a, b)
    } else {
        xa_gas_yyy(pfx, d, a, b)
    }
}

/// Render the SIMD forms used by signed dot, scalar negated FMA and F16C conversion.
pub fn xa_gas_fpx(op: Val, ins: Val) -> Val {
    let d = nth(1, ins);
    let s = nth(2, ins);
    let u = nth(3, ins);
    let pfx = nth(
        al_wrap((op - 215)),
        vec![
            "  vfnmadd231sd ",
            "  vfnmadd231ss ",
            "  pmaddwd ",
            "  punpcklbw ",
            "  punpckhbw ",
            "  psraw ",
            "  shufps ",
            "  packssdw ",
            "  cmpps ",
            "  pandn ",
            "  vcvtph2ps ",
            "  vcvtps2ph "
        ]
    );
    match op {
        215 | 216 => {
            xa_gas_xxx(pfx, d, s, u)
        }
        220 => {
            xa_cat5(pfx, xa_xmm_name(d), ", ", s.to_string(), "\n")
        }
        221 | 223 | 226 => {
            if ((op == 226) && (!(u == 0))) {
                panic!("{}", "vcvtps2ph requires the RNE immediate 0");
            } else {
                concat(pfx, xa_xmm_name(d), ", ", xa_xmm_name(s), ", ", u.to_string(), "\n")
            }
        }
        _ => {
            xa_gas_xx(pfx, d, s)
        }
    }
}

/// Format a generic two-operand Intel-syntax GAS ALU instruction line.
pub fn xa_gas_alu_line(pfx: String, lhs: String, rhs: String) -> String {
    let head_2 = concat(pfx, " ");
    let tail_2 = concat(", ", rhs);
    xa_cat4(head_2, lhs, tail_2, "\n")
}

/// Tail-recursively render an entire normalized IR list into Intel-syntax GAS text.
pub fn xa_emit_gas_loop(insts: Vec<Val>, acc: XaIrStrList) -> String {
    if insts.is_none() {
        xa_join_rev(acc)
    } else {
        xa_emit_gas_loop(tail(insts), cons(xa_gas_inst(head(insts)), acc))
    }
}

/// Emit a complete Linux x86-64 .s assembly file (.text, .data, .bss) for optional GAS cross-checks.
pub fn xa_emit_gas(codeinsts: Vec<Val>, datainsts: Vec<Val>, bsssize: i64) -> String {
    let hdr = ".intel_syntax noprefix\n.text\n.global _start\n";
    let ctxt = xa_emit_gas_loop(xa_x64_compact_tc_stores(xa_norm_insts(codeinsts)), None);
    let dhdr = "\n.data\n.p2align 3\n";
    let dtxt = xa_emit_gas_loop(xa_norm_insts(datainsts), None);
    let btxt = xa_cat3("\n.bss\n.p2align 3\nxa_bss_base:\n  .zero ", bsssize.to_string(), "\n");
    xa_cat5(hdr, ctxt, dhdr, dtxt, btxt)
}

/// Size & raw byte encoding for 32-bit `add r32, imm` (`op 266`, sets 32-bit OF/ZF and zero-extends dst).
pub fn xa_add32ri_size(dst: i64, imm: i64) -> i64 {
    let hi = xa_reg_hi(dst);
    if al_truthy(&(xa_i8_fits(imm))) {
        al_wrap((3 + hi))
    } else if (dst == 0) {
        5
    } else {
        al_wrap((6 + hi))
    }
}

pub fn xa_enc_add32ri_raw(dst: Val, imm: Val, acc: Val) -> Val {
    let d = if (numberp(dst) && (dst >= 0) && (dst <= 15)) {
        dst
    } else {
        panic!("{}", "add32-ri: reg out of range")
    };
    let hi = xa_reg_hi(d);
    let mrm = xa_modrm(3, 0, xa_reg_lo(d));
    if al_truthy(&(xa_i8_fits(imm))) {
        if (hi == 0) {
            cons(xa_pk3(131, mrm, imm), acc)
        } else {
            cons(xa_pk4(65, 131, mrm, imm), acc)
        }
    } else if (d == 0) {
        cons(xa_pk1_u32(5, xa_chk_i32(imm, "add32-ri")), acc)
    } else if (hi == 0) {
        cons(xa_pk2_u32(129, mrm, xa_chk_i32(imm, "add32-ri")), acc)
    } else {
        cons(xa_pk3_u32(65, 129, mrm, xa_chk_i32(imm, "add32-ri")), acc)
    }
}

